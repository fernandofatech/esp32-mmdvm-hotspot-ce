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
 * system_activity.h - Shared radio activity: current DMR call, DMR call history, POCSAG TX
 *
 * Written by the protocol modules (DMR, POCSAG), read by the displays (OLED, later TFT) and the
 * web interface. All access goes through these functions and is protected by one mutex, so the
 * DMR task, display task and web server task can use it at the same time.
 * (Moved out of system_oled.cpp; behaviour unchanged.)
 */

#ifndef SYSTEM_ACTIVITY_H
#define SYSTEM_ACTIVITY_H

#include <Arduino.h>

// How long a call / page stays on the display after the last update
const unsigned long DMR_TX_USER_DISPLAY_TIMEOUT = 2000;  // ms after TX end
const unsigned long POCSAG_TX_DISPLAY_TIMEOUT   = 5000;  // ms

// Snapshot of the current DMR call (copy, safe to use without locking)
struct DmrCallInfo {
  bool          active;
  String        callsign;      // empty while the lookup is pending (then show id)
  String        id;            // DMR ID as text
  String        name;
  String        city;
  String        state;
  String        country;
  unsigned long startMillis;   // millis() when the call started
  unsigned long displayUntil;  // millis() after which the call is considered ended
  uint32_t      talkgroup;     // destination ID (talkgroup or private ID), 0 = unknown
  uint8_t       slot;          // 1 or 2, 0 = unknown
  bool          groupCall;     // true = talkgroup, false = private call
  bool          fromNetwork;   // true = network → RF (received from BrandMeister)
  uint8_t       mode;          // MMDVM_MODE_* (2 = DMR); other modes use `dest` instead of talkgroup
  String        dest;          // non-DMR modes: destination / room / reflector ("" for DMR)
};

// Last entry of the DMR call history (copy), for "last heard" displays
struct DmrLastHeard {
  bool          valid;         // false = no call since boot
  String        callsign;
  String        id;
  String        name;
  String        city;
  String        state;
  String        country;
  String        time;          // "HH:MM:SS" (start of the call)
  uint32_t      durationSec;   // filled in when the call has ended
  uint32_t      talkgroup;
  uint8_t       slot;
  bool          groupCall;
  bool          fromNetwork;   // false = from the user's radio (RF → network)
  int16_t       berX10;        // bit error rate in 0.1 % units (RF and network calls), -1 = not measured
  uint32_t      secondsAgo;    // filled in by getDmrCallHistoryList() only
  uint8_t       mode;          // MMDVM_MODE_* (2 = DMR)
  String        dest;          // non-DMR modes: destination / room / reflector
};

// Snapshot of the current POCSAG transmission (copy)
struct PocsagTxInfo {
  bool          active;
  String        ric;
  String        message;
  unsigned long displayUntil;
};

// --- DMR ---
void        setDmrTxUserInfo(const String& callsign, const String& id, const String& name,
                             const String& city = "", const String& state = "", const String& country = "");
void        setDmrCallRoute(uint32_t talkgroup, uint8_t slot, bool groupCall, bool fromNetwork);
void        clearDmrTxUserInfo();
// Other voice modes (YSF, later P25/NXDN/D-Star): call this instead of setDmrCallRoute(), then
// setDmrTxUserInfo() with the source callsign (as id too) as DMR does. mode = MMDVM_MODE_*.
// The call list, On Air card, TFT and today's counters then show it with the mode tag.
void        setModeCallRoute(uint8_t mode, const String& dest, bool fromNetwork);
// Demo mode: real calls stay off the displays and the list starts empty; showDmrDemoCall() adds
// sample calls (documentation screenshots, photos). Radio and network keep working as usual.
void        setDmrDemoMode(bool on);
void        showDmrDemoCall(uint32_t talkgroup, const String& callsign, const String& id, const String& name,
                            const String& city, const String& state, const String& country);
DmrCallInfo getDmrCallInfo();
String      getDmrActivityJson();       // current call + last 15 calls (web interface)
DmrLastHeard getDmrLastHeard();         // newest history entry (displays)

// Today's summary (local day, reset at midnight): calls heard and made, airtime, busiest talkgroups
struct DmrTodayStats {
  uint16_t calls;              // all calls (network + own radio)
  uint16_t rfCalls;            // calls from the user's own radio
  uint32_t airSec;             // total airtime, seconds
  uint32_t rfAirSec;           // own radio airtime, seconds
  uint8_t  tgCount;            // talkgroups below, busiest first
  uint32_t tg[6];
  uint16_t tgCalls[6];
  uint32_t longestSec;         // longest call
  String   longestCallsign;
};
DmrTodayStats getDmrToday();
String        getDmrTodayJson();
int          getDmrCallHistoryList(DmrLastHeard *out, int maxCount);  // up to maxCount, newest first, secondsAgo filled in (TFT Recent Calls page)
// RF call quality: store the measured bit error rate in the newest history entry of this DMR ID
void        setDmrLastCallBer(const String& id, float berPercent);
void        setDmrLastCallLoss(const String& id, float lossPercent);   // network calls: packet loss

// --- POCSAG ---
// Background network jobs (list downloads, telemetry): they wait until the radio has been quiet for
// 5 s, the network is up and enough internal RAM is free. An HTTPS download during a call took the RAM
// the DMR network needs: audio stopped, the web page hung, the master was lost (PD2EMC, upstream d98889a).
void radioNoteBusy();                   // DMR task / mode core: a call, a transmission, a mode switch
bool netJobAllowed();

void         setPocsagTxInfo(const String& ric, const String& message);
void         clearPocsagTxDisplay();    // end of the on-screen display (history is kept)
PocsagTxInfo getPocsagTxInfo();
String       getPocsagTxHistoryJson();  // last 15 transmitted messages (web interface)

#endif // SYSTEM_ACTIVITY_H
