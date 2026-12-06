/*
 * system_ceupdate.cpp - Online update from the Community Edition releases on GitHub
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include "src/system/system_ceupdate.h"
#include "src/system/system_logger.h"
#include "src/system/fw_board_check.h"
#include "src/system/ce_logic.h"
#include "include/config.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Update.h>

extern volatile bool espFirmwareUpdateActive;
extern volatile int espFirmwareUpdateProgress;
extern volatile unsigned long espFirmwareBytesTotal;
extern volatile unsigned long espFirmwareBytesWritten;
extern volatile bool rebootPending;

static volatile CeUpdateState state = CEU_IDLE;
static volatile bool wantCheck = false, wantInstall = false;
static String latestTag, lastError;

const char *ceVersion() { return CE_VERSION; }
CeUpdateState ceUpdateState() { return state; }
String ceUpdateLatest() { return latestTag; }
String ceUpdateError() { return lastError; }
void ceUpdateRequestCheck() { if (state != CEU_DOWNLOADING && state != CEU_CHECKING) { state = CEU_CHECKING; wantCheck = true; } }
void ceUpdateRequestInstall() { if (state == CEU_AVAILABLE || state == CEU_UP_TO_DATE || state == CEU_INSTALL_FAILED) { state = CEU_DOWNLOADING; wantInstall = true; } }

bool ceVersionNewer(const String &latest, const String &current) {
  return ceTagNewer(latest.c_str(), current.c_str());   // see ce_logic.h (tested on the host)
}

static String fetchLatestTag() {
  HTTPClient http;
  http.setConnectTimeout(6000);
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(CE_RELEASE_API_URL);
  http.setUserAgent("esp32-mmdvm-hotspot-ce");
  http.addHeader("Accept", "application/vnd.github+json");
  int code = http.GET();
  String tag;
  if (code == 200) {
    String body = http.getString();
    int k = body.indexOf("\"tag_name\"");
    if (k >= 0) {
      int a = body.indexOf('"', body.indexOf(':', k) + 1);
      int b = a >= 0 ? body.indexOf('"', a + 1) : -1;
      if (a >= 0 && b > a) tag = body.substring(a + 1, b);
    }
  } else {
    lastError = "GitHub answered " + String(code);
  }
  http.end();
  return tag;
}

String otaDownloadToSlot(const String &url, int maxRetries) {
  espFirmwareUpdateActive = true;
  espFirmwareUpdateProgress = 0;
  espFirmwareBytesTotal = 0;
  espFirmwareBytesWritten = 0;
  String err;
  for (int attempt = 1; attempt <= maxRetries; attempt++) {
    if (attempt > 1) { addLogMessage("[OTA] Retry " + String(attempt) + "/" + String(maxRetries)); delay(1000); }
    HTTPClient http;
    http.begin(url);
    http.setTimeout(OTA_TIMEOUT);
    http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
    int code = http.GET();
    addLogMessage("[OTA] " + url + " -> HTTP " + String(code));
    if (code != HTTP_CODE_OK) { err = "Download failed (HTTP " + String(code) + ")"; http.end(); continue; }
    int len = http.getSize();
    if (len <= 0) { err = "Invalid content length"; http.end(); continue; }
    espFirmwareBytesTotal = len;
    if (!Update.begin(len)) { err = "Not enough space for the update"; http.end(); break; }
    WiFiClient *client = http.getStreamPtr();
    FwBoardScanner scan; scan.reset();
    uint8_t buf[1024];
    size_t written = 0;
    unsigned long lastData = millis();
    bool fail = false;
    while (written < (size_t)len && millis() - lastData < 20000) {
      size_t avail = client->available();
      if (!avail) { if (!http.connected()) break; delay(2); continue; }
      size_t n = client->read(buf, min(avail, sizeof(buf)));
      if (!n) continue;
      lastData = millis();
      scan.feed(buf, n);
      if (Update.write(buf, n) != n) { fail = true; break; }
      written += n;
      espFirmwareBytesWritten = written;
      espFirmwareUpdateProgress = written * 100 / len;
    }
    http.end();
    if (fail || written != (size_t)len) {
      Update.abort();
      err = fail ? "Flash write failed" : "Download incomplete (" + String(written) + "/" + String(len) + ")";
      continue;
    }
    String board = fwBoardCheckResult(scan);
    if (board.length()) { Update.abort(); err = "Wrong firmware: " + board; break; }
    if (!Update.end(true)) { err = "Update failed (code " + String(Update.getError()) + ")"; Update.abort(); continue; }
    espFirmwareUpdateProgress = 100;
    espFirmwareUpdateActive = false;
    addLogMessage("[OTA] Firmware written to the other slot (" + String(len) + " bytes), active on next boot");
    return "";
  }
  espFirmwareUpdateActive = false;
  addLogMessage("[OTA] Failed: " + err);
  return err.length() ? err : String("Download failed");
}

void processCeUpdate() {
  if (wantCheck) {
    wantCheck = false;
    lastError = "";
    String tag = fetchLatestTag();
    if (!tag.length()) {
      if (!lastError.length()) lastError = "No answer from GitHub";
      state = CEU_CHECK_FAILED;
    } else {
      latestTag = tag;
      state = ceVersionNewer(tag, ceVersion()) ? CEU_AVAILABLE : CEU_UP_TO_DATE;
    }
    addLogMessage("[Update] This build " + String(ceVersion()) + ", latest release " +
                  (tag.length() ? tag : String("?")) + (state == CEU_AVAILABLE ? " (update available)" : ""));
  }
  if (wantInstall) {
    wantInstall = false;
    addLogMessage("[Update] Installing " + latestTag + " from the knob/web");
    String err = otaDownloadToSlot(CE_BOARD_UPDATE_URL);
    if (err.length()) { lastError = err; state = CEU_INSTALL_FAILED; return; }
    state = CEU_RESTARTING;
    rebootPending = true;
    delay(2500);
    ESP.restart();
  }
}
