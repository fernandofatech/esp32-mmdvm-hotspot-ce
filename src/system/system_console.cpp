/*
 * system_console.cpp - Serial console (USB) for setup, status and diagnostics
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include <esp_log.h>
#include "src/system/net_resolve.h"   // netHostByName(): WiFi.hostByName is not task-safe
#include <nvs.h>
#include "src/system/system_console.h"
#include "src/system/system_logger.h"
#include "src/system/system_origin.h"
#include "src/system/system_power.h"
#include "src/system/system_activity.h"
#include "src/system/system_ceupdate.h"
#include "src/system/system_wifi.h"
#include "src/system/system_improv.h"
#include "src/system/system_tgdir.h"
#include "src/system/system_profiles.h"
#include "src/system/system_extras.h"
#include "src/system/system_bmapi.h"
#include "src/system/system_hose.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/system/system_rfcmd.h"
#include "src/mmdvm/mmdvm_mode.h"
#include "src/mmdvm/mmdvm_ysf.h"
#include "src/mmdvm/mmdvm_ysf2dmr.h"
#include "src/system/system_ysfdir.h"
#include "src/system/system_fcsdir.h"
#include "src/mmdvm/mmdvm_dstar.h"
#include "src/system/system_dstardir.h"
#include "src/mmdvm/mmdvm_m17.h"
#include "src/system/system_m17dir.h"
#include "src/system/system_xlxdir.h"
#include "src/system/system_telemetry.h"
#include "src/boards/board.h"
#include "include/config.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include <esp_heap_caps.h>
#include "src/system/ce_logic.h"
#include <esp_system.h>
#include <mbedtls/base64.h>
#include <LittleFS.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
#endif
#if defined(BOARD_CE_MAX)
#include "src/display/touch_xpt2046.h"
#endif

#define CONSOLE_WIFI_SLOTS 6

extern String firmwareVersion;
extern String modemFirmwareVersion;
extern String userCallsign;
extern bool webEnabled;
extern uint32_t userDmrId;
extern uint8_t userDmrSsid;
extern uint32_t dmrRxFreq, dmrTxFreq;
extern uint8_t dmrColorCode, dmrRfPower;
extern int32_t mmdvmRxOffset, mmdvmTxOffset;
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

static char lineBuf[1024];   // long enough for a BrandMeister API key (set bmkey ...)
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
  // USB-Serial-JTAG: never block a task when nobody reads the port (it used to stall the logger). 1 ms, not 0:
  // with 0 the retry counter in HWCDC::write() starts at 0, wraps, and a full buffer holds the task for weeks.
  Serial.setTxTimeoutMs(1);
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

void consoleFillStatus(JsonDocument &doc)
{
  doc["version"] = ceVersion();           // Community Edition release (what users report)
  doc["edition"] = CE_EDITION_NAME;
  doc["fw"] = firmwareVersion;
  doc["board"] = BOARD.id;
  doc["uptime_s"] = (uint32_t)(millis() / 1000);
  doc["reset_reason"] = (int)esp_reset_reason();
  doc["reset"] = resetReasonName((int)esp_reset_reason());   // as a word: "brownout", "task watchdog"...
  JsonObject mem = doc["mem"].to<JsonObject>();
  mem["heap_free"] = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  mem["heap_min"] = heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL);
  mem["heap_largest"] = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL);
  mem["dma_largest"] = heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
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
  doc["mode"] = mmdvmModeKey(mmdvmActiveMode);     // multi-mode: the active voice mode
  d["state"] = dmrStateName(dmrState);
  d["network"] = dmrNetworkName(dmrServerInUse());
  d["server"] = dmrServerInUse();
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
  d["talker_alias"] = dmrTalkerAlias;
  d["self_only"] = dmrSelfOnly;
  d["net_filled_bursts"] = dmrNetFilledBursts;
  doc["tot_s"] = rfTotSeconds;                    // TX time limit for calls from the radio, 0 = off
  doc["tot_hits"] = rfTotHits;
#if BOARD_HAS_TFT
  float v; int pct; bool usb;
  if (tftBatteryStatus(v, pct, usb)) {
    JsonObject b = doc["battery"].to<JsonObject>();
    b["v"] = serialized(String(v, 2));
    b["pct"] = pct;
    b["usb"] = usb;
    b["present"] = tftBatteryPresent();
    if (tftBatteryRemainingMin() >= 0) b["remaining_min"] = tftBatteryRemainingMin();
    float cf, craw; int cleft;
    tftBatteryCalState(cf, craw, cleft);
    b["cal"] = serialized(String(cf, 4));
    b["cal_src"] = tftBatteryCalSource();
  }
#endif
}

void consoleFillStats(JsonDocument &doc)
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
  doc["last_nak"] = dmrText(s.lastNakStage);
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
  doc["modem_stalls"] = s.modemStalls;
  doc["modem_queue_max"] = s.modemQueueMax;
  doc["data_rf_calls"] = s.dataRfCalls;
  doc["data_rf_frames"] = s.dataRfFrames;
  doc["data_net_calls"] = s.dataNetCalls;
  doc["data_net_frames"] = s.dataNetFrames;
}

// "heap": every block of the internal RAM heaps, to see what splits the free space. The walk runs
// under the heap lock, so it only copies into a PSRAM table; printing comes after.
struct HeapBlk { uint32_t addr, size; bool used; char peek[13]; };
struct HeapWalk { HeapBlk *b; int n, cap; };
static bool heapWalkCb(walker_heap_into_t, walker_block_info_t blk, void *u)
{
  HeapWalk *w = (HeapWalk *)u;
  if (w->n >= w->cap) return false;
  HeapBlk &e = w->b[w->n++];
  e.addr = (uint32_t)(uintptr_t)blk.ptr;
  e.size = blk.size;
  e.used = blk.used;
  const uint8_t *p = (const uint8_t *)blk.ptr;
  for (int i = 0; i < 12; i++) e.peek[i] = (blk.used && blk.size > (size_t)i && p[i] >= 32 && p[i] < 127) ? (char)p[i] : '.';
  e.peek[12] = 0;
  return true;
}

static void cmdHeap(bool all)
{
  HeapWalk w;
  w.cap = 1500;
  w.n = 0;
  w.b = (HeapBlk *)heap_caps_malloc(w.cap * sizeof(HeapBlk), MALLOC_CAP_SPIRAM);
  if (!w.b) { Serial.println(F("no PSRAM for the table")); return; }
  heap_caps_walk(MALLOC_CAP_INTERNAL, heapWalkCb, &w);
  Serial.printf("internal: free %u, largest %u, DMA largest %u, blocks %d\n",
                (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
                (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL), w.n);
  // Without "all": only the free blocks of 512 bytes or more and the used blocks between them
  for (int i = 0; i < w.n; i++) {
    const HeapBlk &e = w.b[i];
    bool near = false;
    for (int k = i - 2; k <= i + 2; k++)
      if (k >= 0 && k < w.n && !w.b[k].used && w.b[k].size >= 512) near = true;
    if (!all && !near) continue;
    Serial.printf("%08lx %6lu %s %s\n", (unsigned long)e.addr, (unsigned long)e.size, e.used ? "U" : "-", e.used ? e.peek : "");
    if ((i & 31) == 31) delay(5);
  }
  heap_caps_free(w.b);
}

static void cmdHelp()
{
  Serial.println(F(
      "Commands:\n"
      "  version                 Community Edition version of this firmware\n"
      "  status                  one-line JSON status (@status)\n"
      "  stats                   network and audio counters (@stats)\n"
      "  telemetry [send]        what the anonymous ping sends (hotspot.moretes.com); send = now\n"
      "  diag                    readable diagnosis: Wi-Fi, DNS, master, latency, audio\n"
      "  heap [all]              internal RAM blocks around the free space (fragmentation)\n"
      "  jitter [result]         30 s ping test to the DMR master: latency, jitter, lost pings\n"
      "  support                 support file for bug reports (secrets removed)\n"
      "  aprs [now]              APRS-IS position report: status, or send one now\n"
      "  log on|off              echo the log on this port\n"
      "  logs [n]                last n lines of the log (default 40)\n"
      "  fs                      LittleFS: total, used, free and every file with its size\n"
      "  wifi list               configured networks (no passwords)\n"
      "  wifi scan               visible networks\n"
      "  wifi add <ssid> [pass]  store in the first free slot (quote names with spaces)\n"
      "  wifi use <slot>         connect to that saved network now\n"
      "  wifi del <slot>         clear a slot (0-5)\n"
      "  get <key>               callsign id essid rx tx cc power server server2 port options single ta self flip\n"
      "                          lat lon location description url privacy lang\n"
      "                          rxoffset txoffset (Hz, applied live) caltx rfcmd webauth\n"
      "                          tot (TX time limit in s for calls from the radio, 0 = off, default 180)\n"
      "                          telemetry (anonymous ping, 0 = off) map (callsign on the public map)\n"
      "                          batcal: 'set batcal 4.07' = multimeter reading of the cell, on battery;\n"
      "                          'set batcal full' = the battery is full now (USB out, ~3 min); also done by\n"
      "                          itself after a long charge; 'set batcal default' resets\n"
      "  set <key> <value>       same keys, plus password; saved at once\n"
      "  calib                   frequency offsets and the BER of the last RF call\n"
      "  reconnect               log in to the DMR network again\n"
      "  unlink                  drop the dynamic talkgroups (sends 4000)\n"
      "  tg <number>             link a talkgroup from the hotspot\n"
      "  xlx                     DMR on an XLX reflector: reflector, module, link state\n"
      "  xlx list [text]         XLX reflectors (number, address, module, country)\n"
      "  xlx link <nnn> [module] use XLX reflector nnn as the DMR network, module A-Z\n"
      "  xlx module <A-Z>        another module on the same reflector\n"
      "  xlx off                 back to the DMR master (BrandMeister, ...)\n"
      "  fav [list|add <tg> [name]|del <tg>]  favourite talkgroups\n"
      "  profile [list]          configuration profiles (network + radio), * = active\n"
      "  profile save <n> [name] save the current network/radio settings as profile n (1-5)\n"
      "  profile load <n>        apply profile n and reconnect (no restart)\n"
      "  profile rename <n> <name> | profile del <n>\n"
      "  hose [all|country]      BrandMeister talkgroups active now (connects ~15 s)\n"
      "  private <call|id>       private call mode: calls from your radio go to that station\n"
      "  private off             end private call mode (also after 10 min without a call)\n"
      "  bm static               static (and dynamic) talkgroups of this hotspot on BrandMeister / TGIF\n"
      "  bm add <tg> [slot]      add a static talkgroup (slot 2 when not given)\n"
      "  bm del <tg> [slot]      remove a static talkgroup\n"
      "  bm drop                 drop the dynamic talkgroups (BrandMeister API)\n"
      "  set bmkey|tgifkey <key> API key for the BrandMeister / TGIF Manager (get: set or not set)\n"
      "  power [performance|balanced|saver]  power profile\n"
      "  txtest                  2 s test transmission on the radio (own ID to TG 9, TS2)\n"
      "  screen next|prev|push|hold   use the TFT like the knob (turn, push, hold)\n"
      "  screenshot              TFT picture as base64 RGB565 (tools/screenshot.py makes a PNG)\n"
      "  bootlogo reset          TFT: back to the default boot screen\n"
      "  demo [n]                show sample call n (0-3) on the screen, for photos and docs\n"
      "  today                   calls, airtime and busiest talkgroups of the day (JSON)\n"
      "  mode [dmr|ysf|dstar|p25|nxdn|m17|ysf2dmr|nxdn2dmr|dmr2ysf|dmr2nxdn|off]\n"
      "                          show or switch the active mode (no reboot)\n"
      "  xmode                   C4FM > DMR cross mode: talkgroup, state, counters\n"
      "  xmode tg <number>       talkgroup for C4FM > DMR (saved; linked at once when active)\n"
      "  xmode on                switch to C4FM > DMR (same as mode ysf2dmr)\n"
      "  ysf                     YSF: reflector, link state, packets, last callers\n"
      "  ysf link <number|name>  link a reflector from the list (ysf link host:port for others)\n"
      "  ysf unlink              unlink and forget the reflector\n"
      "  ysf find <text>         search the reflector list\n"
      "  ysf fav [<number>]      list favourites or toggle one\n"
      "  ysf fcs <room>          link an FCS room (00450, FCS00450 or FCS004-50)\n"
      "  ysf fcs list [server]   FCS servers, or the named rooms of one (ysf fcs list 4)\n"
      "  ysf fcs find <text>     search the FCS room names\n"
      "  ysf fcs fav [<room>]    list favourite rooms or toggle one"
      "\n  dstar                   D-Star: reflector, link state, packets, last callers\n"
      "  dstar link <refl> <mod> link a reflector + module (XLX123 B, DCS001 C, XRF012 A)\n"
      "  dstar unlink            unlink and forget the reflector\n"
      "  dstar find <text>       search the D-Star reflector list\n"
      "  dstar fav [<refl> <mod>] list favourites or toggle one\n"
      "  dstar module <A-Z>      this hotspot's module (RPT1 = callsign + module)\n"
      "  p25 | nxdn              P25 / NXDN: talkgroup, link state, packets, last callers\n"
      "  p25|nxdn link <tg> [host[:port]]  link a talkgroup (reflector)\n"
      "  p25|nxdn unlink         unlink and forget the talkgroup\n"
      "  p25|nxdn find <text>    search the reflector list\n"
      "  p25|nxdn fav [<tg>]     list favourites or toggle one\n"
      "  p25 nac <hex> | nxdn ran <n>  access code of your radio (NAC 293, RAN 1)\n"
      "  p25|nxdn follow on|off  link the talkgroup the radio calls (TG 9999 unlinks)\n"
      "  update [check|list]    online update: newest of the channel, versions on GitHub\n"
      "  update channel stable|beta    choose the update channel\n"
      "  update install [<version>]    install the newest, or any listed version (rollback)\n"
      "  reboot\n"
      "  about                   project, authors and license"));
#ifdef CE_HAS_M17
  Serial.println(F(
      "  m17                     M17: reflector, link state, packets, last callers\n"
      "  m17 link <refl> <mod>   link a reflector + module from the list (m17 link M17-XOR C)\n"
      "  m17 host <refl> <host> [port] <mod>  link a reflector that is not in the list\n"
      "  m17 unlink              unlink and forget the reflector\n"
      "  m17 parrot              3 s test to #PARROT and back (reflector round trip)\n"
      "  m17 find <text>         search the M17 reflector list\n"
      "  m17 suffix <A-Z|0-9>    last letter of the hotspot's name on the reflector (H)\n"
      "  m17 txl <0-255>         M17 TX level (0 = global)"));
#endif
#if defined(BOARD_CE_MAX)
  Serial.println(F(
      "  touch                   raw touch readings for 5 s (to calibrate)\n"
      "  get touchcal            touch calibration: xmin xmax ymin ymax swap invx invy\n"
      "  set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]   raw value at the left/right and\n"
      "                          top/bottom edge (after swap), saved; 'set touchcal default' resets it"));
#endif
}

// C4FM > DMR cross mode (mmdvm_ysf2dmr.h)
static void cmdXmode(int argc, char *argv[])
{
  if (argc > 2 && String(argv[1]) == "tg") {
    long tg = atol(argv[2]);
    if (!ysf2dmrSetTg((uint32_t)max(0L, tg), "console")) { Serial.println(F("talkgroup 1-16776415 (not 4000 or 9990)")); return; }
    Serial.printf("C4FM > DMR talkgroup %ld%s\n", tg,
                  mmdvmActiveMode == MMDVM_MODE_YSF2DMR ? " (linking)" : " (used when the mode is active: xmode on)");
    return;
  }
  if (argc > 1 && String(argv[1]) == "on") {
    mmdvmRequestMode(MMDVM_MODE_YSF2DMR, "console");
    Serial.println(F("switching to C4FM > DMR"));
    return;
  }
  if (argc > 1) { Serial.println(F("xmode | xmode tg <number> | xmode on")); return; }
  bool on = mmdvmActiveMode == MMDVM_MODE_YSF2DMR;
  Serial.printf("C4FM > DMR: %s; talkgroup %s; DMR ID %lu; DMR network %s\n", on ? "active" : "not active (xmode on)",
                ysf2dmrTg ? String(ysf2dmrTg).c_str() : "none (xmode tg <n>)", (unsigned long)userDmrId,
                dmrLoggedIn ? "connected" : "not connected");
  if (ysf2dmrNotice()[0]) Serial.printf("note: %s\n", ysf2dmrNotice());
  Serial.println(F("set the C4FM radio to DN (V/D mode 2); VW / FR voice cannot be converted"));
  Serial.println(ysf2dmrStatusJson());
}

static void cmdMode(int argc, char *argv[])
{
  if (argc > 1) {
    String m = argv[1];
    m.toLowerCase();
    uint8_t mode = (m == "off" || m == "none") ? (uint8_t)MMDVM_MODE_NONE : mmdvmModeFromName(m.c_str());
    if (mode == MMDVM_MODE_NONE && m != "off" && m != "none") { Serial.println(F("mode dmr|ysf|dstar|p25|nxdn|m17|ysf2dmr|nxdn2dmr|dmr2ysf|dmr2nxdn|off")); return; }
    if (!mmdvmRequestMode(mode, "console")) { Serial.printf("%s is not available in this firmware yet\n", mmdvmModeName(mode)); return; }
    Serial.printf("switching to %s\n", mmdvmModeName(mode));
    return;
  }
  Serial.printf("active mode: %s%s\n", mmdvmModeName(mmdvmActiveMode), mmdvmModeSwitching() ? " (switching)" : "");
  Serial.print(F("available:"));
  for (uint8_t m = 1; m < MMDVM_MODE_COUNT; m++) if (mmdvmModeImplemented(m)) Serial.printf(" %s", mmdvmModeKey(m));
  Serial.println();
  const MmdvmCoreStats &c = mmdvmCoreStats;
  Serial.printf("core: modem frames %lu, tx frames %lu, queue drops %lu, underruns %lu, status %lu, modem modes 0x%02X, space %u\n",
                (unsigned long)c.modemFrames, (unsigned long)c.txFrames, (unsigned long)c.queueDrops,
                (unsigned long)c.underruns, (unsigned long)c.statusReplies, c.modemModes, c.modemSpace);
  if (c.lastSwitchError[0]) Serial.printf("last switch error: %s\n", c.lastSwitchError);
}

void cmdP25Nxdn(bool p25, int argc, char *argv[]);   // system_console_p25nxdn.cpp

static void printReflector(const YsfReflector &r)
{
  Serial.printf("  %05lu  %-16s %-14s%s\n", (unsigned long)r.id, r.name, r.desc, ysfIsFavorite(r.id) ? "  *" : "");
}

static void printFcsRoom(uint32_t room)
{
  char name[10];
  fcsRoomName(room, name);
  const FcsRoom *r = fcsDirFind(room);
  Serial.printf("  %s  %-28s%s\n", name, r ? r->name : "", fcsIsFavorite(room) ? "  *" : "");
}

static void cmdYsfFcs(int argc, char *argv[])
{
  String a = argc > 2 ? String(argv[2]) : String("");
  String al = a;
  al.toLowerCase();
  fcsDirRequest();
  if (al == "list") {
    const FcsDirData *d = fcsDirData();
    if (argc > 3) {
      long srv = String(argv[3]).toInt();
      String sa = argv[3];
      sa.toUpperCase();
      if (sa.startsWith("FCS")) srv = sa.substring(3).toInt();
      if (srv <= 0 || srv > 999) { Serial.println(F("ysf fcs list <server number, e.g. 4 or FCS004>")); return; }
      int first, n = fcsDirServerRooms((uint16_t)srv, first);
      for (int i = 0; i < n; i++) printFcsRoom(d->rooms[first + i].id);
      if (!n) {
        char sn[7];
        fcsServerName((uint16_t)srv, sn);
        Serial.printf("no room names for %s%s; rooms %s-00 to %s-99 can be linked by number\n", sn,
                      fcsDirState() == FSD_READY ? "" : " (room list not loaded)", sn, sn);
      }
      return;
    }
    int sc = d ? d->serverCount : FCS_KNOWN_SERVER_COUNT;
    for (int i = 0; i < sc; i++) {
      char sn[7];
      fcsServerName(d ? d->servers[i] : FCS_KNOWN_SERVERS[i], sn);
      Serial.printf("  %s  %3u named rooms\n", sn, d ? d->serverRooms[i] : 0);
    }
    Serial.printf("%d servers%s\n", sc, fcsDirState() == FSD_READY ? "" : fcsDirState() == FSD_LOADING ?
                  " (room list loading)" : " (room list not available: built-in servers)");
    return;
  }
  if (al == "find") {
    if (fcsDirState() != FSD_READY) { Serial.println(F("room list not loaded yet, try again in a moment")); return; }
    String t = argc > 3 ? String(argv[3]) : String("");
    for (int i = 4; i < argc; i++) { t += ' '; t += argv[i]; }
    const FcsRoom *res[30];
    int n = fcsDirSearch(t.c_str(), res, 30);
    for (int i = 0; i < n; i++) printFcsRoom(res[i]->id);
    Serial.printf("%d found%s\n", n, n == 30 ? " (first 30)" : "");
    return;
  }
  if (al == "fav") {
    if (argc > 3) {
      uint32_t room;
      if (!fcsParseRoom(argv[3], room)) { Serial.println(F("ysf fcs fav <room>")); return; }
      Serial.println(fcsToggleFavorite(room) ? F("added") : F("removed"));
    }
    for (int i = 0; i < fcsFavoriteCount; i++) printFcsRoom(fcsFavorites[i]);
    return;
  }
  uint32_t room;
  if (a.length() && fcsParseRoom(a.c_str(), room)) {
    char name[10];
    fcsRoomName(room, name);
    ysfRequestFcs(room);
    Serial.printf("linking to FCS room %s\n", name);
    return;
  }
  Serial.println(F("ysf fcs <room>|list [server]|find <text>|fav [<room>]   (room: 00450, FCS00450 or FCS004-50)"));
}

static void cmdYsf(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("");
  sub.toLowerCase();
  if (sub == "fcs") { cmdYsfFcs(argc, argv); return; }
  if (sub == "link" && argc > 2) {
    String a = argv[2];
    for (int i = 3; i < argc; i++) { a += ' '; a += argv[i]; }
    bool digits = a.length() > 0;
    for (size_t i = 0; i < a.length(); i++) if (!isdigit((unsigned char)a[i])) digits = false;
    const YsfReflector *r = digits ? ysfDirFind(a.toInt()) : ysfDirFindName(a.c_str());
    if (r) { ysfRequestLink(r->id, r->name, r->host, r->port); Serial.printf("linking to %s\n", r->name); return; }
    int colon = a.lastIndexOf(':');
    if (!digits && colon > 0) {
      long port = a.substring(colon + 1).toInt();
      String host = a.substring(0, colon);
      if (port > 0 && port < 65536) { ysfRequestLink(0, host.c_str(), host.c_str(), port); Serial.printf("linking to %s\n", a.c_str()); return; }
    }
    ysfDirRequest();
    Serial.println(ysfDirState() == YSD_READY ? F("not in the reflector list (ysf find <text>)")
                                              : F("reflector list not loaded yet, try again in a moment"));
    return;
  }
  if (sub == "unlink") { ysfRequestUnlink(); Serial.println(F("unlink requested")); return; }
  if (sub == "find") {
    ysfDirRequest();
    if (ysfDirState() != YSD_READY) { Serial.println(F("reflector list not loaded yet, try again in a moment")); return; }
    String t = argc > 2 ? String(argv[2]) : String("");
    for (int i = 3; i < argc; i++) { t += ' '; t += argv[i]; }
    const YsfReflector *res[30];
    int n = ysfDirSearch(t.c_str(), res, 30);
    for (int i = 0; i < n; i++) printReflector(*res[i]);
    Serial.printf("%d found%s\n", n, n == 30 ? " (first 30)" : "");
    return;
  }
  if (sub == "fav") {
    if (argc > 2) {
      long id = atol(argv[2]);
      if (id < 1 || id > 99999) { Serial.println(F("ysf fav <number>")); return; }
      Serial.println(ysfToggleFavorite(id) ? F("added") : F("removed"));
    }
    for (int i = 0; i < ysfFavoriteCount; i++) {
      const YsfReflector *r = ysfDirFind(ysfFavorites[i]);
      if (r) printReflector(*r);
      else Serial.printf("  %05lu\n", (unsigned long)ysfFavorites[i]);
    }
    return;
  }
  if (sub.length() && sub != "status") { Serial.println(F("ysf [status|link <n>|unlink|find <text>|fav [<n>]|fcs <room>|fcs list]")); return; }
  if (ysfOnFcs()) {
    const FcsRoom *r = fcsDirFind(ysfSettings.reflId);
    Serial.printf("active mode %s; FCS room %s%s%s (%s:%u), %s, callsign %.6s\n", mmdvmModeName(mmdvmActiveMode),
                  ysfSettings.reflName, r ? " " : "", r ? r->name : "", ysfSettings.reflHost, ysfSettings.reflPort,
                  ysfLinkStateName(ysfLinkState()), userCallsign.c_str());
  } else {
    Serial.printf("active mode %s; reflector %s (%s:%u), %s, gateway %s%s%s\n", mmdvmModeName(mmdvmActiveMode),
                  ysfSettings.reflName[0] ? ysfSettings.reflName : "none", ysfSettings.reflHost, ysfSettings.reflPort,
                  ysfLinkStateName(ysfLinkState()), userCallsign.c_str(), ysfSettings.suffix[0] ? "-" : "", ysfSettings.suffix);
  }
  const YsfStats &s = ysfStats;
  Serial.printf("packets in %lu out %lu, frames in %lu out %lu, polls %lu/%lu answered, duplicates %lu, reconnects %lu, FICH repairs %lu\n",
                (unsigned long)s.pktIn, (unsigned long)s.pktOut, (unsigned long)s.dataIn, (unsigned long)s.dataOut,
                (unsigned long)s.pollReplies, (unsigned long)s.polls, (unsigned long)s.duplicates,
                (unsigned long)s.reconnects, (unsigned long)s.fichRepairs);
  Serial.printf("calls: %lu from the radio, %lu from the reflector; hang %u s, TX level %s, low deviation %s\n",
                (unsigned long)s.rfCalls, (unsigned long)s.netCalls, ysfSettings.hang,
                ysfSettings.txLevel ? String(ysfSettings.txLevel).c_str() : "global", ysfSettings.lowDev ? "on" : "off");
  YsfCaller c[8];
  int n = ysfLastCallers(c, 8);
  time_t now = time(nullptr);
  for (int i = 0; i < n; i++)
    Serial.printf("  %-10s %s  %lu s ago, %u s\n", c[i].call, c[i].rf ? "RF " : "NET",
                  (unsigned long)(now > (time_t)c[i].epoch ? now - c[i].epoch : 0), c[i].secs);
}

extern bool dmrServerEspNow;

static void cmdXlx(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("");
  sub.toLowerCase();
  if (sub == "list" || sub == "find") {
    xlxDirRequest();
    const XlxDirData *d = xlxDirData();
    if (!d) {
      Serial.println(xlxDirState() == XLD_FAILED ? F("XLX list download failed (see logs), try again: xlx list")
                                                 : F("XLX list loading, try again in a moment"));
      return;
    }
    String t = argc > 2 ? String(argv[2]) : String("");
    t.toLowerCase();
    int shown = 0, found = 0;
    for (int i = 0; i < d->count; i++) {
      const XlxReflector &r = d->entries[i];
      if (t.length()) {
        String hay = String(r.num) + " " + r.host + " " + r.country;
        hay.toLowerCase();
        if (hay.indexOf(t) < 0) continue;
      }
      found++;
      if (shown < 60) {
        Serial.printf("  XLX%s %-15s %c  %s\n", r.num, r.host, r.module ? r.module : '-', r.country);
        shown++;
      }
    }
    Serial.printf("%d found%s (of %d)\n", found, found > shown ? ", first 60: add a search text" : "", d->count);
    return;
  }
  if (sub == "link") {
    if (argc < 3) { Serial.println(F("xlx link <nnn> [module], e.g. xlx link 950 D")); return; }
    char m = 0;
    if (argc > 3 && !(m = xlxParseModule(argv[3]))) { Serial.println(F("module: A-Z")); return; }
    if (!dmrXlxLink(argv[2], m, "console")) {
      Serial.println(xlxDirState() == XLD_READY ? F("not in the XLX list (xlx list <text>)") : F("reflector number: 3 digits or letters, e.g. 950"));
      return;
    }
    Serial.printf("XLX%s module %c: logging in again%s\n", dmrXlx.num, dmrXlx.module,
                  dmrServerEspNow ? " (not while the hotspot is an ESP-NOW relay)" : "");
    return;
  }
  if (sub == "module") {
    char m = argc > 2 ? xlxParseModule(argv[2]) : 0;
    if (!dmrXlx.num[0]) { Serial.println(F("no XLX reflector chosen: xlx link <nnn> <module>")); return; }
    if (!m) { Serial.printf("module %c (xlx module <A-Z>)\n", dmrXlx.module); return; }
    dmrXlxSetModule(m, "console");
    Serial.printf("XLX%s module %c\n", dmrXlx.num, m);
    return;
  }
  if (sub == "off") { dmrXlxOff("console"); Serial.println(F("XLX off: logging in to the master again")); return; }
  if (sub.length() && sub != "status") { Serial.println(F("xlx [status|list [text]|link <nnn> [module]|module <A-Z>|off]")); return; }
  if (!dmrXlx.num[0]) { Serial.println(F("XLX off (DMR network: the master). xlx link <nnn> <module> to use a reflector")); return; }
  const XlxReflector *r = xlxDirFind(dmrXlx.num);
  Serial.printf("XLX%s (%s%s%s), module %c, %s, linked module %c%s\n", dmrXlx.num, dmrXlx.host[0] ? dmrXlx.host : "address not known yet",
                r && r->country[0] ? ", " : "", r ? r->country : "", dmrXlx.module,
                dmrLoggedIn && dmrXlxActive() ? "logged in" : dmrText(dmrLoginStatus).c_str(),
                dmrXlxLinkedModule ? (char)dmrXlxLinkedModule : '-', dmrServerEspNow ? " (inactive: ESP-NOW relay)" : "");
  Serial.println(F("Radio: TG 6 on TS2 (group call) talks on the module; private call 4001-4026 = A-Z, 4000 unlinks"));
}

static void cmdDstar(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("");
  sub.toLowerCase();
  // "XLX123 B", "XLX123B" or "xlx 123 b": name and module from the rest of the line
  auto nameModule = [&](int from, String &name, char &module) -> bool {
    String a;
    for (int i = from; i < argc; i++) a += argv[i];
    a.trim();
    a.toUpperCase();
    if (a.length() < 7) return false;
    module = a[a.length() - 1];
    name = a.substring(0, a.length() - 1);
    char n[7];
    if (module < 'A' || module > 'Z' || !dstarNormaliseReflector(name.c_str(), n)) return false;
    name = n;
    return true;
  };
  if (sub == "link") {
    String name;
    char module;
    if (!nameModule(2, name, module)) { Serial.println(F("dstar link <reflector> <module>, e.g. dstar link XLX123 B")); return; }
    if (dstarReflectorProto(name.c_str()) == DSP_DPLUS)
      Serial.println(F("REF (DPlus) reflectors need a registered gateway and are not supported; try the XLX / DCS one"));
    dstarRequestLink(name.c_str(), module);
    Serial.printf("linking to %s %c%s\n", name.c_str(), module, mmdvmActiveMode == MMDVM_MODE_DSTAR ? "" : " (when D-Star is the active mode: mode dstar)");
    return;
  }
  if (sub == "unlink") { dstarRequestUnlink(); Serial.println(F("unlink requested")); return; }
  if (sub == "find") {
    dstarDirRequest();
    if (dstarDirState() != DSD_READY) { Serial.println(F("reflector list not loaded yet, try again in a moment")); return; }
    String t = argc > 2 ? String(argv[2]) : String("");
    const DStarReflector *res[30];
    int n = dstarDirSearch(t.c_str(), res, 30);
    for (int i = 0; i < n; i++) Serial.printf("  %-7s %-6s %s\n", res[i]->name, dstarProtoName((DStarProto)res[i]->proto), res[i]->host);
    Serial.printf("%d found%s\n", n, n == 30 ? " (first 30)" : "");
    return;
  }
  if (sub == "fav") {
    if (argc > 2) {
      String name;
      char module;
      if (!nameModule(2, name, module)) { Serial.println(F("dstar fav <reflector> <module>")); return; }
      Serial.println(dstarToggleFavorite(name.c_str(), module) ? F("added") : F("removed"));
    }
    for (int i = 0; i < dstarFavoriteCount; i++) Serial.printf("  %.6s %c\n", dstarFavorites[i], dstarFavorites[i][6]);
    return;
  }
  if (sub == "module") {
    char m = argc > 2 ? (char)toupper((unsigned char)argv[2][0]) : 0;
    if (m < 'A' || m > 'Z' || (argc > 2 && argv[2][1])) { Serial.printf("module %c (dstar module <A-Z>)\n", dstarSettings.module); return; }
    dstarSettings.module = m;
    dstarSaveSettings();
    if (dstarSettings.reflName[0] && mmdvmActiveMode == MMDVM_MODE_DSTAR) dstarRequestLink(dstarSettings.reflName, dstarSettings.reflModule);
    Serial.printf("module %c: set RPT1 on the radio to \"%-7.7s%c\"\n", m, userCallsign.c_str(), m);
    return;
  }
  if (sub.length() && sub != "status") { Serial.println(F("dstar [status|link <refl> <mod>|unlink|find <text>|fav [<refl> <mod>]|module <A-Z>]")); return; }
  Serial.printf("active mode %s; reflector %s (%s), %s; hotspot %s module %c\n", mmdvmModeName(mmdvmActiveMode),
                dstarSettings.reflName[0] ? dstarLinkedName().c_str() : "none",
                dstarSettings.reflName[0] ? dstarProtoName(dstarReflectorProto(dstarSettings.reflName)) : "-",
                dstarLinkStateName(dstarLinkState()), userCallsign.c_str(), dstarSettings.module);
  const DStarStats &s = dstarStats;
  Serial.printf("packets in %lu out %lu, polls %lu in %lu out, frames RF %lu NET %lu (filled %lu, duplicates %lu), "
                "header CRC errors %lu, frames without header %lu, reconnects %lu\n",
                (unsigned long)s.pktIn, (unsigned long)s.pktOut, (unsigned long)s.pollsIn, (unsigned long)s.pollsOut,
                (unsigned long)s.framesRf, (unsigned long)s.framesNet, (unsigned long)s.framesFilled,
                (unsigned long)s.duplicates, (unsigned long)s.crcErrors, (unsigned long)s.noHeader, (unsigned long)s.reconnects);
  Serial.printf("calls: %lu from the radio, %lu from the reflector, %lu UR commands; TX level %s, replies %s, auto-link %s\n",
                (unsigned long)s.rfCalls, (unsigned long)s.netCalls, (unsigned long)s.commands,
                dstarSettings.txLevel ? String(dstarSettings.txLevel).c_str() : "global", dstarSettings.replies ? "on" : "off",
                dstarSettings.autoLink ? "on" : "off");
  DStarCaller c[8];
  int n = dstarLastCallers(c, 8);
  time_t now = time(nullptr);
  for (int i = 0; i < n; i++)
    Serial.printf("  %-8s%s%-4s %s  %lu s ago, %u s  %s\n", c[i].call, c[i].suffix[0] ? "/" : " ", c[i].suffix,
                  c[i].rf ? "RF " : "NET", (unsigned long)(now > (time_t)c[i].epoch ? now - c[i].epoch : 0), c[i].secs, c[i].text);
}

#ifdef CE_HAS_M17
// m17 [status|link <refl> <mod>|host <refl> <host> [port] <mod>|unlink|parrot|find <text>|suffix X|txl N]
static void cmdM17(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("");
  sub.toLowerCase();
  auto modArg = [&](int i) -> char {
    if (i >= argc || argv[i][1]) return 0;
    char m = (char)toupper((unsigned char)argv[i][0]);
    return (m >= 'A' && m <= 'Z') ? m : 0;
  };
  const char *later = mmdvmActiveMode == MMDVM_MODE_M17 ? "" : " (when M17 is the active mode: mode m17)";
  if (sub == "link") {
    char m = modArg(3);
    if (argc != 4 || !m || !m17RequestLink(argv[2], m)) { Serial.println(F("m17 link <reflector> <module>, e.g. m17 link M17-XOR C")); return; }
    Serial.printf("linking to %s %c%s\n", argv[2], m, later);
    return;
  }
  if (sub == "host") {
    char m = modArg(argc - 1);
    uint16_t port = argc == 6 ? (uint16_t)atoi(argv[4]) : 0;
    if ((argc != 5 && argc != 6) || !m || (argc == 6 && !port) || !m17RequestLink(argv[2], m, argv[3], port)) {
      Serial.println(F("m17 host <reflector> <host> [port] <module>, e.g. m17 host M17-XXX ref.example.org 17000 A"));
      return;
    }
    Serial.printf("linking to %s at %s%s\n", m17LinkedName().c_str(), m17Settings.host, later);
    return;
  }
  if (sub == "unlink") { m17RequestUnlink(); Serial.println(F("unlink requested")); return; }
  if (sub == "parrot") {
    Serial.println(m17RequestParrot() ? F("parrot test started: 3 s to #PARROT, see the logs for the answer")
                                      : F("not linked: link a reflector first"));
    return;
  }
  if (sub == "find") {
    m17DirRequest();
    if (m17DirState() != M7D_READY) { Serial.println(F("reflector list not loaded yet, try again in a moment")); return; }
    String t = argc > 2 ? String(argv[2]) : String("");
    t.toLowerCase();
    const M17DirData *d = m17DirData();
    int n = 0;
    for (int i = 0; d && i < d->count && n < 30; i++) {
      String h = String(d->entries[i].name) + " " + d->entries[i].host;
      h.toLowerCase();
      if (t.length() && h.indexOf(t) < 0) continue;
      Serial.printf("  %-8s %s:%u\n", d->entries[i].name, d->entries[i].host, d->entries[i].port);
      n++;
    }
    Serial.printf("%d found%s\n", n, n == 30 ? " (first 30)" : "");
    return;
  }
  if (sub == "suffix") {
    char c = argc > 2 && !argv[2][1] ? (char)toupper((unsigned char)argv[2][0]) : 0;
    if (!isalnum((unsigned char)c)) { Serial.printf("suffix %c (m17 suffix <A-Z|0-9>)\n", m17Settings.suffix); return; }
    m17Settings.suffix = c;
    m17SaveSettings();
    if (m17Settings.reflName[0] && mmdvmActiveMode == MMDVM_MODE_M17)
      m17RequestLink(m17Settings.reflName, m17Settings.reflModule, m17Settings.host, m17Settings.port);
    Serial.printf("suffix %c\n", c);
    return;
  }
  if (sub == "txl") {
    if (argc < 3) { Serial.printf("txl %u (0 = global)\n", m17Settings.txLevel); return; }
    m17Settings.txLevel = (uint8_t)constrain(atoi(argv[2]), 0, 255);
    m17SaveSettings();
    if (mmdvmActiveMode == MMDVM_MODE_M17) mmdvmReapplyConfig();
    Serial.printf("txl %u\n", m17Settings.txLevel);
    return;
  }
  if (sub.length() && sub != "status") {
    Serial.println(F("m17 [status|link <refl> <mod>|host <refl> <host> [port] <mod>|unlink|parrot|find <text>|suffix X|txl N]"));
    return;
  }
  Serial.printf("active mode %s; reflector %s%s, %s\n", mmdvmModeName(mmdvmActiveMode),
                m17Settings.reflName[0] ? m17LinkedName().c_str() : "none", m17Settings.host[0] ? " (host typed by hand)" : "",
                m17LinkStateName(m17LinkState()));
  const M17Stats &s = m17Stats;
  Serial.printf("packets in %lu out %lu, pings %lu, LSF from the radio %lu (bad %lu, late entry %lu), frames RF %lu NET %lu, "
                "bit errors %lu, CRC errors %lu, reconnects %lu\n",
                (unsigned long)s.pktIn, (unsigned long)s.pktOut, (unsigned long)s.pings, (unsigned long)s.lsfRf,
                (unsigned long)s.lsfBad, (unsigned long)s.lateEntry, (unsigned long)s.framesRf, (unsigned long)s.framesNet,
                (unsigned long)s.bitErrors, (unsigned long)s.crcErrors, (unsigned long)s.reconnects);
  Serial.printf("calls: %lu from the radio, %lu from the reflector, %lu commands, parrot %lu sent %lu back; suffix %c, TX level %s, auto-link %s\n",
                (unsigned long)s.rfCalls, (unsigned long)s.netCalls, (unsigned long)s.commands, (unsigned long)s.parrotSent,
                (unsigned long)s.parrotBack, m17Settings.suffix,
                m17Settings.txLevel ? String(m17Settings.txLevel).c_str() : "global", m17Settings.autoLink ? "on" : "off");
  M17Caller c[8];
  int n = m17LastCallers(c, 8);
  time_t now = time(nullptr);
  for (int i = 0; i < n; i++)
    Serial.printf("  %-9s > %-9s %s  %lu s ago, %u s\n", c[i].call, c[i].dst, c[i].rf ? "RF " : "NET",
                  (unsigned long)(now > (time_t)c[i].epoch ? now - c[i].epoch : 0), c[i].secs);
}
#endif

// LittleFS use: total / used / free, then every file (downloaded lists, caches, logos) with its size
static void fsList(File dir, const String &path, int depth, size_t &files)
{
  for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
    String p = path + "/" + f.name();
    if (f.isDirectory()) { if (depth < 4) fsList(f, p, depth + 1, files); }
    else { Serial.printf("  %8u  %s\n", (unsigned)f.size(), p.c_str()); files++; }
    f.close();
  }
}

static void cmdFs()
{
  size_t total = LittleFS.totalBytes(), used = LittleFS.usedBytes();
  if (!total) { Serial.println(F("LittleFS is not mounted")); return; }
  Serial.printf("LittleFS: %u KB total, %u KB used, %u KB free (%u%% used)\n", (unsigned)(total / 1024),
                (unsigned)(used / 1024), (unsigned)((total - used) / 1024), (unsigned)(used * 100 / total));
  File root = LittleFS.open("/");
  size_t files = 0;
  if (root) { fsList(root, "", 0, files); root.close(); }
  Serial.printf("%u files (sizes in bytes; the file system also uses blocks for its own records)\n", (unsigned)files);
}

// Readable diagnosis; also part of the support file (supportWrite)
void consoleWriteDiag(Print &out)
{
  out.println(F("--- diagnosis ---"));
  // Wi-Fi
  if (WiFi.status() == WL_CONNECTED) {
    int rssi = WiFi.RSSI();
    out.printf("Wi-Fi     OK  %s, %d dBm (%s), IP %s\n", WiFi.SSID().c_str(), rssi,
                  rssi > -60 ? "good" : rssi > -72 ? "fair" : "weak: expect audio gaps", WiFi.localIP().toString().c_str());
  } else if (ethConnected) {
    out.println(F("Network   OK  Ethernet"));
  } else {
    out.println(F("Wi-Fi     --  not connected (wifi list / wifi add)"));
  }
  // DNS + master
  String srv = dmrServerInUse();
  IPAddress ip;
  unsigned long t0 = millis();
  bool dnsOk = (WiFi.status() == WL_CONNECTED || ethConnected) && (ip.fromString(srv) || netHostByName(srv.c_str(), ip) == 1);
  if (dnsOk) out.printf("DNS       OK  %s -> %s (%lu ms)\n", srv.c_str(), ip.toString().c_str(), millis() - t0);
  else       out.printf("DNS       --  cannot resolve %s\n", srv.c_str());
  out.printf("Network   %s  %s, state %s\n", dmrState == DMR_STATE::CONNECTED ? "OK" : "--",
                dmrNetworkName(srv).c_str(), dmrStateName(dmrState));
  if (dmrNetStats.naks)
    out.printf("          last refusal at stage %s (%lu s ago)\n", dmrText(dmrNetStats.lastNakStage).c_str(),
                  (millis() - dmrNetStats.lastNakMs) / 1000);
  if (dmrNetStats.pongs)
    out.printf("Latency   %s  %u ms (min %u, max %u), %u/%u pings answered\n",
                  dmrNetStats.rttMs < 250 ? "OK" : "!!", dmrNetStats.rttMs, dmrNetStats.rttMinMs, dmrNetStats.rttMaxMs,
                  dmrNetStats.pongs, dmrNetStats.pings);
  // Audio
  out.printf("Audio     %s  %u calls, %u frames, %u underruns, %u dropped, %u overlapping ignored\n",
                dmrNetStats.modemUnderruns == 0 ? "OK" : "!!", dmrNetStats.netCalls, dmrNetStats.netFrames,
                dmrNetStats.modemUnderruns, dmrNetStats.netQueueDrops, dmrNetStats.netContention);
  out.printf("Data      --  SMS/GPS from the radio %u calls (%u frames sent), from the network %u calls (%u frames)\n",
                dmrNetStats.dataRfCalls, dmrNetStats.dataRfFrames, dmrNetStats.dataNetCalls, dmrNetStats.dataNetFrames);
  out.printf("TX limit  %s  %u s (0 = off), %u transmissions cut\n", rfTotHits ? "!!" : "OK", rfTotSeconds, rfTotHits);
  out.printf("Modem     %s  %s\n", modemFirmwareVersion.length() ? "OK" : "--",
                modemFirmwareVersion.length() ? modemFirmwareVersion.c_str() : "no answer");
  out.printf("Memory    %s  %u KB free internal (min %u KB), %u KB PSRAM\n",
                heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) > 20000 ? "OK" : "!!",
                heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024, heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024,
                heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024);
  {
    nvs_stats_t nst;
    if (nvs_get_stats(NULL, &nst) == ESP_OK && nst.total_entries)
      out.printf("Settings  %s  NVS %u of %u entries used, %u free\n", nst.free_entries > 40 ? "OK" : "!!",
                 (unsigned)nst.used_entries, (unsigned)nst.total_entries, (unsigned)nst.free_entries);
  }
  if (dmrNetStats.foreignPackets)
    out.printf("Security  !!  %u packets from addresses other than the master were ignored\n", dmrNetStats.foreignPackets);
  out.println(F("-----------------"));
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
  else if (key == "ta") out = dmrTalkerAlias ? "1" : "0";
  else if (key == "self") out = dmrSelfOnly ? "1" : "0";
  else if (key == "lat") out = hotspotLatitude;
  else if (key == "lon") out = hotspotLongitude;
  else if (key == "location") out = hotspotLocation;
  else if (key == "description") out = hotspotDescription;
  else if (key == "url") out = hotspotUrl;
  else if (key == "flip") out = tftFlip ? "1" : "0";
  else if (key == "webauth") out = webEnabled ? "1" : "0";
#if BOARD_HAS_TFT
  else if (key == "lang") out = tftLangCode(tftLang);
  else if (key == "batcal") out = tftBatteryCalString();
#endif
#if defined(BOARD_CE_MAX)
  else if (key == "touchcal") out = touchCalString() + "   (xmin xmax ymin ymax swap invx invy)";
#endif
  else if (key == "privacy") out = tftPrivacy ? "1" : "0";
  else if (key == "rxoffset") out = String(mmdvmRxOffset);
  else if (key == "txoffset") out = String(mmdvmTxOffset);
  else if (key == "caltx") out = calibTxFollowEnabled ? "1" : "0";
  else if (key == "rfcmd") out = rfCmdEnabled ? "1" : "0";
  else if (key == "tot") out = String(rfTotSeconds);
  else if (key == "telemetry") out = telemetryEnabled ? "1" : "0";
  else if (key == "map") out = telemetryMap ? "1" : "0";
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
  else if (key == "ta") dmrTalkerAlias = n != 0;
  else if (key == "self") dmrSelfOnly = n != 0;
  else if (key == "lat") hotspotLatitude = val;
  else if (key == "lon") hotspotLongitude = val;
  else if (key == "location") hotspotLocation = val;
  else if (key == "description") hotspotDescription = val;
  else if (key == "url") hotspotUrl = val;
  else if (key == "flip") tftFlip = n != 0;           // the TFT task re-applies the rotation at once
  else if (key == "webauth") webEnabled = n != 0;     // web login on/off (lost password: serial = physical access)
#if BOARD_HAS_TFT
  else if (key == "lang") {                           // screen language: en es pt it fr ja nl zh
    int i = tftLangIndex(val.c_str());
    if (i < 0) { Serial.println(F("lang: en, es, pt, it, fr, ja, nl or zh")); return; }
    tftLang = i;
    tftLangChosen = true;
  }
  else if (key == "batcal") {                          // battery calibration, own NVS namespace, applied at once
    String err;
    if (!tftBatterySetCal(val, err)) { Serial.println(err); return; }
    Serial.println(err.length() ? err : "saved: " + tftBatteryCalString());
    return;
  }
#endif
#if defined(BOARD_CE_MAX)
  else if (key == "touchcal") {                        // touch calibration, own NVS namespace, applied at once
    String err;
    if (!touchSetCal(val, err)) { Serial.println(err); return; }
    Serial.println("saved: " + touchCalString());
    return;
  }
#endif
  else if (key == "rxoffset" || key == "txoffset") {     // frequency correction in Hz, sent to the modem at once
    if (n < -100000 || n > 100000 || (n == 0 && val != "0")) { Serial.println(F("offset: -100000..100000 Hz")); return; }
    if (key == "rxoffset") mmdvmRxOffset = n; else mmdvmTxOffset = n;
    saveSettings();
    modemRetuneRequested = true;
    Serial.println(F("saved; applied to the modem between transmissions"));
    return;
  }
  else if (key == "caltx") calibTxFollowEnabled = n != 0;
  else if (key == "rfcmd") rfCmdEnabled = n != 0;
  else if (key == "tot") {                             // TX time limit in s, every mode, applied at once
    if (n < 0 || n > 3600 || (n == 0 && val != "0")) { Serial.println(F("tot: 0-3600 s (0 = off)")); return; }
    rfTotSeconds = n;
    saveSettings();
    Serial.println(F("saved; applies to the next transmission"));
    return;
  }
  else if (key == "telemetry" || key == "map") {        // anonymous ping / show on the public map
    bool was = telemetryEnabled;
    if (key == "telemetry") telemetryEnabled = n != 0; else telemetryMap = n != 0;
    saveSettings();
    if (was && !telemetryEnabled) { telemetryRequestForget(); Serial.println(F("telemetry off; the server record is deleted")); }
    else if (telemetryEnabled) { telemetryRequestNow(); Serial.println(F("saved; ping sent now ('telemetry' shows it)")); }
    else Serial.println(F("saved"));
    return;
  }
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
    int n = wifiScanSync();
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

// Configuration profiles (system_profiles.h). Passwords are never printed: only "password set".
static void cmdProfile(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("list");
  int n = argc > 2 ? atoi(argv[2]) : 0;
  String name;
  for (int i = 3; i < argc; i++) { if (name.length()) name += ' '; name += argv[i]; }
  bool needN = sub == "save" || sub == "load" || sub == "del" || sub == "rename";
  if (needN && (n < 1 || n > PROFILE_MAX)) { Serial.printf("profile number 1-%d\n", PROFILE_MAX); return; }
  if (sub == "save") {
    Serial.println(profileSaveCurrent(n, name) ? F("saved") : F("could not save (LittleFS)"));
  } else if (sub == "load") {
    ProfileResult r = profileLoad(n);
    Serial.println(profileResultText(r));
    if (r == PROF_RESTART) { Serial.flush(); profileRestartSoon(1500); }
    return;
  } else if (sub == "del") {
    Serial.println(profileDelete(n) ? F("deleted") : F("no such profile"));
  } else if (sub == "rename") {
    Serial.println(profileRename(n, name) ? F("renamed") : F("no such profile, or empty name"));
  } else if (sub != "list") {
    Serial.println(F("profile list | save <n> [name] | load <n> | rename <n> <name> | del <n>"));
    return;
  }
  int active = profileActive();
  int shown = 0;
  for (int i = 1; i <= PROFILE_MAX; i++) {
    ProfileSummary p;
    if (!profileSummary(i, p)) continue;
    shown++;
    Serial.printf("%c%d %-16s %-14s %s  RX %lu TX %lu CC %u  TG %s  %d favs%s  password %s\n",
                  i == active ? '*' : ' ', i, p.name.c_str(), p.network.c_str(),
                  p.espnow ? "" : p.server.c_str(), (unsigned long)p.rx, (unsigned long)p.tx, p.cc,
                  p.tg ? String(p.tg).c_str() : "-", p.favCount, p.single ? ", one TG" : "",
                  p.hasPassword ? "set" : "not set");
  }
  if (!shown) Serial.println(F("no profiles yet: profile save 1 [name]"));
}

// BrandMeister / TGIF Manager: the call runs in the web server task; wait here for the answer
static void cmdBm(int argc, char *argv[])
{
  String sub = argc > 1 ? String(argv[1]) : String("static");
  BmOp op = sub == "static" || sub == "list" ? BMOP_LIST : sub == "add" ? BMOP_ADD
          : sub == "del" || sub == "remove" ? BMOP_DEL : sub == "drop" ? BMOP_DROP : BMOP_NONE;
  if (op == BMOP_NONE) { Serial.println(F("bm static | bm add <tg> [slot] | bm del <tg> [slot] | bm drop")); return; }
  uint8_t net = bmApiNet();
  if (net == BMNET_OTHER) { Serial.println(F("bm: the DMR master is not BrandMeister or TGIF")); return; }
  long tg = 0, slot = 2;
  if (op == BMOP_ADD || op == BMOP_DEL) {
    tg = argc > 2 ? atol(argv[2]) : 0;
    slot = argc > 3 ? atol(argv[3]) : 2;
    if (tg < 1 || tg > 16777215 || slot < 0 || slot > 2) { Serial.println(F("bm: talkgroup number, slot 0-2")); return; }
  }
  if (bmApiBusy()) { Serial.println(F("bm: busy, try again in a moment")); return; }
  bmApiRequest(op, tg, slot);
  unsigned long t0 = millis();
  while (bmApiBusy() && millis() - t0 < 45000) vTaskDelay(50 / portTICK_PERIOD_MS);
  BmApiState *s = (BmApiState *)ps_malloc(sizeof(BmApiState));
  if (!s) s = (BmApiState *)malloc(sizeof(BmApiState));
  if (!s) return;
  bmApiSnapshot(s);
  bool bm = s->net == BMNET_BM;                       // names from the BrandMeister list (not for TGIF)
  Serial.printf("%s, device %lu\n", bmApiNetName(net), (unsigned long)s->deviceId);
  if (s->busy) Serial.println(F("still waiting for the network (bm static later)"));
  else if (s->err != BME_NONE)
    Serial.printf("error: %s (HTTP %d%s%s)\n", bmApiErrText(s->err), s->http, s->detail[0] ? ", " : "", s->detail);
  else if (op != BMOP_LIST) Serial.println(F("done"));
  if (s->devFound) Serial.printf("  %s, master %ld, last seen %s\n", s->devCallsign, s->devMaster, s->devLastSeen);
  if (s->net == BMNET_TGIF && s->fetched)
    Serial.printf("  static TG %s, limit %d per slot, TS1 %s, TS2 %s\n", s->tgifEnabled ? "enabled" : "disabled",
                  s->tgifLimit, s->tgifTs1 ? "yes" : "no", s->tgifTs2 ? "yes" : "no");
  if (s->fetched) {
    Serial.printf("  static talkgroups: %d\n", s->staticCount);
    for (int i = 0; i < s->staticCount; i++)
      Serial.printf("    TG %-8lu TS%u %s\n", (unsigned long)s->statics[i].tg, s->statics[i].slot, bm ? tgDirName(s->statics[i].tg) : "");
  }
  if (s->dynamicCount >= 0) {
    Serial.printf("  dynamic talkgroups: %d\n", s->dynamicCount);
    for (int i = 0; i < s->dynamicCount; i++)
      Serial.printf("    TG %-8lu TS%u %s\n", (unsigned long)s->dynamics[i].tg, s->dynamics[i].slot, bm ? tgDirName(s->dynamics[i].tg) : "");
  }
  free(s);
}

// BrandMeister talkgroups active now (the BM LIVE screen page): keeps the feed open 15 s, waits up to
// 8 s for the first events when it was closed, then prints the table
static void cmdHose(int argc, char *argv[])
{
  if (argc > 1) {
    String a = argv[1];
    if (a == "all") hoseSetAllTalkgroups(true);
    else if (a == "country") hoseSetAllTalkgroups(false);
    else { Serial.println(F("hose [all|country]")); return; }
  }
  if (!hoseOnBrandmeister()) { Serial.println(F("BrandMeister only: the hotspot is on another DMR network")); return; }
  bool wasOpen = hoseState() == HOSE_LIVE;
  hoseKeepAlive(15000);
  if (!wasOpen) {
    Serial.println(F("connecting to the BrandMeister Last Heard feed..."));
    for (int i = 0; i < 80 && (hoseState() != HOSE_LIVE || i < 30); i++) vTaskDelay(pdMS_TO_TICKS(100));
  }
  static const char *const STATE[] = {"off", "connecting", "live", "feed unavailable (retrying)", "not BrandMeister", "no network"};
  uint16_t home = hoseHomeCountry();
  const char *cn = home ? tgDirCountryName(home) : nullptr;
  Serial.printf("feed: %s, %lu events, filter: %s\n", STATE[hoseState()], (unsigned long)hoseMessageCount(),
                hoseCountryFilterActive() ? (cn ? cn : "my country") : "all of BrandMeister");
  HoseItem rows[12];
  int n = hoseSnapshot(rows, 12);
  if (!n) { Serial.println(F("  no talkgroups yet")); return; }
  for (int i = 0; i < n; i++) {
    char age[12];
    if (rows[i].live) snprintf(age, sizeof(age), "now %lus", (unsigned long)rows[i].ageS);
    else snprintf(age, sizeof(age), "%lus ago", (unsigned long)rows[i].ageS);
    Serial.printf("  TG %-8lu %-27s %-9s %-10s%s\n", (unsigned long)rows[i].tg, rows[i].tgName,
                  tftPrivacy ? "N0CALL" : rows[i].call[0] ? rows[i].call : "-", age,
                  rows[i].tg == dmrLinkedTg[2] ? "  (linked)" : "");
  }
}

static void runLine(char *line)
{
  char *argv[10];
  int argc = tokenize(line, argv, 10);                 // "set touchcal" takes 7 values
  if (argc == 0) return;
  powerActivity();
  String cmd = argv[0];
  cmd.toLowerCase();

  if (cmd == "help" || cmd == "?") cmdHelp();
  else if (cmd == "version") Serial.println(String("Community Edition ") + ceVersion() + " (" + firmwareVersion + ")");
  else if (cmd == "status") { JsonDocument d; consoleFillStatus(d); printJson("status", d); }
  else if (cmd == "stats") { JsonDocument d; consoleFillStats(d); printJson("stats", d); }
  else if (cmd == "telemetry") {                     // what the anonymous ping sends, exactly
    if (argc > 1 && String(argv[1]) == "send") { telemetryRequestNow(); Serial.println(F("ping queued")); }
    else {
      Serial.printf("telemetry %s, show on map %s, last ping: %s\n", telemetryEnabled ? "on" : "off",
                    telemetryMap ? "on" : "off", telemetryLastResult().c_str());
      Serial.println(String("sends to ") + TELEMETRY_URL + ":");
      Serial.println(telemetryPayload());
    }
  }
  else if (cmd == "diag") consoleWriteDiag(Serial);
  else if (cmd == "heap") cmdHeap(argc > 1 && String(argv[1]) == "all");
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
  else if (cmd == "fs") cmdFs();
  else if (cmd == "wifi") cmdWifi(argc, argv);
  else if ((cmd == "get" || cmd == "set") && argc >= 2 && (String(argv[1]) == "bmkey" || String(argv[1]) == "tgifkey")) {
    uint8_t net = String(argv[1]) == "bmkey" ? BMNET_BM : BMNET_TGIF;
    if (cmd == "get") Serial.printf("%s = %s\n", argv[1], bmApiKeySet(net) ? "set" : "not set");
    else if (argc < 3) Serial.printf("set %s <key>   (set %s - removes it)\n", argv[1], argv[1]);
    else {
      String k = String(argv[2]);
      if (k == "-" || k == "none") k = "";                // "set bmkey -" removes the key
      bool ok = bmApiSetKey(net, k.c_str());
      memset(lineBuf, 0, sizeof(lineBuf));                // the key does not stay in the line buffer
      Serial.println(ok ? (k.length() ? "saved" : "removed") : "not saved (too long?)");
    }
  }
  else if (cmd == "bm") cmdBm(argc, argv);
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
  else if (cmd == "calib") {
    bool onAir;
    float ber = dmrRfBer(onAir);
    Serial.printf("rx offset %ld Hz, tx offset %ld Hz, TX follows RX in Calibrate: %s\n", (long)mmdvmRxOffset,
                  (long)mmdvmTxOffset, calibTxFollowEnabled ? "yes" : "no");
    if (ber < 0) Serial.println(F("BER: no RF call measured yet (key up on your radio)"));
    else Serial.printf("BER %.1f%% (%s)%s\n", ber, onAir ? "call on the air" : "last RF call",
                       ber < 1 ? ", good" : ber < 3 ? ", fair: try calibrating" : ", high: calibrate (knob menu: Calibrate)");
  }
  else if (cmd == "reconnect") {
    dmrRequestReconnect(0);                   // logs out (RPTCL) and starts again on the main master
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
#ifdef CE_EDITION_BM
    if (k == "intro") { tftBmIntro(argc > 2 ? atol(argv[2]) : -1); Serial.println(F("ok")); return; }
#endif
    tftInputEvent(k == "prev" ? "left" : k == "push" ? "push" : k == "hold" ? "hold" : "right");
    Serial.println(F("ok"));
  }
  else if (cmd == "bootlogo" && argc > 1 && String(argv[1]) == "reset") {
    if (LittleFS.exists("/bootlogo_tft.bin")) LittleFS.remove("/bootlogo_tft.bin");
    tftReloadBootLogo(true);
    addLogMessage("[TFT] Boot screen back to the default (console)");
    Serial.println(F("ok: default boot screen"));
  }
#if defined(BOARD_CE_MAX)
  else if (cmd == "touch") {                           // raw touch readings for 5 s (printed by the TFT task)
    if (!touchMonitorStart(5000)) { Serial.println(F("touch: not started")); return; }
    Serial.println("touch: press the screen corners for 5 s; calibration " + touchCalString() +
                   " (xmin xmax ymin ymax swap invx invy)");
  }
#endif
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
    Serial.setTxTimeoutMs(1);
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
  else if (cmd == "hose") cmdHose(argc, argv);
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
  else if (cmd == "jitter") {
    if (argc > 1 && String(argv[1]) == "result") { jitterPrint(Serial); return; }
    if (jitterRunning()) { jitterPrint(Serial); return; }
    String why;
    if (jitterStart(true, &why)) Serial.printf("jitter test started: %d pings in about %d s, the result follows\n", JITTER_PINGS, JITTER_PINGS * JITTER_INTERVAL_MS / 1000);
    else Serial.println("jitter: " + why);
  }
  else if (cmd == "support") {
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
    Serial.setTxTimeoutMs(1000);                         // a reader is waiting: block instead of dropping
#endif
    Serial.println("@support " + supportFileName());
    supportWrite(Serial);
    Serial.println(F("@end"));
    Serial.flush();
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT && defined(ARDUINO_USB_MODE) && ARDUINO_USB_MODE
    Serial.setTxTimeoutMs(1);
#endif
  }
  else if (cmd == "aprs") {
    if (argc > 1 && String(argv[1]) == "now") {
      if (!aprsEnabled) { Serial.println(F("APRS is off: turn it on in the web interface (Messaging > APRS)")); return; }
      aprsRequestNow();
      Serial.println(F("position report requested (see logs)"));
      return;
    }
    aprsPrintStatus(Serial);
  }
  else if (cmd == "mode") cmdMode(argc, argv);
  else if (cmd == "ysf") cmdYsf(argc, argv);
  else if (cmd == "xmode") cmdXmode(argc, argv);
  else if (cmd == "dstar" || cmd == "d-star") cmdDstar(argc, argv);
#ifdef CE_HAS_M17
  else if (cmd == "m17") cmdM17(argc, argv);
#endif
  else if (cmd == "xlx") cmdXlx(argc, argv);
  else if (cmd == "p25") cmdP25Nxdn(true, argc, argv);
  else if (cmd == "nxdn") cmdP25Nxdn(false, argc, argv);
  else if (cmd == "update") {
    static const char *const NAMES[] = {"idle", "checking", "up to date", "update available", "check failed",
                                        "downloading", "install failed", "restarting"};
    String a = argc > 1 ? String(argv[1]) : String("");
    String b = argc > 2 ? String(argv[2]) : String("");
    if (a == "check") ceUpdateRequestCheck();
    else if (a == "install" && b.length()) ceUpdateRequestInstallTag(b);   // any listed version: rollback
    else if (a == "install") ceUpdateRequestInstall();
    else if (a == "channel" && (b == "stable" || b == "beta")) ceUpdateSetChannel(b == "beta" ? CE_CH_BETA : CE_CH_STABLE);
#if CE_EDITION_SWITCH
    else if (a == "edition" && (b == "bm" || b == "ce")) ceUpdateSetEdition(b == "bm" ? CE_ED_BM : CE_ED_COMMUNITY);
#endif
    else if (a == "list") {
      CeRelease r;
      if (!ceReleaseCount()) Serial.println(F("no list yet: update check"));
      for (int i = 0; ceReleaseGet(i, r); i++)
        Serial.printf("  %-24s %-6s %s%s\n", r.tag, r.beta ? "beta" : "stable", r.date,
                      ceUpdateLatest() == r.tag ? "  (newest in channel)" : "");
    }
    else if (a.length()) { Serial.println(F("usage: update [check | list | channel stable|beta | edition ce|bm | install [<version>]]")); return; }
    Serial.printf("this build %s, channel %s, edition %s, newest %s, state %s%s%s\n", ceVersion(),
                  ceUpdateChannel() == CE_CH_BETA ? "beta" : "stable",
                  ceUpdateEdition() == CE_ED_BM ? (ceUpdateSwitching() ? "bm (switch)" : "bm") : (ceUpdateSwitching() ? "ce (switch)" : "ce"),
                  ceUpdateLatest().length() ? ceUpdateLatest().c_str() : "?", NAMES[ceUpdateState()],
                  ceUpdateError().length() ? ", " : "", ceUpdateError().c_str());
  }
  else if (cmd == "profile" || cmd == "profiles") cmdProfile(argc, argv);
  else if (cmd == "unlink") { dmrUnlinkRequested = true; Serial.println(F("disconnect (4000) requested")); }
  else if (cmd == "txtest") { dmrTestTxRequested = true; Serial.println(F("test transmission requested")); }
  else if (cmd == "reboot") { Serial.println(F("rebooting")); Serial.flush(); delay(200); ESP.restart(); }
  else if (cmd == "about" || cmd == ORIGIN_SERIAL_COMMAND) printOriginInfo();
  else Serial.println(F("unknown command, type help"));
}

void pollConsole()
{
  improvTick();
  extrasConsoleTick();                             // jitter test result, when started here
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
