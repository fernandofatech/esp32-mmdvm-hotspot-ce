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
 * tft_display.cpp - Colour TFT display task (see tft_display.h)
 *
 * Panel initialisation sequence for the T-Display-S3 (ST7789, 170x320) from LilyGO's official
 * T-Display-S3 repository (https://github.com/Xinyuan-LilyGO/T-Display-S3), Copyright (c) LilyGO,
 * MIT license. Library: GFX Library for Arduino (Arduino_GFX), BSD license.
 */

#include "src/display/tft_display.h"

#if BOARD_HAS_TFT

#include <Arduino_GFX_Library.h>
#include <WiFi.h>
#include <LittleFS.h>
#include "soc/gpio_reg.h"   // encoder interrupt reads the GPIO register directly
#include <Preferences.h>
#include <time.h>
#include "src/system/system_logger.h"
#include "src/system/system_origin.h"
#include "src/system/system_activity.h"
#include "src/system/system_ceupdate.h"
#include "src/system/ce_logic.h"
#include "src/system/system_wifi.h"
#include <qrcode.h>
#include "src/display/worldmap_data.h"
#include "src/display/flags_data.h"
#include "src/system/system_modem.h"   // mmdvmReady, modemPresent
#include "src/mmdvm/mmdvm_dmr.h"       // dmrLastNetTxMs / dmrLastNetRxMs (data arrows)
#include "src/system/system_tgdir.h"    // BrandMeister talkgroup list, RadioID lookup
#include "src/services/service_mqtt.h"  // publishMqtt (battery)

extern String userCallsign;
extern String firmwareVersion;
extern String dmrServer;
extern String hotspotLocation;
// Privacy mode (console "set privacy 1"): sample values instead of the owner's callsign, Wi-Fi name,
// addresses and location, for photos and documentation screenshots. Display only.
extern bool tftPrivacy;   // defined in system_console.cpp (also built without a TFT)
static String shownCallsign() { return tftPrivacy ? String("N0CALL") : (userCallsign.length() ? userCallsign : String("NOCALL")); }
extern bool modeDmrEnabled, modeDstarEnabled, modeYsfEnabled;
extern bool modeP25Enabled, modeNxdnEnabled, modePocsagEnabled;
extern bool dapnetEnabled, mqttEnabled;
extern volatile bool dmrLoggedIn;
extern volatile bool cwidTestRequested;
extern Preferences preferences;
extern String hotspotLatitude, hotspotLongitude;
extern volatile bool arduinoOtaUpdateActive;      extern volatile int arduinoOtaProgress;
extern volatile bool espFirmwareUpdateActive;     extern volatile int espFirmwareUpdateProgress;
extern volatile bool modemFirmwareUpdateActive;   extern volatile int modemFirmwareUpdateProgress;
extern volatile bool csvDownloadActive;           extern volatile int csvDownloadProgress;
extern volatile bool sqliteDownloadActive;        extern volatile int sqliteDownloadProgress;
extern volatile bool rebootPending;
extern volatile bool firmwareReadyMessageActive;

// ---------------------------------------------------------------------------------------------
// Panel init (LilyGO T-Display-S3, TFT_eSPI INIT_SEQUENCE_3), verified on hardware 2026-12-04
// ---------------------------------------------------------------------------------------------
static const uint8_t TDISPLAY_S3_INIT[] = {
    BEGIN_WRITE, WRITE_COMMAND_8, 0x11, END_WRITE,           // SLPOUT
    DELAY, 120,
    BEGIN_WRITE,
    WRITE_COMMAND_8, 0x13,                                     // NORON
    WRITE_C8_D8, 0x36, 0x00,                                   // MADCTL
    WRITE_C8_D8, 0x3A, 0x55,                                   // COLMOD RGB565
    END_WRITE,
    DELAY, 10,
    BEGIN_WRITE,
    WRITE_C8_BYTES, 0xB2, 5, 0x0B, 0x0B, 0x00, 0x33, 0x33,    // PORCTRL
    WRITE_C8_D8, 0xB7, 0x75,                                   // GCTRL
    WRITE_C8_D8, 0xBB, 0x28,                                   // VCOMS
    WRITE_C8_D8, 0xC0, 0x2C,                                   // LCMCTRL
    WRITE_C8_D8, 0xC2, 0x01,                                   // VDVVRHEN
    WRITE_C8_D8, 0xC3, 0x1F,                                   // VRHS
    WRITE_C8_D8, 0xC6, 0x13,                                   // FRCTRL2
    WRITE_C8_D8, 0xD0, 0xA7,                                   // PWCTRL1
    WRITE_C8_D16, 0xD0, 0xA4, 0xA1,                            // PWCTRL1
    WRITE_C8_D8, 0xD6, 0xA1,
    WRITE_C8_BYTES, 0xE0, 14,                                  // PVGAMCTRL
    0xF0, 0x05, 0x0A, 0x06, 0x06, 0x03, 0x2B, 0x32, 0x43, 0x36, 0x11, 0x10, 0x2B, 0x32,
    WRITE_C8_BYTES, 0xE1, 14,                                  // NVGAMCTRL
    0xF0, 0x08, 0x0C, 0x0B, 0x09, 0x24, 0x2B, 0x22, 0x43, 0x38, 0x15, 0x16, 0x2F, 0x37,
    END_WRITE,
    DELAY, 120,
    BEGIN_WRITE, WRITE_COMMAND_8, 0x29, END_WRITE,           // DISPON
    DELAY, 120,
};

static Arduino_DataBus *bus    = nullptr;
static Arduino_GFX     *panel  = nullptr;
static Arduino_Canvas  *canvas = nullptr;   // framebuffer in PSRAM; all drawing goes here


// ---------------------------------------------------------------------------------------------
// Screen language and text outside ASCII
// ---------------------------------------------------------------------------------------------
// tft_i18n.h (tools/tft_i18n_build.py) holds the translations and the bitmaps of every character
// outside ASCII the screen knows: accented Latin letters drawn like the 5x7 font, Japanese from
// the Misaki 8x8 font. Text stays a grid of 6 px cells: ASCII and Latin letters take one cell,
// Japanese characters two (12 px). Text sizes 2 and 3 scale everything, as with ASCII.
#include "src/display/tft_i18n.h"
extern uint8_t tftLang;                     // Settings (NVS "tft_lang"), index in TFT_LANG_CODE

int tftLangCount() { return TFT_LANG_COUNT; }
const char *tftLangCode(int i) { return i >= 0 && i < TFT_LANG_COUNT ? TFT_LANG_CODE[i] : "en"; }
int tftLangIndex(const char *code) {
  for (int i = 0; i < TFT_LANG_COUNT; i++) if (!strcasecmp(code, TFT_LANG_CODE[i])) return i;
  return -1;
}

const char *tftTr(const char *en) {
  if (!tftLang || tftLang >= TFT_LANG_COUNT || !en || !*en) return en;
  uint32_t h = 0x811C9DC5;
  for (const uint8_t *p = (const uint8_t *)en; *p; p++) h = (h ^ *p) * 0x01000193;
  int lo = 0, hi = TFT_TEXT_COUNT - 1;
  while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (TFT_TEXT_HASH[mid] == h) {
      const char *t = TFT_TEXTS[tftLang][TFT_TEXT_ROW[mid]];
      return t && *t ? t : en;
    }
    if (TFT_TEXT_HASH[mid] < h) lo = mid + 1; else hi = mid - 1;
  }
  return en;
}
#define TR(s) tftTr(s)

// Translated text with its "%s" filled in; the translation decides where they go
static String TRF(const char *en, const String &a, const String &b = String()) {
  String t = tftTr(en);
  int i = t.indexOf("%s");
  if (i >= 0) { t = t.substring(0, i) + a + t.substring(i + 2); i = t.indexOf("%s", i + a.length()); }
  if (i >= 0) t = t.substring(0, i) + b + t.substring(i + 2);
  return t;
}

static int glyphIndex(uint32_t cp) {
  int lo = 0, hi = TFT_GLYPH_COUNT - 1;
  while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (TFT_GLYPH_CP[mid] == cp) return mid;
    if (TFT_GLYPH_CP[mid] < cp) lo = mid + 1; else hi = mid - 1;
  }
  return -1;
}

// Next code point of a UTF-8 string (a broken sequence counts as '?')
static uint32_t utf8Next(const char *&p) {
  uint8_t c = (uint8_t)*p++;
  if (c < 0x80) return c;
  int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
  uint32_t cp = c & (0x3F >> n);
  for (int i = 0; i < n; i++) {
    if ((*p & 0xC0) != 0x80) return '?';
    cp = (cp << 6) | (*p++ & 0x3F);
  }
  return n ? cp : '?';
}

static int cellsOf(uint32_t cp) {
  if (cp < 0x80) return 1;
  int i = glyphIndex(cp);
  return i >= 0 ? TFT_GLYPH_CELLS[i] : 1;
}

// Width of a text in 6 px cells (times 6 * size = pixels)
static int tftCols(const char *s) {
  int n = 0;
  while (s && *s) n += cellsOf(utf8Next(s));
  return n;
}
static int tftCols(const String &s) { return tftCols(s.c_str()); }

// The start of a text that fits in maxCols cells, never cutting a character in half
static String tftFit(const String &s, int maxCols) {
  const char *start = s.c_str(), *p = start;
  int n = 0;
  while (*p) {
    const char *q = p;
    int w = cellsOf(utf8Next(q));
    if (n + w > maxCols) break;
    n += w;
    p = q;
  }
  return *p ? s.substring(0, p - start) : s;
}

// Framebuffer that understands UTF-8: ASCII goes to the 5x7 font as before, everything else to the
// glyph table ('?' when the character is not there).
class TftCanvas : public Arduino_Canvas {
 public:
  using Arduino_Canvas::Arduino_Canvas;
  size_t write(uint8_t c) override {
    if (utfNeed == 0) {
      if (c < 0x80) return Arduino_Canvas::write(c);
      utfNeed = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
      utfCp = c & (0x3F >> utfNeed);
      return utfNeed ? 1 : Arduino_Canvas::write('?');
    }
    if ((c & 0xC0) != 0x80) {                    // broken sequence: start again with this byte
      utfNeed = 0;
      Arduino_Canvas::write('?');
      return write(c);
    }
    utfCp = (utfCp << 6) | (c & 0x3F);
    if (--utfNeed == 0) drawGlyph(utfCp);
    return 1;
  }

 private:
  uint8_t utfNeed = 0;
  uint32_t utfCp = 0;
  void drawGlyph(uint32_t cp) {
    int i = glyphIndex(cp);
    if (i < 0) { Arduino_Canvas::write('?'); return; }
    int cells = TFT_GLYPH_CELLS[i], cols = TFT_GLYPH_COLS[i];
    int16_t sx = textsize_x, sy = textsize_y;
    if (textbgcolor != textcolor) fillRect(cursor_x, cursor_y, cells * 6 * sx, 8 * sy, textbgcolor);
    int16_t x0 = cursor_x + (cells == 2 ? (12 - cols) / 2 : 0) * sx;   // 8 px Japanese centred in 12 px
    const uint8_t *b = TFT_GLYPH_BITS + TFT_GLYPH_OFF[i];
    for (int x = 0; x < cols; x++)
      for (int y = 0; y < 8; y++)
        if (b[x] & (1 << y)) fillRect(x0 + x * sx, cursor_y + y * sy, sx, sy, textcolor);
    cursor_x += cells * 6 * sx;
  }
};
static Arduino_GFX     *g      = nullptr;   // = canvas, or panel if the canvas could not be made

// Colours (RGB565), same palette as the sample call screen
static const uint16_t C_BG     = RGB565(8, 20, 30);
static const uint16_t C_BAR    = RGB565(18, 45, 60);
static const uint16_t C_HEADER = RGB565(170, 30, 35);
static const uint16_t C_GREEN  = RGB565(110, 230, 150);
static const uint16_t C_ORANGE = RGB565(255, 190, 60);
static const uint16_t C_MUTED  = RGB565(170, 185, 195);
static const uint16_t C_DIM    = RGB565(80, 95, 105);

// Backlight brightness steps (same idea as the OLED contrast steps: full, mid, dim, off)
static const uint8_t BRIGHTNESS_STEPS[] = {255, 102, 26, 0};
static int brightnessStep = 0;
static int footerDots = -1;          // page indicator: index of the page on screen, -1 = none
static volatile int requestedStep = -1;   // from the web interface, applied by the TFT task
static int lastOnStep = 0;                // brightness to return to when switched on again

static void setBacklight(uint8_t level) {
  if (BOARD.tftBacklightPin >= 0) ledcWrite(BOARD.tftBacklightPin, level);
}

// Snapshot for the web interface: the web server asks for a frame, the TFT task copies the next
// complete frame into this PSRAM buffer right after drawing it (no half-drawn frames / tearing).
static uint16_t *webSnapshot = nullptr;
static volatile bool snapshotRequested = false;
static volatile bool snapshotReady = false;

static void flush() {
  if (!canvas) return;
  canvas->flush();
  if (snapshotRequested && webSnapshot) {
    memcpy(webSnapshot, canvas->getFramebuffer(), (size_t)canvas->width() * canvas->height() * 2);
    snapshotRequested = false;
    snapshotReady = true;
  }
}

static void centerText(const String &text, int16_t y, uint8_t size, uint16_t colour) {
  g->setTextSize(size);
  g->setTextColor(colour);
  int16_t x = (g->width() - (int16_t)tftCols(text) * 6 * size) / 2;
  g->setCursor(x < 0 ? 0 : x, y);
  g->print(text);
}

// LiPo state of charge from the voltage under load (hotspot ~150 mA). A LiPo is not linear: flat in
// the middle, steep at both ends, so a straight line (3.0/3.3 V - 4.2 V) shows far too much at the
// low end. Approximate discharge curve, interpolated between the points.
static int batteryPercent(float volts) {
  static const float V[]   = {3.30f, 3.45f, 3.55f, 3.65f, 3.73f, 3.80f, 3.87f, 3.95f, 4.05f, 4.15f};
  static const int   PCT[] = {0,     4,     10,    22,    38,    52,    65,    78,    90,    100};
  const int N = sizeof(PCT) / sizeof(PCT[0]);
  if (volts <= V[0]) return 0;
  if (volts >= V[N - 1]) return 100;
  for (int i = 1; i < N; i++) {
    if (volts < V[i])
      return PCT[i - 1] + (int)((volts - V[i - 1]) / (V[i] - V[i - 1]) * (PCT[i] - PCT[i - 1]));
  }
  return 100;
}

// Battery voltage: 16 ADC readings averaged (removes ADC noise), 1:2 divider on the board
static float batteryVolts() {
  if (BOARD.batteryPin < 0) return 0;
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(BOARD.batteryPin);
  return sum / 16.0f * 2 / 1000.0f;
}

// Battery or USB indicator, right-aligned at (rightX, y), text size 1
// Returns the left x of what was drawn (rightX when nothing)
// The board has no USB sense line: "USB" is guessed from the voltage (the charger lifts it to ~4.4 V).
// Smoothed (moving average) with hysteresis, so it does not flip around 4.3 V when the battery is
// nearly full. A full battery on USB can still read ~4.2 V: then it shows 100 %, which is also true.
static const float USB_ON_V = 4.35f, USB_OFF_V = 4.25f;
static float batteryAvg = 0;
static bool  onUsb = false;

// Backlight at the chosen step; with the battery saver on and no USB, "high" becomes "medium"
extern bool tftBatterySaver;            // setting (NVS "tft_batsave")
static void applyBacklight() {
  int step = brightnessStep;
  if (tftBatterySaver && BOARD.hasBattery && !onUsb && step == 0) step = 1;
  setBacklight(BRIGHTNESS_STEPS[step]);
}
static int batteryRemainingMin = -1;    // estimate on battery, -1 = not known yet

static float batterySmoothed() {
  float v = batteryVolts();
  batteryAvg = (batteryAvg <= 0) ? v : batteryAvg + (v - batteryAvg) * 0.1f;   // ~10 readings
  if (!onUsb && batteryAvg > USB_ON_V) onUsb = true;
  else if (onUsb && batteryAvg < USB_OFF_V) onUsb = false;
  return batteryAvg;
}

// Fixed 4-character slot (24 px), text right-aligned in it, so the icons left of it never move
static int16_t drawBattery(int16_t rightX, int16_t y) {
  const int16_t SLOT_W = 4 * 6;
  if (!BOARD.hasBattery) return rightX;
  float v = batteryAvg > 0 ? batteryAvg : batterySmoothed();   // sampled every 2 s in the task loop
  int pct = batteryPercent(v);
  String txt = onUsb ? String("USB") : String(pct) + "%";
  uint16_t colour = (onUsb || pct > 30) ? C_GREEN : (pct > 10 ? C_ORANGE : RGB565_RED);
  g->setTextSize(1);
  g->setTextColor(colour);
  g->setCursor(rightX - (int16_t)txt.length() * 6, y);
  g->print(txt);
  return rightX - SLOT_W;
}

// ---- Status icons (phone style), right to left before the battery: WiFi, network, modem ----------
// Each icon is 15 px wide, 14 px high, drawn with lines/rectangles (no bitmaps). Room for more later
// (e.g. Bluetooth): add a draw function and one line in drawStatusIcons().
extern bool dmrServerEspNow;
static const uint16_t C_ICON_OFF = RGB565(70, 85, 95);

static void iconWifi(int16_t x, int16_t y) {           // 4 signal bars from the RSSI (15 x 14)
  bool up = WiFi.status() == WL_CONNECTED;
  int rssi = up ? WiFi.RSSI() : -100;
  int bars = !up ? 0 : rssi > -55 ? 4 : rssi > -65 ? 3 : rssi > -75 ? 2 : 1;
  for (int i = 0; i < 4; i++) {
    int16_t h = 5 + i * 3;
    g->fillRect(x + i * 4, y + 14 - h, 3, h, i < bars ? C_GREEN : C_ICON_OFF);
  }
  if (!up) {                                            // cross: not connected
    g->drawLine(x + 9, y, x + 15, y + 6, RGB565_RED);
    g->drawLine(x + 15, y, x + 9, y + 6, RGB565_RED);
  }
}

// BrandMeister data arrows (15 x 14): ↑ RF → network (green, like the RX badge), ↓ network → RF
// (red, like the TX badge). Dim when connected and idle, bright while DMRD packets flow
// (last packet in that direction < DATA_LIT_MS ago). Grey = DMR off, orange = connecting.
static const unsigned long DATA_LIT_MS = 200;
static bool dataFlowing(unsigned long lastMs) { return lastMs != 0 && millis() - lastMs < DATA_LIT_MS; }

static void iconNetwork(int16_t x, int16_t y, bool upActive, bool downActive) {
  uint16_t upC, downC;
  if (!modeDmrEnabled) {
    upC = downC = C_ICON_OFF;
  } else if (!(dmrLoggedIn || dmrServerEspNow)) {
    upC = downC = C_ORANGE;
  } else {
    upC   = upActive   ? RGB565(60, 230, 90)  : RGB565(25, 90, 40);    // bright / dim green
    downC = downActive ? RGB565(255, 60, 60)  : RGB565(100, 30, 30);   // bright / dim red
  }
  // up arrow (left): RF → network
  g->fillTriangle(x + 3, y, x, y + 5, x + 6, y + 5, upC);
  g->fillRect(x + 2, y + 5, 3, 9, upC);
  // down arrow (right): network → RF
  g->fillRect(x + 10, y, 3, 9, downC);
  g->fillTriangle(x + 11, y + 14, x + 8, y + 9, x + 14, y + 9, downC);
}

static void iconModem(int16_t x, int16_t y) {           // radio mast with waves (15 x 14)
  bool ok = modemPresent;
  uint16_t c = !mmdvmReady ? C_ICON_OFF : ok ? C_GREEN : RGB565(220, 50, 50);
  int16_t cx = x + 7;
  g->fillRect(cx - 1, y + 6, 2, 8, c);                  // mast
  g->fillCircle(cx, y + 5, 2, c);                       // top
  // inner waves (just around the top) and outer waves, left and right
  auto wave = [&](int16_t dx, int16_t bulge, int16_t top, int16_t bottom) {   // ( or ) shape
    int16_t mid = (top + bottom) / 2;
    g->drawLine(cx + dx, y + top, cx + dx + bulge, y + mid, c);
    g->drawLine(cx + dx + bulge, y + mid, cx + dx, y + bottom, c);
  };
  wave(-4, -1, 2, 8);  wave(4, 1, 2, 8);                // inner waves
  wave(-6, -2, 0, 10); wave(6, 2, 0, 10);               // outer waves
  if (mmdvmReady && !ok) {                              // slash: no modem
    g->drawLine(x, y + 14, x + 14, y, RGB565_WHITE);
    g->drawLine(x + 1, y + 14, x + 15, y, RGB565_WHITE);
  }
}

// Draws the icons right-aligned ending at rightX; returns their left x
static int16_t drawStatusIcons(int16_t rightX, int16_t y) {
  bool upActive = dataFlowing(dmrLastNetTxMs);
  bool downActive = dataFlowing(dmrLastNetRxMs);
  int16_t x = rightX - 15;
  iconWifi(x, y);                          x -= 20;
  iconNetwork(x, y, upActive, downActive); x -= 20;
  iconModem(x, y);
  return x;
}

// --------------------------------- Buttons (polled every 20 ms) --------------------------------

struct Button {
  int pin;
  bool down = false;
  unsigned long downSince = 0;
  bool longFired = false;
};
static Button button1, button2;
static const unsigned long LONG_PRESS_MS = 1000;

// Returns 0 = nothing, 1 = short press (on release), 2 = long press (once, while held)
static int pollButton(Button &b) {
  if (b.pin < 0) return 0;
  bool pressed = digitalRead(b.pin) == LOW;
  unsigned long now = millis();
  if (pressed && !b.down) {
    b.down = true; b.downSince = now; b.longFired = false;
  } else if (pressed && b.down && !b.longFired && now - b.downSince >= LONG_PRESS_MS) {
    b.longFired = true;
    return 2;
  } else if (!pressed && b.down) {
    b.down = false;
    if (!b.longFired && now - b.downSince >= 30) return 1;   // 30 ms debounce
  }
  return 0;
}

// --------------------------------------- Screens -----------------------------------------------

// Custom boot logo: the same /bootlogo.bin as the OLED (LittleFS, 128x64, 1 bit per pixel, MSB first,
// row by row, 1024 bytes; chosen with the monitor icon in the file browser). Drawn 2x (256x128).
static uint8_t bootLogo[1024];
static int     bootLogoState = -1;          // -1 = not checked yet, 0 = none, 1 = loaded

static bool loadBootLogo() {
  if (bootLogoState < 0) {
    bootLogoState = 0;
    File f = LittleFS.open("/bootlogo.bin", "r");
    if (f && f.size() == sizeof(bootLogo) && f.read(bootLogo, sizeof(bootLogo)) == sizeof(bootLogo)) {
      bootLogoState = 1;
      addLogMessage("[TFT Task] Custom boot logo loaded from LittleFS");
    }
    if (f) f.close();
  }
  return bootLogoState == 1;
}

// Colour boot logo: /bootlogo_tft.bin from tools/make_tft_logo.py ("TL01", width, height, RLE RGB565
// [count][lo][hi]), 320x170. Read once into PSRAM. Chosen with the same monitor icon in the file browser.
static uint8_t *tftLogo = nullptr;
static size_t   tftLogoLen = 0;
static int      tftLogoState = -1;          // -1 = not checked yet, 0 = none / invalid, 1 = loaded

static bool loadTftLogo() {
  if (tftLogoState >= 0) return tftLogoState == 1;
  tftLogoState = 0;
  File f = LittleFS.open("/bootlogo_tft.bin", "r");
  if (!f) return false;
  size_t len = f.size();
  uint8_t hdr[8];
  if (len > 8 && len < 120000 && f.read(hdr, 8) == 8 && memcmp(hdr, "TL01", 4) == 0 &&
      (hdr[4] | (hdr[5] << 8)) == g->width() && (hdr[6] | (hdr[7] << 8)) == g->height()) {
    tftLogoLen = len - 8;
    tftLogo = (uint8_t *)ps_malloc(tftLogoLen);
    if (tftLogo && f.read(tftLogo, tftLogoLen) == tftLogoLen) {
      tftLogoState = 1;
      addLogMessage("[TFT Task] Colour boot logo loaded from LittleFS (" + String(len) + " bytes)");
    } else if (tftLogo) {
      free(tftLogo);
      tftLogo = nullptr;
    }
  } else {
    addLogMessage("[TFT Task] /bootlogo_tft.bin is not a valid colour logo (make it with tools/make_tft_logo.py)");
  }
  f.close();
  return tftLogoState == 1;
}

// New logo from the web interface (Hardware page, "Boot screen" card) or removed: the TFT task drops
// the copy in PSRAM and reads the file again; with preview it shows the boot screen for 3 s.
static volatile bool bootLogoReload = false;
static volatile unsigned long bootPreviewUntil = 0;

void tftReloadBootLogo(bool preview) {
  bootLogoReload = true;                       // first: the task reloads before it shows the preview
  if (preview) bootPreviewUntil = millis() + 3000;
}

static void applyBootLogoReload() {            // TFT task only (it owns the buffer and the display)
  if (!bootLogoReload) return;
  bootLogoReload = false;
  if (tftLogo) free(tftLogo);
  tftLogo = nullptr;
  tftLogoLen = 0;
  tftLogoState = -1;                           // read again at the next drawBootScreen()
}

static void drawTftLogo() {
  const int w = g->width(), total = g->width() * g->height();
  int px = 0;
  for (size_t i = 0; i + 2 < tftLogoLen && px < total; i += 3) {
    int run = tftLogo[i];
    uint16_t colour = tftLogo[i + 1] | (tftLogo[i + 2] << 8);
    while (run > 0 && px < total) {                    // a run may continue on the next row
      int col = px % w, n = min(run, w - col);
      g->drawFastHLine(col, px / w, n, colour);
      px += n;
      run -= n;
    }
  }
}

static void drawBootScreen(const char *line) {
  g->fillScreen(C_BG);
  if (loadTftLogo()) {                               // 1. colour logo, full screen + bottom strip
    drawTftLogo();
    // bottom strip: the version in large type (what users quote in bug reports), credits, hint
    g->fillRect(0, g->height() - 38, g->width(), 38, C_BG);
    centerText(String(ceVersion()), g->height() - 36, 2, RGB565_WHITE);
    centerText("PD2EMC & PD8JO, PU2TQF", g->height() - (line[0] ? 18 : 14), 1, C_ORANGE);
    if (line[0]) centerText(line, g->height() - 9, 1, C_MUTED);
  } else if (loadBootLogo()) {                       // 2. OLED logo (1 bit) at 2x
    const int16_t ox = (g->width() - 256) / 2, oy = 4;
    for (int y = 0; y < 64; y++)
      for (int x = 0; x < 128; x++)
        if (bootLogo[y * 16 + (x >> 3)] & (0x80 >> (x & 7)))
          g->fillRect(ox + x * 2, oy + y * 2, 2, 2, RGB565_WHITE);
    centerText(String(ceVersion()), 134, 2, RGB565_WHITE);
    centerText("PD2EMC & PD8JO, PU2TQF", 152, 1, C_ORANGE);
    centerText(line, 162, 1, C_DIM);
  } else {                                           // 3. text boot screen
    centerText("ESP32 MMDVM Hotspot", 30, 2, RGB565_WHITE);
    centerText("PD2EMC & PD8JO", 62, 2, C_ORANGE);
    centerText("Main contributor: PU2TQF", 84, 1, C_ORANGE);
    centerText(String(ceVersion()), 100, 2, RGB565_WHITE);
    centerText(String(BOARD.name), 124, 1, C_MUTED);
    centerText(line, 146, 1, C_DIM);
  }
  flush();
}

static void drawRecoveryScreen(const char *l1, const char *l2, const char *l3) {
  g->fillScreen(RGB565(60, 0, 0));
  centerText(TR("=== RECOVERY ==="), 20, 2, RGB565_WHITE);
  centerText(l1, 70, 2, RGB565_WHITE);
  centerText(l2, 110, 1, C_ORANGE);
  centerText(l3, 130, 1, C_MUTED);
  flush();
}

// Boot screen (4 s). Three presses of button 1 → confirmation → three presses → clear settings.
// Same behaviour as the OLED boot logo.
static void bootScreenWithRecovery() {
  const int PRESSES = 3;
  const unsigned long SHOW_MS = 4000, CONFIRM_MS = 5000;
  drawBootScreen(TR("Press 3x for recovery"));
  int presses = 0;
  unsigned long start = millis();
  while (millis() - start < SHOW_MS) {
    if (pollButton(button1) == 1 && ++presses >= PRESSES) {
      addLogMessage("[TFT] Recovery: triple-press detected, asking for confirm");
      drawRecoveryScreen(TR("Reset all settings?"), TR("Press 3x to confirm"), TR("Wait to cancel"));
      int confirms = 0;
      unsigned long cstart = millis();
      while (millis() - cstart < CONFIRM_MS) {
        if (pollButton(button1) == 1 && ++confirms >= PRESSES) {
          addLogMessage("[TFT] Recovery: confirmed - clearing NVS and rebooting");
          drawRecoveryScreen(TR("Clearing NVS..."), TR("Rebooting..."), "");
          preferences.begin("mmdvm", false);
          preferences.clear();
          preferences.end();
          delay(1500);
          setBacklight(0);
          ESP.restart();
        }
        vTaskDelay(pdMS_TO_TICKS(20));
      }
      addLogMessage("[TFT] Recovery: confirm timed out, continuing normal boot");
      drawBootScreen("");
      presses = 0;
      start = millis();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// State badge centred in the top bar (Pi-Star style). Returns its left x.
//   TX      = hotspot transmitting on RF (network traffic, e.g. a call on TG 91)
//   RX      = hotspot receiving the user's radio (RF → network)
//   NO MODEM = the modem gave no answer at init (not connected / wrong pins in Modem Settings)
//   IDLE    = connected, nobody talking;  OFFLINE = DMR enabled but not logged in
static int16_t drawStateBadge(bool live, bool fromRf, bool draw) {
  const char *state;
  uint16_t bg, fg;
  if (live && fromRf) {
    state = "RX";      bg = RGB565(40, 170, 80);   fg = RGB565_WHITE;
  } else if (live) {
    state = "TX";      bg = RGB565(230, 40, 40);   fg = RGB565_WHITE;
  } else if (mmdvmReady && !modemPresent) {
    state = TR("NO MODEM"); bg = RGB565(220, 50, 50);  fg = RGB565_WHITE;
  } else if (modeDmrEnabled && !dmrLoggedIn) {
    state = TR("OFFLINE"); bg = C_ORANGE;              fg = RGB565_BLACK;
  } else {
    state = TR("IDLE"); bg = RGB565(60, 75, 85);    fg = RGB565_WHITE;
  }
  int16_t w = (int16_t)tftCols(state) * 12 + 12;
  int16_t x = g->width() / 2 - w / 2;
  if (draw) {
    g->fillRoundRect(x, 2, w, 16, 4, bg);
    g->setTextSize(2);
    g->setTextColor(fg);
    g->setCursor(x + 6, 3);
    g->print(state);
  }
  return x;
}

// State for the badge on the normal screens: live call (network → TX, own radio → RX) or POCSAG (TX)
static void currentAirState(bool &live, bool &fromRf) {
  DmrCallInfo call = getDmrCallInfo();
  live = call.active || getPocsagTxInfo().active;
  fromRf = call.active && !call.fromNetwork;
}

// Top bar of the normal screens. withBadge = also show TX / IDLE / OFFLINE (status and system
// screens), so a call is visible while browsing.
static void drawHeader(const String &title, bool withBadge = false) {
  g->drawFastHLine(0, 20, g->width(), RGB565(30, 55, 70));   // page colour + divider, like the call screen
  int maxChars = 18;
  if (withBadge) {
    bool live, fromRf;
    currentAirState(live, fromRf);
    maxChars = max(1, (drawStateBadge(live, fromRf, true) - 12) / 12);
  }
  g->setTextColor(RGB565_WHITE);
  g->setTextSize(2);
  g->setCursor(6, 3);
  g->print(tftFit(title, maxChars));
  struct tm t;
  if (dmrPrivateTarget) {                // private call mode: "PRIV hh:mm" over the callsign, where the clock is
    String who = tftPrivacy ? String("K1ABC") : dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall) : String(dmrPrivateTarget);
    String top = "PRIV";
    if (getLocalTime(&t, 0)) {
      char buf[8];
      snprintf(buf, sizeof(buf), " %02d:%02d", t.tm_hour, t.tm_min);
      top += buf;
    }
    who = tftFit(who, 10);
    g->setTextSize(1);
    g->setTextColor(RGB565(225, 120, 230));
    g->setCursor(g->width() - 6 - tftCols(top) * 6, 2);
    g->print(top);
    g->setCursor(g->width() - 6 - tftCols(who) * 6, 11);
    g->print(who);
    return;
  }
  // Time (from NTP) right
  if (getLocalTime(&t, 0)) {
    char buf[6];
    snprintf(buf, sizeof(buf), "%02d:%02d", t.tm_hour, t.tm_min);
    g->setCursor(g->width() - 5 * 12 - 6, 3);
    g->print(buf);
  }
}

static void drawFooter() {
  if (footerDots >= 0) {                // five pages: where am I, for knob navigation
    const int n = 5, gap = 10;
    int x0 = g->width() / 2 - (n - 1) * gap / 2;
    for (int i = 0; i < n; i++)
      if (i == footerDots) g->fillCircle(x0 + i * gap, g->height() - 7, 3, C_GREEN);
      else g->fillCircle(x0 + i * gap, g->height() - 7, 2, RGB565(60, 80, 90));
  }
  g->setTextSize(1);
  g->setTextColor(C_DIM);
  g->setCursor(6, g->height() - 11);
  g->print(ceVersion());                  // the Community Edition release, as users report it
  drawBattery(g->width() - 6, g->height() - 11);
}

static void drawModeChip(int16_t &x, int16_t y, const char *name, bool on) {
  int16_t w = (int16_t)strlen(name) * 6 + 10;
  g->fillRoundRect(x, y, w, 14, 3, on ? RGB565(20, 70, 45) : C_BAR);
  g->setTextSize(1);
  g->setTextColor(on ? C_GREEN : C_DIM);
  g->setCursor(x + 5, y + 4);
  g->print(name);
  x += w + 4;
}

// Page 2: status
static void drawStatusPage() {
  g->fillScreen(C_BG);
  String title = shownCallsign();
  drawHeader(title, true);

  // DMR network
  g->setTextSize(1);
  g->setTextColor(C_MUTED);
  g->setCursor(6, 28);
  g->print(TR("DMR NETWORK"));
  g->setTextSize(2);
  g->setCursor(6, 40);
  if (!modeDmrEnabled) {
    g->setTextColor(C_DIM);
    g->print(TR("DMR off"));
  } else if (dmrLoggedIn) {
    g->setTextColor(C_GREEN);
    g->print(TR("CONNECTED"));
  } else {
    g->setTextColor(C_ORANGE);
    g->print(TR("connecting..."));
  }
  g->setTextSize(1);
  g->setTextColor(C_MUTED);
  g->setCursor(6, 60);
  g->print(dmrServer.substring(0, 50));

  // Modes
  int16_t x = 6;
  drawModeChip(x, 76, "DMR", modeDmrEnabled);
  drawModeChip(x, 76, "POCSAG", modePocsagEnabled);
  drawModeChip(x, 76, "DAPNET", dapnetEnabled);
  drawModeChip(x, 76, "YSF", modeYsfEnabled);
  drawModeChip(x, 76, "D-STAR", modeDstarEnabled);
  drawModeChip(x, 76, "MQTT", mqttEnabled);

  // WiFi
  g->setTextSize(1);
  g->setTextColor(C_MUTED);
  g->setCursor(6, 100);
  if (WiFi.status() == WL_CONNECTED) {
    g->print("WiFi " + (tftPrivacy ? String("MyWiFi") : WiFi.SSID()) + "  " + String(WiFi.RSSI()) + " dBm");
    g->setTextSize(2);
    g->setTextColor(RGB565_WHITE);
    g->setCursor(6, 114);
    g->print(tftPrivacy ? String("192.168.1.50") : WiFi.localIP().toString());
  } else {
    g->print(TR("WiFi not connected"));
    g->setTextSize(2);
    g->setTextColor(C_ORANGE);
    g->setCursor(6, 114);
    g->print("AP: " + WiFi.softAPIP().toString());
  }
  if (hotspotLocation.length()) {
    g->setTextSize(1);
    g->setTextColor(C_DIM);
    g->setCursor(6, 138);
    g->print(tftPrivacy ? String("Hometown") : hotspotLocation.substring(0, 50));
  }
  drawFooter();
  flush();
}

// Page 3: system
static void drawSystemPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("SYSTEM"), true);
  unsigned long up = millis() / 1000;
  char upBuf[24];
  snprintf(upBuf, sizeof(upBuf), "%lud %02lu:%02lu:%02lu", up / 86400, (up / 3600) % 24, (up / 60) % 60, up % 60);

  struct Row { const char *label; String value; };
  Row rows[] = {
    {TR("Board"),  String(BOARD.name)},
    {TR("Uptime"), String(upBuf)},
    {"Heap",     TRF("%s KB free (min %s KB)", String(ESP.getFreeHeap() / 1024), String(ESP.getMinFreeHeap() / 1024))},
    {"PSRAM",    TRF("%s KB free", String(ESP.getFreePsram() / 1024))},
    {TR("CPU temp"), String(temperatureRead(), 1) + " \xC2\xB0" "C"},
    {"MAC",      tftPrivacy ? String("AA:BB:CC:DD:EE:FF") : WiFi.macAddress()},
    {TR("Battery"), !BOARD.hasBattery ? String("-") : onUsb ? String(batteryVolts(), 2) + " V  USB"
                 : String(batteryVolts(), 2) + " V  " + String(batteryPercent(batteryAvg)) + "%" +
                   (batteryRemainingMin >= 0 ? "  ~" + String(batteryRemainingMin / 60) + "h" +
                    (batteryRemainingMin % 60 < 10 ? "0" : "") + String(batteryRemainingMin % 60) + " " + TR("left") : String(""))},
  };
  int16_t y = 28;
  for (const Row &r : rows) {
    g->setTextSize(1);
    g->setTextColor(C_MUTED);
    g->setCursor(6, y);
    g->print(r.label);
    g->setTextColor(RGB565_WHITE);
    g->setCursor(72, y);
    g->print(r.value);
    y += 16;
  }
  drawFooter();
  flush();
}

// --------------------------------- DMR call screen with world map ------------------------------
// Layout based on André's (Brazil) mockup, adapted to 320x170. Map + country positions: Natural Earth
// (public domain), generated into worldmap_data.h by tools/make_worldmap.py.

static const int16_t MAP_X = 4, MAP_Y = 26;
static const uint16_t C_GRID = RGB565(30, 55, 70);
static const uint16_t C_LAND = RGB565(70, 120, 135);

static void mapProject(float lat, float lon, float &x, float &y) {
  x = MAP_X + (lon + 180.0f) / 360.0f * WORLDMAP_W;
  y = MAP_Y + (WORLDMAP_LAT_TOP - lat) / (WORLDMAP_LAT_TOP - WORLDMAP_LAT_BOTTOM) * WORLDMAP_H;
}

static bool mapInside(float lat) {
  return lat <= WORLDMAP_LAT_TOP && lat >= WORLDMAP_LAT_BOTTOM;
}

static void drawWorldMap() {
  for (int lon = -180; lon <= 180; lon += 30) {
    float x, y; mapProject(0, lon, x, y);
    g->drawFastVLine((int16_t)x, MAP_Y, WORLDMAP_H, C_GRID);
  }
  for (int lat = 60; lat >= -60; lat -= 30) {
    float x, y; mapProject(lat, 0, x, y);
    g->drawFastHLine(MAP_X, (int16_t)y, WORLDMAP_W, C_GRID);
  }
  for (int row = 0; row < WORLDMAP_H; row++) {
    const uint8_t *bits = WORLDMAP_BITS + row * WORLDMAP_ROW_BYTES;
    int runStart = -1;
    for (int col = 0; col <= WORLDMAP_W; col++) {
      bool land = col < WORLDMAP_W && (bits[col >> 3] & (0x80 >> (col & 7)));
      if (land && runStart < 0) runStart = col;
      if (!land && runStart >= 0) {
        g->drawFastHLine(MAP_X + runStart, MAP_Y + row, col - runStart, C_LAND);
        runStart = -1;
      }
    }
  }
}

// Country name (from the DMR user database, same as the web flags) -> label point. Cached.
static bool findCountry(const String &name, float &lat, float &lon, const char **iso = nullptr) {
  static String cachedName;
  static int cachedIdx = -1;
  if (name.length() == 0) return false;
  if (name != cachedName) {
    cachedName = name;
    cachedIdx = -1;
    for (size_t i = 0; i < sizeof(WORLDMAP_COUNTRIES) / sizeof(WORLDMAP_COUNTRIES[0]); i++) {
      if (strcasecmp(WORLDMAP_COUNTRIES[i].name, name.c_str()) == 0) { cachedIdx = (int)i; break; }
    }
  }
  if (cachedIdx < 0) return false;
  lat = WORLDMAP_COUNTRIES[cachedIdx].lat10 / 10.0f;
  lon = WORLDMAP_COUNTRIES[cachedIdx].lon10 / 10.0f;
  if (iso) *iso = WORLDMAP_COUNTRIES[cachedIdx].iso;
  return true;
}

// Small country flag (flag-icons, MIT; generated into flags_data.h by tools/make_flags.py).
// RGB565 run-length encoded: [count][colour lo][colour hi]. Returns false if there is no flag.
static bool drawFlag(const char *iso, int16_t x, int16_t y) {
  if (!iso || !iso[0]) return false;
  const FlagEntry *f = nullptr;
  for (size_t i = 0; i < sizeof(FLAG_INDEX) / sizeof(FLAG_INDEX[0]); i++) {
    if (FLAG_INDEX[i].iso[0] == iso[0] && FLAG_INDEX[i].iso[1] == iso[1]) { f = &FLAG_INDEX[i]; break; }
  }
  if (!f) return false;
  int px = 0;
  for (uint32_t i = f->offset; i < f->offset + f->length && px < FLAG_W * FLAG_H; i += 3) {
    int run = FLAG_DATA[i];
    uint16_t colour = FLAG_DATA[i + 1] | (FLAG_DATA[i + 2] << 8);
    while (run > 0) {                                  // a run may continue on the next row
      int col = px % FLAG_W, row = px / FLAG_W;
      int n = min(run, FLAG_W - col);
      g->drawFastHLine(x + col, y + row, n, colour);
      px += n;
      run -= n;
    }
  }
  return true;
}

// Own position from the hotspot settings (Hotspot Config). 0.0 / 0.0 = not set.
static bool ownPosition(float &lat, float &lon) {
  lat = hotspotLatitude.toFloat();
  lon = hotspotLongitude.toFloat();
  return !(lat == 0.0f && lon == 0.0f);
}

// Dashed great-circle arc between two points
static void drawGreatCircle(float lat1, float lon1, float lat2, float lon2, uint16_t colour) {
  float va[3], vb[3];
  auto toVec = [](float lat, float lon, float v[3]) {
    float la = radians(lat), lo = radians(lon);
    v[0] = cosf(la) * cosf(lo); v[1] = cosf(la) * sinf(lo); v[2] = sinf(la);
  };
  toVec(lat1, lon1, va);
  toVec(lat2, lon2, vb);
  float omega = acosf(constrain(va[0] * vb[0] + va[1] * vb[1] + va[2] * vb[2], -1.0f, 1.0f));
  if (omega < 1e-4f) return;
  const int STEPS = 60;
  float px = 0, py = 0;
  for (int i = 0; i <= STEPS; i++) {
    float t = (float)i / STEPS;
    float s1 = sinf((1 - t) * omega) / sinf(omega), s2 = sinf(t * omega) / sinf(omega);
    float v[3] = {s1 * va[0] + s2 * vb[0], s1 * va[1] + s2 * vb[1], s1 * va[2] + s2 * vb[2]};
    float lat = degrees(asinf(constrain(v[2], -1.0f, 1.0f))), lon = degrees(atan2f(v[1], v[0]));
    float x, y;
    mapProject(constrain(lat, WORLDMAP_LAT_BOTTOM, WORLDMAP_LAT_TOP), lon, x, y);
    if (i > 0 && (i / 3) % 2 == 0 && fabsf(x - px) < WORLDMAP_W / 2)   // dashes; skip date-line jump
      g->drawLine((int16_t)px, (int16_t)py, (int16_t)x, (int16_t)y, colour);
    px = x; py = y;
  }
}

// Print text cut to maxChars (fixed 6 px font * size)
static void printFit(const String &text, int16_t x, int16_t y, uint8_t size, uint16_t colour, int maxChars) {
  g->setTextSize(size);
  g->setTextColor(colour);
  g->setCursor(x, y);
  g->print(tftFit(text, maxChars));
}

// What the call screen shows: a live call, the last heard station, or "listening" (nothing yet)
struct CallView {
  bool     live;          // true = someone is talking now (bright, pulsing dot)
  bool     fromRf;        // live call from the user's own radio (RX) instead of the network (TX)
  bool     empty;         // true = no call since boot (map + own position + status only)
  String   callsign, name, city, state, country;
  uint32_t talkgroup;
  uint8_t  slot;
  bool     groupCall;
  String   bottomLine;    // duration (live) or "LAST HEARD hh:mm"
};

static void drawCallView(const CallView &v, int pulse) {
  g->fillScreen(C_BG);

  // Top bar (page colour + divider): own callsign, state badge (TX / IDLE / OFFLINE, Pi-Star style), battery
  g->drawFastHLine(0, 20, g->width(), C_GRID);
  String station = shownCallsign();
  station.toUpperCase();
  int16_t badgeX = drawStateBadge(v.live, v.fromRf, true);
  printFit(station, 6, 3, 2, RGB565_WHITE, max(1, (badgeX - 12) / 12));   // never under the badge
  int16_t batteryLeft = drawBattery(g->width() - 6, 7);
  drawStatusIcons(batteryLeft - 6, 3);

  // Map, own position (green), caller country (orange; pulsing only when live), arc
  drawWorldMap();
  float oLat, oLon, cLat, cLon, ox, oy, cx, cy;
  bool haveOwn = ownPosition(oLat, oLon) && mapInside(oLat);
  const char *callerIso = nullptr;
  bool haveCaller = !v.empty && findCountry(v.country, cLat, cLon, &callerIso) && mapInside(cLat);
  uint16_t accent = v.live ? C_ORANGE : RGB565(180, 140, 60);
  if (haveOwn && haveCaller) drawGreatCircle(oLat, oLon, cLat, cLon, accent);
  if (haveOwn) {
    mapProject(oLat, oLon, ox, oy);
    g->fillCircle((int16_t)ox, (int16_t)oy, 3, C_GREEN);
  }
  if (haveCaller) {
    mapProject(cLat, cLon, cx, cy);
    if (v.live) g->drawCircle((int16_t)cx, (int16_t)cy, 4 + pulse, RGB565(120, 90, 30));
    g->fillCircle((int16_t)cx, (int16_t)cy, 3, accent);
  }

  if (dmrPrivateTarget) {                       // private call mode: a small marker on the map
    String chip = "PRIV " + (tftPrivacy ? String("K1ABC") : dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall)
                                                                                   : String(dmrPrivateTarget));
    chip = tftFit(chip, 15);
    g->fillRoundRect(6, 24, tftCols(chip) * 6 + 8, 12, 3, RGB565(70, 25, 75));
    printFit(chip, 10, 26, 1, RGB565(225, 120, 230), 15);
  }

  // Under the map: network + mode, talkgroup + slot (or connection state when empty)
  String net = dmrServer;
  net.toLowerCase();
  net = (net.indexOf("brandmeister") >= 0) ? String("BRANDMEISTER - DMR")
      : (net.indexOf("tgif") >= 0)       ? String("TGIF - DMR")
                                         : String("DMR - ") + dmrServer;
  printFit(net, 6, 110, 1, C_MUTED, 31);
  if (v.empty) {
    bool connected = modeDmrEnabled && dmrLoggedIn;
    printFit(!modeDmrEnabled ? TR("DMR off") : (connected ? TR("CONNECTED") : TR("connecting...")),
             6, 126, 2, connected ? C_GREEN : C_ORANGE, 15);
  } else {
    String route;
    if (v.talkgroup) route = String(v.groupCall ? "TG " : "PRIV ") + String(v.talkgroup);
    if (v.slot) route += (route.length() ? "  TS" : "TS") + String(v.slot);
    printFit(route, 6, 126, 2, accent, 15);
    // Country flag at a fixed spot near the right of the map, with some room before the panel
    // (skipped if the TG text is too long)
    int16_t flagX = MAP_X + WORLDMAP_W - FLAG_W - 6;
    int16_t routeEnd = 6 + (int16_t)min((int)route.length(), 15) * 12;
    if (callerIso && routeEnd + 8 <= flagX) drawFlag(callerIso, flagX, 125);
  }

  // Right: caller panel
  g->fillRoundRect(196, 26, 120, 124, 6, C_BAR);
  if (v.empty) {
    printFit(TR("LISTENING"), 202, 34, 2, C_MUTED, 9);
    printFit(TR("Waiting for"), 202, 66, 1, C_DIM, 18);
    printFit(TR("the first call"), 202, 78, 1, C_DIM, 18);
  } else {
    uint16_t main = v.live ? C_GREEN : RGB565(150, 200, 165);
    uint16_t text = v.live ? RGB565_WHITE : C_MUTED;
    printFit(v.callsign, 202, 34, v.callsign.length() <= 6 ? 3 : 2, main, v.callsign.length() <= 6 ? 6 : 9);
    printFit(v.name, 202, 66, 2, text, 9);
    printFit(v.city, 202, 92, 1, C_MUTED, 18);
    printFit(v.state, 202, 104, 1, C_MUTED, 18);
    printFit(v.country, 202, 116, 1, C_MUTED, 18);
    printFit(v.bottomLine, 202, 136, 1, v.live ? C_GREEN : C_DIM, 18);
  }

  // Footer: network and the talkgroup linked from this hotspot (credits: boot screen, web, "about")
  extern String dmrServer;
  String foot = dmrNetworkName(dmrNetStats.server.length() ? dmrNetStats.server : dmrServer);
  if (dmrLinkedTg[2]) foot += "  -  " + TRF("TG %s linked", String(dmrLinkedTg[2]));
  printFit(foot, 6, g->height() - 11, 1, C_DIM, footerDots >= 0 ? 40 : 50);
  if (footerDots >= 0) {                        // page indicator, right side (the left is the network)
    for (int i = 0; i < 5; i++) {
      int x = g->width() - 50 + i * 10;
      if (i == footerDots) g->fillCircle(x, g->height() - 7, 3, C_GREEN);
      else g->fillCircle(x, g->height() - 7, 2, RGB565(60, 80, 90));
    }
  }
  footerDots = -1;
  flush();
}

// Live call
static void drawCallScreen(const DmrCallInfo &call, int pulse) {
  CallView v;
  v.live = true; v.empty = false; v.fromRf = !call.fromNetwork;
  v.callsign = call.callsign.length() ? call.callsign : call.id;
  v.name = call.name; v.city = call.city; v.state = call.state; v.country = call.country;
  v.talkgroup = call.talkgroup; v.slot = call.slot; v.groupCall = call.groupCall;
  unsigned long secs = (millis() - call.startMillis) / 1000;
  char dur[12];
  snprintf(dur, sizeof(dur), "%lu:%02lu", secs / 60, secs % 60);
  v.bottomLine = dur;
  drawCallView(v, pulse);
}

// Main screen when nobody is talking: last heard station from the call history
static void drawLastHeardPage() {
  DmrLastHeard h = getDmrLastHeard();
  CallView v;
  v.live = false; v.fromRf = false; v.empty = !h.valid;
  v.talkgroup = 0; v.slot = 0; v.groupCall = true;
  if (h.valid) {
    v.callsign = h.callsign; v.name = h.name; v.city = h.city; v.state = h.state; v.country = h.country;
    v.talkgroup = h.talkgroup; v.slot = h.slot; v.groupCall = h.groupCall;
    v.bottomLine = TRF("LAST HEARD %s", h.time.substring(0, 5));
    if (!h.fromNetwork && h.berX10 >= 0)          // own RF call: time + bit error rate
      v.bottomLine = "RF " + h.time.substring(0, 5) + " BER " + String(h.berX10 / 10) + "." + String(h.berX10 % 10) + "%";
  }
  drawCallView(v, 0);
}

static String agoText(uint32_t secs) {
  if (secs < 60)    return String(secs) + "s";
  if (secs < 3600)  return String(secs / 60) + "m";
  if (secs < 86400) return String(secs / 3600) + "h";
  return String(secs / 86400) + "d";
}

// Page 1: recent calls (history list, on-device version of the web "Last 15 Calls")
static void drawRecentCallsPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("RECENT"), true);   // "RECENT CALLS" gets cut off by the TX/RX badge

  // 5 rows in text size 2 (fewer but readable from a distance):
  //   callsign | first name | TG (right-aligned) | age (right-aligned)
  // Columns are placed from both ends, the name gets whatever is left (long TG / ID → shorter name).
  const int16_t CW = 12;                         // character width at text size 2
  DmrLastHeard rows[5];
  int count = getDmrCallHistoryList(rows, 5);
  if (count == 0) {
    centerText(TR("No calls yet"), 80, 2, C_MUTED);
  } else {
    int16_t y = 26;
    for (int i = 0; i < count; i++) {
      const DmrLastHeard &r = rows[i];
      uint16_t colour = r.fromNetwork ? C_GREEN : C_ORANGE;

      String cs = r.callsign.length() ? r.callsign : r.id;
      if (cs.length() > 7) cs = cs.substring(0, 7);
      printFit(cs, 6, y, 2, colour, 7);                // x 6..90

      // Flag in a fixed column after the callsign (same flags as the call screen; country comes from
      // the DMR database, or from the callsign prefix when the database has none)
      float fLat, fLon;
      const char *iso = nullptr;
      if (findCountry(r.country, fLat, fLon, &iso)) drawFlag(iso, 96, y - 1);   // 24x18, x 96..120

      // Age in a fixed 3-character column ("5s".."59s", "1m".."59m", "1h".."23h", "1d".."99d"),
      // right-aligned inside it, so the TG column does not shift between "1m" and "36s"
      String ago = r.secondsAgo >= 100UL * 86400UL ? String("99d") : agoText(r.secondsAgo);
      int16_t ageCol = g->width() - 6 - 3 * CW;
      printFit(ago, ageCol + (3 - (int16_t)ago.length()) * CW, y, 2, C_DIM, 3);

      String tg = String(r.groupCall ? "TG" : "PV") + String(r.talkgroup);
      int16_t tgX = ageCol - CW - (int16_t)tg.length() * CW;
      printFit(tg, tgX, y, 2, C_MUTED, 9);

      // First name only (database names are "First Last"), in the gap between callsign and TG
      String name = r.name;
      name.trim();
      int sp = name.indexOf(' ');
      if (sp > 0) name = name.substring(0, sp);
      const int16_t nameX = 96 + FLAG_W + 6;          // aligned column after the flag (x 126)
      int maxName = (tgX - CW - nameX) / CW;
      if (name.length() && maxName >= 3)
        printFit(name, nameX, y, 2, RGB565_WHITE, maxName);
      y += 26;
    }
  }
  drawFooter();
  flush();
}

// Page 4: favourite talkgroups. Choose mode (from the knob menu): turn moves, push links, hold leaves.
static bool tgSelectMode = false;
static int tgSel = 0;
static unsigned long tgSelectMs = 0;

static void drawTalkgroupsPage() {
  g->fillScreen(C_BG);
  drawHeader(tgSelectMode ? TR("CHOOSE TG") : TR("TG LIST"), true);
  const int rows = 7, rowH = 16;
  if (dmrFavoriteCount == 0) {
    centerText(TR("No favourites yet"), 70, 1, C_MUTED);
    centerText(TR("Add them on the web page (DMR)"), 90, 1, C_DIM);
  } else {
    int first = tgSel >= rows ? tgSel - rows + 1 : 0;
    for (int i = first; i < dmrFavoriteCount && i < first + rows; i++) {
      int16_t y = 26 + (i - first) * rowH;
      bool sel = tgSelectMode && i == tgSel;
      bool linked = dmrFavorites[i].tg == dmrLinkedTg[2];
      if (sel) g->fillRoundRect(2, y - 3, g->width() - 4, rowH, 3, C_BAR);
      g->fillCircle(10, y + 4, 3, linked ? C_GREEN : C_ICON_OFF);
      printFit("TG " + String(dmrFavorites[i].tg), 20, y, 1, sel ? RGB565_WHITE : C_ORANGE, 10);
      printFit(dmrFavorites[i].name, 90, y, 1, sel ? RGB565_WHITE : C_MUTED, 36);
    }
  }
  centerText(tgSelectMode ? TR("turn: move   push: link   hold: back") : TR("push: menu"),
             g->height() - 26, 1, C_DIM);
  drawFooter();
  flush();
}

// ------------------------------------- POCSAG / progress ---------------------------------------

static void drawPocsagScreen(const PocsagTxInfo &pg) {
  g->fillScreen(C_BG);
  drawHeader("POCSAG TX");
  printFit("RIC " + pg.ric, 6, 30, 2, C_ORANGE, 25);
  // Message wrapped over up to 5 lines of 26 characters (size 2)
  for (int line = 0; line < 5; line++) {
    int from = line * 26;
    if (from >= (int)pg.message.length()) break;
    printFit(pg.message.substring(from, from + 26), 6, 56 + line * 18, 2, RGB565_WHITE, 26);
  }
  drawFooter();
  flush();
}

static void drawProgressScreen(const char *title, int percent, const char *note) {
  g->fillScreen(C_BG);
  drawHeader(title);
  percent = constrain(percent, 0, 100);
  centerText(String(percent) + "%", 50, 4, RGB565_WHITE);
  g->drawRoundRect(20, 100, g->width() - 40, 18, 4, C_MUTED);
  g->fillRoundRect(22, 102, (g->width() - 44) * percent / 100, 14, 3, C_GREEN);
  centerText(note, 130, 1, C_MUTED);
  drawFooter();
  flush();
}

static void drawMessageScreen(const char *title, const char *l1, const char *l2) {
  g->fillScreen(C_BG);
  drawHeader(title);
  centerText(l1, 60, 2, RGB565_WHITE);
  centerText(l2, 96, 1, C_MUTED);
  drawFooter();
  flush();
}

// System messages (updates, downloads, reboot) always come first: the device is busy.
static char notifyTitle[24], notifyL1[40], notifyL2[40];
static volatile unsigned long notifyUntil = 0;

void tftNotify(const char *title, const char *line1, const char *line2, uint32_t ms) {
  strlcpy(notifyTitle, tftTr(title), sizeof(notifyTitle));   // in the screen language of this moment
  strlcpy(notifyL1, tftTr(line1), sizeof(notifyL1));
  strlcpy(notifyL2, tftTr(line2), sizeof(notifyL2));
  notifyUntil = millis() + ms;
}

static bool drawSystemMessageScreen() {
  applyBootLogoReload();
  if (arduinoOtaUpdateActive) {
    drawProgressScreen("ARDUINO OTA", arduinoOtaProgress, TR("Do not power off"));
    return true;
  }
  if (modemFirmwareUpdateActive || espFirmwareUpdateActive) {
    bool modem = modemFirmwareUpdateActive;
    drawProgressScreen(modem ? TR("MODEM UPDATE") : TR("ESP32 UPDATE"),
                       modem ? modemFirmwareUpdateProgress : espFirmwareUpdateProgress, TR("Do not power off"));
    return true;
  }
  if (csvDownloadActive || sqliteDownloadActive) {
    drawProgressScreen(TR("DATABASE"), csvDownloadActive ? csvDownloadProgress : sqliteDownloadProgress,
                       TR("Downloading DMR user database"));
    return true;
  }
  if (rebootPending) {
    drawMessageScreen(TR("SYSTEM"), TR("Rebooting..."), "");
    return true;
  }
  if (firmwareReadyMessageActive) {
    drawMessageScreen(TR("FIRMWARE"), TR("Firmware ready"), TR("Reboot to install"));
    return true;
  }
  if (bootPreviewUntil) {                      // new boot screen from the web interface: show it
    if ((long)(bootPreviewUntil - millis()) > 0) {
      drawBootScreen("");
      return true;
    }
    bootPreviewUntil = 0;
  }
  if (notifyUntil && (long)(notifyUntil - millis()) > 0) {
    drawMessageScreen(notifyTitle, notifyL1, notifyL2);
    return true;
  }
  notifyUntil = 0;
  return false;
}

// End the on-screen display of finished calls / pages (the OLED task does this on OLED boards)
static void expireActivity() {
  PocsagTxInfo pg = getPocsagTxInfo();
  if (pg.active && pg.displayUntil > 0 && millis() > pg.displayUntil) clearPocsagTxDisplay();
  DmrCallInfo call = getDmrCallInfo();
  if (call.active && call.displayUntil > 0 && millis() > call.displayUntil) clearDmrTxUserInfo();
}

// Voice activity takes over the screen in automatic mode: POCSAG page, then live DMR call.
static bool drawVoiceActivityScreen(int pulse) {
  expireActivity();
  PocsagTxInfo pg = getPocsagTxInfo();
  if (pg.active) {
    drawPocsagScreen(pg);
    return true;
  }
  DmrCallInfo call = getDmrCallInfo();
  if (call.active) {
    drawCallScreen(call, pulse);
    return true;
  }
  return false;
}

// ---- Knob menu ----------------------------------------------------------------------------------
// The commercial pocket hotspot has only the power switch and the rotary knob (turn + push), so
// everything is reachable from here: push opens the menu, turn moves, push confirms, hold goes back.
// The list is built each time: "Link TG <heard>" only shows when there is a talkgroup to link.
enum MenuItem : uint8_t { MI_LINK_HEARD, MI_TALKGROUPS, MI_PRIV_CANCEL, MI_UNLINK, MI_WIFI, MI_QR, MI_TODAY, MI_RADIO,
                          MI_BRIGHTNESS, MI_SCREEN_OFF, MI_TIMEOUT, MI_BATSAVER, MI_ROTATE, MI_LANG, MI_CWID,
                          MI_UPDATE, MI_CREDITS, MI_RESTART, MI_BACK, MI_COUNT };
enum SubPage : uint8_t { SUB_NONE, SUB_QR, SUB_WIFI, SUB_TODAY, SUB_RADIO, SUB_UPDATE, SUB_CREDITS, SUB_TG };
static bool menuMode = false;
static int menuSel = 0;                 // index in the list below
static unsigned long menuMs = 0;
static bool restartArmed = false;       // restart needs a second push
static bool updateArmed = false;        // install needs a second push
static uint8_t subPage = SUB_NONE;
static uint8_t menuItems[MI_COUNT];
static int menuCount = 0;
static uint32_t heardTg = 0;            // talkgroup offered by "Link TG", 0 = none
static String heardCall;
extern uint8_t tftScreenTimeoutMin;
extern bool tftBatterySaver;
static const uint8_t TIMEOUT_STEPS[] = {0, 1, 5, 15, 30};

static void menuBuild() {
  heardTg = 0; heardCall = "";
  DmrCallInfo call = getDmrCallInfo();
  if (call.active && call.groupCall && call.talkgroup) {
    heardTg = call.talkgroup; heardCall = call.callsign.length() ? call.callsign : call.id;
  } else {
    DmrLastHeard h = getDmrLastHeard();
    if (h.valid && h.groupCall && h.talkgroup) { heardTg = h.talkgroup; heardCall = h.callsign; }
  }
  if (heardTg == dmrLinkedTg[2] || heardTg >= 4000 && heardTg <= 5000) heardTg = 0;   // linked already / control IDs
  menuCount = 0;
  for (int i = 0; i < MI_COUNT; i++) {
    if (i == MI_LINK_HEARD && !heardTg) continue;
    if (i == MI_BATSAVER && !BOARD.hasBattery) continue;
    if (i == MI_PRIV_CANCEL && !dmrPrivateTarget) continue;
    menuItems[menuCount++] = i;
  }
  if (menuSel >= menuCount) menuSel = menuCount - 1;
}

static int menuIndexOf(uint8_t item) {
  for (int i = 0; i < menuCount; i++) if (menuItems[i] == item) return i;
  return 0;
}

static String menuLabel(uint8_t item) {
  extern bool tftFlip;
  static const char *const LEVEL[] = {TFT_N("high"), TFT_N("medium"), TFT_N("low"), TFT_N("off")};
  switch (item) {
    case MI_LINK_HEARD: return TRF("Link TG %s", String(heardTg)) + (heardCall.length() ? " (" + heardCall + ")" : String(""));
    case MI_TALKGROUPS: return TR("Talkgroups");
    case MI_PRIV_CANCEL: return TRF("Cancel private call %s", tftPrivacy ? String("K1ABC")
                                    : dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall) : String(dmrPrivateTarget));
    case MI_UNLINK:     return dmrLinkedTg[2] ? TRF("Disconnect TG %s (4000)", String(dmrLinkedTg[2]))
                                              : String(TR("Disconnect TG (4000)"));
    case MI_WIFI:       return TR("Wi-Fi networks");
    case MI_QR:         return TR("Web page (QR code)");
    case MI_TODAY:      return TR("Today");
    case MI_RADIO:      return TR("Radio setup");
    case MI_BRIGHTNESS: return TRF("Brightness: %s", TR(LEVEL[min(brightnessStep, 3)]));
    case MI_SCREEN_OFF: return TR("Screen off");
    case MI_TIMEOUT:    return tftScreenTimeoutMin ? TRF("Screen timeout: %s min", String(tftScreenTimeoutMin))
                                                   : String(TR("Screen timeout: never"));
    case MI_BATSAVER:   return TRF("Battery saver: %s", TR(tftBatterySaver ? TFT_N("on") : TFT_N("off")));
    case MI_ROTATE:     return TRF("Rotate screen: %s", tftFlip ? String("180\xC2\xB0") : String(TR("normal")));
    case MI_LANG:       return tftLang ? TRF("Language: %s", TFT_LANG_NAME[tftLang]) + " (Language)"
                                       : String("Language: English");
    case MI_CWID:       return TR("Send CW ID");
    case MI_UPDATE:     return ceUpdateState() == CEU_AVAILABLE ? TRF("Firmware update: %s ready", ceUpdateLatest())
                                                                : String(TR("Firmware update"));
    case MI_CREDITS:    return TR("Credits");
    case MI_RESTART:    return restartArmed ? TR("Push again to restart") : TR("Restart hotspot");
    default:            return TR("Back");
  }
}

static void drawMenuPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("MENU"), true);
  const int rowH = 19, rows = 6;
  int first = max(0, min(menuSel - rows / 2, menuCount - rows));
  for (int i = first; i < first + rows && i < menuCount; i++) {
    uint8_t item = menuItems[i];
    int16_t y = 28 + (i - first) * rowH;
    bool sel = i == menuSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 12, rowH, 3, C_BAR);
    uint16_t c = sel ? RGB565_WHITE : C_MUTED;
    if (!sel && (item == MI_UNLINK || item == MI_RESTART || item == MI_PRIV_CANCEL)) c = C_ORANGE;
    if (!sel && (item == MI_LINK_HEARD || (item == MI_UPDATE && ceUpdateState() == CEU_AVAILABLE))) c = C_GREEN;
    if (item == MI_RESTART && restartArmed) c = RGB565_RED;
    printFit(menuLabel(item), 12, y, 1, c, 48);
  }
  if (menuCount > rows) {                                   // scrollbar
    int track = g->height() - 60;
    int barH = max(10, track * rows / menuCount);
    int barY = 24 + (track - barH) * first / (menuCount - rows);
    g->fillRoundRect(g->width() - 6, 24, 3, track, 1, RGB565(30, 50, 60));
    g->fillRoundRect(g->width() - 6, barY, 3, barH, 1, C_GREEN);
  }
  centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Web page QR code: point the phone camera at the screen, no IP to type ----------------
static uint8_t qrBits[57 * 57 / 8 + 1];
static int qrSize = 0;
static void qrCapture(esp_qrcode_handle_t q) {
  qrSize = esp_qrcode_get_size(q);
  memset(qrBits, 0, sizeof(qrBits));
  for (int y = 0; y < qrSize; y++)
    for (int x = 0; x < qrSize; x++)
      if (esp_qrcode_get_module(q, x, y)) { int k = y * qrSize + x; qrBits[k >> 3] |= 1 << (k & 7); }
}

static void drawQrPage() {
  extern String mdnsHostname;
  bool ap = !(WiFi.getMode() & WIFI_MODE_STA) || WiFi.status() != WL_CONNECTED;
  String ip = tftPrivacy ? String("192.168.1.50") : (ap ? WiFi.softAPIP() : WiFi.localIP()).toString();
  String url = "http://" + ip + "/";
  esp_qrcode_config_t cfg = ESP_QRCODE_CONFIG_DEFAULT();
  cfg.display_func = qrCapture;
  cfg.max_qrcode_version = 10;
  qrSize = 0;
  esp_qrcode_generate(&cfg, url.c_str());
  g->fillScreen(C_BG);
  drawHeader(TR("WEB PAGE"), false);
  if (qrSize > 0) {
    int scale = min(4, 130 / (qrSize + 4));
    int side = (qrSize + 4) * scale, x0 = 8, y0 = 26;
    g->fillRect(x0, y0, side, side, RGB565_WHITE);
    for (int y = 0; y < qrSize; y++)
      for (int x = 0; x < qrSize; x++) {
        int k = y * qrSize + x;
        if (qrBits[k >> 3] & (1 << (k & 7))) g->fillRect(x0 + (x + 2) * scale, y0 + (y + 2) * scale, scale, scale, RGB565_BLACK);
      }
    int tx = x0 + side + 12;
    g->setTextSize(1); g->setTextColor(C_MUTED);
    g->setCursor(tx, 36); g->print(TR("Scan with the phone"));
    g->setCursor(tx, 48); g->print(TR("camera to open the"));
    g->setCursor(tx, 60); g->print(TR("dashboard:"));
    g->setTextColor(C_GREEN); g->setCursor(tx, 80); g->print(ip);
    g->setTextColor(C_DIM); g->setCursor(tx, 96);
    g->print(tftPrivacy ? String("hotspot.local") : mdnsHostname + ".local");
    if (ap) { g->setTextColor(C_ORANGE); g->setCursor(tx, 112); g->print(TR("Join its Wi-Fi first")); }
  }
  centerText(TR("push: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Wi-Fi networks (knob only) -----------------------------------------------------------------
// Saved list: the saved slots with the signal from a scan; push connects. Its last row opens the
// search: every network in range, strongest first. Picking one that is saved connects to that
// slot; an open one is tried at once; one with a password opens an on-screen keyboard (turn walks
// the keys, push types). A network that connects is saved in a free slot (same name: new password),
// so it is on the saved list from then on. Requested by users of the pocket hotspot.
extern String wifiSlotSsid[WIFI_SLOT_COUNT];
extern String wifiSlotLabel[WIFI_SLOT_COUNT];
enum WifiView : uint8_t { WV_SAVED, WV_SCAN, WV_KEYS, WV_TRYING };
static uint8_t wifiView = WV_SAVED;
static int wifiSel = 0;                      // saved list: index among the saved slots, n = "Search"
static int8_t wifiRssi[WIFI_SLOT_COUNT];     // 0 = not seen in the scan
static bool wifiScanning = false;
static int wifiConnecting = -1;              // slot being tried, -1 = none
static unsigned long wifiConnectMs = 0;

struct ScanNet { char ssid[33]; int8_t rssi; bool open; int8_t slot; };
static const int SCAN_MAX = 16;
static ScanNet scanNets[SCAN_MAX];
static int scanCount = 0;                    // -1 = never scanned
static int scanSel = 0;                      // index in scanNets, scanCount = "Search again"
static const int LIST_ROWS = 6;              // rows that fit between header and hint

static char kbSsid[33];                      // network the password is for
static char kbText[65];                      // WPA2 passphrase: up to 63 characters
static uint8_t kbLen = 0;
static int kbSel = 0;
static uint8_t kbMode = 0;                   // 0 = abc, 1 = ABC, 2 = symbols
static bool kbHide = false;
static unsigned long tryStartMs = 0;
static bool tryFailed = false;               // keyboard shows "did not connect"
static bool kbTooShort = false;              // OK with less than 8 characters (WPA minimum)
static bool tryWasOpen = false;              // the network being tried has no password

static int wifiSaved(int *slots) {
  int n = 0;
  for (int i = 0; i < WIFI_SLOT_COUNT; i++) if (wifiSlotUsed(wifiSlotSsid[i])) slots[n++] = i;
  return n;
}

static const char *const DEMO_NETS[] = {"MyWiFi", "Phone hotspot", "Office", "Club", "Cottage", "Car",
                                        "Cafe guest", "Library", "Neighbour", "Hotel", "Airport", "Station"};

static String wifiShownName(int slot, int idx) {
  if (tftPrivacy) return DEMO_NETS[idx % 6];
  return wifiSlotLabel[slot].length() ? wifiSlotLabel[slot] + " (" + wifiSlotSsid[slot] + ")" : wifiSlotSsid[slot];
}

static String scanShownName(int i) {
  if (tftPrivacy) return scanNets[i].slot >= 0 ? DEMO_NETS[scanNets[i].slot % 6] : DEMO_NETS[6 + i % 6];
  return scanNets[i].ssid;
}

static void wifiStartScan() {
  memset(wifiRssi, 0, sizeof(wifiRssi));
  wifiScanning = WiFi.scanNetworks(true /* async */, false) == WIFI_SCAN_RUNNING;
}

static bool wifiPollScan() {                 // true when results arrived
  if (!wifiScanning) return false;
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) return false;
  wifiScanning = false;
  scanCount = 0;
  for (int k = 0; k < n; k++) {
    String ssid = WiFi.SSID(k);
    int8_t rssi = WiFi.RSSI(k);
    for (int i = 0; i < WIFI_SLOT_COUNT; i++)
      if (wifiSlotUsed(wifiSlotSsid[i]) && ssid == wifiSlotSsid[i] && (wifiRssi[i] == 0 || rssi > wifiRssi[i]))
        wifiRssi[i] = rssi;
    if (!ssid.length()) continue;                       // hidden network: no name to show or join
    int at = -1;
    for (int j = 0; j < scanCount; j++) if (ssid == scanNets[j].ssid) at = j;
    if (at >= 0) { if (rssi > scanNets[at].rssi) scanNets[at].rssi = rssi; continue; }   // same name, other AP
    if (scanCount == SCAN_MAX) {                        // full: keep the strongest
      int weakest = 0;
      for (int j = 1; j < SCAN_MAX; j++) if (scanNets[j].rssi < scanNets[weakest].rssi) weakest = j;
      if (rssi <= scanNets[weakest].rssi) continue;
      at = weakest;
    } else {
      at = scanCount++;
    }
    strlcpy(scanNets[at].ssid, ssid.c_str(), sizeof(scanNets[at].ssid));
    scanNets[at].rssi = rssi;
    scanNets[at].open = WiFi.encryptionType(k) == WIFI_AUTH_OPEN;
    scanNets[at].slot = -1;
    for (int i = 0; i < WIFI_SLOT_COUNT; i++) if (wifiSlotUsed(wifiSlotSsid[i]) && ssid == wifiSlotSsid[i]) scanNets[at].slot = i;
  }
  for (int a = 1; a < scanCount; a++)                   // strongest first
    for (int b = a; b > 0 && scanNets[b].rssi > scanNets[b - 1].rssi; b--) {
      ScanNet t = scanNets[b]; scanNets[b] = scanNets[b - 1]; scanNets[b - 1] = t;
    }
  WiFi.scanDelete();
  return true;
}

static void iconSignal(int16_t x, int16_t y, int8_t rssi) {   // 4 bars, 13 x 10
  int bars = rssi >= -55 ? 4 : rssi >= -67 ? 3 : rssi >= -78 ? 2 : rssi ? 1 : 0;
  for (int i = 0; i < 4; i++)
    g->fillRect(x + i * 3, y + 9 - (i + 1) * 2 - 1, 2, (i + 1) * 2 + 1, i < bars ? C_GREEN : C_ICON_OFF);
}

static void iconLock(int16_t x, int16_t y, uint16_t c) {      // padlock, 7 x 9
  g->drawRoundRect(x + 1, y, 5, 6, 2, c);
  g->fillRect(x, y + 4, 7, 5, c);
}

static int listTop(int sel, int count) {     // first row shown so that the selection is visible
  int top = sel - LIST_ROWS + 2;
  if (top > count - LIST_ROWS) top = count - LIST_ROWS;
  return top < 0 ? 0 : top;
}

static void drawWifiSaved() {
  int slots[WIFI_SLOT_COUNT];
  int n = wifiSaved(slots);
  g->fillScreen(C_BG);
  drawHeader(TR("WI-FI"), true);
  bool sta = WiFi.status() == WL_CONNECTED;
  int rows = n + 1, top = listTop(wifiSel, rows);
  for (int i = top; i < rows && i < top + LIST_ROWS; i++) {
    int16_t y = 28 + (i - top) * 18;
    bool sel = i == wifiSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 18, 3, C_BAR);
    if (i == n) {                                       // last row: search
      g->drawCircle(10, y + 2, 3, C_ORANGE);
      g->drawLine(12, y + 5, 15, y + 8, C_ORANGE);
      printFit(n ? TR("Search for networks...") : TR("No saved networks: search..."), 20, y, 1, sel ? RGB565_WHITE : C_ORANGE, 40);
      continue;
    }
    int s = slots[i];
    bool cur = sta && WiFi.SSID() == wifiSlotSsid[s];
    g->fillCircle(10, y + 3, 3, cur ? C_GREEN : C_ICON_OFF);
    printFit(wifiShownName(s, i), 20, y, 1, sel ? RGB565_WHITE : C_MUTED, 34);
    String sig = wifiConnecting == s ? String(TR("connecting")) : wifiScanning ? String("...")
               : wifiRssi[s] ? String(wifiRssi[s]) + " dBm" : String(TR("not seen"));
    printFit(sig, 236, y, 1, wifiConnecting == s ? C_ORANGE : wifiRssi[s] ? C_GREEN : C_DIM, 14);
  }
  String hint = wifiSel == n ? TR("push: search   hold: back") : TR("turn: move   push: connect   hold: back");
  if (wifiSwitchResult == 2 && wifiConnecting < 0) hint = TR("did not connect: back to the usual order");
  centerText(hint, g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawWifiScan() {
  g->fillScreen(C_BG);
  drawHeader(TR("NETWORKS"), true);
  if (wifiScanning || scanCount < 0) {
    centerText(TR("Searching..."), 70, 2, C_ORANGE);
    centerText(TR("a few seconds"), 96, 1, C_DIM);
  } else {
    int rows = scanCount + 1, top = listTop(scanSel, rows);
    bool sta = WiFi.status() == WL_CONNECTED;
    for (int i = top; i < rows && i < top + LIST_ROWS; i++) {
      int16_t y = 28 + (i - top) * 18;
      bool sel = i == scanSel;
      if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 18, 3, C_BAR);
      if (i == scanCount) {
        printFit(scanCount ? TR("Search again") : TR("Nothing found: search again"), 20, y, 1, sel ? RGB565_WHITE : C_ORANGE, 40);
        continue;
      }
      const ScanNet &w = scanNets[i];
      bool cur = sta && WiFi.SSID() == w.ssid;
      iconSignal(4, y - 1, w.rssi);
      printFit(scanShownName(i), 22, y, 1, sel ? RGB565_WHITE : cur ? C_GREEN : C_MUTED, 30);
      String tag = cur ? TR("in use") : w.slot >= 0 ? TR("saved") : w.open ? TR("open") : "";
      if (tag.length()) printFit(tag, 222, y, 1, cur || w.slot >= 0 ? C_GREEN : C_ORANGE, 7);
      if (!w.open) iconLock(268, y - 1, C_MUTED);
      printFit(String(w.rssi), 284, y, 1, C_DIM, 4);
    }
    if (scanCount > LIST_ROWS - 1) {                    // where am I in a long list
      int h = 18 * LIST_ROWS - 6, bar = max(8, h * LIST_ROWS / rows);
      int pos = (h - bar) * top / max(1, rows - LIST_ROWS);
      g->fillRect(g->width() - 3, 23, 2, h, C_BAR);
      g->fillRect(g->width() - 3, 23 + pos, 2, bar, C_MUTED);
    }
  }
  centerText(TR("push: join   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// On-screen keyboard: 4 rows of keys + a row of actions, walked in reading order by the knob
// (turning past the end wraps to the start, so the actions are close from both sides).
static const char *const KB_ROWS[3][4] = {
  {"1234567890-", "qwertyuiop=", "asdfghjkl;'", "zxcvbnm,./_"},
  {"1234567890_", "QWERTYUIOP+", "ASDFGHJKL:\"", "ZXCVBNM<>?@"},
  {"1234567890#", "!@$%^&*()_+", "-=[]{}\\|;:'", "\",.<>/?`~"},
};
enum KbAction : uint8_t { KA_CASE, KA_SYM, KA_SPACE, KA_DEL, KA_SHOW, KA_OK, KA_COUNT };
static const int KB_TOP = 57, KB_KEY_H = 19, KB_COLS = 11;
// The same keyboard types a talkgroup (digits) and a callsign or DMR ID (A-Z 0-9), with only
// "del" and "OK" as actions
enum KbCharset : uint8_t { KBC_TEXT, KBC_DIGITS, KBC_CALL };
static uint8_t kbCharset = KBC_TEXT;
static const char *const KB_CALL_ROWS[4] = {"1234567890", "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};
static const uint8_t KB_ACTS_SHORT[] = {KA_DEL, KA_OK};

static const char *kbRow(int r) {
  if (kbCharset == KBC_DIGITS) return r == 0 ? "1234567890" : "";
  if (kbCharset == KBC_CALL) return KB_CALL_ROWS[r];
  return KB_ROWS[kbMode][r];
}
static int kbActCount() { return kbCharset == KBC_TEXT ? KA_COUNT : (int)sizeof(KB_ACTS_SHORT); }
static int kbRowCount() {
  int n = 0;
  for (int r = 0; r < 4; r++) if (*kbRow(r)) n++;
  return n;
}

static int kbKeyCount() {
  int n = 0;
  for (int r = 0; r < 4; r++) n += strlen(kbRow(r));
  return n + kbActCount();
}

// Key k: its character (0 for an action), action, and box on the screen
static char kbKey(int k, int &act, int16_t &x, int16_t &y, int16_t &w) {
  const int kw = g->width() / KB_COLS;
  for (int r = 0; r < 4; r++) {
    int len = strlen(kbRow(r));
    if (k < len) {
      act = -1;
      x = (g->width() - len * kw) / 2 + k * kw; y = KB_TOP + r * (KB_KEY_H + 1); w = kw - 2;
      return kbRow(r)[k];
    }
    k -= len;
  }
  const int aw = g->width() / kbActCount();
  act = kbCharset == KBC_TEXT ? k : KB_ACTS_SHORT[k];
  x = k * aw + 1; y = KB_TOP + kbRowCount() * (KB_KEY_H + 1) + 2; w = aw - 2;
  return 0;
}

static void kbOpen(const char *ssid) {
  if (strcmp(kbSsid, ssid) != 0) { kbLen = 0; kbText[0] = 0; }   // same network again: keep what was typed
  strlcpy(kbSsid, ssid, sizeof(kbSsid));
  kbSel = 0; kbMode = 0; kbHide = false; tryFailed = false; kbCharset = KBC_TEXT;
  wifiView = WV_KEYS;
}

static void wifiJoin(const char *ssid, const char *pass) {
  if (wifiRequestTry(ssid, pass, WIFI_SAVE_ANY)) {
    strlcpy(kbSsid, ssid, sizeof(kbSsid));
    wifiView = WV_TRYING; tryStartMs = millis(); tryFailed = false;
    addLogMessage(String("[TFT Task] Joining \"") + ssid + "\" from the screen");
  }
}

static void drawKeyboard(const char *text, int len, bool hide);

static void drawWifiKeys() {
  g->fillScreen(C_BG);
  drawHeader(TR("PASSWORD"), false);
  bool replaces = false;
  int slot = wifiSlotFor(kbSsid, &replaces);
  String forLine = TRF("for %s", tftPrivacy ? String("Cafe guest") : String(kbSsid));
  if (tryFailed) printFit(TR("Did not connect: check the password"), 6, 24, 1, C_ORANGE, 52);
  else if (kbTooShort) printFit(TR("A Wi-Fi password has at least 8 characters"), 6, 24, 1, C_ORANGE, 52);
  else if (replaces) printFit(forLine + "  " + TRF("(replaces %s)", wifiSlotSsid[slot]), 6, 24, 1, C_MUTED, 52);
  else printFit(forLine, 6, 24, 1, C_MUTED, 52);
  drawKeyboard(kbText, kbLen, kbHide);
  flush();
}

// Typed text (size 2, the end stays visible) and the keys; the caller draws the header and line 1
static void drawKeyboard(const char *text, int len, bool hide) {
  g->drawRoundRect(2, 34, g->width() - 4, 20, 3, C_DIM);
  String shown;
  for (int i = 0; i < len; i++) shown += (hide && i < len - 1) ? '*' : text[i];
  const int fit = (g->width() - 16) / 12 - 1;
  if ((int)shown.length() > fit) shown = shown.substring(shown.length() - fit);
  printFit(shown, 7, 37, 2, RGB565_WHITE, fit);
  if ((millis() / 500) % 2) g->fillRect(7 + shown.length() * 12, 37, 2, 15, C_GREEN);   // cursor
  static const char *const ACT[] = {"aA", "#+=", TFT_N("space"), TFT_N("del"), TFT_N("show"), "OK"};
  int n = kbKeyCount();
  for (int k = 0; k < n; k++) {
    int act; int16_t x, y, w;
    char c = kbKey(k, act, x, y, w);
    bool sel = k == kbSel;
    uint16_t face = sel ? C_GREEN : act == KA_OK ? RGB565(25, 80, 50) : C_BAR;
    g->fillRoundRect(x, y, w, KB_KEY_H, 3, face);
    uint16_t ink = sel ? C_BG : RGB565_WHITE;
    if (act < 0) {
      g->setTextSize(2); g->setTextColor(ink);
      g->setCursor(x + (w - 12) / 2, y + 2); g->print(c);
    } else {
      String t = act == KA_CASE ? (kbMode == 1 ? "abc" : "ABC") : act == KA_SYM ? (kbMode == 2 ? "abc" : "#+=")
               : act == KA_SHOW ? String(TR(kbHide ? "show" : TFT_N("hide"))) : String(TR(ACT[act]));
      g->setTextSize(1); g->setTextColor(ink);
      g->setCursor(x + (w - tftCols(t) * 6) / 2, y + 6); g->print(t);
    }
  }
}

static void drawWifiTrying() {
  g->fillScreen(C_BG);
  drawHeader(TR("WI-FI"), true);
  centerText(TR("Connecting to"), 46, 1, C_MUTED);
  String name = tftPrivacy ? String("Cafe guest") : String(kbSsid);
  centerText(name.length() > 25 ? name.substring(0, 25) : name, 62, 2, RGB565_WHITE);
  int dots = (millis() / 400) % 4;
  for (int i = 0; i < 3; i++) g->fillCircle(g->width() / 2 - 12 + i * 12, 96, 3, i < dots ? C_GREEN : C_ICON_OFF);
  centerText(TR("saved in a free slot when it connects"), 116, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawWifiPage() {
  switch (wifiView) {
    case WV_SCAN:   drawWifiScan(); break;
    case WV_KEYS:   drawWifiKeys(); break;
    case WV_TRYING: drawWifiTrying(); break;
    default:        drawWifiSaved(); break;
  }
}

// ---- Talkgroups: favourites, every BrandMeister talkgroup by region, type a number, private call ----
// Requested by users: Menu > Talkgroups is a small chooser. The BrandMeister list and the RadioID
// lookup are downloaded by the web server task (src/system/system_tgdir.cpp); this page only asks and
// shows the state. The keyboard is the Wi-Fi one with another set of keys.
enum TgView : uint8_t { TV_CHOOSER, TV_GROUPS, TV_LIST, TV_TYPE, TV_PRIV_KEYS, TV_PRIV_LOOKUP, TV_PRIV_CONFIRM };
static uint8_t tgView = TV_CHOOSER;
static int tgChooseSel = 0;                  // 0 favourites, 1 BrandMeister, 2 type, 3 private call
static uint16_t tgGroupOrder[TGDIR_MAX_GROUPS];   // group indexes in the order shown (home country first)
static int tgGroupOrderCount = 0;
static const TgDirData *tgOrderFor = nullptr;     // list the order was made for
static int tgGroupSel = 0;
static uint16_t tgListKey = 0;
static uint16_t *tgListIdx = nullptr;        // entries of the chosen group (PSRAM)
static int tgListCount = 0, tgListCap = 0;
static const TgDirData *tgListFor = nullptr;
static int tgListSel = 0;
static char tgKbText[12];                    // talkgroup (7 digits) or callsign / DMR ID (10)
static uint8_t tgKbLen = 0;
static unsigned long tgLastTurnMs = 0;
static const uint16_t C_PRIV = RGB565(225, 120, 230);   // private call mode marker
extern uint32_t userDmrId;

static bool allDigits(const char *s) {
  if (!*s) return false;
  for (; *s; s++) if (*s < '0' || *s > '9') return false;
  return true;
}

// Country of the user's DMR ID (first 3 digits = MCC); privacy mode: the sample ID 3100001
static uint16_t homeGroupKey() {
  uint32_t id = tftPrivacy ? 3100001UL : userDmrId;
  if (id < 1000000UL) return 0;
  while (id >= 1000) id /= 10;
  uint16_t k = tgDirGroupOfMcc((uint16_t)id);
  return k >= 200 ? k : 0;
}

static String tgGroupName(uint16_t key) {
  if (key == TGDIR_WORLDWIDE) return TR("Worldwide");
  if (key == TGDIR_OTHER) return TR("Other");
  const char *n = tgDirCountryName(key);
  return n ? String(n) : "MCC " + String(key);
}

static void tgBuildOrder(const TgDirData *d) {
  if (tgOrderFor == d) return;
  tgOrderFor = d;
  tgGroupOrderCount = 0;
  uint16_t home = homeGroupKey();
  int homeAt = -1;
  for (int i = 0; i < d->groupCount; i++) if (home && d->groups[i].key == home) homeAt = i;
  if (homeAt >= 0) tgGroupOrder[tgGroupOrderCount++] = homeAt;
  for (int i = 0; i < d->groupCount; i++) if (i != homeAt) tgGroupOrder[tgGroupOrderCount++] = i;
}

static void tgBuildList(const TgDirData *d, uint16_t key) {
  tgListFor = d; tgListKey = key; tgListCount = 0;
  for (int i = 0; i < d->count; i++) {
    if (!tgDirInGroup(d->entries[i].tg, key)) continue;
    if (tgListCount == tgListCap) {
      int cap = tgListCap ? tgListCap * 2 : 256;
      uint16_t *n = (uint16_t *)ps_realloc(tgListIdx, cap * sizeof(uint16_t));
      if (!n) break;
      tgListIdx = n; tgListCap = cap;
    }
    tgListIdx[tgListCount++] = i;
  }
}

// Shown in the header and on the main screen while private call mode is on
static String privShownCall() {
  if (tftPrivacy) return "K1ABC";
  return dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall) : String(dmrPrivateTarget);
}

static void drawTgChooser() {
  g->fillScreen(C_BG);
  drawHeader(TR("TALKGROUPS"), true);
  String items[4] = {TR("Favourites") + String(" (") + String(dmrFavoriteCount) + ")", TR("All BrandMeister talkgroups"),
                     TR("Type a talkgroup"), TR("Private call")};
  for (int i = 0; i < 4; i++) {
    int16_t y = 32 + i * 22;
    bool sel = i == tgChooseSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 4, 20, 3, C_BAR);
    printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : C_MUTED, 50);
  }
  if (dmrPrivateTarget) printFit(TRF("Private call mode: %s", privShownCall()), 12, 32 + 4 * 22 - 2, 1, C_PRIV, 50);
  centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawTgError(const String &why) {
  centerText(TR("Talkgroup list not loaded"), 54, 1, C_ORANGE);
  centerText(why, 72, 1, C_MUTED);
  centerText(TR("push: try again   hold: back"), g->height() - 24, 1, C_DIM);
}

static void drawTgGroups() {
  g->fillScreen(C_BG);
  drawHeader("BM", true);
  const TgDirData *d = tgDirData();
  TgDirState st = tgDirState();
  if (!d || st == TGD_LOADING || st == TGD_EMPTY) {
    if (st == TGD_FAILED) {
      TgDirError e = tgDirError();
      drawTgError(e == TGE_NO_NETWORK ? String(TR("No internet connection"))
                : e == TGE_HTTP ? TRF("BrandMeister answered %s", String(tgDirHttpCode()))
                : e == TGE_MEMORY ? String(TR("Not enough memory"))
                : String(TR("Incomplete answer from BrandMeister")));
    } else {
      centerText(TR("Loading talkgroups..."), 62, 2, C_ORANGE);
      centerText(TR("from BrandMeister, a few seconds"), 90, 1, C_DIM);
    }
    drawFooter();
    flush();
    return;
  }
  tgBuildOrder(d);
  int rows = tgGroupOrderCount, top = listTop(tgGroupSel, rows);
  uint16_t home = homeGroupKey();
  for (int i = top; i < rows && i < top + LIST_ROWS; i++) {
    const TgGroup &grp = d->groups[tgGroupOrder[i]];
    int16_t y = 28 + (i - top) * 18;
    bool sel = i == tgGroupSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 8, 18, 3, C_BAR);
    g->fillCircle(10, y + 3, 3, grp.key == home && home ? C_GREEN : C_ICON_OFF);
    printFit(tgGroupName(grp.key), 20, y, 1, sel ? RGB565_WHITE : C_MUTED, 38);
    printFit(String(grp.count), 262, y, 1, C_DIM, 6);
  }
  if (rows > LIST_ROWS) {
    int h = 18 * LIST_ROWS - 6, bar = max(8, h * LIST_ROWS / rows);
    int pos = (h - bar) * top / max(1, rows - LIST_ROWS);
    g->fillRect(g->width() - 3, 23, 2, h, C_BAR);
    g->fillRect(g->width() - 3, 23 + pos, 2, bar, C_MUTED);
  }
  centerText(TR("turn: move   push: open   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawTgList() {
  g->fillScreen(C_BG);
  const TgDirData *d = tgDirData();
  drawHeader(tgGroupName(tgListKey), true);
  if (!d || d != tgListFor) {                  // the list was refreshed meanwhile: rebuild
    if (d) tgBuildList(d, tgListKey);
    else { drawFooter(); flush(); return; }
    if (tgListSel >= tgListCount) tgListSel = 0;
  }
  if (tgListCount == 0) centerText(TR("No talkgroups"), 70, 1, C_MUTED);
  int top = listTop(tgListSel, tgListCount);
  for (int i = top; i < tgListCount && i < top + LIST_ROWS; i++) {
    const TgEntry &e = d->entries[tgListIdx[i]];
    int16_t y = 28 + (i - top) * 18;
    bool sel = i == tgListSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 8, 18, 3, C_BAR);
    g->fillCircle(10, y + 3, 3, e.tg == dmrLinkedTg[2] ? C_GREEN : C_ICON_OFF);
    printFit(String(e.tg), 20, y, 1, sel ? RGB565_WHITE : C_ORANGE, 8);
    printFit(e.name, 74, y, 1, sel ? RGB565_WHITE : C_MUTED, 39);
  }
  if (tgListCount > LIST_ROWS) {
    int h = 18 * LIST_ROWS - 6, bar = max(8, h * LIST_ROWS / tgListCount);
    int pos = (h - bar) * top / max(1, tgListCount - LIST_ROWS);
    g->fillRect(g->width() - 3, 23, 2, h, C_BAR);
    g->fillRect(g->width() - 3, 23 + pos, 2, bar, C_MUTED);
  }
  // position on the right, the hint on the left (turning is obvious once the list is on screen)
  String pos = tgListCount ? String(tgListSel + 1) + "/" + String(tgListCount) : String("");
  int posW = pos.length() * 6;
  if (posW) { g->setTextSize(1); g->setTextColor(C_MUTED); g->setCursor(g->width() - 8 - posW, g->height() - 24); g->print(pos); }
  printFit(TR("push: link   hold: back"), 6, g->height() - 24, 1, C_DIM, (g->width() - 20 - posW) / 6);
  drawFooter();
  flush();
}

static void drawTgType() {
  g->fillScreen(C_BG);
  drawHeader(TR("TALKGROUP"), false);
  uint32_t tg = tgKbLen ? strtoul(tgKbText, nullptr, 10) : 0;
  const char *name = tg ? dmrFavoriteName(tg) : "";
  if (tg && !*name) name = tgDirName(tg);
  if (*name) printFit(name, 6, 24, 1, C_GREEN, 52);
  else printFit(TR("Type the number, OK links it"), 6, 24, 1, C_MUTED, 52);
  drawKeyboard(tgKbText, tgKbLen, false);
  flush();
}

static void drawTgPrivKeys() {
  g->fillScreen(C_BG);
  drawHeader(TR("PRIVATE CALL"), false);
  RidState rs = ridState();
  if (rs == RID_NOT_FOUND) printFit(TR("Not found on radioid.net"), 6, 24, 1, C_ORANGE, 52);
  else printFit(TR("Callsign or DMR ID, OK looks it up"), 6, 24, 1, C_MUTED, 52);
  drawKeyboard(tgKbText, tgKbLen, false);
  flush();
}

static void drawTgPrivLookup() {
  g->fillScreen(C_BG);
  drawHeader(TR("PRIVATE CALL"), true);
  RidState rs = ridState();
  String q = tftPrivacy ? String("K1ABC") : String(tgKbText);
  if (rs == RID_FAILED) {
    centerText(TR("radioid.net did not answer"), 54, 1, C_ORANGE);
    centerText(WiFi.status() == WL_CONNECTED ? "HTTP " + String(ridHttpCode()) : String(TR("No internet connection")),
               72, 1, C_MUTED);
    centerText(TR("push: try again   hold: back"), g->height() - 24, 1, C_DIM);
  } else {
    centerText(TRF("Looking up %s", q), 62, 2, C_ORANGE);
    centerText("radioid.net", 90, 1, C_DIM);
  }
  drawFooter();
  flush();
}

static void drawTgPrivConfirm() {
  g->fillScreen(C_BG);
  drawHeader(TR("PRIVATE CALL"), true);
  RidResult r = ridResult();
  bool found = ridState() == RID_FOUND;
  String call = tftPrivacy ? String("K1ABC") : found ? String(r.callsign) : String("");
  String who  = tftPrivacy ? String("John, Boston") : found ? String(r.fname) + (r.city[0] ? ", " + String(r.city) : String("")) : String("");
  uint32_t id = tftPrivacy ? 3100001UL : found ? r.id : strtoul(tgKbText, nullptr, 10);
  if (call.length()) printFit(call, 12, 30, 3, C_GREEN, 16);
  else printFit(TR("Not found on radioid.net"), 12, 36, 1, C_ORANGE, 50);
  if (who.length()) printFit(who, 12, 60, 2, RGB565_WHITE, 25);
  printFit("ID " + String(id) + (found && !tftPrivacy && r.country[0] ? "  " + String(r.country) : String(tftPrivacy ? "  United States" : "")),
           12, 82, 1, C_MUTED, 50);
  printFit(TR("Calls from your radio go to this station"), 12, 100, 1, C_DIM, 50);
  printFit(TR("as private calls (10 min without a call ends it)"), 12, 112, 1, C_DIM, 50);
  centerText(TR("push: set   hold: cancel"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawTgPage() {
  switch (tgView) {
    case TV_GROUPS:       drawTgGroups(); break;
    case TV_LIST:         drawTgList(); break;
    case TV_TYPE:         drawTgType(); break;
    case TV_PRIV_KEYS:    drawTgPrivKeys(); break;
    case TV_PRIV_LOOKUP:  drawTgPrivLookup(); break;
    case TV_PRIV_CONFIRM: drawTgPrivConfirm(); break;
    default:              drawTgChooser(); break;
  }
}

// ---- Today: calls, airtime, busiest talkgroups (reset at midnight) -----------------------------
static String fmtDur(uint32_t s) {
  if (s >= 3600) return String(s / 3600) + "h" + (s % 3600 / 60 < 10 ? "0" : "") + String(s % 3600 / 60);
  if (s >= 60) return String(s / 60) + " min " + String(s % 60) + " s";
  return String(s) + " s";
}

static void drawTodayPage() {
  DmrTodayStats d = getDmrToday();
  if (tftPrivacy) {   // privacy mode (documentation captures): a sample day instead of the real one
    d.calls = 47; d.rfCalls = 6; d.airSec = 1325; d.rfAirSec = 140; d.longestSec = 96; d.longestCallsign = "K1ABC";
    const uint32_t tgs[] = {91, 3100, 214, 2621};
    const uint16_t n[] = {21, 12, 9, 5};
    d.tgCount = 4;
    for (int i = 0; i < 4; i++) { d.tg[i] = tgs[i]; d.tgCalls[i] = n[i]; }
  }
  g->fillScreen(C_BG);
  drawHeader(TR("TODAY"), true);
  g->setTextSize(1);
  auto row = [&](int y, const char *k, const String &v, uint16_t c) {
    g->setTextColor(C_DIM); g->setCursor(8, y); g->print(k);
    printFit(v, 96, y, 1, c, 36);
  };
  row(30, TR("Calls"), String(d.calls) + "  " + TRF("(your radio %s)", String(d.rfCalls)), RGB565_WHITE);
  row(46, TR("On air"), fmtDur(d.airSec) + "  " + TRF("(you %s)", fmtDur(d.rfAirSec)), RGB565_WHITE);
  row(62, TR("Longest"), d.longestSec ? fmtDur(d.longestSec) + "  " + d.longestCallsign : String("-"), C_MUTED);
  g->setTextColor(C_DIM); g->setCursor(8, 82); g->print(TR("Busiest talkgroups"));
  if (!d.tgCount) printFit(TR("none yet"), 8, 98, 1, C_MUTED, 40);
  uint16_t maxC = d.tgCount ? d.tgCalls[0] : 1;
  for (int i = 0; i < d.tgCount && i < 3; i++) {
    int y = 96 + i * 14;
    printFit("TG " + String(d.tg[i]), 8, y, 1, C_ORANGE, 10);
    int w = 150 * d.tgCalls[i] / max<uint16_t>(maxC, 1);
    g->fillRoundRect(80, y, max(w, 3), 8, 2, C_GREEN);
    printFit(String(d.tgCalls[i]), 236, y, 1, C_MUTED, 6);
  }
  centerText(TR("push: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Radio setup: what to program in the radio's channel ----------------------------------------
static void drawRadioPage() {
  extern uint32_t dmrRxFreq, dmrTxFreq, userDmrId;
  extern uint8_t dmrColorCode;
  extern String userCallsign;
  g->fillScreen(C_BG);
  drawHeader(TR("RADIO SETUP"), false);
  auto mhz = [](uint32_t hz) { char b[16]; snprintf(b, sizeof(b), "%lu.%04lu", (unsigned long)(hz / 1000000UL), (unsigned long)(hz % 1000000UL / 100)); return String(b); };
  uint32_t rx = tftPrivacy ? 434000000UL : dmrRxFreq, tx = tftPrivacy ? 434000000UL : dmrTxFreq;
  bool simplex = rx == tx;
  auto row = [&](int y, const char *k, const String &v, uint8_t size, uint16_t c) {
    g->setTextSize(1); g->setTextColor(C_DIM); g->setCursor(8, y + (size > 1 ? 4 : 0)); g->print(k);
    printFit(v, 100, y, size, c, size > 1 ? 16 : 36);
  };
  if (simplex) row(28, TR("Frequency"), mhz(rx) + " MHz", 2, C_GREEN);
  else {
    row(28, TR("Radio RX"), mhz(tx) + " MHz", 2, C_GREEN);   // the radio listens to what the hotspot sends
    row(48, TR("Radio TX"), mhz(rx) + " MHz", 2, C_GREEN);
  }
  int y = simplex ? 52 : 72;
  row(y,      TR("Color code"), String(dmrColorCode), 2, RGB565_WHITE);
  row(y + 22, TR("Time slot"), simplex ? String("2") : String(TR("1 or 2")), 2, RGB565_WHITE);
  row(y + 44, TR("Talkgroup"), dmrLinkedTg[2] ? TRF("%s (or any)", String(dmrLinkedTg[2])) : String(TR("any, e.g. 91")), 1, C_ORANGE);
  row(y + 58, TR("Your ID"), tftPrivacy ? String("1234567 N0CALL") : String(userDmrId) + "  " + userCallsign, 1, C_MUTED);
  centerText(TR("program the channel like this   push: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Firmware update from the Community Edition releases ----------------------------------------
static void drawUpdatePage() {
  g->fillScreen(C_BG);
  drawHeader(TR("UPDATE"), false);
  CeUpdateState st = ceUpdateState();
  printFit(TRF("This firmware: %s", ceVersion()), 8, 30, 1, C_MUTED, 50);
  String latest = ceUpdateLatest();
  String l1, l2, l3, hint = TR("push: back");
  uint16_t c = RGB565_WHITE;
  switch (st) {
    case CEU_IDLE: case CEU_CHECKING: l1 = TR("Checking GitHub..."); c = C_MUTED; break;
    case CEU_UP_TO_DATE: l1 = TR("Up to date"); l2 = TRF("Latest release: %s", latest); c = C_GREEN; hint = TR("push: back"); break;
    case CEU_AVAILABLE:
      l1 = TR("Update available"); c = C_GREEN;
      l2 = TRF("New version: %s", latest);
      l3 = TR("Written to the other slot; settings stay");
      hint = updateArmed ? TR("PUSH AGAIN TO INSTALL   hold: back") : TR("push: install   hold: back");
      break;
    case CEU_CHECK_FAILED: l1 = TR("Could not check"); l2 = ceUpdateError(); c = C_ORANGE; hint = TR("push: try again   hold: back"); break;
    case CEU_DOWNLOADING: l1 = TR("Downloading..."); c = C_ORANGE; hint = TR("do not power off"); break;
    case CEU_INSTALL_FAILED: l1 = TR("Update failed"); l2 = ceUpdateError(); c = RGB565_RED; hint = TR("push: try again   hold: back"); break;
    case CEU_RESTARTING: l1 = TR("Installed, restarting"); c = C_GREEN; hint = ""; break;
  }
  printFit(l1, 8, 58, 2, c, 25);
  printFit(l2, 8, 86, 1, C_MUTED, 50);
  printFit(l3, 8, 100, 1, C_MUTED, 50);
  if (WiFi.status() != WL_CONNECTED) printFit(TR("Needs internet: connect the hotspot to Wi-Fi"), 8, 116, 1, C_ORANGE, 50);
  if (hint.length()) centerText(hint, g->height() - 24, 1, updateArmed ? C_ORANGE : C_DIM);
  drawFooter();
  flush();
}

// Credits, last item of the menu: the authors, and the tribute to PU4BLA (Gustavo, Silent Key 2024),
// whose YouTube channel on MMDVM hotspots and DMR taught so many hams and inspired this edition.
static void drawCreditsPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("CREDITS"), true);
  int y = 28;
  printFit(TRF("Version: %s", String(ceVersion())), 12, y, 1, C_GREEN, 50); y += 13;
  printFit(String(TR("Original firmware")) + ": PD2EMC & PD8JO", 12, y, 1, RGB565_WHITE, 50); y += 13;
  printFit(String(TR("Modem firmware")) + ": CA6JAU", 12, y, 1, C_MUTED, 50); y += 13;
  printFit("Community Edition: PU2TQF", 12, y, 1, C_MUTED, 50); y += 13;
  g->drawFastHLine(40, y, g->width() - 80, C_DIM); y += 6;
  centerText(TR("In memory of"), y, 1, C_MUTED); y += 11;
  centerText("PU4BLA", y, 2, C_ORANGE); y += 19;
  centerText("Gustavo, Silent Key 2024", y, 1, RGB565_WHITE); y += 12;
  centerText(TR("He taught so many of us DMR"), y, 1, C_MUTED); y += 12;
  centerText(TR("73, friend."), y, 1, C_ORANGE);
  drawFooter();
  flush();
}

static void drawSubPage() {
  switch (subPage) {
    case SUB_QR: drawQrPage(); break;
    case SUB_WIFI: drawWifiPage(); break;
    case SUB_TODAY: drawTodayPage(); break;
    case SUB_RADIO: drawRadioPage(); break;
    case SUB_CREDITS: drawCreditsPage(); break;
    case SUB_TG: drawTgPage(); break;
    default: drawUpdatePage(); break;
  }
}

// ------------------------------------------ Task -----------------------------------------------

// Pages (button 2 cycles): main (live call / last heard), recent calls, status, system
static const int PAGE_COUNT = 5;
static const int PAGE_TALKGROUPS = 4;
static int page = 0;

static int pulsePhase = 0;
static bool appliedFlip = false;   // rotation currently set on the panel (setting tftFlip may change)

static void drawPage() {
  // display off: no need to draw, unless the web interface asks for a frame (live view keeps working)
  if (BRIGHTNESS_STEPS[brightnessStep] == 0 && !snapshotRequested) return;
  footerDots = -1;
  if (subPage) { drawSubPage(); return; }
  if (menuMode) { drawMenuPage(); return; }
  footerDots = page;
  switch (page) {
    case 0: {                                             // main: live call, or last heard
      DmrCallInfo call = getDmrCallInfo();
      if (call.active) drawCallScreen(call, pulsePhase);
      else drawLastHeardPage();
      break;
    }
    case 1:  drawRecentCallsPage(); break;
    case 2:  drawStatusPage(); break;
    case PAGE_TALKGROUPS: drawTalkgroupsPage(); break;
    default: drawSystemPage(); break;
  }
}

// ---- Battery reporting (web + MQTT) ------------------------------------------------------------
extern String mqttSensorTaskTopic;
static void batteryReport() {
  static unsigned long lastSample = 0, lastMqtt = 0;
  if (!BOARD.hasBattery || millis() - lastSample < 2000) return;
  lastSample = millis();
  float v = batterySmoothed();
  int pct = batteryPercent(v);
  // USB plugged / unplugged: battery saver backlight and a fresh runtime estimate
  static bool lastUsb = true;
  static unsigned long unplugMs = 0;
  static float unplugPct = 0, smoothPct = -1;
  smoothPct = smoothPct < 0 ? pct : smoothPct + (pct - smoothPct) * 0.05f;
  if (onUsb != lastUsb) {
    lastUsb = onUsb;
    applyBacklight();
    unplugMs = millis(); unplugPct = smoothPct; batteryRemainingMin = -1;
    addLogMessage(onUsb ? "[Battery] USB connected" : "[Battery] On battery (" + String(pct) + " %)");
  }
  // Runtime estimate: after 10 min and 2 % on battery, the drain so far tells the rest
  if (!onUsb && unplugMs) {
    batteryRemainingMin = batteryEstimateMin(smoothPct, unplugPct, (millis() - unplugMs) / 60000.0f);
  }
  // Warnings at 15 % and 5 %: on screen, log and MQTT, once each until charged again
  static uint8_t warned = 0;                             // 0 none, 1 = 15 %, 2 = 5 %
  uint8_t level = onUsb ? 0 : pct <= 5 ? 2 : pct <= 15 ? 1 : 0;
  if (level > warned) {
    warned = level;
    tftNotify(TFT_N("BATTERY"), level == 2 ? TFT_N("5 % left, shutting down soon") : TFT_N("15 % left"), TFT_N("Connect USB to charge"), 6000);
    addLogMessage("[Battery] LOW: " + String(pct) + " % (" + String(v, 2) + " V) - connect USB");
    publishMqtt(mqttSensorTaskTopic.c_str(), ("{\"event\":\"battery_low\",\"volts\":" + String(v, 2) +
                                              ",\"percent\":" + String(pct) + "}").c_str());
  } else if (onUsb || pct >= 20) {
    warned = 0;
  }
  if (lastMqtt == 0 || millis() - lastMqtt >= 60000) {  // every minute
    lastMqtt = millis();
    publishMqtt(mqttSensorTaskTopic.c_str(), ("{\"event\":\"battery\",\"volts\":" + String(v, 2) +
                                              ",\"percent\":" + String(pct) + ",\"usb\":" +
                                              (onUsb ? "true" : "false") + "}").c_str());
  }
}

int tftBatteryRemainingMin() { return onUsb ? -1 : batteryRemainingMin; }

bool tftBatteryStatus(float &volts, int &percent, bool &usb) {
  if (!BOARD.hasBattery || batteryAvg <= 0) return false;
  volts = batteryAvg;
  percent = batteryPercent(batteryAvg);
  usb = onUsb;
  return true;
}

// ---- Screen timeout: backlight off after N minutes without activity (0 = never) --------------
// Activity = button, web brightness change, call / page / system message on screen. The first button
// press only wakes the screen. The backlight step itself (brightness) is not changed.
extern uint8_t tftScreenTimeoutMin;      // Settings (NVS "tft_timeout")
static unsigned long lastUserActivity = 0;
static bool screenAsleep = false;

// Panel re-init. After a cold power-on the ST7789 sometimes misses the init sequence (its supply is
// still coming up) and stays dark until the next restart, while the firmware thinks it is drawing.
// The panel cannot be read back on this bus, so it is simply initialised again at safe moments:
// a few seconds after boot, on the first knob/button input and when the screen wakes up.
static void panelRestart(const char *why) {
  if (!panel) return;
  panel->begin(GFX_SKIP_DATABUS_BEGIN);   // hardware reset + init sequence + current rotation
  if (canvas) canvas->flush();            // the framebuffer still holds the last frame
  addLogMessage(String("[TFT Task] Panel initialised again (") + why + ")");
}

// Panel keep-alive. Users saw the screen go dark at random moments while the hotspot kept running:
// the ST7789 can lose its state (sleep, display off, colour mode) from a glitch on its supply or bus,
// e.g. right next to the modem transmitting. Every few seconds and after every call the TFT task
// sends the "awake, display on, 16-bit colour, normal mode" commands again, puts back the rotation,
// rewrites the frame and the backlight. Harmless when the panel is fine (no reset, no flicker).
static void panelRefresh() {
  if (!panel || !bus) return;
  bus->beginWrite();
  bus->writeCommand(0x11);                 // SLPOUT: no-op when already awake
  bus->endWrite();
  delay(6);                                // the ST7789 needs 5 ms after SLPOUT before the next command
  bus->beginWrite();
  bus->writeC8D8(0x3A, 0x55);              // COLMOD: 16-bit colour
  bus->writeCommand(0x21);                 // INVON: IPS panel
  bus->writeCommand(0x13);                 // NORON
  bus->writeCommand(0x29);                 // DISPON
  bus->endWrite();
  panel->setRotation(panel->getRotation());   // MADCTL again
  if (canvas) canvas->flush();
}

static unsigned long lastInputMs = 0;    // 0 = no knob/button input since boot

static bool wakeScreen(bool fromInput = false) {   // returns true when it was asleep
  lastUserActivity = millis();
  // First input, or the first one after a minute untouched (someone picked the hotspot up, maybe
  // because the screen looks dark): a full panel restart, which also clears a panel that hung.
  bool firstInput = fromInput && lastInputMs == 0;
  bool freshInput = fromInput && (firstInput || millis() - lastInputMs > 60000UL);
  if (fromInput) lastInputMs = millis() | 1;
  if (!screenAsleep) {
    if (freshInput) { panelRestart(firstInput ? "first input" : "input after a pause"); applyBacklight(); }
    return false;
  }
  screenAsleep = false;
  panelRestart("wake");
  applyBacklight();
  return true;
}

static void screenTimeoutCheck() {
  if (screenAsleep || tftScreenTimeoutMin == 0 || BRIGHTNESS_STEPS[brightnessStep] == 0) return;
  if (millis() - lastUserActivity < (unsigned long)tftScreenTimeoutMin * 60000UL) return;
  screenAsleep = true;
  setBacklight(0);
}

// ---- Input events: buttons, rotary encoder and the web buttons all end up here --------------
// One channel, so screens / menus only need to know "left / right / push", not where it came from.
enum InputEvent : uint8_t { EV_LEFT = 1, EV_RIGHT, EV_PUSH, EV_PUSH_LONG, EV_RIGHT_LONG };


static void wifiConnectSlot(int slot) {      // a saved network: connect now (nothing is saved)
  wifiConnecting = slot; wifiConnectMs = millis();
  wifiSwitchResult = 0;
  wifiSwitchSlot = slot;
  addLogMessage("[TFT Task] Wi-Fi slot " + String(slot) + " chosen on the screen");
}

// Knob on the on-screen keyboard: turn moves, push types / runs the key. Edits buf (up to maxLen
// characters). Returns true when OK was pushed.
static bool kbInput(uint8_t ev, char *buf, uint8_t &len, int maxLen) {
  int n = kbKeyCount();
  if (ev == EV_RIGHT) kbSel = (kbSel + 1) % n;
  else if (ev == EV_LEFT) kbSel = (kbSel + n - 1) % n;
  else if (ev == EV_PUSH) {
    int act; int16_t x, y, w;
    char c = kbKey(kbSel, act, x, y, w);
    if (act < 0 || act == KA_SPACE) {
      if (len < maxLen) { buf[len++] = act < 0 ? c : ' '; buf[len] = 0; }
    } else if (act == KA_DEL) {
      if (len) buf[--len] = 0;
    } else if (act == KA_CASE || act == KA_SYM) {
      int before = n - kbActCount();                 // keep the cursor on the same action key
      kbMode = act == KA_CASE ? (kbMode == 1 ? 0 : 1) : (kbMode == 2 ? 0 : 2);
      kbSel = kbKeyCount() - kbActCount() + (kbSel - before);
    } else if (act == KA_SHOW) {
      kbHide = !kbHide;
    } else if (act == KA_OK) {
      return true;
    }
  }
  return false;
}

// Leave the menu for the normal screens (after linking or setting something)
static void tgCloseAll() {
  subPage = SUB_NONE; menuMode = false;
}

static void tgOpenKeys(uint8_t view, uint8_t charset) {
  tgView = view; kbCharset = charset; kbSel = 0; kbMode = 0; kbHide = false;
  tgKbLen = 0; tgKbText[0] = 0;
  ridClear();
  if (view == TV_TYPE) tgDirRequest();               // names of the typed talkgroups
}

// Turning through a long list: quick turns move 5 at a time
static int tgStep(int count) {
  unsigned long now = millis();
  int step = (count > 30 && now - tgLastTurnMs < 80) ? 5 : 1;
  tgLastTurnMs = now;
  return step;
}
static int tgMove(int sel, int count, int dir) {
  if (count <= 0) return 0;
  int step = tgStep(count);
  if (step == 1) return (sel + dir + count) % count;  // one at a time wraps around, like the favourites
  return constrain(sel + dir * step, 0, count - 1);
}

// Knob on the Talkgroups page. Returns true when it goes back to the menu.
static bool tgInput(uint8_t ev, bool back) {
  switch (tgView) {
    case TV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) tgChooseSel = (tgChooseSel + 1) % 4;
      else if (ev == EV_LEFT) tgChooseSel = (tgChooseSel + 3) % 4;
      else if (ev == EV_PUSH) {
        if (tgChooseSel == 0) {                         // favourites: the TG page in choose mode, as before
          tgCloseAll(); page = PAGE_TALKGROUPS;
          if (dmrFavoriteCount > 0) {
            tgSelectMode = true; tgSelectMs = millis(); tgSel = 0;
            for (int i = 0; i < dmrFavoriteCount; i++) if (dmrFavorites[i].tg == dmrLinkedTg[2]) tgSel = i;
          }
        } else if (tgChooseSel == 1) {
          tgView = TV_GROUPS; tgGroupSel = 0;
          tgDirRequest();
        } else if (tgChooseSel == 2) {
          tgOpenKeys(TV_TYPE, KBC_DIGITS);
        } else {
          tgOpenKeys(TV_PRIV_KEYS, KBC_CALL);
        }
      }
      return false;
    case TV_GROUPS: {
      if (back) { tgView = TV_CHOOSER; return false; }
      const TgDirData *d = tgDirData();
      if (!d || tgDirState() != TGD_READY) {
        if (ev == EV_PUSH && tgDirState() == TGD_FAILED) tgDirRequest();   // try again
        return false;
      }
      tgBuildOrder(d);
      if (ev == EV_RIGHT) tgGroupSel = tgMove(tgGroupSel, tgGroupOrderCount, 1);
      else if (ev == EV_LEFT) tgGroupSel = tgMove(tgGroupSel, tgGroupOrderCount, -1);
      else if (ev == EV_PUSH && tgGroupSel < tgGroupOrderCount) {
        tgBuildList(d, d->groups[tgGroupOrder[tgGroupSel]].key);
        tgListSel = 0;
        for (int i = 0; i < tgListCount; i++) if (d->entries[tgListIdx[i]].tg == dmrLinkedTg[2]) tgListSel = i;
        tgView = TV_LIST;
      }
      return false;
    }
    case TV_LIST: {
      if (back) { tgView = TV_GROUPS; return false; }
      const TgDirData *d = tgDirData();
      if (!d || d != tgListFor || tgListCount == 0) return false;
      if (ev == EV_RIGHT) tgListSel = tgMove(tgListSel, tgListCount, 1);
      else if (ev == EV_LEFT) tgListSel = tgMove(tgListSel, tgListCount, -1);
      else if (ev == EV_PUSH) {
        const TgEntry &e = d->entries[tgListIdx[tgListSel]];
        dmrLinkTgRequested = e.tg;
        addLogMessage("[TFT Task] Link TG " + String(e.tg) + " (" + e.name + ") from the BrandMeister list");
        tgCloseAll();
      }
      return false;
    }
    case TV_TYPE:
      if (back) { tgView = TV_CHOOSER; return false; }
      if (kbInput(ev, tgKbText, tgKbLen, 7) && tgKbLen) {
        uint32_t tg = strtoul(tgKbText, nullptr, 10);
        if (tg) {
          dmrLinkTgRequested = tg;
          addLogMessage("[TFT Task] Link TG " + String(tg) + " typed on the screen");
          tgCloseAll();
        }
      }
      return false;
    case TV_PRIV_KEYS:
      if (back) { tgView = TV_CHOOSER; return false; }
      if (ev == EV_PUSH && ridState() == RID_NOT_FOUND) ridClear();
      if (kbInput(ev, tgKbText, tgKbLen, 10) && tgKbLen >= 3) {
        ridRequest(tgKbText);
        tgView = TV_PRIV_LOOKUP;
      }
      return false;
    case TV_PRIV_LOOKUP:
      if (back) { tgView = TV_PRIV_KEYS; ridClear(); return false; }
      if (ev == EV_PUSH && ridState() == RID_FAILED) ridRequest(tgKbText);   // try again
      return false;
    default: {                                        // confirm: push = set, hold = cancel
      if (back) { tgView = TV_PRIV_KEYS; ridClear(); return false; }
      if (ev != EV_PUSH) return false;
      RidResult r = ridResult();
      bool found = ridState() == RID_FOUND;
      uint32_t id = found ? r.id : strtoul(tgKbText, nullptr, 10);
      if (!id) return false;
      dmrSetPrivateTarget(id, found ? r.callsign : "", "screen");
      String who = tftPrivacy ? String("K1ABC") : found && r.callsign[0] ? String(r.callsign) : "ID " + String(id);
      tftNotify(TFT_N("PRIVATE CALL"), who.c_str(), TFT_N("Key up on your radio to call"), 3000);
      tgCloseAll();
      return false;
    }
  }
}

// Knob on the Wi-Fi page. Returns true when the page closes (hold on the saved list).
static bool wifiInput(uint8_t ev, bool back) {
  switch (wifiView) {
    case WV_SAVED: {
      if (back) return true;
      int slots[WIFI_SLOT_COUNT];
      int n = wifiSaved(slots);
      if (ev == EV_RIGHT) wifiSel = min(wifiSel + 1, n);
      else if (ev == EV_LEFT) wifiSel = max(wifiSel - 1, 0);
      else if (ev == EV_PUSH && wifiSel == n) {
        wifiView = WV_SCAN; scanSel = 0; scanCount = -1;
        wifiStartScan();
      } else if (ev == EV_PUSH && wifiConnecting < 0) {
        wifiConnectSlot(slots[wifiSel]);
      }
      return false;
    }
    case WV_SCAN: {
      if (back) { wifiView = WV_SAVED; return false; }
      if (wifiScanning || scanCount < 0) return false;
      if (ev == EV_RIGHT) scanSel = min(scanSel + 1, scanCount);
      else if (ev == EV_LEFT) scanSel = max(scanSel - 1, 0);
      else if (ev == EV_PUSH && scanSel == scanCount) {
        scanCount = -1; scanSel = 0;
        wifiStartScan();
      } else if (ev == EV_PUSH) {
        const ScanNet &w = scanNets[scanSel];
        if (w.slot >= 0) {                              // saved already: same as picking it on the list
          int slots[WIFI_SLOT_COUNT];
          int n = wifiSaved(slots);
          for (int i = 0; i < n; i++) if (slots[i] == w.slot) wifiSel = i;
          wifiView = WV_SAVED;
          if (wifiConnecting < 0) wifiConnectSlot(w.slot);
        } else if (w.open) {
          tryWasOpen = true;
          wifiJoin(w.ssid, "");
        } else {
          tryWasOpen = false;
          kbOpen(w.ssid);
        }
      }
      return false;
    }
    case WV_KEYS: {
      if (back) { wifiView = WV_SCAN; return false; }
      kbTooShort = false;
      if (ev == EV_PUSH) tryFailed = false;
      if (kbInput(ev, kbText, kbLen, sizeof(kbText) - 2)) {
        if (kbLen < 8) kbTooShort = true;
        else wifiJoin(kbSsid, kbText);
      }
      return false;
    }
    default:                                            // trying: it goes on in the background
      if (back) wifiView = WV_SAVED;
      return false;
  }
}
static QueueHandle_t inputQueue = nullptr;

void tftInputEvent(const char *key) {                  // web interface: "left", "right", "push"
  uint8_t ev = !strcmp(key, "left") ? EV_LEFT : !strcmp(key, "right") ? EV_RIGHT : !strcmp(key, "push") ? EV_PUSH
             : !strcmp(key, "hold") ? EV_PUSH_LONG : 0;
  if (ev && inputQueue) xQueueSend(inputQueue, &ev, 0);
}

// Rotary encoder (commercial TFT board: A = GPIO 2, B = GPIO 1, push = GPIO 0 = button 1).
// Quadrature decoding in an interrupt with a state table (ignores contact bounce: invalid
// transitions count 0). One detent = a full cycle of 4 transitions, ending in the rest state 11.
extern int encoderAPin, encoderBPin;                   // settings (board preset), -1 = none
static const int ENCODER_STEPS_PER_DETENT = 4;
static volatile uint8_t encState = 0;
static volatile int8_t  encAcc = 0;
// In RAM, and the pins read straight from the GPIO register: the interrupt must also work while the
// flash cache is off (OTA update, settings being saved), when nothing in flash can be read.
DRAM_ATTR static const int8_t ENC_TABLE[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
DRAM_ATTR static int encPinA = -1, encPinB = -1;

static inline int IRAM_ATTR gpioLevel(int pin) {
  return pin < 32 ? (REG_READ(GPIO_IN_REG) >> pin) & 1 : (REG_READ(GPIO_IN1_REG) >> (pin - 32)) & 1;
}

static void IRAM_ATTR encoderIsr() {
  uint8_t ab = (gpioLevel(encPinA) << 1) | gpioLevel(encPinB);
  encState = ((encState << 2) | ab) & 0x0F;
  encAcc += ENC_TABLE[encState];
  if (ab == 0x03 && (encAcc >= ENCODER_STEPS_PER_DETENT - 1 || encAcc <= -(ENCODER_STEPS_PER_DETENT - 1))) {
    uint8_t ev = encAcc > 0 ? EV_RIGHT : EV_LEFT;
    encAcc = 0;
    BaseType_t woken = pdFALSE;
    if (inputQueue) xQueueSendFromISR(inputQueue, &ev, &woken);
    if (woken) portYIELD_FROM_ISR();
  } else if (ab == 0x03) {
    encAcc = 0;                                        // back at rest without a full detent: noise
  }
}

static void encoderBegin() {
  if (encoderAPin < 0 || encoderBPin < 0) return;
  encPinA = encoderAPin;
  encPinB = encoderBPin;
  pinMode(encoderAPin, INPUT_PULLUP);
  pinMode(encoderBPin, INPUT_PULLUP);
  encState = (digitalRead(encoderAPin) << 1) | digitalRead(encoderBPin);
  attachInterrupt(digitalPinToInterrupt(encoderAPin), encoderIsr, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoderBPin), encoderIsr, CHANGE);
  addLogMessage("[TFT Task] Rotary encoder on GPIO " + String(encoderAPin) + "/" + String(encoderBPin));
}

static void tftTask(void *) {
  addLogMessage("[TFT Task] Started (" + String(BOARD.name) + ")");

  // Display power. The commercial 1.9" TFT hotspot uses this GPIO (15) as modem wakeup instead
  // (preset in Modem Settings): then the modem owns the pin and the display is powered anyway.
  extern int mmdvmWakeupPin;
  if (BOARD.tftPowerPin >= 0 && mmdvmWakeupPin == BOARD.tftPowerPin) {
    addLogMessage("[TFT Task] GPIO " + String(BOARD.tftPowerPin) + " is the modem wakeup: display power pin not used");
  } else if (BOARD.tftPowerPin >= 0) {
    pinMode(BOARD.tftPowerPin, OUTPUT);
    digitalWrite(BOARD.tftPowerPin, HIGH);
  }
  delay(400);                                   // let the panel supply settle after a cold start
  button1.pin = BOARD.buttonPin;
  button2.pin = BOARD.button2Pin;
  if (button1.pin >= 0) pinMode(button1.pin, INPUT_PULLUP);
  if (button2.pin >= 0) pinMode(button2.pin, INPUT_PULLUP);

  const int *d = BOARD.tftDataPins;
  bus = new Arduino_ESP32LCD8(BOARD.tftDcPin, BOARD.tftCsPin, BOARD.tftWrPin, BOARD.tftRdPin,
                              d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
  extern bool tftFlip;                          // setting: panel mounted the other way (commercial board)
  appliedFlip = tftFlip;
  panel = new Arduino_ST7789(bus, BOARD.tftRstPin, (BOARD.tftRotation + (tftFlip ? 2 : 0)) % 4, true /* IPS */,
                             BOARD.tftWidth, BOARD.tftHeight,
                             BOARD.tftColOffset, 0, BOARD.tftColOffset, 0,
                             TDISPLAY_S3_INIT, sizeof(TDISPLAY_S3_INIT));
  if (!panel->begin()) {
    addLogMessage("[TFT Task] Display init FAILED");
    vTaskDelete(nullptr);
    return;
  }
  canvas = new TftCanvas(panel->width(), panel->height(), panel);
  if (canvas->begin(GFX_SKIP_OUTPUT_BEGIN)) {
    g = canvas;
  } else {
    addLogMessage("[TFT Task] Framebuffer allocation failed, drawing directly (may flicker)");
    delete canvas;
    canvas = nullptr;
    g = panel;
  }

  { extern uint8_t tftBrightnessStep; brightnessStep = lastOnStep = min<int>(tftBrightnessStep, 2); }
  if (BOARD.tftBacklightPin >= 0) {
    ledcAttach(BOARD.tftBacklightPin, 5000, 8);
    applyBacklight();
  }
  addLogMessage("[TFT Task] Display ready " + String(panel->width()) + "x" + String(panel->height()));

  bootScreenWithRecovery();
  lastUserActivity = millis();
  inputQueue = xQueueCreate(16, sizeof(uint8_t));
  encoderBegin();

  unsigned long lastDraw = 0;
  unsigned long lastActivity = 0;
  unsigned long lastButtonMs = 0;               // 0 = no button pressed yet (automatic mode)
  const unsigned long MANUAL_HOLD_MS = 15000;   // manual mode lasts 15 s after the last button press
  bool wasManual = false;
  bool activityShown = false;
  const unsigned long panelReadyMs = millis();
  bool panelChecked = false;                    // second init a few seconds after boot (cold start)
  drawPage();
  for (;;) {
    if (!panelChecked && millis() - panelReadyMs > 3000) {
      panelChecked = true;
      panelRestart("boot check");
      applyBacklight();
      lastDraw = 0;
    }
    extern bool tftFlip;
    if (tftFlip != appliedFlip && panel) {            // "Rotate 180°" changed (web / modem preset): apply live
      appliedFlip = tftFlip;
      panel->setRotation((BOARD.tftRotation + (appliedFlip ? 2 : 0)) % 4);
      addLogMessage(String("[TFT Task] Screen rotated ") + (appliedFlip ? "180°" : "back to normal"));
      lastDraw = 0;
    }
    int req = requestedStep;
    if (req >= 0) {                                   // brightness / power from the web interface
      requestedStep = -1;
      wakeScreen();
      brightnessStep = req;
      if (BRIGHTNESS_STEPS[brightnessStep] != 0) lastOnStep = brightnessStep;
      applyBacklight();
      addLogMessage("[TFT Task] Backlight " + String(BRIGHTNESS_STEPS[brightnessStep]) + " (web)");
      lastDraw = 0;
    }
    // Buttons become events too: button 1 short = push, long = push-long, button 2 = right
    int b1 = pollButton(button1);
    int b2 = pollButton(button2);
    uint8_t bev = 0;
    if (b1 == 1) bev = EV_PUSH;
    else if (b1 == 2) bev = EV_PUSH_LONG;
    if (bev && inputQueue) xQueueSend(inputQueue, &bev, 0);
    if (b2 == 1 && inputQueue) { bev = EV_RIGHT; xQueueSend(inputQueue, &bev, 0); }
    if (b2 == 2 && inputQueue) { bev = EV_RIGHT_LONG; xQueueSend(inputQueue, &bev, 0); }

    uint8_t ev;
    while (inputQueue && xQueueReceive(inputQueue, &ev, 0) == pdTRUE) {
      if (wakeScreen(true)) { lastDraw = 0; continue; }   // asleep: the first input only wakes the screen
      if (BRIGHTNESS_STEPS[brightnessStep] == 0 && ev != EV_RIGHT_LONG) {   // screen off: any input turns it on
        brightnessStep = lastOnStep;
        applyBacklight();
        lastButtonMs = millis(); lastDraw = 0;
        continue;
      }
      if (subPage) {                                    // a screen opened from the menu
        menuMs = millis();
        bool back = ev == EV_PUSH_LONG || ev == EV_RIGHT_LONG;
        if (subPage == SUB_WIFI) {
          back = wifiInput(ev, back);
        } else if (subPage == SUB_TG) {
          back = tgInput(ev, back);
        } else if (subPage == SUB_UPDATE && !back && ev == EV_PUSH) {
          CeUpdateState st = ceUpdateState();
          if (st == CEU_AVAILABLE || st == CEU_INSTALL_FAILED) {
            if (!updateArmed) updateArmed = true;
            else { updateArmed = false; ceUpdateRequestInstall(); }
          } else if (st == CEU_CHECK_FAILED || st == CEU_UP_TO_DATE) {
            if (st == CEU_CHECK_FAILED) ceUpdateRequestCheck(); else back = true;
          }
        } else if (ev == EV_PUSH || back) {
          back = true;
        }
        if (back && ceUpdateState() != CEU_DOWNLOADING && ceUpdateState() != CEU_RESTARTING) {
          subPage = SUB_NONE; menuMode = true; updateArmed = false;
          menuBuild();
        }
        lastButtonMs = millis(); lastDraw = 0;
        continue;
      }
      if (menuMode) {
        menuMs = millis();
        if (ev != EV_PUSH) restartArmed = false;
        if (ev == EV_RIGHT) menuSel = min(menuSel + 1, menuCount - 1);
        else if (ev == EV_LEFT) menuSel = max(menuSel - 1, 0);
        else if (ev == EV_PUSH_LONG || ev == EV_RIGHT_LONG) menuMode = false;
        else if (ev == EV_PUSH) {
          extern bool tftFlip;
          extern uint8_t tftBrightnessStep;
          uint8_t item = menuItems[menuSel];
          if (item != MI_RESTART) restartArmed = false;
          switch (item) {
            case MI_LINK_HEARD:
              menuMode = false;
              dmrLinkTgRequested = heardTg;
              addLogMessage("[TFT Task] Link TG " + String(heardTg) + " (heard) from the knob menu");
              break;
            case MI_TALKGROUPS:                             // chooser: favourites, BrandMeister, type, private
              menuMode = false; subPage = SUB_TG; tgView = TV_CHOOSER; tgChooseSel = 0;
              break;
            case MI_PRIV_CANCEL:
              dmrSetPrivateTarget(0, nullptr, "knob menu");
              menuBuild();
              break;
            case MI_UNLINK:
              menuMode = false;
              dmrUnlinkRequested = true;
              addLogMessage("[TFT Task] Unlink (4000) from the knob menu");
              break;
            case MI_WIFI: {
              menuMode = false; subPage = SUB_WIFI; wifiConnecting = -1; wifiSel = 0; wifiView = WV_SAVED;
              int slots[WIFI_SLOT_COUNT];
              int n = wifiSaved(slots);
              for (int i = 0; i < n; i++) if (WiFi.SSID() == wifiSlotSsid[slots[i]]) wifiSel = i;
              wifiStartScan();
              break;
            }
            case MI_QR:    menuMode = false; subPage = SUB_QR; break;
            case MI_TODAY: menuMode = false; subPage = SUB_TODAY; break;
            case MI_RADIO: menuMode = false; subPage = SUB_RADIO; break;
            case MI_CREDITS: menuMode = false; subPage = SUB_CREDITS; break;
            case MI_UPDATE:
              menuMode = false; subPage = SUB_UPDATE; updateArmed = false;
              if (ceUpdateState() != CEU_DOWNLOADING) ceUpdateRequestCheck();
              break;
            case MI_TIMEOUT: {
              int k = 0;
              for (int i = 0; i < (int)sizeof(TIMEOUT_STEPS); i++) if (TIMEOUT_STEPS[i] == tftScreenTimeoutMin) k = i;
              tftScreenTimeoutMin = TIMEOUT_STEPS[(k + 1) % sizeof(TIMEOUT_STEPS)];
              { extern void saveSettings(); saveSettings(); }
              break;
            }
            case MI_BATSAVER:
              tftBatterySaver = !tftBatterySaver;
              applyBacklight();
              { extern void saveSettings(); saveSettings(); }
              break;
            case MI_RESTART:
              if (!restartArmed) { restartArmed = true; break; }
              restartArmed = false; menuMode = false;
              addLogMessage("[TFT Task] Restart from the knob menu");
              rebootPending = true;
              drawSystemMessageScreen(); flush();
              delay(1200);
              ESP.restart();
              break;
            case MI_BRIGHTNESS:                           // high -> medium -> low (off has its own item)
              brightnessStep = (brightnessStep + 1) % ((int)sizeof(BRIGHTNESS_STEPS) - 1);
              lastOnStep = brightnessStep;
              tftBrightnessStep = brightnessStep;         // kept after a restart
              applyBacklight();
              { extern void saveSettings(); saveSettings(); }
              break;
            case MI_SCREEN_OFF:
              menuMode = false;
              brightnessStep = (int)sizeof(BRIGHTNESS_STEPS) - 1;
              applyBacklight();
              addLogMessage("[TFT Task] Screen off from the menu (turn or push the knob to wake)");
              break;
            case MI_ROTATE:
              tftFlip = !tftFlip;                           // applied by this task, saved for next boot
              { extern void saveSettings(); saveSettings(); }
              break;
            case MI_LANG:                                   // next language; the menu redraws in it
              tftLang = (tftLang + 1) % TFT_LANG_COUNT;
              { extern bool tftLangChosen; tftLangChosen = true; }
              addLogMessage(String("[TFT Task] Screen language: ") + TFT_LANG_CODE[tftLang]);
              { extern void saveSettings(); saveSettings(); }
              break;
            case MI_CWID:
              menuMode = false;
              cwidTestRequested = true;
              addLogMessage("[TFT Task] CW ID from the knob menu");
              break;
            default:
              menuMode = false;
          }
        }
        lastButtonMs = millis(); lastDraw = 0;
        continue;
      }
      if (page == PAGE_TALKGROUPS && tgSelectMode && ev != EV_RIGHT_LONG) {
        if (ev == EV_RIGHT) {
          tgSel = (tgSel + 1) % dmrFavoriteCount;
        } else if (ev == EV_LEFT) {
          tgSel = (tgSel + dmrFavoriteCount - 1) % dmrFavoriteCount;
        } else if (ev == EV_PUSH) {
          dmrLinkTgRequested = dmrFavorites[tgSel].tg;
          tgSelectMode = false;
        } else {
          tgSelectMode = false;                         // hold: back without linking
        }
        tgSelectMs = millis();
        lastButtonMs = millis();
        lastDraw = 0;
        continue;
      }
      switch (ev) {
        case EV_PUSH: {                                // knob push: menu (opens where it was left)
          menuMode = true; restartArmed = false; menuMs = millis();
          menuBuild();
          if (heardTg && getDmrCallInfo().active) menuSel = menuIndexOf(MI_LINK_HEARD);   // call on: link it
          break;
        }
        case EV_PUSH_LONG:                             // hold on a page: back to the main screen
          page = 0;
          break;
        case EV_RIGHT:                                 // next screen (manual mode for 15 s)
          page = (page + 1) % PAGE_COUNT;
          break;
        case EV_LEFT:                                  // previous screen
          page = (page + PAGE_COUNT - 1) % PAGE_COUNT;
          break;
        case EV_RIGHT_LONG:                            // hold button 2: drop the talkgroups (4000)
          dmrUnlinkRequested = true;
          addLogMessage("[TFT Task] Unlink (4000) triggered by button 2 hold");
          break;
      }
      if (ev != EV_PUSH_LONG && ev != EV_RIGHT_LONG) lastButtonMs = millis();
      lastDraw = 0;
    }

    // Manual mode: after a button press the chosen screen stays, also during calls, until
    // MANUAL_HOLD_MS without buttons. Then automatic again: back to the main screen, and calls /
    // pages take over the screen. System messages (updates, reboot) always take over.
    if (tgSelectMode && millis() - tgSelectMs > 10000) { tgSelectMode = false; lastDraw = 0; }
    bool busyUpdate = ceUpdateState() == CEU_DOWNLOADING || ceUpdateState() == CEU_RESTARTING;
    bool typing = (subPage == SUB_WIFI && wifiView >= WV_KEYS) || (subPage == SUB_TG && tgView >= TV_TYPE);
    unsigned long idleLimit = !subPage ? 15000UL : typing ? 180000UL : 60000UL;
    if ((menuMode || subPage) && !busyUpdate && millis() - menuMs > idleLimit) {
      menuMode = false; subPage = SUB_NONE; restartArmed = updateArmed = false; menuSel = 0; lastDraw = 0;
    }
    if (subPage || menuMode) lastButtonMs = millis();             // keep manual mode while a menu is open
    if (subPage == SUB_WIFI) {
      if (wifiPollScan()) lastDraw = 0;
      if (wifiView == WV_TRYING) {
        WifiTryState st = wifiTryState();
        if (st == WIFI_TRY_OK) {
          wifiTryClear();
          int saved = wifiTrySavedSlot();
          memset(kbText, 0, sizeof(kbText)); kbLen = 0;
          int slots[WIFI_SLOT_COUNT];
          int n = wifiSaved(slots);
          for (int i = 0; i < n; i++) if (slots[i] == saved) wifiSel = i;
          wifiView = WV_SAVED;
          tftNotify(TFT_N("WI-FI"), TFT_N("Connected and saved"), tftPrivacy ? "Cafe guest" : kbSsid, 3000);
          wifiStartScan();
          lastDraw = 0;
        } else if (st == WIFI_TRY_FAILED) {
          wifiTryClear();
          if (tryWasOpen) { wifiView = WV_SCAN; } else { wifiView = WV_KEYS; tryFailed = true; }
          lastDraw = 0;
        }
      }
      if (wifiConnecting >= 0 && (wifiSwitchResult != 0 || millis() - wifiConnectMs > 30000)) {
        wifiConnecting = -1; lastDraw = 0;
        if (wifiSwitchResult == 1) { tftNotify(TFT_N("WI-FI"), TFT_N("Connected"), WiFi.SSID().c_str(), 2500); }
      }
    }
    if (subPage == SUB_TG && tgView == TV_PRIV_LOOKUP && ridState() != RID_BUSY) {
      RidState rs = ridState();
      if (rs == RID_FOUND || (allDigits(tgKbText) && rs != RID_IDLE)) { tgView = TV_PRIV_CONFIRM; lastDraw = 0; }   // an ID works without a name
      else if (rs == RID_NOT_FOUND) { tgView = TV_PRIV_KEYS; lastDraw = 0; }
    }
    static uint8_t shownUpd = 255;
    if (subPage == SUB_UPDATE && shownUpd != ceUpdateState()) { shownUpd = ceUpdateState(); lastDraw = 0; }
    static unsigned long subRefresh = 0;
    if ((subPage == SUB_WIFI || subPage == SUB_TODAY || subPage == SUB_UPDATE || subPage == SUB_TG) && millis() - subRefresh > 1000) {
      subRefresh = millis(); lastDraw = 0;
    }
    bool manual = lastButtonMs != 0 && millis() - lastButtonMs < MANUAL_HOLD_MS;
    if (wasManual && !manual) {
      page = 0;
      lastDraw = 0;
    }
    wasManual = manual;

    // Activity is checked and redrawn ~8x per second (pulsing dot, duration, progress). This also
    // ends finished calls/pages, so it runs even when the backlight is off.
    if (millis() - lastActivity >= 120) {
      lastActivity = millis();
      pulsePhase = (pulsePhase + 1) % 6;
      bool shown;
      if (drawSystemMessageScreen()) {
        shown = true;
      } else if (!manual) {
        shown = drawVoiceActivityScreen(pulsePhase);
      } else {
        expireActivity();
        shown = (page == 0 && getDmrCallInfo().active);   // live call page keeps animating
        if (shown) drawPage();
      }
      if (!shown && activityShown) lastDraw = 0;     // activity ended: back to the page at once
      activityShown = shown;
      if (shown) wakeScreen();                       // calls / pages / system messages wake the screen
    }
    batteryReport();
    screenTimeoutCheck();
    {                                                // panel keep-alive: every 5 s and after each call
      static unsigned long lastRefreshMs = 0;
      static bool wasActivity = false;
      bool callEnded = wasActivity && !activityShown;
      wasActivity = activityShown;
      if (callEnded || millis() - lastRefreshMs > 5000) {
        lastRefreshMs = millis();
        panelRefresh();
        if (!screenAsleep) applyBacklight();
      }
    }
    if (snapshotRequested && !activityShown) lastDraw = 0;   // web wants a frame: draw now
    // idle page: once per second, faster while DMRD packets flow (so the data arrows light up)
    unsigned long pageInterval = (dataFlowing(dmrLastNetTxMs) || dataFlowing(dmrLastNetRxMs)) ? 150 : 1000;
    if (!activityShown && millis() - lastDraw > pageInterval) {
      drawPage();
      lastDraw = millis();
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

const uint16_t *tftFramebuffer(int &width, int &height) {
  if (!canvas) return nullptr;
  width = canvas->width();
  height = canvas->height();
  if (!webSnapshot) {
    webSnapshot = (uint16_t *)heap_caps_malloc((size_t)width * height * 2, MALLOC_CAP_SPIRAM);
    if (!webSnapshot) return nullptr;
  }
  // Ask the TFT task for the next complete frame (it redraws within ~20-120 ms) and wait for it
  snapshotReady = false;
  snapshotRequested = true;
  for (int i = 0; i < 50 && !snapshotReady; i++) vTaskDelay(pdMS_TO_TICKS(10));
  if (!snapshotReady) {                       // e.g. backlight off (nothing is drawn)
    snapshotRequested = false;
    return nullptr;
  }
  return webSnapshot;
}

int tftGetBrightnessStep() {
  int req = requestedStep;
  return req >= 0 ? req : brightnessStep;
}

void tftSetBrightnessStep(int step) {
  if (step < 0 || step >= (int)sizeof(BRIGHTNESS_STEPS)) return;
  requestedStep = step;
  extern uint8_t tftBrightnessStep;
  if (step < (int)sizeof(BRIGHTNESS_STEPS) - 1 && tftBrightnessStep != step) {   // a level, not "off": saved
    tftBrightnessStep = step;
    extern void saveSettings();
    saveSettings();
  }
}

void tftSetPower(bool on) {
  tftSetBrightnessStep(on ? lastOnStep : (int)sizeof(BRIGHTNESS_STEPS) - 1);
}

void initTftTask() {
  if (xTaskCreatePinnedToCore(tftTask, "TFT Task", 6144, nullptr, 1, nullptr, 1) != pdPASS)
    addLogMessage("[TFT] Task creation FAILED");
}

#endif // BOARD_HAS_TFT
