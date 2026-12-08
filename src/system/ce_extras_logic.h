/*
 * ce_extras_logic.h - Pure helpers of the jitter test, support file and APRS beacon (no Arduino),
 * tested on the host (test/test_extras.cpp)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// ---------- network jitter test ----------

enum JitterVerdict : uint8_t { JV_GOOD = 0, JV_ROBOTIC = 1, JV_BAD = 2 };

struct JitterSummary {
  int      sent = 0, answered = 0, lost = 0;
  uint32_t minMs = 0, maxMs = 0;
  float    avgMs = 0;
  float    jitterMs = 0;      // mean absolute difference between consecutive round trips
  float    lossPct = 0;
  JitterVerdict verdict = JV_BAD;
};

// rtt[0..n-1]: round trips of the answered pings, in the order they came; sent: pings sent
inline JitterSummary jitterSummarize(const uint32_t *rtt, int n, int sent) {
  JitterSummary s;
  s.sent = sent;
  s.answered = n;
  s.lost = sent > n ? sent - n : 0;
  s.lossPct = sent > 0 ? 100.0f * s.lost / sent : 0;
  if (n <= 0) { s.verdict = JV_BAD; return s; }
  uint64_t sum = 0;
  s.minMs = rtt[0];
  s.maxMs = rtt[0];
  double diff = 0;
  for (int i = 0; i < n; i++) {
    sum += rtt[i];
    if (rtt[i] < s.minMs) s.minMs = rtt[i];
    if (rtt[i] > s.maxMs) s.maxMs = rtt[i];
    if (i > 0) diff += rtt[i] > rtt[i - 1] ? rtt[i] - rtt[i - 1] : rtt[i - 1] - rtt[i];
  }
  s.avgMs = (float)sum / n;
  s.jitterMs = n > 1 ? (float)(diff / (n - 1)) : 0;
  // DMR voice frames come every 60 ms and the hotspot buffers a few of them: a steady path with
  // little jitter and no loss sounds clean; jitter near a frame time or lost packets sound robotic.
  if (s.lossPct > 10 || s.avgMs > 400 || s.jitterMs > 100) s.verdict = JV_BAD;
  else if (s.lossPct > 2 || s.avgMs > 200 || s.jitterMs > 40) s.verdict = JV_ROBOTIC;
  else s.verdict = JV_GOOD;
  return s;
}

inline const char *jitterVerdictText(JitterVerdict v) {
  return v == JV_GOOD ? "good for voice" : v == JV_ROBOTIC ? "may sound robotic" : "bad";
}

// ---------- support file: which settings are secrets ----------

// True for every NVS key whose value must never leave the hotspot: by name pattern (anything that
// looks like a password, key, token or secret) and by an explicit list of the known ones.
inline bool ceIsSecretKey(const char *key) {
  if (!key || !*key) return false;
  static const char *const EXPLICIT[] = {
    "password", "dmr_pass", "bm_pass", "web_pass", "ota_pass", "mqtt_pass", "mqtt_cmd_tok",
    "tg_token", "tg_chat_id", "dapnet_key", "dp_key", "hp_pass", "wg_priv_key", "wg_pub_key",
    "wifi_ap_pass", "wifi_pass", "wifi_pass1", "wifi_pass2", "wifi_pass3", "wifi_pass4", "wifi_pass5",
  };
  for (const char *e : EXPLICIT)
    if (strcmp(key, e) == 0) return true;
  char low[24];
  size_t n = strlen(key);
  if (n >= sizeof(low)) n = sizeof(low) - 1;
  for (size_t i = 0; i < n; i++) low[i] = (char)tolower((unsigned char)key[i]);
  low[n] = 0;
  static const char *const PATTERNS[] = {"pass", "pwd", "key", "tok", "secret", "psk", "priv", "auth", "cred"};
  for (const char *p : PATTERNS)
    if (strstr(low, p)) return true;
  return false;
}

// ---------- APRS-IS ----------

// APRS-IS passcode of a callsign (the well known public hash; the SSID is ignored)
inline int aprsPasscode(const char *callsign) {
  uint16_t hash = 0x73e2;
  int i = 0;
  for (const char *p = callsign; p && *p && *p != '-'; p++, i++) {
    uint8_t c = (uint8_t)toupper((unsigned char)*p);
    hash ^= (i % 2 == 0) ? (uint16_t)(c << 8) : c;
  }
  return hash & 0x7fff;
}

// Latitude / longitude in degrees -> APRS "DDMM.mmN" / "DDDMM.mmE"; false when out of range
inline bool aprsFormatLat(double lat, char *out, size_t size) {
  if (!(lat >= -90 && lat <= 90) || size < 9) return false;
  char h = lat < 0 ? 'S' : 'N';
  double a = fabs(lat);
  int d = (int)a;
  int hundredths = (int)lround((a - d) * 6000.0);   // minutes x 100
  if (hundredths >= 6000) { d++; hundredths -= 6000; }
  snprintf(out, size, "%02d%02d.%02d%c", d, hundredths / 100, hundredths % 100, h);
  return true;
}

inline bool aprsFormatLon(double lon, char *out, size_t size) {
  if (!(lon >= -180 && lon <= 180) || size < 10) return false;
  char h = lon < 0 ? 'W' : 'E';
  double a = fabs(lon);
  int d = (int)a;
  int hundredths = (int)lround((a - d) * 6000.0);
  if (hundredths >= 6000) { d++; hundredths -= 6000; }
  snprintf(out, size, "%03d%02d.%02d%c", d, hundredths / 100, hundredths % 100, h);
  return true;
}

// Position report body: "!DDMM.mmN/DDDMM.mmEr comment" (symbol = table char + code char)
inline bool aprsPositionBody(double lat, double lon, const char *symbol, const char *comment, char *out, size_t size) {
  char la[12], lo[12];
  if (!aprsFormatLat(lat, la, sizeof(la)) || !aprsFormatLon(lon, lo, sizeof(lo))) return false;
  char table = symbol && symbol[0] ? symbol[0] : '/';
  char code = symbol && symbol[0] && symbol[1] ? symbol[1] : 'r';
  int n = snprintf(out, size, "!%s%c%s%c%s", la, table, lo, code, comment ? comment : "");
  return n > 0 && (size_t)n < size;
}
