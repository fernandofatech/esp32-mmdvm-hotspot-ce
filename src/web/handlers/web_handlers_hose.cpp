/*
 * ESP32 MMDVM Hotspot
 * Copyright (c) 2025-2026 PD2EMC and PD8JO
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root:
 * https://github.com/javastraat/esp32_mmdvm_hotspot
 */

/*
 * web_handlers_hose.cpp - BrandMeister talkgroups active now, for the dashboard (see the header)
 */
#include "src/web/handlers/web_handlers_hose.h"
#include "src/system/system_webserver.h"   // extern WebServer server
#include "src/system/system_hose.h"
#include "src/system/system_tgdir.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include <ArduinoJson.h>

static const char *hoseStateName(HoseState s) {
  switch (s) {
    case HOSE_CONNECTING: return "connecting";
    case HOSE_LIVE:       return "live";
    case HOSE_FAILED:     return "unavailable";
    case HOSE_NOT_BM:     return "not_bm";
    case HOSE_NO_NETWORK: return "no_network";
    default:              return "off";
  }
}

static void sendHose() {
  JsonDocument d;
  bool bm = hoseOnBrandmeister();
  if (bm) hoseKeepAlive(15000);
  d["state"] = bm ? hoseStateName(hoseState()) : "not_bm";
  uint16_t home = hoseHomeCountry();
  const char *cn = home ? tgDirCountryName(home) : nullptr;
  d["all"] = !hoseCountryFilterActive();
  d["country"] = home ? (cn ? String(cn) : "MCC " + String(home)) : String("");
  d["linked"] = dmrLinkedTg[2];
  JsonArray rows = d["rows"].to<JsonArray>();
  HoseItem items[12];
  int n = bm ? hoseSnapshot(items, 12) : 0;
  for (int i = 0; i < n; i++) {
    JsonObject r = rows.add<JsonObject>();
    r["tg"] = items[i].tg;
    r["name"] = items[i].tgName;
    r["call"] = items[i].call;
    r["id"] = items[i].srcId;
    r["age"] = items[i].ageS;
    r["live"] = items[i].live;
  }
  String out;
  serializeJson(d, out);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", out);
}

void registerHoseRoutes() {
  server.on("/api/hose", HTTP_GET, sendHose);
  server.on("/api/hose-filter", HTTP_POST, []() {
    hoseSetAllTalkgroups(server.arg("all") == "1");
    sendHose();
  });
}
