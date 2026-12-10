/*
 * ce_logic.h - Small pure helpers of the Community Edition (no Arduino), tested on the host (test/)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <string.h>

// Release tags. Stable: v2026.12.08.2. Beta: v2026.12.09.1-beta (or -beta.2), published on GitHub as a
// pre-release, so /releases/latest (what older firmware asks for) only ever sees stable ones.
// Builds from main carry "-<n>-g<hash>" after their tag (git describe): same version as the tag.
// A local build ("dev") is older than any release.
struct CeTag {
  bool ok;
  int num[6];
  int count;
  bool beta;
  int betaN;
};

inline bool ceIsDigit(char c) { return c >= '0' && c <= '9'; }

inline CeTag ceTagParse(const char *t) {
  CeTag r = {false, {0, 0, 0, 0, 0, 0}, 0, false, 0};
  if (!t || t[0] != 'v' || !ceIsDigit(t[1])) return r;
  const char *p = t + 1;
  while (ceIsDigit(*p) && r.count < 6) {
    int v = 0;
    while (ceIsDigit(*p)) v = v * 10 + (*p++ - '0');
    r.num[r.count++] = v;
    if (*p == '.' && ceIsDigit(p[1])) p++;
    else break;
  }
  if (p[0] == '-' && p[1] == 'b' && p[2] == 'e' && p[3] == 't' && p[4] == 'a') {
    r.beta = true;
    p += 5;
    if (*p == '.' || *p == '-') { if (ceIsDigit(p[1])) p++; }
    while (ceIsDigit(*p)) r.betaN = r.betaN * 10 + (*p++ - '0');
  }
  r.ok = true;
  return r;
}

// <0, 0, >0 like strcmp. Not a tag (e.g. "dev") is older than any tag.
inline int ceTagCompare(const char *a, const char *b) {
  CeTag x = ceTagParse(a), y = ceTagParse(b);
  if (!x.ok || !y.ok) return (int)x.ok - (int)y.ok;
  int n = x.count > y.count ? x.count : y.count;
  for (int i = 0; i < n; i++) {
    int u = i < x.count ? x.num[i] : -1, v = i < y.count ? y.num[i] : -1;   // a prefix is older
    if (u != v) return u < v ? -1 : 1;
  }
  if (x.beta != y.beta) return x.beta ? -1 : 1;                             // same number: stable wins
  if (x.betaN != y.betaN) return x.betaN < y.betaN ? -1 : 1;
  return 0;
}

inline bool ceTagIsBeta(const char *t) { return ceTagParse(t).beta; }

// Is the release tag `latest` newer than this build's version `current`?
inline bool ceTagNewer(const char *latest, const char *current) {
  if (!ceTagParse(latest).ok) return false;
  return ceTagCompare(latest, current) > 0;
}

// LiPo state of charge from the voltage under load (hotspot ~150 mA). A LiPo is not linear: flat in
// the middle, steep at both ends. Approximate discharge curve, interpolated between the points.
// fullV = the voltage this unit reads when full, on battery (learned after a long charge, see
// tft_display.cpp); the curve is stretched so that this voltage is 100 %. 0 = not learned: 4.15 V.
// A full cell reads less than 4.2 V right after unplugging (load sag, charger cut-off, ADC and divider
// tolerance), so a fixed 100 % point showed "86 %" on a freshly charged unit.
static const float BAT_EMPTY_V = 3.30f, BAT_FULL_V = 4.15f;
static const float BAT_FULL_MIN = 3.95f, BAT_FULL_MAX = 4.25f;     // plausible learned full voltages
inline int batteryPercentCurve(float volts, float fullV) {
  static const float V[]   = {3.30f, 3.45f, 3.55f, 3.65f, 3.73f, 3.80f, 3.87f, 3.95f, 4.05f, 4.15f};
  static const int   PCT[] = {0,     4,     10,    22,    38,    52,    65,    78,    90,    100};
  const int N = sizeof(PCT) / sizeof(PCT[0]);
  if (fullV >= BAT_FULL_MIN && fullV <= BAT_FULL_MAX && volts > BAT_EMPTY_V)
    volts = BAT_EMPTY_V + (volts - BAT_EMPTY_V) * (BAT_FULL_V - BAT_EMPTY_V) / (fullV - BAT_EMPTY_V);
  if (volts <= V[0]) return 0;
  if (volts >= V[N - 1]) return 100;
  for (int i = 1; i < N; i++) {
    if (volts < V[i])
      return PCT[i - 1] + (int)((volts - V[i - 1]) / (V[i] - V[i - 1]) * (PCT[i] - PCT[i - 1]));
  }
  return 100;
}

// Battery runtime estimate in minutes from the drain since USB was unplugged; -1 = not enough data
// yet (at least 10 minutes and 2 % used).
inline int batteryEstimateMin(float pctNow, float pctAtUnplug, float minutesOnBattery) {
  float used = pctAtUnplug - pctNow;
  if (minutesOnBattery < 10 || used < 2 || pctNow <= 0) return pctNow <= 0 && minutesOnBattery >= 10 ? 0 : -1;
  return (int)(pctNow / (used / minutesOnBattery));
}
