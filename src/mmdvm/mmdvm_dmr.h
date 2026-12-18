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
 * MMDVM DMR Protocol Module
 * Handles DMR (Digital Mobile Radio) protocol processing
 * and BrandMeister network integration
 */

#ifndef MMDVM_DMR_H
#define MMDVM_DMR_H

#include <Arduino.h>
#include "include/config.h"

// DMR Network State Machine
enum class DMR_STATE
{
  DISCONNECTED,
  WAITING_LOGIN,
  WAITING_AUTH,
  WAITING_CONFIG,
  WAITING_OPTIONS,   // RPTO sent after the config ACK (only when options are set)
  CONNECTED
};

// Network and audio statistics since boot (diagnostics page, serial console, MQTT)
struct DmrNetStats {
  String server;                 // master in use
  IPAddress masterIp;
  uint32_t loginAttempts = 0, connects = 0, loginFailures = 0, reconnects = 0, timeouts = 0;
  uint32_t naks = 0;
  String lastNakStage;
  unsigned long lastNakMs = 0;
  unsigned long connectedSinceMs = 0;
  uint32_t dnsFailures = 0;
  uint32_t pings = 0, pongs = 0;
  uint32_t rttMs = 0, rttMinMs = 0, rttMaxMs = 0;
  uint32_t rxPackets = 0, txPackets = 0, txErrors = 0, foreignPackets = 0;
  // Net -> RF audio
  uint32_t netCalls = 0;           // streams played on the radio
  uint32_t netFrames = 0;          // voice frames handed to the modem
  uint32_t netQueueDrops = 0;      // frames dropped because our TX queue was full
  uint32_t netContention = 0;      // packets of a second, overlapping stream that were ignored
  uint32_t modemUnderruns = 0;     // modem queue ran empty in the middle of a call (audible gap)
  uint32_t modemStatusTimeouts = 0;
  uint32_t modemStalls = 0;        // modem stopped taking frames mid-call and was reset
  uint8_t modemQueueMax = 0;       // largest free space the modem reported (its queue size)
  // Data calls (SMS, GPS): CSBK preambles, data headers and data blocks
  uint32_t dataRfCalls = 0, dataRfFrames = 0;   // from the radio (frames = sent to the network)
  uint32_t dataNetCalls = 0, dataNetFrames = 0; // from the network to the radio
};
extern DmrNetStats dmrNetStats;
String dmrNetworkName(const String &host);
// Text the DMR task changes while the web, console and screen read it (login status, master in
// use, last refusal, caller): a String reassigned in one task while another copies it can free
// the memory under the reader. Change it with dmrSetText(), read it with dmrText() (a copy).
String dmrText(const String &s);
void dmrSetText(String &dst, const String &value);
String dmrServerInUse();          // the master the DMR task is on, else the configured one
void sendDMROptions();

// DMR network state (readable by other tasks, e.g. web/OLED)
extern volatile DMR_STATE dmrState;
extern volatile bool dmrLoggedIn;
extern String dmrLoginStatus;
bool dmrAuthRefused();                       // master refused the hotspot password in the last 90 s

// Task handle
extern TaskHandle_t dmrTaskHandle;

// Task init and entry points
void initDmrTask();
void dmrTask(void *parameter);
void initDmrLookupTask();
void dmrLookupTask(void *parameter);

// DMR user info cache
String getCachedDmrUserInfo(uint32_t dmrId);
// Queue an async lookup (cache, SD, radioid.net); the lookup task updates the call display when done.
// Used by P25 too (P25 radio ids are DMR ids). false = queue full or no lookup task.
bool dmrQueueUserLookup(uint32_t dmrId);

// DMR network protocol functions
void connectToDMRNetwork();
void sendDMRAuth(const uint8_t *salt);
void sendDMRConfig();
void sendDMRKeepalive();
void handleDMRNetwork();

// DMR modem control
void writeDMRStart(bool tx);

// DMR TX state (true when modem is actively transmitting DMR to RF)
extern volatile bool dmrTxActive;
// Battery calibration taking its readings (a minute): new network calls are not keyed up meanwhile
extern volatile bool dmrNetHold;

// DMR RF RX state (true while modem is receiving a DMR transmission from RF)
extern volatile bool dmrRfRxActive;

// DMR test transmission (web button): set to request; the DMR task checks and transmits
// ~2 s from the user's own DMR ID to TG 9 on TS2 (silent voice), see mmdvm_dmr.cpp
extern volatile bool dmrTestTxRequested;
extern volatile bool dmrUnlinkRequested;     // send a 4000 (drop dynamic talkgroups) from the DMR task
extern bool dmrSingleTg;                     // unlink automatically before the radio opens another TG
extern bool dmrSelfOnly;                     // NVS "dmr_self": only the own DMR ID goes from RF to the network (default off)
extern bool dmrTalkerAlias;                  // NVS "dmr_ta_on": looked-up callsign + name as Talker Alias (default off)
extern uint32_t dmrNetFilledBursts;          // silent bursts put in for lost/late network packets since boot
extern uint32_t dmrLinkedTg[3];              // last group called from the radio per slot (0 = none)
extern volatile uint32_t dmrLinkTgRequested; // link this TG from the hotspot (a short key-up), 0 = none
// The same as a function, safe from any task (the DMR task sends the short key-up on TS2). Used by the cross
// modes. Upstream d937548 (PD2EMC) named it this way.
inline void dmrRequestLinkTg(uint32_t tg) { dmrLinkTgRequested = tg; }
// Configuration profiles (system_profiles.cpp): log out of the master (RPTCL) and log in again with the
// settings in memory now (server, password, ID, options), then link `tgAfter` (0 = none). No restart.
void dmrRequestReconnect(uint32_t tgAfter);

// XLX reflector as the DMR network (requested by users). Kept apart from the master settings, so the
// BrandMeister server, password and options stay as they are and come back when XLX is turned off.
// NVS: xlx_num ("" = off), xlx_mod, xlx_host. The hotspot logs in on UDP 62030 and links the module
// with a private call to 4001..4026 on TS2 after every login (src/mmdvm/xlx_logic.h).
struct DmrXlxSettings {
  char num[4];        // "950"; "" = XLX off (the master settings are used)
  char module;        // 'A'..'Z'
  char host[16];      // address of the reflector (from the list, kept for the next start)
};
extern DmrXlxSettings dmrXlx;
extern volatile char dmrXlxLinkedModule;      // module linked on the reflector now, 0 = none
bool dmrXlxActive();                          // XLX chosen and the hotspot is not an ESP-NOW relay
String dmrXlxLabel();                         // "XLX950 D" (the linked module, else the chosen one)
// Link reflector `num` and `module` from the web, the screen or the console: saves the choice and logs in
// again (a new reflector) or changes module on the one in use. false = unknown number or module.
bool dmrXlxLink(const char *num, char module, const char *from);
bool dmrXlxSetModule(char module, const char *from);  // same reflector, other module
void dmrXlxOff(const char *from);                     // back to the master settings

// Private call mode (TFT menu, console): while a target is set, calls from the user's radio go to the
// network as PRIVATE calls to that DMR ID instead of the radio's own destination (not 4000 / 9990).
// Ends after 10 minutes without a call from the radio, or when cleared. Requested by users.
extern volatile uint32_t dmrPrivateTarget;           // 0 = off
extern volatile unsigned long dmrPrivateTargetMs;    // millis() of the last use (or of setting it)
extern char dmrPrivateTargetCall[12];                // callsign for the screen ("" = only the ID)
// id 0 = off. call may be "" or nullptr. from = who set it (log).
void dmrSetPrivateTarget(uint32_t id, const char *call, const char *from);

// Favourite talkgroups (NVS "tg_favs": "91=World-wide;724=Brazil")
#define DMR_MAX_FAVORITES 16
struct DmrFavorite { uint32_t tg; char name[24]; };
extern DmrFavorite dmrFavorites[DMR_MAX_FAVORITES];
extern int dmrFavoriteCount;
void dmrFavoritesFromString(const String &s);
String dmrFavoritesToString();
const char *dmrFavoriteName(uint32_t tg);

// millis() of the last DMRD packet sent to / received from the network (0 = none yet), for the
// TFT data arrows. Keepalives and login packets do not count.
extern volatile unsigned long dmrLastNetTxMs;
extern volatile unsigned long dmrLastNetRxMs;

#endif // MMDVM_DMR_H
