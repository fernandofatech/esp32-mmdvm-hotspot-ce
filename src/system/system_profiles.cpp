/*
 * system_profiles.cpp - Configuration profiles (see system_profiles.h)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include "src/system/system_profiles.h"
#include "src/system/system_logger.h"
#include "src/system/system_modem.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/boards/board.h"
#include <LittleFS.h>
#include <Preferences.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
#endif

// The settings a profile holds (NVS keys in brackets, loaded/saved by the .ino)
extern bool     dmrServerEspNow;   // dmr_srv_espnow
extern String   dmrServer;         // dmr_server
extern String   dmrServer2;        // dmr_srv2
extern uint16_t dmrPort;           // dmr_port
extern uint16_t dmrLocalPort;      // dmr_lport
extern String   dmrPassword;       // dmr_pass (kept in NVS namespace "profiles", never in the file)
extern String   dmrOptions;        // dmr_opts
extern uint8_t  userDmrSsid;       // dmr_ssid
extern uint32_t dmrRxFreq;         // dmr_rx_freq
extern uint32_t dmrTxFreq;         // dmr_tx_freq
extern uint8_t  dmrColorCode;      // dmr_color_code
extern uint8_t  dmrRfPower;        // dmr_rf_power
// dmrSingleTg (dmr_single), favourites (tg_favs), dmrLinkedTg: mmdvm_dmr.h
extern void saveSettings();

static const char *PROFILE_DIR = "/profiles";
static const char *PROFILE_NVS = "profiles";

static SemaphoreHandle_t profMutex = nullptr;
static portMUX_TYPE profMux = portMUX_INITIALIZER_UNLOCKED;

namespace {
struct Lock {
  Lock() {
    if (!profMutex) {
      portENTER_CRITICAL(&profMux);
      if (!profMutex) profMutex = xSemaphoreCreateMutex();
      portEXIT_CRITICAL(&profMux);
    }
    xSemaphoreTake(profMutex, portMAX_DELAY);
  }
  ~Lock() { xSemaphoreGive(profMutex); }
};
}

static bool validNumber(int n) { return n >= 1 && n <= PROFILE_MAX; }
static String profilePath(int n) { return String(PROFILE_DIR) + "/" + String(n) + ".json"; }

static bool readProfile(int n, ProfileData &p) {
  if (!validNumber(n)) return false;
  File f = LittleFS.open(profilePath(n), "r");
  if (!f) return false;
  String body = f.readString();
  f.close();
  return profileFromJson(body.c_str(), p);
}

static bool existsProfile(int n) { return validNumber(n) && LittleFS.exists(profilePath(n)); }

static bool writeProfile(int n, const ProfileData &p) {
  if (!LittleFS.exists(PROFILE_DIR)) LittleFS.mkdir(PROFILE_DIR);
  File f = LittleFS.open(profilePath(n), "w");
  if (!f) return false;
  std::string j = profileToJson(p);
  size_t w = f.write((const uint8_t *)j.data(), j.size());
  f.close();
  return w == j.size();
}

static int activeGet() {
  Preferences pr;
  if (!pr.begin(PROFILE_NVS, true)) return 0;
  int a = pr.getUChar("active", 0);
  pr.end();
  return validNumber(a) ? a : 0;
}

static void activeSet(int n) {
  Preferences pr;
  if (!pr.begin(PROFILE_NVS, false)) return;
  pr.putUChar("active", (uint8_t)n);
  pr.end();
}

static String pwKey(int n) { return "pw" + String(n); }

static void passwordSave(int n, const String &pw) {
  Preferences pr;
  if (!pr.begin(PROFILE_NVS, false)) return;
  if (pw.length()) pr.putString(pwKey(n).c_str(), pw);
  else pr.remove(pwKey(n).c_str());
  pr.end();
}

// false = none stored (the current password is kept when loading)
static bool passwordGet(int n, String &pw) {
  Preferences pr;
  if (!pr.begin(PROFILE_NVS, true)) return false;
  bool has = pr.isKey(pwKey(n).c_str());
  if (has) pw = pr.getString(pwKey(n).c_str(), "");
  pr.end();
  return has && pw.length();
}

static void passwordRemove(int n) {
  Preferences pr;
  if (!pr.begin(PROFILE_NVS, false)) return;
  pr.remove(pwKey(n).c_str());
  pr.end();
}

static ProfileData currentSettings() {
  ProfileData p;
  p.espnow = dmrServerEspNow;
  p.server = dmrServer.c_str();
  p.server2 = dmrServer2.c_str();
  p.port = dmrPort;
  p.lport = dmrLocalPort;
  p.options = dmrOptions.c_str();
  p.essid = userDmrSsid;
  p.rx = dmrRxFreq;
  p.tx = dmrTxFreq;
  p.cc = dmrColorCode;
  p.power = dmrRfPower;
  p.single = dmrSingleTg;
  p.favs = dmrFavoritesToString().c_str();
  p.tg = dmrLinkedTg[2];     // the talkgroup linked from the hotspot now comes back after loading
  if (dmrXlx.num[0]) {       // XLX reflector instead of the master (the master settings stay in the profile)
    p.xlx = dmrXlx.num;
    p.xlxmod = std::string(1, dmrXlx.module);
    p.xlxhost = dmrXlx.host;
  }
  return p;
}

// ---- public -------------------------------------------------------------------------------------
int profileCount() {
  Lock l;
  int c = 0;
  for (int n = 1; n <= PROFILE_MAX; n++) c += existsProfile(n) ? 1 : 0;
  return c;
}

int profileActive() {
  Lock l;
  int a = activeGet();
  return existsProfile(a) ? a : 0;
}

int profileFirstFree() {
  Lock l;
  for (int n = 1; n <= PROFILE_MAX; n++) if (!existsProfile(n)) return n;
  return 0;
}

bool profileSummary(int n, ProfileSummary &out) {
  Lock l;
  out = ProfileSummary();
  ProfileData p;
  if (!existsProfile(n) || !readProfile(n, p)) return false;
  out.used = true;
  out.name = p.name.c_str();
  out.espnow = p.espnow;
  out.server = p.server.c_str();
  out.network = p.espnow ? String("ESP-NOW") : p.xlx.empty() ? dmrNetworkName(out.server) : "XLX" + String(p.xlx.c_str());
  out.rx = p.rx;
  out.tx = p.tx;
  out.cc = p.cc;
  out.tg = p.tg;
  out.favCount = profileFavCount(p.favs);
  out.single = p.single;
  String pw;
  out.hasPassword = passwordGet(n, pw);
  return true;
}

bool profileSaveCurrent(int n, const String &name) {
  Lock l;
  if (!validNumber(n)) return false;
  ProfileData p = currentSettings();
  std::string nm = profileCleanName(name.c_str());
  if (nm.empty()) {                               // keep the old name, else "Profile N"
    ProfileData old;
    if (existsProfile(n) && readProfile(n, old) && !old.name.empty()) nm = old.name;
    else nm = profileDefaultName(n);
  }
  p.name = nm;
  if (!writeProfile(n, p)) {
    addLogMessage("[Profiles] ERROR: could not write profile " + String(n) + " (LittleFS)");
    return false;
  }
  passwordSave(n, dmrPassword);
  activeSet(n);
  addLogMessage("[Profiles] Saved current settings as profile " + String(n) + " '" + String(nm.c_str()) + "'");
  return true;
}

static ProfileResult loadLocked(int n) {
  if (!existsProfile(n)) return PROF_EMPTY;
  ProfileData p;
  if (!readProfile(n, p) || !profileValid(p)) {
    addLogMessage("[Profiles] Profile " + String(n) + " is unreadable or out of range: not loaded");
    return PROF_INVALID;
  }
  bool sourceChanged = p.espnow != dmrServerEspNow;
  bool radioChanged = p.rx != dmrRxFreq || p.tx != dmrTxFreq || p.cc != dmrColorCode || p.power != dmrRfPower;

  dmrServerEspNow = p.espnow;
  if (!p.espnow) dmrServer = p.server.c_str();      // relay profiles keep the last network fields
  dmrServer2 = p.server2.c_str();
  dmrPort = p.port;
  dmrLocalPort = p.lport;
  dmrOptions = p.options.c_str();
  String pw;
  if (passwordGet(n, pw)) dmrPassword = pw;          // none stored (e.g. NVS erased): keep the current one
  userDmrSsid = p.essid;
  dmrRxFreq = p.rx;
  dmrTxFreq = p.tx;
  dmrColorCode = p.cc;
  dmrRfPower = p.power;
  dmrSingleTg = p.single;
  dmrFavoritesFromString(String(p.favs.c_str()));
  bool sameXlx = !strcmp(dmrXlx.num, p.xlx.c_str());
  strlcpy(dmrXlx.num, p.xlx.c_str(), sizeof(dmrXlx.num));      // "" = the master above
  if (!p.xlx.empty()) {
    dmrXlx.module = p.xlxmod[0];
    if (!sameXlx || !p.xlxhost.empty()) strlcpy(dmrXlx.host, p.xlxhost.c_str(), sizeof(dmrXlx.host));
  }
  saveSettings();
  activeSet(n);
  addLogMessage("[Profiles] Loaded profile " + String(n) + " '" + String(p.name.c_str()) + "': " +
                (p.espnow ? String("ESP-NOW relay") : !p.xlx.empty() ? "XLX" + String(p.xlx.c_str()) + " " + p.xlxmod.c_str()
                                                     : dmrNetworkName(dmrServer) + " (" + dmrServer + ")") +
                ", RX " + String(p.rx) + " TX " + String(p.tx) + " CC " + String(p.cc));
  if (sourceChanged) return PROF_RESTART;
  if (radioChanged) modemRadioReapplyRequested = true;
  if (!p.espnow) dmrRequestReconnect(p.tg);
  return PROF_OK;
}

ProfileResult profileLoad(int n) {
  Lock l;
  ProfileResult r = loadLocked(n);
#if BOARD_HAS_TFT
  if (r == PROF_OK || r == PROF_RESTART) {
    static char line[40];
    ProfileData p;
    snprintf(line, sizeof(line), "%d %s", n, readProfile(n, p) ? p.name.c_str() : "");
    tftNotify(TFT_N("PROFILE"), line, r == PROF_RESTART ? TFT_N("Restarting...") : TFT_N("Reconnecting..."), 3000);
  }
#endif
  return r;
}

bool profileRename(int n, const String &name) {
  Lock l;
  ProfileData p;
  if (!existsProfile(n) || !readProfile(n, p)) return false;
  std::string nm = profileCleanName(name.c_str());
  if (nm.empty()) return false;
  p.name = nm;
  if (!writeProfile(n, p)) return false;
  addLogMessage("[Profiles] Profile " + String(n) + " renamed to '" + String(nm.c_str()) + "'");
  return true;
}

bool profileDelete(int n) {
  Lock l;
  if (!existsProfile(n)) return false;
  bool ok = LittleFS.remove(profilePath(n));
  passwordRemove(n);
  if (activeGet() == n) activeSet(0);
  addLogMessage("[Profiles] Profile " + String(n) + (ok ? " deleted" : " could not be deleted"));
  return ok;
}

bool profileNext() {
  int n;
  ProfileResult r;
  {
    Lock l;
    bool used[PROFILE_MAX];
    for (int i = 0; i < PROFILE_MAX; i++) used[i] = existsProfile(i + 1);
    n = profileNextIndex(used, activeGet());
    if (n < 0) return false;
  }
  r = profileLoad(n);
  if (r == PROF_RESTART) profileRestartSoon(2000);
  return r == PROF_OK || r == PROF_RESTART;
}

void profileRestartSoon(uint32_t ms) {
  static volatile bool pending = false;
  if (pending) return;
  pending = true;
  addLogMessage("[Profiles] Restarting to apply the DMR source of the profile");
  xTaskCreate([](void *arg) {
    vTaskDelay(pdMS_TO_TICKS((uint32_t)(uintptr_t)arg));
    ESP.restart();
  }, "profRestart", 2048, (void *)(uintptr_t)ms, 1, nullptr);
}

const char *profileResultText(ProfileResult r) {
  switch (r) {
    case PROF_OK:      return "loaded, reconnecting to the network";
    case PROF_RESTART: return "loaded, restarting (DMR source changed)";
    case PROF_EMPTY:   return "no such profile";
    case PROF_INVALID: return "profile unreadable or out of range";
    default:           return "storage error";
  }
}
