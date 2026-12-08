/*
 * web_handlers_extras.cpp - Jitter test, support file, Live Caller data and APRS-IS settings routes
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Routes (behind the same web login as every other page, see system_webserver.cpp):
 *   GET  /api/jitter          state and result of the network jitter test
 *   POST /api/jitter          start a test (409 when one runs, 503 when not connected)
 *   GET  /api/support-bundle  support file download (text, every secret redacted)
 *   GET  /api/live            current call + last 10 heard (/live page)
 *   GET  /api/aprs            APRS-IS settings and status
 *   POST /api/aprs            save APRS-IS settings
 *   POST /api/aprs-now        send a position report now
 * The pages themselves (/live, /service-aprs) are registered in system_webserver.cpp.
 */
#include "src/web/handlers/web_handlers_extras.h"
#include "src/system/system_webserver.h"   // extern WebServer server
#include "src/system/system_logger.h"
#include "src/system/system_extras.h"

// Collects printed text into a String (support file)
class StringPrint : public Print {
public:
  String s;
  size_t write(uint8_t c) override { s += (char)c; return 1; }
  size_t write(const uint8_t *b, size_t n) override { s.concat((const char *)b, n); return n; }
};

static bool parseCoord(String v, double limit, String &out)
{
  v.trim();
  v.replace(",", ".");
  if (!v.length()) { out = ""; return true; }
  char *end = nullptr;
  double d = strtod(v.c_str(), &end);
  if (!end || *end || d < -limit || d > limit) return false;
  out = String(d, 5);
  return true;
}

void registerExtrasRoutes()
{
  // ---- network jitter test ----
  server.on("/api/jitter", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", jitterJson());
  });
  server.on("/api/jitter", HTTP_POST, []() {
    if (jitterRunning()) { server.send(409, "text/plain", "a test is already running"); return; }
    String why;
    if (!jitterStart(false, &why)) { server.send(503, "text/plain", why); return; }
    server.send(200, "text/plain", "started");
  });

  // ---- support file ----
  server.on("/api/support-bundle", HTTP_GET, []() {
    StringPrint p;
    p.s.reserve(24000);
    supportWrite(p);
    server.sendHeader("Content-Disposition", "attachment; filename=\"" + supportFileName() + "\"");
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/plain; charset=utf-8", p.s);
    addLogMessage("[Support] Support file downloaded");
  });

  // ---- Live Caller ----
  server.on("/api/live", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", liveJson());
  });

  // ---- APRS-IS ----
  server.on("/api/aprs", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", aprsStatusJson());
  });
  server.on("/api/aprs", HTTP_POST, []() {
    long ssid = server.arg("ssid").toInt();
    long interval = server.arg("int").toInt();
    String sym = server.arg("sym");
    String cmt = server.arg("cmt");
    String lat, lon;
    cmt.trim();
    bool ok = ssid >= 0 && ssid <= 15 && interval >= 10 && interval <= 1440 && sym.length() == 2 &&
              cmt.length() <= 60 && parseCoord(server.arg("lat"), 90, lat) && parseCoord(server.arg("lon"), 180, lon);
    for (size_t i = 0; ok && i < cmt.length(); i++)            // APRS: printable ASCII only
      if ((uint8_t)cmt[i] < 0x20 || (uint8_t)cmt[i] > 0x7e) ok = false;
    for (size_t i = 0; ok && i < sym.length(); i++)
      if ((uint8_t)sym[i] < 0x21 || (uint8_t)sym[i] > 0x7e) ok = false;
    if (!ok) { server.send(400, "text/plain", "invalid value"); return; }
    bool wasOn = aprsEnabled;
    aprsEnabled = server.arg("en") == "1";
    aprsSsid = (uint8_t)ssid;
    aprsIntervalMin = (uint16_t)interval;
    aprsSymbol = sym;
    aprsComment = cmt;
    aprsLat = lat;
    aprsLon = lon;
    aprsSave();
    addLogMessage(String("[APRS] Settings saved, position report ") + (aprsEnabled ? "on" : "off"));
    if (aprsEnabled && !wasOn) aprsRequestNow();               // first report right away
    server.send(200, "text/plain", "saved");
  });
  server.on("/api/aprs-now", HTTP_POST, []() {
    if (!aprsEnabled) { server.send(409, "text/plain", "APRS is off"); return; }
    aprsRequestNow();
    server.send(200, "text/plain", "requested");
  });
}
