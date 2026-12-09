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
 * board.h - Selects the board profile for this build
 *
 * Pick the board with a build flag:
 *   -DBOARD_ETH_ELITE     ETH-Elite ESP32-S3 + JumboSPOT + OLED (default)
 *   -DBOARD_TDISPLAY_S3   LilyGO T-Display-S3 (1.9" TFT) + MMDVM_HS modem
 *   -DBOARD_CE_LITE       CE Lite: ESP32-S3 DevKit + 1.9" SPI TFT + MMDVM_HS modem
 *   -DBOARD_CE_MAX        CE Max: ESP32-S3 N16R8 dev board + 4" SPI TFT with touch + MMDVM_HS modem
 *
 * PlatformIO sets the flag per environment (platformio.ini). Builds without a flag
 * (Arduino IDE, arduino-cli, build-firmware.sh) use the default board.
 * Use BOARD everywhere in the firmware, e.g. BOARD.name, BOARD.hasEthernet.
 * BOARD_HAS_TFT (0/1) is for #if around code that needs the TFT library.
 */

#ifndef BOARD_H
#define BOARD_H

#include "src/boards/board_profile.h"

#if defined(BOARD_TDISPLAY_S3)
  #include "src/boards/board_tdisplay_s3.h"
  inline constexpr const BoardProfile& BOARD = BOARD_PROFILE_TDISPLAY_S3;
  #define BOARD_HAS_TFT 1
  #define BOARD_HAS_SQLITE 0   // no SD card slot: the SQLite user database (~800 KB of flash) is left out
#elif defined(BOARD_CE_LITE)
  #include "src/boards/board_ce_lite.h"
  inline constexpr const BoardProfile& BOARD = BOARD_PROFILE_CE_LITE;
  #define BOARD_HAS_TFT 1
  #define BOARD_HAS_SQLITE 0   // no SD card slot
#elif defined(BOARD_CE_MAX)
  #include "src/boards/board_ce_max.h"
  inline constexpr const BoardProfile& BOARD = BOARD_PROFILE_CE_MAX;
  #define BOARD_HAS_TFT 1
  #define BOARD_HAS_SQLITE 0   // the module's SD slot is not used yet
#else
  // BOARD_ETH_ELITE, also the default board
  #include "src/boards/board_eth_elite.h"
  inline constexpr const BoardProfile& BOARD = BOARD_PROFILE_ETH_ELITE;
  #define BOARD_HAS_TFT 0
  #define BOARD_HAS_SQLITE 1   // SD card: local DMR user database in SQLite
#endif

#endif // BOARD_H
