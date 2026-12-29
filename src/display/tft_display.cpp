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

#include "src/system/system_prefs.h"
#include "src/display/tft_display.h"
#include "src/system/system_rfcmd.h"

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
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>
#include "src/system/system_wifi.h"
#include <qrcode.h>
#include "src/display/worldmap_data.h"
#include "src/display/flags_data.h"
#include "src/system/system_modem.h"   // mmdvmReady, modemPresent
#if defined(BOARD_CE_MAX)
#include "src/display/touch_xpt2046.h"   // CE Max: XPT2046 touch bar
#endif
#include "src/mmdvm/mmdvm_dmr.h"       // dmrLastNetTxMs / dmrLastNetRxMs (data arrows)
#include "src/mmdvm/mmdvm_mode.h"      // multi-mode core: active mode, mode switch
#include "src/mmdvm/mmdvm_ysf.h"       // YSF reflector, link state
#include "src/system/system_ysfdir.h"   // YSF reflector list
#include "src/system/system_fcsdir.h"   // FCS room names
#include "src/mmdvm/mmdvm_dstar.h"     // D-Star reflector, link state
#include "src/system/system_dstardir.h"  // D-Star reflector list
#include "src/mmdvm/mmdvm_m17.h"       // M17 reflector, link state (CE_HAS_M17 builds)
#include "src/system/system_m17dir.h"   // M17 reflector list
#include "src/system/system_xlxdir.h"   // XLX reflector list (DMR network XLX)
#include "src/system/system_tgdir.h"    // BrandMeister talkgroup list, RadioID lookup
#include "src/system/system_profiles.h"  // configuration profiles (menu: Profiles)
#include "src/system/system_bmapi.h"    // BrandMeister / TGIF Manager (static talkgroups)
#include "src/system/system_hose.h"     // BrandMeister talkgroups active now (BM LIVE page)
#include "src/system/callsign_country.h" // flag from a callsign prefix (BM LIVE page)
#include "src/mmdvm/mmdvm_p25.h"       // P25 talkgroup (reflector), link state
#include "src/mmdvm/mmdvm_nxdn.h"      // NXDN talkgroup (reflector), link state
#include "src/mmdvm/mmdvm_ysf2dmr.h"   // C4FM > DMR cross mode: talkgroup
#include "src/mmdvm/mmdvm_nxdn2dmr.h"  // NXDN > DMR cross mode: talkgroup (upstream bae398a, PD2EMC)
#include "src/mmdvm/mmdvm_dmr2ysf.h"   // DMR > YSF cross mode (upstream edbaef6, PD2EMC)
#include "src/mmdvm/mmdvm_dmr2nxdn.h"  // DMR > NXDN cross mode (upstream cf0e119, PD2EMC)
#include "src/system/system_p25nxdndir.h"   // P25 / NXDN reflector lists
#include "src/system/system_telemetry.h"     // anonymous usage ping (menu: Statistics)
#include "src/services/service_mqtt.h"  // publishMqtt (battery)

extern String userCallsign;
extern String firmwareVersion;
extern String dmrServer;
extern String hotspotLocation;
// Privacy mode (console "set privacy 1"): sample values instead of the owner's callsign, Wi-Fi name,
// addresses and location, for photos and documentation screenshots. Display only.
extern bool tftPrivacy;   // defined in system_console.cpp (also built without a TFT)
static String shownCallsign() { return tftPrivacy ? String("N0CALL") : (userCallsign.length() ? userCallsign : String("NOCALL")); }
extern bool modeDmrEnabled, modeDstarEnabled, modeYsfEnabled, modeM17Enabled;
// M17 exists only in CE_HAS_M17 builds: these keep the screen code free of #ifdefs
#ifdef CE_HAS_M17
static bool tftM17Linked() { return m17Linked(); }
static String tftM17Name() { return m17Settings.reflName[0] ? m17LinkedName() : String(""); }
static const char *tftM17State() { return m17LinkStateName(m17LinkState()); }
#else
static bool tftM17Linked() { return false; }
static String tftM17Name() { return String(""); }
static const char *tftM17State() { return ""; }
#endif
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
#if defined(BOARD_CE_MAX)
static bool touchBarDirty = true;           // the touch bar under the scaled screen must be drawn again
#endif


// ---------------------------------------------------------------------------------------------
// Screen language and text outside ASCII
// ---------------------------------------------------------------------------------------------
// tft_i18n.h (tools/tft_i18n_build.py) holds the translations and the bitmaps of every character
// outside ASCII the screen knows: accented Latin letters drawn like the 5x7 font, Japanese from
// the Misaki 8x8 font, Simplified Chinese (screen in Chinese only) from Fusion Pixel 12x12. Text stays
// a grid of 6 px cells: ASCII and Latin letters take one cell,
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

// P25 / NXDN: the talkgroup link of the active mode (nullptr when neither is active)
static TgReflLink *tgrLink() {
  return mmdvmActiveMode == MMDVM_MODE_P25 ? &p25Link : mmdvmActiveMode == MMDVM_MODE_NXDN ? &nxdnLink : nullptr;
}
static String tgrLinkText(const TgReflLink &l) {      // "TG 31665" / "no talkgroup"
  return l.s.reflId ? String("TG ") + String(l.s.reflId) : String(TR("no talkgroup"));
}

// Translated text with its "%s" filled in; the translation decides where they go
static String TRF(const char *en, const String &a, const String &b = String()) {
  String t = tftTr(en);
  int i = t.indexOf("%s");
  if (i >= 0) { t = t.substring(0, i) + a + t.substring(i + 2); i = t.indexOf("%s", i + a.length()); }
  if (i >= 0) t = t.substring(0, i) + b + t.substring(i + 2);
  return t;
}

static int findCp(const uint16_t *table, int count, uint32_t cp) {
  int lo = 0, hi = count - 1;
  while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (table[mid] == cp) return mid;
    if (table[mid] < cp) lo = mid + 1; else hi = mid - 1;
  }
  return -1;
}
static int glyphIndex(uint32_t cp) { return findCp(TFT_GLYPH_CP, TFT_GLYPH_COUNT, cp); }
// The 12x12 Chinese characters: many exist in Japanese too, with other strokes, so only for a Chinese screen
static int zhIndex(uint32_t cp) { return tftLang == TFT_LANG_ZH ? findCp(TFT_ZH_CP, TFT_ZH_COUNT, cp) : -1; }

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
  if (zhIndex(cp) >= 0) return 2;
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

// A Chinese 12x12 character is 24 px high at size 2: the top bar has 20, so there it is size 1
static bool hasZh(const char *s) {
  while (s && *s) if (zhIndex(utf8Next(s)) >= 0) return true;
  return false;
}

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
  // 12x12 in the two cells of 12 px; higher than the 8 px line, so centred on the ASCII letters next to it
  void drawZh(int i) {
    int16_t sx = textsize_x, sy = textsize_y, y0 = cursor_y - 3 * sy;
    if (textbgcolor != textcolor) fillRect(cursor_x, cursor_y, 12 * sx, 8 * sy, textbgcolor);
    const uint8_t *b = TFT_ZH_BITS[i];
    for (int y = 0; y < 12; y++)
      for (int x = 0; x < 12; x++) {
        int bit = y * 12 + x;
        if (b[bit >> 3] & (0x80 >> (bit & 7))) fillRect(cursor_x + x * sx, y0 + y * sy, sx, sy, textcolor);
      }
    cursor_x += 12 * sx;
  }
  void drawGlyph(uint32_t cp) {
    int z = zhIndex(cp);
    if (z >= 0) { drawZh(z); return; }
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
static const int TFT_PAGE_COUNT = 6;  // pages the knob turns through (see PAGE_COUNT)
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

// ---- Big list rows (menu, update): readable on a 1.9" screen in the sun --------------------------
// Rows use the double-size font (12 x 16 px). A label that does not fit is cut on the rows that are
// not selected ("..") and scrolls slowly on the selected one, so nothing is lost and nothing shrinks.
static bool bigScrolling = false;        // a selected row is scrolling: the task redraws faster
static String tftSkip(const String &s, int cols) {   // the text after its first `cols` cells
  const char *p = s.c_str();
  int n = 0;
  while (*p && n < cols) { n += cellsOf(utf8Next(p)); }
  return String(p);
}
static void bigRow(const String &text, int16_t x, int16_t y, int maxCols, uint16_t colour, bool sel) {
  struct Scroll { int16_t y; String text; unsigned long since, seen; };
  static Scroll sc[3] = {{-1, "", 0, 0}, {-1, "", 0, 0}, {-1, "", 0, 0}};   // one per row that may scroll
  g->setTextSize(2);
  g->setTextColor(colour);
  g->setCursor(x, y);
  int cols = tftCols(text);
  if (cols <= maxCols) { g->print(text); return; }
  if (!sel) { g->print(tftFit(text, maxCols - 2)); g->print(".."); return; }
  Scroll *k = nullptr;
  for (auto &e : sc) if (e.y == y) k = &e;
  if (!k) { k = &sc[0]; for (auto &e : sc) if (e.since < k->since) k = &e; k->y = y; k->text = ""; }
  // a new text, or the selection came back to this row: start again from the beginning
  if (text != k->text || millis() - k->seen > 700) { k->text = text; k->since = millis(); }
  k->seen = millis();
  bigScrolling = true;
  long t = (long)(millis() - k->since) - 2000;              // 2 s to read the start, then 3 cells/s
  int loop = cols + 4;
  int off = t > 0 ? (int)((t / 330) % loop) : 0;
  g->print(tftFit(tftSkip(text + "    " + text, off), maxCols));
}

// Battery calibration factor (see ce_logic.h): NVS "hwcal", the same as the original firmware, so a
// factory reset (which clears "mmdvm") keeps it: it belongs to the hardware.
static float   batteryCalFactor = 1.0f;
static uint8_t batteryCalSrc = BATCAL_SRC_NONE;
static bool    batteryCalLoaded = false;
static void batteryCalLoad() {
  if (batteryCalLoaded) return;
  batteryCalLoaded = true;
  Preferences p;
  if (!p.begin("hwcal", true)) return;
  float f = p.getFloat("bat_cal", 1.0f);
  uint8_t src = p.getUChar("bat_src", BATCAL_SRC_FULL);   // none stored (first original version): by hand
  p.end();
  if (f >= BATCAL_METER_MIN && f <= BATCAL_METER_MAX && fabsf(f - 1.0f) >= 0.0005f) {
    batteryCalFactor = f;
    batteryCalSrc = src <= BATCAL_SRC_METER ? src : BATCAL_SRC_FULL;
  }
}

static int batteryPercent(float volts) { return batteryPercentCurve(volts); }

// Battery voltage: 16 ADC readings averaged (removes ADC noise), 1:2 divider on the board.
// Raw = as the ADC sees it; batteryVolts() = with this unit's calibration factor applied.
static float batteryVoltsRaw() {
  if (BOARD.batteryPin < 0) return 0;
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(BOARD.batteryPin);
  return sum / 16.0f * 2 / 1000.0f;
}
static float batteryVolts() {
  batteryCalLoad();
  return batteryVoltsRaw() * batteryCalFactor;
}

// Battery or USB indicator, right-aligned at (rightX, y), text size 1
// Returns the left x of what was drawn (rightX when nothing)
// The board has no USB sense line: "USB" is guessed from the voltage (the charger lifts it to ~4.4 V).
// Smoothed (moving average) with hysteresis, so it does not flip around 4.3 V when the battery is
// nearly full. A full battery on USB can still read ~4.2 V: then it shows 100 %, which is also true.
static const float USB_ON_V = 4.35f, USB_OFF_V = 4.25f;
static float batteryAvg = 0;
static bool  onUsb = false;
static bool  batteryPresent = true;     // false under BAT_ABSENT_V: bare board, no cell

// On the S3 the USB port itself says when a computer is on it (USB-Serial-JTAG start-of-frame timer,
// as Meshtastic does for boards without a VBUS pin). A wall charger sends no frames, so the voltage
// still decides there; this only removes the doubt of a full cell on a computer port reading <4.35 V.
#include <soc/soc_caps.h>
#if SOC_USB_SERIAL_JTAG_SUPPORTED
#include <driver/usb_serial_jtag.h>
static bool usbHostPlugged() { return usb_serial_jtag_is_connected(); }
#else
static bool usbHostPlugged() { return false; }
#warning "no USB-Serial-JTAG: USB detected by voltage only"
#endif

// Backlight at the chosen step; with the battery saver on and no USB, "high" becomes "medium"
extern bool tftBatterySaver;            // setting (NVS "tft_batsave")
static void applyBacklight() {
  int step = brightnessStep;
  if (tftBatterySaver && BOARD.hasBattery && !onUsb && step == 0) step = 1;
  setBacklight(BRIGHTNESS_STEPS[step]);
}
static int batteryRemainingMin = -1;    // estimate on battery, -1 = not known yet

// RF transmit draws extra current and the cell sags for the duration (and a moment after), so the %
// would dip on every call and a calibration running during calls would average the sag in. Readings
// are skipped while the modem is on the air (dmrTxActive: every voice mode, set by the mode core;
// pocsagTxInProgress: POCSAG pages and CW ID) and for BAT_TX_RECOVER_MS after. Same rule as the
// original firmware (javastraat/esp32_mmdvm_hotspot ff582af), so both read the battery the same way.
extern volatile bool pocsagTxInProgress;
static const unsigned long BAT_TX_RECOVER_MS = 3000;
static bool batteryTxBusy() {
  static unsigned long lastTxMs = 0;
  if (dmrTxActive || pocsagTxInProgress) { lastTxMs = millis(); return true; }
  return lastTxMs && millis() - lastTxMs < BAT_TX_RECOVER_MS;
}
static float batterySmoothed() {
  float v = batteryVolts();
  if (batteryAvg > 0 && batteryTxBusy()) return batteryAvg;   // transmitting: keep the last value
  batteryAvg = (batteryAvg <= 0) ? v : batteryAvg + (v - batteryAvg) * 0.1f;   // ~10 readings
  batteryPresent = batteryAvg >= BAT_ABSENT_V;
  if (!batteryPresent || usbHostPlugged()) onUsb = true;  // no cell: it can only be running on USB
  else if (!onUsb && batteryAvg > USB_ON_V) onUsb = true;
  else if (onUsb && batteryAvg < USB_OFF_V) onUsb = false;
  return batteryAvg;
}

// Fixed 4-character slot (24 px), text right-aligned in it, so the icons left of it never move
static int16_t drawBattery(int16_t rightX, int16_t y) {
  const int16_t SLOT_W = 4 * 6;
  if (!BOARD.hasBattery) return rightX;
  float v = batteryAvg > 0 ? batteryAvg : batterySmoothed();   // sampled every 2 s in the task loop
  int pct = batteryPercent(v);
  String txt = (onUsb || !batteryPresent) ? String("USB") : String(pct) + "%";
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

#ifdef CE_EDITION_BM
// ---- BrandMeister Edition: anniversary intro (about 7 s, the recovery presses still count) ------
// A community tribute: BrandMeister started in June 2014 (Artem Prilutskiy, R3ABM) and its first
// master servers went on the air at the end of 2015. Figures rounded down from public counts of
// late 2026 (about 48 masters, 7,000 repeaters and 19,000 hotspots online), so they stay true.
// The years come from the build date, so every release counts on its own.
static const int BM_FOUNDED = 2014;
static int bmBuildYear() { return atoi(__DATE__ + 7); }          // "Dec 11 2026" -> 2026
static uint32_t bmFactSeed = 0;
static const char *const BM_FACTS[] = {
  "TG 91: the whole world in one talkgroup",
  "TG 9990: Parrot, hear your own signal",
  "Private call 4000: unlink everything",
  "Started in 2014 by Artem R3ABM",
  "Brandmeister: German for fire chief",
  "Brand new master, since 2014",
};
struct BmSite { int16_t lat, lon; };                               // a few master countries
static const BmSite BM_SITES[] = {
  {52, 5}, {51, 10}, {52, -1}, {42, 12}, {40, -4}, {56, 38}, {39, -77}, {34, -118}, {45, -75},
  {-23, -46}, {-33, -70}, {-34, 18}, {14, 121}, {35, 139}, {-34, 151}, {1, 104}, {19, -99}, {38, 23},
};
static const int BM_NSITES = sizeof(BM_SITES) / sizeof(BM_SITES[0]);

static uint16_t bmMix(uint16_t a, uint16_t b, int k) {             // k 0..255 from a to b
  int r = (((a >> 11) & 31) * (255 - k) + ((b >> 11) & 31) * k) / 255;
  int gg = (((a >> 5) & 63) * (255 - k) + ((b >> 5) & 63) * k) / 255;
  int bb = ((a & 31) * (255 - k) + (b & 31) * k) / 255;
  return (r << 11) | (gg << 5) | bb;
}
static void bmSky() {                                              // night gradient
  const uint16_t top = RGB565(4, 10, 24), bot = RGB565(16, 30, 48);
  for (int y = 0; y < g->height(); y++) g->drawFastHLine(0, y, g->width(), bmMix(top, bot, y * 255 / g->height()));
}
static void bmConfetti(unsigned long t, int n) {
  static const uint16_t COL[] = {RGB565(255, 140, 40), RGB565(255, 200, 70), RGB565(110, 230, 150), RGB565(240, 240, 255)};
  for (int i = 0; i < n; i++) {
    uint32_t h = (i + 1) * 2654435761u;
    int x = (h >> 8) % g->width();
    int speed = 30 + (h >> 20) % 50;                               // px per second
    int y = (int)(((t * speed) / 1000 + (h >> 4) % 200) % (g->height() + 20)) - 10;
    int sway = (int)(4 * sinf((t / 300.0f) + i));
    uint16_t c = COL[(h >> 12) & 3];
    if ((h >> 3) & 1) g->fillRect(x + sway, y, 3, 2, c); else g->fillRect(x + sway, y, 2, 3, c);
  }
}
static void bmProject(float lat, float lon, int &x, int &y) {     // the big dotted map: 300 x 121
  x = 10 + (int)((lon + 180.0f) / 360.0f * 300.0f);
  y = 6 + (int)((WORLDMAP_LAT_TOP - lat) / (WORLDMAP_LAT_TOP - WORLDMAP_LAT_BOTTOM) * 121.0f);
}
static void bmDots(int reveal) {                                    // land as a dot matrix, left to right
  const uint16_t c = RGB565(55, 100, 120);
  for (int y = 0; y < WORLDMAP_H; y += 2)
    for (int x = 0; x < WORLDMAP_W && x * 300 / WORLDMAP_W < reveal; x += 2)
      if (WORLDMAP_BITS[y * WORLDMAP_ROW_BYTES + (x >> 3)] & (0x80 >> (x & 7)))
        g->fillRect(10 + x * 300 / WORLDMAP_W, 6 + y * 121 / WORLDMAP_H, 2, 2, c);
}

static unsigned long bmIntroFrom = 0;          // console preview: start time, 0 = off
static long bmIntroAt = -1;                    // frozen at this time (ms) for screenshots, -1 = play
void tftBmIntro(long atMs) { if (atMs < 0) bmFactSeed = esp_random(); bmIntroAt = atMs; bmIntroFrom = millis() ? millis() : 1; }
static void drawBmIntro(unsigned long t, const char *hint) {
  const int years = bmBuildYear() - BM_FOUNDED;
  const uint16_t ORANGE = RGB565(255, 140, 40), GOLD = RGB565(255, 200, 70);
  bmSky();
  if (t < 2400) {                                                  // 1. the anniversary
    bmConfetti(t, 40);
    int slide = t < 500 ? (int)(500 - t) / 5 : 0;
    String n = String(years);
    int16_t nx = 20 - slide, nw = n.length() * 48;
    g->setTextSize(8);
    g->setTextColor(RGB565(90, 40, 10)); g->setCursor(nx + 4, 44); g->print(n);   // shadow
    g->setTextColor(GOLD); g->setCursor(nx, 40); g->print(n);
    int16_t tx = max(nx + nw + 14, 132) + slide;
    g->setTextSize(2);
    g->setTextColor(RGB565_WHITE); g->setCursor(tx, 42); g->print("YEARS OF");
    g->setTextColor(ORANGE); g->setCursor(tx, 64); g->print("BRANDMEISTER");
    g->setTextColor(C_MUTED); g->setCursor(tx, 88); g->print(String(BM_FOUNDED) + " - " + String(bmBuildYear()));
    if (t > 900) centerText("Thank you, sysops and hams worldwide", 130, 1, C_GREEN);
    g->drawFastHLine(20, 120, g->width() - 40, bmMix(C_BG, ORANGE, min(255, (int)t / 4)));
  } else if (t < 4800) {                                           // 2. one network around the world
    unsigned long u = t - 2400;
    bmDots(min(300, (int)u / 3));
    int shown = min(BM_NSITES, (int)(u / 90));
    static int order[BM_NSITES];                                   // west to east, so the arcs chain
    for (int i = 0; i < BM_NSITES; i++) order[i] = i;
    for (int i = 1; i < BM_NSITES; i++)
      for (int j = i; j > 0 && BM_SITES[order[j]].lon < BM_SITES[order[j - 1]].lon; j--) std::swap(order[j], order[j - 1]);
    for (int i = 0; i + 1 < shown; i++) {                          // arcs between neighbours, a packet on each
      int x1, y1, x2, y2;
      bmProject(BM_SITES[order[i]].lat, BM_SITES[order[i]].lon, x1, y1);
      bmProject(BM_SITES[order[i + 1]].lat, BM_SITES[order[i + 1]].lon, x2, y2);
      float cx = (x1 + x2) / 2.0f, cy = min(y1, y2) - 6 - abs(x2 - x1) * 0.25f;
      int px = x1, py = y1;
      float pk = fmodf(u / 700.0f + i * 0.37f, 1.0f);
      for (int k = 1; k <= 12; k++) {
        float q = k / 12.0f, a1 = (1 - q) * (1 - q), b1 = 2 * (1 - q) * q, c1 = q * q;
        int qx = (int)(a1 * x1 + b1 * cx + c1 * x2), qy = (int)(a1 * y1 + b1 * cy + c1 * y2);
        g->drawLine(px, py, qx, qy, RGB565(110, 65, 30));
        px = qx; py = qy;
      }
      float a1 = (1 - pk) * (1 - pk), b1 = 2 * (1 - pk) * pk, c1 = pk * pk;
      g->fillCircle((int)(a1 * x1 + b1 * cx + c1 * x2), (int)(a1 * y1 + b1 * cy + c1 * y2), 1, RGB565_WHITE);
    }
    for (int i = 0; i < shown; i++) {
      int x, y; bmProject(BM_SITES[order[i]].lat, BM_SITES[order[i]].lon, x, y);
      int r = 2 + (int)((u / 120 + i) % 4);
      g->drawCircle(x, y, r + 2, RGB565(120, 70, 30));
      g->fillCircle(x, y, 2, GOLD);
    }
    g->fillRect(0, 128, g->width(), 42, RGB565(6, 14, 28));
    long count = min(25000L, (long)u * 25000L / 1600L);
    String cs = String(count / 1000) + "," + (count % 1000 < 100 ? (count % 1000 < 10 ? "00" : "0") : "") + String(count % 1000) + "+";
    g->setTextSize(3); g->setTextColor(GOLD); g->setCursor(10, 133); g->print(cs);
    g->setTextSize(1); g->setTextColor(C_MUTED); g->setCursor(12, 159); g->print("repeaters + hotspots online");
    g->setTextSize(2); g->setTextColor(C_GREEN); g->setCursor(204, 134); g->print("48");
    g->setTextSize(1); g->setCursor(232, 140); g->print("masters");
    g->setTextColor(RGB565_WHITE); g->setCursor(204, 157); g->print("1 network");
  } else {                                                         // 3. the edition
    bmConfetti(t, 14);
    unsigned long u = t - 4800;
    int drop = u < 400 ? (int)(400 - u) / 10 : 0;
    centerText("BRANDMEISTER", 16 - drop, 3, ORANGE);
    centerText("E D I T I O N", 46, 2, RGB565_WHITE);
    g->drawFastHLine(60, 68, g->width() - 120, ORANGE);
    String y = String(years) + " years connecting hams worldwide";
    centerText(y, 76, 1, GOLD);
    centerText(BM_FACTS[bmFactSeed % (sizeof(BM_FACTS) / sizeof(BM_FACTS[0]))], 92, 1, C_MUTED);
    centerText(String(ceVersion()), 108, 2, RGB565_WHITE);
    centerText("PD2EMC & PD8JO, PU2TQF  -  unofficial tribute", 132, 1, C_DIM);
    if (hint && hint[0]) centerText(hint, 150, 1, C_DIM);
  }
  flush();
}
#endif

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
#ifdef CE_EDITION_BM
  const unsigned long INTRO_MS = 7200;
  bmFactSeed = esp_random();
  unsigned long showMs = INTRO_MS, lastFrame = 0;
#else
  const unsigned long showMs = SHOW_MS;
#endif
  drawBootScreen(TR("Press 3x for recovery"));
  int presses = 0;
  unsigned long start = millis();
  while (millis() - start < showMs) {
#ifdef CE_EDITION_BM
    if (millis() - lastFrame >= 40) { lastFrame = millis(); drawBmIntro(millis() - start, TR("Press 3x for recovery")); }
#endif
    if (pollButton(button1) == 1 && ++presses >= PRESSES) {
      addLogMessage("[TFT] Recovery: triple-press detected, asking for confirm");
      drawRecoveryScreen(TR("Reset all settings?"), TR("Press 3x to confirm"), TR("Wait to cancel"));
      int confirms = 0;
      unsigned long cstart = millis();
      while (millis() - cstart < CONFIRM_MS) {
        if (pollButton(button1) == 1 && ++confirms >= PRESSES) {
          addLogMessage("[TFT] Recovery: confirmed - clearing NVS and rebooting");
          drawRecoveryScreen(TR("Clearing NVS..."), TR("Rebooting..."), "");
          PrefsGuard prefsGuard;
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
//   STARTING = no answer from the modem yet, the start-up still tries (init, quick retries)
//   NO MODEM = the modem gave no answer at init and the retries (not connected / wrong pins in Modem Settings)
//   IDLE    = connected, nobody talking;  OFFLINE = DMR enabled but not logged in
static int16_t drawStateBadge(bool live, bool fromRf, bool draw) {
  const char *state;
  uint16_t bg, fg;
  if (live && fromRf) {
    state = "RX";      bg = RGB565(40, 170, 80);   fg = RGB565_WHITE;
  } else if (live) {
    state = "TX";      bg = RGB565(230, 40, 40);   fg = RGB565_WHITE;
  } else if (modemSearching()) {                  // not answered yet, the start-up still tries
    state = TR("STARTING"); bg = C_ORANGE;             fg = RGB565_BLACK;
  } else if (mmdvmReady && !modemPresent) {
    state = TR("NO MODEM"); bg = RGB565(220, 50, 50);  fg = RGB565_WHITE;
  } else if ((modeDmrEnabled && !dmrLoggedIn) || (mmdvmActiveMode == MMDVM_MODE_YSF && !ysfLinked()) ||
             (mmdvmActiveMode == MMDVM_MODE_YSF2DMR && (!dmrLoggedIn || !ysf2dmrTg)) ||
             (mmdvmActiveMode == MMDVM_MODE_NXDN2DMR && (!dmrLoggedIn || !nxdn2dmrTg)) ||
             (mmdvmActiveMode == MMDVM_MODE_DMR2YSF && !ysfLinked()) ||
             (mmdvmActiveMode == MMDVM_MODE_DMR2NXDN && !nxdnLink.linked()) ||
             (tgrLink() && !tgrLink()->linked())) {
    state = TR("OFFLINE"); bg = C_ORANGE;              fg = RGB565_BLACK;
  } else if ((mmdvmActiveMode == MMDVM_MODE_DSTAR && !dstarLinked()) || (mmdvmActiveMode == MMDVM_MODE_M17 && !tftM17Linked())) {
    state = TR("OFFLINE"); bg = C_ORANGE;              fg = RGB565_BLACK;
  } else {
    state = TR("IDLE"); bg = RGB565(60, 75, 85);    fg = RGB565_WHITE;
  }
  int size = hasZh(state) ? 1 : 2;
  int16_t w = (int16_t)tftCols(state) * 6 * size + 12;
  int16_t x = g->width() / 2 - w / 2;
  if (draw) {
    g->fillRoundRect(x, 2, w, 16, 4, bg);
    g->setTextSize(size);
    g->setTextColor(fg);
    g->setCursor(x + 6, size == 1 ? 7 : 3);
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
  if (tftCols(title) > maxChars || hasZh(title.c_str())) {   // too long for the big font next to the badge: half size, uncut
    g->setTextSize(1);
    g->setCursor(6, 7);
    g->print(tftFit(title, maxChars * 2));
  } else {
    g->setTextSize(2);
    g->setCursor(6, 3);
    g->print(title);
  }
  g->setTextSize(2);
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
  if (footerDots >= 0) {                // the pages: where am I, for knob navigation
    const int n = TFT_PAGE_COUNT, gap = 10;
    int x0 = g->width() / 2 - (n - 1) * gap / 2;
    for (int i = 0; i < n; i++)
      if (i == footerDots) g->fillCircle(x0 + i * gap, g->height() - 7, 3, C_GREEN);
      else g->fillCircle(x0 + i * gap, g->height() - 7, 2, RGB565(60, 80, 90));
  }
  g->setTextSize(1);
  g->setTextColor(C_DIM);
  g->setCursor(6, g->height() - 11);
  g->print(ceVersion());                  // the Community Edition release, as users report it
  if (*CE_EDITION_SHORT) { g->setTextColor(C_GREEN); g->print(" " CE_EDITION_SHORT); }   // BrandMeister Edition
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
  g->setCursor(6, tftLang == TFT_LANG_ZH ? 25 : 28);   // 12 px Chinese: clear of the big state below
  bool ysfActive = mmdvmActiveMode == MMDVM_MODE_YSF;
  bool dstarActive = mmdvmActiveMode == MMDVM_MODE_DSTAR;
  bool m17Active = mmdvmActiveMode == MMDVM_MODE_M17;
  bool x2dActive = mmdvmActiveMode == MMDVM_MODE_YSF2DMR || mmdvmActiveMode == MMDVM_MODE_NXDN2DMR;
  bool d2yActive = mmdvmActiveMode == MMDVM_MODE_DMR2YSF, d2nActive = mmdvmActiveMode == MMDVM_MODE_DMR2NXDN;
  uint32_t x2dTg = mmdvmActiveMode == MMDVM_MODE_NXDN2DMR ? nxdn2dmrTg : ysf2dmrTg;
  TgReflLink *tgr = d2nActive ? &nxdnLink : tgrLink();
  if (d2yActive) ysfActive = true;              // DMR > YSF: the YSF reflector side
  g->print((x2dActive || d2yActive || d2nActive) ? String(mmdvmModeName(mmdvmActiveMode)) : m17Active ? TR("M17 REFLECTOR") : dstarActive ? TR("D-STAR REFLECTOR") : ysfActive ? TR("YSF REFLECTOR") : tgr ? TRF("%s TALKGROUP", String(mmdvmModeName(mmdvmActiveMode))) : TR("DMR NETWORK"));
  g->setTextSize(2);
  g->setCursor(6, 40);
  if (dstarActive) {
    g->setTextColor(dstarLinked() ? C_GREEN : C_ORANGE);
    g->print(dstarLinked() ? TR("LINKED") : TR(dstarLinkStateName(dstarLinkState())));
  } else if (m17Active) {
    g->setTextColor(tftM17Linked() ? C_GREEN : C_ORANGE);
    g->print(tftM17Linked() ? TR("LINKED") : TR(tftM17State()));
  } else if (tgr) {
    g->setTextColor(tgr->linked() ? C_GREEN : C_ORANGE);
    g->print(tgr->linked() ? TR("LINKED") : TR(tgLinkStateName(tgr->state())));
  } else if (ysfActive) {
    g->setTextColor(ysfLinked() ? C_GREEN : C_ORANGE);
    g->print(ysfLinked() ? TR("LINKED") : TR(ysfLinkStateName(ysfLinkState())));
  } else if (!modeDmrEnabled && !x2dActive) {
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
  if (dstarActive) g->print(dstarLinkedName());
  else if (m17Active) g->print(tftM17Name());
  else if (x2dActive) g->print((x2dTg ? "TG " + String(x2dTg) : String(TR("no talkgroup"))) + "  " + dmrServer.substring(0, 40));
  else if (tgr) g->print(tgrLinkText(*tgr) + (tgr->s.reflHost[0] ? String("  ") + tgr->s.reflHost : String("")));
  else if (ysfActive) g->print(String(ysfSettings.reflName) + (ysfSettings.reflHost[0] ? String("  ") + ysfSettings.reflHost : String("")));
  else g->print(dmrServer.substring(0, 50));

  // Modes
  int16_t x = 6;
  drawModeChip(x, 76, "DMR", modeDmrEnabled);
  drawModeChip(x, 76, "POCSAG", modePocsagEnabled);
  drawModeChip(x, 76, "DAPNET", dapnetEnabled);
  if (mmdvmModeImplemented(MMDVM_MODE_YSF)) drawModeChip(x, 76, "YSF", modeYsfEnabled);
  if (mmdvmModeImplemented(MMDVM_MODE_DSTAR)) drawModeChip(x, 76, "D-STAR", modeDstarEnabled);
  if (mmdvmModeImplemented(MMDVM_MODE_M17)) drawModeChip(x, 76, "M17", modeM17Enabled);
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

// Land with soft borders (a darker shade where the country changes) and, optionally, one country lit up
// in the call colour. The country of each pixel is run-length encoded; a row is decoded into a small
// buffer next to the previous one, so a border is found by looking left and up. Drawn only when the
// screen is redrawn, in the same draw calls as before: no measurable cost.
static const uint16_t C_BORDER = RGB565(44, 80, 92);

static int drawWorldMap(const char *litIso = nullptr, uint16_t litCol = 0, uint16_t litEdge = 0) {
  for (int lon = -180; lon <= 180; lon += 30) {
    float x, y; mapProject(0, lon, x, y);
    g->drawFastVLine((int16_t)x, MAP_Y, WORLDMAP_H, C_GRID);
  }
  for (int lat = 60; lat >= -60; lat -= 30) {
    float x, y; mapProject(lat, 0, x, y);
    g->drawFastHLine(MAP_X, (int16_t)y, WORLDMAP_W, C_GRID);
  }
  uint8_t lit = 0;
  int litPixels = 0;
  if (litIso && litIso[0])
    for (int i = 0; i < WORLDMAP_NCOUNTRY; i++)
      if (WORLDMAP_CISO[i][0] == litIso[0] && WORLDMAP_CISO[i][1] == litIso[1]) { lit = i + 1; break; }
  uint8_t prev[WORLDMAP_W], cur[WORLDMAP_W];
  memset(prev, 0, sizeof(prev));
  size_t k = 0;
  for (int row = 0; row < WORLDMAP_H; row++) {
    for (int col = 0; col < WORLDMAP_W && k + 1 < sizeof(WORLDMAP_CRLE); k += 2) {
      int n = min((int)WORLDMAP_CRLE[k], WORLDMAP_W - col);
      memset(cur + col, WORLDMAP_CRLE[k + 1], n);
      col += n;
    }
    int runStart = -1;
    uint16_t runCol = 0;
    for (int col = 0; col <= WORLDMAP_W; col++) {
      uint16_t c = 0;
      if (col < WORLDMAP_W && cur[col]) {
        uint8_t id = cur[col];
        bool edge = (col > 0 && cur[col - 1] && cur[col - 1] != id) || (prev[col] && prev[col] != id);
        if (lit && id == lit) litPixels++;
        c = (lit && id == lit) ? (edge ? litEdge : litCol) : (edge && id != 255 ? C_BORDER : C_LAND);
      }
      if (runStart >= 0 && c != runCol) {
        g->drawFastHLine(MAP_X + runStart, MAP_Y + row, col - runStart, runCol);
        runStart = -1;
      }
      if (c && runStart < 0) { runStart = col; runCol = c; }
    }
    memcpy(prev, cur, sizeof(prev));
  }
  return litPixels;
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
  uint8_t  mode = MMDVM_MODE_DMR;   // multi-mode: YSF calls show the reflector instead of TG / slot
  String   dest;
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

  // Map with the caller's country lit up (call colour while live, dimmer for the last heard), own
  // position (green), caller country (orange; pulsing only when live), arc
  float oLat, oLon, cLat, cLon, ox, oy, cx, cy;
  bool haveOwn = ownPosition(oLat, oLon) && mapInside(oLat);
  const char *callerIso = nullptr;
  bool haveCaller = !v.empty && findCountry(v.country, cLat, cLon, &callerIso) && mapInside(cLat);
  int litPixels = 0;
  if (!haveCaller) drawWorldMap();
  else if (!v.live) litPixels = drawWorldMap(callerIso, RGB565(112, 98, 62), RGB565(84, 74, 48));
  else if (v.fromRf) litPixels = drawWorldMap(callerIso, RGB565(52, 150, 88), RGB565(36, 108, 64));
  else litPixels = drawWorldMap(callerIso, RGB565(196, 120, 42), RGB565(150, 90, 30));
  uint16_t accent = v.live ? C_ORANGE : RGB565(180, 140, 60);
  if (haveOwn && haveCaller) drawGreatCircle(oLat, oLon, cLat, cLon, accent);
  if (haveOwn) {
    mapProject(oLat, oLon, ox, oy);
    g->fillCircle((int16_t)ox, (int16_t)oy, 3, C_GREEN);
  }
  if (haveCaller) {
    mapProject(cLat, cLon, cx, cy);
    if (v.live) g->drawCircle((int16_t)cx, (int16_t)cy, 4 + pulse, RGB565(120, 90, 30));
    if (litPixels >= 3) g->fillCircle((int16_t)cx, (int16_t)cy, 1, RGB565_WHITE);   // the lit country shows
    else g->fillCircle((int16_t)cx, (int16_t)cy, 3, accent);                          // too small to see lit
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
  uint8_t viewMode = v.empty ? (uint8_t)mmdvmActiveMode : v.mode;
  if (viewMode == MMDVM_MODE_DMR && dmrXlxActive()) {     // XLX reflector: number and name / country
    const XlxReflector *xr = xlxDirFind(dmrXlx.num);
    net = "XLX" + String(dmrXlx.num) + " - DMR" + (xr && xr->country[0] ? String(" - ") + xr->country : String(""));
  }
  if (viewMode == MMDVM_MODE_YSF)
    net = String("YSF - ") + (ysfSettings.reflName[0] ? String(ysfSettings.reflName) : String(TR("no reflector")));
  if (viewMode == MMDVM_MODE_YSF2DMR)                // C4FM radio on a DMR talkgroup
    net = String("C4FM > DMR - ") + (ysf2dmrTg ? "TG " + String(ysf2dmrTg) : String(TR("no talkgroup")));
  if (viewMode == MMDVM_MODE_NXDN2DMR)               // NXDN radio on a DMR talkgroup
    net = String("NXDN > DMR - ") + (nxdn2dmrTg ? "TG " + String(nxdn2dmrTg) : String(TR("no talkgroup")));
  if (viewMode == MMDVM_MODE_DMR2YSF)                // DMR radio on a YSF reflector
    net = String("DMR > YSF - ") + (ysfSettings.reflName[0] ? String(ysfSettings.reflName) : String(TR("no reflector")));
  if (viewMode == MMDVM_MODE_DMR2NXDN)               // DMR radio on an NXDN reflector
    net = String("DMR > NXDN - ") + tgrLinkText(nxdnLink);
  if (viewMode == MMDVM_MODE_DSTAR) {                // D-Star: the slow data text while a call is on the air
    String text = v.live ? dstarCallText() : String("");
    net = text.length() ? String("D-STAR  ") + text
                        : String("D-STAR - ") + (dstarSettings.reflName[0] ? dstarLinkedName() : String(TR("no reflector")));
  }
  if (viewMode == MMDVM_MODE_M17)
    net = String("M17 - ") + (tftM17Name().length() ? tftM17Name() : String(TR("no reflector")));
  TgReflLink *viewTgr = viewMode == MMDVM_MODE_P25 ? &p25Link : viewMode == MMDVM_MODE_NXDN ? &nxdnLink : nullptr;
  if (viewTgr) net = String(mmdvmModeName(viewMode)) + " - " + tgrLinkText(*viewTgr);
  printFit(net, 6, 110, 1, C_MUTED, 31);
  if (v.empty && viewTgr) {
    printFit(viewTgr->linked() ? TR("LINKED") : TR(tgLinkStateName(viewTgr->state())), 6, 126, 2,
             viewTgr->linked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && viewMode == MMDVM_MODE_YSF) {
    printFit(ysfLinked() ? TR("LINKED") : TR(ysfLinkStateName(ysfLinkState())), 6, 126, 2, ysfLinked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && viewMode == MMDVM_MODE_DSTAR) {
    printFit(dstarLinked() ? TR("LINKED") : TR(dstarLinkStateName(dstarLinkState())), 6, 126, 2, dstarLinked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && viewMode == MMDVM_MODE_M17) {
    printFit(tftM17Linked() ? TR("LINKED") : TR(tftM17State()), 6, 126, 2, tftM17Linked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && (viewMode == MMDVM_MODE_YSF2DMR || viewMode == MMDVM_MODE_NXDN2DMR)) {
    uint32_t xtg = viewMode == MMDVM_MODE_NXDN2DMR ? nxdn2dmrTg : ysf2dmrTg;
    bool ready = dmrLoggedIn && xtg;
    printFit(!xtg ? TR("no talkgroup") : dmrLoggedIn ? TR("CONNECTED") : TR("connecting..."), 6, 126, 2, ready ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && viewMode == MMDVM_MODE_DMR2YSF) {
    printFit(ysfLinked() ? TR("LINKED") : TR(ysfLinkStateName(ysfLinkState())), 6, 126, 2, ysfLinked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty && viewMode == MMDVM_MODE_DMR2NXDN) {
    printFit(nxdnLink.linked() ? TR("LINKED") : TR(tgLinkStateName(nxdnLink.state())), 6, 126, 2,
             nxdnLink.linked() ? C_GREEN : C_ORANGE, 15);
  } else if (v.empty) {
    bool connected = modeDmrEnabled && dmrLoggedIn;
    bool badPass = modeDmrEnabled && dmrAuthRefused();   // e.g. the BrandMeister password on TGIF
    printFit(!modeDmrEnabled ? TR("DMR off") : connected ? TR("CONNECTED") : badPass ? TR("WRONG PASSWORD") : TR("connecting..."),
             6, 126, 2, connected ? C_GREEN : badPass ? RGB565(255, 90, 80) : C_ORANGE, 15);
  } else {
    String route;
    if (v.mode != MMDVM_MODE_DMR) route = String(mmdvmModeName(v.mode)) + " " + v.dest;   // YSF: the reflector
    if (v.mode == MMDVM_MODE_YSF2DMR || v.mode == MMDVM_MODE_NXDN2DMR) route = v.dest;   // C4FM / NXDN > DMR: "TG 91"
    if (v.talkgroup) route = String(v.groupCall ? "TG " : "PRIV ") + String(v.talkgroup);
    if (v.mode == MMDVM_MODE_DMR && v.groupCall && v.talkgroup == XLX_RF_TG && dmrXlxActive())
      route = dmrXlxLabel();                        // XLX: the reflector and module instead of TG 6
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
  String foot = dmrNetworkName(dmrServerInUse());
  if (dmrLinkedTg[2]) foot += "  -  " + TRF("TG %s linked", String(dmrLinkedTg[2]));
  if (dmrXlxActive())
    foot = dmrXlxLinkedModule ? dmrXlxLabel() + "  -  " + TR("module linked")
                              : "XLX" + String(dmrXlx.num) + "  -  " + TR("no module linked");
  if (mmdvmActiveMode == MMDVM_MODE_YSF)
    foot = String("YSF  ") + (ysfSettings.reflName[0] ? String(ysfSettings.reflName) : String(TR("no reflector")));
  if (mmdvmActiveMode == MMDVM_MODE_DSTAR)
    foot = String("D-STAR  ") + (dstarSettings.reflName[0] ? dstarLinkedName() : String(TR("no reflector")));
  if (mmdvmActiveMode == MMDVM_MODE_M17)
    foot = String("M17  ") + (tftM17Name().length() ? tftM17Name() : String(TR("no reflector")));
  if (tgrLink()) foot = String(mmdvmModeName(mmdvmActiveMode)) + "  " + tgrLinkText(*tgrLink());
  if (mmdvmActiveMode == MMDVM_MODE_YSF2DMR || mmdvmActiveMode == MMDVM_MODE_NXDN2DMR) {
    uint32_t xtg = mmdvmActiveMode == MMDVM_MODE_NXDN2DMR ? nxdn2dmrTg : ysf2dmrTg;
    foot = String(mmdvmModeName(mmdvmActiveMode)) + "  " + (xtg ? "TG " + String(xtg) : String(TR("no talkgroup"))) + "  -  " +
           dmrNetworkName(dmrServerInUse());
  }
  if (mmdvmActiveMode == MMDVM_MODE_DMR2YSF)
    foot = String("DMR > YSF  ") + (ysfSettings.reflName[0] ? String(ysfSettings.reflName) : String(TR("no reflector")));
  if (mmdvmActiveMode == MMDVM_MODE_DMR2NXDN) foot = String("DMR > NXDN  ") + tgrLinkText(nxdnLink);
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
  v.mode = call.mode; v.dest = call.dest;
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
  // A call heard in another mode (DMR before switching to M17, say) is not shown under this mode's header
  auto dmrLike = [](uint8_t m) { return m == MMDVM_MODE_DMR || m == MMDVM_MODE_YSF2DMR; };
  bool sameMode = h.mode == (uint8_t)mmdvmActiveMode || (dmrLike(h.mode) && dmrLike((uint8_t)mmdvmActiveMode));
  v.live = false; v.fromRf = false; v.empty = !h.valid || !sameMode;
  v.talkgroup = 0; v.slot = 0; v.groupCall = true;
  if (!v.empty) {
    v.callsign = h.callsign; v.name = h.name; v.city = h.city; v.state = h.state; v.country = h.country;
    v.talkgroup = h.talkgroup; v.slot = h.slot; v.groupCall = h.groupCall;
    v.mode = h.mode; v.dest = h.dest;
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

      String tg = r.mode != MMDVM_MODE_DMR ? String(mmdvmModeName(r.mode)) : String(r.groupCall ? "TG" : "PV") + String(r.talkgroup);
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

// Page 6: BrandMeister talkgroups active right now (like hose.brandmeister.network). Requested by
// users. The feed (src/system/system_hose.cpp) is connected only while this page is on the screen.
// Push: choose mode (turn moves over the filter and the rows, push on a row links it, push on the
// filter switches My country / All, hold leaves).
static bool hoseSelectMode = false;
static int hoseSel = 0;                       // 0 = filter, 1.. = rows
static unsigned long hoseSelectMs = 0;
static const int HOSE_ROWS = 6;
static HoseItem hoseRows[HOSE_ROWS];          // what is on the screen (the knob links from this)
static int hoseRowCount = 0;
static bool hoseVisible = true;              // false while the screen sleeps: no reason to keep the feed

static String hoseFilterText() {
  uint16_t home = hoseHomeCountry();
  if (hoseAllTalkgroups || !home) return TR("All of BrandMeister");
  const char *n = tgDirCountryName(home);
  return n ? String(n) : "MCC " + String(home);
}

static void drawHosePage() {
  g->fillScreen(C_BG);
  drawHeader(TR("BM LIVE"), true);
  bool onBm = hoseOnBrandmeister();
  if (onBm && hoseVisible) hoseKeepAlive(8000);   // on screen: keep the feed open (closes ~8 s after)
  HoseState st = hoseState();
  // Choose mode freezes the list, so the row under the cursor stays the same talkgroup
  if (!hoseSelectMode) hoseRowCount = onBm ? hoseSnapshot(hoseRows, HOSE_ROWS) : 0;
  if (hoseSel > hoseRowCount) hoseSel = hoseRowCount;

  // Filter line (the first item in choose mode) and the feed state on the right
  String filt = TRF("Filter: %s", hoseFilterText());
  bool filtSel = hoseSelectMode && hoseSel == 0;
  if (filtSel) g->fillRoundRect(2, 23, tftCols(filt) * 6 + 10, 13, 3, C_BAR);
  printFit(filt, 7, 26, 1, filtSel ? RGB565_WHITE : C_MUTED, 34);
  const char *stText = nullptr;
  uint16_t stColour = C_DIM;
  if (st == HOSE_LIVE) { stText = TR("live"); stColour = C_GREEN; }
  else if (st == HOSE_FAILED) { stText = TR("offline"); stColour = C_ORANGE; }
  else if (onBm) stText = TR("connecting");
  if (stText) {
    int16_t w = tftCols(stText) * 6;
    printFit(stText, g->width() - 6 - w, 26, 1, stColour, 12);
    if (st == HOSE_LIVE) g->fillCircle(g->width() - 12 - w, 29, 2, C_GREEN);
  }

  const int16_t top = 38, rowH = 18;
  if (!onBm) {
    centerText(TR("BrandMeister only"), 70, 2, C_MUTED);
    centerText(TR("This page shows the BrandMeister network"), 100, 1, C_DIM);
  } else if (hoseRowCount == 0) {
    if (st == HOSE_FAILED) {
      centerText(TR("Feed unavailable"), 70, 2, C_ORANGE);
      centerText(TR("BrandMeister Last Heard did not answer, retrying"), 100, 1, C_DIM);
    } else if (st == HOSE_NO_NETWORK) {
      centerText(TR("No network"), 80, 2, C_ORANGE);
    } else if (st == HOSE_LIVE) {
      centerText(TR("No activity yet"), 70, 2, C_MUTED);
      centerText(hoseCountryFilterActive() ? TR("Nobody on your country's talkgroups yet")
                                           : TR("Talkgroups show up as soon as someone talks"), 100, 1, C_DIM);
    } else {
      centerText(TR("Connecting to BrandMeister..."), 80, 1, C_MUTED);
    }
  } else {
    static const char *const SAMPLE[] = {"Q1DEMO", "Q2TEST", "Q3DMR", "Q4RADIO", "Q5HAM", "Q6NET"};
    for (int i = 0; i < hoseRowCount; i++) {
      const HoseItem &r = hoseRows[i];
      int16_t y = top + i * rowH;
      bool sel = hoseSelectMode && hoseSel == i + 1;
      bool linked = r.tg == dmrLinkedTg[2];
      if (sel) g->fillRoundRect(2, y, g->width() - 4, rowH, 3, C_BAR);
      g->fillCircle(9, y + 9, 3, r.live ? C_GREEN : linked ? RGB565(40, 110, 70) : C_ICON_OFF);
      printFit(String(r.tg), 16, y + 5, 1, sel ? RGB565_WHITE : r.live ? C_ORANGE : C_MUTED, 8);
      printFit(r.tgName, 66, y + 5, 1, sel ? RGB565_WHITE : C_MUTED, 19);
      String call = tftPrivacy ? String(SAMPLE[i % 6]) : r.call[0] ? String(r.call) : r.srcId ? String(r.srcId) : String("");
      if (!tftPrivacy && r.call[0]) {                // flag from the callsign prefix (cheap, no lookup)
        float fLat, fLon;
        const char *iso = nullptr;
        if (findCountry(countryFromCallsign(call), fLat, fLon, &iso)) drawFlag(iso, 184, y);
      }
      printFit(call, 212, y + 5, 1, r.live ? RGB565_WHITE : C_MUTED, 9);
      String age = r.live ? String(TR("now")) : r.ageS >= 100UL * 86400UL ? String("99d") : agoText(r.ageS);
      printFit(age, g->width() - 6 - min(tftCols(age), 8) * 6, y + 5, 1, r.live ? C_GREEN : C_DIM, 8);
    }
  }
  if (onBm) centerText(hoseSelectMode ? TR("turn: move   push: link   hold: back") : TR("push: choose"),
                       g->height() - 22, 1, C_DIM);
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
#ifdef CE_EDITION_BM
  if (bmIntroFrom) {                           // console "screen intro": play the anniversary intro
    unsigned long e = millis() - bmIntroFrom;
    if (e < 7200) { drawBmIntro(bmIntroAt >= 0 ? (unsigned long)bmIntroAt : e, ""); return true; }
    bmIntroFrom = 0;
  }
#endif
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
  if (pg.active && pg.displayUntil > 0 && (int32_t)(millis() - pg.displayUntil) > 0) clearPocsagTxDisplay();
  DmrCallInfo call = getDmrCallInfo();
  if (call.active && call.displayUntil > 0 && (int32_t)(millis() - call.displayUntil) > 0) clearDmrTxUserInfo();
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
enum MenuItem : uint8_t { MI_LINK_HEARD, MI_TALKGROUPS, MI_PRIV_CANCEL, MI_UNLINK, MI_WIFI, MI_QR, MI_TODAY, MI_RADIO, MI_CALIB,
                          MI_PROFILES, MI_BRIGHTNESS, MI_SCREEN_OFF, MI_TIMEOUT, MI_BATSAVER, MI_BATCAL, MI_ROTATE, MI_LANG, MI_CWID,
                          MI_TELEMETRY, MI_TELMAP, MI_UPDATE, MI_CREDITS, MI_RESTART, MI_MODE, MI_YSF, MI_DSTAR, MI_M17, MI_TGREFL, MI_X2D, MI_BACK, MI_COUNT };
enum SubPage : uint8_t { SUB_NONE, SUB_QR, SUB_WIFI, SUB_TODAY, SUB_RADIO, SUB_UPDATE, SUB_CREDITS, SUB_TG, SUB_PROFILES, SUB_CALIB, SUB_MODE, SUB_YSF, SUB_DSTAR, SUB_M17, SUB_TGREFL, SUB_X2D };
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
  // Multi-mode: "YSF reflectors" and "Mode" come first; talkgroup items only while DMR is the active mode
  bool dmrActive = mmdvmActiveMode == MMDVM_MODE_DMR;
  if (mmdvmActiveMode == MMDVM_MODE_YSF) menuItems[menuCount++] = MI_YSF;
  if (mmdvmActiveMode == MMDVM_MODE_DSTAR) menuItems[menuCount++] = MI_DSTAR;
  if (mmdvmActiveMode == MMDVM_MODE_M17) menuItems[menuCount++] = MI_M17;
  if (tgrLink()) menuItems[menuCount++] = MI_TGREFL;            // P25 / NXDN talkgroups
  if (mmdvmActiveMode == MMDVM_MODE_YSF2DMR) menuItems[menuCount++] = MI_X2D;   // C4FM > DMR talkgroup
  menuItems[menuCount++] = MI_MODE;
  for (int i = 0; i < MI_COUNT; i++) {
    if (i == MI_MODE || i == MI_YSF || i == MI_TGREFL) continue;
    if (i == MI_DSTAR || i == MI_M17 || i == MI_X2D) continue;
    if (!dmrActive && (i == MI_LINK_HEARD || i == MI_TALKGROUPS || i == MI_PRIV_CANCEL || i == MI_UNLINK)) continue;
    if (i == MI_LINK_HEARD && !heardTg) continue;
    if ((i == MI_BATSAVER || i == MI_BATCAL) && !BOARD.hasBattery) continue;
    if (i == MI_TELMAP && !telemetryEnabled) continue;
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
    case MI_PROFILES:   return TR("Profiles");
    case MI_CALIB:      return TR("Calibrate");
    case MI_BRIGHTNESS: return TRF("Brightness: %s", TR(LEVEL[min(brightnessStep, 3)]));
    case MI_SCREEN_OFF: return TR("Screen off");
    case MI_TIMEOUT:    return tftScreenTimeoutMin ? TRF("Screen timeout: %s min", String(tftScreenTimeoutMin))
                                                   : String(TR("Screen timeout: never"));
    case MI_BATSAVER:   return TRF("Battery saver: %s", TR(tftBatterySaver ? TFT_N("on") : TFT_N("off")));
    case MI_BATCAL: {                                  // "Battery is full": calibrate to it (~3 min, USB out)
      float f, raw; int left;
      switch (tftBatteryCalState(f, raw, left)) {
        case TFT_BATCAL_RUNNING: return left < 0 ? String(TR("Calibrating: waiting for TX to end"))
                                                 : TRF("Calibrating battery: %s s", String(left));
        case TFT_BATCAL_DONE:    return TR("Battery calibrated");
        case TFT_BATCAL_REFUSED: return TR("Not full? Charge, try again");
        case TFT_BATCAL_USB:     return TR("Unplug USB, then push");
        default:                 return TR("Battery is full (calibrate)");
      }
    }
    case MI_TELEMETRY:  return TRF("Statistics: %s", TR(telemetryEnabled ? TFT_N("on") : TFT_N("off")));
    case MI_TELMAP:     return TRF("Show on map: %s", TR(telemetryMap ? TFT_N("on") : TFT_N("off")));
    case MI_ROTATE:     return TRF("Rotate screen: %s", tftFlip ? String("180\xC2\xB0") : String(TR("normal")));
    case MI_LANG:       return tftLang ? TRF("Language: %s", TFT_LANG_NAME[tftLang]) + " (Language)"
                                       : String("Language: English");
    case MI_CWID:       return TR("Send CW ID");
    case MI_UPDATE:     return ceUpdateState() == CEU_AVAILABLE ? TRF("Firmware update: %s ready", ceUpdateLatest())
                                                                : String(TR("Firmware update"));
    case MI_CREDITS:    return TR("Credits");
    case MI_MODE:       return TRF("Mode: %s", mmdvmActiveMode == MMDVM_MODE_NONE ? String(TR("off")) : String(mmdvmModeName(mmdvmActiveMode)));
    case MI_DSTAR:      return dstarSettings.reflName[0] ? TRF("D-Star: %s", dstarLinkedName()) : String(TR("D-Star reflectors"));
    case MI_M17:        return tftM17Name().length() ? TRF("M17: %s", tftM17Name()) : String(TR("M17 reflectors"));
    case MI_YSF:        return ysfSettings.reflName[0] ? TRF("YSF reflector: %s", String(ysfSettings.reflName)) : String(TR("YSF reflectors"));
    case MI_TGREFL:     return tgrLink() && tgrLink()->s.reflId
                               ? TRF("%s talkgroup: %s", String(mmdvmModeName(mmdvmActiveMode)), String(tgrLink()->s.reflId))
                               : TRF("%s talkgroups", String(mmdvmModeName(mmdvmActiveMode)));
    case MI_X2D:        return ysf2dmrTg ? TRF("C4FM > DMR talkgroup: %s", String(ysf2dmrTg)) : String(TR("C4FM > DMR talkgroup"));
    case MI_RESTART:    return restartArmed ? TR("Push again to restart") : TR("Restart hotspot");
    default:            return TR("Back");
  }
}

static void drawMenuPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("MENU"), true);
  const int rowH = 28, rows = 4;                            // double-size font: 4 rows, easy to read
  int first = max(0, min(menuSel - rows / 2, menuCount - rows));
  for (int i = first; i < first + rows && i < menuCount; i++) {
    uint8_t item = menuItems[i];
    int16_t y = 31 + (i - first) * rowH;
    bool sel = i == menuSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 12, rowH, 4, C_BAR);
    uint16_t c = sel ? RGB565_WHITE : C_MUTED;
    if (!sel && (item == MI_UNLINK || item == MI_RESTART || item == MI_PRIV_CANCEL)) c = C_ORANGE;
    if (!sel && (item == MI_LINK_HEARD || (item == MI_UPDATE && ceUpdateState() == CEU_AVAILABLE))) c = C_GREEN;
    if (item == MI_RESTART && restartArmed) c = RGB565_RED;
    bigRow(menuLabel(item), 10, y, (g->width() - 22) / 12, c, sel);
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
enum WifiView : uint8_t { WV_SAVED, WV_SCAN, WV_SLOT, WV_KEYS, WV_TRYING };   // WV_SLOT: options of a saved one
static uint8_t wifiView = WV_SAVED;
static int wifiSel = 0;                      // saved list: index among the saved slots, n = "Search"
static int8_t wifiRssi[WIFI_SLOT_COUNT];     // 0 = not seen in the scan
static bool wifiScanning = false;
static int wifiConnecting = -1;              // slot being tried, -1 = none
static unsigned long wifiConnectMs = 0;
static int slotMenuSlot = -1;                // saved network whose options are open
static int slotMenuSel = 0;                  // 0 connect, 1 forget, 2 back
static bool slotForgetArmed = false;         // forget pushed once: the second push forgets

struct ScanNet { char ssid[33]; int8_t rssi; bool open; int8_t slot; };
static const int SCAN_MAX = 16;
static ScanNet scanNets[SCAN_MAX];
static int scanCount = 0;                    // -1 = never scanned
static int scanSel = 0;                      // index in scanNets, scanCount = "Search again"
static int scanOpenArmed = -1;               // open network pushed once: a second push joins it
static unsigned long scanShownMs = 0;        // when the list appeared: a push right then is a leftover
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

static uint8_t wifiScanRetries = 0;
static bool wifiScanDeferred = false;        // asked for while a chosen network was being joined

// A network chosen here (or by Improv) is being joined: no scan and no hold now, they would disturb
// that connect from this task. The scan starts when the WiFi task is done (wifiPollScan).
static void wifiStartScan() {
  memset(wifiRssi, 0, sizeof(wifiRssi));
  wifiScanRetries = 0;
  wifiScanDeferred = wifiConnectBusy();
  if (wifiScanDeferred) { wifiScanning = true; return; }
  wifiScanHold(15000);                       // no connection attempt while scanning: it aborts the scan
  wifiScanning = WiFi.scanNetworks(true /* async */, false) == WIFI_SCAN_RUNNING;
}

static bool wifiPollScan() {                 // true when results arrived
  if (!wifiScanning) return false;
  if (wifiScanDeferred) {
    if (wifiConnectBusy()) return false;
    uint8_t retries = wifiScanRetries;
    wifiStartScan();
    wifiScanRetries = retries;
    return false;
  }
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) return false;
  if (n < 0 && wifiConnectBusy()) {          // a chosen network stopped the scan: search again after it
    wifiScanDeferred = true;
    return false;
  }
  if (!wifiScanLock(0)) return false;          // another task is using the scan list: next poll
  struct Unlock { ~Unlock() { wifiScanUnlock(); } } unlockAtEnd;
  if (n < 0 && wifiScanRetries < 2) {        // failed (a connection attempt got in the way): again
    wifiScanRetries++;
    wifiScanHold(15000);
    wifiScanning = WiFi.scanNetworks(true, false) == WIFI_SCAN_RUNNING;
    if (wifiScanning) return false;
  }
  wifiScanning = false;
  wifiScanHold(5000);                        // time to pick one before reconnect attempts resume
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
  scanOpenArmed = -1;
  scanShownMs = millis();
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

static const int BIG_ROWS = 4, BIG_ROW_H = 28, BIG_TOP = 31;   // large-font lists (menu, Wi-Fi)
static int bigTop(int sel, int count) {      // first big row shown so that the selection is visible
  int top = sel - BIG_ROWS + 2;
  if (top > count - BIG_ROWS) top = count - BIG_ROWS;
  return top < 0 ? 0 : top;
}
static void bigScrollbar(int top, int rows) {
  if (rows <= BIG_ROWS) return;
  int h = BIG_ROW_H * BIG_ROWS - 6, bar = max(8, h * BIG_ROWS / rows);
  int pos = (h - bar) * top / max(1, rows - BIG_ROWS);
  g->fillRect(g->width() - 3, 25, 2, h, C_BAR);
  g->fillRect(g->width() - 3, 25 + pos, 2, bar, C_MUTED);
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
  int rows = n + 1, top = bigTop(wifiSel, rows);
  for (int i = top; i < rows && i < top + BIG_ROWS; i++) {
    int16_t y = BIG_TOP + (i - top) * BIG_ROW_H;
    bool sel = i == wifiSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 8, BIG_ROW_H, 4, C_BAR);
    if (i == n) {                                       // last row: search
      g->drawCircle(10, y + 5, 4, C_ORANGE);
      g->drawLine(13, y + 8, 16, y + 11, C_ORANGE);
      bigRow(n ? TR("Search for networks...") : TR("No saved networks: search..."), 22, y, (g->width() - 30) / 12, sel ? RGB565_WHITE : C_ORANGE, sel);
      continue;
    }
    int s = slots[i];
    bool cur = sta && WiFi.SSID() == wifiSlotSsid[s];
    g->fillCircle(10, y + 7, 4, cur ? C_GREEN : C_ICON_OFF);
    bigRow(wifiShownName(s, i), 22, y, (g->width() - 22 - 74) / 12, sel ? RGB565_WHITE : C_MUTED, sel);
    String sig = wifiConnecting == s ? String(TR("connecting")) : wifiScanning ? String("...")
               : wifiRssi[s] ? String(wifiRssi[s]) + " dBm" : String(TR("not seen"));
    printFit(sig, g->width() - 10 - min(tftCols(sig), 11) * 6, y + 4, 1, wifiConnecting == s ? C_ORANGE : wifiRssi[s] ? C_GREEN : C_DIM, 11);
  }
  bigScrollbar(top, rows);
  String hint = wifiSel == n ? TR("push: search   hold: back") : TR("turn: move   push: options   hold: back");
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
    int rows = scanCount + 1, top = bigTop(scanSel, rows);
    bool sta = WiFi.status() == WL_CONNECTED;
    for (int i = top; i < rows && i < top + BIG_ROWS; i++) {
      int16_t y = BIG_TOP + (i - top) * BIG_ROW_H;
      bool sel = i == scanSel;
      if (sel) g->fillRoundRect(2, y - 6, g->width() - 8, BIG_ROW_H, 4, C_BAR);
      if (i == scanCount) {
        bigRow(scanCount ? TR("Search again") : TR("Nothing found: search again"), 22, y, (g->width() - 30) / 12, sel ? RGB565_WHITE : C_ORANGE, sel);
        continue;
      }
      const ScanNet &w = scanNets[i];
      bool cur = sta && WiFi.SSID() == w.ssid;
      iconSignal(4, y + 2, w.rssi);
      bigRow(scanShownName(i), 22, y, (g->width() - 22 - 62) / 12, sel ? RGB565_WHITE : cur ? C_GREEN : C_MUTED, sel);
      // right column, small: in use / saved / open on top, lock and signal under it
      String tag = cur ? TR("in use") : w.slot >= 0 ? TR("saved") : w.open && i == scanOpenArmed ? TR("again?")
                 : w.open ? TR("open") : "";
      int16_t rx = g->width() - 10;
      if (tag.length()) printFit(tag, rx - min(tftCols(tag), 9) * 6, y - 1, 1, cur || w.slot >= 0 ? C_GREEN : C_ORANGE, 9);
      String db = String(w.rssi);
      printFit(db, rx - tftCols(db) * 6, y + 9, 1, C_DIM, 4);
      if (!w.open) iconLock(rx - tftCols(db) * 6 - 14, y + 8, C_MUTED);
    }
    bigScrollbar(top, rows);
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
  if (tryFailed) {
    WifiTryCause c = wifiTryCause();
    printFit(c == WIFI_CAUSE_NOT_FOUND ? TR("Did not connect: network not found (2.4 GHz?)")
           : c == WIFI_CAUSE_NO_IP     ? TR("Joined but got no IP: try again")
           : c == WIFI_CAUSE_NO_ANSWER ? TR("No answer from the network: try again")
                                       : TR("Did not connect: check the password"), 6, 24, 1, C_ORANGE, 52);
  }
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

static void drawWifiSlot() {
  g->fillScreen(C_BG);
  drawHeader(TR("WI-FI"), true);
  String name = slotMenuSlot >= 0 ? (tftPrivacy ? String("Cafe guest") : wifiSlotSsid[slotMenuSlot]) : String("");
  centerText(name.length() > 25 ? name.substring(0, 25) : name, 34, 2, RGB565_WHITE);
  const char *rows[3] = {TR("Connect"), slotForgetArmed ? TR("Push again to forget") : TR("Forget this network"),
                         TR("Back")};
  for (int i = 0; i < 3; i++) {
    int16_t y = 62 + i * 27;
    bool sel = i == slotMenuSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 4, 27, 4, i == 1 && slotForgetArmed ? C_HEADER : C_BAR);
    bigRow(rows[i], 14, y, (g->width() - 24) / 12, sel ? RGB565_WHITE : i == 1 ? C_ORANGE : C_MUTED, sel);
  }
  centerText(TR("the password is erased from the hotspot"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawWifiPage() {
  switch (wifiView) {
    case WV_SLOT:   drawWifiSlot(); break;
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
enum TgView : uint8_t { TV_CHOOSER, TV_GROUPS, TV_LIST, TV_TYPE, TV_PRIV_KEYS, TV_PRIV_LOOKUP, TV_PRIV_CONFIRM,
                        TV_BM_LIST, TV_BM_CONFIRM, TV_XLX_LIST, TV_XLX_TYPE, TV_XLX_MODULE };
static uint8_t tgView = TV_CHOOSER;
static int tgChooseSel = 0;                  // 0 favourites, 1 BrandMeister, 2 type, 3 private call, 4 static (BM/TGIF)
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

// BrandMeister / TGIF Manager on the knob: only with an API key for the current network
static const char *bmShortNet() { return bmApiNet() == BMNET_TGIF ? "TGIF" : "BM"; }
static bool bmChooserOn() {
  uint8_t net = bmApiNet();
  return net != BMNET_OTHER && bmApiKeySet(net);
}
static int tgChooseCount() { return dmrXlxActive() ? 4 : bmChooserOn() ? 5 : 4; }

// ---- XLX reflector as the network: the Talkgroups menu offers reflectors and modules instead --------
static void drawYsfRows(const String *rows, int count, int sel, const bool *green);   // list rows (YSF page)
static int xlxListSel = 0;
static char xlxPickNum[4] = "";
static char xlxPickModule = 'A';

static String xlxDirStateText() {
  if (xlxDirState() == XLD_FAILED) return TR("List download failed, push to retry");
  return TR("Loading the reflector list...");
}

static void drawXlxChooser() {
  g->fillScreen(C_BG);
  drawHeader("XLX", true);
  if (tgChooseSel >= 4) tgChooseSel = 0;
  String items[4] = {TR("XLX reflectors"), TR("Type an XLX number"), TRF("Module %s", String(dmrXlx.module)), TR("Unlink")};
  for (int i = 0; i < 4; i++) {
    int16_t y = 32 + i * 22;
    bool sel = i == tgChooseSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 4, 20, 3, C_BAR);
    printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : (i == 3 ? C_ORANGE : C_MUTED), 50);
  }
  const XlxReflector *r = xlxDirFind(dmrXlx.num);
  String state = dmrXlxLabel() + "  -  " + (dmrXlxLinkedModule ? TR("module linked") : TR("no module linked"));
  if (r && r->country[0]) state += String("  ") + r->country;
  printFit(state, 12, 32 + 4 * 22 - 2, 1, dmrXlxLinkedModule ? C_GREEN : C_ORANGE, 50);
  centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawXlxList() {
  g->fillScreen(C_BG);
  const XlxDirData *d = xlxDirData();
  if (d && d->count && xlxListSel >= d->count) xlxListSel = d->count - 1;
  drawHeader(d && d->count ? String("XLX ") + String(xlxListSel + 1) + "/" + String(d->count) : String(TR("XLX REFLECTORS")), true);
  if (!d || !d->count) {
    centerText(d ? String(TR("Nothing here")) : xlxDirStateText(), 70, 1, C_MUTED);
  } else {
    if (xlxListSel >= d->count) xlxListSel = d->count - 1;
    String rows[6];
    bool green[6];
    int top = max(0, min(xlxListSel - 3, d->count - 6));
    for (int i = 0; i < 6 && top + i < d->count; i++) {
      const XlxReflector &r = d->entries[top + i];
      rows[i] = String("XLX") + r.num + "  " + (r.country[0] ? String(r.country) : String(r.host));
      green[i] = !strcmp(r.num, dmrXlx.num);
    }
    drawYsfRows(rows, min(6, d->count - top), xlxListSel - top, green);
    centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  }
  drawFooter();
  flush();
}

static void drawXlxType() {
  g->fillScreen(C_BG);
  drawHeader(TR("XLX NUMBER"), false);
  const XlxReflector *r = tgKbLen ? xlxDirFind(tgKbText) : nullptr;
  if (r) printFit(String("XLX") + r->num + "  " + r->country, 6, 24, 1, C_GREEN, 52);
  else printFit(tgKbLen ? String("XLX") + tgKbText : String(TR("Type the number, OK picks the module")), 6, 24, 1,
                tgKbLen ? C_ORANGE : C_MUTED, 52);
  drawKeyboard(tgKbText, tgKbLen, false);
  flush();
}

static void drawXlxModule() {
  g->fillScreen(C_BG);
  drawHeader(TR("MODULE"), true);
  String big = String("XLX") + xlxPickNum + " " + xlxPickModule;
  printFit(big, (g->width() - (int16_t)big.length() * 18) / 2, 60, 3, RGB565_WHITE, 12);
  const XlxReflector *r = xlxDirFind(xlxPickNum);
  if (r && r->country[0]) centerText(r->country, 96, 1, C_MUTED);
  centerText(TR("turn: module   push: link   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void xlxOpenModule(const char *num) {
  strlcpy(xlxPickNum, num, sizeof(xlxPickNum));
  const XlxReflector *r = xlxDirFind(num);
  xlxPickModule = !strcmp(num, dmrXlx.num) ? dmrXlx.module : (r && r->module ? r->module : 'A');
  tgView = TV_XLX_MODULE;
}

static void drawTgChooser() {
  if (dmrXlxActive()) { drawXlxChooser(); return; }
  g->fillScreen(C_BG);
  drawHeader(TR("TALKGROUPS"), true);
  int n = tgChooseCount();
  if (tgChooseSel >= n) tgChooseSel = 0;
  String items[5] = {TR("Favourites") + String(" (") + String(dmrFavoriteCount) + ")", TR("All BrandMeister talkgroups"),
                     TR("Type a talkgroup"), TR("Private call"), TRF("Static talkgroups (%s)", bmShortNet())};
  int step = n > 4 ? 20 : 22, y0 = n > 4 ? 30 : 32;
  for (int i = 0; i < n; i++) {
    int16_t y = y0 + i * step;
    bool sel = i == tgChooseSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 4, step - 2, 3, C_BAR);
    printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : C_MUTED, 50);
  }
  if (dmrPrivateTarget) printFit(TRF("Private call mode: %s", privShownCall()), 12, y0 + n * step - 2, 1, C_PRIV, 50);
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

// ---- Static talkgroups on BrandMeister / TGIF (system_bmapi.cpp) -------------------------------
// Requested by users, like the BM Manager of Pi-Star / WPSD: the list of static talkgroups, push on
// one removes it (after a confirmation), and the first row makes the linked talkgroup static.
static BmApiState *bmSnap = nullptr;               // PSRAM, refreshed at every drawing
static int bmSel = 0;
static BmTgSlot bmPick = {0, 0};                   // the talkgroup to remove (confirmation)

// Talkgroup names come from the BrandMeister list: not for TGIF, whose numbers mean other groups
static const char *bmTgName(uint32_t tg) { return bmApiNet() == BMNET_BM ? tgDirName(tg) : ""; }

static const BmApiState *bmState() {
  if (!bmSnap) {
    bmSnap = (BmApiState *)ps_malloc(sizeof(BmApiState));
    if (!bmSnap) bmSnap = (BmApiState *)malloc(sizeof(BmApiState));
    if (!bmSnap) return nullptr;
  }
  bmApiSnapshot(bmSnap);
  return bmSnap;
}

// The linked talkgroup (TS2) when it is not static yet: the first row offers to make it static
static uint32_t bmAddCandidate(const BmApiState *s) {
  uint32_t tg = dmrLinkedTg[2];
  if (!tg || !s->fetched) return 0;
  for (int i = 0; i < s->staticCount; i++) if (s->statics[i].tg == tg) return 0;
  return tg;
}

static String bmErrScreen(const BmApiState *s) {
  switch (s->err) {
    case BME_NO_KEY:     return TR("No API key (web page or console)");
    case BME_AUTH:       return TR("API key rejected (401)");
    case BME_FORBIDDEN:  return TR("Key not allowed for this ID (403)");
    case BME_NOT_FOUND:  return TR("The network does not know this ID");
    case BME_OFFLINE:    return TR("Hotspot offline on TGIF (409)");
    case BME_REJECTED:   return TR("Not accepted (TG, slot or limit)");
    case BME_RATE:       return TR("Too many requests, try later");
    case BME_NO_NETWORK: return TR("No internet connection");
    case BME_CONNECT:
    case BME_CLOCK:      return TR("API not reachable, try later");
    default:             return TRF("API error %s", String(s->http));
  }
}

static void drawBmList() {
  g->fillScreen(C_BG);
  drawHeader(TRF("STATIC TGS (%s)", bmShortNet()), true);
  const BmApiState *s = bmState();
  if (!s) { drawFooter(); flush(); return; }
  uint32_t cand = bmAddCandidate(s);
  int extra = cand ? 1 : 0, rows = s->staticCount + extra;
  if (bmSel >= rows) bmSel = max(0, rows - 1);
  if (!s->fetched) {
    if (s->busy) centerText(TR("Asking the network..."), 62, 1, C_ORANGE);
    else if (s->err != BME_NONE) { centerText(bmErrScreen(s), 62, 1, C_ORANGE); centerText(TR("push: try again   hold: back"), g->height() - 24, 1, C_DIM); }
    drawFooter(); flush(); return;
  }
  if (rows == 0) centerText(TR("No static talkgroups"), 62, 1, C_MUTED);
  int top = listTop(bmSel, rows);
  for (int i = top; i < rows && i < top + LIST_ROWS - 1; i++) {   // the last row is the status line
    int16_t y = 28 + (i - top) * 18;
    bool sel = i == bmSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 8, 18, 3, C_BAR);
    if (i < extra) {
      printFit(TRF("+ Make TG %s static", String(cand)), 12, y, 1, sel ? RGB565_WHITE : C_GREEN, 48);
      continue;
    }
    const BmTgSlot &t = s->statics[i - extra];
    g->fillCircle(10, y + 3, 3, t.tg == dmrLinkedTg[2] ? C_GREEN : C_ICON_OFF);
    printFit(String(t.tg), 20, y, 1, sel ? RGB565_WHITE : C_ORANGE, 8);
    printFit("TS" + String(t.slot), 74, y, 1, sel ? RGB565_WHITE : C_MUTED, 4);
    printFit(bmTgName(t.tg), 104, y, 1, sel ? RGB565_WHITE : C_MUTED, 34);
  }
  int16_t ys = 28 + (LIST_ROWS - 1) * 18;
  if (s->busy) printFit(TR("Asking the network..."), 12, ys, 1, C_ORANGE, 50);
  else if (s->err != BME_NONE) printFit(bmErrScreen(s), 12, ys, 1, C_ORANGE, 50);
  else if (s->lastOp != BMOP_LIST && s->doneMs && millis() - s->doneMs < 5000) printFit(TR("Done"), 12, ys, 1, C_GREEN, 50);
  printFit(bmSel < extra ? TR("push: make static   hold: back") : TR("push: remove   hold: back"), 6, g->height() - 24, 1, C_DIM, 52);
  drawFooter();
  flush();
}

static void drawBmConfirm() {
  g->fillScreen(C_BG);
  drawHeader(TRF("STATIC TGS (%s)", bmShortNet()), true);
  centerText("TG " + String(bmPick.tg) + "  TS" + String(bmPick.slot), 40, 2, C_ORANGE);
  const char *name = bmTgName(bmPick.tg);
  if (*name) centerText(name, 66, 1, C_MUTED);
  centerText(TR("Remove it from the static list?"), 88, 1, RGB565_WHITE);
  centerText(TR("push: remove   hold: cancel"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawTgPage() {
  switch (tgView) {
    case TV_BM_LIST:      drawBmList(); break;
    case TV_BM_CONFIRM:   drawBmConfirm(); break;
    case TV_GROUPS:       drawTgGroups(); break;
    case TV_LIST:         drawTgList(); break;
    case TV_TYPE:         drawTgType(); break;
    case TV_PRIV_KEYS:    drawTgPrivKeys(); break;
    case TV_PRIV_LOOKUP:  drawTgPrivLookup(); break;
    case TV_PRIV_CONFIRM: drawTgPrivConfirm(); break;
    case TV_XLX_LIST:     drawXlxList(); break;
    case TV_XLX_TYPE:     drawXlxType(); break;
    case TV_XLX_MODULE:   drawXlxModule(); break;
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

// ---- Calibrate: RX offset by BER, like Pi-Star's MMDVMCal, on the knob (requested by users) -------
// The user keys up on the radio; the hotspot measures the BER of each transmission (bits with a known
// value: sync, EMB, LC). Turning moves the RX offset 25 Hz (a quick spin: 100 Hz); the modem gets it
// between transmissions. TX moves by the same amount (same crystal), unless "set caltx 0".
// Push = save, hold = leave with the old values. While open, RF calls are not sent to the network.
extern int32_t mmdvmRxOffset, mmdvmTxOffset;
struct CalHist { int32_t off; float ber; };
static CalHist calHist[6];
static int calHistN = 0;
static int32_t calRxStart = 0, calTxStart = 0;
static int32_t calPending = 0, calApplied = 0, calCallOff = 0;
static bool calDirty = false, calWaitApply = false, calOnAir = false;
static unsigned long calChangedMs = 0, calTurnMs[3] = {0, 0, 0};
static uint32_t calSeq = 0;

static void calibOpen() {
  calRxStart = calApplied = calPending = calCallOff = mmdvmRxOffset;
  calTxStart = mmdvmTxOffset;
  calHistN = 0; calDirty = calWaitApply = calOnAir = false;
  calSeq = dmrRfBerSeq();
  memset(calTurnMs, 0, sizeof(calTurnMs));
  dmrCalibActive = true;
  addLogMessage("[TFT Task] Calibrate: RX offset " + String(mmdvmRxOffset) + " Hz, TX " + String(mmdvmTxOffset) + " Hz");
}

static void calibClose(bool save) {
  dmrCalibActive = false;
  if (save) {
    extern void saveSettings();
    saveSettings();
    if (calDirty) modemRetuneRequested = true;
    addLogMessage("[TFT Task] Calibrate: saved RX " + String(mmdvmRxOffset) + " Hz, TX " + String(mmdvmTxOffset) + " Hz");
    tftNotify(TFT_N("CALIBRATE"), TFT_N("Offset saved"), (String(mmdvmRxOffset) + " Hz").c_str(), 2000);
  } else {
    bool changed = mmdvmRxOffset != calRxStart || mmdvmTxOffset != calTxStart;
    mmdvmRxOffset = calRxStart;
    mmdvmTxOffset = calTxStart;
    if (changed || calApplied != calRxStart || calWaitApply) modemRetuneRequested = true;   // back to what the modem had
    addLogMessage("[TFT Task] Calibrate: cancelled, offsets unchanged");
  }
  calDirty = false;
}

static void calibTurn(int dir) {
  unsigned long now = millis();
  calTurnMs[0] = calTurnMs[1]; calTurnMs[1] = calTurnMs[2]; calTurnMs[2] = now;
  uint8_t recent = 0;
  for (int i = 0; i < 3; i++) if (calTurnMs[i] && now - calTurnMs[i] < 400) recent++;
  mmdvmRxOffset = calibClamp((int64_t)mmdvmRxOffset + dir * calibStep(recent));
  mmdvmTxOffset = calibTxFollow(calibTxFollowEnabled, calTxStart, calRxStart, mmdvmRxOffset);
  calDirty = true;
  calChangedMs = now;
}

// Called by the task loop while the screen is open: applies a new offset after the knob rests,
// and adds each finished transmission to the history. True = redraw.
static bool calibPoll() {
  bool redraw = false;
  if (calDirty && millis() - calChangedMs > 400 && calPending != mmdvmRxOffset) {
    calPending = mmdvmRxOffset;
    calWaitApply = true;
    modemRetuneRequested = true;
    redraw = true;
  }
  if (calWaitApply && !modemRetuneRequested) { calWaitApply = false; calApplied = calPending; redraw = true; }
  bool onAir;
  dmrRfBer(onAir);
  if (onAir && !calOnAir) calCallOff = calApplied;    // this transmission is measured with that offset
  calOnAir = onAir;
  uint32_t seq = dmrRfBerSeq();
  if (seq != calSeq) {
    calSeq = seq;
    float ber = dmrRfLastBer();
    if (ber >= 0) {
      if (calHistN == 6) { memmove(calHist, calHist + 1, sizeof(CalHist) * 5); calHistN = 5; }
      calHist[calHistN++] = {calCallOff, ber};
    }
    redraw = true;
  }
  return redraw;
}

static uint16_t berColour(float ber) {
  int l = berLevel(ber);
  return l < 0 ? C_DIM : l == 0 ? C_GREEN : l == 1 ? C_ORANGE : RGB565_RED;
}

static String hzText(int32_t hz) { return (hz > 0 ? "+" : "") + String(hz) + " Hz"; }

static void drawCalibPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("CALIBRATE"), true);
  g->setTextSize(1);
  g->setTextColor(C_DIM);
  g->setCursor(8, 27); g->print(TR("RX offset"));
  g->setCursor(186, 27); g->print(TR("BER"));
  printFit(hzText(mmdvmRxOffset), 8, 39, 3, calWaitApply || (calDirty && calPending != mmdvmRxOffset) ? C_ORANGE : RGB565_WHITE, 9);
  bool onAir;
  float ber = dmrRfBer(onAir);
  printFit(ber < 0 ? String("--") : String(ber, 1) + "%", 186, 39, 3, berColour(ber), 7);
  printFit(onAir ? String(TR("on the air")) : ber < 0 ? String(TR("no call yet")) : String(TR("last call")),
           186, 66, 1, onAir ? C_GREEN : C_MUTED, 22);
  String tx = TRF("TX offset: %s", hzText(mmdvmTxOffset));
  if (calibTxFollowEnabled) tx += String(" ") + TR("(follows RX)");
  printFit(tx, 8, 78, 1, C_MUTED, 50);
  printFit(calWaitApply || (calDirty && calPending != mmdvmRxOffset) ? String(TR("applying after this call...")) : TRF("step %s Hz, spin fast: 100", String(CALIB_STEP_FINE)),
           8, 89, 1, C_DIM, 50);
  for (int i = 0; i < calHistN; i++) {                 // newest first, 3 per row
    const CalHist &h = calHist[calHistN - 1 - i];
    int x = 8 + (i % 3) * 102, y = 103 + (i / 3) * 12;
    printFit(hzText(h.off), x, y, 1, C_MUTED, 9);
    printFit(String(h.ber, 1) + "%", x + 60, y, 1, berColour(h.ber), 6);
  }
  centerText(TR("key up the radio, turn to adjust"), g->height() - 36, 1, C_MUTED);
  centerText(TR("push: save   hold: cancel"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Firmware update from the Community Edition releases ----------------------------------------
// One list: the channel (stable / beta) on top, then every version GitHub has for this board, newest
// first. Push on a version arms it, push again installs it: newer, older (rollback) or the other
// channel. The hotspot restarts, downloads right after boot and restarts into the chosen version.
static int updSel = 0;                 // 0 = channel row, 1.. = versions (or "try again" with no list)
static const int UPD_ROWS = 3;

static const int UPD_FIXED = 1 + CE_EDITION_SWITCH;   // channel row, and the edition row where there are two
static int updRowCount() { int n = ceReleaseCount(); return UPD_FIXED + (n ? n : 1); }

static bool updIsCurrent(const CeRelease &r) {      // this build is that tag (or main after it)
  if (ceUpdateSwitching()) return false;              // the other edition: no version of it is installed
  const char *cur = ceVersion();
  size_t n = strlen(r.tag);
  return strncmp(cur, r.tag, n) == 0 && (cur[n] == 0 || (cur[n] == '-' && strncmp(cur + n, "-beta", 5) != 0));
}

static void drawUpdatePage() {
  g->fillScreen(C_BG);
  drawHeader(TR("UPDATE"), false);
  CeUpdateState st = ceUpdateState();
  String latest = ceUpdateLatest(), target = ceUpdateTarget();
  String l1, hint;
  uint16_t c = RGB565_WHITE;
  switch (st) {
    case CEU_IDLE: case CEU_CHECKING: l1 = TR("Checking GitHub..."); c = C_MUTED; break;
    case CEU_UP_TO_DATE: l1 = TR("Up to date"); c = C_GREEN; break;
    case CEU_AVAILABLE: l1 = ceUpdateSwitching() ? TR("Pick a version of it") : TR("New version available"); c = C_GREEN; break;   // which one: "newest" in the list
    case CEU_CHECK_FAILED: l1 = TRF("Could not check: %s", ceUpdateError()); c = C_ORANGE; break;
    case CEU_DOWNLOADING: l1 = TRF("Installing %s...", target.length() ? target : latest); c = C_ORANGE; break;
    case CEU_INSTALL_FAILED: l1 = TRF("Update failed: %s", ceUpdateError()); c = RGB565_RED; break;
    case CEU_RESTARTING: l1 = TR("Restarting to install"); c = C_GREEN; break;
  }
  bigRow(l1, 8, 28, (g->width() - 16) / 12, c, true);   // the state, big: the first thing to read
  bool busy = st == CEU_DOWNLOADING || st == CEU_RESTARTING;
  if (busy) {
    centerText(TR("The hotspot restarts, downloads"), 80, 1, C_MUTED);
    centerText(TR("and restarts again (about a minute)"), 94, 1, C_MUTED);
    centerText(TR("do not power off"), g->height() - 24, 1, C_ORANGE);
    drawFooter();
    flush();
    return;
  }
  int rows = updRowCount();
  if (updSel >= rows) updSel = rows - 1;
  int top = updSel - UPD_ROWS + 2;
  if (top > rows - UPD_ROWS) top = rows - UPD_ROWS;
  if (top < 0) top = 0;
  for (int i = top; i < rows && i < top + UPD_ROWS; i++) {
    int16_t y = 58 + (i - top) * 27;
    bool sel = i == updSel;
    if (sel) g->fillRoundRect(2, y - 6, g->width() - 4, 27, 4, C_BAR);
    if (i == 0) {
      bool beta = ceUpdateChannel() == CE_CH_BETA;
      bigRow(TRF("Channel: %s", beta ? TR("Beta") : TR("Stable")), 8, y, (g->width() - 16) / 12, sel ? RGB565_WHITE : beta ? C_ORANGE : C_GREEN, sel);
      continue;
    }
#if CE_EDITION_SWITCH
    if (i == 1) {
      bool bm = ceUpdateEdition() == CE_ED_BM;
      bigRow(TRF("Edition: %s", bm ? "BrandMeister" : "Community"), 8, y, (g->width() - 16) / 12,
             sel ? RGB565_WHITE : ceUpdateSwitching() ? C_ORANGE : C_GREEN, sel);
      continue;
    }
#endif
    CeRelease r;
    if (!ceReleaseGet(i - UPD_FIXED, r)) {
      bigRow(st == CEU_CHECK_FAILED ? TR("Try again (restarts first)") : TR("No versions yet"), 8, y, (g->width() - 16) / 12, sel ? RGB565_WHITE : C_MUTED, sel);
      continue;
    }
    bool cur = updIsCurrent(r);
    g->fillCircle(10, y + 7, 4, cur ? C_GREEN : C_ICON_OFF);
    bigRow(r.tag, 20, y, 15, sel ? RGB565_WHITE : cur ? C_GREEN : C_MUTED, sel);   // v2026.12.10.2 = 13
    // right column, small: installed / newest / date, and the channel under it
    String note = cur ? String(TR("installed")) : latest == r.tag ? String(TR("newest")) : String(r.date);
    String chan = r.beta ? TR("beta") : TR("stable");
    int16_t rx = g->width() - 8;
    printFit(note, rx - min(tftCols(note), 13) * 6, y, 1, cur || latest == r.tag ? C_GREEN : C_DIM, 13);
    printFit(chan, rx - min(tftCols(chan), 13) * 6, y + 9, 1, r.beta ? C_ORANGE : C_DIM, 13);
  }
  CeRelease r;
  if (updSel == 0) hint = TR("push: change channel   hold: back");
  else if (updSel < UPD_FIXED) hint = TR("push: change edition   hold: back");
  else if (!ceReleaseGet(updSel - UPD_FIXED, r)) hint = st == CEU_CHECK_FAILED ? TR("push: try again   hold: back") : TR("hold: back");
  else if (updIsCurrent(r)) hint = TR("installed   hold: back");
  else if (updateArmed) hint = TRF("PUSH AGAIN TO INSTALL %s", r.tag);
  else if (ceUpdateSwitching()) hint = TR("push: install this edition");
  else hint = ceTagCompare(r.tag, ceVersion()) < 0 ? TR("push: go back to this version") : TR("push: install   hold: back");
  if (WiFi.status() != WL_CONNECTED) hint = TR("Needs internet: connect the hotspot to Wi-Fi");
  centerText(hint, g->height() - 24, 1, updateArmed ? C_ORANGE : C_DIM);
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
  printFit(String(TR("Original firmware")) + ": PD2EMC (Einstein) & PD8JO", 12, y, 1, RGB565_WHITE, 50); y += 13;
  printFit(String(TR("Modem firmware")) + ": CA6JAU", 12, y, 1, C_MUTED, 50); y += 13;
  printFit(CE_EDITION_NAME ": PU2TQF", 12, y, 1, C_MUTED, 50); y += 13;
  g->drawFastHLine(40, y, g->width() - 80, C_DIM); y += 6;
  centerText(TR("In memory of"), y, 1, C_MUTED); y += 11;
  centerText("PU4BLA", y, 2, C_ORANGE); y += 19;
  centerText("Gustavo, Silent Key 2024", y, 1, RGB565_WHITE); y += 12;
  centerText(TR("He taught so many of us DMR"), y, 1, C_MUTED); y += 12;
  centerText(TR("73, friend."), y, 1, C_ORANGE);
  drawFooter();
  flush();
}

// ---- Configuration profiles (knob): network + radio settings for each place ------------------------
// The saved profiles (green dot = active), push loads one and logs in to its network again; the last
// row saves the current settings as a new profile ("Profile N"). Requested by users.
static ProfileSummary profList[PROFILE_MAX];
static int profNum[PROFILE_MAX];
static int profCount = 0, profSel = 0, profActiveN = 0, profFree = 0;

static void profRefresh() {
  profCount = 0;
  profActiveN = profileActive();
  profFree = profileFirstFree();
  for (int n = 1; n <= PROFILE_MAX; n++) {
    ProfileSummary p;
    if (profileSummary(n, p)) { profList[profCount] = p; profNum[profCount++] = n; }
  }
  if (profSel > profCount) profSel = profCount;
}

static void drawProfilesPage() {
  g->fillScreen(C_BG);
  drawHeader(TR("PROFILES"), true);
  int rows = profCount + 1, top = listTop(profSel, rows);
  for (int i = top; i < rows && i < top + LIST_ROWS; i++) {
    int16_t y = 28 + (i - top) * 18;
    bool sel = i == profSel;
    if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 18, 3, C_BAR);
    if (i == profCount) {                               // last row: save as new
      g->drawFastHLine(6, y + 3, 9, C_ORANGE);
      g->drawFastVLine(10, y - 1, 9, C_ORANGE);
      printFit(profFree ? TR("Save current as new profile") : TR("All 5 profiles in use"), 20, y, 1,
               sel ? RGB565_WHITE : C_ORANGE, 48);
      continue;
    }
    const ProfileSummary &p = profList[i];
    bool act = profNum[i] == profActiveN;
    g->fillCircle(10, y + 3, 3, act ? C_GREEN : C_ICON_OFF);
    printFit(String(profNum[i]) + " " + p.name, 20, y, 1, sel ? RGB565_WHITE : act ? C_GREEN : C_MUTED, 20);
    char f[12];
    snprintf(f, sizeof(f), "%lu.%03lu", (unsigned long)(p.tx / 1000000UL), (unsigned long)(p.tx % 1000000UL / 1000));
    printFit(p.network + " " + f, 148, y, 1, C_DIM, 28);
  }
  if (!profCount) {
    centerText(TR("No profiles yet"), 70, 1, C_MUTED);
    centerText(TR("Save one here or on the web page (DMR)"), 86, 1, C_DIM);
  }
  centerText(profSel == profCount ? TR("push: save   hold: back") : TR("turn: move   push: load   hold: back"),
             g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// ---- Multi-mode: choose the active mode, YSF reflectors (src/mmdvm/MODES.md) ---------------------
// Mode page: the implemented modes and "Off"; push switches at once (no reboot), hold goes back.
static int modeSel = 0;
static uint8_t modeChoices[MMDVM_MODE_COUNT + 1];
static int modeChoiceCount = 0;

static void modeBuild() {
  static const uint8_t ORDER[] = {MMDVM_MODE_DMR, MMDVM_MODE_YSF, MMDVM_MODE_P25, MMDVM_MODE_NXDN, MMDVM_MODE_DSTAR,
                                  MMDVM_MODE_M17, MMDVM_MODE_YSF2DMR, MMDVM_MODE_NXDN2DMR, MMDVM_MODE_DMR2YSF,
                                  MMDVM_MODE_DMR2NXDN};
  modeChoiceCount = 0;
  for (uint8_t m : ORDER) if (mmdvmModeImplemented(m)) modeChoices[modeChoiceCount++] = m;
  modeChoices[modeChoiceCount++] = MMDVM_MODE_NONE;
}

static void drawModePage() {
  modeBuild();
  g->fillScreen(C_BG);
  drawHeader(TR("MODE"), true);
  int16_t rowH = modeChoiceCount > 6 ? 15 : modeChoiceCount > 5 ? 19 : 22;   // up to seven choices above the help line
  const int VISIBLE = 7;                        // more (the cross modes): the list scrolls with the selection
  int first = modeChoiceCount > VISIBLE && modeSel >= VISIBLE ? modeSel - VISIBLE + 1 : 0;
  for (int i = first; i < modeChoiceCount && i < first + VISIBLE; i++) {
    int16_t y = (rowH < 22 ? 30 : 32) + (i - first) * rowH;
    bool sel = i == modeSel;
    uint8_t m = modeChoices[i];
    if (sel) g->fillRoundRect(2, y - (rowH < 22 ? 4 : 6), g->width() - 4, rowH - 2, 3, C_BAR);
    String label = m == MMDVM_MODE_NONE ? String(TR("Off (no voice mode)")) : String(mmdvmModeName(m));
    if (m == mmdvmActiveMode) label += String("  ") + TR("(active)");
    printFit(label, 12, y, 1, sel ? RGB565_WHITE : (m == mmdvmActiveMode ? C_GREEN : C_MUTED), 50);
  }
  // the status takes the place of the help line, so it never lands on the list
  if (mmdvmModeSwitching()) centerText(TR("switching..."), g->height() - 24, 1, C_ORANGE);
  else if (mmdvmCoreStats.lastSwitchError[0]) centerText(mmdvmCoreStats.lastSwitchError, g->height() - 24, 1, C_ORANGE);
  else centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

// YSF page: chooser (favourites, by country, all, type a number, FCS rooms, favourite on/off, unlink),
// lists. FCS: servers (with favourites and "type a room" on top), the rooms of a server, the keyboard.
enum YsfView : uint8_t { YV_CHOOSER, YV_GROUPS, YV_LIST, YV_TYPE, YV_FCS, YV_FCS_ROOMS, YV_FCS_TYPE };
static uint8_t ysfView = YV_CHOOSER;
static int ysfChooseSel = 0, ysfGroupSel = 0, ysfListSel = 0;
static char ysfListCc[3] = "";
static int8_t ysfListKind = 0;                 // 0 = all, 1 = favourites, 2 = one country
static const int YSF_LIST_CAP = 700;           // entries of one country / the favourites (largest country ~560)
static uint16_t *ysfListIdx = nullptr;         // PSRAM, made the first time a list opens
static int ysfListCount = 0;
static const YsfDirData *ysfListFor = nullptr;
static char ysfKbText[8];
static uint8_t ysfKbLen = 0;
static const int YSF_CHOICES = 7;
static bool kbInput(uint8_t ev, char *buf, uint8_t &len, int maxLen);
static int fcsSel = 0, fcsRoomSel = 0;
static int8_t fcsRoomsServer = -1;             // -1 = favourite rooms, else index of the server row

static void ysfBuildList() {
  const YsfDirData *d = ysfDirData();
  ysfListFor = d;
  ysfListCount = 0;
  if (!d) return;
  if (ysfListKind == 0) { ysfListCount = d->count; return; }   // all: the directory itself, by name
  if (!ysfListIdx) ysfListIdx = (uint16_t *)ps_malloc(YSF_LIST_CAP * sizeof(uint16_t));
  if (!ysfListIdx) ysfListIdx = (uint16_t *)malloc(YSF_LIST_CAP * sizeof(uint16_t));
  if (!ysfListIdx) return;
  const int cap = YSF_LIST_CAP;
  for (int i = 0; i < d->count && ysfListCount < cap; i++)
    if (ysfListKind == 1 ? ysfIsFavorite(d->entries[i].id) : ysfDirInGroup(d->entries[i], ysfListCc))
      ysfListIdx[ysfListCount++] = (uint16_t)i;
}

static const YsfReflector *ysfItem(int i) {
  const YsfDirData *d = ysfListFor;
  if (!d || i < 0 || i >= ysfListCount) return nullptr;
  return &d->entries[ysfListKind == 0 ? i : ysfListIdx[i]];
}

static void ysfOpenList(int kind, const char *cc) {
  ysfListKind = kind;
  strlcpy(ysfListCc, cc ? cc : "", sizeof(ysfListCc));
  ysfBuildList();
  ysfListSel = 0;
  for (int i = 0; i < ysfListCount; i++) if (ysfItem(i)->id == ysfSettings.reflId) ysfListSel = i;
  ysfView = YV_LIST;
}

// ---- FCS rooms ----
// Server rows: from the room list when loaded (built-in servers included), else the built-in list
static int fcsServerCount() {
  const FcsDirData *d = fcsDirData();
  return d ? d->serverCount : FCS_KNOWN_SERVER_COUNT;
}

static uint16_t fcsServerAt(int i, int *named) {
  const FcsDirData *d = fcsDirData();
  if (named) *named = d ? d->serverRooms[i] : 0;
  return d ? d->servers[i] : FCS_KNOWN_SERVERS[i];
}

// Rooms of the open list: favourites, the named rooms of a server, or 00-99 when it has no names
static int fcsRoomCount() {
  if (fcsRoomsServer < 0) return fcsFavoriteCount;
  if (fcsRoomsServer >= fcsServerCount()) return 0;
  int first, n = fcsDirServerRooms(fcsServerAt(fcsRoomsServer, nullptr), first);
  return n ? n : 100;
}

static uint32_t fcsRoomAt(int i) {
  if (fcsRoomsServer < 0) return i < fcsFavoriteCount ? fcsFavorites[i] : 0;
  uint16_t server = fcsServerAt(fcsRoomsServer, nullptr);
  int first, n = fcsDirServerRooms(server, first);
  if (n) return i < n ? fcsDirData()->rooms[first + i].id : 0;
  return (uint32_t)server * 100 + i;
}

static void fcsLinkFromScreen(uint32_t room) {
  if (room < FCS_ROOM_MIN) return;
  char name[10];
  fcsRoomName(room, name);
  ysfRequestFcs(room);
  addLogMessage("[TFT Task] FCS link " + String(name) + " from the knob menu");
  tftNotify("FCS", name, TR("linking..."), 2500);
  subPage = SUB_NONE; menuMode = false;
}

static void ysfLinkFromScreen(const YsfReflector *r) {
  ysfRequestLink(r->id, r->name, r->host, r->port);
  addLogMessage("[TFT Task] YSF link " + String(r->name) + " from the knob menu");
  tftNotify("YSF", r->name, TR("linking..."), 2500);
  subPage = SUB_NONE; menuMode = false;
}

static String ysfDirStateText() {
  YsfDirState st = ysfDirState();
  if (st == YSD_FAILED) return TR("List download failed, push to retry");
  return TR("Loading the reflector list...");
}

static void drawYsfRows(const String *rows, int count, int sel, const bool *green) {
  const int rows6 = 6;
  int first = max(0, min(sel - rows6 / 2, count - rows6));
  for (int i = first; i < first + rows6 && i < count; i++) {
    int16_t y = 32 + (i - first) * 19;
    bool s = i == sel;
    if (s) g->fillRoundRect(2, y - 5, g->width() - 4, 18, 3, C_BAR);
    printFit(rows[i], 12, y, 1, s ? RGB565_WHITE : (green && green[i] ? C_GREEN : C_MUTED), 50);
  }
}

static void drawYsfPage() {
  g->fillScreen(C_BG);
  const YsfDirData *d = ysfDirData();
  switch (ysfView) {
    case YV_GROUPS: {
      drawHeader(TR("YSF COUNTRY"), true);
      if (!d) { centerText(ysfDirStateText(), 70, 1, C_MUTED); break; }
      int n = d->groupCount;
      int first = max(0, min(ysfGroupSel - 3, n - 6));
      String rows[6];
      for (int i = 0; i < 6 && first + i < n; i++)
        rows[i] = String(d->groups[first + i].cc[0] ? d->groups[first + i].cc : TR("Other")) + "  (" + String(d->groups[first + i].count) + ")";
      drawYsfRows(rows, min(6, n - first), ysfGroupSel - first, nullptr);
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case YV_LIST: {
      drawHeader(ysfListKind == 1 ? TR("YSF FAVOURITES") : ysfListKind == 2 ? String("YSF ") + ysfListCc : String(TR("YSF REFLECTORS")), true);
      if (!d) { centerText(ysfDirStateText(), 70, 1, C_MUTED); break; }
      if (d != ysfListFor) ysfBuildList();
      if (!ysfListCount) { centerText(ysfListKind == 1 ? TR("No favourites yet") : TR("Nothing here"), 70, 1, C_MUTED); break; }
      String rows[6];
      bool green[6];
      int first = max(0, min(ysfListSel - 3, ysfListCount - 6));
      for (int i = 0; i < 6 && first + i < ysfListCount; i++) {
        const YsfReflector *r = ysfItem(first + i);
        char num[8];
        snprintf(num, sizeof(num), "%05lu", (unsigned long)r->id);
        rows[i] = String(ysfIsFavorite(r->id) ? "* " : "  ") + num + "  " + r->name + "  " + r->desc;
        green[i] = !ysfOnFcs() && r->id == ysfSettings.reflId && ysfLinked();
      }
      drawYsfRows(rows, min(6, ysfListCount - first), ysfListSel - first, green);
      printFit(String(ysfListSel + 1) + "/" + String(ysfListCount), g->width() - 60, 24, 1, C_DIM, 10);
      centerText(TR("turn: move   push: link   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case YV_TYPE: {
      drawHeader(TR("YSF NUMBER"), false);
      long id = ysfKbLen ? atol(ysfKbText) : 0;
      const YsfReflector *r = id ? ysfDirFind(id) : nullptr;
      if (r) printFit(String(r->name) + "  " + r->desc, 6, 24, 1, C_GREEN, 52);
      else printFit(TR("Type the number, OK links it"), 6, 24, 1, C_MUTED, 52);
      drawKeyboard(ysfKbText, ysfKbLen, false);
      flush();
      return;
    }
    case YV_FCS: {
      drawHeader(TR("FCS ROOMS"), true);
      int n = 2 + fcsServerCount();
      String rows[6];
      int first = max(0, min(fcsSel - 3, n - 6));
      for (int i = 0; i < 6 && first + i < n; i++) {
        int k = first + i;
        if (k == 0) rows[i] = TR("Favourite rooms") + String(" (") + String(fcsFavoriteCount) + ")";
        else if (k == 1) rows[i] = TR("Type a room number");
        else {
          int named;
          char sn[7];
          fcsServerName(fcsServerAt(k - 2, &named), sn);
          rows[i] = String(sn) + (named ? "  (" + String(named) + ")" : String(""));
        }
      }
      drawYsfRows(rows, min(6, n - first), fcsSel - first, nullptr);
      if (fcsDirState() == FSD_LOADING) printFit(TR("Loading the room list..."), 6, 24, 1, C_DIM, 52);
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case YV_FCS_ROOMS: {
      String title = TR("FCS FAVOURITES");
      if (fcsRoomsServer >= 0) { char sn[7]; fcsServerName(fcsServerAt(fcsRoomsServer, nullptr), sn); title = sn; }
      int n = fcsRoomCount();
      if (n && fcsRoomsServer >= 0) title += " " + String(fcsRoomSel + 1) + "/" + String(n);   // the counter in the title
      drawHeader(title, true);
      if (!n) { centerText(TR("No favourites yet"), 70, 1, C_MUTED); centerText(TR("hold: back"), g->height() - 24, 1, C_DIM); break; }
      String rows[6];
      bool green[6];
      int first = max(0, min(fcsRoomSel - 3, n - 6));
      for (int i = 0; i < 6 && first + i < n; i++) {
        uint32_t room = fcsRoomAt(first + i);
        char name[10];
        fcsRoomName(room, name);
        const FcsRoom *r = fcsDirFind(room);
        rows[i] = String(fcsIsFavorite(room) ? "* " : "  ") + name + "  " + (r ? r->name : "");
        green[i] = ysfOnFcs() && room == ysfSettings.reflId && ysfLinked();
      }
      drawYsfRows(rows, min(6, n - first), fcsRoomSel - first, green);
      centerText(TR("turn: move   push: link   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case YV_FCS_TYPE: {
      drawHeader(TR("FCS ROOM"), false);
      uint32_t room = 0;
      const FcsRoom *r = ysfKbLen && fcsParseRoom(ysfKbText, room) ? fcsDirFind(room) : nullptr;
      char name[10];
      if (room) fcsRoomName(room, name);
      if (room) printFit(String(name) + "  " + (r ? r->name : ""), 6, 24, 1, C_GREEN, 52);
      else printFit(TR("Type the room (00450 = FCS004-50), OK links it"), 6, 24, 1, C_MUTED, 52);
      drawKeyboard(ysfKbText, ysfKbLen, false);
      flush();
      return;
    }
    default: {
      drawHeader("YSF", true);
      String state = ysfSettings.reflName[0] ? String(ysfSettings.reflName) + "  -  " + TR(ysfLinkStateName(ysfLinkState()))
                                             : String(TR("No reflector linked"));
      if (ysfOnFcs()) {
        const FcsRoom *r = fcsDirFind(ysfSettings.reflId);
        if (r) state = String(ysfSettings.reflName) + " " + r->name + "  -  " + TR(ysfLinkStateName(ysfLinkState()));
      }
      printFit(state, 12, 26, 1, ysfLinked() ? C_GREEN : C_ORANGE, 50);
      bool fcs = ysfOnFcs();
      bool fav = ysfSettings.reflId && (fcs ? fcsIsFavorite(ysfSettings.reflId) : ysfIsFavorite(ysfSettings.reflId));
      String items[YSF_CHOICES] = {TR("Favourites") + String(" (") + String(ysfFavoriteCount) + ")", TR("By country"),
                                   TR("All reflectors (by name)"), TR("Type a reflector number"), TR("FCS rooms"),
                                   fav ? TR("Remove from favourites") : TR("Add to favourites"), TR("Unlink")};
      // 7 rows, 15 px apart: the last bar ends at y 142, above the help line (height - 24 = 146)
      for (int i = 0; i < YSF_CHOICES; i++) {
        int16_t y = 42 + i * 15;
        bool sel = i == ysfChooseSel;
        if (sel) g->fillRoundRect(2, y - 4, g->width() - 4, 15, 3, C_BAR);
        bool off = (i == 5 && !ysfSettings.reflId) || (i == 6 && !ysfSettings.reflName[0]);
        printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : off ? C_DIM : (i == 6 ? C_ORANGE : C_MUTED), 50);
      }
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
  }
  drawFooter();
  flush();
}

// D-Star page: chooser (favourites, XLX/DCS, XRF, type an XLX number, favourite on/off, unlink), the
// lists, the number keyboard and the module picker (A-Z) that links
enum DstarView : uint8_t { DV_CHOOSER, DV_LIST, DV_TYPE, DV_MODULE };
static uint8_t dsView = DV_CHOOSER;
static int dsChooseSel = 0, dsListSel = 0;
static int8_t dsListKind = 0;                  // 0 = favourites, 1 = XLX / DCS, 2 = XRF
static char dsPickName[7] = "";                // reflector waiting for its module
static char dsPickModule = 'C';
static char dsKbText[4];
static uint8_t dsKbLen = 0;
static const int DS_CHOICES = 6;

// The list as a range of the directory (sorted by name: DCS... before XRF...) or the favourites
static void dsListRange(int &first, int &count) {
  first = 0; count = 0;
  if (dsListKind == 0) { count = dstarFavoriteCount; return; }
  const DStarDirData *d = dstarDirData();
  if (!d) return;
  int i = 0;
  while (i < d->count && d->entries[i].proto != (dsListKind == 1 ? DSP_DCS : DSP_DEXTRA)) i++;
  first = i;
  while (i < d->count && d->entries[i].proto == (dsListKind == 1 ? DSP_DCS : DSP_DEXTRA)) i++;
  count = i - first;
}

static void dsOpenList(int kind) {
  dsListKind = kind;
  dsListSel = 0;
  int first, count;
  dsListRange(first, count);
  const DStarDirData *d = dstarDirData();
  for (int i = 0; i < count; i++) {
    const char *n = kind == 0 ? dstarFavorites[i] : (d ? d->entries[first + i].name : "");
    if (!strncmp(n, dstarSettings.reflName, 6)) { dsListSel = i; break; }
  }
  dsView = DV_LIST;
}

static void dsOpenModule(const char *name) {
  strlcpy(dsPickName, name, sizeof(dsPickName));
  dsPickModule = dstarSettings.reflModule;
  dsView = DV_MODULE;
}

static void dsLinkNow(const char *name, char module) {
  if (!dstarRequestLink(name, module)) return;
  addLogMessage(String("[TFT Task] D-Star link ") + name + " " + module + " from the knob menu");
  String line = String(name) + " " + module;
  tftNotify("D-STAR", line.c_str(), TR("linking..."), 2500);
  subPage = SUB_NONE; menuMode = false;
}

static String dsDirStateText() {
  if (dstarDirState() == DSD_FAILED) return TR("List download failed, push to retry");
  return TR("Loading the reflector list...");
}

static void drawDstarPage() {
  g->fillScreen(C_BG);
  switch (dsView) {
    case DV_LIST: {
      drawHeader(dsListKind == 0 ? TR("D-STAR FAVOURITES") : dsListKind == 1 ? String("XLX / DCS") : String("XRF"), true);
      const DStarDirData *d = dstarDirData();
      if (dsListKind && !d) { centerText(dsDirStateText(), 70, 1, C_MUTED); break; }
      int first, count;
      dsListRange(first, count);
      if (!count) { centerText(dsListKind == 0 ? TR("No favourites yet") : TR("Nothing here"), 70, 1, C_MUTED); break; }
      if (dsListSel >= count) dsListSel = count - 1;
      String rows[6];
      bool green[6];
      int top = max(0, min(dsListSel - 3, count - 6));
      for (int i = 0; i < 6 && top + i < count; i++) {
        if (dsListKind == 0) {
          const char *f = dstarFavorites[top + i];
          rows[i] = String(f).substring(0, 6) + " " + f[6];
          green[i] = dstarLinked() && !strncmp(f, dstarSettings.reflName, 6) && f[6] == dstarSettings.reflModule;
        } else {
          const DStarReflector &r = d->entries[first + top + i];
          rows[i] = String(r.name) + "  " + r.host;
          green[i] = dstarLinked() && !strncmp(r.name, dstarSettings.reflName, 6);
        }
      }
      drawYsfRows(rows, min(6, count - top), dsListSel - top, green);
      printFit(String(dsListSel + 1) + "/" + String(count), g->width() - 60, 24, 1, C_DIM, 10);
      centerText(dsListKind == 0 ? TR("turn: move   push: link   hold: back") : TR("turn: move   push: select   hold: back"),
                 g->height() - 24, 1, C_DIM);
      break;
    }
    case DV_TYPE:
      drawHeader(TR("XLX NUMBER"), false);
      printFit(dsKbLen ? String("XLX") + dsKbText : String(TR("Type the number, OK links it")), 6, 24, 1,
               dsKbLen ? C_GREEN : C_MUTED, 52);
      drawKeyboard(dsKbText, dsKbLen, false);
      flush();
      return;
    case DV_MODULE: {
      drawHeader(TR("MODULE"), true);
      String big = String(dsPickName) + " " + dsPickModule;
      printFit(big, (g->width() - (int16_t)big.length() * 18) / 2, 60, 3, RGB565_WHITE, 12);
      centerText(TR("turn: module   push: link   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    default: {
      drawHeader("D-STAR", true);
      String state = dstarSettings.reflName[0] ? dstarLinkedName() + "  -  " + TR(dstarLinkStateName(dstarLinkState()))
                                               : String(TR("No reflector linked"));
      printFit(state, 12, 26, 1, dstarLinked() ? C_GREEN : C_ORANGE, 50);
      bool fav = dstarSettings.reflName[0] && dstarIsFavorite(dstarSettings.reflName, dstarSettings.reflModule);
      String items[DS_CHOICES] = {TR("Favourites") + String(" (") + String(dstarFavoriteCount) + ")",
                                  String("XLX / DCS"), String("XRF"), TR("Type an XLX number"),
                                  fav ? TR("Remove from favourites") : TR("Add to favourites"), TR("Unlink")};
      for (int i = 0; i < DS_CHOICES; i++) {
        int16_t y = 42 + i * 17;          // six rows above the help line
        bool sel = i == dsChooseSel;
        if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 16, 3, C_BAR);
        bool off = (i == 4 || i == 5) && !dstarSettings.reflName[0];
        printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : off ? C_DIM : (i == 5 ? C_ORANGE : C_MUTED), 50);
      }
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
  }
  drawFooter();
  flush();
}

// M17 page: chooser (reflector list, parrot test, unlink), the list and the module picker (A-Z) that links
enum M17View : uint8_t { MV_CHOOSER, MV_LIST, MV_MODULE };
static uint8_t m17View = MV_CHOOSER;
static int m17ChooseSel = 0, m17ListSel = 0;
static char m17PickName[8] = "";
static char m17PickModule = 'A';
static const int M17_CHOICES = 3;
#ifdef CE_HAS_M17
static void m17OpenList() {
  m17ListSel = 0;
  const M17DirData *d = m17DirData();
  for (int i = 0; d && i < d->count; i++)
    if (!strcmp(d->entries[i].name, m17Settings.reflName)) { m17ListSel = i; break; }
  m17View = MV_LIST;
}

static void drawM17Page() {
  g->fillScreen(C_BG);
  switch (m17View) {
    case MV_LIST: {
      drawHeader(TR("M17 REFLECTORS"), true);
      const M17DirData *d = m17DirData();
      if (!d) {
        centerText(m17DirState() == M7D_FAILED ? TR("List download failed, push to retry") : TR("Loading the reflector list..."),
                   70, 1, C_MUTED);
        break;
      }
      int count = d->count;
      if (!count) { centerText(TR("Nothing here"), 70, 1, C_MUTED); break; }
      if (m17ListSel >= count) m17ListSel = count - 1;
      String rows[6];
      bool green[6];
      int top = max(0, min(m17ListSel - 3, count - 6));
      for (int i = 0; i < 6 && top + i < count; i++) {
        const M17Reflector &r = d->entries[top + i];
        rows[i] = String(r.name) + "  " + r.host;
        green[i] = m17Linked() && !strcmp(r.name, m17Settings.reflName);
      }
      drawYsfRows(rows, min(6, count - top), m17ListSel - top, green);
      printFit(String(m17ListSel + 1) + "/" + String(count), g->width() - 60, 24, 1, C_DIM, 10);
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case MV_MODULE: {
      drawHeader(TR("MODULE"), true);
      String big = String(m17PickName) + " " + m17PickModule;
      printFit(big, (g->width() - (int16_t)big.length() * 18) / 2, 60, 3, RGB565_WHITE, 12);
      centerText(TR("turn: module   push: link   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    default: {
      drawHeader("M17", true);
      String state = m17Settings.reflName[0] ? m17LinkedName() + "  -  " + TR(m17LinkStateName(m17LinkState()))
                                             : String(TR("No reflector linked"));
      printFit(state, 12, 26, 1, m17Linked() ? C_GREEN : C_ORANGE, 50);
      String items[M17_CHOICES] = {TR("Reflector list"), TR("Parrot test"), TR("Unlink")};
      for (int i = 0; i < M17_CHOICES; i++) {
        int16_t y = 42 + i * 17;
        bool sel = i == m17ChooseSel;
        if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 16, 3, C_BAR);
        bool off = i > 0 && !m17Linked() && (i == 1 || !m17Settings.reflName[0]);
        printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : off ? C_DIM : (i == 2 ? C_ORANGE : C_MUTED), 50);
      }
      M17Caller c[1];
      if (m17LastCallers(c, 1))
        printFit(TRF("Last heard: %s", String(c[0].call)), 12, 42 + 4 * 17, 1, C_MUTED, 50);
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
  }
  drawFooter();
  flush();
}
#else
static void drawM17Page() {}
#endif

// P25 / NXDN page (the active one of the two): chooser (favourites, all, type a number, favourite
// on/off, unlink) and the lists. The reflector number is the talkgroup.
enum TgrView : uint8_t { TRV_CHOOSER, TRV_LIST, TRV_TYPE };
static uint8_t tgrView = TRV_CHOOSER;
static int tgrChooseSel = 0, tgrListSel = 0;
static bool tgrFavList = false;
static char tgrKbText[8];
static uint8_t tgrKbLen = 0;
static const int TGR_CHOICES = 5;

static RefDirKind tgrKind() { return mmdvmActiveMode == MMDVM_MODE_NXDN ? RFD_NXDN : RFD_P25; }

static int tgrListCount() {                    // favourites: from the link (also when not in the list)
  TgReflLink *l = tgrLink();
  if (!l) return 0;
  if (tgrFavList) return l->favCount;
  const RefDirData *d = refDirData(tgrKind());
  return d ? d->count : 0;
}

static uint32_t tgrListTg(int i) {
  TgReflLink *l = tgrLink();
  if (!l || i < 0) return 0;
  if (tgrFavList) return i < l->favCount ? l->favs[i] : 0;
  const RefDirData *d = refDirData(tgrKind());
  return d && i < d->count ? d->entries[i].id : 0;
}

static void tgrLinkFromScreen(uint32_t tg) {
  TgReflLink *l = tgrLink();
  const char *mode = mmdvmModeName(mmdvmActiveMode);
  const TgReflector *r = refDirFind(tgrKind(), tg);
  if (!l || !r) { tftNotify(mode, TR("Not in the reflector list"), String(tg).c_str(), 2000); return; }
  l->requestLink(r->id, r->host, r->port);
  addLogMessage(String("[TFT Task] ") + mode + " link TG " + String(tg) + " from the knob menu");
  tftNotify(mode, (String("TG ") + String(tg)).c_str(), TR("linking..."), 2500);
  subPage = SUB_NONE; menuMode = false;
}

// C4FM > DMR page: type a talkgroup number, or one of the DMR favourite talkgroups
enum X2dView : uint8_t { X2V_LIST, X2V_TYPE };
static uint8_t x2dView = X2V_LIST;
static int x2dSel = 0;
static char x2dKbText[9];
static uint8_t x2dKbLen = 0;

static void x2dSetFromScreen(uint32_t tg) {
  if (!ysf2dmrSetTg(tg, "knob menu")) { tftNotify(TR("C4FM > DMR"), TR("Not a valid talkgroup"), String(tg).c_str(), 2000); return; }
  tftNotify(TR("C4FM > DMR"), (String("TG ") + String(tg)).c_str(), TR("linking..."), 2500);
  subPage = SUB_NONE; menuMode = false;
}

static void drawX2dPage() {
  g->fillScreen(C_BG);
  if (x2dView == X2V_TYPE) {
    drawHeader(TR("C4FM > DMR TALKGROUP"), false);
    printFit(TR("Type the number, OK uses it"), 6, 24, 1, C_MUTED, 52);
    drawKeyboard(x2dKbText, x2dKbLen, false);
    flush();
    return;
  }
  drawHeader(TR("C4FM > DMR TALKGROUP"), true);
  int n = 1 + dmrFavoriteCount;
  if (x2dSel >= n) x2dSel = n - 1;
  String rows[5];
  bool green[5];
  int first = max(0, min(x2dSel - 2, n - 5));
  for (int i = 0; i < 5 && first + i < n; i++) {
    int k = first + i;
    if (k == 0) { rows[i] = TR("Type a talkgroup number"); green[i] = false; continue; }
    const auto &f = dmrFavorites[k - 1];
    rows[i] = "TG " + String(f.tg) + "  " + f.name;
    green[i] = f.tg == ysf2dmrTg;
  }
  drawYsfRows(rows, min(5, n - first), x2dSel - first, green);
  // below the five rows (the list starts at y 32, so the status no longer lands on the first row)
  printFit(ysf2dmrTg ? TRF("Talkgroup %s  -  radio in DN", String(ysf2dmrTg)) : String(TR("No talkgroup yet  -  radio in DN")),
           12, 129, 1, ysf2dmrTg ? C_GREEN : C_ORANGE, 50);
  centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
  drawFooter();
  flush();
}

static void drawTgrPage() {
  g->fillScreen(C_BG);
  TgReflLink *l = tgrLink();
  String mode = mmdvmModeName(mmdvmActiveMode);
  if (!l) { drawHeader(mode, true); centerText(TR("Nothing here"), 70, 1, C_MUTED); drawFooter(); flush(); return; }
  RefDirKind k = tgrKind();
  switch (tgrView) {
    case TRV_LIST: {
      drawHeader(tgrFavList ? TRF("%s FAVOURITES", mode) : TRF("%s TALKGROUPS", mode), true);
      if (!tgrFavList && !refDirData(k)) {
        centerText(refDirState(k) == RFD_FAILED ? TR("List download failed, push to retry") : TR("Loading the reflector list..."),
                   70, 1, C_MUTED);
        break;
      }
      int n = tgrListCount();
      if (!n) { centerText(tgrFavList ? TR("No favourites yet") : TR("Nothing here"), 70, 1, C_MUTED); break; }
      if (tgrListSel >= n) tgrListSel = n - 1;
      String rows[6];
      bool green[6];
      int first = max(0, min(tgrListSel - 3, n - 6));
      for (int i = 0; i < 6 && first + i < n; i++) {
        uint32_t tg = tgrListTg(first + i);
        const TgReflector *r = refDirFind(k, tg);
        rows[i] = String(l->isFavorite(tg) ? "* " : "  ") + "TG " + String(tg) + "  " + (r ? r->host : "");
        green[i] = tg == l->s.reflId && l->linked();
      }
      drawYsfRows(rows, min(6, n - first), tgrListSel - first, green);
      printFit(String(tgrListSel + 1) + "/" + String(n), g->width() - 60, 24, 1, C_DIM, 10);
      centerText(TR("turn: move   push: link   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
    case TRV_TYPE: {
      drawHeader(TRF("%s NUMBER", mode), false);
      long tg = tgrKbLen ? atol(tgrKbText) : 0;
      const TgReflector *r = tg ? refDirFind(k, tg) : nullptr;
      if (r) printFit(String("TG ") + String(tg) + "  " + r->host, 6, 24, 1, C_GREEN, 52);
      else printFit(TR("Type the number, OK links it"), 6, 24, 1, C_MUTED, 52);
      drawKeyboard(tgrKbText, tgrKbLen, false);
      flush();
      return;
    }
    default: {
      drawHeader(mode, true);
      String state = l->s.reflId ? tgrLinkText(*l) + "  -  " + TR(tgLinkStateName(l->state())) : String(TR("No talkgroup linked"));
      printFit(state, 12, 26, 1, l->linked() ? C_GREEN : C_ORANGE, 50);
      bool fav = l->s.reflId && l->isFavorite(l->s.reflId);
      String items[TGR_CHOICES] = {TR("Favourites") + String(" (") + String(l->favCount) + ")", TR("All talkgroups"),
                                   TR("Type a talkgroup number"), fav ? TR("Remove from favourites") : TR("Add to favourites"),
                                   TR("Unlink")};
      for (int i = 0; i < TGR_CHOICES; i++) {
        int16_t y = 44 + i * 19;
        bool sel = i == tgrChooseSel;
        if (sel) g->fillRoundRect(2, y - 5, g->width() - 4, 18, 3, C_BAR);
        bool off = (i == 3 || i == 4) && !l->s.reflId;
        printFit(items[i], 12, y, 1, sel ? RGB565_WHITE : off ? C_DIM : (i == 4 ? C_ORANGE : C_MUTED), 50);
      }
      centerText(TR("turn: move   push: select   hold: back"), g->height() - 24, 1, C_DIM);
      break;
    }
  }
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
    case SUB_PROFILES: drawProfilesPage(); break;
    case SUB_CALIB: drawCalibPage(); break;
    case SUB_MODE: drawModePage(); break;
    case SUB_YSF: drawYsfPage(); break;
    case SUB_DSTAR: drawDstarPage(); break;
    case SUB_M17: drawM17Page(); break;
    case SUB_TGREFL: drawTgrPage(); break;
    case SUB_X2D: drawX2dPage(); break;
    default: drawUpdatePage(); break;
  }
}

// ------------------------------------------ Task -----------------------------------------------

// Pages (button 2 cycles): main (live call / last heard), recent calls, status, system
static const int PAGE_COUNT = TFT_PAGE_COUNT;
static const int PAGE_TALKGROUPS = 4;
static const int PAGE_HOSE = 5;        // BrandMeister talkgroups active now
static int page = 0;

static int pulsePhase = 0;
static bool appliedFlip = false;   // rotation currently set on the panel (setting tftFlip may change)

static void drawPage() {
  // display off: no need to draw, unless the web interface asks for a frame (live view keeps working)
  if (BRIGHTNESS_STEPS[brightnessStep] == 0 && !snapshotRequested) return;
  footerDots = -1;
  bigScrolling = false;                                   // set again by a long selected row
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
    case PAGE_HOSE: drawHosePage(); break;
    default: drawSystemPage(); break;
  }
}

// ---- Battery calibration ------------------------------------------------------------------------
// "Battery is full" (menu, web, console) and the automatic one after a long charge: after 2 min to
// settle (as the original firmware), 30 raw readings outside TX (a minute when quiet) are averaged
// and factor = 4.15 V / average (ce_logic.h).
// Plugging USB in during it cancels. "set batcal <volts>" with a multimeter is immediate.
static const unsigned long BATCAL_SETTLE_MS = 120000, BATCAL_SAMPLE_MS = 60000;
static const int BATCAL_SAMPLES = BATCAL_SAMPLE_MS / 2000;   // one per 2 s report; not counted while transmitting
static volatile uint8_t batCalRequest = 0;               // from other tasks: 1 = full, 2 = reset
static volatile uint8_t batCalState = TFT_BATCAL_IDLE;
static volatile float   batCalLastRaw = 0;               // raw average of the last attempt
static uint8_t batCalRunSrc = BATCAL_SRC_FULL;
static unsigned long batCalSince = 0;
static float batCalSum = 0;
static int   batCalN = 0;

static void batteryCalStore(float f, uint8_t src) {
  Preferences p;
  if (p.begin("hwcal", false)) { p.putFloat("bat_cal", f); p.putUChar("bat_src", src); p.end(); }
  batteryCalFactor = f;
  batteryCalSrc = src;
  batteryAvg = 0;                                        // restart the average at the new scale
}

static void batteryCalBegin(uint8_t src) {
  if (!BOARD.hasBattery) return;
  batteryCalLoad();
  if (src == BATCAL_SRC_AUTO && batteryCalSrc == BATCAL_SRC_METER) {
    addLogMessage("[Battery] Long charge done; calibration kept (multimeter)");
    return;
  }
  if (onUsb) { batCalState = TFT_BATCAL_USB; return; }
  batCalRunSrc = src;
  batCalState = TFT_BATCAL_RUNNING;
  batCalSince = millis(); batCalSum = 0; batCalN = 0;
  addLogMessage(src == BATCAL_SRC_AUTO ? "[Battery] Unplugged after a full charge: learning this unit's 100 % (3 min)"
                                       : "[Battery] Calibration started (battery full, on battery power)");
}

static void batteryCalibrationStep() {
  batteryCalLoad();
  uint8_t req = batCalRequest;
  if (req) {
    batCalRequest = 0;
    if (req == 2) {
      batteryCalStore(1.0f, BATCAL_SRC_NONE);
      batCalState = TFT_BATCAL_IDLE;
      addLogMessage("[Battery] Calibration reset to default");
    } else {
      batteryCalBegin(BATCAL_SRC_FULL);
    }
  }
  // "Battery is full" by hand: no network call is keyed up while the readings are taken (a minute),
  // else a busy talkgroup kept the transmitter on and the countdown never moved. The automatic one
  // after a charge never interrupts the radio: it waits for quiet and gives up after 10 minutes.
  dmrNetHold = batCalState == TFT_BATCAL_RUNNING && batCalRunSrc == BATCAL_SRC_FULL &&
               millis() - batCalSince >= BATCAL_SETTLE_MS;
  if (batCalState != TFT_BATCAL_RUNNING) return;
  if (onUsb) {
    batCalState = TFT_BATCAL_USB;
    addLogMessage("[Battery] Calibration stopped: USB power detected");
    return;
  }
  unsigned long t = millis() - batCalSince;
  if (t < BATCAL_SETTLE_MS) return;
  if (batCalN < BATCAL_SAMPLES) {                        // a minute of readings, calls on the air skipped
    if (!batteryTxBusy()) { batCalSum += batteryVoltsRaw(); batCalN++; }
    else if (t > BATCAL_SETTLE_MS + 600000UL) {           // 10 min without a quiet minute: give up
      batCalState = TFT_BATCAL_IDLE;
      dmrNetHold = false;
      addLogMessage("[Battery] Calibration stopped: the radio kept transmitting");
    }
    return;
  }
  dmrNetHold = false;
  float avg = batCalSum / batCalN;
  batCalLastRaw = avg;
  float f = batCalFromFull(avg), merged = 0;
  const char *how = batCalRunSrc == BATCAL_SRC_AUTO ? "learned" : "by hand";
  if (f > 0 && batCalMerge(batteryCalFactor, batteryCalSrc, f, batCalRunSrc, merged)) {
    batteryCalStore(merged, batCalRunSrc);
    batCalState = TFT_BATCAL_DONE;
    addLogMessage(String("[Battery] Calibrated (") + how + "): full read " + String(avg, 3) + " V, factor " +
                  String(merged, 4));
  } else {
    batCalState = TFT_BATCAL_REFUSED;
    addLogMessage(String("[Battery] Calibration refused (") + how + "): read " + String(avg, 3) +
                  " V at rest - battery not full?");
  }
}

void tftBatteryCalStart() { batCalRequest = 1; }
void tftBatteryCalReset() { batCalRequest = 2; }
int  tftBatteryCalState(float &factor, float &lastRaw, int &secondsLeft) {
  batteryCalLoad();
  factor = batteryCalFactor;
  lastRaw = batCalLastRaw;
  secondsLeft = 0;
  if (batCalState == TFT_BATCAL_RUNNING) {                // settle left + samples still to take (2 s each)
    long settle = (long)BATCAL_SETTLE_MS - (long)(millis() - batCalSince);
    secondsLeft = (settle > 0 ? (int)(settle / 1000) : 0) + (BATCAL_SAMPLES - batCalN) * 2 + 2;
    if (settle <= 0 && batteryTxBusy()) secondsLeft = -1;   // the readings wait for the transmitter
  }
  return batCalRequest == 1 ? TFT_BATCAL_RUNNING : batCalState;
}
const char *tftBatteryCalSource() { batteryCalLoad(); return batCalSrcName(batteryCalSrc); }
String tftBatteryCalString() {
  batteryCalLoad();
  return "factor " + String(batteryCalFactor, 4) + " (" + batCalSrcName(batteryCalSrc) + ")";
}
// Console: "full" = the same as the button; "default"; or the cell voltage from a multimeter
bool tftBatterySetCal(const String &val, String &err) {
  if (!BOARD.hasBattery) { err = "this board has no battery input"; return false; }
  batteryCalLoad();
  if (val == "default") { tftBatteryCalReset(); return true; }
  if (val == "full") {
    if (onUsb) { err = "batcal full: unplug USB first (on USB the reading is the charger, not the cell)"; return false; }
    tftBatteryCalStart();
    err = "measuring for ~3 min, keep USB out; 'get batcal' or the log shows the result";
    return true;
  }
  float meter = val.toFloat();
  if (onUsb) { err = "batcal: unplug USB first (on USB the reading is the charger, not the cell)"; return false; }
  float raw = batteryVoltsRaw();
  float f = batCalFromMeter(meter, raw);
  if (f <= 0) {
    err = meter < 3.0f || meter > 4.35f ? "batcal: the cell voltage from a multimeter (3.00-4.35), 'full' or 'default'"
                                        : "batcal: " + String(meter, 2) + " V vs " + String(raw, 2) + " V read, too far apart";
    return false;
  }
  batteryCalStore(f, BATCAL_SRC_METER);
  addLogMessage("[Battery] Calibrated (measured): " + String(meter, 3) + " V, factor " + String(f, 4));
  return true;
}

extern String mqttSensorTaskTopic;
// ---- Empty battery: deep sleep ------------------------------------------------------------------
// Screen off, modem held in reset (so it does not keep draining the cell), then deep sleep. Either
// button wakes it (the ESP32 restarts from the beginning); charging and pressing a button brings it back.
static void batteryShutdown(float v) {
  tftNotify(TFT_N("BATTERY"), TFT_N("Empty, shutting down"), TFT_N("Connect USB, press a button"), 5000);
  addLogMessage("[Battery] Empty (" + String(v, 2) + " V): shutting down. A button wakes it");
  publishMqtt(mqttSensorTaskTopic.c_str(), ("{\"event\":\"battery_shutdown\",\"volts\":" + String(v, 2) + "}").c_str());
  vTaskDelay(pdMS_TO_TICKS(5000));                       // the message stays readable, MQTT goes out
  setBacklight(0);
  if (BOARD.mmdvmResetPin >= 0) {
    pinMode(BOARD.mmdvmResetPin, OUTPUT); digitalWrite(BOARD.mmdvmResetPin, LOW);
    gpio_hold_en((gpio_num_t)BOARD.mmdvmResetPin);
  }
  if (BOARD.tftPowerPin >= 0) {
    pinMode(BOARD.tftPowerPin, OUTPUT); digitalWrite(BOARD.tftPowerPin, LOW);
    gpio_hold_en((gpio_num_t)BOARD.tftPowerPin);
  }
  gpio_deep_sleep_hold_en();
  uint64_t mask = 0;
  for (int pin : {(int)BOARD.buttonPin, (int)BOARD.button2Pin}) {
    if (pin < 0 || !rtc_gpio_is_valid_gpio((gpio_num_t)pin)) continue;
    rtc_gpio_pullup_en((gpio_num_t)pin);                 // an unwired button pin must not float low
    rtc_gpio_pulldown_dis((gpio_num_t)pin);
    mask |= 1ULL << pin;
  }
  if (mask) {
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);   // keeps the pull-ups on in sleep
    esp_sleep_enable_ext1_wakeup(mask, ESP_EXT1_WAKEUP_ANY_LOW);
  }
  esp_deep_sleep_start();
}

// The holds set above survive the wake-up: without this the screen stays dark and the modem in reset
// until the power is cut. First thing in setup(). Found by PD2EMC (upstream 30b1d80).
void tftReleaseSleepPins() {
  gpio_deep_sleep_hold_dis();
  for (int pin : {(int)BOARD.mmdvmResetPin, (int)BOARD.tftPowerPin, (int)BOARD.buttonPin, (int)BOARD.button2Pin}) {
    if (pin < 0) continue;
    gpio_hold_dis((gpio_num_t)pin);
    if (rtc_gpio_is_valid_gpio((gpio_num_t)pin)) rtc_gpio_deinit((gpio_num_t)pin);   // a normal pin again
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
  static unsigned long usbSinceMs = 0;
  if (onUsb && !usbSinceMs) usbSinceMs = millis();       // booted on USB: counts from boot
  if (onUsb != lastUsb) {
    lastUsb = onUsb;
    applyBacklight();
    // Unplugged after 3 h or more on USB: the charger has finished, the cell is full. The same
    // measurement as "Battery is full" runs by itself (it refines the factor, never over a multimeter one)
    if (!onUsb && usbSinceMs && millis() - usbSinceMs >= 3UL * 3600000UL) batteryCalBegin(BATCAL_SRC_AUTO);
    usbSinceMs = onUsb ? millis() : 0;
    unplugMs = millis(); unplugPct = smoothPct; batteryRemainingMin = -1;
    addLogMessage(onUsb ? "[Battery] USB connected" : "[Battery] On battery (" + String(pct) + " %)");
  }
  batteryCalibrationStep();
  // Runtime estimate: after 10 min and 2 % on battery, the drain so far tells the rest
  if (!onUsb && unplugMs) {
    batteryRemainingMin = batteryEstimateMin(smoothPct, unplugPct, (millis() - unplugMs) / 60000.0f);
  }
  if (!batteryPresent) return;                           // bare board on USB: nothing to warn about
  // Empty cell: shut down cleanly before the supply sags into resets (ce_logic.h batteryLowCount)
  static unsigned lowCount = 0;
  if (batteryLowCount(lowCount, batteryPresent, onUsb, v)) batteryShutdown(v);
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

bool tftBatteryPresent() { return batteryPresent; }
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
// The hardware reset blanks the panel memory: with the backlight on, that showed as a white flash
// (reported by a user: "the screen flashes white when I turn the knob"). The backlight stays off
// until the last frame is back on the panel; every caller turns it on again (applyBacklight).
static void panelRestart(const char *why) {
  if (!panel) return;
  setBacklight(0);
  panel->begin(GFX_SKIP_DATABUS_BEGIN);   // hardware reset + init sequence + current rotation
#if defined(BOARD_CE_MAX)
  touchBarDirty = true;                   // the reset blanked the bar too
#endif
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
#if defined(BOARD_CE_MAX)
  bus->writeCommand(CE_MAX_TFT_INVERT ? 0x21 : 0x20);   // ST7796S module: INVON only if the board says so
#else
  bus->writeCommand(0x21);                 // INVON: IPS panel
#endif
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
  if (fromInput) lastInputMs = millis() ?: 1UL;
  if (!screenAsleep) {
    // First input after boot: full restart (a panel that missed its init at power-on). After a pause the
    // soft refresh is enough and does not blank the screen: no reset in the middle of someone's turn.
    if (firstInput) { panelRestart("first input"); applyBacklight(); }
    else if (freshInput) panelRefresh();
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
enum InputEvent : uint8_t { EV_LEFT = 1, EV_RIGHT, EV_PUSH, EV_PUSH_LONG, EV_RIGHT_LONG,
                            EV_WAKE };   // CE Max: tap on the picture, only wakes the screen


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

static bool modeInput(uint8_t ev, bool back) {
  if (back) return true;
  modeBuild();
  if (ev == EV_RIGHT) modeSel = (modeSel + 1) % modeChoiceCount;
  else if (ev == EV_LEFT) modeSel = (modeSel + modeChoiceCount - 1) % modeChoiceCount;
  else if (ev == EV_PUSH && modeSel < modeChoiceCount) {
    uint8_t m = modeChoices[modeSel];
    if (m != mmdvmActiveMode) {
      mmdvmRequestMode(m, "knob menu");
      tftNotify(TR("MODE"), m == MMDVM_MODE_NONE ? TR("Off (no voice mode)") : mmdvmModeName(m), TR("switching..."), 2500);
    }
    return true;
  }
  return false;
}

// One click is one row, so every entry can be reached. In a long list (more than 200) five clicks the
// same way within 0.4 s jump ten rows at a time; the first slower click goes back to one row.
static int ysfMove(int sel, int count, int dir) {
  if (count <= 0) return 0;
  static uint32_t clickMs[4];                       // the four clicks before this one, oldest first
  static int lastDir = 0, run = 0;
  uint32_t now = millis();
  run = dir == lastDir ? min(run + 1, 5) : 1;
  bool fast = run >= 5 && now - clickMs[0] <= 400;
  memmove(clickMs, clickMs + 1, sizeof(clickMs) - sizeof(clickMs[0]));
  clickMs[3] = now;
  lastDir = dir;
  if (count > 200 && fast) return constrain(sel + dir * 10, 0, count - 1);
  return (sel + dir + count) % count;
}

// Knob on the YSF page. Returns true when it goes back to the menu.
static bool ysfInput(uint8_t ev, bool back) {
  const YsfDirData *d = ysfDirData();
  switch (ysfView) {
    case YV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) ysfChooseSel = (ysfChooseSel + 1) % YSF_CHOICES;
      else if (ev == EV_LEFT) ysfChooseSel = (ysfChooseSel + YSF_CHOICES - 1) % YSF_CHOICES;
      else if (ev == EV_PUSH) {
        ysfDirRequest();
        switch (ysfChooseSel) {
          case 0: ysfOpenList(1, ""); break;
          case 1: ysfView = YV_GROUPS; ysfGroupSel = 0; break;
          case 2: ysfOpenList(0, ""); break;
          case 3: ysfView = YV_TYPE; kbCharset = KBC_DIGITS; kbSel = 0; kbMode = 0; kbHide = false; ysfKbLen = 0; ysfKbText[0] = 0; break;
          case 4: ysfView = YV_FCS; fcsSel = 0; fcsDirRequest(); break;
          case 5:
            if (ysfSettings.reflId) {
              if (ysfOnFcs()) fcsToggleFavorite(ysfSettings.reflId);
              else ysfToggleFavorite(ysfSettings.reflId);
            }
            break;
          default:
            if (ysfSettings.reflName[0]) {
              ysfRequestUnlink();
              tftNotify("YSF", TR("Unlink"), "", 2000);
              subPage = SUB_NONE; menuMode = false;
            }
            break;
        }
      }
      return false;
    case YV_GROUPS:
      if (back) { ysfView = YV_CHOOSER; return false; }
      if (!d) { if (ev == EV_PUSH && ysfDirState() == YSD_FAILED) ysfDirRequest(); return false; }
      if (ev == EV_RIGHT) ysfGroupSel = ysfMove(ysfGroupSel, d->groupCount, 1);
      else if (ev == EV_LEFT) ysfGroupSel = ysfMove(ysfGroupSel, d->groupCount, -1);
      else if (ev == EV_PUSH && ysfGroupSel < d->groupCount) ysfOpenList(2, d->groups[ysfGroupSel].cc);
      return false;
    case YV_LIST:
      if (back) { ysfView = ysfListKind == 2 ? YV_GROUPS : YV_CHOOSER; return false; }
      if (!d) { if (ev == EV_PUSH && ysfDirState() == YSD_FAILED) ysfDirRequest(); return false; }
      if (d != ysfListFor) ysfBuildList();
      if (ev == EV_RIGHT) ysfListSel = ysfMove(ysfListSel, ysfListCount, 1);
      else if (ev == EV_LEFT) ysfListSel = ysfMove(ysfListSel, ysfListCount, -1);
      else if (ev == EV_PUSH && ysfItem(ysfListSel)) ysfLinkFromScreen(ysfItem(ysfListSel));
      return false;
    case YV_TYPE:
      if (back) { ysfView = YV_CHOOSER; return false; }
      if (kbInput(ev, ysfKbText, ysfKbLen, 5) && ysfKbLen) {
        const YsfReflector *r = ysfDirFind(atol(ysfKbText));
        if (r) ysfLinkFromScreen(r);
        else tftNotify("YSF", TR("Not in the reflector list"), ysfKbText, 2000);
      }
      return false;
    case YV_FCS: {
      if (back) { ysfView = YV_CHOOSER; return false; }
      int n = 2 + fcsServerCount();
      if (ev == EV_RIGHT) fcsSel = (fcsSel + 1) % n;
      else if (ev == EV_LEFT) fcsSel = (fcsSel + n - 1) % n;
      else if (ev == EV_PUSH) {
        if (fcsSel == 1) {
          ysfView = YV_FCS_TYPE; kbCharset = KBC_DIGITS; kbSel = 0; kbMode = 0; kbHide = false; ysfKbLen = 0; ysfKbText[0] = 0;
        } else {
          fcsRoomsServer = fcsSel == 0 ? -1 : (int8_t)(fcsSel - 2);
          fcsRoomSel = 0;
          int rn = fcsRoomCount();
          for (int i = 0; i < rn; i++) if (ysfOnFcs() && fcsRoomAt(i) == ysfSettings.reflId) fcsRoomSel = i;
          ysfView = YV_FCS_ROOMS;
        }
      }
      return false;
    }
    case YV_FCS_ROOMS: {
      if (back) { ysfView = YV_FCS; return false; }
      int n = fcsRoomCount();
      if (ev == EV_RIGHT) fcsRoomSel = ysfMove(fcsRoomSel, n, 1);
      else if (ev == EV_LEFT) fcsRoomSel = ysfMove(fcsRoomSel, n, -1);
      else if (ev == EV_PUSH && fcsRoomSel < n) fcsLinkFromScreen(fcsRoomAt(fcsRoomSel));
      return false;
    }
    case YV_FCS_TYPE:
      if (back) { ysfView = YV_FCS; return false; }
      if (kbInput(ev, ysfKbText, ysfKbLen, 5) && ysfKbLen) {
        uint32_t room;
        if (fcsParseRoom(ysfKbText, room)) fcsLinkFromScreen(room);
        else tftNotify("FCS", TR("Not a room number"), ysfKbText, 2000);
      }
      return false;
  }
  return false;
}

// Knob on the D-Star page. Returns true when it goes back to the menu.
static bool dstarInput(uint8_t ev, bool back) {
  switch (dsView) {
    case DV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) dsChooseSel = (dsChooseSel + 1) % DS_CHOICES;
      else if (ev == EV_LEFT) dsChooseSel = (dsChooseSel + DS_CHOICES - 1) % DS_CHOICES;
      else if (ev == EV_PUSH) {
        dstarDirRequest();
        switch (dsChooseSel) {
          case 0: dsOpenList(0); break;
          case 1: dsOpenList(1); break;
          case 2: dsOpenList(2); break;
          case 3: dsView = DV_TYPE; kbCharset = KBC_DIGITS; kbSel = 0; kbMode = 0; kbHide = false; dsKbLen = 0; dsKbText[0] = 0; break;
          case 4: if (dstarSettings.reflName[0]) dstarToggleFavorite(dstarSettings.reflName, dstarSettings.reflModule); break;
          default:
            if (dstarSettings.reflName[0]) {
              dstarRequestUnlink();
              tftNotify("D-STAR", TR("Unlink"), "", 2000);
              subPage = SUB_NONE; menuMode = false;
            }
            break;
        }
      }
      return false;
    case DV_LIST: {
      if (back) { dsView = DV_CHOOSER; return false; }
      if (dsListKind && !dstarDirData()) { if (ev == EV_PUSH && dstarDirState() == DSD_FAILED) dstarDirRequest(); return false; }
      int first, count;
      dsListRange(first, count);
      if (ev == EV_RIGHT) dsListSel = ysfMove(dsListSel, count, 1);
      else if (ev == EV_LEFT) dsListSel = ysfMove(dsListSel, count, -1);
      else if (ev == EV_PUSH && dsListSel < count) {
        if (dsListKind == 0) {
          char n[7];
          memcpy(n, dstarFavorites[dsListSel], 6);
          n[6] = 0;
          dsLinkNow(n, dstarFavorites[dsListSel][6]);
        } else {
          dsOpenModule(dstarDirData()->entries[first + dsListSel].name);
        }
      }
      return false;
    }
    case DV_TYPE:
      if (back) { dsView = DV_CHOOSER; return false; }
      if (kbInput(ev, dsKbText, dsKbLen, 3) && dsKbLen) {
        char n[7];
        if (dstarNormaliseReflector((String("XLX") + dsKbText).c_str(), n)) dsOpenModule(n);
      }
      return false;
    case DV_MODULE:
      if (back) { dsView = DV_CHOOSER; return false; }
      if (ev == EV_RIGHT) dsPickModule = dsPickModule >= 'Z' ? 'A' : dsPickModule + 1;
      else if (ev == EV_LEFT) dsPickModule = dsPickModule <= 'A' ? 'Z' : dsPickModule - 1;
      else if (ev == EV_PUSH) dsLinkNow(dsPickName, dsPickModule);
      return false;
  }
  return false;
}

// Knob on the M17 page. Returns true when it goes back to the menu.
#ifdef CE_HAS_M17
static bool m17Input(uint8_t ev, bool back) {
  switch (m17View) {
    case MV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) m17ChooseSel = (m17ChooseSel + 1) % M17_CHOICES;
      else if (ev == EV_LEFT) m17ChooseSel = (m17ChooseSel + M17_CHOICES - 1) % M17_CHOICES;
      else if (ev == EV_PUSH) {
        if (m17ChooseSel == 0) { m17DirRequest(); m17OpenList(); }
        else if (m17ChooseSel == 1) {
          if (m17RequestParrot()) {
            tftNotify("M17", TR("Parrot test"), TR("listen for the echo"), 2500);
            subPage = SUB_NONE; menuMode = false;
          }
        } else if (m17Settings.reflName[0]) {
          m17RequestUnlink();
          tftNotify("M17", TR("Unlink"), "", 2000);
          subPage = SUB_NONE; menuMode = false;
        }
      }
      return false;
    case MV_LIST: {
      if (back) { m17View = MV_CHOOSER; return false; }
      const M17DirData *d = m17DirData();
      if (!d) { if (ev == EV_PUSH && m17DirState() == M7D_FAILED) m17DirRequest(); return false; }
      if (ev == EV_RIGHT) m17ListSel = ysfMove(m17ListSel, d->count, 1);
      else if (ev == EV_LEFT) m17ListSel = ysfMove(m17ListSel, d->count, -1);
      else if (ev == EV_PUSH && m17ListSel < d->count) {
        strlcpy(m17PickName, d->entries[m17ListSel].name, sizeof(m17PickName));
        m17PickModule = m17Settings.reflModule >= 'A' && m17Settings.reflModule <= 'Z' ? m17Settings.reflModule : 'A';
        m17View = MV_MODULE;
      }
      return false;
    }
    case MV_MODULE:
      if (back) { m17View = MV_LIST; return false; }
      if (ev == EV_RIGHT) m17PickModule = m17PickModule >= 'Z' ? 'A' : m17PickModule + 1;
      else if (ev == EV_LEFT) m17PickModule = m17PickModule <= 'A' ? 'Z' : m17PickModule - 1;
      else if (ev == EV_PUSH && m17RequestLink(m17PickName, m17PickModule)) {
        addLogMessage(String("[TFT Task] M17 link ") + m17PickName + " " + m17PickModule + " from the knob menu");
        String line = String(m17PickName) + " " + m17PickModule;
        tftNotify("M17", line.c_str(), TR("linking..."), 2500);
        subPage = SUB_NONE; menuMode = false;
      }
      return false;
  }
  return false;
}
#else
static bool m17Input(uint8_t, bool back) { return back; }
#endif

// Knob on the P25 / NXDN page. Returns true when it goes back to the menu.
static bool tgrInput(uint8_t ev, bool back) {
  TgReflLink *l = tgrLink();
  if (!l) return true;                         // the mode changed meanwhile
  RefDirKind k = tgrKind();
  switch (tgrView) {
    case TRV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) tgrChooseSel = (tgrChooseSel + 1) % TGR_CHOICES;
      else if (ev == EV_LEFT) tgrChooseSel = (tgrChooseSel + TGR_CHOICES - 1) % TGR_CHOICES;
      else if (ev == EV_PUSH) {
        refDirRequest(k);
        switch (tgrChooseSel) {
          case 0:
          case 1:
            tgrFavList = tgrChooseSel == 0;
            tgrListSel = 0;
            for (int i = 0; i < tgrListCount(); i++) if (tgrListTg(i) == l->s.reflId) tgrListSel = i;
            tgrView = TRV_LIST;
            break;
          case 2: tgrView = TRV_TYPE; kbCharset = KBC_DIGITS; kbSel = 0; kbMode = 0; kbHide = false; tgrKbLen = 0; tgrKbText[0] = 0; break;
          case 3: if (l->s.reflId) l->toggleFavorite(l->s.reflId); break;
          default:
            if (l->s.reflId) {
              l->requestUnlink();
              tftNotify(mmdvmModeName(mmdvmActiveMode), TR("Unlink"), "", 2000);
              subPage = SUB_NONE; menuMode = false;
            }
            break;
        }
      }
      return false;
    case TRV_LIST: {
      if (back) { tgrView = TRV_CHOOSER; return false; }
      if (!tgrFavList && !refDirData(k)) { if (ev == EV_PUSH && refDirState(k) == RFD_FAILED) refDirRequest(k); return false; }
      int n = tgrListCount();
      if (ev == EV_RIGHT) tgrListSel = ysfMove(tgrListSel, n, 1);
      else if (ev == EV_LEFT) tgrListSel = ysfMove(tgrListSel, n, -1);
      else if (ev == EV_PUSH && tgrListTg(tgrListSel)) tgrLinkFromScreen(tgrListTg(tgrListSel));
      return false;
    }
    case TRV_TYPE:
      if (back) { tgrView = TRV_CHOOSER; return false; }
      if (kbInput(ev, tgrKbText, tgrKbLen, 5) && tgrKbLen) tgrLinkFromScreen(atol(tgrKbText));
      return false;
  }
  return false;
}

static bool x2dInput(uint8_t ev, bool back) {
  if (x2dView == X2V_TYPE) {
    if (back) { x2dView = X2V_LIST; return false; }
    if (kbInput(ev, x2dKbText, x2dKbLen, 8) && x2dKbLen) x2dSetFromScreen(atol(x2dKbText));
    return false;
  }
  if (back) return true;
  int n = 1 + dmrFavoriteCount;
  if (ev == EV_RIGHT) x2dSel = (x2dSel + 1) % n;
  else if (ev == EV_LEFT) x2dSel = (x2dSel + n - 1) % n;
  else if (ev == EV_PUSH) {
    if (x2dSel == 0) { x2dView = X2V_TYPE; kbCharset = KBC_DIGITS; kbSel = 0; kbMode = 0; kbHide = false; x2dKbLen = 0; x2dKbText[0] = 0; }
    else x2dSetFromScreen(dmrFavorites[x2dSel - 1].tg);
  }
  return false;
}

// Knob on the Talkgroups page. Returns true when it goes back to the menu.
static bool tgInput(uint8_t ev, bool back) {
  if (tgView == TV_CHOOSER && dmrXlxActive()) {        // XLX: reflectors, a typed number, module, unlink
    if (back) return true;
    if (ev == EV_RIGHT) tgChooseSel = (tgChooseSel + 1) % 4;
    else if (ev == EV_LEFT) tgChooseSel = (tgChooseSel + 3) % 4;
    else if (ev == EV_PUSH) {
      xlxDirRequest();
      if (tgChooseSel == 0) {
        tgView = TV_XLX_LIST;
        int i = xlxDirIndex(dmrXlx.num);
        xlxListSel = i >= 0 ? i : 0;
      } else if (tgChooseSel == 1) {
        tgOpenKeys(TV_XLX_TYPE, KBC_CALL);
      } else if (tgChooseSel == 2) {
        xlxOpenModule(dmrXlx.num);
      } else {
        dmrUnlinkRequested = true;                     // private call 4000: the module is unlinked
        tgCloseAll();
      }
    }
    return false;
  }
  switch (tgView) {
    case TV_XLX_LIST: {
      if (back) { tgView = TV_CHOOSER; return false; }
      const XlxDirData *d = xlxDirData();
      if (!d) { if (ev == EV_PUSH && xlxDirState() == XLD_FAILED) xlxDirRequest(); return false; }
      if (ev == EV_RIGHT) xlxListSel = tgMove(xlxListSel, d->count, 1);
      else if (ev == EV_LEFT) xlxListSel = tgMove(xlxListSel, d->count, -1);
      else if (ev == EV_PUSH && xlxListSel < d->count) xlxOpenModule(d->entries[xlxListSel].num);
      return false;
    }
    case TV_XLX_TYPE:
      if (back) { tgView = TV_CHOOSER; return false; }
      if (kbInput(ev, tgKbText, tgKbLen, 3) && tgKbLen) {
        char n[4];
        if (!xlxNormaliseNumber(tgKbText, n) || (xlxDirState() == XLD_READY && !xlxDirFind(n)))
          tftNotify("XLX", TFT_N("Not in the XLX list"), tgKbText, 2000);
        else xlxOpenModule(n);
      }
      return false;
    case TV_XLX_MODULE:
      if (back) { tgView = TV_CHOOSER; return false; }
      if (ev == EV_RIGHT) xlxPickModule = xlxPickModule >= 'Z' ? 'A' : xlxPickModule + 1;
      else if (ev == EV_LEFT) xlxPickModule = xlxPickModule <= 'A' ? 'Z' : xlxPickModule - 1;
      else if (ev == EV_PUSH) {
        if (dmrXlxLink(xlxPickNum, xlxPickModule, "knob menu")) {
          String line = String("XLX") + xlxPickNum + " " + xlxPickModule;
          tftNotify("XLX", line.c_str(), TR("linking..."), 2500);
          tgCloseAll();
        } else {
          tftNotify("XLX", TFT_N("Not in the XLX list"), xlxPickNum, 2000);
        }
      }
      return false;
    case TV_CHOOSER:
      if (back) return true;
      if (ev == EV_RIGHT) tgChooseSel = (tgChooseSel + 1) % tgChooseCount();
      else if (ev == EV_LEFT) tgChooseSel = (tgChooseSel + tgChooseCount() - 1) % tgChooseCount();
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
        } else if (tgChooseSel == 4) {               // static talkgroups (BM / TGIF): read the list now
          tgView = TV_BM_LIST; bmSel = 0;
          if (bmApiNet() == BMNET_BM) tgDirRequest();   // names (cached in LittleFS)
          bmApiRequest(BMOP_LIST);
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
    case TV_BM_LIST: {
      if (back) { tgView = TV_CHOOSER; return false; }
      const BmApiState *s = bmState();
      if (!s || s->busy) return false;
      if (!s->fetched) { if (ev == EV_PUSH) bmApiRequest(BMOP_LIST); return false; }   // try again
      uint32_t cand = bmAddCandidate(s);
      int extra = cand ? 1 : 0, rows = s->staticCount + extra;
      if (ev == EV_RIGHT) bmSel = tgMove(bmSel, rows, 1);
      else if (ev == EV_LEFT) bmSel = tgMove(bmSel, rows, -1);
      else if (ev == EV_PUSH && bmSel < rows) {
        if (bmSel < extra) {
          extern uint32_t dmrRxFreq, dmrTxFreq;
          // Simplex hotspot on BrandMeister: statics only work on slot 0 (see mode_dmr_bm.h)
          bmApiRequest(BMOP_ADD, cand, bmApiNet() == BMNET_BM && dmrRxFreq == dmrTxFreq ? 0 : 2);
          addLogMessage("[TFT Task] Make TG " + String(cand) + " static (" + bmShortNet() + ")");
        } else {
          bmPick = s->statics[bmSel - extra];
          tgView = TV_BM_CONFIRM;
        }
      }
      return false;
    }
    case TV_BM_CONFIRM:
      if (back) { tgView = TV_BM_LIST; return false; }
      if (ev == EV_PUSH) {
        bmApiRequest(BMOP_DEL, bmPick.tg, bmPick.slot);
        addLogMessage("[TFT Task] Remove static TG " + String(bmPick.tg) + " TS" + String(bmPick.slot) + " (" + bmShortNet() + ")");
        tgView = TV_BM_LIST;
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

// Knob on the profiles page. Returns true when the page closes (hold).
static bool updateInput(uint8_t ev, bool back) {
  if (back) return true;
  CeUpdateState st = ceUpdateState();
  if (st == CEU_DOWNLOADING || st == CEU_RESTARTING) return false;
  int rows = updRowCount();
  if (ev == EV_RIGHT) { updSel = min(updSel + 1, rows - 1); updateArmed = false; }
  else if (ev == EV_LEFT) { updSel = max(updSel - 1, 0); updateArmed = false; }
  else if (ev == EV_PUSH && updSel == 0) {
    ceUpdateSetChannel(ceUpdateChannel() == CE_CH_BETA ? CE_CH_STABLE : CE_CH_BETA);
    updateArmed = false;
    if (!ceReleaseCount()) ceUpdateRequestCheck();
  } else if (ev == EV_PUSH && updSel < UPD_FIXED) {
    ceUpdateSetEdition(ceUpdateEdition() == CE_ED_BM ? CE_ED_COMMUNITY : CE_ED_BM);
    updateArmed = false;
  } else if (ev == EV_PUSH) {
    CeRelease r;
    if (!ceReleaseGet(updSel - UPD_FIXED, r)) {
      if (st == CEU_CHECK_FAILED) ceUpdateRequestInstall();   // restarts and checks with free RAM
      return false;
    }
    if (updIsCurrent(r)) return false;
    if (!updateArmed) updateArmed = true;
    else { updateArmed = false; ceUpdateRequestInstallTag(r.tag); }
  }
  return false;
}

static bool profilesInput(uint8_t ev, bool back) {
  if (back) return true;
  if (ev == EV_RIGHT) profSel = min(profSel + 1, profCount);
  else if (ev == EV_LEFT) profSel = max(profSel - 1, 0);
  else if (ev == EV_PUSH && profSel == profCount) {    // save the current settings as a new profile
    if (!profFree) {
      tftNotify(TFT_N("PROFILES"), TFT_N("All 5 profiles in use"), TFT_N("Delete one on the web page"), 3000);
      return false;
    }
    int n = profFree;
    bool ok = profileSaveCurrent(n, "");
    addLogMessage("[TFT Task] Current settings saved as profile " + String(n) + " from the knob menu");
    tftNotify(TFT_N("PROFILES"), ok ? TFT_N("Saved as a new profile") : TFT_N("Could not save"), "", 2500);
    profRefresh();
    for (int i = 0; i < profCount; i++) if (profNum[i] == n) profSel = i;
  } else if (ev == EV_PUSH) {                           // load: settings, save, reconnect
    int n = profNum[profSel];
    String what = String(n) + " " + profList[profSel].name;
    drawMessageScreen(TR("PROFILE"), TR("Loading..."), what.c_str());   // at once: this task draws
    addLogMessage("[TFT Task] Load profile " + String(n) + " from the knob menu");
    ProfileResult r = profileLoad(n);                   // shows "Reconnecting..." / "Restarting..."
    if (r == PROF_RESTART) profileRestartSoon(2500);
    else if (r != PROF_OK) tftNotify(TFT_N("PROFILES"), TFT_N("Profile not loaded"), "", 3000);
    tgCloseAll();                                       // back to the main screen
  }
  return false;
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
      } else if (ev == EV_PUSH) {                     // options: connect, forget, back
        slotMenuSlot = slots[wifiSel]; slotMenuSel = 0; slotForgetArmed = false;
        wifiView = WV_SLOT;
      }
      return false;
    }
    case WV_SLOT: {
      if (back || slotMenuSlot < 0) { wifiView = WV_SAVED; return false; }
      if (ev == EV_RIGHT) { slotMenuSel = min(slotMenuSel + 1, 2); slotForgetArmed = false; }
      else if (ev == EV_LEFT) { slotMenuSel = max(slotMenuSel - 1, 0); slotForgetArmed = false; }
      else if (ev == EV_PUSH && slotMenuSel == 0) {
        wifiView = WV_SAVED;
        if (wifiConnecting < 0) wifiConnectSlot(slotMenuSlot);
      } else if (ev == EV_PUSH && slotMenuSel == 1 && !slotForgetArmed) {
        slotForgetArmed = true;                         // a password is gone for good: ask once more
      } else if (ev == EV_PUSH && slotMenuSel == 1) {
        String name = wifiSlotSsid[slotMenuSlot];
        if (wifiConnecting == slotMenuSlot) wifiConnecting = -1;
        wifiForgetSlot(slotMenuSlot);
        slotMenuSlot = -1; wifiSel = 0; wifiView = WV_SAVED;
        tftNotify(TFT_N("WI-FI"), TFT_N("Network forgotten"), tftPrivacy ? "Cafe guest" : name.c_str(), 2500);
      } else if (ev == EV_PUSH) {
        wifiView = WV_SAVED;
      }
      return false;
    }
    case WV_SCAN: {
      if (back) { wifiView = WV_SAVED; return false; }
      if (wifiScanning || scanCount < 0) return false;
      if (ev == EV_PUSH && millis() - scanShownMs < 600) return false;   // press that ended the scan wait
      if (ev != EV_PUSH) scanOpenArmed = -1;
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
        } else if (w.open && scanOpenArmed != scanSel) {
          scanOpenArmed = scanSel;                       // no password: one push could join it by mistake
        } else if (w.open) {
          scanOpenArmed = -1;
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

#if defined(BOARD_CE_MAX)
// ---- CE Max: 4" ST7796S 480x320 with touch --------------------------------------------------
// The UI keeps its 320x170 canvas. At flush time it is scaled 1.5x (nearest neighbour: source
// pixels 0,1 -> screen pixels 0,0,1, the same for rows) into the top 480x255 of the panel, a few
// rows at a time through a small buffer, so no 480x320 frame is needed. The web screenshot and
// /api/tft-framebuffer still get the 320x170 canvas. The bottom 480x65 strip is a touch bar that
// works like the knob: <  OK  >  MENU.
static const int SCALED_W = 480, SCALED_H = 255;      // 320x170 x 1.5
static const int BAR_Y = SCALED_H, BAR_H = 320 - SCALED_H;
static const int BAR_BUTTONS = 4, BAR_BW = 480 / BAR_BUTTONS;
static const int SCALE_PAIRS = 5;                      // source row pairs per transfer (5 pairs = 15 screen rows)

class ScaledCanvas : public TftCanvas {
 public:
  using TftCanvas::TftCanvas;
  void flush(bool force_flush = false) override {
    uint16_t *fb = getFramebuffer();
    if (!_output || !fb) return;
    if (!rows) {
      size_t sz = (size_t)SCALED_W * 3 * SCALE_PAIRS * 2;
      rows = (uint16_t *)heap_caps_malloc(sz, MALLOC_CAP_SPIRAM);
      if (!rows) rows = (uint16_t *)heap_caps_malloc(sz, MALLOC_CAP_8BIT);
      if (!rows) { Arduino_Canvas::flush(force_flush); return; }   // no memory: unscaled, top left
    }
    const int w = WIDTH, h = HEIGHT;                   // 320x170
    for (int sy = 0; sy < h; sy += 2 * SCALE_PAIRS) {
      int n = 0;                                       // screen rows in the buffer
      for (int p = 0; p < SCALE_PAIRS && sy + 2 * p < h; p++) {
        const uint16_t *a = fb + (size_t)(sy + 2 * p) * w;
        const uint16_t *b = sy + 2 * p + 1 < h ? a + w : a;
        uint16_t *d = rows + (size_t)n * SCALED_W;
        scaleRow(a, d, w);
        memcpy(d + SCALED_W, d, SCALED_W * 2);         // first source row twice
        scaleRow(b, d + 2 * SCALED_W, w);
        n += 3;
      }
      _output->draw16bitRGBBitmap(0, sy / 2 * 3, rows, SCALED_W, n);
    }
  }
 private:
  uint16_t *rows = nullptr;
  static void scaleRow(const uint16_t *s, uint16_t *d, int w) {
    for (int x = 0; x < w; x += 2) {
      uint16_t p = s[x], q = s[x + 1];
      *d++ = p; *d++ = p; *d++ = q;
    }
  }
};

static TftCanvas *barCanvas = nullptr;   // 480x65 strip in PSRAM (same text engine as the screen)
static int barPressed = -1;              // button shown pressed, -1 = none
static bool barBackLabel = false;        // last button reads "Back" (menu open) instead of "MENU"

static void drawTouchBar() {
  if (!panel) return;
  touchBarDirty = false;
  if (!barCanvas) {
    barCanvas = new TftCanvas(480, BAR_H, panel, 0, BAR_Y);
    if (!barCanvas->begin(GFX_SKIP_OUTPUT_BEGIN)) { delete barCanvas; barCanvas = nullptr; }
  }
  Arduino_GFX *b = barCanvas ? (Arduino_GFX *)barCanvas : panel;
  int y0 = barCanvas ? 0 : BAR_Y;
  b->fillRect(0, y0, 480, BAR_H, C_BG);
  b->drawFastHLine(0, y0, 480, C_DIM);
  const char *labels[BAR_BUTTONS] = {"<", "OK", ">", barBackLabel ? TR("Back") : TR("MENU")};
  for (int i = 0; i < BAR_BUTTONS; i++) {
    int x = i * BAR_BW + 4, y = y0 + 5, w = BAR_BW - 8, h = BAR_H - 9;
    bool on = i == barPressed;
    b->fillRoundRect(x, y, w, h, 8, on ? C_GREEN : C_BAR);
    b->drawRoundRect(x, y, w, h, 8, on ? C_GREEN : C_MUTED);
    uint8_t size = tftCols(labels[i]) * 18 > w - 8 ? 2 : 3;
    b->setTextSize(size);
    b->setTextColor(on ? C_BG : RGB565_WHITE);
    b->setCursor(x + (w - (int)tftCols(labels[i]) * 6 * size) / 2, y + (h - 8 * size) / 2);
    b->print(labels[i]);
  }
  if (barCanvas) barCanvas->flush();
}

// Touch -> the same events as the knob. Arrows act on press and repeat while held; OK acts on
// release (held 0.8 s = hold, like the knob); MENU opens the menu, and inside a menu it goes back.
// A tap on the picture only wakes the screen: it could otherwise pick a menu item by accident.
static void touchService() {
  static bool wasDown = false;
  static int held = -1;                  // button under the finger (BAR_BUTTONS = the picture)
  static unsigned long downMs = 0, repeatMs = 0;
  static bool longSent = false;
  int16_t x, y;
  bool down = touchPoll(x, y);
  extern bool tftFlip;
  if (tftFlip) { x = 479 - x; y = 319 - y; }           // panel turned 180 degrees: so is the touch layer
  bool backLabel = menuMode || subPage;
  if (backLabel != barBackLabel) { barBackLabel = backLabel; touchBarDirty = true; }
  if (touchMonitorActive()) { wasDown = false; held = -1; if (barPressed >= 0) { barPressed = -1; touchBarDirty = true; } }
  else {
    auto send = [](uint8_t ev) { if (inputQueue) xQueueSend(inputQueue, &ev, 0); };
    unsigned long now = millis();
    if (down && !wasDown) {                            // finger down
      held = y >= BAR_Y ? constrain(x / BAR_BW, 0, BAR_BUTTONS - 1) : BAR_BUTTONS;
      downMs = repeatMs = now;
      longSent = false;
      if (held == BAR_BUTTONS) send(EV_WAKE);
      else {
        barPressed = held; touchBarDirty = true;
        if (held == 0) send(EV_LEFT);
        else if (held == 2) send(EV_RIGHT);
      }
    } else if (down && held >= 0 && held < BAR_BUTTONS) {   // held
      if ((held == 0 || held == 2) && now - downMs > 500 && now - repeatMs > 180) {
        repeatMs = now;
        send(held == 0 ? EV_LEFT : EV_RIGHT);
      } else if (held == 1 && !longSent && now - downMs > 800) {
        longSent = true;
        send(EV_PUSH_LONG);
      }
    } else if (!down && wasDown) {                     // released
      if (held == 1 && !longSent) send(EV_PUSH);
      else if (held == 3) send(backLabel ? EV_PUSH_LONG : EV_PUSH);
      if (barPressed >= 0) { barPressed = -1; touchBarDirty = true; }
      held = -1;
    }
    wasDown = down;
  }
  if (touchBarDirty) drawTouchBar();
}
#endif // BOARD_CE_MAX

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

  if (BOARD.display == BoardDisplay::TftSt7789Spi || BOARD.display == BoardDisplay::TftSt7796Spi) {
    // CE Lite / CE Max: SPI module (write only, no MISO), on its own SPI host
    bus = new Arduino_ESP32SPI(BOARD.tftDcPin, BOARD.tftCsPin, BOARD.tftSclkPin, BOARD.tftMosiPin,
                               GFX_NOT_DEFINED, FSPI, false);
  } else {
    const int *d = BOARD.tftDataPins;
    bus = new Arduino_ESP32LCD8(BOARD.tftDcPin, BOARD.tftCsPin, BOARD.tftWrPin, BOARD.tftRdPin,
                                d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
  }
  extern bool tftFlip;                          // setting: panel mounted the other way (commercial board)
  appliedFlip = tftFlip;
#if defined(BOARD_CE_MAX)
  // ST7796S with the library's own init sequence (BGR colour order in every rotation)
  panel = new Arduino_ST7796(bus, BOARD.tftRstPin, (BOARD.tftRotation + (tftFlip ? 2 : 0)) % 4, CE_MAX_TFT_INVERT,
                             BOARD.tftWidth, BOARD.tftHeight);
#else
  panel = new Arduino_ST7789(bus, BOARD.tftRstPin, (BOARD.tftRotation + (tftFlip ? 2 : 0)) % 4, true /* IPS */,
                             BOARD.tftWidth, BOARD.tftHeight,
                             BOARD.tftColOffset, 0, BOARD.tftColOffset, 0,
                             TDISPLAY_S3_INIT, sizeof(TDISPLAY_S3_INIT));
#endif
  if (!panel->begin()) {
    addLogMessage("[TFT Task] Display init FAILED");
    vTaskDelete(nullptr);
    return;
  }
#if defined(BOARD_CE_MAX)
  panel->fillScreen(RGB565_BLACK);                    // the bar area is not covered by the scaled canvas
  canvas = new ScaledCanvas(320, 170, panel);   // same UI size as the 1.9" boards, scaled at flush
#else
  canvas = new TftCanvas(panel->width(), panel->height(), panel);
#endif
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
#if defined(BOARD_CE_MAX)
  if (!touchBegin()) addLogMessage("[TFT Task] No touch pins in the board profile");
  touchBarDirty = true;
#endif

  unsigned long lastDraw = 0;
  unsigned long lastActivity = 0;
  unsigned long lastButtonMs = 0;               // 0 = no button pressed yet (automatic mode)
  const unsigned long MANUAL_HOLD_MS = 15000;   // manual mode lasts 15 s after the last button press
  const unsigned long HOSE_HOLD_MS = 600000;    // BM live page: 10 minutes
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
#if defined(BOARD_CE_MAX)
      touchBarDirty = true;                           // the bar moves with the picture
#endif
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
#if defined(BOARD_CE_MAX)
    touchService();                                   // touch bar: same events as the knob
#endif

    uint8_t ev;
    while (inputQueue && xQueueReceive(inputQueue, &ev, 0) == pdTRUE) {
      if (wakeScreen(true)) { lastDraw = 0; continue; }   // asleep: the first input only wakes the screen
      if (BRIGHTNESS_STEPS[brightnessStep] == 0 && ev != EV_RIGHT_LONG) {   // screen off: any input turns it on
        brightnessStep = lastOnStep;
        applyBacklight();
        lastButtonMs = millis(); lastDraw = 0;
        continue;
      }
#if defined(BOARD_CE_MAX)
      if (ev == EV_WAKE) continue;                      // tap on the picture: woke / kept awake, nothing else
#endif
      if (subPage) {                                    // a screen opened from the menu
        menuMs = millis();
        bool back = ev == EV_PUSH_LONG || ev == EV_RIGHT_LONG;
        if (subPage == SUB_WIFI) {
          back = wifiInput(ev, back);
        } else if (subPage == SUB_TG) {
          back = tgInput(ev, back);
        } else if (subPage == SUB_PROFILES) {
          back = profilesInput(ev, back);
        } else if (subPage == SUB_CALIB) {
          if (ev == EV_RIGHT || ev == EV_LEFT) calibTurn(ev == EV_RIGHT ? 1 : -1);
          else if (ev == EV_PUSH || back) { calibClose(ev == EV_PUSH); back = true; }
        } else if (subPage == SUB_MODE) {
          back = modeInput(ev, back);
        } else if (subPage == SUB_YSF) {
          back = ysfInput(ev, back);
        } else if (subPage == SUB_DSTAR) {
          back = dstarInput(ev, back);
        } else if (subPage == SUB_M17) {
          back = m17Input(ev, back);
        } else if (subPage == SUB_TGREFL) {
          back = tgrInput(ev, back);
        } else if (subPage == SUB_X2D) {
          back = x2dInput(ev, back);
        } else if (subPage == SUB_UPDATE) {
          back = updateInput(ev, back);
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
            case MI_MODE:                                   // active voice mode, switched without a reboot
              menuMode = false; subPage = SUB_MODE; modeSel = 0;
              modeBuild();
              for (int i = 0; i < modeChoiceCount; i++) if (modeChoices[i] == mmdvmActiveMode) modeSel = i;
              break;
            case MI_DSTAR:                                  // D-Star: favourites, XLX/DCS, XRF, number, module
              menuMode = false; subPage = SUB_DSTAR; dsView = DV_CHOOSER; dsChooseSel = 0;
              dstarDirRequest();
              break;
            case MI_M17:                                    // M17: reflector list + module, parrot, unlink
              menuMode = false; subPage = SUB_M17; m17View = MV_CHOOSER; m17ChooseSel = 0;
#ifdef CE_HAS_M17
              m17DirRequest();
#endif
              break;
            case MI_X2D:                                    // C4FM > DMR: talkgroup number or a favourite
              menuMode = false; subPage = SUB_X2D; x2dView = X2V_LIST; x2dSel = 0;
              for (int i = 0; i < dmrFavoriteCount; i++) if (dmrFavorites[i].tg == ysf2dmrTg) x2dSel = i + 1;
              break;
            case MI_TGREFL:                                 // P25 / NXDN talkgroups: favourites, all, number
              menuMode = false; subPage = SUB_TGREFL; tgrView = TRV_CHOOSER; tgrChooseSel = 0;
              break;
            case MI_YSF:                                    // YSF reflectors: favourites, country, all, number
              menuMode = false; subPage = SUB_YSF; ysfView = YV_CHOOSER; ysfChooseSel = 0;
              ysfDirRequest();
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
            case MI_PROFILES:
              menuMode = false; subPage = SUB_PROFILES; profRefresh();
              profSel = 0;
              for (int i = 0; i < profCount; i++) if (profNum[i] == profActiveN) profSel = i;
              break;
            case MI_CALIB: menuMode = false; subPage = SUB_CALIB; calibOpen(); break;
            case MI_CREDITS: menuMode = false; subPage = SUB_CREDITS; break;
            case MI_UPDATE:
              menuMode = false; subPage = SUB_UPDATE; updateArmed = false; updSel = 1;
              if (ceUpdateState() != CEU_DOWNLOADING) ceUpdateRequestCheck();
              break;
            case MI_TIMEOUT: {
              int k = 0;
              for (int i = 0; i < (int)sizeof(TIMEOUT_STEPS); i++) if (TIMEOUT_STEPS[i] == tftScreenTimeoutMin) k = i;
              tftScreenTimeoutMin = TIMEOUT_STEPS[(k + 1) % sizeof(TIMEOUT_STEPS)];
              { extern void saveSettings(); saveSettings(); }
              break;
            }
            case MI_BATCAL: {
              float f, raw; int left;
              if (tftBatteryCalState(f, raw, left) != TFT_BATCAL_RUNNING) tftBatteryCalStart();
              break;
            }
            case MI_BATSAVER:
              tftBatterySaver = !tftBatterySaver;
              applyBacklight();
              { extern void saveSettings(); saveSettings(); }
              break;
            case MI_TELEMETRY:                       // anonymous ping; off deletes the server record
              telemetryEnabled = !telemetryEnabled;
              if (telemetryEnabled) telemetryRequestNow(); else telemetryRequestForget();
              { extern void saveSettings(); saveSettings(); }
              menuBuild();
              break;
            case MI_TELMAP:                          // callsign + location (~10 km) on the public map
              telemetryMap = !telemetryMap;
              telemetryRequestNow();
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
      if (page == PAGE_HOSE && ev != EV_RIGHT_LONG && (hoseSelectMode || ev == EV_PUSH) && hoseOnBrandmeister()) {
        if (!hoseSelectMode) {                          // push on the page: choose mode, on the first row
          hoseSelectMode = true;
          hoseSel = hoseRowCount ? 1 : 0;
        } else if (ev == EV_RIGHT) {
          hoseSel = (hoseSel + 1) % (hoseRowCount + 1);
        } else if (ev == EV_LEFT) {
          hoseSel = (hoseSel + hoseRowCount) % (hoseRowCount + 1);
        } else if (ev == EV_PUSH && hoseSel == 0) {     // the filter: My country <-> All
          hoseSetAllTalkgroups(!hoseAllTalkgroups);
          addLogMessage(String("[TFT Task] BM live filter: ") + (hoseAllTalkgroups ? "all talkgroups" : "my country"));
          hoseRowCount = hoseSnapshot(hoseRows, HOSE_ROWS);   // the other list at once
        } else if (ev == EV_PUSH && hoseSel <= hoseRowCount) {
          const HoseItem &r = hoseRows[hoseSel - 1];
          dmrLinkTgRequested = r.tg;
          addLogMessage("[TFT Task] Link TG " + String(r.tg) + " from the BM live page");
          tftNotify(TFT_N("LINK TG"), ("TG " + String(r.tg)).c_str(), r.tgName, 2500);
          hoseSelectMode = false;
        } else {
          hoseSelectMode = false;                       // hold: back without linking
        }
        hoseSelectMs = millis();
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
    if (hoseSelectMode && (page != PAGE_HOSE || millis() - hoseSelectMs > 20000)) { hoseSelectMode = false; lastDraw = 0; }
    bool busyUpdate = ceUpdateState() == CEU_DOWNLOADING || ceUpdateState() == CEU_RESTARTING;
    bool typing = (subPage == SUB_WIFI && wifiView >= WV_KEYS) || (subPage == SUB_TG && tgView >= TV_TYPE) ||
                  (subPage == SUB_YSF && (ysfView == YV_TYPE || ysfView == YV_FCS_TYPE)) || (subPage == SUB_DSTAR && dsView == DV_TYPE) ||
                  (subPage == SUB_TGREFL && tgrView == TRV_TYPE) || (subPage == SUB_X2D && x2dView == X2V_TYPE);
    unsigned long idleLimit = !subPage ? 15000UL : typing || subPage == SUB_CALIB ? 180000UL : 60000UL;
    if (menuMode && batCalState == TFT_BATCAL_RUNNING) menuMs = millis();   // the countdown stays on screen
    if ((menuMode || subPage) && !busyUpdate && millis() - menuMs > idleLimit) {
      if (subPage == SUB_CALIB) calibClose(false);              // left alone: nothing changes
      menuMode = false; subPage = SUB_NONE; restartArmed = updateArmed = false; menuSel = 0; lastDraw = 0;
    }
    if (subPage || menuMode) lastButtonMs = millis();             // keep manual mode while a menu is open
    // Once, after the update that brought it: say that the anonymous statistics are on and where to turn them off
    if (!telemetryNoticeSeen && telemetryEnabled && !menuMode && !subPage && millis() > 30000 &&
        WiFi.status() == WL_CONNECTED) {
      telemetryNoticeSeen = true;
      { extern void saveSettings(); saveSettings(); }
      tftNotify(TFT_N("STATISTICS"), TFT_N("Anonymous usage ping is on"), TR("Turn it off in the menu: Statistics"), 8000);
    }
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
      if (wifiConnecting >= 0 && (wifiSwitchResult != 0 || millis() - wifiConnectMs > 60000)) {
        wifiConnecting = -1; lastDraw = 0;
        if (wifiSwitchResult == 1) { tftNotify(TFT_N("WI-FI"), TFT_N("Connected"), WiFi.SSID().c_str(), 2500); }
      }
    }
    if (subPage == SUB_TG && tgView == TV_PRIV_LOOKUP && ridState() != RID_BUSY) {
      RidState rs = ridState();
      if (rs == RID_FOUND || (allDigits(tgKbText) && rs != RID_IDLE)) { tgView = TV_PRIV_CONFIRM; lastDraw = 0; }   // an ID works without a name
      else if (rs == RID_NOT_FOUND) { tgView = TV_PRIV_KEYS; lastDraw = 0; }
    }
    if (subPage == SUB_CALIB) {
      static unsigned long calRefresh = 0;
      if (calibPoll() || millis() - calRefresh > 300) { calRefresh = millis(); lastDraw = 0; }   // live BER
    }
    static uint8_t shownUpd = 255;
    if (subPage == SUB_UPDATE && shownUpd != ceUpdateState()) { shownUpd = ceUpdateState(); lastDraw = 0; }
    static unsigned long subRefresh = 0;
    if ((subPage == SUB_WIFI || subPage == SUB_TODAY || subPage == SUB_UPDATE || subPage == SUB_TG ||
         subPage == SUB_MODE || subPage == SUB_YSF || subPage == SUB_DSTAR || subPage == SUB_M17 || subPage == SUB_TGREFL || subPage == SUB_X2D) && millis() - subRefresh > 1000) {
      subRefresh = millis(); lastDraw = 0;
    }
    bool manual = lastButtonMs != 0 && millis() - lastButtonMs < MANUAL_HOLD_MS;
    // The BM live page stays up to 10 minutes without touching the knob (it is a page to watch); a
    // call on this hotspot still takes over the screen, and the page comes back after it
    bool hoseHold = page == PAGE_HOSE && !menuMode && !subPage && lastButtonMs != 0 && millis() - lastButtonMs < HOSE_HOLD_MS;
    if (hoseHold && !manual) manual = !(getDmrCallInfo().active || getPocsagTxInfo().active);
    if (wasManual && !manual && !hoseHold) {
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
    hoseVisible = !screenAsleep;                     // BM live page: no feed while the screen sleeps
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
    unsigned long pageInterval = (dataFlowing(dmrLastNetTxMs) || dataFlowing(dmrLastNetRxMs)) ? 150 : bigScrolling ? 250 : 1000;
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
