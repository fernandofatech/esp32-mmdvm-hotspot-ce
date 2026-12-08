/*
 * rfcmd_logic.h - Pure helpers for frequency calibration and remote commands from the radio
 *                 (no Arduino), tested on the host (test/test_rfcmd.cpp)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// ===== Remote commands: a private call from the user's own radio to one of these IDs =====
// Picked well away from the usual service IDs (9990 parrot, 4000 unlink, 4001-4026 reflectors,
// 9 local, 310997 etc.): 999001..999005 is not a valid DMR user ID (those have 7 digits) nor a
// talkgroup any network uses.
enum RfCmd : uint32_t {
  RFCMD_NONE       = 0,
  RFCMD_RESTART    = 999001,   // restart the hotspot
  RFCMD_PROFILE    = 999002,   // next profile (only when the firmware has profiles)
  RFCMD_RECONNECT  = 999003,   // log in to the DMR network again
  RFCMD_CW_IP      = 999004,   // send the IP address in CW on the hotspot frequency
  RFCMD_SINGLE_TG  = 999005,   // toggle "one talkgroup at a time"
};

// Which command does this RF call carry? RFCMD_NONE = an ordinary call (forward it as usual).
// Only a private call (not a group call), only from the hotspot owner's own DMR ID (the 7-digit ID,
// not someone else's radio that happens to be in range), and only when the option is on.
inline uint32_t rfCmdFor(bool enabled, uint32_t src, uint32_t ownId, uint32_t dst, bool groupCall) {
  if (!enabled || groupCall || ownId == 0 || src != ownId) return RFCMD_NONE;
  switch (dst) {
    case RFCMD_RESTART: case RFCMD_PROFILE: case RFCMD_RECONNECT: case RFCMD_CW_IP: case RFCMD_SINGLE_TG:
      return dst;
    default:
      return RFCMD_NONE;
  }
}

// IP address as CW text: digits and dots, both in the MMDVM_HS CW table (anything else is skipped
// by the modem). Returns the length written, 0 when the address is empty or does not fit.
inline size_t rfCmdCwIpText(const char *ip, char *out, size_t outSize) {
  if (!ip || !out || outSize < 2) return 0;
  size_t n = 0;
  for (const char *p = ip; *p; p++) {
    char c = *p;
    if (!((c >= '0' && c <= '9') || c == '.')) continue;
    if (n + 1 >= outSize) { out[0] = 0; return 0; }
    out[n++] = c;
  }
  out[n] = 0;
  return n;
}

// ===== Calibration (knob screen) =====
// Turning the knob moves the offset by 25 Hz; three or more detents within 400 ms (a quick spin)
// move it by 100 Hz. Kept inside the range the web page accepts.
static const int32_t CALIB_STEP_FINE = 25;
static const int32_t CALIB_STEP_FAST = 100;
static const int32_t CALIB_LIMIT = 100000;

inline int32_t calibStep(uint8_t detentsIn400ms) {
  return detentsIn400ms >= 3 ? CALIB_STEP_FAST : CALIB_STEP_FINE;
}

inline int32_t calibClamp(int64_t hz) {
  if (hz > CALIB_LIMIT) return CALIB_LIMIT;
  if (hz < -CALIB_LIMIT) return -CALIB_LIMIT;
  return (int32_t)hz;
}

// New TX offset when the RX offset changes during calibration. Same crystal for RX and TX on the
// MMDVM_HS boards, so by default TX moves by the same amount (any difference set on purpose stays).
inline int32_t calibTxFollow(bool follow, int32_t txStart, int32_t rxStart, int32_t rxNow) {
  if (!follow) return txStart;
  return calibClamp((int64_t)txStart + ((int64_t)rxNow - rxStart));
}

// BER colour band: 0 = good (< 1 %), 1 = fair (< 3 %), 2 = bad; -1 = nothing measured.
inline int berLevel(float berPercent) {
  if (berPercent < 0) return -1;
  return berPercent < 1.0f ? 0 : berPercent < 3.0f ? 1 : 2;
}
