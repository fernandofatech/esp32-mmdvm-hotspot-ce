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
 * system_hose.cpp - BrandMeister talkgroups active right now (see system_hose.h)
 *
 * A minimal socket.io client: TLS WebSocket (RFC 6455, client frames masked), Engine.IO 4 on top:
 *   server "0{...}"  open            -> client "40"     (connect to the default namespace)
 *   server "40{...}" connected       -> client 42["join","everything"], 42["sendCurrentSessions"]
 *   server "2"       ping            -> client "3"      (pong)
 *   server 42["mqtt",{...}]          one session event (parsed by hose_logic.h)
 * TLS memory comes from PSRAM (system_tls_psram.h), the frame buffer and the table too.
 */
#include "src/system/system_hose.h"
#include <esp_heap_caps.h>
#include "src/system/hose_logic.h"
#include "src/system/system_tgdir.h"
#include "src/system/system_logger.h"
#include "src/system/system_eth.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_random.h>

extern String dmrServer;
extern uint32_t userDmrId;
extern bool tftPrivacy;
void saveSettings();

bool hoseAllTalkgroups = false;

static const char *HOSE_HOST = "api.brandmeister.network";
static const char *HOSE_PATH = "/lh/?version=2&EIO=4&transport=websocket";
static const size_t HOSE_FRAME_MAX = 2048;              // feed frames are ~700 bytes
static const uint32_t HOSE_RX_SILENCE_MS = 60000;       // ping every 25 s: nothing for 60 s = dead
static const int HOSE_VIEW_MAX = 12;

static HoseTable *table = nullptr;                      // PSRAM
static char *frameBuf = nullptr;                        // PSRAM
static SemaphoreHandle_t tableLock = nullptr;
static portMUX_TYPE taskMux = portMUX_INITIALIZER_UNLOCKED;
static volatile uint32_t keepUntil = 0;
static volatile bool taskRunning = false;
static volatile HoseState state = HOSE_OFF;
static uint32_t msgCount = 0;                           // only the feed task writes it
static uint32_t lastDisconnectMs = 0;

static bool wanted() { return (int32_t)(keepUntil - millis()) > 0; }
static bool networkUp() { return WiFi.status() == WL_CONNECTED || ethConnected; }

bool hoseOnBrandmeister() {
  String srv = dmrNetStats.server.length() ? dmrNetStats.server : dmrServer;
  return dmrNetworkName(srv) == "BrandMeister";
}

uint16_t hoseHomeCountry() {
  uint32_t id = tftPrivacy ? 3100001UL : userDmrId;   // privacy mode: the sample ID (United States)
  if (id < 1000000UL) return 0;
  while (id >= 1000) id /= 10;
  uint16_t k = tgDirGroupOfMcc((uint16_t)id);
  return k >= 200 ? k : 0;
}

bool hoseCountryFilterActive() { return !hoseAllTalkgroups && hoseHomeCountry() != 0; }

static bool keepHome(uint32_t tg, void *ctx) { return tgDirInGroup(tg, *(uint16_t *)ctx); }

HoseState hoseState() { return state; }
uint32_t hoseMessageCount() { return msgCount; }

void hoseSetAllTalkgroups(bool all) {
  if (hoseAllTalkgroups == all) return;
  hoseAllTalkgroups = all;
  saveSettings();
}

int hoseSnapshot(HoseItem *out, int max) {
  if (!table || !tableLock || max <= 0) return 0;
  uint16_t home = hoseHomeCountry();
  bool country = !hoseAllTalkgroups && home;
  int idx[HOSE_VIEW_MAX];
  if (max > HOSE_VIEW_MAX) max = HOSE_VIEW_MAX;
  uint32_t now = millis();
  xSemaphoreTake(tableLock, portMAX_DELAY);
  int n = hoseView(*table, idx, max, now, country ? keepHome : nullptr, &home);
  for (int i = 0; i < n; i++) {
    const HoseRow &r = table->rows[idx[i]];
    HoseItem &o = out[i];
    o.tg = r.tg;
    o.srcId = r.srcId;
    strlcpy(o.call, r.call, sizeof(o.call));
    strlcpy(o.tgName, r.tgName, sizeof(o.tgName));
    o.ageS = hoseAgeSeconds(r, now);
    o.live = hoseLive(r, now);
  }
  xSemaphoreGive(tableLock);
  for (int i = 0; i < n; i++) {                          // the hotspot's own list first (full names)
    const char *name = tgDirName(out[i].tg);
    if (name[0]) strlcpy(out[i].tgName, name, sizeof(out[i].tgName));
  }
  return n;
}

// ---- WebSocket -----------------------------------------------------------------------------------

static bool readExact(WiFiClientSecure &c, uint8_t *dst, size_t n, uint32_t timeoutMs) {
  size_t got = 0;
  uint32_t start = millis();
  while (got < n) {
    int a = c.available();
    if (a > 0) {
      int r = c.read(dst ? dst + got : nullptr, min((size_t)a, n - got));
      if (r <= 0) return false;
      got += r;
      start = millis();
      continue;
    }
    if (!c.connected() || millis() - start > timeoutMs) return false;
    vTaskDelay(pdMS_TO_TICKS(5));
  }
  return true;
}

static bool skipBytes(WiFiClientSecure &c, size_t n) {
  uint8_t tmp[128];
  while (n) {
    size_t k = min(n, sizeof(tmp));
    if (!readExact(c, tmp, k, 5000)) return false;
    n -= k;
  }
  return true;
}

// One client frame (masked, as RFC 6455 requires). Payloads here are short.
static bool wsSend(WiFiClientSecure &c, uint8_t opcode, const char *data, size_t len) {
  if (len > 200) return false;
  uint8_t f[8 + 200];
  size_t h = 0;
  f[h++] = 0x80 | opcode;
  if (len < 126) f[h++] = 0x80 | (uint8_t)len;
  else { f[h++] = 0x80 | 126; f[h++] = (uint8_t)(len >> 8); f[h++] = (uint8_t)len; }
  uint32_t m = esp_random();
  uint8_t mask[4] = {(uint8_t)m, (uint8_t)(m >> 8), (uint8_t)(m >> 16), (uint8_t)(m >> 24)};
  memcpy(f + h, mask, 4);
  h += 4;
  for (size_t i = 0; i < len; i++) f[h + i] = (uint8_t)data[i] ^ mask[i & 3];
  return c.write(f, h + len) == h + len;
}

static bool wsText(WiFiClientSecure &c, const char *text) { return wsSend(c, 0x1, text, strlen(text)); }

static bool handshake(WiFiClientSecure &c) {
  uint8_t key[16];
  for (int i = 0; i < 16; i += 4) { uint32_t r = esp_random(); memcpy(key + i, &r, 4); }
  static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  char k64[25];
  int o = 0;
  for (int i = 0; i < 16; i += 3) {
    uint32_t v = key[i] << 16 | (i + 1 < 16 ? key[i + 1] << 8 : 0) | (i + 2 < 16 ? key[i + 2] : 0);
    k64[o++] = B64[(v >> 18) & 63];
    k64[o++] = B64[(v >> 12) & 63];
    k64[o++] = i + 1 < 16 ? B64[(v >> 6) & 63] : '=';
    k64[o++] = i + 2 < 16 ? B64[v & 63] : '=';
  }
  k64[o] = 0;
  char req[320];
  int n = snprintf(req, sizeof(req),
                   "GET %s HTTP/1.1\r\nHost: %s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
                   "Sec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\n"
                   "Origin: https://hose.brandmeister.network\r\nUser-Agent: esp32-mmdvm-hotspot-ce\r\n\r\n",
                   HOSE_PATH, HOSE_HOST, k64);
  if (c.write((const uint8_t *)req, n) != (size_t)n) return false;
  // Status line + headers, up to the empty line
  char line[96];
  size_t ll = 0;
  bool first = true, ok = false;
  uint32_t start = millis();
  while (millis() - start < 8000) {
    uint8_t ch;
    if (!readExact(c, &ch, 1, 8000)) return false;
    if (ch == '\r') continue;
    if (ch != '\n') { if (ll < sizeof(line) - 1) line[ll++] = (char)ch; continue; }
    line[ll] = 0;
    if (first) { ok = strncmp(line, "HTTP/1.1 101", 12) == 0; first = false; if (!ok) addLogMessage(String("[BM live] Feed answered: ") + line); }
    else if (ll == 0) return ok;
    ll = 0;
  }
  return false;
}

static void applyFrame(char *buf, size_t len) {
  HoseEvent e;
  if (!hoseParseFrame(buf, len, e)) return;
  msgCount++;
  uint16_t home = hoseHomeCountry();
  bool country = !hoseAllTalkgroups && home;
  xSemaphoreTake(tableLock, portMAX_DELAY);
  hoseApply(*table, e, millis(), country ? keepHome : nullptr, &home);
  xSemaphoreGive(tableLock);
}

// One connection. Returns true when it was live (events arrived) before it ended.
static bool session() {
  WiFiClientSecure c;
  c.setInsecure();                                       // public, read-only feed (like the TG list)
  c.setHandshakeTimeout(10);
  if (!c.connect(HOSE_HOST, 443, 10000)) {
    addLogMessage("[BM live] Cannot connect to api.brandmeister.network");
    return false;
  }
  if (!handshake(c)) {
    addLogMessage("[BM live] WebSocket handshake failed");
    c.stop();
    return false;
  }
  bool live = false, assembling = false, overflow = false;
  size_t fill = 0;
  uint32_t lastRx = millis(), lastNetCheck = millis();
  while (wanted()) {
    if (millis() - lastNetCheck > 5000) {
      lastNetCheck = millis();
      if (!hoseOnBrandmeister() || !networkUp()) break;
    }
    if (millis() - lastRx > HOSE_RX_SILENCE_MS) { addLogMessage("[BM live] Feed silent for 60 s, reconnecting"); break; }
    if (c.available() < 2) {
      if (!c.connected()) break;
      vTaskDelay(pdMS_TO_TICKS(20));
      continue;
    }
    uint8_t h[2];
    if (!readExact(c, h, 2, 5000)) break;
    bool fin = h[0] & 0x80;
    uint8_t op = h[0] & 0x0F;
    uint64_t len = h[1] & 0x7F;
    if (len == 126) { uint8_t x[2]; if (!readExact(c, x, 2, 5000)) break; len = (x[0] << 8) | x[1]; }
    else if (len == 127) { uint8_t x[8]; if (!readExact(c, x, 8, 5000)) break; len = 0; for (int i = 0; i < 8; i++) len = (len << 8) | x[i]; }
    if (h[1] & 0x80) { uint8_t m[4]; if (!readExact(c, m, 4, 5000)) break; }   // servers do not mask; ignore the key
    if (len > 1000000) break;                            // nonsense: the stream is lost
    lastRx = millis();
    if (op >= 0x8) {                                     // control frames
      uint8_t p[125];
      size_t pl = len > sizeof(p) ? sizeof(p) : (size_t)len;
      if (!readExact(c, p, pl, 5000) || !skipBytes(c, (size_t)len - pl)) break;
      if (op == 0x8) break;                              // close
      if (op == 0x9) wsSend(c, 0xA, (const char *)p, pl);   // ping -> pong
      continue;
    }
    if (op == 0x1 || op == 0x2) { assembling = true; fill = 0; overflow = false; }
    else if (op != 0x0 || !assembling) { if (!skipBytes(c, (size_t)len)) break; continue; }
    if (overflow || fill + len >= HOSE_FRAME_MAX) {      // too big for the buffer: drop it
      overflow = true;
      if (!skipBytes(c, (size_t)len)) break;
    } else {
      if (!readExact(c, (uint8_t *)frameBuf + fill, (size_t)len, 5000)) break;
      fill += (size_t)len;
    }
    if (!fin) continue;
    assembling = false;
    if (overflow) continue;
    frameBuf[fill] = 0;
    if (fill == 1 && frameBuf[0] == '2') { wsText(c, "3"); continue; }               // Engine.IO ping
    if (frameBuf[0] == '0') { wsText(c, "40"); continue; }                           // open
    if (fill >= 2 && frameBuf[0] == '4' && frameBuf[1] == '0') {                     // connected
      wsText(c, "42[\"join\",\"everything\"]");
      wsText(c, "42[\"sendCurrentSessions\"]");
      if (!live) addLogMessage("[BM live] Connected to the BrandMeister Last Heard feed");
      live = true;
      state = HOSE_LIVE;
      continue;
    }
    if (frameBuf[0] == '1' || (fill >= 2 && frameBuf[0] == '4' && frameBuf[1] == '1')) break;   // closed by the server
    if (fill > 2 && frameBuf[0] == '4' && frameBuf[1] == '2') applyFrame(frameBuf, fill);
    vTaskDelay(1);                                       // a breath between events: never hog core 0
  }
  wsSend(c, 0x8, nullptr, 0);
  c.stop();
  return live;
}

static TaskHandle_t hoseHandle = nullptr;

// One task for the life of the device: it sleeps while nobody watches (no socket, no TLS memory)
// and wakes up when the page, the dashboard card or the console asks for the feed. Its stack is in
// PSRAM: it never writes to flash, the one thing a PSRAM stack forbids.
static void hoseTask(void *) {
  for (;;) {
    while (!wanted()) ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(1000));
    uint32_t backoff = 5000;
    while (wanted()) {
      if (!hoseOnBrandmeister()) { state = HOSE_NOT_BM; vTaskDelay(pdMS_TO_TICKS(1000)); continue; }
      if (!networkUp()) { state = HOSE_NO_NETWORK; vTaskDelay(pdMS_TO_TICKS(1000)); continue; }
      if (state != HOSE_FAILED) state = HOSE_CONNECTING;
      bool wasLive = session();
      if (!wanted()) break;
      if (wasLive) backoff = 5000;
      state = HOSE_FAILED;
      for (uint32_t t = 0; t < backoff && wanted(); t += 200) vTaskDelay(pdMS_TO_TICKS(200));
      backoff = min<uint32_t>(backoff * 2, 60000);
    }
    state = HOSE_OFF;
    lastDisconnectMs = millis() | 1;
    portENTER_CRITICAL(&taskMux);
    taskRunning = false;
    portEXIT_CRITICAL(&taskMux);
    addLogMessage("[BM live] Disconnected (nobody watching)");
  }
}

void hoseKeepAlive(uint32_t ms) {
  if (!tableLock) {
    static portMUX_TYPE initMux = portMUX_INITIALIZER_UNLOCKED;
    portENTER_CRITICAL(&initMux);
    static bool initStarted = false;
    bool mine = !initStarted;
    initStarted = true;
    portEXIT_CRITICAL(&initMux);
    if (!mine) return;                                   // another task is setting up: next call
    table = (HoseTable *)ps_calloc(1, sizeof(HoseTable));
    if (!table) table = (HoseTable *)calloc(1, sizeof(HoseTable));
    frameBuf = (char *)ps_malloc(HOSE_FRAME_MAX + 1);
    if (!frameBuf) frameBuf = (char *)malloc(HOSE_FRAME_MAX + 1);
    if (!table || !frameBuf) { addLogMessage("[BM live] Out of memory"); return; }
    tableLock = xSemaphoreCreateMutex();
    if (!tableLock) return;
  }
  if (tgDirState() == TGD_EMPTY) tgDirRequest();         // talkgroup names (cache, else one download)
  keepUntil = millis() + ms;
  portENTER_CRITICAL(&taskMux);
  bool start = !taskRunning;
  if (start) taskRunning = true;
  portEXIT_CRITICAL(&taskMux);
  if (!start) return;
  // Old rows from an earlier visit are no use: start with an empty table after 2 minutes away
  if (lastDisconnectMs && millis() - lastDisconnectMs > 120000) {
    xSemaphoreTake(tableLock, portMAX_DELAY);
    table->count = 0;
    xSemaphoreGive(tableLock);
  }
  state = HOSE_CONNECTING;
  if (hoseHandle) { xTaskNotifyGive(hoseHandle); return; }
  static const uint32_t HOSE_STACK = 8192;
  StackType_t *stack = (StackType_t *)heap_caps_malloc(HOSE_STACK, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  StaticTask_t *tcb = (StaticTask_t *)heap_caps_malloc(sizeof(StaticTask_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (stack && tcb) hoseHandle = xTaskCreateStaticPinnedToCore(hoseTask, "BM Live", HOSE_STACK, nullptr, 1, stack, tcb, 0);
  else {                                                  // no PSRAM: a normal task in internal RAM
    if (stack) heap_caps_free(stack);
    if (tcb) heap_caps_free(tcb);
    if (xTaskCreatePinnedToCore(hoseTask, "BM Live", HOSE_STACK, nullptr, 1, &hoseHandle, 0) != pdPASS) hoseHandle = nullptr;
  }
  if (!hoseHandle) {
    addLogMessage("[BM live] Task creation FAILED");
    portENTER_CRITICAL(&taskMux);
    taskRunning = false;
    portEXIT_CRITICAL(&taskMux);
    state = HOSE_FAILED;
  }
}
