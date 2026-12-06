/*
 * ce_logic.h - Small pure helpers of the Community Edition (no Arduino), tested on the host (test/)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <string.h>

// Is the release tag `latest` newer than this build's version `current`?
// Tags look like v2026.12.07 or v2026.12.07.2 (same shape: plain string order works, and a tag that
// is a prefix of another is older). Builds from main carry "-<n>-g<hash>" after their tag: only a
// newer tag is an update. A local build ("dev") takes any release.
inline bool ceTagNewer(const char *latest, const char *current) {
  if (!latest || latest[0] != 'v') return false;
  if (!current || current[0] != 'v') return true;
  char cur[48];
  strncpy(cur, current, sizeof(cur) - 1);
  cur[sizeof(cur) - 1] = 0;
  char *dash = strchr(cur, '-');
  if (dash) *dash = 0;
  return strcmp(latest, cur) > 0;
}

// Battery runtime estimate in minutes from the drain since USB was unplugged; -1 = not enough data
// yet (at least 10 minutes and 2 % used).
inline int batteryEstimateMin(float pctNow, float pctAtUnplug, float minutesOnBattery) {
  float used = pctAtUnplug - pctNow;
  if (minutesOnBattery < 10 || used < 2 || pctNow <= 0) return pctNow <= 0 && minutesOnBattery >= 10 ? 0 : -1;
  return (int)(pctNow / (used / minutesOnBattery));
}
