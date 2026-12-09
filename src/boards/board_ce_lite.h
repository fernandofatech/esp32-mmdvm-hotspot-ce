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
 * board_ce_lite.h - CE Lite: the low-cost build of the Community Edition
 *
 * Three ready-made modules on a two-layer through-hole carrier (hardware/ce-lite):
 *   - ESP32-S3-DevKitC-1 N16R8 (or a clone with the same 2x22 pinout), in female headers
 *   - MMDVM_HS simplex modem in the Raspberry Pi Zero format, on a 2x20 header
 *   - 1.9" IPS ST7789 170x320 SPI module, 8-pin header (GND VCC SCL SDA RES DC CS BLK)
 * plus an EC11 knob, a push button and a status LED.
 *
 * Pin choice: everything except the knob push is on the DevKit's left header (J1), so the
 * carrier routes on two layers. Left alone: GPIO 19/20 (native USB, console), 43/44 (UART0 of
 * the USB-serial chip), 35-37 (octal PSRAM of the N16R8 module), 3/45/46 (strapping) and 38/48
 * (RGB LED of the DevKit). The knob push is GPIO 0, the DevKit's BOOT button: same as the
 * commercial TFT hotspot (hold it while plugging in = download mode).
 * Built and tested in the firmware build only so far: no CE Lite carrier has been made yet.
 */

#ifndef BOARD_CE_LITE_H
#define BOARD_CE_LITE_H

#include "src/boards/board_profile.h"

inline constexpr BoardProfile BOARD_PROFILE_CE_LITE = {
  /* id             */ "ce-lite",
  /* name           */ "CE Lite (DevKit + SPI TFT)",

  /* display        */ BoardDisplay::TftSt7789Spi,
  /* hasEthernet    */ false,
  /* hasSdCard      */ false,
  /* hasEncoder     */ true,
  /* hasBattery     */ false,  // USB powered

  /* ledPin         */ 7,      // status LED on the carrier (to GND through 1k)
  /* buttonPin      */ 0,      // knob push = DevKit BOOT button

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

  /* mmdvmRxPin     */ 18,     // from the modem TX (Pi header pin 10)
  /* mmdvmTxPin     */ 17,     // to the modem RX (Pi header pin 8)
  /* mmdvmBootPin   */ 16,     // Pi header pin 38
  /* mmdvmResetPin  */ 15,     // Pi header pin 40
  /* mmdvmWakeupPin */ -1,

  /* button2Pin     */ 6,      // "next screen" button on the carrier
  /* batteryPin     */ -1,
  /* encoderAPin    */ 4,
  /* encoderBPin    */ 5,

  /* tftPowerPin    */ -1,     // the module is powered from 3V3
  /* tftBacklightPin*/ 13,     // BLK
  /* tftRstPin      */ 14,     // RES
  /* tftCsPin       */ 10,     // CS
  /* tftDcPin       */ 9,      // DC
  /* tftWrPin       */ -1,
  /* tftRdPin       */ -1,
  /* tftDataPins    */ {-1, -1, -1, -1, -1, -1, -1, -1},
  /* tftWidth       */ 170,
  /* tftHeight      */ 320,
  /* tftColOffset   */ 35,     // same panel glass as the T-Display-S3
  /* tftRotation    */ 1,
  /* tftSclkPin     */ 12,     // SCL
  /* tftMosiPin     */ 11,     // SDA
  /* touchClkPin    */ -1,
  /* touchDinPin    */ -1,
  /* touchDoPin     */ -1,
  /* touchCsPin     */ -1,
  /* touchIrqPin    */ -1,
};

#endif // BOARD_CE_LITE_H
