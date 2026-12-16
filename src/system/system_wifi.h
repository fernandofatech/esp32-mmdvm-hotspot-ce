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
 * WiFi System Module
 * Handles WiFi connection and monitoring
 */

#ifndef SYSTEM_WIFI_H
#define SYSTEM_WIFI_H

#include <WiFi.h>
#include <DNSServer.h>
#include "include/config.h"

// Task handle
extern TaskHandle_t wifiTaskHandle;

// WiFi AP state
extern bool softAPActive;

// Captive portal DNS server (active only while softAPActive)
extern DNSServer dnsServer;

// Function to create and start WiFi task
#ifndef WIFI_SLOT_COUNT
#define WIFI_SLOT_COUNT 6
#endif
// A slot is used when it has an SSID; "-" is what an emptied slot may hold
inline bool wifiSlotUsed(const String &ssid) { return ssid.length() && ssid != "-"; }
void initWiFiTask();
extern volatile int wifiSwitchSlot;
extern volatile uint8_t wifiSwitchResult;
// A Wi-Fi scan and a connection attempt cannot run together: WiFi.begin() aborts the scan and the
// list comes back empty. wifiScanHold() pauses the reconnect attempts for a while (and stops the
// one in progress when there is no connection), wifiScanSync() is the blocking scan with that hold.
void wifiScanHold(uint32_t ms);
bool wifiConnectBusy();      // a chosen network is being joined: no scan, no hold
bool wifiScanHeld();
int  wifiScanSync();
// The scan results are one list shared by every task (Wi-Fi task, web, screen, Improv): hold this
// lock from the scan until WiFi.scanDelete(), so no task frees the list while another reads it.
bool wifiScanLock(uint32_t ms);
void wifiScanUnlock();

// WiFi task function
void wifiTask(void *parameter);

// One-off try of new credentials (Improv Wi-Fi from the web flasher, or a network picked and typed
// on the screen). The WiFi task connects with them; only when that works they are saved to NVS,
// otherwise the old settings stay. saveSlot 0 = slot 0 (Default, Improv); WIFI_SAVE_ANY = the slot
// wifiSlotFor() picks (same name, else a free one). wifiRequestTry() returns false while an earlier
// try is still running.
enum WifiTryState : uint8_t { WIFI_TRY_IDLE, WIFI_TRY_REQUESTED, WIFI_TRY_BUSY, WIFI_TRY_OK, WIFI_TRY_FAILED };
#define WIFI_SAVE_ANY -1
bool         wifiRequestTry(const String &ssid, const String &pass, int saveSlot = 0);
int          wifiSlotFor(const String &ssid, bool *replaces = nullptr);   // where a new network is saved
int          wifiTrySavedSlot();   // slot the last successful try was saved in, -1 = none
WifiTryState wifiTryState();
// Why the last screen/Improv try failed: what the screen tells the user
enum WifiTryCause : uint8_t { WIFI_CAUSE_NONE, WIFI_CAUSE_PASSWORD, WIFI_CAUSE_NOT_FOUND, WIFI_CAUSE_NO_IP,
                              WIFI_CAUSE_NO_ANSWER };
WifiTryCause wifiTryCause();
// Forget a saved network (from the screen): the slot is emptied and saved. False if it was empty.
bool wifiForgetSlot(int slot);
void         wifiTryClear();   // back to idle after the result was reported

// "Connected" but nothing gets through (PD2EMC, upstream b2fe11f): the DMR task reports each login
// round that failed and each login that worked. When a round fails while Wi-Fi says connected and the
// router does not answer a ping either, Wi-Fi connects again; after 2 of those without a login in
// between the hotspot restarts (not in the first 10 minutes). Only after a login worked on this boot,
// so an internet outage never turns into a restart loop. Router answers = master or internet: nothing.
void wifiNetworkOk();
void wifiNetworkSilent();

#endif // SYSTEM_WIFI_H
