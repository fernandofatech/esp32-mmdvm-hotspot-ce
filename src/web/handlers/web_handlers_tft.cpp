/*
 * ESP32 MMDVM Hotspot
 * Copyright (c) 2025-2026 PD2EMC and PD8JO
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root:
 * https://github.com/javastraat/esp32_mmdvm_hotspot
 */

/*
 * web_handlers_tft.cpp - TFT screen routes (boards with BOARD_HAS_TFT)
 *
 *   POST /api/tft-bootlogo             multipart upload of a TL01 colour logo (made in the browser by the
 *                                      "Boot screen" card on the Hardware page) -> /bootlogo_tft.bin
 *   POST /api/tft-bootlogo/reset       back to the default boot screen (removes /bootlogo_tft.bin)
 *   POST /api/setup/tft-lang-auto?lang=pt
 *                                      the web page tells its language; it becomes the screen language
 *                                      only while the user never chose one (under /api/setup: works
 *                                      without login during the first setup, like the wizard)
 *
 * Requested by users: their own boot screen (callsign, club logo) without tools/make_tft_logo.py.
 */

#include "src/web/handlers/web_handlers_tft.h"
#include "include/config.h"

#if BOARD_HAS_TFT
#include <LittleFS.h>
#include "src/system/system_webserver.h"
#include "src/system/system_logger.h"
#include "src/display/tft_display.h"

extern uint8_t tftLang;
extern bool tftLangChosen;
extern void saveSettings();

static const char *LOGO_PATH = "/bootlogo_tft.bin";
static const char *LOGO_TMP  = "/bootlogo_tft.tmp";
static const int    LOGO_W = 320, LOGO_H = 170;
static const size_t LOGO_MAX = 120000;     // same limit as loadTftLogo()

// Upload state (one upload at a time: the web server handles one request at a time)
static File     logoFile;
static bool     logoError = false;
static String   logoErrorText;
static size_t   logoBytes = 0;
static uint8_t  logoHdr[8];
static uint32_t logoPixels = 0;            // sum of the run lengths seen so far

static void logoFail(const String &why) {
  if (!logoError) logoErrorText = why;
  logoError = true;
  if (logoFile) logoFile.close();
  LittleFS.remove(LOGO_TMP);
}

// Header "TL01" + width + height (little-endian), then runs of [count 1..255][lo][hi]
static void logoConsume(const uint8_t *buf, size_t len) {
  for (size_t i = 0; i < len && !logoError; i++, logoBytes++) {
    uint8_t b = buf[i];
    if (logoBytes < 8) {
      logoHdr[logoBytes] = b;
      if (logoBytes == 7) {
        if (memcmp(logoHdr, "TL01", 4) != 0) logoFail("not a TL01 colour logo");
        else if ((logoHdr[4] | (logoHdr[5] << 8)) != LOGO_W || (logoHdr[6] | (logoHdr[7] << 8)) != LOGO_H)
          logoFail("the logo must be 320x170");
      }
    } else if ((logoBytes - 8) % 3 == 0) {
      if (b == 0) logoFail("bad run length");
      logoPixels += b;
    }
  }
  if (!logoError && logoBytes >= LOGO_MAX) logoFail("file too large (max 120000 bytes)");
}

static void handleLogoUpload() {
  HTTPUpload &up = server.upload();
  if (up.status == UPLOAD_FILE_START) {
    logoError = false;
    logoErrorText = "";
    logoBytes = 0;
    logoPixels = 0;
    LittleFS.remove(LOGO_TMP);
    logoFile = LittleFS.open(LOGO_TMP, "w");
    if (!logoFile) logoFail("cannot write to LittleFS");
  } else if (up.status == UPLOAD_FILE_WRITE) {
    if (logoError) return;
    logoConsume(up.buf, up.currentSize);
    if (!logoError && logoFile.write(up.buf, up.currentSize) != up.currentSize) logoFail("LittleFS full?");
  } else if (up.status == UPLOAD_FILE_END) {
    if (logoFile) logoFile.close();
  } else if (up.status == UPLOAD_FILE_ABORTED) {
    logoFail("upload aborted");
  }
}

static void handleLogoUploadDone() {
  if (logoFile) logoFile.close();
  if (!logoError && logoBytes < 8) logoFail("empty file");
  if (!logoError && ((logoBytes - 8) % 3 != 0 || logoPixels != (uint32_t)LOGO_W * LOGO_H))
    logoFail("incomplete image (" + String(logoPixels) + " of " + String(LOGO_W * LOGO_H) + " pixels)");
  if (logoError) {
    server.send(400, "text/plain", "ERROR: " + logoErrorText);
    return;
  }
  // Swap in one step: rename over the old logo (LittleFS replaces it); if that fails, remove first
  if (!LittleFS.rename(LOGO_TMP, LOGO_PATH)) {
    LittleFS.remove(LOGO_PATH);
    if (!LittleFS.rename(LOGO_TMP, LOGO_PATH)) {
      LittleFS.remove(LOGO_TMP);
      server.send(500, "text/plain", "ERROR: could not store /bootlogo_tft.bin");
      return;
    }
  }
  tftReloadBootLogo(true);
  addLogMessage("[TFT] Custom boot screen saved from the web page (" + String(logoBytes) + " bytes)");
  server.send(200, "text/plain", "OK: boot screen saved (" + String(logoBytes) + " bytes)");
}

static void handleLogoReset() {
  if (LittleFS.exists(LOGO_PATH)) LittleFS.remove(LOGO_PATH);
  tftReloadBootLogo(true);
  addLogMessage("[TFT] Boot screen back to the default");
  server.send(200, "text/plain", "OK: default boot screen");
}

// The web page sends its language once (only while tftLangChosen is false, see navigation.h)
static void handleLangAuto() {
  String code = server.arg("lang");
  int i = tftLangIndex(code.c_str());
  if (i < 0) {
    server.send(400, "text/plain", "ERROR: lang must be en, es, pt, it, fr, ja or nl");
    return;
  }
  if (tftLangChosen) {
    server.send(200, "text/plain", "kept: the screen language was already chosen");
    return;
  }
  tftLang = i;
  tftLangChosen = true;                 // stored now: from here on it is a choice like any other
  saveSettings();
  addLogMessage(String("[TFT] Screen language set from the browser: ") + tftLangCode(i));
  server.send(200, "text/plain", String("OK: ") + tftLangCode(i));
}

void registerTftRoutes() {
  server.on("/api/tft-bootlogo",       HTTP_POST, handleLogoUploadDone, handleLogoUpload);
  server.on("/api/tft-bootlogo/reset", HTTP_POST, handleLogoReset);
  server.on("/api/setup/tft-lang-auto", HTTP_POST, handleLangAuto);
}

#else
void registerTftRoutes() {}
#endif
