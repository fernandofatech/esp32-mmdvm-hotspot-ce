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
static const float BAT_FULL_V = 4.15f;                    // the curve's 100 % point
inline int batteryPercentCurve(float volts) {
  static const float V[]   = {3.30f, 3.45f, 3.55f, 3.65f, 3.73f, 3.80f, 3.87f, 3.95f, 4.05f, 4.15f};
  static const int   PCT[] = {0,     4,     10,    22,    38,    52,    65,    78,    90,    100};
  const int N = sizeof(PCT) / sizeof(PCT[0]);
  if (volts <= V[0]) return 0;
  if (volts >= V[N - 1]) return 100;
  for (int i = 1; i < N; i++) {
    if (volts < V[i])
      return PCT[i - 1] + (int)((volts - V[i - 1]) / (V[i] - V[i - 1]) * (PCT[i] - PCT[i - 1]));
  }
  return 100;
}

// Battery calibration: one factor per unit, volts = ADC reading x factor (the ESP32 ADC and the 1:2
// divider read a few % off, so a full cell read 85-86 %). Same storage as the original firmware
// (NVS "hwcal"/"bat_cal"), so a unit keeps its calibration when it moves between the two. Three ways
// to get it, and where it came from is kept ("bat_src"):
//   FULL   "Battery is full" (menu, web, console): the reading of a full cell becomes 4.15 V
//   AUTO   the same measurement, done by itself after a long charge; refined at each one (average)
//   METER  a multimeter reading of the cell: exact, so the automatic one never overrides it
// Numbers and names as in the original firmware (hwcal/bat_src: 1 by hand, 2 learned, 3 measured).
enum { BATCAL_SRC_NONE = 0, BATCAL_SRC_FULL = 1, BATCAL_SRC_AUTO = 2, BATCAL_SRC_METER = 3 };
static const float BATCAL_FULL_MIN = 0.97f, BATCAL_FULL_MAX = 1.06f;      // a full cell: else not full
static const float BATCAL_METER_MIN = 0.90f, BATCAL_METER_MAX = 1.10f;    // multimeter: wider
inline const char *batCalSrcName(int src) {
  static const char *const N[] = {"none", "by hand", "learned", "measured"};
  return src >= 0 && src <= 3 ? N[src] : N[0];
}
// Factor from the average raw reading of a full cell on battery; 0 = refused (not full, or USB in)
inline float batCalFromFull(float rawAvg) {
  if (rawAvg <= 0) return 0;
  float f = BAT_FULL_V / rawAvg;
  return f >= BATCAL_FULL_MIN && f <= BATCAL_FULL_MAX ? f : 0;
}
// Factor from a multimeter reading and the raw reading at the same moment; 0 = refused
inline float batCalFromMeter(float meterV, float rawV) {
  if (meterV < 3.0f || meterV > 4.35f || rawV <= 0) return 0;
  float f = meterV / rawV;
  return f >= BATCAL_METER_MIN && f <= BATCAL_METER_MAX ? f : 0;
}
// New measurement (newF from source newSrc) on top of the stored one. false = keep the stored one.
inline bool batCalMerge(float oldF, int oldSrc, float newF, int newSrc, float &out) {
  if (newF <= 0) return false;
  if (newSrc == BATCAL_SRC_AUTO) {
    if (oldSrc == BATCAL_SRC_METER) return false;                       // the multimeter wins
    if (oldSrc == BATCAL_SRC_AUTO || oldSrc == BATCAL_SRC_FULL) { out = (oldF + newF) / 2; return true; }
  }
  out = newF;                                                           // first one, button or meter
  return true;
}

// Empty cell: after BAT_LOW_READINGS readings in a row under BAT_CUTOFF_V, on battery, the hotspot
// shuts down (deep sleep, a button wakes it) instead of running the cell flat into a reboot loop.
// Consecutive only, as Meshtastic does (Power.cpp updateLowVoltageCounter): one stray low reading,
// USB or no cell resets the count. Readings arrive every 2 s and are held while the modem transmits.
// Under BAT_ABSENT_V there is no cell at all (bare board on USB): no %, no warnings, no shutdown.
static const float BAT_CUTOFF_V = 3.30f;                // the curve's 0 % point
static const float BAT_ABSENT_V = 2.60f;
static const unsigned BAT_LOW_READINGS = 10;
inline bool batteryLowCount(unsigned &count, bool present, bool usb, float volts) {
  if (!present || usb || volts >= BAT_CUTOFF_V) { count = 0; return false; }
  if (count < 255) count++;
  return count >= BAT_LOW_READINGS;
}

// esp_reset_reason() as a word for the log and status ("brownout" = the supply dipped: a weak cell
// under TX). Numbers as in esp_system.h.
inline const char *resetReasonName(int r) {
  static const char *N[] = {"unknown", "power-on", "external", "software", "panic", "interrupt watchdog",
                            "task watchdog", "watchdog", "deep sleep", "brownout", "sdio", "usb", "jtag",
                            "efuse", "power glitch", "cpu lockup"};
  return r >= 0 && r < (int)(sizeof(N) / sizeof(N[0])) ? N[r] : "unknown";
}

// Battery runtime estimate in minutes from the drain since USB was unplugged; -1 = not enough data
// yet (at least 10 minutes and 2 % used).
inline int batteryEstimateMin(float pctNow, float pctAtUnplug, float minutesOnBattery) {
  float used = pctAtUnplug - pctNow;
  if (minutesOnBattery < 10 || used < 2 || pctNow <= 0) return pctNow <= 0 && minutesOnBattery >= 10 ? 0 : -1;
  return (int)(pctNow / (used / minutesOnBattery));
}

// Version the hotspot reports to the DMR network (RPTC "Version", 40 chars), shown as "Firmware" in the
// BrandMeister device list: the release date as the other MMDVM firmwares do (yyyymmdd_...), the
// edition and the build of that day. v2026.12.11.13 -> "20261211_ESP32_CE_13", BrandMeister Edition
// "20261211_ESP32_CE_BM_13", a beta adds "_BETA", a local build (not a tag) "<build date>_ESP32_CE_DEV".
// It must start with the date: BrandMeister refuses the config (NAK) for "dev_ESP32_CE".
// Until 11/12/2026 the CE sent the upstream constant "20261206_ESP32_BETA" on every version.
#include <cstdio>
// buildDate: __DATE__ ("Dec 11 2026"), for a build that is not a release
inline void ceFirmwareId(const char *tag, bool bmEdition, const char *buildDate, char *out, unsigned size) {
  CeTag t = ceTagParse(tag);
  const char *ed = bmEdition ? "CE_BM" : "CE";
  if (!t.ok || t.count < 3) {
    static const char *mon = "JanFebMarAprMayJunJulAugSepOctNovDec";
    int m = 0, d = 0, y = 0;
    for (int i = 0; i < 12 && buildDate; i++)
      if (buildDate[0] == mon[i * 3] && buildDate[1] == mon[i * 3 + 1] && buildDate[2] == mon[i * 3 + 2]) m = i + 1;
    if (buildDate && m) sscanf(buildDate + 4, "%d %d", &d, &y);
    snprintf(out, size, "%04d%02d%02d_ESP32_%s_DEV", y, m, d, ed);
    return;
  }
  int n = snprintf(out, size, "%04d%02d%02d_ESP32_%s", t.num[0], t.num[1], t.num[2], ed);
  if (n > 0 && (unsigned)n < size && t.count >= 4) n += snprintf(out + n, size - n, "_%d", t.num[3]);
  if (n > 0 && (unsigned)n < size && t.beta) snprintf(out + n, size - n, "_BETA");
}
