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
 * board_ce_max.h - CE Max: the big screen build of the Community Edition
 *
 * Ready-made modules only, wired with jumper wires (no carrier PCB):
 *   - YD-ESP32-S3 N16R8 dev board (16 MB flash, 8 MB octal PSRAM)
 *   - the common red 4.0" SPI TFT module, ST7796S 480x320, with XPT2046 resistive touch and an SD slot
 *   - MMDVM_HS simplex modem (UART + BOOT0 + RESET, same modem as every other build)
 *
 * Pin map (ESP32 GPIO):
 *   TFT    SCK 12, SDI(MOSI) 11, CS 10, DC 9, RST 8, LED (backlight) 14. SDO(MISO) not connected.
 *   Touch  T_CLK 5, T_DIN 6, T_DO 7, T_CS 15, T_IRQ 16 (own wires, bit-banged: no bus shared with the TFT)
 *   Modem  ESP TX 17 -> modem RX, ESP RX 18 <- modem TX, BOOT0 21, RESET 47
 *   Button BOOT button of the dev board (GPIO 0): push = knob push, hold = back
 *   LED    GPIO 2 (optional external status LED to GND through 1k)
 *   Power  module VCC and the modem from 5V of the dev board, GND common (both usually carry a 3.3 V
 *          regulator and 3.3 V logic: check yours)
 * Left alone: 19/20 (native USB, console), 43/44 (UART0), 35-37 (octal PSRAM), 3/45/46 (strapping)
 * and 48 (RGB LED of the dev board). SD card, battery and audio are not used in this version.
 *
 * Screen: the UI is the same 320x170 canvas as the 1.9" boards, scaled 1.5x into the top 480x255 of
 * the panel; the bottom 480x65 strip is a touch bar ( <  OK  >  MENU ) that works like the knob.
 * Touch calibration: console "get touchcal", "set touchcal ..." and "touch" (raw readings for 5 s).
 * Built in the firmware build only so far: no CE Max has been put together and tested yet.
 */

#ifndef BOARD_CE_MAX_H
#define BOARD_CE_MAX_H

#include "src/boards/board_profile.h"

// Panel colour inversion. The red 4" ST7796S modules are usually not IPS (no inversion). If the
// colours come out inverted (white background, black text), set this to true.
inline constexpr bool CE_MAX_TFT_INVERT = false;

inline constexpr BoardProfile BOARD_PROFILE_CE_MAX = {
  /* id             */ "ce-max",
  /* name           */ "CE Max (4\" touch)",

  /* display        */ BoardDisplay::TftSt7796Spi,
  /* hasEthernet    */ false,
  /* hasSdCard      */ false,  // the module has a slot, not used in this version
  /* hasEncoder     */ false,  // the touch bar replaces the knob
  /* hasBattery     */ false,  // USB powered

  /* ledPin         */ 2,      // optional external status LED
  /* buttonPin      */ 0,      // BOOT button of the dev board

  /* i2cSdaPin      */ -1,
  /* i2cSclPin      */ -1,
  /* oledI2cAddress */ 0x3C,
  /* oledWidth      */ 128,
  /* oledHeight     */ 64,

  /* spiMisoPin     */ -1,
  /* spiMosiPin     */ -1,
  /* spiSclkPin     */ -1,
  /* sdCsPin        */ -1,

  /* ethMisoPin     */ -1,
  /* ethMosiPin     */ -1,
  /* ethSclkPin     */ -1,
  /* ethCsPin       */ -1,
  /* ethIntPin      */ -1,
  /* ethRstPin      */ -1,
  /* ethAddr        */ 1,

  /* mmdvmRxPin     */ 18,     // from the modem TX
  /* mmdvmTxPin     */ 17,     // to the modem RX
  /* mmdvmBootPin   */ 21,     // STM32 BOOT0
  /* mmdvmResetPin  */ 47,     // STM32 NRST
  /* mmdvmWakeupPin */ -1,

  /* button2Pin     */ -1,
  /* batteryPin     */ -1,
  /* encoderAPin    */ -1,
  /* encoderBPin    */ -1,

  /* tftPowerPin    */ -1,     // the module is powered all the time
  /* tftBacklightPin*/ 14,     // LED
  /* tftRstPin      */ 8,      // RESET
  /* tftCsPin       */ 10,     // CS
  /* tftDcPin       */ 9,      // DC/RS
  /* tftWrPin       */ -1,
  /* tftRdPin       */ -1,
  /* tftDataPins    */ {-1, -1, -1, -1, -1, -1, -1, -1},
  /* tftWidth       */ 320,    // native portrait size of the ST7796S
  /* tftHeight      */ 480,
  /* tftColOffset   */ 0,
  /* tftRotation    */ 1,      // landscape 480x320
  /* tftSclkPin     */ 12,     // SCK
  /* tftMosiPin     */ 11,     // SDI(MOSI)
  /* touchClkPin    */ 5,      // T_CLK
  /* touchDinPin    */ 6,      // T_DIN
  /* touchDoPin     */ 7,      // T_DO
  /* touchCsPin     */ 15,     // T_CS
  /* touchIrqPin    */ 16,     // T_IRQ
};

#endif // BOARD_CE_MAX_H
