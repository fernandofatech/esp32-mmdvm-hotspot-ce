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
 * touch_xpt2046.h - XPT2046 resistive touch on its own pins, bit-banged (CE Max)
 *
 * The 4" SPI TFT module brings the touch controller out on separate pins (T_CLK, T_CS, T_DIN, T_DO,
 * T_IRQ), so it gets its own wires and needs no SPI bus shared with the display. Pins come from the
 * board profile (touch*Pin). Only the TFT task reads the controller (touchPoll); the console only
 * changes the calibration and asks for a raw dump, which the TFT task prints.
 *
 * Screen coordinates are for the panel in landscape (480x320, Arduino_GFX rotation 1). Calibration
 * (raw value at each screen edge, axis swap and inversion) is stored in NVS (namespace "touch").
 * Only compiled for BOARD_CE_MAX.
 */

#ifndef TOUCH_XPT2046_H
#define TOUCH_XPT2046_H

#include "src/boards/board.h"

#if defined(BOARD_CE_MAX)
#include <Arduino.h>

struct TouchCal {
  int16_t xmin, xmax;     // raw reading at the left / right edge of the screen (after swap)
  int16_t ymin, ymax;     // raw reading at the top / bottom edge
  uint8_t swap;           // 1 = the controller's X is the screen's Y
  uint8_t invx, invy;     // 1 = that screen axis runs the other way
};

struct TouchRaw {
  uint16_t x, y;          // 12-bit, median of a few conversions
  uint16_t z;             // pressure (0 = none, higher = firmer)
  bool irq;               // T_IRQ low (pen down)
};

static const int TOUCH_SCREEN_W = 480;
static const int TOUCH_SCREEN_H = 320;

bool touchBegin();                                  // pins + calibration from NVS; false = no touch pins
bool touchRead(TouchRaw &raw);                      // one measurement; true = touched (IRQ + pressure)
void touchMap(const TouchRaw &raw, int16_t &x, int16_t &y);   // raw -> screen (rotation 1)
// Debounced state, called every ~20 ms by the TFT task: true while pressed, x/y = screen position
bool touchPoll(int16_t &x, int16_t &y);

TouchCal touchGetCal();
String touchCalString();                            // "xmin xmax ymin ymax swap invx invy"
bool touchSetCal(const String &args, String &error);   // same format, saved in NVS

// Console "touch": raw readings printed by the TFT task for ms milliseconds; the touch bar
// ignores taps meanwhile
bool touchMonitorStart(uint32_t ms);                 // false = touch not started (no TFT task yet)
bool touchMonitorActive();
#endif

#endif // TOUCH_XPT2046_H
