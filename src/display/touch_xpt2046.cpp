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
 * touch_xpt2046.cpp - XPT2046 resistive touch, bit-banged (see touch_xpt2046.h)
 *
 * One conversion: CS low, 8-bit control byte on DIN (start bit, channel, 12-bit mode, differential
 * reference), then 16 clocks read from DOUT; the 12-bit result is bits 14..3 (same framing as the
 * usual hardware SPI drivers: transfer(cmd), transfer16(0) >> 3). The clock runs at ~400 kHz,
 * well under the 2.5 MHz the chip allows. The last conversion powers the ADC down with the pen
 * interrupt enabled, so T_IRQ goes low again on the next touch.
 */

#include "src/display/touch_xpt2046.h"

#if defined(BOARD_CE_MAX)
#include <Preferences.h>
#include "src/system/system_prefs.h"
#include "src/system/system_logger.h"

// Control bytes: S=1, channel A2..A0, MODE=0 (12 bit), SER/DFR=0 (differential), PD1..PD0
static const uint8_t CMD_X   = 0xD1;   // A=101, ADC on between conversions
static const uint8_t CMD_Y   = 0x91;   // A=001
static const uint8_t CMD_Z1  = 0xB1;   // A=011
static const uint8_t CMD_Z2  = 0xC1;   // A=100
static const uint8_t CMD_OFF = 0xD0;   // last one: power down, pen interrupt enabled

static const int SAMPLES = 5;          // X and Y: median of 5 conversions
static const int Z_THRESHOLD = 350;    // pressure under this = not touched (light brush or noise)
static const int MAX_SPREAD = 120;     // raw spread between samples above this = finger moving / bouncing

// Default calibration for the usual red 4" ST7796S + XPT2046 module in landscape (rotation 1).
// Only a starting point: check with the console "touch" command and fix with "set touchcal".
static const TouchCal CAL_DEFAULT = {300, 3800, 300, 3800, 1, 0, 0};

static int pClk = -1, pDin = -1, pDo = -1, pCs = -1, pIrq = -1;
static bool ready = false;
static TouchCal cal = CAL_DEFAULT;
static volatile uint32_t monitorUntil = 0;

static inline void clk(bool level) {
  digitalWrite(pClk, level);
  delayMicroseconds(1);
}

static uint16_t xfer(uint8_t cmd) {
  for (int i = 7; i >= 0; i--) {               // control byte, MSB first, latched on the rising edge
    digitalWrite(pDin, (cmd >> i) & 1);
    clk(HIGH);
    clk(LOW);
  }
  digitalWrite(pDin, LOW);
  uint16_t r = 0;
  for (int i = 0; i < 16; i++) {               // busy bit, 12 data bits, 3 zeros
    clk(HIGH);
    r = (r << 1) | (digitalRead(pDo) & 1);
    clk(LOW);
  }
  return (r >> 3) & 0x0FFF;
}

static uint16_t median(uint16_t *v, int n) {
  for (int i = 1; i < n; i++) {                // insertion sort, n is tiny
    uint16_t k = v[i];
    int j = i - 1;
    while (j >= 0 && v[j] > k) { v[j + 1] = v[j]; j--; }
    v[j + 1] = k;
  }
  return v[n / 2];
}

static bool calValid(const TouchCal &c) {
  return c.xmin >= 0 && c.xmax <= 4095 && c.ymin >= 0 && c.ymax <= 4095 &&
         c.xmax - c.xmin >= 500 && c.ymax - c.ymin >= 500 && c.swap <= 1 && c.invx <= 1 && c.invy <= 1;
}

bool touchBegin() {
  if (ready) return true;
  pClk = BOARD.touchClkPin; pDin = BOARD.touchDinPin; pDo = BOARD.touchDoPin;
  pCs = BOARD.touchCsPin;   pIrq = BOARD.touchIrqPin;
  if (pClk < 0 || pDin < 0 || pDo < 0 || pCs < 0) return false;
  pinMode(pCs, OUTPUT);
  digitalWrite(pCs, HIGH);
  pinMode(pClk, OUTPUT);
  digitalWrite(pClk, LOW);
  pinMode(pDin, OUTPUT);
  digitalWrite(pDin, LOW);
  pinMode(pDo, INPUT);
  if (pIrq >= 0) pinMode(pIrq, INPUT_PULLUP);  // PENIRQ is open drain
  {
    PrefsGuard guard;
    Preferences p;
    TouchCal c;
    if (p.begin("touch", true)) {
      if (p.getBytes("cal", &c, sizeof(c)) == sizeof(c) && calValid(c)) cal = c;
      p.end();
    }
  }
  digitalWrite(pCs, LOW);                      // one dummy conversion: ADC off, pen interrupt on
  xfer(CMD_OFF);
  digitalWrite(pCs, HIGH);
  ready = true;
  addLogMessage("[Touch] XPT2046 on GPIO CLK " + String(pClk) + " DIN " + String(pDin) + " DO " + String(pDo) +
                " CS " + String(pCs) + " IRQ " + String(pIrq) + ", calibration " + touchCalString());
  return true;
}

bool touchRead(TouchRaw &raw) {
  raw = {0, 0, 0, false};
  if (!ready) return false;
  raw.irq = pIrq < 0 || digitalRead(pIrq) == LOW;
  if (!raw.irq) return false;                  // nothing pressed: no conversions at all
  uint16_t xs[SAMPLES], ys[SAMPLES];
  digitalWrite(pCs, LOW);
  uint16_t z1 = xfer(CMD_Z1);
  uint16_t z2 = xfer(CMD_Z2);
  xfer(CMD_X);                                 // first X after the switch settles the plate: discarded
  for (int i = 0; i < SAMPLES; i++) {
    xs[i] = xfer(CMD_X);
    ys[i] = xfer(CMD_Y);
  }
  xfer(CMD_OFF);
  digitalWrite(pCs, HIGH);
  int z = (int)z1 + 4095 - (int)z2;            // the usual pressure estimate: grows with the force
  if (z < 0) z = 0;
  raw.z = z;
  raw.x = median(xs, SAMPLES);
  raw.y = median(ys, SAMPLES);
  // xs/ys are sorted now: the spread of the middle three says whether the reading is steady
  bool steady = xs[SAMPLES - 2] - xs[1] <= MAX_SPREAD && ys[SAMPLES - 2] - ys[1] <= MAX_SPREAD;
  return z >= Z_THRESHOLD && steady;
}

void touchMap(const TouchRaw &raw, int16_t &x, int16_t &y) {
  TouchCal c = cal;
  int rx = c.swap ? raw.y : raw.x;
  int ry = c.swap ? raw.x : raw.y;
  long sx = (long)(rx - c.xmin) * (TOUCH_SCREEN_W - 1) / (c.xmax - c.xmin);
  long sy = (long)(ry - c.ymin) * (TOUCH_SCREEN_H - 1) / (c.ymax - c.ymin);
  sx = constrain(sx, 0, TOUCH_SCREEN_W - 1);
  sy = constrain(sy, 0, TOUCH_SCREEN_H - 1);
  if (c.invx) sx = TOUCH_SCREEN_W - 1 - sx;
  if (c.invy) sy = TOUCH_SCREEN_H - 1 - sy;
  x = sx;
  y = sy;
}

bool touchPoll(int16_t &x, int16_t &y) {
  static bool down = false;
  static uint8_t hits = 0, misses = 0;
  static int16_t lastX = 0, lastY = 0;
  static uint32_t lastPrint = 0;
  TouchRaw raw;
  bool valid = touchRead(raw);
  if (valid) {
    touchMap(raw, lastX, lastY);
    misses = 0;
    if (hits < 255) hits++;
    if (hits >= 2) down = true;                // two steady readings in a row (~40 ms): pressed
  } else {
    hits = 0;
    if (misses < 255) misses++;
    if (misses >= 3) down = false;             // three empty readings (~60 ms): released
  }
  if (monitorUntil) {
    uint32_t now = millis();
    if ((int32_t)(now - monitorUntil) >= 0) {
      monitorUntil = 0;
      Serial.println(F("touch: done"));
    } else if (now - lastPrint >= 100) {
      lastPrint = now;
      if (!raw.irq) {
        Serial.println(F("touch: not touched (T_IRQ high)"));
      } else {
        int16_t mx, my;
        touchMap(raw, mx, my);
        Serial.printf("touch: raw x %4u y %4u z %4u %s -> screen %3d,%3d\n", raw.x, raw.y, raw.z,
                      valid ? "ok  " : "weak", mx, my);
      }
    }
  }
  x = lastX;
  y = lastY;
  return down;
}

TouchCal touchGetCal() { return cal; }

String touchCalString() {
  TouchCal c = cal;
  char b[48];
  snprintf(b, sizeof(b), "%d %d %d %d %u %u %u", c.xmin, c.xmax, c.ymin, c.ymax, c.swap, c.invx, c.invy);
  return String(b);
}

bool touchSetCal(const String &args, String &error) {
  if (args == "default" || args == "reset") {
    cal = CAL_DEFAULT;
  } else {
    int v[7] = {0, 0, 0, 0, cal.swap, cal.invx, cal.invy};   // swap / invx / invy are optional
    int n = sscanf(args.c_str(), "%d %d %d %d %d %d %d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
    if (n < 4) { error = "touchcal: <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]  (or: default)"; return false; }
    TouchCal c = {(int16_t)v[0], (int16_t)v[1], (int16_t)v[2], (int16_t)v[3],
                  (uint8_t)(v[4] != 0), (uint8_t)(v[5] != 0), (uint8_t)(v[6] != 0)};
    if (!calValid(c)) { error = "touchcal: raw values 0-4095, min < max, at least 500 apart"; return false; }
    cal = c;
  }
  PrefsGuard guard;
  Preferences p;
  if (!p.begin("touch", false)) { error = "touchcal: NVS not available (applied until reboot)"; return false; }
  bool ok = p.putBytes("cal", &cal, sizeof(cal)) == sizeof(cal);
  p.end();
  if (!ok) { error = "touchcal: not saved (applied until reboot)"; return false; }
  addLogMessage("[Touch] Calibration set: " + touchCalString());
  return true;
}

bool touchMonitorStart(uint32_t ms) {
  if (!ready) return false;
  monitorUntil = (millis() + ms) | 1;
  return true;
}
bool touchMonitorActive() { return monitorUntil != 0; }

#endif // BOARD_CE_MAX
