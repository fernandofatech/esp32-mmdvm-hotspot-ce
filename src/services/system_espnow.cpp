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
 * system_espnow.cpp - ESP-NOW DMR/POCSAG relay via UniversalMesh
 *
 * Uses the UniversalMesh v2 library by PD8JO (lib_deps / build-firmware.sh) for coordinator
 * discovery, deduplication, auto-relay, and heartbeat.
 *
 * Roles (runtime):
 *   Coordinator  (espnowSenderEnabled = true)
 *     Broadcasts DMR/POCSAG to all mesh nodes.
 *     Library auto-responds to PING with PONG(appId=0xFF).
 *     Tracks node announcements for the status endpoint.
 *     Sends periodic announce broadcast so nodes can refresh last-seen.
 *
 *   Node  (dmrServerEspNow || pocsagServerEspNow)
 *     Broadcasts PING, waits for PONG(appId=0xFF) to find coordinator.
 *     Enqueues received DMR/POCSAG to espnowDmrNetQueue / espnowPocsagQueue.
 *     Sends heartbeat + announce to coordinator every 60 s.
 *
 * Payload layout (all <= 200 bytes — MeshPacket payload limit):
 *   MESH_APP_TEXT      (0x01): JSON {"ric":<uint32>,"func":<uint8>,"msg":"<string>"}
 *   MESH_APP_RAW       (0x02): raw DMRD bytes (max 60, DMRD frames are fixed ~53-55 bytes)
 *   MESH_APP_DMR_UP    (0x03): raw DMRD bytes of a node's RF call (node → sender → BrandMeister)
 *   MESH_APP_HEARTBEAT (0x05): byte[0]=0x01
 *   MESH_APP_ANNOUNCE  (0x06): node name string
 */

#include "src/system/psram_task.h"
#include "src/services/mesh_coordinator.h"
#include "src/services/system_espnow.h"
#include <WiFi.h>
#include <WiFiUdp.h>
#include <esp_wifi.h>
#include <ArduinoJson.h>
#include <esp_heap_caps.h>
#include <new>
#include <UniversalMesh.h>   // PD8JO UniversalMesh v2, pulled in by lib_deps / build-firmware.sh
#include "src/system/system_logger.h"
#include "src/system/system_eth.h"
#include "src/system/system_wifi.h"

extern String   userCallsign;
extern uint8_t  userDmrSsid;
extern String   hotspotLatitude;    // station location (settings), also sent to BrandMeister
extern String   hotspotLongitude;
extern bool     dmrServerEspNow;
extern bool     pocsagServerEspNow;

// ── UDP Discovery responder ─────────────────────────────────────────────────
// Listens on UDP port 3491 for "ESPNOW_DISCOVER" broadcast pings (sent by
// external transmitter sketches) and replies with MAC + callsign so those
// devices can find this hotspot automatically.

#define ESPNOW_DISCOVERY_PORT 3491

static void espnowDiscoveryTask(void* param) {
  while (WiFi.status() != WL_CONNECTED && !ethConnected && !softAPActive) {
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
  WiFiUDP udp;
  if (!udp.begin(ESPNOW_DISCOVERY_PORT)) {
    addLogMessage("[ESP-NOW] Discovery: failed to bind UDP port " + String(ESPNOW_DISCOVERY_PORT));
    vTaskDelete(nullptr);
    return;
  }
  addLogMessage("[ESP-NOW] Discovery responder on UDP port " + String(ESPNOW_DISCOVERY_PORT));
  for (;;) {
    int len = udp.parsePacket();
    if (len > 0) {
      char buf[64] = {};
      udp.read(buf, min(len, 63));
      if (strstr(buf, "ESPNOW_DISCOVER")) {
        String mac  = WiFi.macAddress();
        String name = userCallsign;
        if (userDmrSsid > 0) name += "-" + String(userDmrSsid);
        String resp = "{\"mac\":\"" + mac + "\""
                    + ",\"name\":\"" + name + "\""
                    + ",\"dmr_relay\":"    + (dmrServerEspNow    ? "true" : "false")
                    + ",\"pocsag_relay\":" + (pocsagServerEspNow ? "true" : "false")
                    + "}";
        udp.beginPacket(udp.remoteIP(), udp.remotePort());
        udp.write((const uint8_t*)resp.c_str(), resp.length());
        udp.endPacket();
        addLogMessage("[ESP-NOW] Discovery: replied to " + udp.remoteIP().toString()
                    + " (" + name + ")");
      }
    }
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void initEspNowDiscovery() {
  // Stack in PSRAM: this task may not use the flash (psram_task.h)
  startPsramTask(espnowDiscoveryTask, "espnow_disc", 4096, nullptr, 1, nullptr, 0);
}

// ============================================================================
#if ESPNOW_SENDER
// ============================================================================

// AppId assignments (per UniversalMesh protocol reference):
//   0x01  Text      POCSAG: human-readable  "P:<ric>,<func>,<message>"
//   0x02  Raw Hex   DMR:    raw DMRD bytes  (payloadLen = byte count)
//   0x05  Heartbeat node → coordinator alive ping
//   0x06  Announce  node broadcasts its name
#define MESH_APP_TEXT       0x01
#define MESH_APP_RAW        0x02
#define MESH_APP_DMR_UP     0x03   // node RF → sender (uplink)
#define MESH_APP_HEARTBEAT  0x05
#define MESH_APP_ANNOUNCE   0x06

// POCSAG JSON payload: {"ric":<uint32>,"func":<uint8>,"msg":"<string>"}
// Message capped at POCSAG_MSG_MAX_LEN before serialization.
#define MESH_POCSAG_MSG_MAX POCSAG_MSG_MAX_LEN

#define ESPNOW_MESH_CHANNEL  0      // 0 = follow current WiFi channel
#define HEARTBEAT_INTERVAL   120000  // ms: node → coordinator announce interval

#define ESPNOW_MAX_PEERS     6

// The v2 mesh object is ~12.7 KB (client/Wijk directories, seen-cache, send queue). It is created only
// when UniversalMesh starts, and in PSRAM when the board has it, so it costs no internal RAM otherwise.
// (v1 was a static object in internal RAM on every board.) Port of upstream 0677f06 (PD2EMC).
static UniversalMesh* meshObj = nullptr;
static bool          _meshReady = false;

// Node mode: coordinator tracking
static uint8_t  _coordinatorMac[6]   = {};
static volatile bool _coordinatorFound = false;
// Which coordinator we use (mesh_coordinator.h, by PD2EMC): the first that answers, another one only when it
// is silent. Mesh task only; the web page reads the two copies above, under _coordMux.
typedef MeshCoordinator<UniversalMesh> Coordinator;
static Coordinator*  _coord = nullptr;               // in PSRAM, made before _meshReady
static portMUX_TYPE  _coordMux = portMUX_INITIALIZER_UNLOCKED;

static String macText(const uint8_t m[6]) {
  char t[18];
  snprintf(t, sizeof(t), "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  return t;
}

// Coordinator mode: track announcing nodes
struct NodeEntry { uint8_t mac[6]; uint32_t lastSeen; };
static NodeEntry _nodes[ESPNOW_MAX_PEERS] = {};
static int       _nodeCount = 0;

QueueHandle_t espnowDmrNetQueue  = nullptr;
QueueHandle_t espnowPocsagQueue  = nullptr;
QueueHandle_t espnowDmrUplinkQueue = nullptr;

extern bool espnowPocsagEnabled;

static void updateNodeEntry(const uint8_t* mac) {
  for (int i = 0; i < _nodeCount; i++) {
    if (memcmp(_nodes[i].mac, mac, 6) == 0) {
      _nodes[i].lastSeen = millis();
      return;
    }
  }
  if (_nodeCount < ESPNOW_MAX_PEERS) {
    memcpy(_nodes[_nodeCount].mac, mac, 6);
    _nodes[_nodeCount].lastSeen = millis();
    _nodeCount++;
  }
}

// ── Mesh receive callback ──────────────────────────────────────────────────
static void onMeshReceive(MeshPacket* packet, uint8_t* senderMac) {
  // A PONG with appId 0xFF is a coordinator; which one we use is decided in coordinatorTick()
  _coord->heard(packet->srcMac, packet->type == MESH_TYPE_PONG && packet->appId == 0xFF, millis());

  if (packet->type != MESH_TYPE_DATA) return;

  // 0x02 Raw Hex → DMR: payload is raw DMRD bytes
  if (packet->appId == MESH_APP_RAW) {
    if (!dmrServerEspNow || espnowDmrNetQueue == nullptr) return;
    if (packet->payloadLen < 1) return;
    EspNowDmrNetPacket pkt = {};
    pkt.type = ESPNOW_TYPE_DMR_NET;
    pkt.len  = packet->payloadLen;
    if (pkt.len > 60) pkt.len = 60;
    memcpy(pkt.data, packet->payload, pkt.len);
    xQueueSend(espnowDmrNetQueue, &pkt, 0);
  }

  // 0x03 → DMR uplink: a relay node's RF call, forwarded to BrandMeister by the sender
  else if (packet->appId == MESH_APP_DMR_UP) {
    if (!espnowSenderEnabled || !espnowDmrEnabled || dmrServerEspNow || espnowDmrUplinkQueue == nullptr) return;
    if (packet->payloadLen < 55) return;
    EspNowDmrNetPacket pkt = {};
    pkt.type = ESPNOW_TYPE_DMR_UP;
    pkt.len  = packet->payloadLen > 60 ? 60 : packet->payloadLen;
    memcpy(pkt.data, packet->payload, pkt.len);
    xQueueSend(espnowDmrUplinkQueue, &pkt, 0);
  }

  // 0x01 Text → POCSAG: JSON {"ric":<uint32>,"func":<uint8>,"msg":"<string>"}
  else if (packet->appId == MESH_APP_TEXT) {
    if (!pocsagServerEspNow || espnowPocsagQueue == nullptr) return;
    if (packet->payloadLen < 2) return;
    char buf[201] = {};
    int len = packet->payloadLen > 200 ? 200 : packet->payloadLen;
    memcpy(buf, packet->payload, len);
    JsonDocument doc;
    if (deserializeJson(doc, buf) != DeserializationError::Ok) return;
    EspNowPocsagPacket pkt = {};
    pkt.type       = ESPNOW_TYPE_POCSAG;
    pkt.ric        = doc["ric"].as<uint32_t>();
    pkt.functional = doc["func"].as<uint8_t>();
    const char* msg = doc["msg"] | "";
    strncpy(pkt.message, msg, POCSAG_MSG_MAX_LEN);
    pkt.message[POCSAG_MSG_MAX_LEN] = '\0';
    xQueueSend(espnowPocsagQueue, &pkt, 0);
  }

  else if (packet->appId == MESH_APP_HEARTBEAT) {
    if (!espnowSenderEnabled) updateNodeEntry(packet->srcMac);
  }
  else if (packet->appId == MESH_APP_ANNOUNCE) {
    if (!espnowSenderEnabled) {
      updateNodeEntry(packet->srcMac);
      if (espnowDebug && packet->payloadLen > 0) {
        char name[65] = {};
        int len = packet->payloadLen > 64 ? 64 : packet->payloadLen;
        memcpy(name, packet->payload, len);
        addLogMessage(String("[MESH] Node: ") + name);
      }
    }
  }
}

// ── Coordinator found / lost (mesh task, after every update()) ─────────────
static void coordinatorTick(const String &nodeName) {
  uint32_t now = millis();
  Coordinator::Event ev = _coord->tick(*meshObj, now);
  if (ev != Coordinator::NONE) {
    portENTER_CRITICAL(&_coordMux);
    memcpy(_coordinatorMac, _coord->mac(), 6);
    _coordinatorFound = _coord->found();
    portEXIT_CRITICAL(&_coordMux);
  }
  if (ev == Coordinator::FOUND) {
    addLogMessage("[MESH] Coordinator found: " + macText(_coord->mac()));
    // As the sensor nodes: heartbeat + our name at once
    uint8_t heartbeat = 0x01, to[6];
    memcpy(to, _coord->mac(), 6);
    meshObj->send(to, MESH_TYPE_DATA, MESH_APP_HEARTBEAT, &heartbeat, 1, 4);
    meshObj->send(to, MESH_TYPE_DATA, MESH_APP_ANNOUNCE,
                  (const uint8_t*)nodeName.c_str(), nodeName.length(), 4);
  } else if (ev == Coordinator::LOST) {
    addLogMessage("[MESH] Coordinator " + macText(_coord->mac()) + " is silent, searching for another one");
  }
  if (_coord->pingDue(now)) {
    uint8_t all[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    meshObj->send(all, MESH_TYPE_PING, 0x00, nullptr, 0, 4);
  }
}

// ── Background mesh task ───────────────────────────────────────────────────
static void espnowMeshTask(void* param) {
  uint8_t tmpMac[6];
  int waitMs = 0;
  while (esp_wifi_get_mac(WIFI_IF_STA, tmpMac) != ESP_OK && waitMs < 20000) {
    vTaskDelay(100 / portTICK_PERIOD_MS);
    waitMs += 100;
  }
  if (waitMs >= 20000) {
    addLogMessage("[MESH] WiFi driver not ready — aborting");
    vTaskDelete(nullptr);
    return;
  }

  // Always a node — the coordinator is a separate dedicated device
  void* mem = heap_caps_malloc(sizeof(UniversalMesh), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  bool inPsram = (mem != nullptr);
  if (!mem) mem = heap_caps_malloc(sizeof(UniversalMesh), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!mem) {
    addLogMessage("[MESH] Not enough memory for UniversalMesh (" + String((unsigned)sizeof(UniversalMesh)) + " bytes)");
    vTaskDelete(nullptr);
    return;
  }
  void* cm = heap_caps_calloc(1, sizeof(Coordinator), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!cm) cm = heap_caps_calloc(1, sizeof(Coordinator), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!cm) {
    addLogMessage("[MESH] Not enough memory for UniversalMesh");
    heap_caps_free(mem);
    vTaskDelete(nullptr);
    return;
  }
  _coord = new (cm) Coordinator();
  meshObj = new (mem) UniversalMesh();
  addLogMessage("[MESH] UniversalMesh " UM_VERSION ", " + String((unsigned)sizeof(UniversalMesh) / 1024.0f, 1) +
                " KB in " + (inPsram ? "PSRAM" : "internal RAM"));

  // Name and location for the Wijk: the coordinator lists us under this name (v2 default: "UM-Client").
  // Sent with every registration (every 60 s), so a changed callsign shows up there within a minute.
  String nodeName = userCallsign;
  if (userDmrSsid > 0) nodeName += "-" + String(userDmrSsid);
  meshObj->setNodeName(nodeName.c_str());
  float lat = atof(hotspotLatitude.c_str()), lon = atof(hotspotLongitude.c_str());
  if (lat != 0.0f || lon != 0.0f) meshObj->setLocation(lat, lon);

  if (!meshObj->begin(ESPNOW_MESH_CHANNEL, MESH_NODE)) {
    addLogMessage("[MESH] Init failed");
    vTaskDelete(nullptr);
    return;
  }
  meshObj->onReceive(onMeshReceive);
  _meshReady = true;

  uint8_t broadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

  static const uint8_t AUTOMATIC[6] = {};
  _coord->begin(*meshObj, AUTOMATIC);

  // Include node name in PING so coordinator registers us immediately
  addLogMessage("[MESH] Ready — node (" + nodeName + "), searching for coordinator...");
  meshObj->send(broadcast, MESH_TYPE_PING, 0x00,
            (const uint8_t*)nodeName.c_str(), nodeName.length(), 4);

  unsigned long lastHeartbeat = 0;

  for (;;) {
    meshObj->update();
    coordinatorTick(nodeName);                       // before anything is sent
    unsigned long now = millis();

    // All nodes (sender and receiver) announce themselves once coordinator is known
    if (_coordinatorFound && now - lastHeartbeat >= HEARTBEAT_INTERVAL) {
      lastHeartbeat = now;
      meshObj->send(_coordinatorMac, MESH_TYPE_DATA, MESH_APP_ANNOUNCE,
                (const uint8_t*)nodeName.c_str(), nodeName.length(), 4);
    }

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

// ── Public API ─────────────────────────────────────────────────────────────

void initEspNow() {
  espnowDmrNetQueue = xQueueCreate(8, sizeof(EspNowDmrNetPacket));
  if (!espnowDmrNetQueue) {
    addLogMessage("[MESH] Failed to create DMR queue");
    return;
  }
  espnowDmrUplinkQueue = xQueueCreate(16, sizeof(EspNowDmrNetPacket));
  espnowPocsagQueue = xQueueCreate(8, sizeof(EspNowPocsagPacket));
  if (!espnowPocsagQueue) {
    addLogMessage("[MESH] Failed to create POCSAG queue");
    return;
  }
  xTaskCreatePinnedToCore(espnowMeshTask, "espnow_mesh", 8192, nullptr, 1, nullptr, 0);
}

void espnowSendDmrNetPacket(const uint8_t* dmrdPacket, uint8_t len) {
  if (!_meshReady || !espnowSenderEnabled) return;
  if (len > 60) len = 60;
  // appId 0x02 Raw Hex: raw DMRD bytes
  uint8_t broadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  meshObj->send(broadcast, MESH_TYPE_DATA, MESH_APP_RAW, dmrdPacket, len, 4);
}

void espnowSendDmrUplink(const uint8_t* dmrdPacket, uint8_t len) {
  if (!_meshReady || !dmrServerEspNow) return;
  if (len > 60) len = 60;
  uint8_t broadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  meshObj->send(broadcast, MESH_TYPE_DATA, MESH_APP_DMR_UP, dmrdPacket, len, 4);
}

bool espnowUplinkReady() {
  return _meshReady && dmrServerEspNow;
}

void espnowSendPocsagPacket(uint32_t ric, uint8_t functional, const String& message) {
  if (!_meshReady || !espnowSenderEnabled || !espnowPocsagEnabled) return;
  // appId 0x01 Text: JSON {"ric":<uint32>,"func":<uint8>,"msg":"<string>"}
  JsonDocument doc;
  doc["ric"]  = ric;
  doc["func"] = functional;
  doc["msg"]  = message.length() > MESH_POCSAG_MSG_MAX
                  ? message.substring(0, MESH_POCSAG_MSG_MAX)
                  : message;
  String payload;
  serializeJson(doc, payload);
  uint8_t broadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  meshObj->send(broadcast, MESH_TYPE_DATA, MESH_APP_TEXT,
            (const uint8_t*)payload.c_str(), (uint8_t)payload.length(), 4);
}

#endif  // ESPNOW_SENDER

// ── Mesh status JSON ─────────────────────────────────────────────────────────
// Always compiled. [{mac, status}, ...] × ESPNOW_MAX_PEERS
// Coordinator mode: shows announced nodes with last-seen.
// Node mode: shows coordinator connection status.
String espnowGetPeerStatusJson() {
  #if ESPNOW_SENDER
  String json = "[";
  if (espnowSenderEnabled) {
    // Add coordinator (this device) MAC as first entry
    String myMac = WiFi.macAddress();
    json += "{\"mac\":\"" + myMac + "\",\"status\":\"coordinator\"}";
    for (int i = 0; i < ESPNOW_MAX_PEERS - 1; i++) {
      json += ",";
      if (i < _nodeCount) {
        char mac[18];
        snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
                 _nodes[i].mac[0], _nodes[i].mac[1], _nodes[i].mac[2],
                 _nodes[i].mac[3], _nodes[i].mac[4], _nodes[i].mac[5]);
        bool recent = (millis() - _nodes[i].lastSeen) < 120000;
        json += "{\"mac\":\"" + String(mac) + "\",\"status\":\"" + (recent ? "ok" : "idle") + "\"}";
      } else {
        json += "{\"mac\":\"\",\"status\":\"none\"}";
      }
    }
  } else {
    uint8_t mac[6];
    portENTER_CRITICAL(&_coordMux);
    memcpy(mac, _coordinatorMac, 6);
    bool found = _coordinatorFound;
    portEXIT_CRITICAL(&_coordMux);
    if (found) {
      json += "{\"mac\":\"" + macText(mac) + "\",\"status\":\"ok\"}";
    } else {
      json += "{\"mac\":\"searching\",\"status\":\"idle\"}";
    }
    for (int i = 1; i < ESPNOW_MAX_PEERS; i++) {
      json += ",{\"mac\":\"\",\"status\":\"none\"}";
    }
  }
  json += "]";
  return json;
  #else
  return "[]";
  #endif
}
