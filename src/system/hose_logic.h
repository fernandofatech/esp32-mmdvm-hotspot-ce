/*
 * hose_logic.h - BrandMeister live talkgroup activity ("Hoseline"): message parser and table
 *
 * Pure C++ (no Arduino), tested on the host (test/test_hose.cpp). The network side is in
 * src/system/system_hose.cpp.
 *
 * The BrandMeister Last Heard feed (socket.io at wss://api.brandmeister.network/lh/, the one the
 * Hoseline page uses) sends one text frame per session event:
 *   42["mqtt",{"topic":"LH","payload":"{\"SessionID\":\"...\",\"SourceID\":7240001,
 *       \"DestinationID\":724,\"SourceCall\":\"PY2ABC\",\"DestinationName\":\"Brasil\",
 *       \"CallTypes\":[\"Group\",\"Voice\",\"Call\"],\"Event\":\"Session-Start\",...}"}]
 * The payload is a JSON object written as a string (escaped once). Events: Session-Start,
 * Session-Update, Session-Stop. Private calls have no "Group" in CallTypes and are ignored.
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <stdint.h>
#include <string.h>
#include <stddef.h>

enum HoseEventType : uint8_t { HOSE_EV_NONE, HOSE_EV_START, HOSE_EV_UPDATE, HOSE_EV_STOP };

struct HoseEvent {
  uint32_t tg;            // DestinationID
  uint32_t srcId;         // SourceID
  char call[10];          // SourceCall ("" when the network has none)
  char tgName[20];        // DestinationName (the BrandMeister name of the talkgroup, may be "")
  uint8_t type;           // HoseEventType
  bool group;             // a group call (CallTypes has "Group")
};

// ---- Parser ----------------------------------------------------------------------------------

// Undo one level of JSON string escaping in place, from s (just after the opening quote) to the
// closing quote. \uXXXX becomes UTF-8. Returns the new end (where the closing quote was), or
// nullptr when there is no closing quote.
inline char *hoseUnescapeInPlace(char *s, char *end) {
  char *w = s;
  for (char *r = s; r < end; r++) {
    char c = *r;
    if (c == '"') { *w = 0; return w; }
    if (c != '\\') { *w++ = c; continue; }
    if (++r >= end) return nullptr;
    switch (*r) {
      case 'n': case 'r': case 't': *w++ = ' '; break;
      case 'b': case 'f': break;
      case 'u': {
        if (end - r < 5) return nullptr;
        unsigned cp = 0;
        for (int i = 1; i <= 4; i++) {
          char h = r[i];
          int v = (h >= '0' && h <= '9') ? h - '0' : (h >= 'a' && h <= 'f') ? h - 'a' + 10
                : (h >= 'A' && h <= 'F') ? h - 'A' + 10 : -1;
          if (v < 0) return nullptr;
          cp = (cp << 4) | (unsigned)v;
        }
        r += 4;
        if (cp >= 0xD800 && cp <= 0xDFFF) { if (cp < 0xDC00) *w++ = '?'; }   // surrogate pair: one '?'
        else if (cp < 0x80) *w++ = (char)cp;
        else if (cp < 0x800) { *w++ = (char)(0xC0 | (cp >> 6)); *w++ = (char)(0x80 | (cp & 0x3F)); }
        else { *w++ = (char)(0xE0 | (cp >> 12)); *w++ = (char)(0x80 | ((cp >> 6) & 0x3F)); *w++ = (char)(0x80 | (cp & 0x3F)); }
        break;
      }
      default: *w++ = *r; break;                 // \" \\ \/
    }
  }
  return nullptr;
}

// Value of "key": in a flat JSON object (s..end). Returns a pointer to the first character of the
// value (after the colon and spaces), or nullptr.
inline const char *hoseFindKey(const char *s, const char *end, const char *key) {
  size_t kl = strlen(key);
  for (const char *p = s; p + kl + 2 < end; p++) {
    if (*p != '"' || memcmp(p + 1, key, kl) != 0 || p[kl + 1] != '"') continue;
    const char *v = p + kl + 2;
    while (v < end && (*v == ' ')) v++;
    if (v >= end || *v != ':') continue;
    v++;
    while (v < end && *v == ' ') v++;
    return v < end ? v : nullptr;
  }
  return nullptr;
}

inline uint32_t hoseNumber(const char *v, const char *end) {
  if (!v) return 0;
  uint32_t n = 0;
  while (v < end && *v >= '0' && *v <= '9' && n < 100000000UL) n = n * 10 + (uint32_t)(*v++ - '0');
  return n;
}

// A JSON string value into out (UTF-8 kept, cut on a character boundary, escapes simplified).
// Returns false when the value is not a string (null, a number).
inline bool hoseString(const char *v, const char *end, char *out, size_t outSize) {
  out[0] = 0;
  if (!v || v >= end || *v != '"') return false;
  size_t n = 0;
  for (const char *p = v + 1; p < end && *p != '"'; p++) {
    char ch[4];
    size_t len = 1;
    ch[0] = *p;
    if (*p == '\\') {
      if (++p >= end) break;
      if (*p == 'u' && end - p > 4) {               // \uXXXX: the character in UTF-8
        unsigned cp = 0;
        bool ok = true;
        for (int i = 1; i <= 4; i++) {
          char h = p[i];
          int d = (h >= '0' && h <= '9') ? h - '0' : (h >= 'a' && h <= 'f') ? h - 'a' + 10
                : (h >= 'A' && h <= 'F') ? h - 'A' + 10 : -1;
          if (d < 0) ok = false; else cp = (cp << 4) | (unsigned)d;
        }
        p += 4;
        if (!ok || (cp >= 0xD800 && cp <= 0xDFFF) || cp < 0x20) { ch[0] = '?'; if (cp >= 0xDC00 && cp <= 0xDFFF) continue; }
        else if (cp < 0x80) ch[0] = (char)cp;
        else if (cp < 0x800) { ch[0] = (char)(0xC0 | (cp >> 6)); ch[1] = (char)(0x80 | (cp & 0x3F)); len = 2; }
        else { ch[0] = (char)(0xE0 | (cp >> 12)); ch[1] = (char)(0x80 | ((cp >> 6) & 0x3F)); ch[2] = (char)(0x80 | (cp & 0x3F)); len = 3; }
      } else {
        ch[0] = (*p == 'n' || *p == 'r' || *p == 't') ? ' ' : *p;
      }
    } else {
      unsigned char u = (unsigned char)*p;          // raw UTF-8: take the whole character at once
      if (u >= 0xC0) {
        len = u >= 0xF0 ? 4 : u >= 0xE0 ? 3 : 2;
        if (end - p < (long)len) break;
        memcpy(ch, p, len);
        p += len - 1;
      }
    }
    if (n + len >= outSize) break;                  // no room for the whole character
    memcpy(out + n, ch, len);
    n += len;
  }
  out[n] = 0;
  while (n > 0 && out[n - 1] == ' ') out[--n] = 0;
  return true;
}

// Parse one socket.io text frame (buf, len bytes, modified in place). Returns true for a session
// event of the Last Heard feed; anything else (pings, other events, private calls) returns false.
inline bool hoseParseFrame(char *buf, size_t len, HoseEvent &e) {
  memset(&e, 0, sizeof(e));
  static const char PREFIX[] = "42[\"mqtt\",";
  if (len < sizeof(PREFIX) || memcmp(buf, PREFIX, sizeof(PREFIX) - 1) != 0) return false;
  char *s = buf + sizeof(PREFIX) - 1, *end = buf + len;
  char topic[8];
  hoseString(hoseFindKey(s, end, "topic"), end, topic, sizeof(topic));
  if (topic[0] && strcmp(topic, "LH") != 0) return false;
  // The payload: a string holding the session object (today), or the object itself
  const char *pv = hoseFindKey(s, end, "payload");
  if (!pv) return false;
  if (*pv == '"') {
    char *ps = (char *)pv + 1;
    char *pe = hoseUnescapeInPlace(ps, end);
    if (!pe) return false;
    s = ps; end = pe;
  } else {
    s = (char *)pv;
  }
  e.tg = hoseNumber(hoseFindKey(s, end, "DestinationID"), end);
  e.srcId = hoseNumber(hoseFindKey(s, end, "SourceID"), end);
  hoseString(hoseFindKey(s, end, "SourceCall"), end, e.call, sizeof(e.call));
  hoseString(hoseFindKey(s, end, "DestinationName"), end, e.tgName, sizeof(e.tgName));
  char ev[16];
  hoseString(hoseFindKey(s, end, "Event"), end, ev, sizeof(ev));
  if (strcmp(ev, "Session-Start") == 0) e.type = HOSE_EV_START;
  else if (strcmp(ev, "Session-Update") == 0) e.type = HOSE_EV_UPDATE;
  else if (strcmp(ev, "Session-Stop") == 0) e.type = HOSE_EV_STOP;
  else return false;
  const char *ct = hoseFindKey(s, end, "CallTypes");
  if (ct && *ct == '[') {
    const char *close = (const char *)memchr(ct, ']', end - ct);
    const char *stop = close ? close : end;
    for (const char *p = ct; p + 7 <= stop; p++)
      if (memcmp(p, "\"Group\"", 7) == 0) { e.group = true; break; }
  }
  return e.tg != 0;
}

// ---- Table of talkgroups ---------------------------------------------------------------------

static const int HOSE_TABLE_SIZE = 64;
static const uint32_t HOSE_ACTIVE_TIMEOUT_MS = 180000;   // a missed Session-Stop: not live after 3 min

struct HoseRow {
  uint32_t tg;
  uint32_t srcId;          // current / last talker
  char call[10];
  char tgName[20];         // name from the feed (the talkgroup list on the hotspot is used first)
  uint32_t startMs;        // when the current / last call started (millis)
  uint32_t seenMs;         // last event for this talkgroup (millis)
  bool active;             // a call is on now
};

struct HoseTable {
  HoseRow rows[HOSE_TABLE_SIZE];
  int count;
};

// Filter: true = the talkgroup is shown ("My country"), ctx is passed through. nullptr = all.
typedef bool (*HoseKeepFn)(uint32_t tg, void *ctx);

inline bool hoseKept(HoseKeepFn keep, void *ctx, uint32_t tg) { return !keep || keep(tg, ctx); }

inline bool hoseLive(const HoseRow &r, uint32_t nowMs) {
  return r.active && nowMs - r.seenMs < HOSE_ACTIVE_TIMEOUT_MS;
}

// Talkgroups with a common number prefix: the first digits of tg are those of prefix
// (prefix 724: 724, 7240, 72411, 7243456). The "My country" filter on the host side.
inline bool hoseTgStartsWith(uint32_t tg, uint32_t prefix) {
  if (!prefix) return false;
  while (tg > prefix) tg /= 10;
  return tg == prefix;
}

// Which row to replace when the table is full: rows the filter hides go first (so a busy world
// does not push out the country being watched), then the oldest that is not live. -1 = keep all
// (the event is dropped).
inline int hoseVictim(const HoseTable &t, bool newKept, uint32_t nowMs, HoseKeepFn keep, void *ctx) {
  int best = -1;
  int bestRank = 99;
  uint32_t bestAge = 0;
  for (int i = 0; i < t.count; i++) {
    const HoseRow &r = t.rows[i];
    bool kept = hoseKept(keep, ctx, r.tg);
    bool live = hoseLive(r, nowMs);
    int rank = (!kept ? 0 : 2) + (live ? 1 : 0);   // hidden idle, hidden live, shown idle, shown live
    if (kept && !newKept) continue;                 // a hidden talkgroup never replaces a shown one
    uint32_t age = nowMs - r.seenMs;
    if (rank < bestRank || (rank == bestRank && age > bestAge)) { best = i; bestRank = rank; bestAge = age; }
  }
  return best;
}

inline void hoseCopyStr(char *dst, size_t size, const char *src) {
  size_t n = strlen(src);
  if (n >= size) n = size - 1;
  memcpy(dst, src, n);
  dst[n] = 0;
}

// Apply one event. Returns false when it was ignored (private call, table full of shown talkgroups).
inline bool hoseApply(HoseTable &t, const HoseEvent &e, uint32_t nowMs, HoseKeepFn keep = nullptr, void *ctx = nullptr) {
  if (!e.group || e.tg == 0 || e.type == HOSE_EV_NONE) return false;
  if (e.tg == e.srcId) return false;               // a station "calling" its own ID: not a talkgroup
  int idx = -1;
  for (int i = 0; i < t.count; i++) if (t.rows[i].tg == e.tg) { idx = i; break; }
  if (idx < 0) {
    if (t.count < HOSE_TABLE_SIZE) idx = t.count++;
    else idx = hoseVictim(t, hoseKept(keep, ctx, e.tg), nowMs, keep, ctx);
    if (idx < 0) return false;
    memset(&t.rows[idx], 0, sizeof(HoseRow));
    t.rows[idx].tg = e.tg;
    t.rows[idx].startMs = nowMs;
  }
  HoseRow &r = t.rows[idx];
  if (e.tgName[0]) hoseCopyStr(r.tgName, sizeof(r.tgName), e.tgName);
  if (e.type == HOSE_EV_STOP) {
    // The end of the call on now (or of an earlier one we had not seen start)
    if (!r.active || r.srcId == e.srcId || !hoseLive(r, nowMs)) {
      if (!r.active || r.srcId != e.srcId) {        // a call we only see ending: still worth showing
        r.srcId = e.srcId;
        hoseCopyStr(r.call, sizeof(r.call), e.call);
      }
      r.active = false;
      r.seenMs = nowMs;
    }
    return true;
  }
  if (e.type == HOSE_EV_START || !hoseLive(r, nowMs) || r.srcId != e.srcId) {   // a new call
    r.startMs = nowMs;
    hoseCopyStr(r.call, sizeof(r.call), e.call);
  } else if (e.call[0]) {
    hoseCopyStr(r.call, sizeof(r.call), e.call);
  }
  r.srcId = e.srcId;
  r.active = true;
  r.seenMs = nowMs;
  return true;
}

// Rows to show: live calls first (newest call on top), then the most recent. Fills idx with up to
// max row indexes; returns how many.
inline int hoseView(const HoseTable &t, int *idx, int max, uint32_t nowMs, HoseKeepFn keep = nullptr, void *ctx = nullptr) {
  int n = 0;
  for (int i = 0; i < t.count; i++) {
    const HoseRow &r = t.rows[i];
    if (!hoseKept(keep, ctx, r.tg)) continue;
    bool live = hoseLive(r, nowMs);
    // insertion into the sorted top-max list
    int pos = n;
    while (pos > 0) {
      const HoseRow &o = t.rows[idx[pos - 1]];
      bool oLive = hoseLive(o, nowMs);
      bool before = live != oLive ? live
                  : live ? (nowMs - r.startMs) < (nowMs - o.startMs)
                         : (nowMs - r.seenMs) < (nowMs - o.seenMs);
      if (!before) break;
      if (pos < max) idx[pos] = idx[pos - 1];
      pos--;
    }
    if (pos < max) { idx[pos] = i; if (n < max) n++; }
  }
  return n;
}

// Seconds for the age column: live = how long the call lasts, otherwise how long ago it ended
inline uint32_t hoseAgeSeconds(const HoseRow &r, uint32_t nowMs) {
  return (nowMs - (hoseLive(r, nowMs) ? r.startMs : r.seenMs)) / 1000;
}
