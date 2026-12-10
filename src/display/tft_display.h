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
 * tft_display.h - Colour TFT display task (boards with BOARD_HAS_TFT, e.g. LilyGO T-Display-S3)
 *
 * Replaces the OLED task on TFT boards. Draws into a framebuffer in PSRAM and sends it to the
 * panel in one go (no flicker). Buttons: button 1 = brightness (short) / CW ID (long) /
 * recovery (3x during the boot screen); button 2 = next screen.
 * Only compiled for TFT boards: eth-elite builds contain none of this code.
 */

#ifndef TFT_DISPLAY_H
#define TFT_DISPLAY_H

#include "include/config.h"

// Screen texts are written in English and marked for tools/tft_i18n_build.py: TFT_N("...") marks a
// text that is translated later (tftNotify translates its three texts), TR("...") inside the display
// code translates at once. The screen language is a setting (NVS "tft_lang", menu, console "lang").
#define TFT_N(s) (s)

#if BOARD_HAS_TFT
#include <stdint.h>
void initTftTask();
// Current screen image for the web interface (RGB565, little-endian, row by row), or nullptr if
// the display is not ready. Read-only; may change while it is being read (small tearing is fine).
const uint16_t *tftFramebuffer(int &width, int &height);
// Backlight, same steps as button 1: 0 = full, 1 = mid, 2 = dim, 3 = off. Set from any task: the TFT
// task applies it. tftSetPower(true) restores the last brightness that was not "off".
int  tftGetBrightnessStep();
void tftSetBrightnessStep(int step);
void tftSetPower(bool on);
// Battery (boards with a battery ADC): smoothed voltage, LiPo percentage, USB guess. false = no battery
// or not measured yet. Also published over MQTT (sensor topic) every minute + "battery_low" at 10 %.
bool tftBatteryStatus(float &volts, int &percent, bool &usb);
int  tftBatteryRemainingMin();
String tftBatteryCalString();                // "gain 1.000, full 4.08 V (learned)"
bool tftBatterySetCal(const String &val, String &err);   // multimeter volts or "default"
float tftBatteryFullV();                     // the 100 % voltage in use              // estimate on battery, -1 = unknown / on USB
// Input from the web interface, same as the encoder / buttons: "left", "right", "push"
void tftInputEvent(const char *key);
// Short notice over the current screen (any task), e.g. "TALKGROUPS / Disconnected". The texts are
// translated to the screen language when they are marked with TFT_N().
void tftNotify(const char *title, const char *line1, const char *line2, uint32_t ms);
// Colour boot logo (/bootlogo_tft.bin) changed or removed: the TFT task reads it again; preview =
// show the boot screen for 3 s right away. Any task.
void tftReloadBootLogo(bool preview);
// Screen language: 0 English, then es, pt, it, fr, ja (same order as the web interface)
int tftLangCount();
const char *tftLangCode(int i);
int tftLangIndex(const char *code);            // -1 = unknown
const char *tftTr(const char *english);        // the text in the screen language (English if none)
#endif

#endif // TFT_DISPLAY_H
