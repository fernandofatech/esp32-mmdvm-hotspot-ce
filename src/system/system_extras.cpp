/*
 * system_extras.cpp - Network jitter test, support file, Live Caller data and APRS-IS position report
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (ideas from Pi-Star / WPSD).
 */
#include "src/system/system_extras.h"
#include "src/system/ce_extras_logic.h"
#include "src/system/system_console.h"
#include "src/system/system_logger.h"
#include "src/system/system_activity.h"
#include "src/system/system_ceupdate.h"
#include "src/system/system_tgdir.h"
#include "src/system/system_eth.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/mmdvm/mmdvm_mode.h"
#include "src/mmdvm/mmdvm_mode_logic.h"
#include "src/display/worldmap_data.h"
#include "src/boards/board.h"
#include "include/config.h"
#include <WiFi.h>
#include <Preferences.h>
#include <esp_system.h>
#include <time.h>

extern "C" {
#include <nvs_flash.h>
#include <nvs.h>
}
#include <memory>
#include <new>

extern String userCallsign;
extern String firmwareVersion;
extern uint32_t dmrTxFreq;
extern uint8_t dmrColorCode;
extern String hotspotLatitude, hotspotLongitude;
extern String dmrServer;
extern bool dmrServerEspNow;

static portMUX_TYPE extrasMux = portMUX_INITIALIZER_UNLOCKED;

static bool networkUp() { return WiFi.status() == WL_CONNECTED || ethConnected; }

// =================================== jitter test ===================================

enum JitterState : uint8_t { JS_IDLE, JS_RUNNING, JS_DONE, JS_ABORTED };
static volatile JitterState jState = JS_IDLE;
static volatile bool jStartRequested = false;
static volatile bool jFromConsole = false, jConsoleReport = false;
static uint32_t jRtt[JITTER_PINGS + 8];
static int jAnswered = 0, jSent = 0;
static bool jOutstanding = false;
static unsigned long jLastPingMs = 0, jStartMs = 0;
static JitterSummary jResult;
static String jServer;
static time_t jWhen = 0;

bool jitterRunning() { return jState == JS_RUNNING || jStartRequested; }

bool jitterStart(bool fromConsole, String *reason)
{
  if (dmrServerEspNow || !dmrLoggedIn || dmrState != DMR_STATE::CONNECTED) {
    if (reason) *reason = "not connected to a DMR master";
    return false;
  }
  if (jitterRunning()) {
    if (reason) *reason = "a test is already running";
    return false;
  }
  jFromConsole = fromConsole;
  jStartRequested = true;            // taken over by the DMR task (jitterTick)
  addLogMessage("[Jitter] Test started (" + String(JITTER_PINGS) + " pings to the master)");
  return true;
}

static void jitterFinish(JitterState st)
{
  JitterSummary s = jitterSummarize(jRtt, jAnswered, jSent);
  portENTER_CRITICAL(&extrasMux);
  jResult = s;
  jState = st;
  portEXIT_CRITICAL(&extrasMux);
  jWhen = time(nullptr);
  if (st == JS_DONE)
    addLogMessage("[Jitter] avg " + String(s.avgMs, 0) + " ms (min " + String(s.minMs) + ", max " + String(s.maxMs) +
                  "), jitter " + String(s.jitterMs, 1) + " ms, lost " + String(s.lost) + "/" + String(s.sent) + ": " +
                  jitterVerdictText(s.verdict));
  else
    addLogMessage("[Jitter] Test stopped: the connection to the master was lost");
  if (jFromConsole) jConsoleReport = true;
}

bool jitterTick(unsigned long now, bool connected)
{
  if (jStartRequested) {
    jStartRequested = false;
    portENTER_CRITICAL(&extrasMux);
    jAnswered = 0; jSent = 0; jOutstanding = false;
    jLastPingMs = 0; jStartMs = now;
    jState = JS_RUNNING;
    portEXIT_CRITICAL(&extrasMux);
    jServer = dmrServerInUse();
  }
  if (jState != JS_RUNNING) return false;
  if (!connected) { jitterFinish(JS_ABORTED); return false; }
  if (jSent >= JITTER_PINGS) {
    // wait up to 2 s for the last answer
    if (!jOutstanding || now - jLastPingMs > 2000) jitterFinish(JS_DONE);
    return false;
  }
  return jLastPingMs == 0 || now - jLastPingMs >= JITTER_INTERVAL_MS;
}

void jitterOnPingSent()
{
  if (jState != JS_RUNNING) return;
  // only one ping is ever in flight: an unanswered one is lost when the next goes out
  portENTER_CRITICAL(&extrasMux);
  if (jSent < JITTER_PINGS) {
    jSent++;
    jOutstanding = true;
  }
  jLastPingMs = millis();
  portEXIT_CRITICAL(&extrasMux);
}

void jitterOnPong(uint32_t rttMs)
{
  if (jState != JS_RUNNING || !jOutstanding) return;
  portENTER_CRITICAL(&extrasMux);
  if (jAnswered < (int)(sizeof(jRtt) / sizeof(jRtt[0]))) jRtt[jAnswered++] = rttMs;
  jOutstanding = false;
  portEXIT_CRITICAL(&extrasMux);
}

String jitterJson()
{
  portENTER_CRITICAL(&extrasMux);
  JitterState st = jStartRequested ? JS_RUNNING : (JitterState)jState;
  JitterSummary r = jResult;
  int sent = jSent, answered = jAnswered;
  portEXIT_CRITICAL(&extrasMux);
  static const char *const NAMES[] = {"idle", "running", "done", "aborted"};
  String j = "{\"state\":\"" + String(NAMES[st]) + "\",\"total\":" + String(JITTER_PINGS);
  j += ",\"server\":\"" + jServer + "\"";
  if (st == JS_RUNNING) {
    j += ",\"sent\":" + String(sent) + ",\"answered\":" + String(answered);
  } else if (st == JS_DONE) {
    j += ",\"sent\":" + String(r.sent) + ",\"answered\":" + String(r.answered) + ",\"lost\":" + String(r.lost);
    j += ",\"min\":" + String(r.minMs) + ",\"avg\":" + String(r.avgMs, 0) + ",\"max\":" + String(r.maxMs);
    j += ",\"jitter\":" + String(r.jitterMs, 1) + ",\"loss_pct\":" + String(r.lossPct, 1);
    j += ",\"verdict\":" + String((int)r.verdict) + ",\"verdict_text\":\"" + jitterVerdictText(r.verdict) + "\"";
  }
  j += "}";
  return j;
}

void jitterPrint(Print &out)
{
  portENTER_CRITICAL(&extrasMux);
  JitterState st = jStartRequested ? JS_RUNNING : (JitterState)jState;
  JitterSummary r = jResult;
  int sent = jSent, answered = jAnswered;
  portEXIT_CRITICAL(&extrasMux);
  if (st == JS_IDLE) { out.println(F("jitter: no test yet (type: jitter)")); return; }
  if (st == JS_RUNNING) { out.printf("jitter: running, %d/%d pings sent, %d answered\n", sent, JITTER_PINGS, answered); return; }
  if (st == JS_ABORTED) { out.println(F("jitter: stopped, the connection to the master was lost")); return; }
  out.printf("--- jitter test, %s ---\n", jServer.c_str());
  out.printf("Round trip  min %lu ms, avg %.0f ms, max %lu ms\n", (unsigned long)r.minMs, r.avgMs, (unsigned long)r.maxMs);
  out.printf("Jitter      %.1f ms (average change between consecutive pings)\n", r.jitterMs);
  out.printf("Lost        %d of %d pings (%.1f %%)\n", r.lost, r.sent, r.lossPct);
  out.printf("Verdict     %s\n", jitterVerdictText(r.verdict));
}

void extrasConsoleTick()
{
  if (!jConsoleReport) return;
  jConsoleReport = false;
  jFromConsole = false;
  jitterPrint(Serial);
}

// =================================== support file ===================================

static const char *resetReasonName(esp_reset_reason_t r)
{
  switch (r) {
  case ESP_RST_POWERON:   return "power on";
  case ESP_RST_EXT:       return "external pin";
  case ESP_RST_SW:        return "software restart";
  case ESP_RST_PANIC:     return "crash (panic)";
  case ESP_RST_INT_WDT:   return "interrupt watchdog";
  case ESP_RST_TASK_WDT:  return "task watchdog";
  case ESP_RST_WDT:       return "other watchdog";
  case ESP_RST_DEEPSLEEP: return "wake from deep sleep";
  case ESP_RST_BROWNOUT:  return "brownout (power dip)";
  case ESP_RST_SDIO:      return "SDIO";
  case ESP_RST_USB:       return "USB";
  case ESP_RST_JTAG:      return "JTAG";
  default:                return "unknown";
  }
}

String supportFileName()
{
  String cs = userCallsign;
  cs.replace("/", "_");
  char date[16] = "nodate";
  time_t now = time(nullptr);
  if (now > 1700000000) {                       // clock set by NTP
    struct tm t;
    localtime_r(&now, &t);
    strftime(date, sizeof(date), "%Y%m%d-%H%M", &t);
  }
  return "support-" + cs + "-" + String(ceVersion()) + "-" + String(date) + ".txt";
}

// Settings: every key of the firmware namespace; values of secrets are never written
static void supportWriteSettings(Print &out)
{
  nvs_handle_t h;
  if (nvs_open("mmdvm", NVS_READONLY, &h) != ESP_OK) { out.println(F("(settings could not be read)")); return; }
  nvs_iterator_t it = NULL;
  esp_err_t err = nvs_entry_find("nvs", "mmdvm", NVS_TYPE_ANY, &it);
  int count = 0, redacted = 0;
  while (err == ESP_OK) {
    nvs_entry_info_t info;
    nvs_entry_info(it, &info);
    String value;
    bool secret = ceIsSecretKey(info.key);
    switch (info.type) {
    case NVS_TYPE_U8:  { uint8_t  v = 0; nvs_get_u8 (h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_I8:  { int8_t   v = 0; nvs_get_i8 (h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_U16: { uint16_t v = 0; nvs_get_u16(h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_I16: { int16_t  v = 0; nvs_get_i16(h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_U32: { uint32_t v = 0; nvs_get_u32(h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_I32: { int32_t  v = 0; nvs_get_i32(h, info.key, &v); value = String(v); break; }
    case NVS_TYPE_STR: {
      size_t len = 0;
      nvs_get_str(h, info.key, NULL, &len);
      if (secret) { value = len > 1 ? "(set, redacted)" : "(empty)"; break; }   // never read a secret
      if (len > 0) {
        char *buf = (char *)malloc(len);
        if (buf) { nvs_get_str(h, info.key, buf, &len); value = String(buf); free(buf); }
      }
      break;
    }
    case NVS_TYPE_BLOB: { size_t len = 0; nvs_get_blob(h, info.key, NULL, &len); value = "(binary, " + String(len) + " bytes)"; break; }
    default: value = "(other type)"; break;
    }
    if (secret && info.type != NVS_TYPE_STR && info.type != NVS_TYPE_BLOB) value = "(redacted)";
    if (secret) redacted++;
    value.replace("\n", " ");
    out.printf("%-16s = %s\n", info.key, value.c_str());
    count++;
    err = nvs_entry_next(&it);
  }
  nvs_release_iterator(it);
  nvs_close(h);
  out.printf("(%d settings, %d secrets redacted)\n", count, redacted);
}

void supportWrite(Print &out)
{
  out.println(F("ESP32 MMDVM Hotspot Community Edition - support file"));
  out.println(F("Passwords, keys and tokens are removed. Attach this file to your bug report."));
  out.println();
  out.printf("Version       %s (%s)\n", ceVersion(), firmwareVersion.c_str());
  out.printf("Board         %s (%s)\n", BOARD.name, BOARD.id);
  out.printf("Callsign      %s\n", userCallsign.c_str());
  unsigned long up = millis() / 1000;
  out.printf("Uptime        %lu d %02lu:%02lu:%02lu\n", up / 86400, (up / 3600) % 24, (up / 60) % 60, up % 60);
  esp_reset_reason_t rr = esp_reset_reason();
  out.printf("Reset reason  %s (%d)\n", resetReasonName(rr), (int)rr);
  time_t now = time(nullptr);
  if (now > 1700000000) {
    char buf[32];
    struct tm t;
    localtime_r(&now, &t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
    out.printf("Local time    %s\n", buf);
  }

  out.println(F("\n=== status ==="));
  {
    JsonDocument d;
    consoleFillStatus(d);
    serializeJsonPretty(d, out);
    out.println();
  }
  out.println(F("\n=== diag ==="));
  consoleWriteDiag(out);
  out.println(F("\n=== stats ==="));
  {
    JsonDocument d;
    consoleFillStats(d);
    serializeJsonPretty(d, out);
    out.println();
  }
  out.println(F("\n=== jitter ==="));
  jitterPrint(out);
  out.println(F("\n=== aprs ==="));
  aprsPrintStatus(out);

  out.println(F("\n=== settings (secrets redacted) ==="));
  supportWriteSettings(out);

  out.println(F("\n=== recent log ==="));
  if (logMutex && xSemaphoreTake(logMutex, pdMS_TO_TICKS(500)) == pdTRUE) {
    int start = (logBufferIndex - logBufferCount + LOG_BUFFER_SIZE) % LOG_BUFFER_SIZE;
    for (int i = 0; i < logBufferCount; i++) out.println(logBuffer[(start + i) % LOG_BUFFER_SIZE]);
    xSemaphoreGive(logMutex);
  } else {
    out.println(F("(log busy)"));
  }
  out.println(F("\n=== end ==="));
}

// =================================== Live Caller ===================================

static char liveAlias[48];
static uint32_t liveAliasId = 0;

void liveNoteTalkerAlias(uint32_t srcId, const String &alias)
{
  portENTER_CRITICAL(&extrasMux);
  liveAliasId = srcId;
  strncpy(liveAlias, alias.c_str(), sizeof(liveAlias) - 1);
  liveAlias[sizeof(liveAlias) - 1] = 0;
  portEXIT_CRITICAL(&extrasMux);
}

static String jsonEsc(const String &s)
{
  String o;
  o.reserve(s.length() + 4);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}

static String tgName(uint32_t tg)
{
  for (int i = 0; i < dmrFavoriteCount; i++)
    if (dmrFavorites[i].tg == tg && dmrFavorites[i].name[0]) return String(dmrFavorites[i].name);
  const char *n = tgDirName(tg);
  return n ? String(n) : String("");
}

extern String hotspotLatitude, hotspotLongitude, dmrServer;

// Country name (as RadioID writes it) -> approximate centre, for the map of the /live page
static bool liveCountryPos(const String &country, float &lat, float &lon)
{
  if (!country.length()) return false;
  // the same dozen countries come up over and over: remember the last ones instead of scanning 270 names
  static String  cName[12];
  static int16_t cIdx[12];
  static uint8_t cNext = 0;
  int idx = -2;
  for (int k = 0; k < 12; k++)
    if (cName[k].length() && cName[k] == country) { idx = cIdx[k]; break; }
  if (idx == -2) {
    idx = -1;
    for (size_t i = 0; i < sizeof(WORLDMAP_COUNTRIES) / sizeof(WORLDMAP_COUNTRIES[0]); i++)
      if (country.equalsIgnoreCase(WORLDMAP_COUNTRIES[i].name)) { idx = (int)i; break; }
    cName[cNext] = country; cIdx[cNext] = (int16_t)idx; cNext = (cNext + 1) % 12;
  }
  if (idx < 0) return false;
  lat = WORLDMAP_COUNTRIES[idx].lat10 / 10.0f; lon = WORLDMAP_COUNTRIES[idx].lon10 / 10.0f;
  return true;
}

static String livePos(const String &country)
{
  float lat, lon;
  if (!liveCountryPos(country, lat, lon)) return "";
  return ",\"lat\":" + String(lat, 1) + ",\"lon\":" + String(lon, 1);
}

// The hotspot itself, only to the precision of its 4-character Maidenhead square (about 110 x 220 km):
// the page is made to be shown on a live stream, so it never gives the station's exact position away.
static String liveMe()
{
  float lat = hotspotLatitude.toFloat(), lon = hotspotLongitude.toFloat();
  if ((lat == 0 && lon == 0) || lat < -90 || lat > 90 || lon < -180 || lon > 180) return "";
  float la = lat + 90, lo = lon + 180;
  int A = (int)(lo / 20), B = (int)(la / 10), c = (int)(fmodf(lo, 20) / 2), d = (int)fmodf(la, 10);
  char grid[5] = {(char)('A' + A), (char)('A' + B), (char)('0' + c), (char)('0' + d), 0};
  float clat = B * 10 + d + 0.5f - 90, clon = A * 20 + c * 2 + 1.0f - 180;
  return ",\"me\":{\"grid\":\"" + String(grid) + "\",\"lat\":" + String(clat, 1) + ",\"lon\":" + String(clon, 1) + "}";
}

static String liveJsonBuild();

// Several screens (a TV, a phone, OBS) poll the same data: build it at most every 700 ms and hand out the copy.
// The web server runs in one task, so no lock is needed around the cache.
String liveJson()
{
  static String cache;
  static unsigned long builtMs = 0;
  if (!cache.length() || millis() - builtMs >= 700) { cache = liveJsonBuild(); builtMs = millis(); }
  return cache;
}

static String liveJsonBuild()
{
  DmrCallInfo c = getDmrCallInfo();
  bool active = c.active && (c.callsign.length() || c.id.length());
  char alias[48] = "";
  portENTER_CRITICAL(&extrasMux);
  if (liveAliasId && String(liveAliasId) == c.id) memcpy(alias, liveAlias, sizeof(alias));
  portEXIT_CRITICAL(&extrasMux);

  String j = "{\"active\":" + String(active ? "true" : "false");
  j += ",\"callsign\":\"" + jsonEsc(userCallsign) + "\"";
  j += ",\"mode\":\"" + String(mmdvmModeName(mmdvmActiveMode)) + "\"";
  if (mmdvmActiveMode == MMDVM_MODE_DMR) j += ",\"net\":\"" + jsonEsc(dmrNetworkName(dmrServer)) + "\"";
  j += liveMe();
  {
    DmrTodayStats t = getDmrToday();
    j += ",\"today\":{\"calls\":" + String(t.calls) + ",\"air\":" + String(t.airSec) + "}";
  }
  if (active) {
    j += ",\"elapsed\":" + String((millis() - c.startMillis) / 1000UL);
    j += ",\"current\":{\"callsign\":\"" + jsonEsc(c.callsign) + "\",\"id\":\"" + jsonEsc(c.id) + "\"";
    j += ",\"name\":\"" + jsonEsc(c.name) + "\",\"city\":\"" + jsonEsc(c.city) + "\",\"state\":\"" + jsonEsc(c.state) + "\"";
    j += ",\"country\":\"" + jsonEsc(c.country) + "\",\"tg\":" + String(c.talkgroup) + ",\"tgname\":\"" + jsonEsc(c.groupCall ? tgName(c.talkgroup) : String("")) + "\"";
    j += ",\"slot\":" + String(c.slot) + ",\"group\":" + String(c.groupCall ? "true" : "false");
    j += ",\"rf\":" + String(c.fromNetwork ? "false" : "true");
    j += ",\"alias\":\"" + jsonEsc(String(alias)) + "\"" + livePos(c.country) + "}";
  }
  // Not static: the copies' Strings would stay in internal RAM between page loads (see system_activity.cpp)
  std::unique_ptr<DmrLastHeard[]> list(new (std::nothrow) DmrLastHeard[10]);
  int n = list ? getDmrCallHistoryList(list.get(), 10) : 0;
  j += ",\"heard\":[";
  for (int i = 0; i < n; i++) {
    const DmrLastHeard &h = list[i];
    if (i) j += ',';
    j += "{\"callsign\":\"" + jsonEsc(h.callsign.length() ? h.callsign : h.id) + "\",\"name\":\"" + jsonEsc(h.name) + "\"";
    j += ",\"city\":\"" + jsonEsc(h.city) + "\",\"country\":\"" + jsonEsc(h.country) + "\"";
    j += ",\"tg\":" + String(h.talkgroup) + ",\"tgname\":\"" + jsonEsc(h.groupCall ? tgName(h.talkgroup) : String("")) + "\"";
    j += ",\"group\":" + String(h.groupCall ? "true" : "false") + ",\"slot\":" + String(h.slot);
    j += ",\"rf\":" + String(h.fromNetwork ? "false" : "true") + ",\"ago\":" + String(h.secondsAgo);
    j += ",\"dur\":" + String(h.durationSec) + livePos(h.country) + "}";
  }
  j += "]}";
  return j;
}

// =================================== APRS-IS ===================================

#define APRS_HOST "rotate.aprs2.net"
#define APRS_PORT 14580
#define APRS_TOCALL "APZ32M"            // experimental range (APZxxx)

bool     aprsEnabled = false;
uint8_t  aprsSsid = 10;
String   aprsLat, aprsLon;
String   aprsSymbol = "/r";
String   aprsComment;
uint16_t aprsIntervalMin = 30;

static volatile bool aprsNowRequested = false;
static unsigned long aprsLastTryMs = 0;
static unsigned long aprsLastSentMs = 0;
static String aprsLastResult = "not sent yet";
static uint32_t aprsSentCount = 0;
static TaskHandle_t aprsTaskHandle = NULL;

void aprsLoad()
{
  Preferences p;
  if (!p.begin("mmdvm", true)) return;
  aprsEnabled = p.getBool("aprs_en", false);
  aprsSsid = p.getUChar("aprs_ssid", 10);
  aprsLat = p.getString("aprs_lat", "");
  aprsLon = p.getString("aprs_lon", "");
  aprsSymbol = p.getString("aprs_sym", "/r");
  aprsComment = p.getString("aprs_cmt", "");
  aprsIntervalMin = p.getUShort("aprs_int", 30);
  p.end();
  if (aprsSsid > 15) aprsSsid = 10;
  if (aprsIntervalMin < 10) aprsIntervalMin = 10;
  if (aprsSymbol.length() != 2) aprsSymbol = "/r";
}

void aprsSave()
{
  Preferences p;
  if (!p.begin("mmdvm", false)) return;
  p.putBool("aprs_en", aprsEnabled);
  p.putUChar("aprs_ssid", aprsSsid);
  p.putString("aprs_lat", aprsLat);
  p.putString("aprs_lon", aprsLon);
  p.putString("aprs_sym", aprsSymbol);
  p.putString("aprs_cmt", aprsComment);
  p.putUShort("aprs_int", aprsIntervalMin);
  p.end();
}

String aprsDefaultComment()
{
  char buf[64];
  snprintf(buf, sizeof(buf), "ESP32 MMDVM Hotspot %.4f MHz CC%u", dmrTxFreq / 1e6, dmrColorCode);
  return String(buf);
}

String aprsLoginCall()
{
  String c = userCallsign;
  c.toUpperCase();
  int dash = c.indexOf('-');
  if (dash > 0) c = c.substring(0, dash);
  if (aprsSsid) c += "-" + String(aprsSsid);
  return c;
}

static bool aprsCallsignOk()
{
  if (userCallsign == DMR_CALLSIGN || userCallsign.length() < 3 || userCallsign.length() > 9) return false;
  for (size_t i = 0; i < userCallsign.length(); i++)
    if (!isalnum((unsigned char)userCallsign[i])) return false;
  return true;
}

static bool aprsPosition(double &lat, double &lon)
{
  String la = aprsLat.length() ? aprsLat : hotspotLatitude;
  String lo = aprsLon.length() ? aprsLon : hotspotLongitude;
  la.trim(); lo.trim();
  if (!la.length() || !lo.length()) return false;
  lat = la.toDouble();
  lon = lo.toDouble();
  if (lat == 0 && lon == 0) return false;          // never configured
  return lat >= -90 && lat <= 90 && lon >= -180 && lon <= 180;
}

// Reads one line (until \n) within timeoutMs; false on timeout / closed
static bool aprsReadLine(WiFiClient &c, String &line, unsigned long timeoutMs)
{
  line = "";
  unsigned long t0 = millis();
  while (millis() - t0 < timeoutMs) {
    while (c.available()) {
      char ch = (char)c.read();
      if (ch == '\n') return true;
      if (ch != '\r' && line.length() < 200) line += ch;
    }
    if (!c.connected()) return false;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
  return false;
}

static void aprsSendBeacon()
{
  aprsLastTryMs = millis();
  double lat, lon;
  if (!aprsCallsignOk()) { aprsLastResult = "no valid callsign set"; addLogMessage("[APRS] Not sent: set your callsign first"); return; }
  if (!aprsPosition(lat, lon)) { aprsLastResult = "no position set"; addLogMessage("[APRS] Not sent: set the latitude and longitude"); return; }
  if (!networkUp()) { aprsLastResult = "no network"; return; }

  String comment = aprsComment.length() ? aprsComment : aprsDefaultComment();
  char body[128];
  if (!aprsPositionBody(lat, lon, aprsSymbol.c_str(), comment.c_str(), body, sizeof(body))) {
    aprsLastResult = "invalid position or comment too long";
    addLogMessage("[APRS] Not sent: " + aprsLastResult);
    return;
  }
  String call = aprsLoginCall();
  WiFiClient c;
  c.setTimeout(5);
  if (!c.connect(APRS_HOST, APRS_PORT, 8000)) {
    aprsLastResult = "cannot reach " APRS_HOST;
    addLogMessage("[APRS] Not sent: cannot reach " APRS_HOST);
    return;
  }
  String line;
  aprsReadLine(c, line, 5000);                    // server banner ("# aprsc ...")
  String login = "user " + call + " pass " + String(aprsPasscode(call.c_str())) + " vers ESP32-MMDVM-CE " + String(ceVersion()) + "\r\n";
  c.print(login);
  bool verified = false, answered = false;
  unsigned long t0 = millis();
  while (millis() - t0 < 6000 && aprsReadLine(c, line, 6000)) {
    if (line.indexOf("logresp") >= 0) { answered = true; verified = line.indexOf(" verified") >= 0; break; }
  }
  if (!answered || !verified) {
    c.stop();
    aprsLastResult = answered ? "login not verified (check the callsign)" : "no login answer from the server";
    addLogMessage("[APRS] Not sent: " + aprsLastResult);
    return;
  }
  String pkt = call + ">" APRS_TOCALL ",TCPIP*:" + String(body) + "\r\n";
  c.print(pkt);
  c.flush();
  vTaskDelay(pdMS_TO_TICKS(500));                 // let it leave before closing
  c.stop();
  aprsSentCount++;
  aprsLastSentMs = millis();
  aprsLastResult = "sent";
  addLogMessage("[APRS] Position sent to APRS-IS as " + call + " (internet only, not on RF)");
}

static void aprsTask(void *)
{
  vTaskDelay(pdMS_TO_TICKS(60000));               // let Wi-Fi, NTP and DMR settle first
  for (;;) {
    bool now = aprsNowRequested;
    if (now) aprsNowRequested = false;
    if (aprsEnabled && networkUp()) {
      unsigned long interval = (unsigned long)max<uint16_t>(aprsIntervalMin, 10) * 60000UL;
      // after a failed try, retry in 10 minutes rather than waiting a whole interval
      bool due = aprsLastSentMs == 0 || millis() - aprsLastSentMs >= interval;
      bool retryWait = aprsLastTryMs && millis() - aprsLastTryMs < 600000UL;
      if (now || (due && !retryWait)) aprsSendBeacon();
    }
    for (int i = 0; i < 50 && !aprsNowRequested; i++) vTaskDelay(pdMS_TO_TICKS(100));   // 5 s, or at once on "now"
  }
}

void initAprsTask()
{
  aprsLoad();
  if (aprsTaskHandle) return;
  // Own low priority task on core 0: a slow DNS lookup or TCP connect never touches the DMR path
  xTaskCreatePinnedToCore(aprsTask, "APRS", 4096,   /* 0.7 KB used (2026-12-09) */ NULL, 1, &aprsTaskHandle, 0);
}

void aprsRequestNow() { aprsNowRequested = true; }

String aprsStatusJson()
{
  double lat = 0, lon = 0;
  bool pos = aprsPosition(lat, lon);
  String j = "{\"enabled\":" + String(aprsEnabled ? "true" : "false");
  j += ",\"ssid\":" + String(aprsSsid);
  j += ",\"login\":\"" + jsonEsc(aprsLoginCall()) + "\"";
  j += ",\"lat\":\"" + jsonEsc(aprsLat) + "\",\"lon\":\"" + jsonEsc(aprsLon) + "\"";
  j += ",\"hs_lat\":\"" + jsonEsc(hotspotLatitude) + "\",\"hs_lon\":\"" + jsonEsc(hotspotLongitude) + "\"";
  j += ",\"position_ok\":" + String(pos ? "true" : "false");
  j += ",\"symbol\":\"" + jsonEsc(aprsSymbol) + "\"";
  j += ",\"comment\":\"" + jsonEsc(aprsComment) + "\",\"default_comment\":\"" + jsonEsc(aprsDefaultComment()) + "\"";
  j += ",\"interval\":" + String(aprsIntervalMin);
  j += ",\"sent\":" + String(aprsSentCount);
  j += ",\"last_result\":\"" + jsonEsc(aprsLastResult) + "\"";
  j += ",\"last_ago\":" + String(aprsLastSentMs ? (long)((millis() - aprsLastSentMs) / 1000) : -1L);
  j += "}";
  return j;
}

void aprsPrintStatus(Print &out)
{
  out.printf("APRS-IS     %s (internet only, never transmitted on RF)\n", aprsEnabled ? "on" : "off");
  out.printf("Login       %s via " APRS_HOST ":%d\n", aprsLoginCall().c_str(), APRS_PORT);
  double lat, lon;
  if (aprsPosition(lat, lon)) out.printf("Position    %.5f, %.5f%s\n", lat, lon, aprsLat.length() ? "" : " (hotspot location)");
  else out.println(F("Position    not set"));
  out.printf("Symbol      %s, every %u min\n", aprsSymbol.c_str(), aprsIntervalMin);
  out.printf("Comment     %s\n", (aprsComment.length() ? aprsComment : aprsDefaultComment()).c_str());
  if (aprsLastSentMs) out.printf("Last sent   %lu s ago (%lu since boot)\n", (millis() - aprsLastSentMs) / 1000, (unsigned long)aprsSentCount);
  out.printf("Last result %s\n", aprsLastResult.c_str());
}
