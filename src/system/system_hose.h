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
 * system_hose.h - BrandMeister talkgroups active right now (like hose.brandmeister.network)
 *
 * Requested by users: see on the hotspot which talkgroups are busy on BrandMeister at this moment,
 * and link one of them with the knob.
 *   - Source: the BrandMeister Last Heard feed, the one the Hoseline page uses: socket.io (Engine.IO 4)
 *     over a TLS WebSocket at wss://api.brandmeister.network/lh/. One text frame per session event.
 *   - The feed is busy (10+ messages per second): each frame is read into one fixed buffer, parsed in
 *     place (src/system/hose_logic.h) and only a table of 64 talkgroups is kept (PSRAM).
 *   - Connected ONLY while someone looks: the screen page, the web dashboard card or the console
 *     command keep it alive (hoseKeepAlive); a few seconds later the connection closes and its task
 *     ends, so it never runs next to DMR audio unless asked. Low priority task on core 0.
 *   - Filter: "My country" (talkgroups of the country of the hotspot's DMR ID) or all of BrandMeister.
 */
#pragma once
#include <Arduino.h>

enum HoseState : uint8_t {
  HOSE_OFF,          // nobody is looking: not connected
  HOSE_CONNECTING,
  HOSE_LIVE,         // connected, events arriving
  HOSE_FAILED,       // feed unavailable (retrying)
  HOSE_NOT_BM,       // the hotspot is not on BrandMeister
  HOSE_NO_NETWORK,
};

struct HoseItem {
  uint32_t tg;
  uint32_t srcId;          // talker DMR ID
  char call[10];           // talker callsign ("" = the feed had none)
  char tgName[28];         // name from the BrandMeister talkgroup list, else from the feed
  uint32_t ageS;           // live: seconds talking; otherwise seconds since the call ended
  bool live;
};

extern bool hoseAllTalkgroups;       // filter: true = all of BrandMeister, false = my country (NVS "hose_all")

void        hoseKeepAlive(uint32_t ms = 8000);   // keep the feed open for ms more (starts it if needed)
HoseState   hoseState();
bool        hoseOnBrandmeister();                // the DMR network in use is BrandMeister
uint16_t    hoseHomeCountry();                   // country code (MCC group) of the DMR ID, 0 = none
bool        hoseCountryFilterActive();           // "My country" chosen and a country is known
int         hoseSnapshot(HoseItem *out, int max);   // rows to show, live first, then most recent
uint32_t    hoseMessageCount();                  // session events received since the start (console)
void        hoseSetAllTalkgroups(bool all);      // change and save the filter
