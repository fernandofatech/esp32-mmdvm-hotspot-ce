/*
 * profile_logic.h - Configuration profiles: the pure part (no Arduino), tested on the host (test/)
 *
 * A profile is a snapshot of the network and radio settings of the hotspot, so a pocket hotspot that
 * moves between places switches network, frequency and talkgroups in one go (like the profile manager
 * of WPSD). Stored as one small flat JSON object per profile (system_profiles.cpp keeps the files and
 * the passwords). The DMR password is NOT in this structure: it stays in NVS.
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#define PROFILE_MAX 5            // profiles 1..PROFILE_MAX
#define PROFILE_NAME_MAX 16      // characters (UTF-8 code points)

struct ProfileData {
  std::string name;
  bool espnow = false;           // NVS dmr_srv_espnow: ESP-NOW relay instead of a network
  std::string server;            // dmr_server
  std::string server2;           // dmr_srv2 (fallback master, "" = none)
  uint32_t port = 62031;         // dmr_port
  uint32_t lport = 62031;        // dmr_lport
  std::string options;           // dmr_opts (RPTO)
  uint32_t essid = 0;            // dmr_ssid: hotspot ID suffix 0-99
  uint32_t rx = 0, tx = 0;       // dmr_rx_freq, dmr_tx_freq (Hz)
  uint32_t cc = 1;               // dmr_color_code
  uint32_t power = 100;          // dmr_rf_power
  bool single = false;           // dmr_single: one talkgroup at a time
  std::string favs;              // tg_favs: "91=World-wide;724=Brazil"
  uint32_t tg = 0;               // talkgroup linked after loading (0 = none)
  std::string xlx;               // xlx_num: XLX reflector "950" instead of the master ("" = none)
  std::string xlxmod = "A";      // xlx_mod: its module
  std::string xlxhost;           // xlx_host: its address when the profile was saved
};

// ---- small helpers ------------------------------------------------------------------------------
inline void profileJsonEscape(std::string &out, const std::string &s) {
  out += '"';
  for (unsigned char c : s) {
    if (c == '"' || c == '\\') { out += '\\'; out += (char)c; }
    else if (c == '\n') out += "\\n";
    else if (c == '\t') out += "\\t";
    else if (c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); out += b; }
    else out += (char)c;
  }
  out += '"';
}

// Name: trimmed, control characters dropped, at most PROFILE_NAME_MAX characters (UTF-8 aware)
inline std::string profileCleanName(const std::string &in) {
  std::string s;
  for (unsigned char c : in) if (c >= 0x20 && c != 0x7F) s += (char)c;
  size_t a = s.find_first_not_of(' '), b = s.find_last_not_of(' ');
  if (a == std::string::npos) return "";
  s = s.substr(a, b - a + 1);
  size_t i = 0;
  int chars = 0;
  while (i < s.size() && chars < PROFILE_NAME_MAX) {
    unsigned char c = s[i];
    size_t len = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 1;
    if (i + len > s.size()) break;
    i += len;
    chars++;
  }
  s.resize(i);
  b = s.find_last_not_of(' ');
  s.resize(b == std::string::npos ? 0 : b + 1);
  return s;
}

inline std::string profileDefaultName(int n) { return "Profile " + std::to_string(n); }

// ---- serialisation ------------------------------------------------------------------------------
inline std::string profileToJson(const ProfileData &p) {
  std::string j = "{\"v\":1,\"name\":";
  profileJsonEscape(j, p.name);
  j += ",\"espnow\":"; j += p.espnow ? "true" : "false";
  j += ",\"server\":"; profileJsonEscape(j, p.server);
  j += ",\"server2\":"; profileJsonEscape(j, p.server2);
  j += ",\"port\":" + std::to_string(p.port);
  j += ",\"lport\":" + std::to_string(p.lport);
  j += ",\"options\":"; profileJsonEscape(j, p.options);
  j += ",\"essid\":" + std::to_string(p.essid);
  j += ",\"rx\":" + std::to_string(p.rx);
  j += ",\"tx\":" + std::to_string(p.tx);
  j += ",\"cc\":" + std::to_string(p.cc);
  j += ",\"power\":" + std::to_string(p.power);
  j += ",\"single\":"; j += p.single ? "true" : "false";
  j += ",\"favs\":"; profileJsonEscape(j, p.favs);
  j += ",\"tg\":" + std::to_string(p.tg);
  if (!p.xlx.empty()) {
    j += ",\"xlx\":"; profileJsonEscape(j, p.xlx);
    j += ",\"xlxmod\":"; profileJsonEscape(j, p.xlxmod);
    j += ",\"xlxhost\":"; profileJsonEscape(j, p.xlxhost);
  }
  j += "}";
  return j;
}

// Flat JSON object reader: strings, unsigned numbers, true/false. Unknown keys are ignored, missing
// ones keep their defaults. Returns false on malformed input.
inline bool profileFromJson(const char *s, ProfileData &p) {
  if (!s) return false;
  p = ProfileData();
  auto ws = [&]() { while (*s == ' ' || *s == '\n' || *s == '\r' || *s == '\t') s++; };
  auto str = [&](std::string &out) -> bool {
    if (*s != '"') return false;
    s++;
    out.clear();
    while (*s && *s != '"') {
      if (*s == '\\') {
        s++;
        switch (*s) {
          case 'n': out += '\n'; break;
          case 't': out += '\t'; break;
          case 'r': out += '\r'; break;
          case 'b': out += '\b'; break;
          case 'f': out += '\f'; break;
          case 'u': {
            char h[5] = {0};
            for (int i = 0; i < 4; i++) { if (!s[1 + i]) return false; h[i] = s[1 + i]; }
            unsigned cp = (unsigned)strtoul(h, nullptr, 16);
            s += 4;
            if (cp < 0x80) out += (char)cp;
            else if (cp < 0x800) { out += (char)(0xC0 | (cp >> 6)); out += (char)(0x80 | (cp & 0x3F)); }
            else { out += (char)(0xE0 | (cp >> 12)); out += (char)(0x80 | ((cp >> 6) & 0x3F)); out += (char)(0x80 | (cp & 0x3F)); }
            break;
          }
          case 0: return false;
          default: out += *s;           // \" \\ \/
        }
        s++;
      } else {
        out += *s++;
      }
    }
    if (*s != '"') return false;
    s++;
    return true;
  };
  ws();
  if (*s != '{') return false;
  s++;
  ws();
  if (*s == '}') return true;
  while (true) {
    ws();
    std::string key;
    if (!str(key)) return false;
    ws();
    if (*s != ':') return false;
    s++;
    ws();
    std::string sv;
    uint32_t nv = 0;
    int kind;                            // 0 string, 1 number, 2 bool
    bool bv = false;
    if (*s == '"') { if (!str(sv)) return false; kind = 0; }
    else if (*s >= '0' && *s <= '9') { char *e; nv = (uint32_t)strtoul(s, &e, 10); s = e; kind = 1; }
    else if (!strncmp(s, "true", 4)) { bv = true; s += 4; kind = 2; }
    else if (!strncmp(s, "false", 5)) { s += 5; kind = 2; }
    else return false;
    if (kind == 0) {
      if (key == "name") p.name = sv;
      else if (key == "server") p.server = sv;
      else if (key == "server2") p.server2 = sv;
      else if (key == "options") p.options = sv;
      else if (key == "favs") p.favs = sv;
      else if (key == "xlx") p.xlx = sv;
      else if (key == "xlxmod") p.xlxmod = sv;
      else if (key == "xlxhost") p.xlxhost = sv;
    } else if (kind == 1) {
      if (key == "port") p.port = nv;
      else if (key == "lport") p.lport = nv;
      else if (key == "essid") p.essid = nv;
      else if (key == "rx") p.rx = nv;
      else if (key == "tx") p.tx = nv;
      else if (key == "cc") p.cc = nv;
      else if (key == "power") p.power = nv;
      else if (key == "tg") p.tg = nv;
    } else {
      if (key == "espnow") p.espnow = bv;
      else if (key == "single") p.single = bv;
    }
    ws();
    if (*s == ',') { s++; continue; }
    if (*s == '}') return true;
    return false;
  }
}

// Usable settings? (the same limits as the web settings pages)
inline bool profileValid(const ProfileData &p) {
  if (!p.espnow && p.server.empty()) return false;
  if (p.port < 1 || p.port > 65535 || p.lport > 65535) return false;
  if (p.essid > 99 || p.cc > 15 || p.power > 255 || p.tg > 16776415) return false;
  if (p.rx < 100000000UL || p.tx < 100000000UL) return false;
  if (!p.xlx.empty() && (p.xlx.size() != 3 || p.xlxmod.size() != 1 || p.xlxmod[0] < 'A' || p.xlxmod[0] > 'Z' ||
                         p.xlxhost.size() > 15)) return false;
  return true;
}

// Next profile after `active` (1..PROFILE_MAX, wraps), among the used ones; -1 when fewer than 2 exist.
// used[i] is profile i+1. With no active profile the first one is taken.
inline int profileNextIndex(const bool used[PROFILE_MAX], int active) {
  int count = 0;
  for (int i = 0; i < PROFILE_MAX; i++) count += used[i] ? 1 : 0;
  if (count < 2) return -1;
  int start = (active >= 1 && active <= PROFILE_MAX) ? active : 0;
  for (int k = 1; k <= PROFILE_MAX; k++) {
    int n = (start + k - 1) % PROFILE_MAX + 1;
    if (used[n - 1] && n != active) return n;
  }
  return -1;
}

// Number of favourites in a "91=World-wide;724=Brazil" list
inline int profileFavCount(const std::string &favs) {
  int n = 0;
  size_t i = 0;
  while (i < favs.size()) {
    size_t e = favs.find(';', i);
    if (e == std::string::npos) e = favs.size();
    if (e > i && favs[i] >= '0' && favs[i] <= '9') n++;
    i = e + 1;
  }
  return n;
}
