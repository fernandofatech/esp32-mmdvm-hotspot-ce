/*
 * ESP32 MMDVM Hotspot, Community Edition
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root.
 */

/*
 * system_telemetry.cpp - Anonymous usage ping, see system_telemetry.h
 */

#include "src/system/system_activity.h"
#include "src/system/system_telemetry.h"
#include "src/system/system_logger.h"
#include "src/system/system_ceupdate.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/mmdvm/mmdvm_mode.h"
#include "src/mmdvm/mmdvm_mode_logic.h"
#include "src/boards/board.h"
#include "include/config.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <esp_random.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
extern uint8_t tftLang;
#endif

bool telemetryEnabled = true;
bool telemetryMap = false;
String telemetryId;
bool telemetryNoticeSeen = false;   // the one-time screen notice about telemetry was shown

extern String userCallsign;
extern String hotspotLatitude, hotspotLongitude;
extern bool ethConnected;
extern volatile uint32_t wifiDisconnects;
extern void saveSettings();

// First ping soon after getting online: internal RAM is freest right after boot, and that is also the moment a
// new install or an update has just happened (the server counts both by the ID and the version).
static const unsigned long FIRST_DELAY_MS = 45UL * 1000;
static const unsigned long DEFAULT_EVERY_MS = 6UL * 3600 * 1000;
static const unsigned long RETRY_MS = 30UL * 60 * 1000;          // failed: try again in 30 min
static const unsigned long LOWMEM_RETRY_MS = 5UL * 60 * 1000;    // radio busy or low RAM: look again in 5 min
// Measured on the T-Display S3 on the air: ~30 KB of internal RAM free (largest block ~21 KB), and HTTPS to
// GitHub works there. The old 48 KB gate was never met, so no ping ever left. TLS with PSRAM needs ~20 KB.
static const int CODE_LOWMEM = -200;

static unsigned long onlineSinceMs = 0;
static unsigned long nextMs = 0;          // 0 = first ping not scheduled yet
static unsigned long everyMs = DEFAULT_EVERY_MS;
static volatile bool forgetPending = false;
static volatile bool sendNow = false;
static unsigned long lastOkMs = 0;
static int lastCode = 0;                  // 0 = never tried

void telemetryInitId()
{
  bool ok = telemetryId.length() == 32;
  for (size_t i = 0; ok && i < telemetryId.length(); i++) ok = isxdigit((unsigned char)telemetryId[i]);
  if (ok) return;
  char buf[33];
  for (int i = 0; i < 4; i++) snprintf(buf + i * 8, 9, "%08lx", (unsigned long)esp_random());
  telemetryId = buf;            // saved by the saveSettings() that follows at boot
}

static const char *resetName(esp_reset_reason_t r)
{
  switch (r) {
    case ESP_RST_POWERON:  return "POWERON";
    case ESP_RST_SW:       return "SW";
    case ESP_RST_PANIC:    return "PANIC";
    case ESP_RST_INT_WDT:  return "INT_WDT";
    case ESP_RST_TASK_WDT: return "TASK_WDT";
    case ESP_RST_WDT:      return "WDT";
    case ESP_RST_DEEPSLEEP:return "DEEPSLEEP";
    case ESP_RST_BROWNOUT: return "BROWNOUT";
    case ESP_RST_EXT:      return "EXT";
    default:               return "OTHER";
  }
}

String telemetryPayload()
{
  JsonDocument d;
  d["id"] = telemetryId;
  d["v"] = ceVersion();
  d["board"] = BOARD.id;
#ifdef CE_EDITION_BM
  d["ed"] = "bm";
#else
  d["ed"] = "ce";
#endif
  d["up"] = (uint32_t)(millis() / 1000);
  d["reset"] = resetName(esp_reset_reason());
  d["heap"] = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  if (WiFi.status() == WL_CONNECTED) d["rssi"] = WiFi.RSSI();
  JsonArray modes = d["modes"].to<JsonArray>();
  modes.add("DMR");
  String m = mmdvmModeKey(mmdvmActiveMode);
  m.toUpperCase();
  if (m.length() && m != "DMR") modes.add(m);
  String net = dmrNetworkName(dmrServerInUse());
  if (net.length()) {
    if (net == dmrServerInUse()) net = "Other";        // a private master: its host name stays here
    d["nets"].to<JsonArray>().add(net);
  }
#if BOARD_HAS_TFT
  float v; int pct; bool usb;
  if (tftBatteryStatus(v, pct, usb)) d["bat"] = pct;
  d["lang"] = tftLangCode(tftLang);
#endif
  const DmrNetStats &s = dmrNetStats;
  JsonObject e = d["err"].to<JsonObject>();
  e["wifi_drop"] = (uint32_t)wifiDisconnects;
  e["login_fail"] = s.loginFailures;
  e["reconnect"] = s.reconnects;
  e["timeout"] = s.timeouts;
  e["nak"] = s.naks;
  e["dns_fail"] = s.dnsFailures;
  e["tx_err"] = s.txErrors;
  e["queue_drop"] = s.netQueueDrops;
  e["underrun"] = s.modemUnderruns;
  e["modem_timeout"] = s.modemStatusTimeouts;
  if (telemetryMap && userCallsign.length()) {
    JsonObject mp = d["map"].to<JsonObject>();
    mp["call"] = userCallsign;
    float lat = hotspotLatitude.toFloat(), lon = hotspotLongitude.toFloat();
    if (lat != 0.0f || lon != 0.0f) {          // rounded here already: ~10 km
      mp["lat"] = roundf(lat * 10.0f) / 10.0f;
      mp["lon"] = roundf(lon * 10.0f) / 10.0f;
    }
  }
  String out;
  serializeJson(d, out);
  return out;
}

void telemetryRequestForget() { forgetPending = true; }
void telemetryRequestNow() { sendNow = true; }

String telemetryLastResult()
{
  if (!lastCode) return "never sent";
  if (lastCode == 200) return "ok, " + String((millis() - lastOkMs) / 60000) + " min ago";
  if (lastCode == CODE_LOWMEM) return "waiting for a quiet radio and free internal RAM";
  return "error " + String(lastCode);
}

static int post(const char *url, const String &body)
{
  HTTPClient http;
  http.setConnectTimeout(5000);
  http.setTimeout(8000);
  http.setUserAgent("esp32-mmdvm-hotspot-ce");
  if (!http.begin(url)) return -100;
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(body);
  if (code == 200) {
    JsonDocument r;
    if (!deserializeJson(r, http.getString())) {
      uint32_t next = r["next"] | 0;
      if (next >= 3600 && next <= 7 * 86400) everyMs = next * 1000UL;   // the server may space pings out
    }
  }
  http.end();
  return code;
}

void processTelemetry()
{
  bool online = WiFi.status() == WL_CONNECTED || ethConnected;
  if (!online) { onlineSinceMs = 0; return; }
  if (!onlineSinceMs) onlineSinceMs = millis();
  size_t freeInternal = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  bool gate = netJobAllowed();

  if (forgetPending) {
    if (!gate) return;                       // kept pending until the radio is quiet and RAM is free
    forgetPending = false;
    if (telemetryId.length() == 32) {
      int code = post(TELEMETRY_FORGET, "{\"id\":\"" + telemetryId + "\"}");
      addLogMessage("[Telemetry] Forget request sent (HTTP " + String(code) + ")");
    }
    return;
  }
  if (!telemetryEnabled || telemetryId.length() != 32) return;
  if (!sendNow) {
    if (millis() - onlineSinceMs < FIRST_DELAY_MS) return;
    if (nextMs && (long)(millis() - nextMs) < 0) return;
  }
  sendNow = false;
  if (!gate) {                              // radio busy or low RAM: says so once and looks again
    if (lastCode != CODE_LOWMEM)
      addLogMessage("[Telemetry] Ping postponed: radio busy or " + String(freeInternal / 1024) + " KB of internal RAM free");
    lastCode = CODE_LOWMEM;
    nextMs = millis() + LOWMEM_RETRY_MS;
    return;
  }
  lastCode = post(TELEMETRY_URL, telemetryPayload());
  if (lastCode == 200) { lastOkMs = millis(); nextMs = millis() + everyMs; }
  else nextMs = millis() + RETRY_MS;
  addLogMessage("[Telemetry] Ping sent (HTTP " + String(lastCode) + ")");
}
