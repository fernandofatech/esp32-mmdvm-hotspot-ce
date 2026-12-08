/*
 * ESP32 MMDVM Hotspot, Community Edition
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root.
 */

/*
 * system_telemetry.h - Anonymous usage ping (hotspot.moretes.com/v1/ping)
 *
 * About every 6 hours (and once a few minutes after the hotspot gets online) the hotspot tells the
 * community server that it is running: a random ID made on the hotspot (not the MAC), version,
 * board, uptime, voice mode, network names in use, Wi-Fi signal, free memory, reset reason and
 * error counters. No callsign, DMR ID, Wi-Fi names, passwords or IP addresses. Only with
 * "show on the map" turned on it also sends the callsign and the location set in the settings.
 *
 * On by default, off with one switch (web Settings, knob menu, `set telemetry 0`); turning it off
 * sends one last "forget me" request that deletes the record. `telemetry` on the console prints
 * exactly what is sent. Runs from the web server loop, like the firmware check: no task of its own
 * (an HTTPS connection needs ~45 KB of internal RAM, see system_fwcheck.h).
 */

#ifndef SYSTEM_TELEMETRY_H
#define SYSTEM_TELEMETRY_H

#include <Arduino.h>

#define TELEMETRY_URL       "https://hotspot.moretes.com/v1/ping"
#define TELEMETRY_FORGET    "https://hotspot.moretes.com/v1/forget"

extern bool telemetryEnabled;   // NVS "tel_on", default on
extern bool telemetryMap;       // NVS "tel_map", default off: callsign + location on the public map
extern String telemetryId;      // NVS "tel_id": 32 hex characters, made once on the hotspot
extern bool telemetryNoticeSeen; // NVS "tel_seen": the screen told the user once

void telemetryInitId();          // makes the ID when there is none (call after loading the settings)
String telemetryPayload();       // the JSON that the next ping sends
void telemetryRequestForget();   // after turning telemetry off: delete the record on the server
void telemetryRequestNow();      // console `telemetry send`: ping at the next loop
String telemetryLastResult();    // "never", "ok 2 min ago", "error -1 ..."
void processTelemetry();         // web server loop

#endif
