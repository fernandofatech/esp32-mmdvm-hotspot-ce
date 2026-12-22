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
 * WiFi System Module Implementation
 */

#include <esp_wifi.h>
#include "src/system/system_wifi.h"
#include "src/system/system_logger.h"
#include "include/config.h"
#include "src/services/service_mqtt.h"
#include "esp_netif.h"
#include "lwip/dns.h"
#include "ping/ping_sock.h"
#include <esp_heap_caps.h>

#include <ESPmDNS.h>
#include <atomic>

DNSServer dnsServer;

// External: Ethernet connection status
extern volatile bool ethConnected;
extern bool mdnsEnabled;
extern String mdnsHostname;
extern bool dnsFallbackEnabled;
extern String dnsFallbackIp;
extern String mqttWifiTaskTopic;

// External: WiFi slot arrays
#define WIFI_SLOT_COUNT 6
extern String wifiSlotLabel[WIFI_SLOT_COUNT];
extern String wifiSlotSsid[WIFI_SLOT_COUNT];
extern String wifiSlotPass[WIFI_SLOT_COUNT];

TaskHandle_t wifiTaskHandle = NULL;
bool softAPActive = false; // Track if Soft AP is running

extern void saveSettings();

// New credentials to try (Improv). Single writer (serial task) while IDLE, single reader (WiFi task)
// once REQUESTED; the atomic state is the hand-over, so no lock is needed.
static std::atomic<uint8_t> tryState{WIFI_TRY_IDLE};
static char trySsid[33];
static char tryPass[65];
static int trySaveSlot = 0;        // 0 = Default (Improv), WIFI_SAVE_ANY = wifiSlotFor()
static int trySavedSlot = -1;

bool wifiRequestTry(const String &ssid, const String &pass, int saveSlot)
{
  uint8_t st = tryState.load();
  if (st == WIFI_TRY_REQUESTED || st == WIFI_TRY_BUSY)
    return false;
  strlcpy(trySsid, ssid.c_str(), sizeof(trySsid));
  strlcpy(tryPass, pass.c_str(), sizeof(tryPass));
  trySaveSlot = saveSlot;
  trySavedSlot = -1;
  tryState.store(WIFI_TRY_REQUESTED);
  return true;
}

int wifiTrySavedSlot() { return trySavedSlot; }

// Where a network typed on the screen is saved: the slot that already has this name (new password),
// else the first free one, else the last slot that is neither Default (0) nor the network in use.
int wifiSlotFor(const String &ssid, bool *replaces)
{
  if (replaces) *replaces = false;
  for (int i = 0; i < WIFI_SLOT_COUNT; i++)
    if (wifiSlotUsed(wifiSlotSsid[i]) && wifiSlotSsid[i] == ssid) return i;
  for (int i = 1; i < WIFI_SLOT_COUNT; i++)
    if (!wifiSlotUsed(wifiSlotSsid[i])) return i;
  if (!wifiSlotUsed(wifiSlotSsid[0])) return 0;
  if (replaces) *replaces = true;
  for (int i = WIFI_SLOT_COUNT - 1; i > 0; i--)
    if (WiFi.status() != WL_CONNECTED || WiFi.SSID() != wifiSlotSsid[i]) return i;
  return WIFI_SLOT_COUNT - 1;
}

WifiTryState wifiTryState() { return (WifiTryState)tryState.load(); }

// Last disconnect reason and whether the station got as far as associating: a phone hotspot
// (iPhone above all) often associates fast and then takes well over 15 s to hand out an IP
static volatile uint8_t staLastReason = 0;
static volatile bool staAssociated = false;
volatile uint32_t wifiDisconnects = 0;          // since boot, for the telemetry error counters
static volatile bool staEverAssoc = false;    // sticky for one try: associated at some point
static volatile uint8_t tryCause = 0;
WifiTryCause wifiTryCause() { return (WifiTryCause)tryCause; }

extern String wifiSlotPass[WIFI_SLOT_COUNT];
bool wifiForgetSlot(int slot)
{
  if (slot < 0 || slot >= WIFI_SLOT_COUNT || !wifiSlotUsed(wifiSlotSsid[slot])) return false;
  bool inUse = WiFi.status() == WL_CONNECTED && WiFi.SSID() == wifiSlotSsid[slot];
  wifiSlotSsid[slot] = "-";          // "-" = empty slot (an empty string would load the build default)
  wifiSlotPass[slot] = "";
  wifiSlotLabel[slot] = "";
  saveSettings();
  addLogMessage("[WiFi] Slot " + String(slot) + " forgotten from the screen");
  if (inUse) WiFi.disconnect();      // the monitor loop joins another saved network (or setup mode)
  return true;
}

// Waits for an IP: 30 s for a network typed on the screen, stretched to 45 s once associated (the
// DHCP of a waking phone hotspot)
static bool waitStation(unsigned long startTime, bool (*abortIf)())
{
  while (WiFi.status() != WL_CONNECTED) {
    if (abortIf && abortIf()) return false;
    unsigned long limit = staAssociated ? 45000UL : 30000UL;
    if (millis() - startTime > limit) return false;
    vTaskDelay(250 / portTICK_PERIOD_MS);
  }
  return true;
}

void wifiTryClear()
{
  uint8_t st = tryState.load();
  if (st == WIFI_TRY_OK || st == WIFI_TRY_FAILED)
    tryState.store(WIFI_TRY_IDLE);
}

static bool tryRequested() { return tryState.load() == WIFI_TRY_REQUESTED; }

/*
 * Add fallback DNS server (called after DHCP completes)
 */
volatile int wifiSwitchSlot = -1;      // slot to connect to now (screen), -1 = none
volatile uint8_t wifiSwitchResult = 0;  // 0 = busy / none, 1 = connected, 2 = failed
static volatile bool switchBusy = false;  // the WiFi task is joining the network chosen on the screen

// A network chosen on the screen, by Improv or the console is being joined (asked for or under way).
// The TFT scan and wifiScanHold() keep out of the way meanwhile: two tasks driving the Wi-Fi driver at
// once rebooted a hotspot that was in setup mode (fix by PD2EMC, javastraat/esp32_mmdvm_hotspot adb9bd0).
bool wifiConnectBusy()
{
  uint8_t t = tryState.load();
  return t == WIFI_TRY_REQUESTED || t == WIFI_TRY_BUSY || wifiSwitchSlot >= 0 || switchBusy;
}

// A network was chosen while a scan still runs (the TFT Wi-Fi page starts one when it opens): let it
// finish before WiFi.begin(), so scan and connect never drive the Wi-Fi driver at the same time.
static void waitForScan()
{
  for (int i = 0; i < 60 && WiFi.scanComplete() == WIFI_SCAN_RUNNING; i++)
    vTaskDelay(pdMS_TO_TICKS(100));
}

void addFallbackDNS()
{
  if (!dnsFallbackEnabled)
    return;
  ip_addr_t dns_fallback;
  ipaddr_aton(dnsFallbackIp.c_str(), &dns_fallback);
  dns_setserver(2, &dns_fallback); // Index 2 = tertiary/fallback DNS
  addLogMessage("[Network] Fallback DNS added: " + dnsFallbackIp);
  publishMqtt(mqttWifiTaskTopic.c_str(),
              "{\"event\":\"dns_fallback_added\",\"ip\":\"" + dnsFallbackIp + "\"}");
}

void initWiFiTask()
{
  BaseType_t result = xTaskCreatePinnedToCore(
      wifiTask,
      "WiFi Task",
      WIFI_TASK_STACK,
      NULL,
      WIFI_TASK_PRIORITY,
      &wifiTaskHandle,
      0 // Run on core 0 (network stack)
  );
  if (result != pdPASS)
    log_e("[WiFi] Task creation FAILED! Free heap: %u", ESP.getFreeHeap());
}

/*
 * Start Soft AP fallback mode
 */
void startSoftAP()
{
  if (softAPActive)
    return;

  extern String wifiApSsid;
  extern String wifiApPassword;
  extern uint8_t wifiApChannel;

  addLogMessage("[WiFi Task] Starting Soft AP fallback...");
  publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"softap_starting\"}");
  WiFi.mode(WIFI_AP_STA); // Allow both AP and STA
  WiFi.softAP(wifiApSsid.c_str(), wifiApPassword.c_str(), wifiApChannel);

  softAPActive = true;
  String apIp = WiFi.softAPIP().toString();

  // Start captive portal DNS: redirect every domain to the AP IP
  dnsServer.start(53, "*", WiFi.softAPIP());
  addLogMessage("[WiFi Task] Captive portal DNS started");

  addLogMessage("[WiFi Task] Soft AP started: " + wifiApSsid);
  addLogMessage("[WiFi Task] AP IP: " + apIp);
  publishMqtt(mqttWifiTaskTopic.c_str(),
              "{\"event\":\"softap_started\",\"ssid\":\"" + wifiApSsid + "\",\"ip\":\"" + apIp + "\"}");

  // Start mDNS on AP
  if (mdnsEnabled)
  {
    if (MDNS.begin(mdnsHostname.c_str()))
    {
      addLogMessage("[WiFi Task] mDNS started on AP: " + mdnsHostname + ".local");
      publishMqtt(mqttWifiTaskTopic.c_str(),
                  "{\"event\":\"mdns_started\",\"hostname\":\"" + mdnsHostname + ".local\",\"interface\":\"ap\"}");
      MDNS.addService("http", "tcp", WEB_SERVER_PORT);
    }
  }
}

/*
 * Stop Soft AP when regular connection is available
 */
void stopSoftAP()
{
  if (!softAPActive)
    return;

  addLogMessage("[WiFi Task] Stopping Soft AP (network available)");
  publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"softap_stopped\"}");
  dnsServer.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  softAPActive = false;
}

static volatile unsigned long scanHoldUntil = 0;

bool wifiScanHeld() { return scanHoldUntil && (long)(scanHoldUntil - millis()) > 0; }

void wifiScanHold(uint32_t ms)
{
  if (!ms) { scanHoldUntil = 0; return; }
  // A chosen network is being joined: that connect goes first, a hold would make it give up
  // (tryConnectSlot) and a disconnect from another task would cut it off
  if (wifiConnectBusy()) return;
  scanHoldUntil = (millis() + ms) | 1;
  // Not connected: a connection attempt may be running, and it would abort the scan
  if (WiFi.status() != WL_CONNECTED) WiFi.disconnect(false, false);
}

static SemaphoreHandle_t scanMutex()
{
  static SemaphoreHandle_t m = xSemaphoreCreateRecursiveMutex();
  return m;
}
bool wifiScanLock(uint32_t ms) { return xSemaphoreTakeRecursive(scanMutex(), pdMS_TO_TICKS(ms)) == pdTRUE; }
void wifiScanUnlock() { xSemaphoreGiveRecursive(scanMutex()); }

int wifiScanSync()
{
  wifiScanHold(15000);
  vTaskDelay(pdMS_TO_TICKS(200));
  int n = WiFi.scanNetworks(false, false);
  for (int i = 0; i < 2 && n < 0; i++) {                    // failed: try again, now nothing competes
    vTaskDelay(pdMS_TO_TICKS(300));
    n = WiFi.scanNetworks(false, false);
  }
  wifiScanHold(2000);                                       // a moment to read the results
  return n < 0 ? 0 : n;
}

/*
 * A network with several access points under one name (mesh pods, repeaters): by default the
 * ESP32 stops at the first one it hears, often a far, weak one, and the attempt times out. Scan
 * every channel and join the strongest.
 */
static void strongestAp()
{
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
  WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
}

/*
 * WiFi.begin() right after a disconnect or a scan: the driver may still be busy and refuse the
 * connect at once (WL_CONNECT_FAILED). Nothing is then attempted and the caller would wait the
 * whole timeout for nothing (the "does not join a saved network after boot" bug). Ask again.
 */
static wl_status_t beginStation(const char *ssid, const char *pass)
{
  strongestAp();
  wl_status_t r = WiFi.begin(ssid, pass);
  if (r != WL_CONNECT_FAILED) return r;
  // begin() stored the network but its connect call was refused; a plain connect now goes through.
  // Only when the driver really holds this network (begin() may have refused before storing it,
  // e.g. an SSID over 32 characters, and a connect would then join the previous network).
  wifi_config_t held;
  if (esp_wifi_get_config(WIFI_IF_STA, &held) != ESP_OK ||
      strncmp((const char *)held.sta.ssid, ssid, sizeof(held.sta.ssid)) != 0) {
    addLogMessage("[WiFi Task] The Wi-Fi driver refused this network (name or password too long?)");
    return r;
  }
  for (int i = 0; i < 4; i++) {
    esp_err_t e = esp_wifi_connect();
    if (e == ESP_OK) return WL_IDLE_STATUS;
    vTaskDelay(pdMS_TO_TICKS(250));
  }
  addLogMessage("[WiFi Task] The Wi-Fi driver refused the connection request");
  return r;
}

/*
 * Try connecting to a single WiFi slot. Returns true if connected.
 * Checks for Ethernet connection and respects timeout.
 */
bool tryConnectSlot(int slot)
{
  if (!wifiSlotUsed(wifiSlotSsid[slot]) || wifiScanHeld())
    return false;

  extern uint8_t wifiMaxRetries;
  String label = wifiSlotLabel[slot].isEmpty() ? String(slot) : wifiSlotLabel[slot];
  addLogMessage("[WiFi Task] Trying slot " + String(slot) + " (" + label + "): " + wifiSlotSsid[slot]);
  publishMqtt(mqttWifiTaskTopic.c_str(),
              "{\"event\":\"connecting\",\"slot\":" + String(slot) +
              ",\"label\":\"" + label + "\",\"ssid\":\"" + wifiSlotSsid[slot] + "\"}");

  WiFi.disconnect();
  // Own copies: the web page may save this slot (a new String) while the driver reads it
  String ssid = wifiSlotSsid[slot], pass = wifiSlotPass[slot];
  staAssociated = false;
  beginStation(ssid.c_str(), pass.c_str());

  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED)
  {
    if (tryRequested())
      return false; // new credentials (Improv) go first
    if (wifiScanHeld())
      return false; // a scan was asked for: it goes first, the loop tries again after it
    if (ethConnected)
    {
      addLogMessage("[WiFi Task] Ethernet connected - WiFi optional");
      publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"eth_connected_wifi_optional\"}");
      return false;
    }
    if (millis() - startTime > (staAssociated ? 45000UL : (unsigned long)WIFI_CONNECT_TIMEOUT))
    {
      addLogMessage("[WiFi Task] Slot " + String(slot) + " (" + label + ") timeout");
      publishMqtt(mqttWifiTaskTopic.c_str(),
                  "{\"event\":\"connect_timeout\",\"slot\":" + String(slot) +
                  ",\"label\":\"" + label + "\"}");
      return false;
    }
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
  return true;
}

/*
 * Saved slots that are on the air now, strongest first. Returns how many went into order[].
 * 0 when the scan sees none of them (or fails): then the caller falls back to the slot order,
 * which still reaches a hidden network.
 */
static int visibleSlotsByRssi(int order[WIFI_SLOT_COUNT])
{
  if (!wifiScanLock(3000)) return 0;               // someone else is scanning: use the slot order
  int n = WiFi.scanNetworks(false, false);
  if (n <= 0) { WiFi.scanDelete(); wifiScanUnlock(); return 0; }
  int best[WIFI_SLOT_COUNT];
  for (int i = 0; i < WIFI_SLOT_COUNT; i++) best[i] = -1000;
  for (int k = 0; k < n; k++)
  {
    String ssid = WiFi.SSID(k);
    int rssi = WiFi.RSSI(k);
    for (int i = 0; i < WIFI_SLOT_COUNT; i++)
      if (wifiSlotUsed(wifiSlotSsid[i]) && wifiSlotSsid[i] == ssid && rssi > best[i]) best[i] = rssi;
  }
  WiFi.scanDelete();
  wifiScanUnlock();
  int count = 0;
  for (int i = 0; i < WIFI_SLOT_COUNT; i++)
    if (best[i] > -1000) order[count++] = i;
  for (int a = 1; a < count; a++)          // few items: insertion sort by signal
    for (int b = a; b > 0 && best[order[b]] > best[order[b - 1]]; b--)
    { int t = order[b]; order[b] = order[b - 1]; order[b - 1] = t; }
  for (int i = 0; i < count; i++)
    addLogMessage("[WiFi Task] On the air: " + wifiSlotSsid[order[i]] + " (" + String(best[order[i]]) + " dBm)");
  return count;
}

/*
 * Try the saved networks: the ones on the air first, strongest first, then (if none of those
 * connects) every slot in order (0=Default, 1-5), which also covers hidden networks.
 * Returns true if any connected.
 */
bool tryAllSlots(bool visibleOnly = false)
{
  int order[WIFI_SLOT_COUNT];
  bool tried[WIFI_SLOT_COUNT] = {false};
  int count = (ethConnected || tryRequested() || wifiScanHeld()) ? 0 : visibleSlotsByRssi(order);
  for (int k = 0; k < count; k++)
  {
    if (ethConnected || tryRequested() || wifiScanHeld())
      return false;
    tried[order[k]] = true;
    if (tryConnectSlot(order[k]))
      return true;
  }
  if (visibleOnly)
    return false;
  for (int i = 0; i < WIFI_SLOT_COUNT; i++)
  {
    if (ethConnected || tryRequested() || wifiScanHeld())
      return false;
    if (tried[i])
      continue;
    if (tryConnectSlot(i))
      return true;
  }
  return false;
}

/*
 * In Soft AP mode: is one of the saved networks on the air again? Only scans while nobody is
 * on the setup network (a scan would disturb a phone that is configuring the hotspot).
 */
static bool savedNetworkBack()
{
  if (WiFi.softAPgetStationNum() > 0 || wifiScanHeld())
    return false;
  int order[WIFI_SLOT_COUNT];
  return visibleSlotsByRssi(order) > 0;
}

/*
 * Handle post-connection setup (DNS, mDNS)
 */
void onWiFiConnected()
{
  String ip = WiFi.localIP().toString();
  addLogMessage("[WiFi Task] Connected! IP " + ip);
  publishMqtt(mqttWifiTaskTopic.c_str(),
              "{\"event\":\"connected\",\"ip\":\"" + ip + "\"}");

  addFallbackDNS();

  if (mdnsEnabled)
  {
    if (MDNS.begin(mdnsHostname.c_str()))
    {
      addLogMessage("[WiFi Task] mDNS started: " + mdnsHostname + ".local");
      publishMqtt(mqttWifiTaskTopic.c_str(),
                  "{\"event\":\"mdns_started\",\"hostname\":\"" + mdnsHostname + ".local\",\"interface\":\"sta\"}");
      MDNS.addService("http", "tcp", WEB_SERVER_PORT);
    }
    else
    {
      addLogMessage("[WiFi Task] mDNS failed to start");
      publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"mdns_failed\"}");
    }
  }
}

/*
 * Try the credentials from wifiRequestTry(). Keeps the Soft AP running while trying (AP+STA), so a
 * phone on the setup network is not kicked off when it fails. Saves them as slot 0 only on success.
 */
static void handleTryRequest()
{
  tryState.store(WIFI_TRY_BUSY);
  String ssid = trySsid;
  String pass = tryPass;
  memset(tryPass, 0, sizeof(tryPass));

  addLogMessage(String("[WiFi Task] Trying new WiFi settings (") + (trySaveSlot == 0 ? "Improv" : "screen") + "): " + ssid);
  publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"improv_connecting\",\"ssid\":\"" + ssid + "\"}");
  if (!softAPActive)
    WiFi.mode(WIFI_STA);
  waitForScan();
  WiFi.disconnect();
  vTaskDelay(100 / portTICK_PERIOD_MS);
  staLastReason = 0; staAssociated = false; staEverAssoc = false; tryCause = WIFI_CAUSE_NONE;
  beginStation(ssid.c_str(), pass.c_str());

  bool everAssociated = false;
  unsigned long startTime = millis();
  waitStation(startTime, nullptr);
  everAssociated = staEverAssoc;

  if (WiFi.status() != WL_CONNECTED)
  {
    uint8_t r = staLastReason;
    // 15/204 handshake timeout, 202 auth fail, 2 auth expired: the AP did not accept the key
    tryCause = (r == 15 || r == 202 || r == 204 || r == 2) && !everAssociated ? WIFI_CAUSE_PASSWORD
             : r == 201 ? WIFI_CAUSE_NOT_FOUND
             : everAssociated ? WIFI_CAUSE_NO_IP : WIFI_CAUSE_NO_ANSWER;
    addLogMessage("[WiFi Task] Try failed: last reason " + String(r) + (everAssociated ? ", associated without IP" : ""));
    addLogMessage("[WiFi Task] New WiFi settings failed, keeping the old ones");
    publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"improv_failed\"}");
    WiFi.disconnect(); // the monitor loop reconnects with the stored slots (or stays in AP mode)
    tryState.store(WIFI_TRY_FAILED);
    return;
  }

  // Works: saved (Improv: slot 0 / Default; screen: same name, else a free slot)
  int slot = trySaveSlot == WIFI_SAVE_ANY ? wifiSlotFor(ssid) : trySaveSlot;
  if (slot < 0 || slot >= WIFI_SLOT_COUNT) slot = 0;
  bool replaced = !wifiSlotSsid[slot].isEmpty() && wifiSlotSsid[slot] != ssid;
  wifiSlotSsid[slot] = ssid;
  wifiSlotPass[slot] = pass;
  if (replaced && slot != 0) wifiSlotLabel[slot] = "";  // old label belonged to the network replaced
  saveSettings();
  trySavedSlot = slot;
  addLogMessage("[WiFi Task] New WiFi settings saved as slot " + String(slot) + (slot == 0 ? " (Default)" : ""));

  if (softAPActive)
  {
    stopSoftAP();
    MDNS.end(); // was started on the AP; restarted for the station below
  }
  onWiFiConnected();
  tryState.store(WIFI_TRY_OK);
}

/*
 * TASK: WiFi Connection Monitor
 * Priority: High - Network connectivity is important
 *
 * Tries all WiFi slots (Default, 1-5) in order.
 * Falls back to Soft AP if no slot connects after max retries.
 */
void wifiTask(void *parameter)
{
  addLogMessage("[WiFi Task] Started");
  publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"started\"}");

  extern uint8_t wifiMaxRetries;
  int retryCount = 0;

  // Let the modem start first (issue #63). Starting the Wi-Fi radio and associating draws current
  // peaks of several hundred mA; on a battery that lands on the modem reset and handshake and the
  // version read failed. The modem task sets mmdvmReady when its init is done (about 5 s, 10 s at
  // most here). Boards without a modem get there too: mmdvmReady is set even with no answer.
  {
    extern bool mmdvmReady;
    unsigned long t0 = millis();
    while (!mmdvmReady && millis() - t0 < 10000) vTaskDelay(pdMS_TO_TICKS(100));
    addLogMessage("[WiFi Task] Starting after the modem init (" + String((millis() - t0) / 1000.0, 1) + " s)");
  }

  WiFi.mode(WIFI_STA);
  // Why an attempt failed (wrong password, AP not found, handshake timeout...) goes to the log
  WiFi.onEvent([](WiFiEvent_t, WiFiEventInfo_t info) {
    staLastReason = info.wifi_sta_disconnected.reason;
    wifiDisconnects++;
    staAssociated = false;
    addLogMessage("[WiFi Task] Disconnected, reason " + String(info.wifi_sta_disconnected.reason) + " (" +
                  WiFi.disconnectReasonName((wifi_err_reason_t)info.wifi_sta_disconnected.reason) + ")");
  }, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.onEvent([](WiFiEvent_t, WiFiEventInfo_t) { staAssociated = true; staEverAssoc = true; addLogMessage("[WiFi Task] Associated, waiting for an IP"); },
               ARDUINO_EVENT_WIFI_STA_CONNECTED);

  // Initial connection - try all slots
  if (tryAllSlots())
  {
    onWiFiConnected();
    retryCount = 0;
  }
  else if (!ethConnected)
  {
    retryCount++;
    addLogMessage("[WiFi Task] All slots failed (attempt " + String(retryCount) + "/" + String(wifiMaxRetries) + ")");
    publishMqtt(mqttWifiTaskTopic.c_str(),
                "{\"event\":\"all_slots_failed\",\"attempt\":" + String(retryCount) +
                ",\"max\":" + String(wifiMaxRetries) + "}");
  }

  // Monitor connection
  while (true)
  {
    // Network chosen on the screen (knob menu "Wi-Fi networks"): try that slot now, back to the
    // usual order if it does not connect. Nothing is saved: the slots stay as they are.
    if (wifiSwitchSlot >= 0 || tryRequested()) wifiScanHold(0);   // a network was chosen: no more waiting
    int want = wifiSwitchSlot;
    if (want >= 0 && want < WIFI_SLOT_COUNT)
    {
      switchBusy = true;               // set before the slot is cleared: wifiConnectBusy() never blinks
      wifiSwitchSlot = -1;
      wifiSwitchResult = 0;
      waitForScan();
      if (softAPActive)
      {
        stopSoftAP();
        MDNS.end(); // was started on the AP; onWiFiConnected() starts it again for the station
      }
      bool joined = tryConnectSlot(want);
      switchBusy = false;
      if (joined)
      {
        onWiFiConnected();
        retryCount = 0;
        wifiSwitchResult = 1;
      }
      else
      {
        wifiSwitchResult = 2;
        addLogMessage("[WiFi Task] Chosen network did not connect, trying all slots");
        if (tryAllSlots()) { onWiFiConnected(); retryCount = 0; }
      }
    }
    // New credentials from Improv (web flasher) go before everything else
    else if (tryRequested())
    {
      handleTryRequest();
      if (WiFi.status() == WL_CONNECTED)
        retryCount = 0;
    }

    // In Soft AP mode the reconnect below never runs: now and then look for the saved networks
    // and leave the AP when one is back (the network changed while the hotspot was off, the
    // router came back after a power cut...). The first look is 2 minutes after the AP started,
    // and every attempt that fails doubles the wait (up to 16 minutes): a saved network with a
    // wrong password must not keep taking the setup network away from someone configuring it.
    static bool apWasActive = false;
    static unsigned long lastApScan = 0, apScanEvery = 120000UL;
    if (softAPActive && !apWasActive) { lastApScan = millis(); }
    apWasActive = softAPActive;
    if (softAPActive && !ethConnected && millis() - lastApScan > apScanEvery)
    {
      lastApScan = millis();
      if (savedNetworkBack())
      {
        addLogMessage("[WiFi Task] A saved network is back, leaving setup mode");
        stopSoftAP();
        MDNS.end();
        if (tryAllSlots(true)) { onWiFiConnected(); retryCount = 0; apScanEvery = 120000UL; }
        else
        {
          retryCount = wifiMaxRetries;   // still nothing: back to the AP below
          if (apScanEvery < 960000UL) apScanEvery *= 2;
          addLogMessage("[WiFi Task] Did not connect; next look in " + String(apScanEvery / 60000UL) + " min");
        }
      }
    }

    // Check if we should start Soft AP (no WiFi, no Ethernet, max retries reached)
    if (WiFi.status() != WL_CONNECTED && !ethConnected && retryCount >= wifiMaxRetries)
    {
      startSoftAP();
    }

    // Stop Soft AP if we have network connectivity
    if (softAPActive && (WiFi.status() == WL_CONNECTED || ethConnected))
    {
      stopSoftAP();
      retryCount = 0;
    }

    // Reconnect if WiFi lost and no AP/Ethernet
    if (WiFi.status() != WL_CONNECTED && !softAPActive && !ethConnected && !wifiScanHeld())
    {
      addLogMessage("[WiFi Task] Connection lost! Trying all slots...");
      publishMqtt(mqttWifiTaskTopic.c_str(), "{\"event\":\"connection_lost\"}");

      if (tryAllSlots())
      {
        onWiFiConnected();
        retryCount = 0;
      }
      else if (!ethConnected && !wifiScanHeld())
      {
        retryCount++;
        addLogMessage("[WiFi Task] All slots failed (attempt " + String(retryCount) + "/" + String(wifiMaxRetries) + ")");
        publishMqtt(mqttWifiTaskTopic.c_str(),
                    "{\"event\":\"all_slots_failed\",\"attempt\":" + String(retryCount) +
                    ",\"max\":" + String(wifiMaxRetries) + "}");
      }
    }

    // Reset retry count if Ethernet is connected
    if (ethConnected && retryCount > 0)
    {
      retryCount = 0;
    }

    // Check every 5 seconds (sooner when a network was chosen on the screen)
    for (int w = 0; w < WIFI_CHECK_INTERVAL / 250 && wifiSwitchSlot < 0 && !tryRequested(); w++)
      vTaskDelay(250 / portTICK_PERIOD_MS);
  }
}

// ---- "connected" but nothing gets through ---------------------------------------------------------
extern volatile bool ethConnected;
static bool netWorkedThisBoot = false;
static uint8_t silentReconnects = 0;

void wifiNetworkOk()
{
  netWorkedThisBoot = true;
  silentReconnects = 0;
}

struct GwPing { volatile int ok; volatile bool done; };
static void gwPingOk(esp_ping_handle_t, void *a) { ((GwPing *)a)->ok++; }
static void gwPingEnd(esp_ping_handle_t, void *a) { ((GwPing *)a)->done = true; }

// 3 pings to the gateway, about 1 s. True when one answered, or when it could not be tested.
static bool gatewayAnswers()
{
  IPAddress gw = WiFi.gatewayIP();
  if (gw == IPAddress(0, 0, 0, 0)) return false;
  esp_ping_config_t c = ESP_PING_DEFAULT_CONFIG();
  c.target_addr.type = IPADDR_TYPE_V4;
  c.target_addr.u_addr.ip4.addr = (uint32_t)gw;
  c.count = 3;
  c.interval_ms = 200;
  c.timeout_ms = 500;
  c.task_stack_size = 2560;
  GwPing r = {0, false};
  esp_ping_callbacks_t cb = {};
  cb.cb_args = &r;
  cb.on_ping_success = gwPingOk;
  cb.on_ping_end = gwPingEnd;
  esp_ping_handle_t h;
  if (esp_ping_new_session(&c, &cb, &h) != ESP_OK) return true;
  esp_ping_start(h);
  for (int i = 0; i < 30 && !r.done; i++) vTaskDelay(100 / portTICK_PERIOD_MS);
  esp_ping_stop(h);
  esp_ping_delete_session(h);
  return r.ok > 0;
}

void wifiNetworkSilent()
{
  if (!netWorkedThisBoot || ethConnected || WiFi.status() != WL_CONNECTED) return;
  bool gw = gatewayAnswers();
  addLogMessage("[NET] Master silent: RSSI " + String(WiFi.RSSI()) + " dBm, channel " + String(WiFi.channel()) +
                ", AP " + WiFi.BSSIDstr() + ", IP " + WiFi.localIP().toString() + ", gateway " +
                WiFi.gatewayIP().toString() + (gw ? " answers" : " does not answer") + ", internal RAM " +
                String(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)));
  if (gw) return;                                    // the master or the internet: nothing to fix here
  if (silentReconnects >= 2 && millis() > 10UL * 60 * 1000) {
    addLogMessage("[NET] Wi-Fi reconnected twice without result: restarting the hotspot");
    vTaskDelay(500 / portTICK_PERIOD_MS);
    ESP.restart();
  }
  silentReconnects++;
  addLogMessage("[NET] Wi-Fi says connected but the router does not answer: connecting again (" +
                String(silentReconnects) + ")");
  WiFi.reconnect();
}
