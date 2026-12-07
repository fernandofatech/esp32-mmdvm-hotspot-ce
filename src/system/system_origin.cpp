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
 * system_origin.cpp - Copyright, license and origin information
 */

#include "system_ceupdate.h"
#include "src/system/system_origin.h"
#include "src/system/fw_board_check.h"
#include "src/system/system_logger.h"
#include "src/boards/board.h"

extern String firmwareVersion;

// Watermark compiled into the firmware binary. It is referenced by the
// functions below, so the compiler and linker always keep it.
static const char ORIGIN_WATERMARK[] =
    "[" ORIGIN_FINGERPRINT "] "
    ORIGIN_PROJECT " | " ORIGIN_COPYRIGHT " | " ORIGIN_LICENSE
    " - free for licensed radio amateurs, no commercial use without written consent | "
    ORIGIN_URL;

const char* getOriginWatermark() {
  return ORIGIN_WATERMARK;
}

void logOriginBanner() {
  addLogMessage(ORIGIN_PROJECT " - " ORIGIN_COPYRIGHT);
  addLogMessage(ORIGIN_LICENSE " - " ORIGIN_URL);
}

String getOriginJson() {
  String json = "{";
  json += "\"project\":\"" ORIGIN_PROJECT "\",";
  json += "\"authors\":\"" ORIGIN_AUTHORS "\",";
  json += "\"copyright\":\"" ORIGIN_COPYRIGHT "\",";
  json += "\"license\":\"" ORIGIN_LICENSE "\",";
  json += "\"url\":\"" ORIGIN_URL "\",";
  json += "\"firmware\":\"" + firmwareVersion + "\",";
  json += "\"board\":\"" + String(BOARD.id) + "\",";
  json += "\"board_name\":\"" + String(BOARD.name) + "\",";
  json += "\"board_marker\":\"" + String(fwBoardMarker()) + "\",";   // also keeps the marker in the binary (update check)
  json += "\"build\":\"" __DATE__ " " __TIME__ "\",";
  json += "\"fingerprint\":\"" ORIGIN_FINGERPRINT "\",";
  json += "\"watermark\":\"" + String(getOriginWatermark()) + "\"";
  json += "}";
  return json;
}

// Origin and license information on the serial port (console commands "about" and "pd2emc").
// Prints straight to Serial (not to the web log).
void printOriginInfo() {
  Serial.println();
  Serial.println("==========================================");
  Serial.println(ORIGIN_PROJECT);
  Serial.println(ORIGIN_COPYRIGHT);
  Serial.println("Main contributor: " ORIGIN_CONTRIBUTOR);
  Serial.println(ORIGIN_LICENSE);
  Serial.println("Free for licensed radio amateurs.");
  Serial.println("No commercial use without written consent of the authors.");
  Serial.println(ORIGIN_URL);
  Serial.println(String("Version:     Community Edition ") + ceVersion());
  Serial.println("Firmware:    " + firmwareVersion);
  Serial.println("Build:       " __DATE__ " " __TIME__);
  Serial.println("Fingerprint: " ORIGIN_FINGERPRINT);
  Serial.println("==========================================");
}
