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
 * web_handlers_dmr_settings.cpp - DMR/Radio/Hotspot Settings Routes
 *
 * Extracted from web_handlers_settings.cpp.
 * All routes registered here use the global `server` object (extern WebServer server).
 *
 * Routes:
  *   /api/mode-toggle       - enable/disable radio modes
  *   /api/save-callsign + reset
  *   /api/save-station + reset
  *   /api/save-dmr-network + reset
  *   /api/save-hotspot + reset
 *   /api/xlx-reflectors (GET), /api/xlx-link (POST num=&module=), /api/xlx-off (POST)
 */

#include "src/system/system_modem.h"
#include "src/web/handlers/web_handlers_dmr_settings.h"
#include "src/system/system_webserver.h"
#include "src/system/system_logger.h"
#include "include/config.h"
#include "src/system/system_rfcmd.h"
#include "src/system/system_xlxdir.h"
#include "src/system/system_tgdir.h"        // BrandMeister talkgroup list (/api/bm-talkgroups)

extern String userCallsign;
extern uint32_t userDmrId;
extern uint8_t userDmrSsid;
extern uint32_t dmrRxFreq;
extern uint32_t dmrTxFreq;
extern uint8_t dmrColorCode;
extern uint8_t dmrRfPower;
extern bool   dmrServerEspNow;
extern String dmrServer;
extern uint16_t dmrPort;
extern uint16_t dmrLocalPort;
extern String dmrPassword;
extern String dmrServer2;
extern String dmrOptions;
extern uint16_t dmrHistorySize;
extern uint16_t dmrActivityTimeout;
extern uint16_t dmrUserCacheSize;
extern uint16_t dmrCallsignCacheSize;
extern uint16_t dmrApiTimeout;
extern String hotspotCallsign;
extern String hotspotSuffix;
extern String hotspotLatitude;
extern String hotspotLongitude;
extern int hotspotHeight;
extern String hotspotLocation;
extern String hotspotDescription;
extern String hotspotUrl;
extern String dmrApiUrl;
extern bool   modeDmrEnabled;
extern volatile bool dmrTestTxRequested;
extern volatile bool dmrUnlinkRequested;
#include "src/mmdvm/mmdvm_dmr.h"
extern bool dmrSingleTg;
extern bool dmrTalkerAlias;
extern bool dmrSelfOnly;
extern String qrzLookupUrl;
extern void saveSettings();

static void xlxJsonText(String &j, const char *s) {
  j += '"';
  for (; *s; s++) {
    if (*s == '"' || *s == '\\') { j += '\\'; j += *s; }
    else if ((uint8_t)*s >= 0x20) j += *s;
  }
  j += '"';
}

// XLX reflector list for the DMR page: [number, address, startup module, country], sent in pieces
static void sendXlxReflectors() {
  xlxDirRequest();
  XlxDirState st = xlxDirState();
  const XlxDirData *d = xlxDirData();
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  String j = "{\"state\":\"";
  j += st == XLD_READY ? "ready" : st == XLD_LOADING ? "loading" : st == XLD_FAILED ? "failed" : "empty";
  j += "\",\"http\":" + String(xlxDirHttpCode()) + ",\"cur\":";
  xlxJsonText(j, dmrXlx.num);
  j += ",\"mod\":\"" + String(dmrXlx.module) + "\",\"linked\":\"" +
       (dmrXlxLinkedModule ? String((char)dmrXlxLinkedModule) : String("")) + "\",\"items\":[";
  server.send(200, "application/json", j);
  j = "";
  for (int i = 0; d && i < d->count; i++) {
    const XlxReflector &r = d->entries[i];
    if (i) j += ',';
    j += "[\"" + String(r.num) + "\",\"" + String(r.host) + "\",\"" + (r.module ? String(r.module) : String("")) + "\",";
    xlxJsonText(j, r.country);
    j += ']';
    if (j.length() > 1800) { server.sendContent(j); j = ""; }
  }
  j += "]}";
  server.sendContent(j);
  server.sendContent("");
}

void registerDmrSettingsRoutes()
{
  server.on("/api/xlx-reflectors", HTTP_GET, sendXlxReflectors);
  // Link an XLX reflector + module now (no restart); the master settings are kept
  server.on("/api/xlx-link", HTTP_POST, []() {
    String m = server.arg("module");
    char mod = m.length() ? xlxParseModule(m.c_str()) : 0;
    if (m.length() && !mod) { server.send(400, "text/plain", "ERROR: module A-Z"); return; }
    if (dmrServerEspNow) { server.send(400, "text/plain", "ERROR: this hotspot is an ESP-NOW relay"); return; }
    if (!dmrXlxLink(server.arg("num").c_str(), mod, "web")) {
      server.send(400, "text/plain", "ERROR: unknown XLX reflector (three digits or letters, e.g. 950)");
      return;
    }
    server.send(200, "text/plain", "Linking " + dmrXlxLabel());
  });
  server.on("/api/xlx-off", HTTP_POST, []() {
    dmrXlxOff("web");
    server.send(200, "text/plain", "XLX off: back to " + dmrServer);
  });

  server.on("/api/save-callsign", HTTP_POST, []()
            {
    if (!server.hasArg("callsign")) {
      server.send(400, "text/plain", "ERROR: Missing callsign");
      return;
    }

    String callsign = server.arg("callsign");
    callsign.toUpperCase();

    if (callsign.length() < 3 || callsign.length() > 10) {
      server.send(400, "text/plain", "ERROR: Callsign must be 3-10 characters");
      return;
    }

    userCallsign = callsign;
    saveSettings();

    addLogMessage("[Settings] Callsign updated to: " + userCallsign);
    server.send(200, "text/plain", "Callsign saved: " + userCallsign); });

  server.on("/api/save-station", HTTP_POST, []()
            {
    if (!server.hasArg("callsign") || !server.hasArg("dmrid") || !server.hasArg("ssid")) {
      server.send(400, "text/plain", "ERROR: Missing parameters");
      return;
    }

    String callsign = server.arg("callsign");
    callsign.toUpperCase();
    uint32_t dmrid = server.arg("dmrid").toInt();
    uint8_t ssid = server.arg("ssid").toInt();

    if (callsign.length() < 3 || callsign.length() > 10) {
      server.send(400, "text/plain", "ERROR: Callsign must be 3-10 characters");
      return;
    }

    if (dmrid < 1 || dmrid > 9999999) {
      server.send(400, "text/plain", "ERROR: DMR ID must be 1-7 digits");
      return;
    }

    if (ssid > 99) {
      server.send(400, "text/plain", "ERROR: SSID must be 0-99");
      return;
    }

    userCallsign = callsign;
    userDmrId = dmrid;
    userDmrSsid = ssid;
    saveSettings();

    addLogMessage("[Settings] Station info updated: " + userCallsign + "-" + String(userDmrSsid) + " / " + String(userDmrId));
    server.send(200, "text/plain", "Saved: " + userCallsign + "-" + String(userDmrSsid) + " / " + String(userDmrId)); });

  server.on("/api/reset-station", HTTP_POST, []()
            {
    userCallsign = DMR_CALLSIGN;
    userDmrId = DMR_ID;
    userDmrSsid = DMR_SSID;
    saveSettings();

    addLogMessage("[Settings] Station info reset to defaults: " + userCallsign + "-" + String(userDmrSsid) + " / " + String(userDmrId));
    server.send(200, "text/plain", "Reset to defaults: " + userCallsign + "-" + String(userDmrSsid) + " / " + String(userDmrId)); });

  // DMR Network Settings (server, password, frequencies, color code, rf power)
  server.on("/api/save-dmr-network", HTTP_POST, []()
            {
    // Frequencies and power first: an empty or wrong field must not leave the modem at 0 Hz
    for (const char *k : {"rxfreq", "txfreq"}) {
      long f = server.arg(k).toInt();
      if (server.hasArg(k) && (f < 100000000L || f > 1000000000L)) {
        server.send(400, "text/plain", String("ERROR: ") + k + " must be in Hz, 100 to 1000 MHz (e.g. 431150000)");
        return;
      }
    }
    if (server.hasArg("rfpower") && (server.arg("rfpower").toInt() < 0 || server.arg("rfpower").toInt() > 100)) {
      server.send(400, "text/plain", "ERROR: RF power must be 0-100");
      return;
    }
    // source=espnow means ESP-NOW relay mode — BrandMeister fields are optional
    bool espnow = (server.arg("source") == "espnow");
    bool wasEspnow = dmrServerEspNow;
    dmrServerEspNow = espnow;

    String xlxNum = server.arg("xlx");
    xlxNum.trim();
    if (!espnow && xlxNum.length()) {
      // XLX reflector: only the XLX choice and the radio settings change, the master settings stay
      char n[4];
      String m = server.arg("xlxmod");
      char mod = xlxParseModule(m.c_str());
      if (!xlxNormaliseNumber(xlxNum.c_str(), n) || !mod) {
        server.send(400, "text/plain", "ERROR: XLX reflector (e.g. 950) and module (A-Z)");
        return;
      }
      uint8_t colorCode = server.arg("colorcode").toInt();
      if (colorCode < 1 || colorCode > 15) {
        server.send(400, "text/plain", "ERROR: Color Code must be 1-15");
        return;
      }
      const XlxReflector *r = xlxDirFind(n);
      if (strcmp(n, dmrXlx.num)) dmrXlx.host[0] = 0;
      if (r) strlcpy(dmrXlx.host, r->host, sizeof(dmrXlx.host));
      memcpy(dmrXlx.num, n, sizeof(dmrXlx.num));
      dmrXlx.module = mod;
      dmrRxFreq   = server.arg("rxfreq").toInt();
      dmrTxFreq   = server.arg("txfreq").toInt();
      dmrColorCode = colorCode;
      dmrRfPower  = server.arg("rfpower").toInt();
      saveSettings();
      addLogMessage("[Settings] DMR network updated: " + dmrXlxLabel() + " CC=" + String(dmrColorCode));
      // apply now: log out of the old master and in on the new one (it used to wait for a restart)
      modemRadioReapplyRequested = true;
      if (!wasEspnow) dmrRequestReconnect(0);
      server.send(200, "text/plain", "DMR network saved (" + dmrXlxLabel() + ")" +
                  (wasEspnow ? ": restart the hotspot to apply" : ": reconnecting"));
      return;
    }
    if (!espnow) dmrXlx.num[0] = 0;              // a master was chosen: XLX off
    if (!espnow) {
      if (!server.hasArg("server")) {
        server.send(400, "text/plain", "ERROR: Missing parameters");
        return;
      }
      String srv = server.arg("server");
      if (srv.length() < 1) {
        server.send(400, "text/plain", "ERROR: Server address is required");
        return;
      }
      uint8_t colorCode = server.arg("colorcode").toInt();
      if (colorCode < 1 || colorCode > 15) {
        server.send(400, "text/plain", "ERROR: Color Code must be 1-15");
        return;
      }
      dmrServer   = srv;
      if (server.arg("password").length()) dmrPassword = server.arg("password");   // empty = keep
      if (server.hasArg("port")) {
        long port = server.arg("port").toInt();
        if (port > 0 && port < 65536) dmrPort = port;
      }
      if (server.hasArg("server2")) { dmrServer2 = server.arg("server2"); dmrServer2.trim(); }
      if (server.hasArg("options")) { dmrOptions = server.arg("options"); dmrOptions.trim(); }
      dmrRxFreq   = server.arg("rxfreq").toInt();
      dmrTxFreq   = server.arg("txfreq").toInt();
      dmrColorCode = colorCode;
      dmrRfPower  = server.arg("rfpower").toInt();
    } else {
      // Still save freq / CC / power — they're used for modem config even in relay mode
      uint8_t colorCode = server.arg("colorcode").toInt();
      if (colorCode >= 1 && colorCode <= 15) dmrColorCode = colorCode;
      uint32_t rxFreq = server.arg("rxfreq").toInt();
      uint32_t txFreq = server.arg("txfreq").toInt();
      if (rxFreq > 0) dmrRxFreq = rxFreq;
      if (txFreq > 0) dmrTxFreq = txFreq;
      uint8_t rfPower = server.arg("rfpower").toInt();
      dmrRfPower = rfPower;
    }

    saveSettings();
    String src = espnow ? "ESP-NOW Relay" : dmrServer;
    addLogMessage("[Settings] DMR network updated: " + src + " CC=" + String(dmrColorCode));
    // apply now: log out of the old master and in on the new one (it used to wait for a restart, and a
    // later reconnect still went to the old master)
    modemRadioReapplyRequested = true;
    bool now = !espnow && !wasEspnow;
    if (now) dmrRequestReconnect(0);
    server.send(200, "text/plain", "DMR network saved (" + src + ")" +
                (now ? String(": reconnecting") : espnow != wasEspnow ? String(": restart the hotspot to apply") : String(""))); });

  server.on("/api/reset-dmr-network", HTTP_POST, []()
            {
    dmrServer = DMR_SERVER;
    dmrPassword = DMR_PASSWORD;
    dmrXlx.num[0] = 0;
    dmrRxFreq = DMR_RX_FREQ;
    dmrTxFreq = DMR_TX_FREQ;
    dmrColorCode = DMR_COLOR_CODE;
    dmrRfPower = DMR_RF_POWER;
    saveSettings();

    addLogMessage("[Settings] DMR network reset to defaults");
    server.send(200, "text/plain", "DMR network reset to defaults"); });

  // Drop the dynamic talkgroups (call to 4000), sent by the DMR task
  server.on("/api/dmr-unlink", HTTP_POST, []() {
    dmrUnlinkRequested = true;
    server.send(200, "text/plain", "Disconnect (4000) sent");
  });
  // Link a talkgroup from the hotspot (short key-up on TS2)
  server.on("/api/dmr-link", HTTP_POST, []() {
    long tg = server.arg("tg").toInt();
    if (tg < 1 || tg > 16776415) { server.send(400, "text/plain", "Invalid talkgroup"); return; }
    dmrLinkTgRequested = tg;
    server.send(200, "text/plain", "Linking TG " + String(tg));
  });
  // BrandMeister talkgroup list: regions and the talkgroups that match (number or name), 200 at most.
  // Used by the C4FM to DMR and NXDN to DMR pages. From upstream (PD2EMC, 90bf0cb and edbaef6).
  server.on("/api/bm-talkgroups", HTTP_GET, []() {
    auto esc = [](const char *in) {
      String o;
      for (; *in; in++) {
        if (*in == '"' || *in == '\\') o += '\\';
        if ((uint8_t)*in >= 0x20) o += *in;
      }
      return o;
    };
    tgDirRequest();
    TgDirState st = tgDirState();
    const TgDirData *d = tgDirData();
    String q = server.arg("q");
    q.trim();
    q.toLowerCase();
    long g = server.hasArg("g") ? server.arg("g").toInt() : -1;
    String j;
    j.reserve(9000);
    j = "{\"state\":\"";
    j += (d && d->count) ? "ready" : st == TGD_LOADING ? "loading" : st == TGD_FAILED ? "failed" : "empty";
    j += "\",\"total\":" + String(d ? d->count : 0) + ",\"groups\":[";
    for (int i = 0; d && i < d->groupCount; i++) {
      uint16_t k = d->groups[i].key;
      const char *cn = k == TGDIR_WORLDWIDE ? "Worldwide" : k == TGDIR_OTHER ? "Other" : tgDirCountryName(k);
      String name = cn ? String(cn) : "MCC " + String(k);
      if (i) j += ',';
      j += "{\"k\":" + String(k) + ",\"n\":\"" + esc(name.c_str()) + "\",\"c\":" + String(d->groups[i].count) + "}";
    }
    j += "],\"items\":[";
    int n = 0, matched = 0;
    for (int i = 0; d && i < d->count; i++) {
      const TgEntry &e = d->entries[i];
      if (g >= 0 && !tgDirInGroup(e.tg, (uint16_t)g)) continue;
      if (q.length()) {
        String hay = String(e.tg) + " " + e.name;
        hay.toLowerCase();
        if (hay.indexOf(q) < 0) continue;
      }
      matched++;
      if (n >= 200) continue;
      if (n++) j += ',';
      j += "{\"tg\":" + String(e.tg) + ",\"n\":\"" + esc(e.name) + "\"}";
    }
    j += "],\"matched\":" + String(matched) + "}";
    server.send(200, "application/json", j);
  });
  // Favourite talkgroups: GET = list + linked TG, POST favs=91=World-wide;724=Brazil
  server.on("/api/tg-favs", HTTP_GET, []() {
    String j = "{\"linked\":" + String(dmrLinkedTg[2]) + ",\"single\":" + (dmrSingleTg ? "true" : "false") +
               ",\"rfcmd\":" + (rfCmdEnabled ? "true" : "false") + ",\"ta\":" + (dmrTalkerAlias ? "true" : "false") + ",\"self\":" + (dmrSelfOnly ? "true" : "false") +
               ",\"xlx\":\"" + (dmrXlxActive() ? dmrXlxLabel() : String("")) + "\",\"favs\":[";
    for (int i = 0; i < dmrFavoriteCount; i++) {
      if (i) j += ',';
      String n = dmrFavorites[i].name;
      n.replace("\\", "\\\\"); n.replace("\"", "\\\"");
      j += "{\"tg\":" + String(dmrFavorites[i].tg) + ",\"name\":\"" + n + "\"}";
    }
    server.send(200, "application/json", j + "]}");
  });
  server.on("/api/tg-favs", HTTP_POST, []() {
    dmrFavoritesFromString(server.arg("favs"));
    saveSettings();
    server.send(200, "text/plain", "Saved " + String(dmrFavoriteCount) + " favourites");
  });

  // Talker Alias: send the looked-up callsign + name to the radio (off by default, as MMDVMHost)
  server.on("/api/dmr-ta", HTTP_POST, []() {
    dmrTalkerAlias = server.arg("on") == "1";
    saveSettings();
    addLogMessage(String("[Settings] Talker Alias to radio: ") + (dmrTalkerAlias ? "on" : "off"));
    server.send(200, "application/json", String("{\"on\":") + (dmrTalkerAlias ? "true" : "false") + "}");
  });

  // Self only: only the own DMR ID goes from the radio to the network (MMDVMHost SelfOnly)
  server.on("/api/dmr-self", HTTP_POST, []() {
    dmrSelfOnly = server.arg("on") == "1";
    saveSettings();
    addLogMessage(String("[Settings] DMR self only: ") + (dmrSelfOnly ? "on" : "off"));
    server.send(200, "application/json", String("{\"on\":") + (dmrSelfOnly ? "true" : "false") + "}");
  });

  // One talkgroup at a time: unlink automatically before the radio opens another one
  server.on("/api/dmr-single", HTTP_POST, []() {
    dmrSingleTg = server.arg("on") == "1";
    saveSettings();
    server.send(200, "application/json", String("{\"on\":") + (dmrSingleTg ? "true" : "false") + "}");
  });

  // Remote commands from the user's own radio (private call to 999001..999005), off by default
  server.on("/api/dmr-rfcmd", HTTP_POST, []() {
    rfCmdEnabled = server.arg("on") == "1";
    saveSettings();
    addLogMessage(String("[Settings] Remote commands from the radio ") + (rfCmdEnabled ? "on" : "off"));
    server.send(200, "application/json", String("{\"on\":") + (rfCmdEnabled ? "true" : "false") + "}");
  });

  // DMR test transmission: the DMR task checks the modem state and logs the result
  server.on("/api/dmr-test-tx", HTTP_POST, []()
            {
    String cs = userCallsign;
    cs.trim();
    cs.toUpperCase();
    if (!modeDmrEnabled) { server.send(200, "text/plain", "DMR mode is off"); return; }
    if (cs.length() < 3 || cs == "N0CALL" || cs == "NOCALL") {
      server.send(200, "text/plain", "Set your callsign first (Hotspot Config)"); return;
    }
    if (userDmrId == 0 || userDmrId > 16776415) {
      server.send(200, "text/plain", "Set a valid DMR ID first (Hotspot Config)"); return;
    }
    dmrTestTxRequested = true;
    addLogMessage("[Settings] DMR test transmission requested");
    server.send(200, "text/plain", "DMR test transmission queued: " + userCallsign + " (" + String(userDmrId) +
                ") to TG 9, TS2. If the modem is busy, the log says so."); });

  // Hotspot Info Settings
  server.on("/api/save-hotspot", HTTP_POST, []()
            {
    hotspotCallsign = server.arg("hs_callsign");
    hotspotSuffix = server.arg("hs_suffix");
    hotspotLatitude = server.arg("hs_latitude");
    hotspotLongitude = server.arg("hs_longitude");
    hotspotHeight = server.arg("hs_height").toInt();
    hotspotLocation = server.arg("hs_location");
    hotspotDescription = server.arg("hs_desc");
    hotspotUrl = server.arg("hs_url");
    saveSettings();

    addLogMessage("[Settings] Hotspot info updated: " + hotspotCallsign + "-" + hotspotSuffix);
    server.send(200, "text/plain", "Hotspot info saved: " + hotspotCallsign + "-" + hotspotSuffix); });

  server.on("/api/reset-hotspot", HTTP_POST, []()
            {
    hotspotCallsign = HOTSPOT_CALLSIGN;
    hotspotSuffix = HOTSPOT_SUFFIX;
    hotspotLatitude = HOTSPOT_LATITUDE;
    hotspotLongitude = HOTSPOT_LONGITUDE;
    hotspotHeight = HOTSPOT_HEIGHT;
    hotspotLocation = HOTSPOT_LOCATION;
    hotspotDescription = HOTSPOT_DESCRIPTION;
    hotspotUrl = HOTSPOT_URL;
    saveSettings();

    addLogMessage("[Settings] Hotspot info reset to defaults");
    server.send(200, "text/plain", "Hotspot info reset to defaults"); });

}
