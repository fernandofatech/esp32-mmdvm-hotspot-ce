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
 * system_xlxdir.h - XLX reflector list for DMR (number, address, startup module, name / country)
 *
 * The D-Star list (system_dstardir) cannot be used here: its DCS entries come from xreflector.net and,
 * for some numbers (DCS001-DCS026 and a few more), are other servers than the XLX reflector of the same
 * number; it has no startup module and no country either. This list is pistar.uk XLXHosts.txt (the file
 * DMRGateway uses), with the XLX registry's DMR master file as fallback, plus the names / countries of the
 * registry's reflector list. Kept in PSRAM sorted by number and cached in LittleFS for 7 days. The
 * downloads run in the web server task (processXlxDirectory()), like the other lists.
 */
#pragma once
#include <Arduino.h>
#include "src/mmdvm/xlx_logic.h"

struct XlxDirData {
  uint32_t savedEpoch;
  int count;
  XlxReflector *entries;        // sorted by number
};

enum XlxDirState : uint8_t { XLD_EMPTY, XLD_LOADING, XLD_READY, XLD_FAILED };

void                 xlxDirRequest();          // load (cache or download); refresh when older than 7 days
XlxDirState          xlxDirState();
int                  xlxDirHttpCode();
const XlxDirData    *xlxDirData();             // nullptr until loaded; stays valid until the next refresh
const XlxReflector  *xlxDirFind(const char *num);   // "950", "XLX950"; nullptr when unknown
int                  xlxDirIndex(const char *num);  // position in the list, -1 when unknown
void                 processXlxDirectory();    // web server task
