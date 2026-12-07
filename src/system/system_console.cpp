/*
 * system_console.cpp - Serial console (USB) for setup, status and diagnostics
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include <esp_log.h>
#include "src/system/system_console.h"
#include "src/system/system_logger.h"
#include "src/system/system_origin.h"
#include "src/system/system_power.h"
#include "src/system/system_activity.h"
#include "src/system/system_ceupdate.h"
#include "src/system/system_wifi.h"
#include "src/system/system_improv.h"
#include "src/system/system_tgdir.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/boards/board.h"
#include "include/config.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <mbedtls/base64.h>
#include <LittleFS.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
#endif

#define CONSOLE_WIFI_SLOTS 6

extern String firmwareVersion;
extern String modemFirmwareVersion;
extern String userCallsign;
extern uint32_t userDmrId;
extern uint8_t userDmrSsid;
extern uint32_t dmrRxFreq, dmrTxFreq;
extern uint8_t dmrColorCode, dmrRfPower;
extern String dmrServer, dmrServer2, dmrOptions, dmrPassword;
extern String hotspotLatitude, hotspotLongitude, hotspotLocation, hotspotDescription, hotspotUrl;
extern uint16_t dmrPort;
extern String wifiSlotLabel[CONSOLE_WIFI_SLOTS];
extern String wifiSlotSsid[CONSOLE_WIFI_SLOTS];
extern String wifiSlotPass[CONSOLE_WIFI_SLOTS];
extern bool ethConnected;
extern volatile bool logSerialEcho;
extern bool tftFlip;
extern uint8_t tftLang;   // screen language (TFT boards)
extern bool tftLangChosen;   // the user chose it (the browser of the first setup no longer sets it)
bool tftPrivacy = false;   // screen privacy mode (TFT uses it; harmless on OLED boards)
void saveSettings();

static char lineBuf[256];
static size_t lineLen = 0;

#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
// ESP-IDF's own log lines (Wi-Fi driver, lwIP, ...) normally go straight to the USB-Serial-JTAG port
// and wait there when a computer is attached but nothing reads the port. The Wi-Fi task then stalls
// inside a log call and stops receiving: the hotspot stayed on BrandMeister but vanished from the
// LAN (no ping, no web page) until someone opened the serial port. Send them through Serial instead,
// and here only when the line fits in the port buffer right now.
static int idfLogToSerial(const char *fmt, va_list args)
{
  char line[200];
  int n = vsnprintf(line, sizeof(line), fmt, args);
  int len = n < (int)sizeof(line) ? n : (int)sizeof(line) - 1;
  if (len > 0 && Serial.availableForWrite() >= len) Serial.write((const uint8_t *)line, len);
  return n;
}
#endif

void initConsole()
{
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
  // USB-Serial-JTAG: never block a task when nobody reads the port (it used to stall the logger)
  Serial.setTxTimeoutMs(0);
  esp_log_set_vprintf(idfLogToSerial);
#endif
}

// ---------- helpers ----------

static const char *dmrStateName(DMR_STATE st)
{
  switch (st) {
  case DMR_STATE::DISCONNECTED:    return "disconnected";
  case DMR_STATE::WAITING_LOGIN:   return "login";
  case DMR_STATE::WAITING_AUTH:    return "auth";
  case DMR_STATE::WAITING_CONFIG:  return "config";
  case DMR_STATE::WAITING_OPTIONS: return "options";
  case DMR_STATE::CONNECTED:       return "connected";
  }
  return "?";
}

// Splits "a b \"c d\"" into tokens; returns the count
static int tokenize(char *s, char *argv[], int maxArgs)
{
  int n = 0;
  while (*s && n < maxArgs) {
    while (*s == ' ') s++;
    if (!*s) break;
    if (*s == '"') {
      argv[n++] = ++s;
      while (*s && *s != '"') s++;
    } else {
      argv[n++] = s;
      while (*s && *s != ' ') s++;
    }
    if (*s) *s++ = '\0';
  }
  return n;
}

static void printJson(const char *tag, JsonDocument &doc)
{
  Serial.print('@');
  Serial.print(tag);
  Serial.print(' ');
  serializeJson(doc, Serial);
  Serial.println();
}

static void fillStatus(JsonDocument &doc)
{
  doc["version"] = ceVersion();           // Community Edition release (what users report)
  doc["fw"] = firmwareVersion;
  doc["board"] = BOARD.id;
  doc["uptime_s"] = (uint32_t)(millis() / 1000);
  doc["reset_reason"] = (int)esp_reset_reason();
  JsonObject mem = doc["mem"].to<JsonObject>();
  mem["heap_free"] = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  mem["heap_min"] = heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL);
  mem["heap_largest"] = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL);
  mem["psram_free"] = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  doc["cpu_mhz"] = getCpuFrequencyMhz();
  doc["power"] = powerModeName(powerMode);
  doc["idle"] = powerIsIdle();
  JsonObject w = doc["wifi"].to<JsonObject>();
  w["connected"] = WiFi.status() == WL_CONNECTED;
  if (WiFi.status() == WL_CONNECTED) {
    w["ssid"] = WiFi.SSID();
    w["rssi"] = WiFi.RSSI();
    w["ip"] = WiFi.localIP().toString();
    w["channel"] = WiFi.channel();
  }
  w["ap_clients"] = WiFi.softAPgetStationNum();
  doc["eth"] = ethConnected;
  JsonObject d = doc["dmr"].to<JsonObject>();
  d["state"] = dmrStateName(dmrState);
  d["network"] = dmrNetworkName(dmrNetStats.server.length() ? dmrNetStats.server : dmrServer);
  d["server"] = dmrNetStats.server.length() ? dmrNetStats.server : dmrServer;
  d["callsign"] = userCallsign;
  d["id"] = userDmrId;
  d["essid"] = userDmrSsid;
  d["rx_hz"] = dmrRxFreq;
  d["tx_hz"] = dmrTxFreq;
  d["cc"] = dmrColorCode;
  d["modem"] = modemFirmwareVersion;
  d["tx"] = (bool)dmrTxActive;
  d["rf_rx"] = (bool)dmrRfRxActive;
  d["linked_tg"] = dmrLinkedTg[2];
  d["single_tg"] = dmrSingleTg;
#if BOARD_HAS_TFT
  float v; int pct; bool usb;
  if (tftBatteryStatus(v, pct, usb)) {
    JsonObject b = doc["battery"].to<JsonObject>();
    b["v"] = serialized(String(v, 2));
    b["pct"] = pct;
    b["usb"] = usb;
    if (tftBatteryRemainingMin() >= 0) b["remaining_min"] = tftBatteryRemainingMin();
  }
#endif
}

static void fillStats(JsonDocument &doc)
{
  const DmrNetStats &s = dmrNetStats;
  doc["server"] = s.server;
  doc["master_ip"] = s.masterIp.toString();
  doc["connected_s"] = s.connectedSinceMs && dmrState == DMR_STATE::CONNECTED ? (millis() - s.connectedSinceMs) / 1000 : 0;
  doc["login_attempts"] = s.loginAttempts;
  doc["connects"] = s.connects;
  doc["login_failures"] = s.loginFailures;
  doc["reconnects"] = s.reconnects;
  doc["timeouts"] = s.timeouts;
  doc["naks"] = s.naks;
  doc["last_nak"] = s.lastNakStage;
  doc["dns_failures"] = s.dnsFailures;
  doc["pings"] = s.pings;
  doc["pongs"] = s.pongs;
  doc["rtt_ms"] = s.rttMs;
  doc["rtt_min_ms"] = s.rttMinMs;
  doc["rtt_max_ms"] = s.rttMaxMs;
  doc["rx_packets"] = s.rxPackets;
  doc["tx_packets"] = s.txPackets;
  doc["tx_errors"] = s.txErrors;
  doc["foreign_packets"] = s.foreignPackets;
  doc["net_calls"] = s.netCalls;
  doc["net_frames"] = s.netFrames;
  doc["net_queue_drops"] = s.netQueueDrops;
  doc["net_contention"] = s.netContention;
  doc["modem_underruns"] = s.modemUnderruns;
  doc["modem_status_timeouts"] = s.modemStatusTimeouts;
  doc["modem_queue_max"] = s.modemQueueMax;
}

static void cmdHelp()
{
  Serial.println(F(
      "Commands:\n"
      "  version                 Community Edition version of this firmware\n"
      "  status                  one-line JSON status (@status)\n"
      "  stats                   network and audio counters (@stats)\n"
      "  diag                    readable diagnosis: Wi-Fi, DNS, master, latency, audio\n"
      "  log on|off              echo the log on this port\n"
      "  logs [n]                last n lines of the log (default 40)\n"
      "  wifi list               configured networks (no passwords)\n"
      "  wifi scan               visible networks\n"
      "  wifi add <ssid> [pass]  store in the first free slot (quote names with spaces)\n"
      "  wifi use <slot>         connect to that saved network now\n"
      "  wifi del <slot>         clear a slot (0-5)\n"
      "  get <key>               callsign id essid rx tx cc power server server2 port options single flip\n"
      "                          lat lon location description url privacy lang\n"
      "  set <key> <value>       same keys, plus password; saved at once\n"
      "  reconnect               log in to the DMR network again\n"
      "  unlink                  drop the dynamic talkgroups (sends 4000)\n"
      "  tg <number>             link a talkgroup from the hotspot\n"
      "  fav [list|add <tg> [name]|del <tg>]  favourite talkgroups\n"
      "  private <call|id>       private call mode: calls from your radio go to that station\n"
      "  private off             end private call mode (also after 10 min without a call)\n"
      "  power [performance|balanced|saver]  power profile\n"
      "  txtest                  2 s test transmission on the radio (own ID to TG 9, TS2)\n"
      "  screen next|prev|push|hold   use the TFT like the knob (turn, push, hold)\n"
      "  screenshot              TFT picture as base64 RGB565 (tools/screenshot.py makes a PNG)\n"
      "  bootlogo reset          TFT: back to the default boot screen\n"
      "  demo [n]                show sample call n (0-3) on the screen, for photos and docs\n"
      "  today                   calls, airtime and busiest talkgroups of the day (JSON)\n"
      "  update [check|install]  online update from the latest Community Edition release\n"
      "  reboot\n"
      "  about                   project, authors and license"));
}

static void cmdDiag()
{
  Serial.println(F("--- diagnosis ---"));
  // Wi-Fi
  if (WiFi.status() == WL_CONNECTED) {
    int rssi = WiFi.RSSI();
    Serial.printf("Wi-Fi     OK  %s, %d dBm (%s), IP %s\n", WiFi.SSID().c_str(), rssi,
                  rssi > -60 ? "good" : rssi > -72 ? "fair" : "weak: expect audio gaps", WiFi.localIP().toString().c_str());
  } else if (ethConnected) {
    Serial.println(F("Network   OK  Ethernet"));
  } else {
    Serial.println(F("Wi-Fi     --  not connected (wifi list / wifi add)"));
  }
  // DNS + master
  String srv = dmrNetStats.server.length() ? dmrNetStats.server : dmrServer;
  IPAddress ip;
  unsigned long t0 = millis();
  bool dnsOk = (WiFi.status() == WL_CONNECTED || ethConnected) && (ip.fromString(srv) || WiFi.hostByName(srv.c_str(), ip) == 1);
  if (dnsOk) Serial.printf("DNS       OK  %s -> %s (%lu ms)\n", srv.c_str(), ip.toString().c_str(), millis() - t0);
  else       Serial.printf("DNS       --  cannot resolve %s\n", srv.c_str());
  Serial.printf("Network   %s  %s, state %s\n", dmrState == DMR_STATE::CONNECTED ? "OK" : "--",
                dmrNetworkName(srv).c_str(), dmrStateName(dmrState));
  if (dmrNetStats.naks)
    Serial.printf("          last refusal at stage %s (%lu s ago)\n", dmrNetStats.lastNakStage.c_str(),
                  (millis() - dmrNetStats.lastNakMs) / 1000);
  if (dmrNetStats.pongs)
    Serial.printf("Latency   %s  %u ms (min %u, max %u), %u/%u pings answered\n",
                  dmrNetStats.rttMs < 250 ? "OK" : "!!", dmrNetStats.rttMs, dmrNetStats.rttMinMs, dmrNetStats.rttMaxMs,
                  dmrNetStats.pongs, dmrNetStats.pings);
  // Audio
  Serial.printf("Audio     %s  %u calls, %u frames, %u underruns, %u dropped, %u overlapping ignored\n",
                dmrNetStats.modemUnderruns == 0 ? "OK" : "!!", dmrNetStats.netCalls, dmrNetStats.netFrames,
                dmrNetStats.modemUnderruns, dmrNetStats.netQueueDrops, dmrNetStats.netContention);
  Serial.printf("Modem     %s  %s\n", modemFirmwareVersion.length() ? "OK" : "--",
                modemFirmwareVersion.length() ? modemFirmwareVersion.c_str() : "no answer");
  Serial.printf("Memory    %s  %u KB free internal (min %u KB), %u KB PSRAM\n",
                heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) > 20000 ? "OK" : "!!",
                heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024, heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024,
                heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024);
  if (dmrNetStats.foreignPackets)
    Serial.printf("Security  !!  %u packets from addresses other than the master were ignored\n", dmrNetStats.foreignPackets);
  Serial.println(F("-----------------"));
}

static bool keyValue(const String &key, String &out)
{
  if (key == "callsign") out = userCallsign;
  else if (key == "id") out = String(userDmrId);
  else if (key == "essid") out = String(userDmrSsid);
  else if (key == "rx") out = String(dmrRxFreq);
  else if (key == "tx") out = String(dmrTxFreq);
  else if (key == "cc") out = String(dmrColorCode);
  else if (key == "power") out = String(dmrRfPower);
  else if (key == "server") out = dmrServer;
  else if (key == "server2") out = dmrServer2;
  else if (key == "port") out = String(dmrPort);
  else if (key == "options") out = dmrOptions;
  else if (key == "password") out = dmrPassword.length() ? "(set)" : "(empty)";
  else if (key == "single") out = dmrSingleTg ? "1" : "0";
  else if (key == "lat") out = hotspotLatitude;
  else if (key == "lon") out = hotspotLongitude;
  else if (key == "location") out = hotspotLocation;
  else if (key == "description") out = hotspotDescription;
  else if (key == "url") out = hotspotUrl;
  else if (key == "flip") out = tftFlip ? "1" : "0";
#if BOARD_HAS_TFT
  else if (key == "lang") out = tftLangCode(tftLang);
#endif
  else if (key == "privacy") out = tftPrivacy ? "1" : "0";
  else return false;
  return true;
}

static void cmdSet(const String &key, const String &val)
{
  long n = val.toInt();
  bool radio = false;
  if (key == "callsign") { userCallsign = val; userCallsign.toUpperCase(); }
  else if (key == "id") { if (n < 1000000 || n > 9999999) { Serial.println(F("id: 7 digits (the ESSID is separate)")); return; } userDmrId = n; }
  else if (key == "essid") { if (n < 0 || n > 99) { Serial.println(F("essid: 0-99")); return; } userDmrSsid = n; }
  else if (key == "rx") { if (n < 100000000) { Serial.println(F("rx: frequency in Hz")); return; } dmrRxFreq = n; radio = true; }
  else if (key == "tx") { if (n < 100000000) { Serial.println(F("tx: frequency in Hz")); return; } dmrTxFreq = n; radio = true; }
  else if (key == "cc") { if (n < 0 || n > 15) { Serial.println(F("cc: 0-15")); return; } dmrColorCode = n; radio = true; }
  else if (key == "power") { if (n < 0 || n > 255) { Serial.println(F("power: 0-255")); return; } dmrRfPower = n; radio = true; }
  else if (key == "server") dmrServer = val;
  else if (key == "server2") dmrServer2 = val;
  else if (key == "port") { if (n < 1 || n > 65535) { Serial.println(F("port: 1-65535")); return; } dmrPort = n; }
  else if (key == "options") dmrOptions = val;
  else if (key == "password") dmrPassword = val;
  else if (key == "single") dmrSingleTg = n != 0;
  else if (key == "lat") hotspotLatitude = val;
  else if (key == "lon") hotspotLongitude = val;
  else if (key == "location") hotspotLocation = val;
  else if (key == "description") hotspotDescription = val;
  else if (key == "url") hotspotUrl = val;
  else if (key == "flip") tftFlip = n != 0;           // the TFT task re-applies the rotation at once
#if BOARD_HAS_TFT
  else if (key == "lang") {                           // screen language: en es pt it fr ja
    int i = tftLangIndex(val.c_str());
    if (i < 0) { Serial.println(F("lang: en, es, pt, it, fr or ja")); return; }
    tftLang = i;
    tftLangChosen = true;
  }
#endif
  else if (key == "privacy") {
    tftPrivacy = n != 0;
    setDmrDemoMode(tftPrivacy);      // real calls off the screen, the list starts empty
    Serial.println(tftPrivacy ? F("privacy mode on: sample identity, only demo calls shown (until reboot)") : F("privacy mode off"));
    return;
  }
  else { Serial.println(F("unknown key (help)")); return; }
  saveSettings();
  Serial.println(radio ? F("saved; reboot to apply radio settings") : F("saved; 'reconnect' to apply"));
}

static void cmdWifi(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : "list";
  if (sub == "list") {
    for (int i = 0; i < CONSOLE_WIFI_SLOTS; i++) {
      bool used = wifiSlotUsed(wifiSlotSsid[i]);
      String name = !used ? String("-") : tftPrivacy ? "network " + String(i) : wifiSlotSsid[i];
      String label = tftPrivacy ? String("") : wifiSlotLabel[i];
      Serial.printf("  %d  %-32s %s%s\n", i, name.c_str(), label.c_str(),
                    used && WiFi.status() == WL_CONNECTED && WiFi.SSID() == wifiSlotSsid[i] ? "  (connected)" : "");
    }
  } else if (sub == "use" && argc >= 3) {          // connect to that saved network now (knob menu does the same)
    int slot = atoi(argv[2]);
    if (slot < 0 || slot >= CONSOLE_WIFI_SLOTS || !wifiSlotUsed(wifiSlotSsid[slot])) { Serial.println(F("no network in that slot")); return; }
    wifiSwitchResult = 0;
    wifiSwitchSlot = slot;
    Serial.printf("connecting to slot %d (falls back to the usual order if it fails)\n", slot);
  } else if (sub == "scan") {
    int n = WiFi.scanNetworks(false, false);
    for (int i = 0; i < n; i++)
      Serial.printf("  %4d dBm  ch %2d  %s%s\n", WiFi.RSSI(i), WiFi.channel(i), WiFi.SSID(i).c_str(),
                    WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "  (open)" : "");
    WiFi.scanDelete();
  } else if (sub == "add" && argc >= 3) {
    for (int i = 0; i < CONSOLE_WIFI_SLOTS; i++) {
      if (wifiSlotSsid[i].length() == 0 || wifiSlotSsid[i] == argv[2]) {
        wifiSlotSsid[i] = argv[2];
        wifiSlotPass[i] = argc >= 4 ? argv[3] : "";
        saveSettings();
        Serial.printf("stored in slot %d; used at the next Wi-Fi (re)connection\n", i);
        return;
      }
    }
    Serial.println(F("all 6 slots are in use: wifi del <slot> first"));
  } else if (sub == "del" && argc >= 3) {
    int i = atoi(argv[2]);
    if (i < 0 || i >= CONSOLE_WIFI_SLOTS) { Serial.println(F("slot 0-5")); return; }
    wifiSlotSsid[i] = ""; wifiSlotPass[i] = "";
    saveSettings();
    Serial.printf("slot %d cleared\n", i);
  } else {
    Serial.println(F("wifi list | scan | use <slot> | add <ssid> [pass] | del <slot>"));
  }
}

static void runLine(char *line)
{
  char *argv[8];
  int argc = tokenize(line, argv, 8);
  if (argc == 0) return;
  powerActivity();
  String cmd = argv[0];
  cmd.toLowerCase();

  if (cmd == "help" || cmd == "?") cmdHelp();
  else if (cmd == "version") Serial.println(String("Community Edition ") + ceVersion() + " (" + firmwareVersion + ")");
  else if (cmd == "status") { JsonDocument d; fillStatus(d); printJson("status", d); }
  else if (cmd == "stats") { JsonDocument d; fillStats(d); printJson("stats", d); }
  else if (cmd == "diag") cmdDiag();
  else if (cmd == "log") { logSerialEcho = !(argc > 1 && String(argv[1]) == "off"); Serial.println(logSerialEcho ? "log on" : "log off"); }
  else if (cmd == "logs") {
    int n = argc > 1 ? atoi(argv[1]) : 40;
    if (logMutex && xSemaphoreTake(logMutex, pdMS_TO_TICKS(200)) == pdTRUE) {
      int count = min(n, logBufferCount);
      int start = (logBufferIndex - count + LOG_BUFFER_SIZE) % LOG_BUFFER_SIZE;
      for (int i = 0; i < count; i++) Serial.println(logBuffer[(start + i) % LOG_BUFFER_SIZE]);
      xSemaphoreGive(logMutex);
    }
  }
  else if (cmd == "wifi") cmdWifi(argc, argv);
  else if (cmd == "get" && argc >= 2) {
    String v;
    if (keyValue(argv[1], v)) Serial.printf("%s = %s\n", argv[1], v.c_str());
    else Serial.println(F("unknown key (help)"));
  }
  else if (cmd == "set" && argc >= 3) {
    String val = argv[2];
    for (int i = 3; i < argc; i++) { val += ' '; val += argv[i]; }   // options may contain spaces
    cmdSet(argv[1], val);
  }
  else if (cmd == "reconnect") {
    dmrLoggedIn = false;
    dmrState = DMR_STATE::DISCONNECTED;
    Serial.println(F("reconnecting"));
  }
  else if (cmd == "power") {
    if (argc > 1) {
      String m = argv[1];
      uint8_t v = m == "performance" ? 0 : m == "saver" ? 2 : m == "balanced" ? 1 : 255;
      if (v == 255) { Serial.println(F("power performance|balanced|saver")); return; }
      powerMode = v;
      saveSettings();
    }
    Serial.printf("power %s, %u MHz, %s\n", powerModeName(powerMode), getCpuFrequencyMhz(), powerIsIdle() ? "idle" : "busy");
  }
#if BOARD_HAS_TFT
  else if (cmd == "screen" && argc > 1) {
    String k = argv[1];
    tftInputEvent(k == "prev" ? "left" : k == "push" ? "push" : k == "hold" ? "hold" : "right");
    Serial.println(F("ok"));
  }
  else if (cmd == "bootlogo" && argc > 1 && String(argv[1]) == "reset") {
    if (LittleFS.exists("/bootlogo_tft.bin")) LittleFS.remove("/bootlogo_tft.bin");
    tftReloadBootLogo(true);
    addLogMessage("[TFT] Boot screen back to the default (console)");
    Serial.println(F("ok: default boot screen"));
  }
  else if (cmd == "screenshot") {
    int w = 0, h = 0;
    const uint16_t *fb = tftFramebuffer(w, h);
    if (!fb) { Serial.println(F("@screenshot {\"error\":\"TFT not ready\"}")); return; }
    Serial.printf("@screenshot {\"w\":%d,\"h\":%d,\"format\":\"rgb565le\"}\n", w, h);
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
    Serial.setTxTimeoutMs(1000);                         // a reader is waiting: block instead of dropping
#endif
    const uint8_t *bytes = (const uint8_t *)fb;
    size_t total = (size_t)w * h * 2;
    unsigned char out[1028];
    for (size_t off = 0; off < total; off += 768) {   // 768 bytes -> 1024 base64 characters per line
      size_t n = total - off < 768 ? total - off : 768, olen = 0;
      mbedtls_base64_encode(out, sizeof(out), &olen, bytes + off, n);
      Serial.write(out, olen);
      Serial.write('\n');
    }
    Serial.println(F("@end"));
    Serial.flush();
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
    Serial.setTxTimeoutMs(0);
#endif
  }
#endif
  else if (cmd == "tg" && argc > 1) {
    long tg = atol(argv[1]);
    if (tg < 1 || tg > 16776415) { Serial.println(F("tg: talkgroup number")); return; }
    dmrLinkTgRequested = tg;
    Serial.printf("link TG %ld requested\n", tg);
  }
  else if (cmd == "private") {
    String a = argc > 1 ? String(argv[1]) : String("");
    a.toUpperCase();
    bool digits = a.length() > 0;
    for (size_t i = 0; i < a.length(); i++) if (!isdigit((unsigned char)a[i])) digits = false;
    if (!a.length()) {
      if (dmrPrivateTarget) Serial.printf("private call mode: %s ID %lu, %lu s since the last use\n", dmrPrivateTargetCall,
                                          (unsigned long)dmrPrivateTarget, (millis() - dmrPrivateTargetMs) / 1000);
      else Serial.println(F("private call mode off (private <call|id> | private off)"));
    } else if (a == "OFF") {
      dmrSetPrivateTarget(0, nullptr, "console");
      Serial.println(F("private call mode off"));
    } else if (digits) {
      long id = atol(a.c_str());
      if (id < 1 || id > 16776415) { Serial.println(F("private: DMR ID 1-16776415")); return; }
      dmrSetPrivateTarget(id, "", "console");
      ridRequest(a.c_str(), true);                     // fills in the callsign when radioid.net knows it
      Serial.printf("private call mode: ID %ld\n", id);
    } else if (a.length() >= 3 && a.length() <= 10) {
      ridRequest(a.c_str(), true);                     // set when radioid.net finds it (see logs)
      Serial.printf("looking up %s on radioid.net; private call mode starts when it is found (logs)\n", a.c_str());
    } else {
      Serial.println(F("private <callsign|DMR ID> | private off"));
    }
  }
  else if (cmd == "fav") {
    String sub = argc > 1 ? String(argv[1]) : "list";
    if (sub == "add" && argc > 2) {
      String name;
      for (int i = 3; i < argc; i++) { if (name.length()) name += ' '; name += argv[i]; }
      String list = dmrFavoritesToString();
      if (dmrFavoriteCount >= DMR_MAX_FAVORITES) { Serial.println(F("favourites full")); return; }
      list += (list.length() ? ";" : "") + String(atol(argv[2])) + (name.length() ? "=" + name : String(""));
      dmrFavoritesFromString(list);
      saveSettings();
    } else if (sub == "del" && argc > 2) {
      uint32_t tg = atol(argv[2]);
      String list;
      for (int i = 0; i < dmrFavoriteCount; i++) {
        if (dmrFavorites[i].tg == tg) continue;
        if (list.length()) list += ';';
        list += String(dmrFavorites[i].tg) + (dmrFavorites[i].name[0] ? "=" + String(dmrFavorites[i].name) : String(""));
      }
      dmrFavoritesFromString(list);
      saveSettings();
    }
    for (int i = 0; i < dmrFavoriteCount; i++)
      Serial.printf("  TG %-8lu %s%s\n", (unsigned long)dmrFavorites[i].tg, dmrFavorites[i].name,
                    dmrFavorites[i].tg == dmrLinkedTg[2] ? "  (linked)" : "");
  }
  else if (cmd == "demo") {
    // Clearly fictitious stations: the Q prefix is not allocated to any country
    static const char *const DEMO[][7] = {
      {"Q1DEMO", "1234567", "Alice", "Utrecht", "Utrecht", "Netherlands", "91"},
      {"Q2TEST", "2345678", "Bruno", "Lisboa", "Lisboa", "Portugal", "268"},
      {"Q3DMR", "3456789", "Chiara", "Roma", "Lazio", "Italy", "222"},
      {"Q4RADIO", "4567890", "Daniel", "Denver", "Colorado", "United States", "3100"},
    };
    int i = argc > 1 ? constrain(atoi(argv[1]), 0, 3) : 0;
    showDmrDemoCall(atol(DEMO[i][6]), DEMO[i][0], DEMO[i][1], DEMO[i][2], DEMO[i][3], DEMO[i][4], DEMO[i][5]);
    Serial.printf("demo call %s -> TG %s\n", DEMO[i][0], DEMO[i][6]);
  }
  else if (cmd == "today") Serial.println(getDmrTodayJson());
  else if (cmd == "update") {
    static const char *const NAMES[] = {"idle", "checking", "up to date", "update available", "check failed",
                                        "downloading", "install failed", "restarting"};
    String a = argc > 1 ? String(argv[1]) : String("");
    if (a == "check") ceUpdateRequestCheck();
    else if (a == "install") ceUpdateRequestInstall();
    else if (a.length()) { Serial.println(F("usage: update [check|install]")); return; }
    Serial.printf("this build %s, latest %s, state %s%s%s\n", ceVersion(),
                  ceUpdateLatest().length() ? ceUpdateLatest().c_str() : "?", NAMES[ceUpdateState()],
                  ceUpdateError().length() ? ", " : "", ceUpdateError().c_str());
  }
  else if (cmd == "unlink") { dmrUnlinkRequested = true; Serial.println(F("disconnect (4000) requested")); }
  else if (cmd == "txtest") { dmrTestTxRequested = true; Serial.println(F("test transmission requested")); }
  else if (cmd == "reboot") { Serial.println(F("rebooting")); Serial.flush(); delay(200); ESP.restart(); }
  else if (cmd == "about" || cmd == ORIGIN_SERIAL_COMMAND) printOriginInfo();
  else Serial.println(F("unknown command, type help"));
}

void pollConsole()
{
  improvTick();
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (improvFeed((uint8_t)c)) continue;          // Improv Wi-Fi packet from the online installer
    if (c == '\r' || c == '\n') {
      if (lineLen > 0) {
        lineBuf[lineLen] = '\0';
        runLine(lineBuf);
        lineLen = 0;
      }
    } else if (lineLen < sizeof(lineBuf) - 1) {
      lineBuf[lineLen++] = c;
    } else {
      lineLen = 0;   // line too long: drop it
    }
  }
}
