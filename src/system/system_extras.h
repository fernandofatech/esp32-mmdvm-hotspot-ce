/*
 * system_extras.h - Network jitter test, support file, Live Caller data and APRS-IS position report
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (ideas from Pi-Star / WPSD). Pure logic lives in ce_extras_logic.h (host tests).
 */
#ifndef SYSTEM_EXTRAS_H
#define SYSTEM_EXTRAS_H

#include <Arduino.h>

// ---------- network jitter test (pings to the DMR master, ~30 s) ----------
#define JITTER_PINGS        30      // one ping per second
#define JITTER_INTERVAL_MS  1000

// Start a test (web, console). false + reason when the hotspot is not logged in to a master.
bool   jitterStart(bool fromConsole, String *reason = nullptr);
bool   jitterRunning();
// DMR task hooks (src/mmdvm/mmdvm_dmr.cpp)
bool   jitterTick(unsigned long now, bool connected);   // true = send an extra ping now
void   jitterOnPingSent();
void   jitterOnPong(uint32_t rttMs);
String jitterJson();                                   // state + result (web page)
void   jitterPrint(Print &out);                        // readable result (console, support file)

// ---------- support file ----------
String supportFileName();                              // support-<callsign>-<version>-<date>.txt
void   supportWrite(Print &out);                       // whole text, every secret redacted

// ---------- Live Caller page ----------
void   liveNoteTalkerAlias(uint32_t srcId, const String &alias);   // DMR task: Talker Alias received
String liveJson();                                     // current call + last 10 heard

// ---------- APRS-IS position report (internet only, never on RF) ----------
extern bool     aprsEnabled;      // default off
extern uint8_t  aprsSsid;         // 0-15, default 10
extern String   aprsLat, aprsLon; // decimal degrees; empty = the hotspot location
extern String   aprsSymbol;       // table + code, default "/r"
extern String   aprsComment;      // empty = "ESP32 MMDVM Hotspot <freq> MHz CC<cc>"
extern uint16_t aprsIntervalMin;  // default 30, minimum 10
void   aprsLoad();                // from NVS (namespace mmdvm, keys aprs_*)
void   aprsSave();
void   initAprsTask();
void   aprsRequestNow();
String aprsDefaultComment();
String aprsLoginCall();           // callsign with the SSID
String aprsStatusJson();
void   aprsPrintStatus(Print &out);

// Serial console: prints the jitter result when a test started there ends (main loop)
void   extrasConsoleTick();

#endif // SYSTEM_EXTRAS_H
