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
 * system_activity.cpp - Shared radio activity (see system_activity.h)
 */

#include "src/system/system_activity.h"
#include "src/system/callsign_country.h"
#include "src/mmdvm/mmdvm_mode_logic.h"
#include "src/system/system_tgdir.h"       // BrandMeister talkgroup names (call list)
#include "src/system/system_bmapi.h"       // bmApiNet(): names only on BrandMeister
#include <time.h>
#include <new>
#include <esp_heap_caps.h>
#include <WiFi.h>
#include "src/system/system_logger.h"   // addLogMessage

extern volatile bool pocsagTxInProgress;
extern volatile bool ethConnected;

// ---- background network jobs ----------------------------------------------------------------------
// About 3 KB of internal RAM goes into an HTTPS request (TLS buffers are in PSRAM, system_tls_psram);
// below this the DMR network and the Wi-Fi driver come first.
static const size_t NET_JOB_MIN_HEAP = 14 * 1024;
static volatile unsigned long radioBusyMs = 0;

// Not "millis() | 1": on an even millisecond that is 1 ms in the future, "millis() - mark" wraps to a huge
// number and the 5 s and 60 s waits below ended at once, so lists were downloaded during calls.
void radioNoteBusy() { radioBusyMs = millis() ?: 1UL; }

// A busy frequency (a talkgroup relayed all day, gaps of 4-6 s) almost never gives the 5 s of quiet, and the
// reflector lists stayed at "Loading..." for minutes. With PSRAM a job that waited 60 s for a quiet radio
// runs anyway during the call (RAM still checked). Without PSRAM: as before. Idea from upstream 90fbe7b
// (PD2EMC); there it is per list, here the one gate all lists share.
static const unsigned long NET_JOB_BUSY_MAX_MS = 60000;
static unsigned long busyWaitSince = 0;
static bool busyWaitLogged = false;

bool netJobAllowed()
{
  if (WiFi.status() != WL_CONNECTED && !ethConnected) return false;
  if (pocsagTxInProgress) return false;            // POCSAG / CW ID own the modem
  // Signed: the DMR task can renew the mark between the two reads, and then the difference is negative
  if (radioBusyMs && (int32_t)(millis() - radioBusyMs) < 5000) {
    if (!busyWaitSince) busyWaitSince = millis() ?: 1UL;
    if (!psramFound() || millis() - busyWaitSince < NET_JOB_BUSY_MAX_MS) return false;
    if (!busyWaitLogged) {
      busyWaitLogged = true;
      addLogMessage("[Lists] Radio busy for 60 s, downloading during the call");
    }
  } else {
    busyWaitSince = 0;
    busyWaitLogged = false;
  }
  return heap_caps_get_free_size(MALLOC_CAP_INTERNAL) >= NET_JOB_MIN_HEAP;
}

// One mutex for all activity data (created on first use)
static SemaphoreHandle_t activityMutex() {
  static SemaphoreHandle_t m = xSemaphoreCreateMutex();
  return m;
}
struct ActivityLock {
  ActivityLock()  { xSemaphoreTake(activityMutex(), portMAX_DELAY); }
  ~ActivityLock() { xSemaphoreGive(activityMutex()); }
};

// ===================================== DMR =====================================

// Text of the calls heard, in fixed buffers instead of String. Every caller heard used to leave six to
// eight small Strings (callsign, name, city, country...) in internal RAM: up to 128 bytes stays there
// (see system_tls_psram.cpp), and these lived for minutes, scattered over the one large free block. After
// some hours on the air, or a series of mode switches with traffic, that block fell from ~17 KB to under
// 15 KB and the HTTPS update check could fail. Fixed buffers never touch the heap; the call history table
// itself sits in PSRAM. Longer text is cut at a UTF-8 character boundary.
template <size_t N> struct FixStr {
  char s[N];
  FixStr() { s[0] = 0; }
  FixStr &operator=(const char *v) {
    if (!v) v = "";
    size_t n = strlcpy(s, v, N);
    if (n >= N) {                                   // cut: do not leave half a UTF-8 character
      size_t len = N - 1, i = len - 1;
      while (i > 0 && ((uint8_t)s[i] & 0xC0) == 0x80) i--;
      uint8_t lead = (uint8_t)s[i];
      size_t need = lead < 0x80 ? 1 : lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : 2;
      if (i + need > len) s[i] = 0;
    }
    return *this;
  }
  FixStr &operator=(const String &v) { return *this = v.c_str(); }
  size_t length() const { return strlen(s); }
  const char *c_str() const { return s; }
  bool operator==(const String &o) const { return o == s; }
  operator String() const { return String(s); }
};
typedef FixStr<16> CallStr;     // callsign
typedef FixStr<12> IdStr;       // DMR ID as text
typedef FixStr<48> NameStr;     // name, city, state, country (database text)
typedef FixStr<40> DestStr;     // non-DMR destination / room / reflector

// DMR TX user info display state
static bool dmrTxUserActive = false;
static CallStr dmrTxUserCallsign;
static IdStr   dmrTxUserId;
static NameStr dmrTxUserName;
static NameStr dmrTxUserCity;
static NameStr dmrTxUserState;
static NameStr dmrTxUserCountry;
static unsigned long dmrTxUserDisplayUntil = 0;
static uint32_t dmrCallTalkgroup = 0;
static uint8_t  dmrCallSlot = 0;
static bool     dmrCallGroup = true;
static bool     dmrCallFromNetwork = true;
static uint8_t  dmrCallMode = MMDVM_MODE_DMR;   // multi-mode: which mode the current call is in
static DestStr  dmrCallDest;                     // non-DMR modes: destination / room

// DMR call history (Net→RF and RF→Net, last 15 calls)
#define DMR_CALL_HISTORY_SIZE 15
struct DmrCallEntry {
  CallStr callsign;
  IdStr id;
  NameStr name;
  NameStr city;
  NameStr country;
  FixStr<9> time;    // "HH:MM:SS"
  time_t epochSec = 0; // when the entry was created, for "N min ago" on the TFT
  uint32_t durationSec = 0; // call length in seconds (backfilled on end)
  NameStr state;     // not in the web JSON (displays only)
  uint32_t talkgroup = 0;
  uint8_t slot = 0;
  bool groupCall = true;
  bool fromNetwork = true;   // false = from the user's radio (RF → network)
  int16_t berX10 = -1;       // bit error rate in 0.1 % units (RF and network calls), -1 = not measured
  int16_t lossX10 = -1;      // network calls: packet loss in 0.1 % units, -1 = not measured
  uint8_t mode = MMDVM_MODE_DMR;
  DestStr dest;              // non-DMR modes: destination / room / reflector
};
// In PSRAM (~3.5 KB), allocated before setup(); internal RAM only on a board without PSRAM
static DmrCallEntry *allocCallHistory() {
  void *m = heap_caps_calloc(DMR_CALL_HISTORY_SIZE, sizeof(DmrCallEntry), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!m) m = heap_caps_calloc(DMR_CALL_HISTORY_SIZE, sizeof(DmrCallEntry), MALLOC_CAP_8BIT);
  DmrCallEntry *t = (DmrCallEntry *)m;
  for (int i = 0; i < DMR_CALL_HISTORY_SIZE; i++) new (&t[i]) DmrCallEntry();
  return t;
}
static DmrCallEntry *const dmrCallHistory = allocCallHistory();
static int dmrCallHistoryCount = 0;
static int dmrCallHistoryHead = 0; // next write position
static unsigned long dmrCallStartMillis = 0; // millis() when current call started
// Demo mode (privacy mode on the TFT): real calls are kept off the displays, only sample calls show
static volatile bool dmrDemoOnly = false;
static volatile bool dmrDemoWriting = false;

void setDmrTxUserInfo(const String& callsign, const String& id, const String& name, const String& city, const String& state, const String& countryIn) {
  // No country from the DMR lookup (not in the database, or only a talker alias so far):
  // derive it from the callsign prefix, so the world map, flags and history still show it
  if (dmrDemoOnly && !dmrDemoWriting) return;
  const String country = countryIn.length() ? countryIn : countryFromCallsign(callsign);
  ActivityLock lock;

  // Detect new call by DMR ID change (not callsign), so a history entry is always
  // created even when the user is not yet in the cache (callsign still empty).
  bool isNewCall = (!dmrTxUserActive || id != dmrTxUserId);

  if (isNewCall) {
    // Late async lookup after call ended: update the last entry in place rather
    // than creating a duplicate, if it belongs to the same DMR ID.
    if (!dmrTxUserActive && callsign.length() > 0 && dmrCallHistoryCount > 0) {
      int lastIdx = (dmrCallHistoryHead - 1 + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
      if (dmrCallHistory[lastIdx].id == id) {
        dmrCallHistory[lastIdx].callsign = callsign;
        if (name.length()    > 0) dmrCallHistory[lastIdx].name    = name;
        if (city.length()    > 0) dmrCallHistory[lastIdx].city    = city;
        if (country.length() > 0) dmrCallHistory[lastIdx].country = country;
        if (state.length()   > 0) dmrCallHistory[lastIdx].state   = state;
        // No new entry — just fall through to update current state
        goto update_state;
      }
    }
    // Backfill duration into the previous history entry
    if (dmrTxUserActive && dmrCallHistoryCount > 0) {
      int prevIdx = (dmrCallHistoryHead - 1 + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
      unsigned long elapsed = millis() - dmrCallStartMillis;
      dmrCallHistory[prevIdx].durationSec = elapsed / 1000;
    }
    {
      char timeBuf[9];
      time_t now = time(nullptr);
      struct tm* t = localtime(&now);
      snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
      // Use callsign if resolved, fall back to DMR ID as a placeholder
      String display = callsign.length() > 0 ? callsign : id;
      DmrCallEntry &e = dmrCallHistory[dmrCallHistoryHead];
      e = DmrCallEntry();
      e.callsign = display; e.id = id; e.name = name; e.city = city; e.country = country;
      e.time = timeBuf; e.epochSec = now; e.state = state;
      e.talkgroup = dmrCallTalkgroup; e.slot = dmrCallSlot; e.groupCall = dmrCallGroup;
      e.fromNetwork = dmrCallFromNetwork;
      e.mode = dmrCallMode;
      e.dest = dmrCallDest;
    }
    dmrCallHistoryHead = (dmrCallHistoryHead + 1) % DMR_CALL_HISTORY_SIZE;
    if (dmrCallHistoryCount < DMR_CALL_HISTORY_SIZE) dmrCallHistoryCount++;
    dmrCallStartMillis = millis();
  } else if (callsign.length() > 0 && dmrCallHistoryCount > 0) {
    // Same ongoing call — lookup resolved or TA arrived. Update the history entry
    // in place so name/city/country and the resolved callsign are shown immediately.
    int lastIdx = (dmrCallHistoryHead - 1 + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    if (dmrCallHistory[lastIdx].id == id) {
      dmrCallHistory[lastIdx].callsign = callsign;
      if (name.length()    > 0) dmrCallHistory[lastIdx].name    = name;
      if (city.length()    > 0) dmrCallHistory[lastIdx].city    = city;
      if (country.length() > 0) dmrCallHistory[lastIdx].country = country;
      if (state.length()   > 0) dmrCallHistory[lastIdx].state   = state;
    }
  }

update_state:
  dmrTxUserCallsign = callsign;
  dmrTxUserId = id;
  dmrTxUserName = name;
  dmrTxUserCity = city;
  dmrTxUserState = state;
  dmrTxUserCountry = country;
  dmrTxUserActive = true;
  // Always refresh the timeout on every frame, so display stays as long as TX is active
  dmrTxUserDisplayUntil = millis() + DMR_TX_USER_DISPLAY_TIMEOUT;
}

void setDmrDemoMode(bool on) {
  ActivityLock lock;
  dmrDemoOnly = on;
  dmrCallHistoryCount = 0;          // start from an empty list either way
  dmrCallHistoryHead = 0;
  dmrTxUserActive = false;
}

void showDmrDemoCall(uint32_t talkgroup, const String& callsign, const String& id, const String& name,
                     const String& city, const String& state, const String& country) {
  dmrDemoWriting = true;
  setDmrCallRoute(talkgroup, 2, true, true);
  setDmrTxUserInfo(callsign, id, name, city, state, country);
  dmrDemoWriting = false;
}

void setDmrCallRoute(uint32_t talkgroup, uint8_t slot, bool groupCall, bool fromNetwork) {
  if (dmrDemoOnly && !dmrDemoWriting) return;
  ActivityLock lock;
  dmrCallTalkgroup   = talkgroup;
  dmrCallSlot        = slot;
  dmrCallGroup       = groupCall;
  dmrCallFromNetwork = fromNetwork;
  dmrCallMode        = MMDVM_MODE_DMR;
  dmrCallDest        = "";
}

void setModeCallRoute(uint8_t mode, const String& dest, bool fromNetwork) {
  if (dmrDemoOnly && !dmrDemoWriting) return;
  ActivityLock lock;
  dmrCallTalkgroup   = 0;
  dmrCallSlot        = 0;
  dmrCallGroup       = true;
  dmrCallFromNetwork = fromNetwork;
  dmrCallMode        = mode;
  dmrCallDest        = dest;
}

// Helper: escape JSON string value
// JSON string escaping. Control characters (< 0x20) must be escaped too: a Talker Alias from a radio
// can carry e.g. CR or padding bytes, and one raw control character makes the browser reject the
// whole call list ("Bad control character in string literal").
static String dmrJsonEscape(const String& s) {
  String out;
  out.reserve(s.length());
  for (int i = 0; i < (int)s.length(); i++) {
    char c = s[i];
    if (c == '"')       out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (c == '\n') out += "\\n";
    else if (c == '\r') out += "\\r";
    else if (c == '\t') out += "\\t";
    else if ((uint8_t)c < 0x20 || c == 0x7F) {
      char buf[7];
      snprintf(buf, sizeof(buf), "\\u%04x", (uint8_t)c);
      out += buf;
    }
    else                out += c;
  }
  return out;
}

// ---- Today's summary ----------------------------------------------------------------------
static DmrTodayStats today = {};
static int todayYday = -1;

static void todayRollover() {                 // caller holds the lock
  struct tm t;
  if (!getLocalTime(&t, 0)) return;           // no clock yet: keep counting in the current day
  if (t.tm_yday != todayYday) {
    today = DmrTodayStats();
    todayYday = t.tm_yday;
  }
}

static void todayAddCall(uint32_t tg, bool groupCall, bool fromNetwork, uint32_t dur, const String &callsign) {
  todayRollover();
  if (today.calls < 65535) today.calls++;
  today.airSec += dur;
  if (!fromNetwork) { if (today.rfCalls < 65535) today.rfCalls++; today.rfAirSec += dur; }
  if (dur > today.longestSec) { today.longestSec = dur; today.longestCallsign = callsign; }
  if (!groupCall || tg == 0) return;
  int i = 0;
  while (i < today.tgCount && today.tg[i] != tg) i++;
  if (i == today.tgCount) {
    if (today.tgCount < 6) today.tgCount++;
    else i = 5;                               // full: replace the quietest one
    today.tg[i] = tg; today.tgCalls[i] = 0;
  }
  today.tgCalls[i]++;
  while (i > 0 && today.tgCalls[i] > today.tgCalls[i - 1]) {   // keep busiest first
    std::swap(today.tg[i], today.tg[i - 1]); std::swap(today.tgCalls[i], today.tgCalls[i - 1]); i--;
  }
}

DmrTodayStats getDmrToday() {
  ActivityLock lock;
  todayRollover();
  return today;
}

String getDmrTodayJson() {
  DmrTodayStats d = getDmrToday();
  String j = "{\"calls\":" + String(d.calls) + ",\"rf_calls\":" + String(d.rfCalls) +
             ",\"air_sec\":" + String(d.airSec) + ",\"rf_air_sec\":" + String(d.rfAirSec) +
             ",\"longest_sec\":" + String(d.longestSec) + ",\"longest_callsign\":\"" + d.longestCallsign +
             "\",\"talkgroups\":[";
  for (int i = 0; i < d.tgCount; i++)
    j += String(i ? "," : "") + "{\"tg\":" + String(d.tg[i]) + ",\"calls\":" + String(d.tgCalls[i]) + "}";
  return j + "]}";
}

// Caller must hold the lock
static void clearDmrTxUserInfoLocked() {
  // Backfill duration into the last history entry (subtract the 2s display linger timeout)
  if (dmrCallHistoryCount > 0) {
    int prevIdx = (dmrCallHistoryHead - 1 + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    unsigned long elapsed = millis() - dmrCallStartMillis;
    uint32_t dur = (elapsed >= DMR_TX_USER_DISPLAY_TIMEOUT)
                   ? (elapsed - DMR_TX_USER_DISPLAY_TIMEOUT) / 1000
                   : 0;
    dmrCallHistory[prevIdx].durationSec = dur;
    if (dmrTxUserActive) {
      const DmrCallEntry &e = dmrCallHistory[prevIdx];
      todayAddCall(e.talkgroup, e.groupCall, e.fromNetwork, dur, e.callsign);
    }
  }
  dmrTxUserActive = false;
  dmrTxUserCallsign = "";
  dmrTxUserId = "";
  dmrTxUserName = "";
  dmrTxUserCity = "";
  dmrTxUserState = "";
  dmrTxUserCountry = "";
  dmrTxUserDisplayUntil = 0;
  dmrCallTalkgroup = 0;
  dmrCallSlot = 0;
  dmrCallMode = MMDVM_MODE_DMR;
  dmrCallDest = "";
}

void clearDmrTxUserInfo() {
  ActivityLock lock;
  clearDmrTxUserInfoLocked();
}

DmrCallInfo getDmrCallInfo() {
  ActivityLock lock;
  DmrCallInfo info;
  info.active       = dmrTxUserActive;
  info.callsign     = dmrTxUserCallsign;
  info.id           = dmrTxUserId;
  info.name         = dmrTxUserName;
  info.city         = dmrTxUserCity;
  info.state        = dmrTxUserState;
  info.country      = dmrTxUserCountry;
  info.startMillis  = dmrCallStartMillis;
  info.displayUntil = dmrTxUserDisplayUntil;
  info.talkgroup    = dmrCallTalkgroup;
  info.slot         = dmrCallSlot;
  info.groupCall    = dmrCallGroup;
  info.fromNetwork  = dmrCallFromNetwork;
  info.mode         = dmrCallMode;
  info.dest         = dmrCallDest;
  return info;
}

DmrLastHeard getDmrLastHeard() {
  ActivityLock lock;
  DmrLastHeard h;
  h.valid = dmrCallHistoryCount > 0;
  h.durationSec = 0; h.talkgroup = 0; h.slot = 0; h.groupCall = true; h.fromNetwork = true; h.berX10 = -1;
  h.mode = MMDVM_MODE_DMR; h.secondsAgo = 0;
  if (!h.valid) return h;
  const DmrCallEntry &e = dmrCallHistory[(dmrCallHistoryHead - 1 + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE];
  h.callsign = e.callsign; h.id = e.id; h.name = e.name; h.city = e.city; h.state = e.state;
  h.country = e.country; h.time = e.time; h.durationSec = e.durationSec;
  h.talkgroup = e.talkgroup; h.slot = e.slot; h.groupCall = e.groupCall;
  h.fromNetwork = e.fromNetwork;
  h.berX10 = e.berX10;
  h.mode = e.mode; h.dest = e.dest;
  return h;
}

int getDmrCallHistoryList(DmrLastHeard *out, int maxCount) {
  ActivityLock lock;
  time_t now = time(nullptr);
  int count = min(maxCount, dmrCallHistoryCount);
  for (int i = 0; i < count; i++) {          // newest first
    int idx = (dmrCallHistoryHead - 1 - i + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    const DmrCallEntry &e = dmrCallHistory[idx];
    out[i].valid = true;
    out[i].callsign = e.callsign; out[i].id = e.id; out[i].name = e.name;
    out[i].city = e.city; out[i].state = e.state; out[i].country = e.country;
    out[i].time = e.time; out[i].durationSec = e.durationSec;
    out[i].talkgroup = e.talkgroup; out[i].slot = e.slot; out[i].groupCall = e.groupCall;
    out[i].fromNetwork = e.fromNetwork; out[i].berX10 = e.berX10;
    out[i].mode = e.mode; out[i].dest = e.dest;
    out[i].secondsAgo = (now >= e.epochSec) ? (uint32_t)(now - e.epochSec) : 0;
  }
  return count;
}

void setDmrLastCallLoss(const String& id, float lossPercent) {
  ActivityLock lock;
  for (int i = 0; i < dmrCallHistoryCount; i++) {          // newest first
    int idx = (dmrCallHistoryHead - 1 - i + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    if (dmrCallHistory[idx].id == id) {
      dmrCallHistory[idx].lossX10 = (int16_t)(lossPercent * 10.0f + 0.5f);
      return;
    }
  }
}

void setDmrLastCallBer(const String& id, float berPercent) {
  ActivityLock lock;
  for (int i = 0; i < dmrCallHistoryCount; i++) {          // newest first
    int idx = (dmrCallHistoryHead - 1 - i + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    if (dmrCallHistory[idx].id == id) {
      dmrCallHistory[idx].berX10 = (int16_t)(berPercent * 10.0f + 0.5f);
      return;
    }
  }
}

// Returns JSON with current call state + last 15 call history
String getDmrActivityJson() {
  ActivityLock lock;
  // Auto-clear if TX has been idle longer than the display timeout.
  // Normally the OLED task does this, but if OLED is disabled we still
  // need to reset the active flag so the web On Air badge goes back to IDLE.
  if (dmrTxUserActive && dmrTxUserDisplayUntil > 0 && (int32_t)(millis() - dmrTxUserDisplayUntil) > 0) {
    clearDmrTxUserInfoLocked();
  }
  String json = "{";
  json += "\"active\":" + String(dmrTxUserActive ? "true" : "false");
  json += ",\"elapsed\":" + String(dmrTxUserActive ? (millis() - dmrCallStartMillis) / 1000UL : 0UL);
  json += ",\"current\":{";
  json += "\"callsign\":\"" + dmrJsonEscape(dmrTxUserCallsign) + "\"";
  json += ",\"id\":\"" + dmrJsonEscape(dmrTxUserId) + "\"";
  json += ",\"name\":\"" + dmrJsonEscape(dmrTxUserName) + "\"";
  json += ",\"city\":\"" + dmrJsonEscape(dmrTxUserCity) + "\"";
  json += ",\"country\":\"" + dmrJsonEscape(dmrTxUserCountry) + "\"";
  json += ",\"tg\":" + String(dmrCallTalkgroup);
  json += ",\"group\":" + String(dmrCallGroup ? "true" : "false");
  json += ",\"rf\":" + String(dmrCallFromNetwork ? "false" : "true");
  json += ",\"mode\":\"" + String(mmdvmModeKey(dmrCallMode)) + "\"";
  json += ",\"dest\":\"" + dmrJsonEscape(dmrCallDest) + "\"";
  json += "},\"history\":[";
  bool tgNames = bmApiNet() == BMNET_BM;            // names from the BrandMeister talkgroup list (from upstream, PD2EMC)
  if (tgNames) tgDirRequest();                      // cache or download, once (refreshed weekly)
  for (int i = 0; i < dmrCallHistoryCount; i++) {
    int idx = (dmrCallHistoryHead - 1 - i + DMR_CALL_HISTORY_SIZE) % DMR_CALL_HISTORY_SIZE;
    if (i > 0) json += ",";
    json += "{\"callsign\":\"" + dmrJsonEscape(dmrCallHistory[idx].callsign) + "\"";
    json += ",\"id\":\"" + dmrJsonEscape(dmrCallHistory[idx].id) + "\"";
    json += ",\"name\":\"" + dmrJsonEscape(dmrCallHistory[idx].name) + "\"";
    json += ",\"city\":\"" + dmrJsonEscape(dmrCallHistory[idx].city) + "\"";
    json += ",\"country\":\"" + dmrJsonEscape(dmrCallHistory[idx].country) + "\"";
    json += ",\"time\":\"" + String(dmrCallHistory[idx].time) + "\"";
    json += ",\"tg\":" + String(dmrCallHistory[idx].talkgroup);
    if (tgNames && dmrCallHistory[idx].groupCall && dmrCallHistory[idx].mode == MMDVM_MODE_DMR && dmrCallHistory[idx].talkgroup) {
      const char *tgn = tgDirName(dmrCallHistory[idx].talkgroup);
      if (tgn && *tgn) json += ",\"tgn\":\"" + dmrJsonEscape(String(tgn)) + "\"";
    }
    json += ",\"group\":" + String(dmrCallHistory[idx].groupCall ? "true" : "false");
    json += ",\"rf\":" + String(dmrCallHistory[idx].fromNetwork ? "false" : "true");
    json += ",\"mode\":\"" + String(mmdvmModeKey(dmrCallHistory[idx].mode)) + "\"";
    json += ",\"dest\":\"" + dmrJsonEscape(dmrCallHistory[idx].dest) + "\"";
    json += ",\"ber\":" + (dmrCallHistory[idx].berX10 >= 0 ? String(dmrCallHistory[idx].berX10 / 10.0f, 1) : String("null"));
    json += ",\"loss\":" + (dmrCallHistory[idx].lossX10 >= 0 ? String(dmrCallHistory[idx].lossX10 / 10.0f, 1) : String("null"));
    json += ",\"duration\":" + String(dmrCallHistory[idx].durationSec) + "}";
  }
  json += "]}";
  return json;
}

// =================================== POCSAG ====================================

// POCSAG TX info display state
static bool pocsagTxDisplayActive = false;
static String pocsagTxRic = "";
static String pocsagTxMessage = "";
static unsigned long pocsagTxDisplayUntil = 0;

// POCSAG TX history (last 15 transmitted messages)
#define POCSAG_TX_HISTORY_SIZE 15
struct PocsagTxEntry {
  String ric;
  String message;
  String time; // "HH:MM:SS"
};
static PocsagTxEntry pocsagTxHistory[POCSAG_TX_HISTORY_SIZE];
static int pocsagTxHistoryCount = 0;
static int pocsagTxHistoryHead  = 0; // next write slot

void setPocsagTxInfo(const String& ric, const String& message) {
  ActivityLock lock;
  // Record in TX history
  char timeBuf[9];
  time_t now = time(nullptr);
  struct tm* t = localtime(&now);
  snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
  pocsagTxHistory[pocsagTxHistoryHead] = {ric, message, String(timeBuf)};
  pocsagTxHistoryHead = (pocsagTxHistoryHead + 1) % POCSAG_TX_HISTORY_SIZE;
  if (pocsagTxHistoryCount < POCSAG_TX_HISTORY_SIZE) pocsagTxHistoryCount++;

  pocsagTxRic = ric;
  pocsagTxMessage = message;
  pocsagTxDisplayActive = true;
  pocsagTxDisplayUntil = millis() + POCSAG_TX_DISPLAY_TIMEOUT;
}

void clearPocsagTxDisplay() {
  ActivityLock lock;
  pocsagTxDisplayActive = false;
}

PocsagTxInfo getPocsagTxInfo() {
  ActivityLock lock;
  PocsagTxInfo info;
  info.active       = pocsagTxDisplayActive;
  info.ric          = pocsagTxRic;
  info.message      = pocsagTxMessage;
  info.displayUntil = pocsagTxDisplayUntil;
  return info;
}

String getPocsagTxHistoryJson() {
  ActivityLock lock;
  String json = "{\"count\":" + String(pocsagTxHistoryCount) + ",\"items\":[";
  for (int i = 0; i < pocsagTxHistoryCount; i++) {
    // newest first
    int idx = (pocsagTxHistoryHead - 1 - i + POCSAG_TX_HISTORY_SIZE) % POCSAG_TX_HISTORY_SIZE;
    if (i > 0) json += ",";
    String escapedMsg = pocsagTxHistory[idx].message;
    escapedMsg.replace("\\", "\\\\");
    escapedMsg.replace("\"", "\\\"");
    json += "{\"ric\":\"" + pocsagTxHistory[idx].ric + "\"";
    json += ",\"msg\":\"" + escapedMsg + "\"";
    json += ",\"time\":\"" + pocsagTxHistory[idx].time + "\"}";
  }
  json += "]}";
  return json;
}
