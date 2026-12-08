/*
 * system_profiles.h - Configuration profiles (network + radio settings), switchable from the knob
 *
 * A pocket hotspot moves between places and networks. A profile is a snapshot of exactly the
 * network/radio settings (DMR network or ESP-NOW relay, master + fallback, port, password, options
 * (RPTO), hotspot ID suffix (ESSID), RX/TX frequency, colour code, RF power, favourite talkgroups,
 * "one TG at a time" and a talkgroup linked after loading). Not in a profile: Wi-Fi networks, web
 * login, screen, language, Telegram, MQTT and the other services. Requested by users (like the
 * profile manager of WPSD).
 *
 * Storage: /profiles/<n>.json on LittleFS (no password in the file), the DMR passwords in the NVS
 * namespace "profiles" (keys pw<n>), like the main settings. Loading applies the settings, saves them
 * as the current ones and logs in to the network again without a restart (a restart only when the
 * DMR source changes between network and ESP-NOW relay).
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <Arduino.h>
#include "src/system/profile_logic.h"   // PROFILE_MAX, PROFILE_NAME_MAX

struct ProfileSummary {
  bool used = false;
  String name;
  bool espnow = false;
  String network;          // "BrandMeister", "TGIF", ... (from the master host name)
  String server;
  uint32_t rx = 0, tx = 0;
  uint8_t cc = 0;
  uint32_t tg = 0;         // linked after loading, 0 = none
  int favCount = 0;
  bool single = false;
  bool hasPassword = false;   // a password is stored (never the password itself)
};

enum ProfileResult : uint8_t {
  PROF_OK,             // applied, reconnecting
  PROF_RESTART,        // applied and saved, a restart is needed (DMR source changed): profileRestartSoon()
  PROF_EMPTY,          // no such profile
  PROF_INVALID,        // file unreadable or settings out of range
  PROF_ERROR,          // storage error
};

// Profile numbers are 1..PROFILE_MAX everywhere (console, web, screen).
int  profileCount();
int  profileActive();                                   // last loaded or saved, 0 = none
int  profileFirstFree();                                // 0 = all in use
bool profileSummary(int n, ProfileSummary &out);        // false = empty slot
bool profileSaveCurrent(int n, const String &name);     // name "" = keep the old one / "Profile N"
ProfileResult profileLoad(int n);                       // apply + save as current + reconnect
bool profileRename(int n, const String &name);
bool profileDelete(int n);
// Next profile (wraps), for the radio remote control: false when fewer than 2 profiles exist.
// Restarts by itself when the next profile needs it.
bool profileNext();
// Restart after `ms` (lets a web reply or a screen message go out first)
void profileRestartSoon(uint32_t ms = 1500);
// Human text for a result (log, console, web)
const char *profileResultText(ProfileResult r);
