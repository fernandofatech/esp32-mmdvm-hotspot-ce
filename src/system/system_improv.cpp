/*
 * system_improv.cpp - Improv Wi-Fi over the USB serial port
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include "src/system/system_improv.h"
#include "src/system/system_wifi.h"
#include "src/system/system_logger.h"
extern volatile bool logSerialEcho;
#include "src/system/system_ceupdate.h"
#include "src/boards/board.h"
#include "include/config.h"
#include <WiFi.h>

extern String wifiSlotSsid[WIFI_SLOT_COUNT];
extern String wifiSlotPass[WIFI_SLOT_COUNT];
extern String wifiSlotLabel[WIFI_SLOT_COUNT];
extern String mdnsHostname;
void saveSettings();

enum : uint8_t { T_STATE = 1, T_ERROR = 2, T_RPC = 3, T_RESULT = 4 };
enum : uint8_t { S_READY = 2, S_PROVISIONING = 3, S_PROVISIONED = 4 };
enum : uint8_t { E_NONE = 0, E_INVALID = 1, E_UNKNOWN_CMD = 2, E_NO_CONNECT = 3 };
enum : uint8_t { C_WIFI = 1, C_STATE = 2, C_INFO = 3, C_SCAN = 4 };

static const char HDR[] = "IMPROV";
static uint8_t pkt[200];
static uint16_t pos = 0;             // bytes of the current packet received
static uint16_t need = 0;            // full length once the length byte is in

// Provisioning in progress
static int provSlot = -1;
static String provOldSsid, provOldPass, provOldLabel;
static unsigned long provMs = 0;

static void send(uint8_t type, const uint8_t *data, uint8_t len) {
  uint8_t out[220];
  memcpy(out, HDR, 6);
  out[6] = 1; out[7] = type; out[8] = len;
  memcpy(out + 9, data, len);
  uint8_t sum = 0;
  for (int i = 0; i < 9 + len; i++) sum += out[i];
  out[9 + len] = sum;
  out[10 + len] = '\n';
  Serial.write(out, 11 + len);
  Serial.flush();
}

static void sendState(uint8_t s) { send(T_STATE, &s, 1); }
static void sendError(uint8_t e) { send(T_ERROR, &e, 1); }

static void sendResult(uint8_t cmd, const String *strs, int n) {
  uint8_t d[200];
  int k = 2;
  for (int i = 0; i < n; i++) {
    int l = min((int)strs[i].length(), 60);
    if (k + 1 + l > (int)sizeof(d)) break;
    d[k++] = l;
    memcpy(d + k, strs[i].c_str(), l);
    k += l;
  }
  d[0] = cmd; d[1] = k - 2;
  send(T_RESULT, d, k);
}

static String deviceUrl() { return "http://" + WiFi.localIP().toString() + "/"; }

static unsigned long improvSeenMs = 0;     // last Improv packet; the serial log stays quiet ~2 min after

static void handleRpc(const uint8_t *d, uint8_t len) {
  if (len < 2 || d[1] + 2 > len) { sendError(E_INVALID); return; }
  uint8_t cmd = d[0];
  const uint8_t *data = d + 2;
  uint8_t dlen = d[1];
  switch (cmd) {
    case C_STATE:
      sendError(E_NONE);
      if (WiFi.status() == WL_CONNECTED) {
        sendState(S_PROVISIONED);
        String u = deviceUrl(); sendResult(C_STATE, &u, 1);
      } else {
        sendState(provSlot >= 0 ? S_PROVISIONING : S_READY);
      }
      break;
    case C_INFO: {
      sendError(E_NONE);
      String s[4] = {"ESP32 MMDVM Hotspot CE", ceVersion(), "ESP32-S3", mdnsHostname};
#if !defined(CONFIG_IDF_TARGET_ESP32S3)
      s[2] = "ESP32";
#endif
      sendResult(C_INFO, s, 4);
      break;
    }
    case C_SCAN: {
      sendError(E_NONE);
      bool locked = wifiScanLock(15000);
      int n = locked ? wifiScanSync() : 0;          // pauses reconnect attempts like the other scans
      for (int i = 0; i < n && i < 20; i++) {
        String s[3] = {WiFi.SSID(i), String(WiFi.RSSI(i)), WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "NO" : "YES"};
        if (s[0].length()) sendResult(C_SCAN, s, 3);
      }
      WiFi.scanDelete();
      if (locked) wifiScanUnlock();
      sendResult(C_SCAN, nullptr, 0);
      break;
    }
    case C_WIFI: {
      if (dlen < 1 || data[0] + 1 > dlen) { sendError(E_INVALID); return; }
      String ssid((const char *)data + 1, data[0]);
      uint8_t pl = data[0] + 1 < dlen ? data[data[0] + 1] : 0;
      String pass(pl ? (const char *)data + data[0] + 2 : "", pl);
      if (!ssid.length()) { sendError(E_INVALID); return; }
      // Same network already saved: update it. Else the first free slot (the last one when all are used).
      int slot = -1;
      for (int i = 0; i < WIFI_SLOT_COUNT && slot < 0; i++) if (wifiSlotSsid[i] == ssid) slot = i;
      for (int i = 0; i < WIFI_SLOT_COUNT && slot < 0; i++) if (!wifiSlotUsed(wifiSlotSsid[i])) slot = i;
      if (slot < 0) slot = WIFI_SLOT_COUNT - 1;
      provOldSsid = wifiSlotSsid[slot]; provOldPass = wifiSlotPass[slot]; provOldLabel = wifiSlotLabel[slot];
      wifiSlotSsid[slot] = ssid; wifiSlotPass[slot] = pass;
      if (!wifiSlotLabel[slot].length()) wifiSlotLabel[slot] = "Improv";
      provSlot = slot; provMs = millis();
      wifiSwitchResult = 0;
      wifiSwitchSlot = slot;
      addLogMessage("[Improv] Wi-Fi network received for slot " + String(slot) + ", connecting");
      sendError(E_NONE);
      sendState(S_PROVISIONING);
      break;
    }
    default:
      sendError(E_UNKNOWN_CMD);
  }
}

void improvTick() {
  if (improvSeenMs && provSlot < 0 && millis() - improvSeenMs > 120000) {
    improvSeenMs = 0;
    logSerialEcho = true;
  }
  if (provSlot < 0) return;
  bool ok = wifiSwitchResult == 1 && WiFi.status() == WL_CONNECTED && WiFi.SSID() == wifiSlotSsid[provSlot];
  bool failed = wifiSwitchResult == 2 || millis() - provMs > 40000;
  if (ok) {
    saveSettings();
    addLogMessage("[Improv] Connected, network saved in slot " + String(provSlot));
    provSlot = -1;
    sendState(S_PROVISIONED);
    String u = deviceUrl(); sendResult(C_WIFI, &u, 1);
  } else if (failed) {
    wifiSlotSsid[provSlot] = provOldSsid; wifiSlotPass[provSlot] = provOldPass; wifiSlotLabel[provSlot] = provOldLabel;
    addLogMessage("[Improv] Could not connect, slot " + String(provSlot) + " left as it was");
    provSlot = -1;
    sendError(E_NO_CONNECT);
    sendState(S_READY);
  }
}

bool improvFeed(uint8_t c) {
  if (pos < 6) {
    if (c == (uint8_t)HDR[pos]) { pkt[pos++] = c; return true; }
    bool wasInside = pos > 0;
    pos = 0;
    if (wasInside && c == (uint8_t)HDR[0]) { pkt[pos++] = c; return true; }
    return false;
  }
  pkt[pos++] = c;
  if (pos == 9) need = 9 + pkt[8] + 1;
  if (pos >= 9 && pos == need) {
    uint8_t sum = 0;
    for (int i = 0; i < need - 1; i++) sum += pkt[i];
    bool good = pkt[6] == 1 && sum == pkt[need - 1];
    if (!improvSeenMs) addLogMessage("[Improv] Installer connected: serial log paused");
    improvSeenMs = millis();
    logSerialEcho = false;
    if (!good) sendError(E_INVALID);
    else if (pkt[7] == T_RPC) handleRpc(pkt + 9, pkt[8]);
    pos = 0; need = 0;
    return true;
  }
  if (pos >= sizeof(pkt)) { pos = 0; need = 0; }
  return true;
}
