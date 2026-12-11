/*
 * web_handlers_profiles.cpp - Configuration profile routes (see web_handlers_profiles.h)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include "src/web/handlers/web_handlers_profiles.h"
#include "src/system/system_webserver.h"
#include "src/system/system_profiles.h"
#include "src/mmdvm/mmdvm_dmr.h"

extern String dmrServer;
extern bool dmrServerEspNow;
extern uint32_t dmrTxFreq;

static String jsonText(const String &s) {
  String o;
  o.reserve(s.length() + 2);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}

static int argNumber() {
  long n = server.arg("n").toInt();
  return (n >= 1 && n <= PROFILE_MAX) ? (int)n : 0;
}

void registerProfileRoutes()
{
  server.on("/api/profiles", HTTP_GET, []() {
    String j = "{\"max\":" + String(PROFILE_MAX) + ",\"active\":" + String(profileActive()) +
               ",\"free\":" + String(profileFirstFree()) +
               // what "save" stores now: the page shows it, so nobody saves BrandMeister under the name "TGIF"
               ",\"cur_network\":\"" + jsonText(dmrServerEspNow ? String("ESP-NOW") : dmrNetworkName(dmrServer)) +
               "\",\"cur_server\":\"" + jsonText(dmrServerEspNow ? String("") : dmrServer) +
               "\",\"cur_tx\":" + String(dmrTxFreq) + ",\"profiles\":[";
    bool first = true;
    for (int n = 1; n <= PROFILE_MAX; n++) {
      ProfileSummary p;
      if (!profileSummary(n, p)) continue;
      if (!first) j += ',';
      first = false;
      j += "{\"n\":" + String(n) + ",\"name\":\"" + jsonText(p.name) + "\",\"network\":\"" + jsonText(p.network) +
           "\",\"server\":\"" + jsonText(p.espnow ? String("") : p.server) + "\",\"espnow\":" + (p.espnow ? "true" : "false") +
           ",\"rx\":" + String(p.rx) + ",\"tx\":" + String(p.tx) + ",\"cc\":" + String(p.cc) +
           ",\"tg\":" + String(p.tg) + ",\"favs\":" + String(p.favCount) +
           ",\"single\":" + (p.single ? "true" : "false") +
           ",\"password\":" + (p.hasPassword ? "true" : "false") + "}";
    }
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", j + "]}");
  });

  server.on("/api/profile-save", HTTP_POST, []() {
    int n = argNumber();
    if (!n) { server.send(400, "text/plain", "Profile number 1-" + String(PROFILE_MAX)); return; }
    if (profileSaveCurrent(n, server.arg("name"))) server.send(200, "text/plain", "Profile " + String(n) + " saved");
    else server.send(500, "text/plain", "Could not save the profile (internal flash)");
  });

  server.on("/api/profile-load", HTTP_POST, []() {
    int n = argNumber();
    if (!n) { server.send(400, "text/plain", "Profile number 1-" + String(PROFILE_MAX)); return; }
    ProfileResult r = profileLoad(n);
    if (r == PROF_OK) server.send(200, "text/plain", "Profile " + String(n) + " loaded: reconnecting to the network");
    else if (r == PROF_RESTART) {
      server.send(200, "text/plain", "Profile " + String(n) + " loaded: the hotspot restarts (DMR source changed)");
      profileRestartSoon(1500);
    } else server.send(r == PROF_EMPTY ? 404 : 500, "text/plain", String("Not loaded: ") + profileResultText(r));
  });

  server.on("/api/profile-rename", HTTP_POST, []() {
    int n = argNumber();
    if (!n) { server.send(400, "text/plain", "Profile number 1-" + String(PROFILE_MAX)); return; }
    if (profileRename(n, server.arg("name"))) server.send(200, "text/plain", "Profile " + String(n) + " renamed");
    else server.send(400, "text/plain", "Not renamed (no such profile, or empty name)");
  });

  server.on("/api/profile-delete", HTTP_POST, []() {
    int n = argNumber();
    if (!n) { server.send(400, "text/plain", "Profile number 1-" + String(PROFILE_MAX)); return; }
    if (profileDelete(n)) server.send(200, "text/plain", "Profile " + String(n) + " deleted");
    else server.send(404, "text/plain", "No such profile");
  });
}
