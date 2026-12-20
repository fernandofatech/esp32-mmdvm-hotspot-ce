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
 * MMDVM DMR Protocol Module Implementation
 *
 * Handles:
 * - BrandMeister network login (RPTL/RPTK/RPTC state machine)
 * - Keepalive (RPTPING/MSTPONG)
 * - Incoming DMR network packets (DMRD)
 * - Modem serial DMR frame processing
 */

#include <Arduino.h>
#include "src/system/net_resolve.h"   // netHostByName(): WiFi.hostByName is not task-safe
#include <WiFi.h>
#include <WiFiUdp.h>

#include "mbedtls/md.h"
#include "src/system/system_activity.h"
#include "src/system/system_wifi.h"
#include "src/boards/board.h"
#if BOARD_HAS_SQLITE
#include "sqlite3.h"
#endif
#include <SD.h>

#include "src/system/system_extras.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/mmdvm/mmdvm_pocsag.h"
#include "src/mmdvm/mmdvm_mode.h"           // multi-mode core: DMR parks while another mode is active
#include "src/mmdvm/mmdvm_ysf2dmr.h"        // C4FM > DMR: uses this task's network login while DMR is parked
#include "src/system/system_logger.h"
#include "src/system/system_modem.h"
#include "src/services/service_mqtt.h"
#include "src/system/system_eth.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "src/system/system_firmware.h"
#include "include/config.h"
#include "src/system/system_oled.h"
#include "src/services/system_espnow.h"
#include "src/system/system_heapdebug.h"
#include "src/mmdvm/dmr_lc.h"
#include "src/mmdvm/dmr_encode.h"
#include "src/mmdvm/dmr_ambe.h"            // BER of the voice (DMRD byte 53, network call BER): upstream b2caa77
#include "src/system/system_rfcmd.h"
#include "src/web/include/bm_servers.h"
#include "src/system/voice_tap.h"          // voice frames for the web player (/player)
#include "src/mmdvm/mmdvm_dmr2ysf.h"        // DMR > YSF: this task runs the radio, the bridge is its network
#include "src/mmdvm/mmdvm_nxdn2dmr.h"       // NXDN > DMR: uses this task's network login while DMR is parked
#include "src/mmdvm/mmdvm_dmr2nxdn.h"       // DMR > NXDN: this task runs the radio, the bridge is its network
#include "src/mmdvm/mmdvm_nxdn.h"          // DMR > NXDN: the reflector and the caller's name
#include "src/system/system_p25nxdndir.h"
#include "src/system/system_ysfdir.h"       // DMR > YSF: name of the YSF caller
#include "src/mmdvm/mmdvm_ysf.h"           // DMR > YSF: the reflector name for the screen
#include "src/mmdvm/xlx_logic.h"
#include "src/system/system_xlxdir.h"
#include <Preferences.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
#include "src/system/system_tgdir.h"
#endif
#ifndef TFT_N
#define TFT_N(s) s                                 // marks the texts for the screen translations
#endif

// Cross modes with another radio mode whose network is this task's login (C4FM > DMR, NXDN > DMR)
static bool netBridgeActive() {
  return mmdvmActiveMode == MMDVM_MODE_YSF2DMR || mmdvmActiveMode == MMDVM_MODE_NXDN2DMR;
}
static bool bridgeRfBusy() { return ysf2dmrRfBusy() || nxdn2dmrRfBusy(); }

// DMR > YSF and DMR > NXDN cross modes: the radio side runs here as in the DMR mode, but the "network" is
// the bridge (mmdvm_dmr2ysf.cpp / mmdvm_dmr2nxdn.cpp) instead of a master: no login, packets to and from
// its queues.
static inline bool dmrLocal() {
  return mmdvmActiveMode == MMDVM_MODE_DMR2YSF || mmdvmActiveMode == MMDVM_MODE_DMR2NXDN;
}

// SD card status from system_sdcard.h
extern bool sdCardMounted;

// Forward declarations
String lookupDmrUserInfo(uint32_t dmrId, String &source);
static void parseDmrUserInfo(const String &userInfo, String &callsign, String &name,
                              String &city, String &state, String &country);
static QueueHandle_t dmrLookupQueue = nullptr;
static String tryExtractTA(const uint8_t* frame33, bool isNewTx);

// Escape a string for safe embedding in a JSON value
static String jsonStr(const String &s) {
  String out;
  out.reserve(s.length() + 4);
  for (int i = 0; i < (int)s.length(); i++) {
    char c = s[i];
    if      (c == '"')  out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (c == '\n') out += "\\n";
    else if (c == '\r') out += "\\r";
    else                out += c;
  }
  return out;
}

// MQTT topics
extern String mqttDmrTaskTopic;
extern String mqttModemTaskTopic;

// Settings from main .ino
extern String userCallsign;
extern uint32_t userDmrId;
extern uint8_t userDmrSsid;
extern String dmrServer;
extern uint16_t dmrPort;
extern uint16_t dmrLocalPort;
extern String dmrPassword;
extern String hotspotCallsign;
extern String hotspotLatitude;
extern String hotspotLongitude;
extern int hotspotHeight;
extern String hotspotLocation;
extern String hotspotDescription;
extern String hotspotUrl;
extern uint32_t dmrRxFreq;
extern uint32_t dmrTxFreq;
extern uint8_t dmrColorCode;
extern uint8_t dmrRfPower;
extern bool sdcardEnabled;
extern String dmrApiUrl;
extern uint16_t dmrApiTimeout;
extern bool dmrServerEspNow;

// Task handle
TaskHandle_t dmrTaskHandle = NULL;

// DMR network state (accessible by other tasks)
volatile DMR_STATE dmrState = DMR_STATE::DISCONNECTED;
volatile bool dmrLoggedIn = false;
String dmrLoginStatus = "Not Connected";

// File-scope UDP socket (only used by dmrTask)
static WiFiUDP dmrUdp;

// Login state tracking
static uint8_t dmrSalt[4];
static unsigned long lastLoginAttempt = 0;
static int loginAttempts = 0;
static unsigned long lastKeepalive = 0;
static unsigned long lastMasterRxMs = 0;   // last packet of any kind from the master (pong, data, ...)

// ===== Network layer: resolved master, statistics, options, failover =====
// The master address is resolved once per login attempt. Resolving the host name for every packet
// (beginPacket(host, port)) cost a DNS round trip per voice frame and failed whenever DNS hiccuped.
extern String dmrServer2;                 // optional fallback master (same network), "" = none
extern String dmrOptions;                 // RPTO options string, "" = not sent
static IPAddress dmrMasterIp;
static bool dmrMasterIpOk = false;
static String dmrActiveServer;            // dmrServer or dmrServer2, whichever is in use
static unsigned long dmrPingSentMs = 0;
DmrNetStats dmrNetStats;

// ===== XLX reflector as the network (see mmdvm_dmr.h and xlx_logic.h) =====
DmrXlxSettings dmrXlx = {"", 'A', ""};
volatile char dmrXlxLinkedModule = 0;
static uint16_t dmrConnPort = 0;               // port of the session being opened (master or XLX)
static unsigned long xlxLinkDueMs = 0;         // link the module at this time (after a login), 0 = no
static volatile bool xlxModuleChangeRequested = false;

#ifdef CE_EDITION_BM
bool dmrXlxActive() { return false; }                // BrandMeister Edition: no XLX
#else
bool dmrXlxActive() { return dmrXlx.num[0] && !dmrServerEspNow && !dmrLocal(); }
#endif

String dmrXlxLabel() {
  char m = dmrXlxLinkedModule ? (char)dmrXlxLinkedModule : dmrXlx.module;
  char b[12];
  xlxLabel(dmrXlx.num, m, b, sizeof(b));
  return b;
}

static void dmrXlxSave() {
  Preferences pr;
  if (!pr.begin("mmdvm", false)) return;
  pr.putString("xlx_num", dmrXlx.num);
  pr.putUChar("xlx_mod", (uint8_t)dmrXlx.module);
  pr.putString("xlx_host", dmrXlx.host);
  pr.end();
}

bool dmrXlxSetModule(char module, const char *from) {
  module = (char)toupper((unsigned char)module);
  if (module < 'A' || module > 'Z' || !dmrXlx.num[0]) return false;
  dmrXlx.module = module;
  dmrXlxSave();
  xlxModuleChangeRequested = true;             // the DMR task sends 4000 / 400x when logged in
  addLogMessage("[DMR] XLX" + String(dmrXlx.num) + ": module " + String(module) + " (" + String(from ? from : "?") + ")");
  return true;
}

bool dmrXlxLink(const char *num, char module, const char *from) {
  char n[4];
  if (!xlxNormaliseNumber(num, n)) return false;
  const XlxReflector *r = xlxDirFind(n);
  if (!r && xlxDirState() == XLD_READY && strcmp(n, dmrXlx.num)) return false;   // not an XLX reflector
  if (!module) module = (r && r->module) ? r->module : (!strcmp(n, dmrXlx.num) ? dmrXlx.module : 'A');
  module = (char)toupper((unsigned char)module);
  if (module < 'A' || module > 'Z') return false;
  bool same = dmrXlxActive() && !strcmp(n, dmrXlx.num) && (!r || !strcmp(r->host, dmrXlx.host));
  if (same) return dmrXlxSetModule(module, from);
  if (strcmp(n, dmrXlx.num)) dmrXlx.host[0] = 0;
  memcpy(dmrXlx.num, n, sizeof(dmrXlx.num));
  dmrXlx.module = module;
  if (r) strlcpy(dmrXlx.host, r->host, sizeof(dmrXlx.host));
  dmrXlxSave();
  xlxDirRequest();                             // names, and the address when it is not known yet
  addLogMessage("[DMR] XLX" + String(n) + " module " + String(module) + " chosen (" + String(from ? from : "?") +
                "): logging in on port " + String(XLX_PORT) + (dmrServerEspNow ? " when the hotspot is not an ESP-NOW relay" : ""));
  dmrRequestReconnect(0);
  return true;
}

void dmrXlxOff(const char *from) {
  if (!dmrXlx.num[0]) return;
  dmrXlx.num[0] = 0;
  dmrXlxSave();
  addLogMessage("[DMR] XLX off (" + String(from ? from : "?") + "): back to the master " + dmrServer);
  dmrRequestReconnect(0);
}

// Friendly network name from the master host name (logs, TFT, diagnostics)
String dmrNetworkName(const String &host)
{
  if (dmrXlxActive() && dmrXlx.host[0] && host == dmrXlx.host) return "XLX" + String(dmrXlx.num);
  const BMServer *known = findKnownServer(host);   // also names masters given as an IP (DMR+)
  if (known) return known->network;
  String h = host; h.toLowerCase();
  if (h.indexOf("brandmeister") >= 0) return "BrandMeister";
  if (h.indexOf("tgif") >= 0)         return "TGIF";
  if (h.indexOf("freedmr") >= 0)      return "FreeDMR";
  if (h.indexOf("adn") >= 0)          return "ADN Systems";
  if (h.indexOf("ipsc2") >= 0 || h.indexOf("dmrplus") >= 0) return "DMR+";
  if (h.indexOf("systemx") >= 0 || h.indexOf("freestar") >= 0) return "SystemX (FreeSTAR)";
  if (dmrPort == 62030)               return "XLX";
  if (dmrPort == 55555)               return "DMR+ (IPSC2)";
  if (h.indexOf("xlx") >= 0)          return "XLX";
  return host;
}

// The master refused the password in the last 90 s (and we are not logged in): screens say so instead
// of "connecting..." forever. Usual cause: the BrandMeister password on TGIF or the other way round.
bool dmrAuthRefused()
{
  return !dmrLoggedIn && dmrNetStats.lastNakMs && millis() - dmrNetStats.lastNakMs < 90000 &&
         dmrNetStats.lastNakStage == "AUTH";
}

static bool dmrResolveMaster(const String &host)
{
  IPAddress ip;
  if (ip.fromString(host) || netHostByName(host.c_str(), ip) == 1) {
    dmrMasterIp = ip;
    dmrMasterIpOk = true;
    dmrNetStats.masterIp = ip;
    return true;
  }
  dmrMasterIpOk = false;
  dmrNetStats.dnsFailures++;
  addLogMessage("[DMR] Cannot resolve " + host + " (DNS)");
  return false;
}

// Every packet to the master goes through here
static void dmrSendToMaster(const uint8_t *data, size_t len)
{
  if (!dmrMasterIpOk) return;
  dmrUdp.beginPacket(dmrMasterIp, dmrConnPort ? dmrConnPort : dmrPort);
  dmrUdp.write(data, len);
  if (dmrUdp.endPacket()) dmrNetStats.txPackets++;
  else dmrNetStats.txErrors++;
}

static void putId(uint8_t *p, uint32_t id)
{
  p[0] = (id >> 24) & 0xFF; p[1] = (id >> 16) & 0xFF; p[2] = (id >> 8) & 0xFF; p[3] = id & 0xFF;
}

// ===== Profiles: reconnect with new settings (dmrRequestReconnect) =====
// The session is closed with the ID and port it was opened with: the profile may already have
// changed both in memory when the DMR task handles the request.
static volatile bool dmrReconnectRequested = false;
static volatile uint32_t dmrTgAfterLogin = 0;   // link this TG once logged in again (0 = none)
static bool dmrReconnectNow = false;            // skip the 30 s reconnect delay once
static uint32_t dmrSessionId = 0;
static uint16_t dmrSessionPort = 0;

void dmrRequestReconnect(uint32_t tgAfter)
{
  dmrTgAfterLogin = tgAfter;
  dmrReconnectRequested = true;
}

static void dmrSendClose()
{
  if (!dmrMasterIpOk || !dmrSessionId || !dmrSessionPort) return;
  uint8_t p[9];
  memcpy(p, "RPTCL", 5);
  putId(p + 5, dmrSessionId);
  dmrUdp.beginPacket(dmrMasterIp, dmrSessionPort);
  dmrUdp.write(p, sizeof(p));
  dmrUdp.endPacket();
}

// Network→RF transmission state
volatile bool dmrTxActive = false;       // Modem is in DMR TX mode (extern in mmdvm_dmr.h)
// (lastDMRFrameTime removed — TX start/stop is now driven by netRxActive session)

// RF→Network receive state
volatile bool dmrRfRxActive = false;     // Modem is receiving a DMR signal from RF
static unsigned long dmrRfRxLastFrameMs = 0; // Timestamp of last CMD_DMR_DATA frame from modem

extern bool mmdvmDebug;

// Diagnostics for RF → network development ("Modem debug log" on): hex dump of the frames that matter
// from the modem — data-sync frames (voice LC header, terminator, ...) and the first voice-sync frame
// after them. Payload = control byte + 33-byte DMR burst; split over two log lines (128-char limit).
// Control byte (MMDVM protocol): 0x40 = data sync (low nibble = data type), 0x20 = voice sync.
static void logRfFrameForDebug(uint8_t slot, const uint8_t *payload, uint8_t length) {
  static bool voiceLoggedSinceSync[3] = {true, true, true};
  uint8_t ctrl = length > 0 ? payload[0] : 0;
  bool dataSync = ctrl & 0x40, voiceSync = ctrl & 0x20;
  if (dataSync) {
    voiceLoggedSinceSync[slot] = false;
  } else if (voiceSync && !voiceLoggedSinceSync[slot]) {
    voiceLoggedSinceSync[slot] = true;
  } else {
    return;   // other voice frames: not logged (16 per second)
  }
  for (int part = 0; part < 2; part++) {
    int from = part * 17, to = (part == 0) ? min((int)length, 17) : (int)length;   // part 2 incl. extra bytes (RSSI)
    char line[96];
    int n = snprintf(line, sizeof(line), "[MODEM-DBG] RF TS%u ctrl=%02X %d/2:", slot, ctrl, part + 1);
    for (int i = from; i < to && n < (int)sizeof(line) - 4; i++)
      n += snprintf(line + n, sizeof(line) - n, " %02X", payload[i]);
    addLogMessage(String(line));
  }
}

String getCachedDmrUserInfo(uint32_t dmrId);

// ===== RF → network, step 1: understand what the user's radio sends (nothing is sent to the network yet)
// Control byte (MMDVM protocol): 0x40 = data sync, low nibble = data type; 0x20 = voice sync.
// Voice LC header → decode Full LC (src, dst) → show the call (displays, web) as RF/RX.
static uint32_t rfCallSrc[3] = {0, 0, 0};
static uint32_t rfCallDst[3] = {0, 0, 0};
static bool     rfCallGroup[3] = {true, true, true};

// ===== RF quality, step 4: bit error rate, as MMDVMHost DMRSlot (m_rfErrs / m_rfBits)
// The AMBE bit errors of every voice burst (dmr_ambe.cpp, 141 bits each), so RF and network calls are
// measured the same way (upstream cf1de10, PD2EMC). Headers are not counted: a garbled one is reported
// as a bad header. No RSSI: the 2 extra bytes MMDVM_HS appends are a constant (0x002F).
static bool rfEmbeddedLc(uint8_t slot, const uint8_t *frame33, uint32_t &src, uint32_t &dst, bool &group);
volatile bool dmrNetHold = false;
static bool dmrTestTxActive = false;   // DMR test transmission running (see startDmrTestTx)
static void rfEmbeddedLcReset();
static uint32_t rfQBits = 0, rfQErrs = 0, rfQBadHdr = 0;
static uint32_t rfQSrc = 0;           // caller of the measured call
static float    rfLastBer = -1.0f;    // result of the last report (for the rf_ended event), -1 = none
static volatile float    rfFinalBer = -1.0f;   // last final BER, kept (Calibrate screen, console, web)
static volatile uint32_t rfBerSeq = 0;        // +1 per final BER

// Calibration screen / console / web (system_rfcmd.h)
float dmrRfBer(bool &onAir) {
  onAir = rfCallSrc[1] != 0 || rfCallSrc[2] != 0;
  uint32_t bits = rfQBits, errs = rfQErrs;
  if (onAir && bits >= 200) return 100.0f * errs / bits;   // running value once there is enough to say
  onAir = false;
  return rfFinalBer;
}
uint32_t dmrRfBerSeq() { return rfBerSeq; }
float dmrRfLastBer() { return rfFinalBer; }

static void rfQualityReset() {
  rfQBits = rfQErrs = rfQBadHdr = 0;
}

static void rfQualityReport() {
  if (rfQBits == 0) { rfLastBer = -1.0f; return; }
  rfLastBer = 100.0f * rfQErrs / rfQBits;
  rfFinalBer = rfLastBer;
  rfBerSeq++;
  if (rfQSrc) setDmrLastCallBer(String(rfQSrc), rfLastBer);   // call history / web / TFT
  char line[128];
  int n = snprintf(line, sizeof(line), "[DMR] RF quality: BER %.1f%% (%lu/%lu bits)",
                   100.0f * rfQErrs / rfQBits, (unsigned long)rfQErrs, (unsigned long)rfQBits);
  if (rfQBadHdr) snprintf(line + n, sizeof(line) - n, ", %lu bad header(s)", (unsigned long)rfQBadHdr);
  addLogMessage(String(line));
  rfQualityReset();
}

static bool rfNetPrivateFor(uint8_t slot, uint32_t &dst);   // private call mode (below)

static void showRfCall(uint8_t slot) {
  uint32_t src = rfCallSrc[slot];
  String userInfo = getCachedDmrUserInfo(src);
  String callsign, name, city, state, country;
  parseDmrUserInfo(userInfo, callsign, name, city, state, country);
  uint32_t privDst;
  if (rfNetPrivateFor(slot, privDst)) setDmrCallRoute(privDst, slot, false, false);   // private call mode
  else setDmrCallRoute(rfCallDst[slot], slot, rfCallGroup[slot], false);   // RF → (network)
  setDmrTxUserInfo(callsign, String(src), name, city, state, country);
}

// ===== RF → network, step 2: send the user's call to BrandMeister (Homebrew DMRD packets)
// DMRD (55 bytes): "DMRD", seq, src(3), dst(3), repeater ID(4), flags, stream ID(4), burst(33), BER, RSSI.
// Flags: bit 7 = slot 2, bit 6 = private call, bits 5-4 = frame type (0 voice, 1 voice sync,
// 2 data sync), bits 3-0 = voice frame number (A-F = 0-5) or data type.
// A stream only starts on a header that passed the RS check; it ends on the terminator or when
// the modem stops delivering frames (see dmrTask).
static uint32_t getDmrIdToSend();
static bool          rfNetActive = false;
static uint8_t       rfNetSlot = 0;
static uint32_t      rfNetStream = 0;
static uint8_t       rfNetSeq = 0;
static uint8_t       rfNetVoiceN = 0;
static uint32_t      rfNetFrames = 0;
static bool          rfNetData = false;    // the stream is a data call (SMS, GPS), not voice
static RfTot         rfTot;                // transmit time limit (rf_tot.h)

// ===== Private call mode: the radio's call goes to the network as a private call to another ID =====
// The DMRD header gets the new destination and the private flag; the voice LC header and the
// terminator are rebuilt with a unit-to-unit Full LC for that ID; voice frames B-E get a new embedded
// LC (the 32 signalling bits between the EMB halves, placed by the LCSS of the radio's own EMB), the
// AMBE voice bits and the EMB stay as the radio sent them. Bursts with LCSS 0 (null / reverse channel,
// usually frame F) are not touched. Embedded data the radio sends instead of the LC in some superframes
// (talker alias, GPS) is replaced by the new LC as well.
volatile uint32_t dmrPrivateTarget = 0;
volatile unsigned long dmrPrivateTargetMs = 0;
char dmrPrivateTargetCall[12] = "";
static const unsigned long DMR_PRIVATE_IDLE_MS = 10UL * 60UL * 1000UL;
static bool     rfNetPrivate = false;     // this RF→Net stream is rewritten
static uint32_t rfNetPrivDst = 0;
static bool     rfNetPrivEmb[128];
static uint8_t  rfNetPrivFrag = 0;       // next embedded LC fragment (follows the radio's LCSS)
static uint8_t  taGetLCSS(const uint8_t* f);   // EMB of a voice burst (with FEC), below

void dmrSetPrivateTarget(uint32_t id, const char *call, const char *from) {
  if (id == 0 || id > 16776415) {
    if (dmrPrivateTarget)
      addLogMessage("[DMR] Private call mode off (" + String(from ? from : "?") + "), was " +
                    String(dmrPrivateTargetCall[0] ? dmrPrivateTargetCall : "") + " ID " + String(dmrPrivateTarget));
    dmrPrivateTarget = 0;
    dmrPrivateTargetCall[0] = 0;
    return;
  }
  bool same = dmrPrivateTarget == id;
  strlcpy(dmrPrivateTargetCall, call ? call : "", sizeof(dmrPrivateTargetCall));
  dmrPrivateTargetMs = millis();
  dmrPrivateTarget = id;
  addLogMessage("[DMR] Private call mode" + String(same ? " updated" : "") + ": calls from your radio go to " +
                (dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall) + " " : String("")) + "ID " + String(id) +
                " as private calls (" + String(from ? from : "?") + "; ends after 10 min without a call)");
}

static bool rfNetPrivateFor(uint8_t slot, uint32_t &dst) {
  dst = rfNetPrivDst;
  return rfNetActive && rfNetPrivate && slot == rfNetSlot;
}

static void putBurstBit(uint8_t *buf, int bit, bool v) {
  uint8_t mask = (uint8_t)(0x80 >> (bit & 7));
  if (v) buf[bit >> 3] |= mask; else buf[bit >> 3] &= (uint8_t)~mask;
}


// Callsign of the radio's caller for the bridge (looked up once per call)
static const char *rfCallsignFor(uint32_t src) {
  static uint32_t lastSrc = 0;
  static char call[11] = "";
  if (src != lastSrc) {
    lastSrc = src;
    String c, n, ci, st, co;
    parseDmrUserInfo(getCachedDmrUserInfo(src), c, n, ci, st, co);
    c.trim();
    if (!c.length() || c.length() > 10) c = (src == userDmrId || src == getDmrIdToSend()) ? userCallsign : String("");
    strlcpy(call, c.c_str(), sizeof(call));
  }
  return call;
}

static void sendRfToNet(uint8_t flags, const uint8_t *burst, uint8_t ber = 0) {
  if (!rfTotPass(rfTot, "DMR")) return;
  uint8_t slot = rfNetSlot;
  uint32_t src = rfCallSrc[slot], dst = rfCallDst[slot], rpt = getDmrIdToSend();
  bool group = rfCallGroup[slot];
  uint8_t rewritten[33];
  if (rfNetPrivate) {
    dst = rfNetPrivDst;
    group = false;
    memcpy(rewritten, burst, 33);
    uint8_t frameType = flags & 0x30, low = flags & 0x0F;
    if (frameType == 0x20 && (low == DMR_DT_VOICE_LC_HEADER || low == DMR_DT_TERMINATOR_WITH_LC)) {
      uint8_t lc[12];
      dmrBuildFullLc(low, src, dst, false, lc);
      dmrBuildDataBurst(low, dmrColorCode, lc, rewritten);
    } else if (frameType == 0x00 && low >= 1 && low <= 5) {    // voice B-F: embedded LC fragments
      // The radio's own EMB says which fragment this burst carries (LCSS 1 first, 3 continuation,
      // 2 last; 0 = single fragment / null, left alone). The EMB itself stays as it is.
      uint8_t lcss = taGetLCSS(burst);
      int frag = -1;
      if (lcss == 1) { frag = 0; rfNetPrivFrag = 1; }
      else if (lcss == 3 && rfNetPrivFrag >= 1 && rfNetPrivFrag <= 2) frag = rfNetPrivFrag++;
      else if (lcss == 2) { frag = 3; rfNetPrivFrag = 0; }
      if (frag >= 0)
        for (int i = 0; i < 32; i++) putBurstBit(rewritten, 116 + i, rfNetPrivEmb[frag * 32 + i]);
    }
    burst = rewritten;
    dmrPrivateTargetMs = millis();                 // in use: the 10 minutes start again
  }
  uint8_t p[55];
  memcpy(p, "DMRD", 4);
  p[4]  = rfNetSeq++;
  p[5]  = src >> 16; p[6] = src >> 8; p[7] = src;
  p[8]  = dst >> 16; p[9] = dst >> 8; p[10] = dst;
  p[11] = rpt >> 24; p[12] = rpt >> 16; p[13] = rpt >> 8; p[14] = rpt;
  p[15] = (slot == 2 ? 0x80 : 0x00) | (group ? 0x00 : 0x40) | flags;
  p[16] = rfNetStream >> 24; p[17] = rfNetStream >> 16; p[18] = rfNetStream >> 8; p[19] = rfNetStream;
  memcpy(&p[20], burst, 33);
  dmrLastNetTxMs = millis();               // TFT data arrow (also via the ESP-NOW relay)
  p[53] = ber;   // BER: AMBE bit errors of a voice burst (0..141, as MMDVMHost), 0 for headers / data
  p[54] = 0;     // RSSI (MMDVM_HS sends no usable value)
  if (dmrLocal()) {                          // DMR > YSF / NXDN: to the bridge
    if (mmdvmActiveMode == MMDVM_MODE_DMR2NXDN) dmr2nxdnFromRf(p);
    else dmr2ysfFromRf(p, rfCallsignFor(src));
    rfNetFrames++;
    return;
  }
#if ESPNOW_SENDER
  if (dmrServerEspNow) {                     // relay node: back to the sender over ESP-NOW
    espnowSendDmrUplink(p, sizeof(p));
    rfNetFrames++;
    return;
  }
#endif
  dmrSendToMaster(p, sizeof(p));
  rfNetFrames++;
}

// ===== Unlink: drop the dynamic talkgroups on the network (a call to 4000) =====
// Same as dialling 4000 on the radio, but sent by the hotspot straight to the master, so a radio with
// one channel does not need a 4000 contact. BrandMeister, TGIF and XLX take a private call to 4000;
// FreeDMR, ADN and SystemX route "OFF: [4000]" as a group call to TG 4000 on TS2.
volatile bool dmrUnlinkRequested = false;
bool dmrSingleTg = false;                 // NVS "dmr_single": unlink before the radio opens another TG
uint32_t dmrLinkedTg[3] = {0, 0, 0};
static uint32_t rfRelinkTg[3] = {0, 0, 0};   // one TG at a time: relink this TG when the RF call ends

// Talkgroups that are not "linked" on the network: local, parrot, unlink, reflector control
static bool isLinkableTg(uint32_t tg) {
  return tg != 0 && tg != 9 && tg != 4000 && tg != 9990 && !(tg >= 4001 && tg <= 4026);
}

static bool unlinkAsGroupCall() {
  String n = dmrNetworkName(dmrActiveServer.length() ? dmrActiveServer : dmrServer);
  return n == "FreeDMR" || n == "ADN Systems" || n.startsWith("SystemX");
}

static void sendNetFrame(uint8_t slot, uint32_t src, uint32_t dst, bool group, uint32_t stream,
                         uint8_t &seq, uint8_t flags, const uint8_t *burst) {
  uint32_t rpt = getDmrIdToSend();
  uint8_t p[55];
  memcpy(p, "DMRD", 4);
  p[4]  = seq++;
  p[5]  = src >> 16; p[6] = src >> 8; p[7] = src;
  p[8]  = dst >> 16; p[9] = dst >> 8; p[10] = dst;
  p[11] = rpt >> 24; p[12] = rpt >> 16; p[13] = rpt >> 8; p[14] = rpt;
  p[15] = (slot == 2 ? 0x80 : 0x00) | (group ? 0x00 : 0x40) | flags;
  p[16] = stream >> 24; p[17] = stream >> 16; p[18] = stream >> 8; p[19] = stream;
  memcpy(&p[20], burst, 33);
  p[53] = 0; p[54] = 0;
  dmrSendToMaster(p, sizeof(p));
  dmrLastNetTxMs = millis();
}

// A short key-up from the hotspot itself (no audio): 3 headers, two superframes of silence and the
// terminator, paced at 60 ms like a radio (about one second). The master ignores a call that arrives
// as a burst. Calls wait in a small queue, so "unlink, then link" goes out in order.
struct NetShortCall { uint8_t slot; uint32_t dst; bool group; };
static NetShortCall shortCallQueue[4];
static uint8_t shortCallCount = 0;
static bool shortCallActive = false;
static NetShortCall shortCallCur;
static uint32_t shortCallStream = 0;
static uint8_t shortCallSeq = 0, shortCallStep = 0;
static unsigned long shortCallLastMs = 0;
static bool shortCallEmb[128];

static bool sendNetShortCall(uint8_t slot, uint32_t dst, bool group) {
  if (dmrServerEspNow || !dmrLoggedIn || dmrState != DMR_STATE::CONNECTED) {
    addLogMessage("[DMR] Network call refused: not connected to a network");
    return false;
  }
  if (shortCallCount >= sizeof(shortCallQueue) / sizeof(shortCallQueue[0])) return false;
  shortCallQueue[shortCallCount++] = {slot, dst, group};
  return true;
}

static bool netShortCallBusy() { return shortCallActive || shortCallCount > 0; }

static void netShortCallTick() {
  if (!shortCallActive) {
    if (shortCallCount == 0) return;
    shortCallCur = shortCallQueue[0];
    for (uint8_t i = 1; i < shortCallCount; i++) shortCallQueue[i - 1] = shortCallQueue[i];
    shortCallCount--;
    shortCallActive = true;
    shortCallStream = esp_random();
    shortCallSeq = 0;
    shortCallStep = 0;
    shortCallLastMs = 0;
    dmrBuildEmbeddedLc(userDmrId, shortCallCur.dst, shortCallCur.group, shortCallEmb);
  }
  if (shortCallLastMs && millis() - shortCallLastMs < 60) return;
  shortCallLastMs = millis();
  const NetShortCall &c = shortCallCur;
  uint8_t lc[12], burst[33];
  const uint8_t HEADERS = 3, VOICE = 12;
  if (shortCallStep < HEADERS) {
    dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, userDmrId, c.dst, c.group, lc);
    dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, dmrColorCode, lc, burst);
    sendNetFrame(c.slot, userDmrId, c.dst, c.group, shortCallStream, shortCallSeq, 0x20 | DMR_DT_VOICE_LC_HEADER, burst);
  } else if (shortCallStep < HEADERS + VOICE) {
    uint8_t n = (shortCallStep - HEADERS) % 6;
    dmrBuildVoiceBurst(n, dmrColorCode, shortCallEmb, burst);
    sendNetFrame(c.slot, userDmrId, c.dst, c.group, shortCallStream, shortCallSeq, n == 0 ? 0x10 : n, burst);
  } else {
    dmrBuildFullLc(DMR_DT_TERMINATOR_WITH_LC, userDmrId, c.dst, c.group, lc);
    dmrBuildDataBurst(DMR_DT_TERMINATOR_WITH_LC, dmrColorCode, lc, burst);
    sendNetFrame(c.slot, userDmrId, c.dst, c.group, shortCallStream, shortCallSeq, 0x20 | DMR_DT_TERMINATOR_WITH_LC, burst);
    shortCallActive = false;
    return;
  }
  shortCallStep++;
}

static bool sendNetUnlink(uint8_t slot) {
  bool group = unlinkAsGroupCall();
  if (!sendNetShortCall(slot, 4000, group)) return false;
  addLogMessage("[DMR] Unlink: " + String(group ? "TG " : "private call ") + "4000 on TS" + String(slot) +
                " to " + dmrNetworkName(dmrActiveServer) +
                (dmrLinkedTg[slot] ? " (was TG " + String(dmrLinkedTg[slot]) + ")" : String("")));
  dmrLinkedTg[slot] = 0;
  if (dmrXlxActive()) dmrXlxLinkedModule = 0;      // XLX: 4000 unlinks the module
  return true;
}

// XLX: take the reflector to the chosen module (private calls on TS2, 4000 first when another is linked)
static void xlxLinkModule(const char *why) {
  uint32_t calls[2];
  char linked = dmrXlxLinkedModule;
  int n = xlxModuleCalls(linked, dmrXlx.module, calls);
  if (!n) return;
  for (int i = 0; i < n; i++)
    if (!sendNetShortCall(XLX_SLOT, calls[i], false)) return;
  dmrXlxLinkedModule = dmrXlx.module;
  addLogMessage("[DMR] XLX" + String(dmrXlx.num) + ": linking module " + String(dmrXlx.module) + " (" +
                (linked ? "private calls 4000, " : "private call ") + String(xlxModuleTg(dmrXlx.module)) +
                " on TS2, " + why + ")");
#if BOARD_HAS_TFT
  tftNotify("XLX", dmrXlxLabel().c_str(), TFT_N("linking..."), 2500);
#endif
}

// ===== Link a talkgroup from the hotspot (web, console, TFT favourites) =====
// A short group call to the TG makes the master add it as a dynamic subscription on that slot, the same
// as keying up on it from the radio. Others on the TG see a brief call with no audio.
volatile uint32_t dmrLinkTgRequested = 0;
DmrFavorite dmrFavorites[DMR_MAX_FAVORITES];
int dmrFavoriteCount = 0;

void dmrFavoritesFromString(const String &s) {
  dmrFavoriteCount = 0;
  int from = 0;
  while (from < (int)s.length() && dmrFavoriteCount < DMR_MAX_FAVORITES) {
    int end = s.indexOf(';', from);
    if (end < 0) end = s.length();
    String item = s.substring(from, end);
    from = end + 1;
    int eq = item.indexOf('=');
    uint32_t tg = (eq < 0 ? item : item.substring(0, eq)).toInt();
    if (tg == 0 || tg > 16776415) continue;
    DmrFavorite &f = dmrFavorites[dmrFavoriteCount++];
    f.tg = tg;
    strlcpy(f.name, eq < 0 ? "" : item.substring(eq + 1).c_str(), sizeof(f.name));
  }
}

String dmrFavoritesToString() {
  String s;
  for (int i = 0; i < dmrFavoriteCount; i++) {
    if (i) s += ';';
    s += String(dmrFavorites[i].tg);
    if (dmrFavorites[i].name[0]) { s += '='; s += dmrFavorites[i].name; }
  }
  return s;
}

const char *dmrFavoriteName(uint32_t tg) {
  for (int i = 0; i < dmrFavoriteCount; i++)
    if (dmrFavorites[i].tg == tg) return dmrFavorites[i].name;
  return "";
}

static void linkTalkgroup(uint32_t tg) {
  const uint8_t slot = 2;                          // simplex hotspots use TS2
  if (dmrXlxActive()) {                            // XLX: modules, not talkgroups
    char m = xlxTgModule(tg);
    if (m) dmrXlxSetModule(m, "talkgroup 400x");
    else addLogMessage("[DMR] XLX" + String(dmrXlx.num) + ": talkgroups are not linked on a reflector, choose a module (4001-4026 = A-Z)");
    return;
  }
  bool xlxModule = tg >= 4001 && tg <= 4026;       // XLX: private call to 4001-4026 picks module A-Z
  if (dmrSingleTg && !xlxModule && dmrLinkedTg[slot] && dmrLinkedTg[slot] != tg) sendNetUnlink(slot);
  bool ok = sendNetShortCall(slot, tg, !xlxModule);
  if (ok) {
    if (isLinkableTg(tg)) dmrLinkedTg[slot] = tg;
    addLogMessage("[DMR] Linked TG " + String(tg) + " on TS2 from the hotspot");
  }
#if BOARD_HAS_TFT
  String line = "TG " + String(tg);
  const char *tgName = dmrFavoriteName(tg);
  if (!*tgName) tgName = tgDirName(tg);           // BrandMeister list (when it was loaded)
  tftNotify(TFT_N("TALKGROUP"), ok ? line.c_str() : TFT_N("Not connected"), ok ? tgName : "", 2500);
#endif
}

static void startRfToNet(uint8_t slot) {
  // Private call mode: everything except the unlink (4000) and the parrot (9990) is redirected
  uint32_t priv = dmrPrivateTarget;
  rfNetPrivate = priv != 0 && rfCallDst[slot] != 4000 && rfCallDst[slot] != 9990;
  if (rfNetPrivate) {
    rfNetPrivDst = priv;
    dmrBuildEmbeddedLc(rfCallSrc[slot], priv, false, rfNetPrivEmb);
    rfNetPrivFrag = 0;
    dmrPrivateTargetMs = millis();
    addLogMessage("[DMR] Private call mode: " + String(rfCallGroup[slot] ? "TG " : "ID ") + String(rfCallDst[slot]) +
                  " from the radio sent as a private call to " +
                  (dmrPrivateTargetCall[0] ? String(dmrPrivateTargetCall) + " " : String("")) + "ID " + String(priv));
  }
  // One talkgroup at a time: the radio opens a new group, the hotspot first drops the old ones
  // (One TG at a time is done when this call ends: see endRfToNet)
  if (dmrXlxActive() && !rfNetPrivate) {
    // XLX: a private call to 4001-4026 links a module (only when none is linked), 4000 unlinks; group
    // calls go to the linked module whatever their talkgroup
    uint32_t d = rfCallDst[slot];
    if (!rfCallGroup[slot] && d == XLX_UNLINK_TG) dmrXlxLinkedModule = 0;
    else if (!rfCallGroup[slot] && xlxTgModule(d) && !dmrXlxLinkedModule) {
      dmrXlxLinkedModule = xlxTgModule(d);
      dmrXlx.module = xlxTgModule(d);             // also after a new login, until the next restart
    }
  } else if (rfNetPrivate) {
    // a private call: no talkgroup is linked or dropped on the network
  } else if (rfCallGroup[slot]) {
    uint32_t tg = rfCallDst[slot];
    if (isLinkableTg(tg)) {
      if (dmrSingleTg && !dmrServerEspNow && !dmrLocal() && dmrLinkedTg[slot] && dmrLinkedTg[slot] != tg) rfRelinkTg[slot] = tg;
      dmrLinkedTg[slot] = tg;
    } else if (tg == 4000) dmrLinkedTg[slot] = 0;
  } else if (rfCallDst[slot] == 4000) {
    dmrLinkedTg[slot] = 0;                       // the user unlinked from the radio
  }
  rfNetActive = true;
  rfNetData = false;
  rfNetSlot = slot;
  rfNetStream = esp_random();
  rfNetSeq = 0;
  rfNetVoiceN = 0;
  rfNetFrames = 0;
  rfLastBer = -1.0f;
  uint32_t netDst = rfNetPrivate ? rfNetPrivDst : rfCallDst[slot];
  bool netGroup = !rfNetPrivate && rfCallGroup[slot];
  addLogMessage("[DMR] RF→Net: " + String(rfCallSrc[slot]) + "→" + (netGroup ? "TG" : "") +
                String(netDst) + " slot=" + String(slot) + (dmrServerEspNow ? " (via ESP-NOW relay)" : ""));
  publishMqtt(mqttDmrTaskTopic.c_str(),
              ("{\"event\":\"rf2net\",\"src\":" + String(rfCallSrc[slot]) +
               ",\"dst\":" + String(netDst) + ",\"slot\":" + String(slot) +
               ",\"group\":" + (netGroup ? "true" : "false") +
               (rfNetPrivate ? ",\"private_mode\":true" : "") + "}").c_str());
}

static void endRfToNet(const char *reason) {
  rfTotStop(rfTot);
  if (!rfNetActive) return;
  rfNetActive = false;
  rfNetData = false;
  // One talkgroup at a time: the radio just opened another TG. The call went through as it was; now
  // drop everything (4000) and link the new TG again, so only that one stays.
  uint32_t relink = rfRelinkTg[rfNetSlot];
  if (relink) {
    rfRelinkTg[rfNetSlot] = 0;
    sendNetUnlink(rfNetSlot);
    if (sendNetShortCall(rfNetSlot, relink, true)) dmrLinkedTg[rfNetSlot] = relink;
    addLogMessage("[DMR] One TG at a time: TG " + String(relink) + " stays, the others were dropped");
  }
  addLogMessage("[DMR] RF→Net ended: " + String(rfCallSrc[rfNetSlot]) + "→" +
                String(rfNetPrivate ? rfNetPrivDst : rfCallDst[rfNetSlot]) +
                " (" + String(rfNetFrames) + " frames" + (reason ? String(", ") + reason : String("")) + ")");
  publishMqtt(mqttDmrTaskTopic.c_str(),
              ("{\"event\":\"rf_ended\",\"src\":" + String(rfCallSrc[rfNetSlot]) +
               ",\"dst\":" + String(rfCallDst[rfNetSlot]) + ",\"frames\":" + String(rfNetFrames) +
               ",\"reason\":\"" + (reason ? reason : "terminator") + "\"" +
               (rfLastBer >= 0 ? ",\"ber\":" + String(rfLastBer, 1) : String("")) + "}").c_str());
}

// "Only my DMR ID" (self only), as MMDVMHost SelfOnly / DMRAccessControl::validateSrcId: only the own
// ID (7 digits, or the 9-digit ID with the ESSID the hotspot logs in with) goes from RF to the network,
// other radios stay local. Off by default. Port of upstream b2caa77 (PD2EMC).
bool dmrSelfOnly = false;
static bool rfSrcAllowed(uint32_t src) {
  return !dmrSelfOnly || src == userDmrId || src == getDmrIdToSend();
}

static bool rfNetCanSend() {
  if (dmrLocal()) return true;                        // DMR > YSF: the bridge takes it
#if ESPNOW_SENDER
  if (dmrServerEspNow) return espnowUplinkReady();    // relay node: via the sender
#else
  if (dmrServerEspNow) return false;
#endif
  return dmrLoggedIn && dmrState == DMR_STATE::CONNECTED;
}

// A call from the user's radio is on the air (decoded header, not yet ended): network audio waits.
static bool rfCallBusy() {
  return rfCallSrc[1] != 0 || rfCallSrc[2] != 0;
}

// ===== Data calls (SMS, GPS → APRS): CSBK preambles, data header, rate 1/2, 3/4 and 1 blocks =====
// As MMDVMHost DMRSlot: a CSBK (not BS activation) or a data header with a good CRC starts the data
// call, each of them with a new stream ID; the header says how many blocks follow, and the call ends
// with the last one (or when the modem stops delivering frames). DMRD frame type 2 + the data type.
static bool    rfDataOn = false;       // a data call from the radio is on the air
static uint8_t rfDataLeft = 0;         // blocks still to come after its data header

static void showDataCall(uint32_t src, uint32_t dst, bool group, const char *how) {
  char line[40];
  snprintf(line, sizeof(line), "%lu > %s%lu", (unsigned long)src, group ? "TG " : "", (unsigned long)dst);
  addLogMessage(String("[DMR] SMS/data: ") + line + " (" + how + ")");
#if BOARD_HAS_TFT
  tftNotify(TFT_N("SMS / data"), line, how, 3000);
#endif
}

static void endRfData(uint8_t slot) {
  rfDataOn = false;
  rfDataLeft = 0;
  if (rfNetData) endRfToNet("data");
  rfCallSrc[slot] = 0;
}

static void handleRfData(uint8_t slot, uint8_t dt, const uint8_t *burst) {
  if (!dmrIsDataBlock(dt)) {                             // CSBK or data header
    DmrDataInfo d;
    if (!dmrDecodeDataInfo(burst, dt, d)) return;        // CRC bad: dropped, like MMDVMHost
    if (dt == DMR_DT_CSBK && d.kind == DMR_CSBKO_BSDWNACT) return;
    if (rfCallSrc[slot] && !rfDataOn) return;            // a voice call runs on this slot
    if (dt == DMR_DT_DATA_HEADER && rfDataLeft) return;  // header repeated inside the data call
    bool fresh = !rfDataOn || d.src != rfCallSrc[slot] || d.dst != rfCallDst[slot];
    if (rfNetActive && (fresh || slot != rfNetSlot) && rfNetData) endRfToNet("new data call");
    rfDataOn = true;
    rfCallSrc[slot] = d.src;
    rfCallDst[slot] = d.dst;
    rfCallGroup[slot] = d.group;
    bool allowed = rfSrcAllowed(d.src);
    if (!rfNetActive && !dmrCalibActive && rfNetCanSend() && allowed) {
      rfNetActive = rfNetData = true;
      rfNetSlot = slot;
      rfNetSeq = 0;
      rfNetFrames = 0;
      rfNetPrivate = false;                              // SMS / GPS keep their own destination
    }
    bool sending = rfNetActive && rfNetData && slot == rfNetSlot;
    if (fresh) {
      dmrNetStats.dataRfCalls++;
      if (getCachedDmrUserInfo(d.src).isEmpty() && dmrLookupQueue != nullptr) xQueueSend(dmrLookupQueue, &d.src, 0);
      showRfCall(slot);
      showDataCall(d.src, d.dst, d.group, sending ? TFT_N("to the DMR network")
                                         : allowed ? TFT_N("Not sent to the network") : TFT_N("Rejected (self only)"));
    }
    if (sending) rfNetStream = esp_random();             // MMDVMHost: a new stream per CSBK / data header
    if (dt == DMR_DT_DATA_HEADER) {
      rfDataLeft = d.blocks;
      addLogMessage("[DMR] RF data header TS" + String(slot) + ": " + String(d.src) + " -> " + (d.group ? "TG " : "ID ") +
                    String(d.dst) + ", " + String(d.blocks) + " blocks (DPF " + String(d.kind) + ")");
    }
    if (sending) { sendRfToNet(0x20 | dt, burst); dmrNetStats.dataRfFrames++; }
    if (dt == DMR_DT_DATA_HEADER && !d.blocks) endRfData(slot);
    return;
  }
  if (!rfDataOn || !rfDataLeft || slot != rfNetSlot) return;   // a block without its header
  rfDataLeft--;
  if (rfNetActive && rfNetData) { sendRfToNet(0x20 | dt, burst); dmrNetStats.dataRfFrames++; }
  if (!rfDataLeft) endRfData(slot);
}

static void handleRfFrame(uint8_t slot, const uint8_t *payload, uint8_t length) {
  if (length < 34) return;
  uint8_t ctrl = payload[0];
  const uint8_t *burst = payload + 1;
  if (ctrl & 0x40) {                                   // data sync
    uint8_t dataType = ctrl & 0x0F;
    if (dataType == DMR_DT_CSBK || dataType == DMR_DT_DATA_HEADER || dmrIsDataBlock(dataType)) {
      handleRfData(slot, dataType, burst);
    } else if (dataType == DMR_DT_VOICE_LC_HEADER || dataType == DMR_DT_TERMINATOR_WITH_LC) {
      DmrFullLc lc;
      bool ok = dmrDecodeFullLc(burst, dataType, lc);
      bool header = (dataType == DMR_DT_VOICE_LC_HEADER);
      if (header) voiceTapDmr(slot, false, true, burst);   // web player (/player): encrypted or not
      // quality: a new call starts a new measurement
      if (ok && header && (rfCallSrc[slot] == 0 || lc.src != rfCallSrc[slot] || lc.dst != rfCallDst[slot])) {
        if (rfCallSrc[slot] != 0) rfQualityReport();
        uint32_t badBefore = (rfCallSrc[slot] == 0) ? rfQBadHdr : 0;   // garbled first header(s) of this call
        rfQualityReset();
        rfQBadHdr = badBefore;
        rfQSrc = lc.src;
      }
      if (!ok) rfQBadHdr++;
      String status;
      if (!ok)               status = " (RS FAILED, syn " + String(lc.rawSyndromes) + ")";
      else if (lc.fecUsed)   status = " (RS ok after FEC, " + String(lc.fecFixed) + " bit(s) fixed)";
      else                   status = lc.rsReversed ? " (RS ok, reversed)" : " (RS ok)";
      addLogMessage(String("[DMR] RF ") + (header ? "start" : "end") + " TS" + String(slot) + ": " +
                    String(lc.src) + " -> " + (lc.groupCall ? "TG " : "ID ") + String(lc.dst) + status);
      if (ok && header) {
        bool newCall = (lc.src != rfCallSrc[slot] || lc.dst != rfCallDst[slot]) || rfDataOn;
        if (rfNetActive && (newCall || slot != rfNetSlot)) endRfToNet("new call");
        rfDataOn = false;
        rfDataLeft = 0;
        rfCallSrc[slot] = lc.src;
        rfCallDst[slot] = lc.dst;
        rfCallGroup[slot] = lc.groupCall;
        if (newCall && getCachedDmrUserInfo(lc.src).isEmpty() && dmrLookupQueue != nullptr)
          xQueueSend(dmrLookupQueue, &lc.src, 0);    // async lookup, like the network path
        // Remote command from the user's own radio (option, off by default): run it, never send it
        // to the network. Once per call (the header repeats). Calibrate screen open: nothing goes out.
        uint32_t cmd = rfCmdFor(rfCmdEnabled, lc.src, userDmrId, lc.dst, lc.groupCall);
        if (cmd != RFCMD_NONE) {
          if (newCall) {
            addLogMessage("[DMR] RF remote command " + String(cmd) + " (" + rfCmdName(cmd) + "), not sent to the network");
            if (!rfCmdPost(cmd)) addLogMessage("[DMR] RF remote command dropped (busy)");
          }
        } else if (dmrCalibActive && newCall) {
          addLogMessage("[DMR] Calibrating: RF call not sent to the network");
        }
        showRfCall(slot);
        bool allowed = rfSrcAllowed(lc.src);
        if (newCall && cmd == RFCMD_NONE && !allowed)
          addLogMessage("[DMR] RF user " + String(lc.src) + " rejected (self only), not sent to the network");
        if (cmd == RFCMD_NONE && !dmrCalibActive && !rfNetActive && rfNetCanSend() && allowed) startRfToNet(slot);
      }
      // Forward headers and the terminator of a running stream (a later header copy may have bit
      // errors: the network side checks it again; the data type itself is protected by the slot type)
      if (!header && rfCallSrc[slot] != 0) rfQualityReport();   // before rf_ended (carries the BER)
      if (rfNetActive && slot == rfNetSlot && !rfNetData) {
        sendRfToNet(0x20 | dataType, burst);
        if (!header) endRfToNet(nullptr);
      }
      if (!header) rfCallSrc[slot] = 0;              // terminator: call ends (display linger 2 s)
    }
  } else {                                            // voice frame
    if (rfCallSrc[slot] != 0) {
      showRfCall(slot);                               // keep the call on screen
    } else if (!(ctrl & 0x20)) {
      // Late entry: the header was missed (e.g. hotspot was transmitting). Voice frames B-E carry
      // the caller and destination as embedded LC: show the call. Not sent to the network: a
      // stream only starts on a checked voice LC header.
      uint32_t src, dst;
      bool group;
      if (rfEmbeddedLc(slot, burst, src, dst, group)) {
        rfCallSrc[slot] = src;
        rfCallDst[slot] = dst;
        rfCallGroup[slot] = group;
        rfQualityReset();
        rfQSrc = src;
        addLogMessage("[DMR] RF late entry TS" + String(slot) + ": " + String(src) + " -> " +
                      (group ? "TG " : "ID ") + String(dst) + " (embedded LC, not sent to network)");
        if (getCachedDmrUserInfo(src).isEmpty() && dmrLookupQueue != nullptr)
          xQueueSend(dmrLookupQueue, &src, 0);
        showRfCall(slot);
      }
    }
    uint8_t ambeErrs = dmrVoiceBurstErrors(burst);       // BER, as MMDVMHost (also DMRD byte 53)
    rfQBits += 141; rfQErrs += ambeErrs;
    voiceTapDmr(slot, true, false, burst);                 // web player (/player)
    if (rfNetActive && slot == rfNetSlot && !rfNetData) {
      uint8_t flags;
      if (ctrl & 0x20) { rfNetVoiceN = 0; flags = 0x10; }                 // voice sync = frame A
      else             { rfNetVoiceN = (rfNetVoiceN + 1) % 6; flags = rfNetVoiceN; }   // B-F
      sendRfToNet(flags, burst, ambeErrs);
    }
  }
}
static uint32_t netRxSrcId = 0;          // Current network RX source ID
static uint32_t netRxDstId = 0;          // Current network RX dest ID
static uint8_t netRxSlot = 0;            // Current slot being received

// Separate network-layer RX tracking (independent of modem TX state).
// isNewTx uses this so that POCSAG holding the modem doesn't re-trigger
// the Net→RF log/MQTT for every packet of an ongoing transmission.
static bool netRxActive = false;
static unsigned long netRxLastPktTime = 0;
// Network call BER, as MMDVMHost DMRSlot (m_netErrs / m_netBits): AMBE bit errors of every voice burst
// that arrived (141 bits each); filled-in bursts for lost packets are not counted. Upstream 634eee5.
static uint32_t netQErrs = 0, netQBits = 0;
// Packet loss, as MMDVMHost (m_netLost / m_netFrames): voice bursts missing in the A-F sequence, against
// all voice bursts of the call (arrived + missing). Upstream cf1de10.
static uint32_t netQLost = 0, netQFrames = 0;
static void netQualityShow(uint32_t src) {
  if (!netQBits) return;
  setDmrLastCallBer(String(src), 100.0f * netQErrs / netQBits);
  setDmrLastCallLoss(String(src), 100.0f * netQLost / netQFrames);
}
static const unsigned long NET_RX_IDLE_MS = 3000; // 3s gap = new transmission
static String netRxCallsign = "";

static SemaphoreHandle_t dmrTextMutex()
{
  static SemaphoreHandle_t m = xSemaphoreCreateMutex();
  return m;
}
String dmrText(const String &s)
{
  String out;
  if (xSemaphoreTake(dmrTextMutex(), pdMS_TO_TICKS(100)) == pdTRUE) {
    out = s;
    xSemaphoreGive(dmrTextMutex());
  }
  return out;
}
void dmrSetText(String &dst, const String &value)
{
  String v = value;                        // build it outside the lock (no allocation while held)
  if (xSemaphoreTake(dmrTextMutex(), pdMS_TO_TICKS(100)) == pdTRUE) {
    dst = v;
    xSemaphoreGive(dmrTextMutex());
  }
}
String dmrServerInUse()
{
  String s = dmrText(dmrNetStats.server);
  return s.length() ? s : dmrServer;
}

// DMR TX frame buffer for pacing (circular buffer)
#define DMR_TX_BUFFER_SIZE 64
typedef struct {
  uint8_t data[34];
  uint8_t cmd;
  bool valid;
} DmrTxFrame;
static DmrTxFrame dmrTxBuffer[DMR_TX_BUFFER_SIZE];
static volatile int dmrTxHead = 0;
static volatile int dmrTxTail = 0;


// ===== DMR test transmission (web button) =====
// ~2 s on TS2 from the user's own DMR ID to TG 9 (local, never reaches BrandMeister): 3 voice LC
// headers, 6 silent voice superframes with the embedded LC, 2 terminators. Built by dmr_encode.cpp.
// Only when nothing else uses the modem; network audio is held back while it runs.
volatile bool dmrTestTxRequested = false;
volatile unsigned long dmrLastNetTxMs = 0;
volatile unsigned long dmrLastNetRxMs = 0;
static const uint32_t DMR_TEST_TG = 9;
static const uint8_t  DMR_TEST_SLOT = 2;

static bool enqueueTxFrame(uint8_t cmd, uint8_t ctrl, const uint8_t *burst33) {
  int nextHead = (dmrTxHead + 1) % DMR_TX_BUFFER_SIZE;
  if (nextHead == dmrTxTail) { dmrNetStats.netQueueDrops++; return false; }   // full
  DmrTxFrame &f = dmrTxBuffer[dmrTxHead];
  f.data[0] = ctrl;
  memcpy(&f.data[1], burst33, 33);
  f.cmd   = cmd;
  f.valid = true;
  dmrTxHead = nextHead;
  return true;
}

static void startDmrTestTx() {
  String cs = userCallsign;
  cs.trim();
  cs.toUpperCase();
  if (cs.length() < 3 || cs == "N0CALL" || cs == "NOCALL") {
    addLogMessage("[DMR] Test transmission refused: no callsign set");
    return;
  }
  if (userDmrId == 0 || userDmrId > 16776415) {
    addLogMessage("[DMR] Test transmission refused: no valid DMR ID set");
    return;
  }
  if (!mmdvmReady || dmrTxActive || netRxActive || dmrRfRxActive || rfCallBusy() ||
      pocsagTxInProgress || dmrTxHead != dmrTxTail) {
    addLogMessage("[DMR] Test transmission refused: modem busy (call or POCSAG active), try again");
    return;
  }
  uint8_t cmd = (DMR_TEST_SLOT == 1) ? CMD_DMR_DATA1 : CMD_DMR_DATA2;
  uint8_t lc[12], burst[33];
  bool emb[128];
  dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, userDmrId, DMR_TEST_TG, true, lc);
  dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, dmrColorCode, lc, burst);
  for (int i = 0; i < 3; i++) enqueueTxFrame(cmd, 0x40 | DMR_DT_VOICE_LC_HEADER, burst);
  dmrBuildEmbeddedLc(userDmrId, DMR_TEST_TG, true, emb);
  for (int sf = 0; sf < 6; sf++) {
    for (uint8_t n = 0; n < 6; n++) {
      dmrBuildVoiceBurst(n, dmrColorCode, emb, burst);
      enqueueTxFrame(cmd, n == 0 ? 0x20 : n, burst);   // control: voice sync / voice frame number
    }
  }
  dmrBuildFullLc(DMR_DT_TERMINATOR_WITH_LC, userDmrId, DMR_TEST_TG, true, lc);
  dmrBuildDataBurst(DMR_DT_TERMINATOR_WITH_LC, dmrColorCode, lc, burst);
  for (int i = 0; i < 2; i++) enqueueTxFrame(cmd, 0x40 | DMR_DT_TERMINATOR_WITH_LC, burst);
  dmrTestTxActive = true;
  addLogMessage("[DMR] Test transmission: " + String(userDmrId) + "→TG" + String(DMR_TEST_TG) +
                " slot=" + String(DMR_TEST_SLOT) + " CC" + String(dmrColorCode) + " (2 s, silence)");
}

// ===== Helper: get the DMR ID to send (with ESSID if set) =====
static uint32_t getDmrIdToSend()
{
  uint32_t id = userDmrId;
  // XLX looks the login ID up in the DMR ID database and ignores IDs it does not know (xlxd
  // CCallsign::IsValid): a hotspot ID with the ESSID suffix would never get an answer. Also for a
  // reflector entered as a custom server (port 62030).
  if (userDmrSsid > 0 && !dmrXlxActive() && !(dmrPort == XLX_PORT && !dmrServerEspNow))
  {
    id = userDmrId * 100 + userDmrSsid;
  }
  return id;
}

// ===== Task Init =====
void initDmrTask()
{
  BaseType_t result = xTaskCreatePinnedToCore(
      dmrTask,
      "DMR Task",
      MMDVM_DMR_STACK,
      NULL,
      MMDVM_DMR_PRIORITY,
      &dmrTaskHandle,
      1 // Run on core 1
  );
  if (result != pdPASS)
    log_e("[DMR] Task creation FAILED! Free heap: %u", ESP.getFreeHeap());
}

// ===== DMR Network: Send login packet (RPTL) =====
void connectToDMRNetwork()
{
  if (!dmrAuthRefused()) dmrSetText(dmrLoginStatus, "Connecting...");   // keep "wrong password" up
  dmrLoggedIn = false;
  dmrState = DMR_STATE::WAITING_LOGIN;
  lastLoginAttempt = millis();

  uint32_t idToSend = getDmrIdToSend();

  dmrXlxLinkedModule = 0;                           // a new session: nothing linked on an XLX reflector
  xlxLinkDueMs = 0;
  if (dmrXlxActive()) {
    // XLX: the address from the list (reflectors move), else the one kept from the last time
    xlxDirRequest();
    const XlxReflector *r = xlxDirFind(dmrXlx.num);
    if (r && strcmp(r->host, dmrXlx.host)) {
      strlcpy(dmrXlx.host, r->host, sizeof(dmrXlx.host));
      dmrXlxSave();
    }
    if (!dmrXlx.host[0]) {
      addLogMessage("[DMR] XLX" + String(dmrXlx.num) + ": address not known yet, waiting for the XLX list");
      dmrSetText(dmrLoginStatus, "Waiting for the XLX list");
      dmrMasterIpOk = false;                        // nothing from the previous master meanwhile
      return;                                       // stays WAITING_LOGIN: the login timeout retries
    }
    dmrActiveServer = dmrXlx.host;
    dmrConnPort = XLX_PORT;
  } else {
    // Fallback master: after a full round of failed logins on one server, try the other one
    // a master from before a settings change (or empty): start on the main master
    if (dmrActiveServer.length() == 0 || (dmrActiveServer != dmrServer && dmrActiveServer != dmrServer2))
      dmrActiveServer = dmrServer;
    dmrConnPort = dmrPort;
  }
  dmrNetStats.loginAttempts++;
  addLogMessage("[DMR] Connecting to " + dmrNetworkName(dmrActiveServer) + " (" + dmrActiveServer + ":" + String(dmrConnPort) + ")");
  dmrSetText(dmrNetStats.server, dmrActiveServer);
  if (!dmrResolveMaster(dmrActiveServer)) return;   // stays WAITING_LOGIN: the login timeout retries
  dmrSessionId = idToSend;                          // for a clean RPTCL later (profiles)
  dmrSessionPort = dmrConnPort;
  addLogMessage("[DMR] Callsign: " + userCallsign + " ID: " + String(idToSend));
  publishMqtt(mqttDmrTaskTopic.c_str(),
              "{\"event\":\"connecting\",\"server\":\"" + jsonStr(dmrServer) +
              "\",\"port\":" + String(dmrConnPort) +
              ",\"callsign\":\"" + jsonStr(userCallsign) +
              "\",\"id\":" + String(idToSend) + "}");

  // RPTL packet: "RPTL" (4 bytes) + DMR_ID (4 bytes big-endian)
  uint8_t loginPacket[8];
  memcpy(loginPacket, "RPTL", 4);
  loginPacket[4] = (idToSend >> 24) & 0xFF;
  loginPacket[5] = (idToSend >> 16) & 0xFF;
  loginPacket[6] = (idToSend >> 8) & 0xFF;
  loginPacket[7] = idToSend & 0xFF;

  dmrSendToMaster(loginPacket, 8);

  addLogMessage("[DMR] Login packet sent (RPTL)");
}

// ===== DMR Network: Send auth packet (RPTK) with SHA256(salt + password) =====
void sendDMRAuth(const uint8_t *salt)
{
  uint32_t idToSend = getDmrIdToSend();

  // Calculate SHA256(salt + password). XLX does not check it: the usual "passw0rd".
  const String pass = dmrXlxActive() ? String(XLX_PASSWORD) : dmrPassword;
  size_t passLen = pass.length();
  size_t inputLen = 4 + passLen;
  uint8_t *input = new uint8_t[inputLen];

  memcpy(input, salt, 4);
  memcpy(input + 4, pass.c_str(), passLen);

  uint8_t hash[32];
  mbedtls_md_context_t ctx;
  mbedtls_md_init(&ctx);
  mbedtls_md_setup(&ctx, mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), 0);
  mbedtls_md_starts(&ctx);
  mbedtls_md_update(&ctx, input, inputLen);
  mbedtls_md_finish(&ctx, hash);
  mbedtls_md_free(&ctx);

  delete[] input;

  // RPTK packet: "RPTK" (4) + ID (4 big-endian) + SHA256 hash (32) = 40 bytes
  uint8_t authPacket[40];
  memcpy(authPacket, "RPTK", 4);
  authPacket[4] = (idToSend >> 24) & 0xFF;
  authPacket[5] = (idToSend >> 16) & 0xFF;
  authPacket[6] = (idToSend >> 8) & 0xFF;
  authPacket[7] = idToSend & 0xFF;
  memcpy(authPacket + 8, hash, 32);

  dmrSendToMaster(authPacket, 40);

  addLogMessage("[DMR] Auth packet sent (RPTK, 40 bytes)");
}

// ===== DMR Network: Send config packet (RPTC) =====
void sendDMRConfig()
{
  uint32_t idToSend = getDmrIdToSend();

  // Build config string (294 bytes) per the Homebrew repeater protocol (RPTC) layout:
  // %-8.8s%09u%09u%02u%02u%8.8s%9.9s%03d%-20.20s%-19.19s%c%-124.124s%-40.40s%-40.40s
  char configString[400];
  memset(configString, 0, sizeof(configString));

  char latitude[20];
  char longitude[20];
  snprintf(latitude, sizeof(latitude), "%08f", atof(hotspotLatitude.c_str()));
  snprintf(longitude, sizeof(longitude), "%09f", atof(hotspotLongitude.c_str()));

  unsigned int power = dmrRfPower;
  if (power > 99) power = 99;
  int height = hotspotHeight;
  if (height > 999) height = 999;

  snprintf(configString, sizeof(configString),
           "%-8.8s%09u%09u%02u%02u%8.8s%9.9s%03d%-20.20s%-19.19s%c%-124.124s%-40.40s%-40.40s",
           userCallsign.c_str(),       // Callsign (8 chars)
           dmrRxFreq,                  // RX Frequency (9 digits)
           dmrTxFreq,                  // TX Frequency (9 digits)
           power,                      // Power (2 digits)
           (unsigned int)dmrColorCode, // Color Code (2 digits)
           latitude,                   // Latitude (8 chars)
           longitude,                  // Longitude (9 chars)
           height,                     // Height (3 digits)
           hotspotLocation.c_str(),    // Location (20 chars)
           hotspotDescription.c_str(), // Description (19 chars)
           '4',                        // Slots ('4' = simplex)
           hotspotUrl.c_str(),         // URL (124 chars)
           firmwareVersion.c_str(),    // Version (40 chars)
           "MMDVM_ESP32_Hotspot_CE");  // Software (40 chars). BrandMeister strips "MMDVM_" and shows
                                       // "ESP32_Hotspot_CE (MMDVM)" as Hardware: the Community Edition
                                       // apart in the device list (upstream c180a46 sends ESP32_Hotspot).
                                       // Any name is accepted (MMDVM_MARNESPOT is listed); the Version
                                       // field must start with a date: "dev_..." gets a NAK at CONFIG

  // RPTC packet: "RPTC" (4) + ID (4 big-endian) + config (294) = 302 bytes
  uint8_t configPacket[302];
  memset(configPacket, 0, sizeof(configPacket));

  memcpy(configPacket, "RPTC", 4);
  configPacket[4] = (idToSend >> 24) & 0xFF;
  configPacket[5] = (idToSend >> 16) & 0xFF;
  configPacket[6] = (idToSend >> 8) & 0xFF;
  configPacket[7] = idToSend & 0xFF;
  memcpy(configPacket + 8, configString, 294);

  dmrSendToMaster(configPacket, 302);

  addLogMessage("[DMR] Config packet sent (RPTC, 302 bytes)");
}

// ===== DMR Network: Send options (RPTO) =====
// "RPTO" + repeater ID (4, big endian) + options text, as MMDVMHost DMRNetwork::writeOptions().
// FreeDMR, ADN and DMR+ read static talkgroups and other settings from it; BrandMeister and TGIF
// do not need it (leave the options empty for them).
void sendDMROptions()
{
  uint8_t pkt[8 + 255];
  size_t n = dmrOptions.length();
  if (n > 255) n = 255;            // FreeDMR silently ignores longer options
  memcpy(pkt, "RPTO", 4);
  putId(pkt + 4, getDmrIdToSend());
  memcpy(pkt + 8, dmrOptions.c_str(), n);
  dmrSendToMaster(pkt, 8 + n);
  addLogMessage("[DMR] Options sent (RPTO): " + dmrOptions);
}

// ===== DMR Network: Send keepalive (RPTPING) =====
void sendDMRKeepalive()
{
  uint32_t idToSend = getDmrIdToSend();

  // RPTPING packet: "RPTPING" (7) + ID (4 big-endian) = 11 bytes
  uint8_t keepalive[11];
  memcpy(keepalive, "RPTPING", 7);
  dmrPingSentMs = millis();
  dmrNetStats.pings++;
  jitterOnPingSent();                      // network jitter test (system_extras)
  keepalive[7] = (idToSend >> 24) & 0xFF;
  keepalive[8] = (idToSend >> 16) & 0xFF;
  keepalive[9] = (idToSend >> 8) & 0xFF;
  keepalive[10] = idToSend & 0xFF;

  dmrSendToMaster(keepalive, 11);
}

// ===== XLX: reflector audio (TG 9) goes to the radio as TG 6 =====
// The full LC of the header and terminator and the embedded LC of voice B-E are built again for TG 6 with the
// hotspot's colour code (the reflector uses colour code 1); the sync and the voice stay as they came.
static void xlxRewriteBurst(uint8_t flags, uint32_t src, const uint8_t *in, uint8_t out[33]) {
  static uint32_t embSrc = 0;
  static uint8_t embCc = 0xFF;
  static bool emb[128];
  memcpy(out, in, 33);
  uint8_t frameType = (flags >> 4) & 0x03, low = flags & 0x0F;
  uint8_t built[33];
  if (frameType == 2 && (low == DMR_DT_VOICE_LC_HEADER || low == DMR_DT_TERMINATOR_WITH_LC)) {
    uint8_t lc[12];
    dmrBuildFullLc(low, src, XLX_RF_TG, true, lc);
    dmrBuildDataBurst(low, dmrColorCode, lc, built);
    for (int b = 0; b < 264; b++)
      if (b < 108 || b >= 156) putBurstBit(out, b, (built[b >> 3] >> (7 - (b & 7))) & 1);   // info + slot type
  } else if (frameType == 0 && low >= 1 && low <= 5) {
    if (src != embSrc || embCc != dmrColorCode) {
      dmrBuildEmbeddedLc(src, XLX_RF_TG, true, emb);
      embSrc = src;
      embCc = dmrColorCode;
    }
    dmrBuildVoiceBurst(low, dmrColorCode, emb, built);
    for (int b = 108; b < 156; b++) putBurstBit(out, b, (built[b >> 3] >> (7 - (b & 7))) & 1);   // EMB + LC fragment
  }
}

// Data call from the network (SMS to the radio): counted, shown, and its end found from the header's
// block count. Returns true when this frame ends the data call.
static bool    netDataOn = false;
static uint8_t netDataLeft = 0;
static uint32_t netDataSrc = 0, netDataDst = 0;

static bool netDataFrame(uint8_t dt, const uint8_t *burst, uint32_t src, uint32_t dst, bool group) {
  dmrNetStats.dataNetFrames++;
  if (dmrIsDataBlock(dt)) {
    if (!netDataLeft || --netDataLeft) return false;
    netDataOn = false;
    return true;
  }
  DmrDataInfo d;
  bool ok = dmrDecodeDataInfo(burst, dt, d);
  if (!netDataOn || src != netDataSrc || dst != netDataDst) {
    dmrNetStats.dataNetCalls++;
    showDataCall(src, dst, group, TFT_N("From the network"));
  }
  netDataOn = true;
  netDataSrc = src;
  netDataDst = dst;
  if (ok && dt == DMR_DT_DATA_HEADER) {
    netDataLeft = d.blocks;
    if (!d.blocks) { netDataOn = false; return true; }
  }
  return false;
}

// ===== Talker Alias towards the radio (port of upstream 1be5c94, PD2EMC) =====
// A radio without the caller in its contacts only shows the DMR ID. With "dmr_ta_on" and a lookup
// result, the hotspot sends "CALLSIGN Name" as Talker Alias, the way MMDVMHost does
// (DMRSlot::nextNetTalkerAlias): every second superframe carries one piece in frames B-E, the others go
// out as they came, and once the caller's own Talker Alias shows up ours stops for the rest of the call.
// Off by default, as MMDVMHost (TalkerAlias=0).
bool dmrTalkerAlias = false;
static bool netCallerTaSeen = false;

// UTF-8 (database text) -> ISO-8859-1 for the alias; characters outside Latin-1 become '?'.
static String utf8ToLatin1(const String &in) {
  String out;
  for (size_t i = 0; i < in.length(); i++) {
    uint8_t c = (uint8_t)in[i];
    if (c < 0x80) out += (char)c;
    else if ((c & 0xE0) == 0xC0 && i + 1 < in.length()) {
      uint16_t u = (uint16_t)(((c & 0x1F) << 6) | ((uint8_t)in[i + 1] & 0x3F));
      out += u < 0x100 ? (char)u : '?';
      i++;
    } else {
      out += '?';
      while (i + 1 < in.length() && ((uint8_t)in[i + 1] & 0xC0) == 0x80) i++;
    }
  }
  return out;
}

static void talkerAliasRewrite(uint8_t flags, bool isNewTx, const String &callsign, const String &name,
                               uint8_t burst[33]) {
  static uint8_t pieces = 0, next = 0;
  static bool turn = true, aliasNow = false;
  static uint8_t taLc[4][9];
  static bool emb[128];
  if (isNewTx) { pieces = 0; next = 0; turn = true; aliasNow = false; }
  uint8_t frameType = (flags >> 4) & 0x03, low = flags & 0x0F;
  if (frameType == 1) {                        // voice sync = frame A: a new superframe starts
    aliasNow = false;
    if (!dmrTalkerAlias || netCallerTaSeen) return;
    if (!pieces && callsign.length()) {        // the lookup result can come a little after the start
      String text = callsign;
      if (name.length()) text += " " + name;
      String latin1 = utf8ToLatin1(text);
      latin1.trim();
      if (latin1.length() > 27) latin1 = latin1.substring(0, 27);
      pieces = (uint8_t)dmrBuildTalkerAlias(latin1.c_str(), taLc);
      if (pieces && mmdvmDebug) addLogMessage("[DMR-TA] Sending Talker Alias: " + latin1);
    }
    if (!pieces) return;
    turn = !turn;
    if (!turn) return;                         // this superframe goes out as it came
    dmrBuildEmbeddedLcRaw(taLc[next], emb);
    next = (uint8_t)((next + 1) % pieces);
    aliasNow = true;
    return;
  }
  if (!aliasNow || frameType != 0 || low < 1 || low > 4) return;
  uint8_t built[33];
  dmrBuildVoiceBurst(low, dmrColorCode, emb, built);
  for (int b = 108; b < 156; b++) putBurstBit(burst, b, (built[b >> 3] >> (7 - (b & 7))) & 1);
}

// ===== Net->RF jitter handling, as MMDVMHost DMRSlot ([DMR Network] Jitter=360) =====
// Port of upstream c0ac58b (PD2EMC). MMDVM_HS switches its transmitter off the moment its TX buffer
// runs empty; it does NOT send idle frames. Network packets come at the rate they are spoken, so one
// late Wi-Fi/network packet empties the modem and the carrier drops: the radio loses the call and only
// picks it up again at the next sync (audio, gap, audio...). As MMDVMHost:
//   1. a new network voice call starts with 360 ms (6 voice LC headers of the call) in front of it;
//   2. lost packets (voice position jumps) are filled with silent voice bursts, duplicates dropped;
//   3. no packet for 360 ms in the middle of a call: 6 silent bursts, at most 4 times in a row (1.4 s),
//      so a call that ended without terminator does not hang on.
static const uint8_t       NET_JITTER_BURSTS = 6;      // 360 ms
static const unsigned long NET_JITTER_MS = 360;
static bool     netVoiceOn = false;                    // voice bursts of a network call are going out
static uint8_t  netLastN = 0;                          // voice position of the last burst (0 = A .. 5 = F)
static uint32_t netVoiceSrc = 0, netVoiceDst = 0;
static bool     netVoiceGroup = true;
static uint8_t  netVoiceSlot = 2;
static unsigned long netLastFillMs = 0;
static uint8_t  netStallFills = 0;
uint32_t dmrNetFilledBursts = 0;                       // silent bursts put in since boot (lost / late)

static void netEnqueueSilence(uint8_t count) {
  uint8_t cmd = netVoiceSlot == 1 ? CMD_DMR_DATA1 : CMD_DMR_DATA2;
  bool emb[128];
  dmrBuildEmbeddedLc(netVoiceSrc, netVoiceDst, netVoiceGroup, emb);
  uint8_t burst[33];
  for (uint8_t i = 0; i < count; i++) {
    uint8_t n = (uint8_t)((netLastN + 1) % 6);
    dmrBuildVoiceBurst(n, dmrColorCode, emb, burst);
    if (!enqueueTxFrame(cmd, 0x00, burst)) return;
    netLastN = n;
    dmrNetFilledBursts++;
  }
}

static void netJitterPrefill(uint8_t slot, uint32_t src, uint32_t dst, bool group) {
  uint8_t cmd = slot == 1 ? CMD_DMR_DATA1 : CMD_DMR_DATA2;
  uint8_t lc[12], burst[33];
  dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, src, dst, group, lc);
  dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, dmrColorCode, lc, burst);
  dmrSetMsSync(burst, false);
  for (uint8_t i = 0; i < NET_JITTER_BURSTS; i++) enqueueTxFrame(cmd, 0x00, burst);
}

// Called by the DMR task every pass: a network call went quiet without its terminator
static void netStallCheck() {
  if (!netVoiceOn || !netRxActive || netStallFills >= 4 || !mmdvmReady) return;
  if (mmdvmActiveMode != MMDVM_MODE_DMR && !dmrLocal()) return;   // DMR > YSF / NXDN: the radio side is ours too
  unsigned long now = millis();
  unsigned long since = netLastFillMs > netRxLastPktTime ? netLastFillMs : netRxLastPktTime;
  if (now - since < NET_JITTER_MS) return;
  netEnqueueSilence(NET_JITTER_BURSTS);                 // a whole superframe: netLastN stays the same
  netLastFillMs = now;
  netStallFills++;
  if (mmdvmDebug) addLogMessage("[DMR] Net→RF: no packet for " + String(now - netRxLastPktTime) + " ms, filling in");
}

// ===== DMR Network: Process a validated DMRD packet =====
// Called from both the UDP receive path and the ESP-NOW receiver inject path.
// Does NOT forward over ESP-NOW (only the UDP path does that, to avoid loops).
static void processDMRDPacket(const uint8_t* packet, int len)
{
  dmrLastNetRxMs = millis();                   // TFT data arrow (counts also while RF holds it back)
  uint8_t seqNo = packet[4];
  uint32_t srcId = (packet[5] << 16) | (packet[6] << 8) | packet[7];
  uint32_t dstId = (packet[8] << 16) | (packet[9] << 8) | packet[10];
  uint8_t slotBits = packet[15];
  uint8_t slotNo = (slotBits & 0x80) ? 2 : 1;
  bool isGroup = (slotBits & 0x40) == 0;   // Homebrew protocol: bit 6 = call type, 0 = group, 1 = private
  uint8_t xlxBurst[33];
  const uint8_t *burstOut = &packet[20];
  uint8_t ft = (slotBits >> 4) & 0x03, dt = slotBits & 0x0F;
  bool data = ft == 2 && (dt == DMR_DT_CSBK || dt == DMR_DT_DATA_HEADER || dmrIsDataBlock(dt));
  if (dmrXlxActive() && isGroup && slotNo == XLX_SLOT && dstId == XLX_NET_TG) {
    dstId = XLX_RF_TG;                         // XLX: the radio hears the reflector on TG 6
    xlxRewriteBurst(slotBits, srcId, &packet[20], xlxBurst);
    burstOut = xlxBurst;
  }

  // C4FM > DMR: the modem belongs to the cross mode. Only group calls to its talkgroup go there (the
  // cross mode holds them back itself while the C4FM radio talks); nothing else is shown or played.
  // NXDN > DMR the same way, with its own talkgroup.
  bool bridge = netBridgeActive();
  bool local = dmrLocal();                     // DMR > YSF / NXDN: from the reflector, via the bridge
  if (!bridge && !local && mmdvmActiveMode != MMDVM_MODE_DMR) return;   // a mode switch is running
  if (bridge) {
    bool nx = mmdvmActiveMode == MMDVM_MODE_NXDN2DMR;
    if (!isGroup || dstId != (nx ? nxdn2dmrTg : ysf2dmrTg)) {
      if (nx) nxdn2dmrStats.otherTg++;
      else ysf2dmrStats.otherTg++;
      return;
    }
  }

  // RF has priority: while the user's radio is transmitting, a simplex hotspot must not key up.
  // The network call is dropped meanwhile; after the user releases it is picked up as a new call.
  if (dmrTestTxActive) return;                 // test transmission owns the modem (a few seconds)
  if (dmrNetHold && !dmrTxActive) return;      // battery calibration reading the cell at rest (a minute)
  static uint32_t heldSrc = 0;                 // log "held" once per call
  if (!rfCallBusy()) heldSrc = 0;
  if (rfCallBusy() && !bridge) {
    if (srcId != heldSrc) {
      addLogMessage("[DMR] Net→RF held (RF busy): " + String(srcId) + "→" + String(dstId));
      heldSrc = srcId;
    }
    return;
  }

  // One stream at a time, like MMDVMHost: a second stream on the air while the current one is still
  // running (overlapping talkers, a late tail of the previous call) would interleave the frames of
  // both calls in the TX queue and garble the audio. The current stream owns the slot until its
  // terminator or until it has been silent for 500 ms.
  // A data call may change stream ID at each CSBK / data header (MMDVMHost does): same caller, same call.
  {
    static uint32_t streamId = 0;
    static unsigned long streamLastMs = 0;
    static bool streamOpen = false;
    uint32_t sid = ((uint32_t)packet[16] << 24) | ((uint32_t)packet[17] << 16) | ((uint32_t)packet[18] << 8) | packet[19];
    unsigned long t = millis();
    bool sameData = data && netDataOn && srcId == netDataSrc && dstId == netDataDst;
    if (streamOpen && sid != streamId && t - streamLastMs < 500 && !sameData) {
      dmrNetStats.netContention++;
      return;
    }
    streamId = sid;
    streamLastMs = t;
    streamOpen = true;
    // frame type (bits 5-4) 2 = data sync, data type (bits 3-0) 2 = terminator with LC: the call ends here
    if (ft == 2 && dt == 2) streamOpen = false;
    if (!data) netDataOn = false;
    else if (!bridge && netDataFrame(dt, &packet[20], srcId, dstId, isGroup)) streamOpen = false;   // last block
  }
  // Data bursts get this hotspot's colour code in the slot type and MS data sync (MMDVMHost regenerates them)
  uint8_t dataBurst[33];
  if (data && !bridge) {
    memcpy(dataBurst, burstOut, 33);
    dmrSetSlotType(dataBurst, dmrColorCode, dt);
    burstOut = dataBurst;
  }

  // New transmission = different station, OR no network packet for 3s.
  // Using netRxActive/netRxLastPktTime (network layer) instead of dmrTxActive
  // (modem layer) avoids re-triggering the log/MQTT every time POCSAG holds
  // the modem and the 500ms modem-idle timeout fires mid-conversation.
  unsigned long nowPkt = millis();
  bool isNewTx = !netRxActive ||
                 (nowPkt - netRxLastPktTime > NET_RX_IDLE_MS) ||
                 netRxSrcId != srcId ||
                 netRxDstId != dstId;

  // Always update network RX tracking
  netRxActive = true;
  netRxLastPktTime = nowPkt;
  if (isNewTx) {
    netRxSrcId = srcId;
    netRxDstId = dstId;
    netRxSlot  = slotNo;
  }

  // Get user info — cache only (fast). If not cached, queue an async lookup.
  // The lookup task will update the OLED when it completes without blocking
  // the DMR task, which would otherwise delay keepalives and cause disconnects.
  String userInfo = getCachedDmrUserInfo(srcId);
  if (isNewTx) {
    if (!userInfo.isEmpty()) {
      addLogMessage("[DMR-LOOKUP] Found in cache: " + userInfo);
    } else if (dmrLookupQueue != nullptr) {
      // Skip if this ID was already queued recently (avoids duplicate lookups when
      // the same station calls back while the first async lookup is still running)
      static uint32_t lastQueuedId = 0;
      if (srcId != lastQueuedId) {
        xQueueSend(dmrLookupQueue, &srcId, 0);  // non-blocking, drop if queue full
        lastQueuedId = srcId;
      }
    }
  }
  String callsign, name, city, state, country;
  parseDmrUserInfo(userInfo, callsign, name, city, state, country);
  if (local && mmdvmActiveMode == MMDVM_MODE_DMR2NXDN) {   // DMR > NXDN: the NXDN caller (radioid.net)
    char nc[11];
    uint16_t nid = dmr2nxdnNetCaller(nc);
    if (nid) {
      String c, n, ci, co;
      if (nxdnNameLookup(nid, c, n, ci, co)) { callsign = c; name = n; city = ci; state = ""; country = co; }
      else { callsign = nc[0] ? String(nc) : String("NXDN ") + String(nid); name = city = state = country = ""; }
    }
    uint16_t tg = nxdnLinkedTg();
    setModeCallRoute(MMDVM_MODE_DMR2NXDN, tg ? "NXDN TG " + String(tg) : String("NXDN"), true);
  }
  else if (local) {                              // DMR > YSF: the YSF caller, its name from radioid.net
    char yc[11];
    dmr2ysfNetCaller(yc);
    if (yc[0] && strcmp(yc, "?")) {
      callsign = yc;
      name = city = state = country = "";
      ysfNameLookup(yc, name, city, country);
    }
    setModeCallRoute(MMDVM_MODE_DMR2YSF, ysfSettings.reflName[0] ? String(ysfSettings.reflName) : String("YSF"), true);
  }
  else if (bridge) setModeCallRoute(mmdvmActiveMode, "TG " + String(dstId), true);   // DMR → the C4FM / NXDN radio
  else setDmrCallRoute(dstId, slotNo, isGroup, true);   // network → RF (for the displays)
  setDmrTxUserInfo(callsign, String(srcId), name, city, state, country);

  // Talker Alias: extract from embedded LC and show while DB lookup is pending.
  // tryExtractTA() maintains its own state machine across frames; it returns
  // non-empty text only when a new TA block completes (roughly once per 4 frames).
  {
      static String lastTa;
      if (isNewTx) lastTa = "";
      String ta = data ? String() : tryExtractTA(&packet[20], isNewTx);
      if (ta.length() > 0) liveNoteTalkerAlias(srcId, ta);   // Live Caller page
      if (ta.length() > 0 && userInfo.isEmpty() && ta != lastTa) {
          setDmrTxUserInfo(ta, String(srcId), "", "", "", "");
          addLogMessage("[DMR-TA] Talker Alias: " + ta);
          lastTa = ta;
      }
  }

  // Log and publish once per new transmission (after user info is parsed)
  if (isNewTx) {
    addLogMessage("[DMR] Net→RF: " + String(srcId) + "→" +
                  (isGroup ? "TG" : "") + String(dstId) +
                  " slot=" + String(slotNo));
    if (userInfo.length() > 0)
      addLogMessage("[DMR] SRC UserInfo: " + userInfo);

    // Store callsign for the "ended" event
    dmrSetText(netRxCallsign, callsign);

    // Publish full user info as JSON.
    // source=cache means data is complete; source=pending means user_info event follows.
    String json = "{\"event\":\"net2rf\""
                  ",\"src\":" + String(srcId) +
                  ",\"dst\":" + String(dstId) +
                  ",\"slot\":" + String(slotNo) +
                  ",\"group\":" + (isGroup ? "true" : "false") +
                  ",\"source\":\"" + (userInfo.isEmpty() ? "pending" : "cache") + "\"" +
                  ",\"callsign\":\"" + jsonStr(callsign) + "\"" +
                  ",\"name\":\"" + jsonStr(name) + "\"" +
                  ",\"city\":\"" + jsonStr(city) + "\"" +
                  ",\"state\":\"" + jsonStr(state) + "\"" +
                  ",\"country\":\"" + jsonStr(country) + "\"}";
    publishMqtt(mqttDmrTaskTopic.c_str(), json.c_str());
  }

  // Helper: enqueue one frame into the TX circular buffer
  uint8_t txCmd = (slotNo == 1) ? CMD_DMR_DATA1 : CMD_DMR_DATA2;
  auto enqueue = [&](const uint8_t* frameData33) -> bool {
    int nextHead = (dmrTxHead + 1) % DMR_TX_BUFFER_SIZE;
    if (nextHead == dmrTxTail) { dmrNetStats.netQueueDrops++; return false; } // full
    DmrTxFrame &f = dmrTxBuffer[dmrTxHead];
    f.data[0] = 0x00;
    memcpy(&f.data[1], frameData33, 33);
    f.cmd   = txCmd;
    f.valid = true;
    dmrTxHead = nextHead;
    return true;
  };

  if (bridge) {                                  // C4FM / NXDN > DMR: converted in the mode core
    uint8_t ftB = (slotBits >> 4) & 0x03, dtB = slotBits & 0x0F;
    if (ftB == 0 || ftB == 1) voiceTapDmr(slotNo, true, false, burstOut);       // web player (/player)
    else if (dtB == DMR_DT_VOICE_LC_HEADER) voiceTapDmr(slotNo, false, true, burstOut);
    if (mmdvmActiveMode == MMDVM_MODE_NXDN2DMR) nxdn2dmrFromNetwork(packet, callsign.c_str());
    else ysf2dmrFromNetwork(packet, callsign.c_str());
    return;
  }

  if (mmdvmReady)
  {
    // Queue every frame exactly once — LC header, voice, terminator.
    // The modem firmware's DMRTX state machine handles the protocol timing
    // and LC embedding on-air. Extra host-side injections add non-voice
    // frames that the radio hears as data bursts / audio glitches.
    // Network bursts keep whatever sync their source sent, often BS (repeater) sync. A simplex hotspot
    // must send MS sync, as MMDVMHost does (CSync::addDMR*Sync): strict radios (TYT MD380) ignore BS
    // sync on a simplex channel. Port of upstream 5940f1c (PD2EMC, issue #22).
    // Jitter handling (see netJitterPrefill): cushion in front of a new voice call, lost bursts filled in
    if (!data) {
      if (isNewTx) {
        netVoiceOn = false;
        netJitterPrefill(slotNo, srcId, dstId, isGroup);
      }
      netStallFills = 0;
      if (isNewTx) netQErrs = netQBits = netQLost = netQFrames = 0;
      if (ft == 0 || ft == 1) {
        uint8_t n = ft == 1 ? 0 : dt;                        // voice position A..F
        if (n > 5) return;
        if (netVoiceOn) {
          if (n == netLastN) return;                         // duplicate (MMDVMHost drops it too)
          uint8_t missing = (uint8_t)((n - (netLastN + 1) + 12) % 6);
          if (missing) {
            netEnqueueSilence(missing);
            // The web player gets the same silence as the radio: without it a lost packet was a skip (60 ms of
            // speech gone, the next word too early), choppy at a few % loss. Only the voice bits are tapped, so
            // frame A (no embedded LC) will do. Port of upstream d381fbf (PD2EMC).
            static const bool noEmb[128] = {};
            uint8_t sil[33];
            dmrBuildVoiceBurst(0, dmrColorCode, noEmb, sil);
            for (uint8_t i = 0; i < missing; i++) voiceTapDmr(slotNo, true, false, sil);
          }
          netQLost += missing;
          netQFrames += missing;
        }
        netQFrames++;
        netQErrs += dmrVoiceBurstErrors(burstOut);
        netQBits += 141;
        voiceTapDmr(slotNo, true, false, burstOut);           // web player (/player), PD2EMC
        if (n == 0) netQualityShow(srcId);                    // BER + loss columns, once a superframe
        netVoiceOn = true;
        netLastN = n;
        netVoiceSrc = srcId;
        netVoiceDst = dstId;
        netVoiceGroup = isGroup;
        netVoiceSlot = slotNo;
      } else if (ft == 2 && dt == DMR_DT_TERMINATOR_WITH_LC) {
        netVoiceOn = false;
      } else if (ft == 2 && dt == DMR_DT_VOICE_LC_HEADER) {
        voiceTapDmr(slotNo, false, true, burstOut);           // web player: encrypted or not
      }
    }
    uint8_t rfBurst[33];
    memcpy(rfBurst, burstOut, 33);
    if (ft == 1 || ft == 2) dmrSetMsSync(rfBurst, ft == 1);
    if (!data) talkerAliasRewrite(slotBits, isNewTx, callsign, name, rfBurst);
    enqueue(rfBurst);
  }
}

// ===== DMR Network: Handle incoming UDP packets + ESP-NOW injections =====
#if ESPNOW_SENDER
// Sender: RF calls from relay nodes (ESP-NOW uplink) → BrandMeister. The repeater ID is replaced by
// this hotspot's own ID: BrandMeister only accepts packets for the logged-in repeater.
static void forwardRelayUplink() {
  static uint32_t lastStream = 0, frames = 0, upSrc = 0, upDst = 0;
  EspNowDmrNetPacket ep;
  while (xQueueReceive(espnowDmrUplinkQueue, &ep, 0) == pdTRUE) {
    if (ep.type != ESPNOW_TYPE_DMR_UP || ep.len < 55 || memcmp(ep.data, "DMRD", 4) != 0) continue;
    if (!dmrLoggedIn || dmrState != DMR_STATE::CONNECTED) continue;
    uint32_t rpt = getDmrIdToSend();
    ep.data[11] = rpt >> 24; ep.data[12] = rpt >> 16; ep.data[13] = rpt >> 8; ep.data[14] = rpt;
    dmrSendToMaster(ep.data, ep.len);
    dmrLastNetTxMs = millis();
    uint32_t stream = ((uint32_t)ep.data[16] << 24) | ((uint32_t)ep.data[17] << 16) |
                      ((uint32_t)ep.data[18] << 8) | ep.data[19];
    if (stream != lastStream) {
      lastStream = stream;
      frames = 0;
      upSrc = ((uint32_t)ep.data[5] << 16) | ((uint32_t)ep.data[6] << 8) | ep.data[7];
      upDst = ((uint32_t)ep.data[8] << 16) | ((uint32_t)ep.data[9] << 8) | ep.data[10];
      addLogMessage("[DMR] Relay→Net: " + String(upSrc) + "→" + ((ep.data[15] & 0x40) ? "" : "TG") +
                    String(upDst) + " slot=" + String((ep.data[15] & 0x80) ? 2 : 1) + " (ESP-NOW node)");
    }
    frames++;
    if ((ep.data[15] & 0x30) == 0x20 && (ep.data[15] & 0x0F) == DMR_DT_TERMINATOR_WITH_LC)
      addLogMessage("[DMR] Relay→Net ended: " + String(upSrc) + "→" + String(upDst) +
                    " (" + String(frames) + " frames)");
  }
}
#endif

static void handleDMRUdpPacket(uint8_t *packet, int len);

void handleDMRNetwork()
{
  if (dmrLocal()) {                                   // DMR > YSF / NXDN: calls from the reflector, via the bridge
    uint8_t bp[55];
    bool nx = mmdvmActiveMode == MMDVM_MODE_DMR2NXDN;
    for (int n = 0; n < 16 && (nx ? dmr2nxdnToRf(bp) : dmr2ysfToRf(bp)); n++) processDMRDPacket(bp, sizeof(bp));
    while (dmrUdp.parsePacket() > 0) dmrUdp.clear();  // nothing from an old session piles up
    return;
  }
#if ESPNOW_SENDER
  if (!dmrServerEspNow && espnowDmrUplinkQueue) forwardRelayUplink();
  // Relay mode: drain queued ESP-NOW DMRD packets each loop iteration.
  // The ESP-NOW receive callback (WiFi task context) enqueues; we process here
  // in the DMR task context — same as if the packet arrived via UDP.
  // No re-forwarding: processDMRDPacket() never calls espnowSendDmrNetPacket().
  if (dmrServerEspNow && espnowDmrNetQueue) {
    EspNowDmrNetPacket ep;
    while (xQueueReceive(espnowDmrNetQueue, &ep, 0) == pdTRUE) {
      if (ep.type == ESPNOW_TYPE_DMR_NET &&
          ep.len >= 55 && ep.len <= 60 &&
          memcmp(ep.data, "DMRD", 4) == 0) {
        processDMRDPacket(ep.data, (int)ep.len);
      }
    }
    return; // skip BrandMeister UDP
  }
#endif

  // Drain every waiting datagram, not one per DMR task pass: during a stall lwIP's small UDP receive
  // queue overflowed and network audio lost single packets (upstream 5940f1c, issue #22). The cap
  // keeps a flood from starving the rest of the task.
  uint8_t packet[512];
  for (int n = 0; n < 32; n++) {
    if (!dmrUdp.parsePacket()) break;
    int len = dmrUdp.read(packet, sizeof(packet));
    if (len <= 0) continue;
    handleDMRUdpPacket(packet, len);
  }
}

// One datagram from the master (login/auth answers, pings, DMRD audio)
static void handleDMRUdpPacket(uint8_t *packet, int len)
{
  // Only the master we logged in to may talk to us (anyone on the internet can send UDP to this port)
  if (dmrMasterIpOk && dmrUdp.remoteIP() != dmrMasterIp) {
    dmrNetStats.foreignPackets++;
    return;
  }
  dmrNetStats.rxPackets++;
  lastMasterRxMs = millis();

  // --- MSTNAK: Negative acknowledgment ---
  if (len >= 6 && memcmp(packet, "MSTNAK", 6) == 0)
  {
    dmrLoggedIn = false;
    dmrSetText(dmrLoginStatus, "Login Failed");

    String stage;
    switch (dmrState)
    {
    case DMR_STATE::WAITING_LOGIN:  stage = "LOGIN";   break;
    case DMR_STATE::WAITING_AUTH:   stage = "AUTH";    break;
    case DMR_STATE::WAITING_CONFIG: stage = "CONFIG";  break;
    case DMR_STATE::WAITING_OPTIONS: stage = "OPTIONS"; break;
    case DMR_STATE::CONNECTED:      stage = "RUNNING"; break;
    default:                        stage = "UNKNOWN"; break;
    }
    dmrNetStats.naks++;
    dmrSetText(dmrNetStats.lastNakStage, stage);
    dmrNetStats.lastNakMs = millis();
    String hint;
    // Meanings as documented in DMRGateway (DMRNetwork.cpp)
    if (stage == "LOGIN")        hint = "ID not recognised or not permitted on this network (DMR ID / ESSID)";
    else if (stage == "AUTH")    hint = "wrong hotspot password (BrandMeister/TGIF: the one from your self-care page)";
    else if (stage == "CONFIG" || stage == "OPTIONS")
                                 hint = "configuration refused: often this ID is already connected elsewhere (use another ESSID)";
    else if (stage == "RUNNING") hint = "session dropped by the master (same ID logged in elsewhere?)";
    addLogMessage("[DMR] " + dmrNetworkName(dmrActiveServer) + " NAK at stage " + stage + (hint.length() ? " - " + hint : ""));
    publishMqtt(mqttDmrTaskTopic.c_str(), ("{\"event\":\"nak\",\"stage\":\"" + stage + "\"}").c_str());

    if (stage == "AUTH") dmrSetText(dmrLoginStatus, "Wrong hotspot password");
    dmrState = DMR_STATE::DISCONNECTED;
    return;
  }

  // --- RPTACK: Positive acknowledgment (drives state machine) ---
  // The login ACK carries the salt (10 bytes). The later ones are 10 bytes on BrandMeister, but a bare
  // "RPTACK" on XLX reflectors (xlxd EncodeAckPacket): both are accepted, as MMDVMHost does.
  if (len >= 6 && memcmp(packet, "RPTACK", 6) == 0)
  {
    if (dmrState == DMR_STATE::WAITING_LOGIN && len < 10) return;   // no salt: not a login answer
    switch (dmrState)
    {
    case DMR_STATE::WAITING_LOGIN:
    {
      // Save the 4-byte salt from the ACK
      memcpy(dmrSalt, packet + 6, 4);

      String saltHex = "[DMR] Login ACK, salt: ";
      for (int i = 0; i < 4; i++)
      {
        if (dmrSalt[i] < 0x10) saltHex += "0";
        saltHex += String(dmrSalt[i], HEX);
      }
      addLogMessage(saltHex);

      dmrState = DMR_STATE::WAITING_AUTH;
      sendDMRAuth(dmrSalt);
      break;
    }
    case DMR_STATE::WAITING_AUTH:
      addLogMessage("[DMR] Auth ACK received, sending config...");
      dmrState = DMR_STATE::WAITING_CONFIG;
      sendDMRConfig();
      break;

    case DMR_STATE::WAITING_CONFIG:
      if (dmrOptions.length() > 0 && !dmrXlxActive()) {   // XLX ignores the options
        addLogMessage("[DMR] Config ACK, sending options...");
        dmrState = DMR_STATE::WAITING_OPTIONS;
        lastLoginAttempt = millis();
        sendDMROptions();
        break;
      }
      // no options: the config ACK completes the login
      [[fallthrough]];
    case DMR_STATE::WAITING_OPTIONS:
      dmrLoggedIn = true;
      dmrSetText(dmrLoginStatus, "Connected");
      dmrState = DMR_STATE::CONNECTED;
      loginAttempts = 0;
      lastKeepalive = millis();
      lastMasterRxMs = millis();
      dmrNetStats.connects++;
      dmrNetStats.connectedSinceMs = millis();
      wifiNetworkOk();
      addLogMessage("[DMR] Connected to " + dmrNetworkName(dmrActiveServer) + " (" + dmrActiveServer + ")");
      if (dmrXlxActive()) xlxLinkDueMs = millis() + 1500;   // XLX: link the module (again) shortly
      publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"connected\"}");
      break;

    case DMR_STATE::DISCONNECTED:
      addLogMessage("[DMR] RPTACK received but DISCONNECTED - ignoring");
      break;

    default:
      addLogMessage("[DMR] RPTACK in unexpected state: " + String((int)dmrState));
      break;
    }
    return;
  }

  // --- MSTPONG: Keepalive response ---
  if (len >= 7 && memcmp(packet, "MSTPONG", 7) == 0)
  {
    if (dmrPingSentMs) {
      uint32_t rtt = millis() - dmrPingSentMs;
      dmrPingSentMs = 0;
      dmrNetStats.pongs++;
      dmrNetStats.rttMs = rtt;
      if (dmrNetStats.rttMinMs == 0 || rtt < dmrNetStats.rttMinMs) dmrNetStats.rttMinMs = rtt;
      if (rtt > dmrNetStats.rttMaxMs) dmrNetStats.rttMaxMs = rtt;
      jitterOnPong(rtt);
    }
    return;
  }

  // --- MSTCL: Master closing connection ---
  if (len >= 5 && memcmp(packet, "MSTCL", 5) == 0)
  {
    addLogMessage("[DMR] Master closed connection (MSTCL)");
    publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"master_closed\"}");
    dmrLoggedIn = false;
    dmrSetText(dmrLoginStatus, "Disconnected by server");
    dmrState = DMR_STATE::DISCONNECTED;
    return;
  }

  // --- DMRD: Incoming DMR data from BrandMeister ---
  if (len >= 55 && memcmp(packet, "DMRD", 4) == 0)
  {
    // Forward raw DMRD packet to the remote node over ESP-NOW (sender mode).
    // The remote node runs the same firmware and processes it independently —
    // full callsign lookup, OLED, web UI, and modem TX all work without internet.
#if ESPNOW_SENDER
    if (espnowDmrEnabled) espnowSendDmrNetPacket(packet, (uint8_t)len);
#endif
    processDMRDPacket(packet, len);
    return;
  }
}

// ===== DMR Modem: Send DMR START/STOP command =====
// Set by the mode hang (5a2): the modem was put in IDLE after the last call
static bool dmrModemIdle = false;

void writeDMRStart(bool tx)
{
  // MMDVMHost puts the modem in DMR before a transmission: the duplex firmware refuses DMR_START
  // (NAK) while the modem is IDLE. Simplex boards would switch on the first frame anyway.
  if (tx && dmrModemIdle) {
    uint8_t st = MMDVM_MODE_DMR;
    sendMMDVMCommand(CMD_SET_MODE, &st, 1);
  }
  if (tx) dmrModemIdle = false;
  uint8_t buffer[4];
  buffer[0] = MMDVM_FRAME_START;
  buffer[1] = 4;
  buffer[2] = CMD_DMR_START;
  buffer[3] = tx ? 0x01 : 0x00;

  MMDVM_SERIAL.write(buffer, 4);
  MMDVM_SERIAL.flush();

  addLogMessage(tx ? "[DMR] Modem TX START" : "[DMR] Modem TX STOP");
}

// When the last GET_STATUS went to the modem: the TX pacing poll and the keepalive in dmrTask both set
// it, so the keepalive only sends when nothing else asked in the last 250 ms (upstream 0b644d1).
static unsigned long dmrLastStatusSentMs = 0;
static int dmrLastSpace = -1;   // last DMR queue space the modem reported (stall log, TX STOP)

#if DMR_TX_FLOW_CONTROL
// Modem-paced Net->RF: ask GET_STATUS (E0 03 01) and return the free space of the DMR slot 2 TX queue
// (byte 8 of the MMDVM_HS protocol 1 status reply; in simplex this is dmrDMOTX.getSpace()), or -1 when
// the modem does not answer within 30 ms. Same approach as the factory 20260801 firmware of the
// commercial 1.9" TFT hotspot, which sounds clean on air.
static int dmrModemTxSpace()
{
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read();
  const uint8_t req[3] = {MMDVM_FRAME_START, 3, CMD_GET_STATUS};
  MMDVM_SERIAL.write(req, 3);
  dmrLastStatusSentMs = millis();
  MMDVM_SERIAL.flush();
  uint8_t r[32];
  int n = 0;
  unsigned long t0 = millis();
  while (millis() - t0 < 30)
  {
    if (!MMDVM_SERIAL.available()) { delayMicroseconds(200); continue; }
    uint8_t b = MMDVM_SERIAL.read();
    if (n == 0 && b != MMDVM_FRAME_START) continue;
    if (n < (int)sizeof(r)) r[n++] = b;
    if (n >= 3 && (r[1] < 3 || r[1] > sizeof(r))) { n = 0; continue; }
    if (n >= 3 && n >= r[1])
    {
      if (r[2] == CMD_GET_STATUS && r[1] >= 9) return r[8];
      n = 0;  // another frame (ACK, data): skip it and keep waiting for the status
    }
  }
  return -1;
}
#endif

/*
 * TASK: DMR Protocol Handler
 * Priority: High - Real-time digital voice protocol
 *
 * Handles:
 * - BrandMeister network login state machine
 * - Keepalive packets
 * - Incoming network DMR data
 * - Incoming modem DMR frames
 */
// ===== Multi-mode: DMR stands aside while another mode is active (src/mmdvm/MODES.md) =====
// Only one mode runs at a time. When the active mode is not DMR, this task closes its network
// session (RPTCL), stops any call, empties the TX queue and leaves the modem serial port to the
// mode core. When DMR becomes active again it logs in at once.
volatile bool dmrParked = false;
static bool dmrResumeNow = false;
static bool dmrStandby = false;                   // parked and logged out

// Full: DMR is the active mode. NetOnly: another mode owns the modem but the network login stays up
// (C4FM > DMR uses it, see mmdvmDmrNetworkWanted). Parked: nothing to do.
enum DmrRun : uint8_t { DMR_RUN_FULL, DMR_RUN_NET_ONLY, DMR_RUN_PARKED };

static DmrRun dmrParkStep()
{
  if (dmrLocal()) {                               // DMR > YSF / NXDN: the radio side, no network login
    if (dmrParked || !dmrStandby) {               // just switched here, or booted in that mode
      dmrParked = false;
      // CE: leave the master cleanly (RPTCL) when the switch came straight from a live DMR login,
      // instead of letting the session time out there
      if (dmrLoggedIn && !dmrServerEspNow) dmrSendClose();
      dmrLoggedIn = false;
      dmrState = DMR_STATE::DISCONNECTED;
      bool nx = mmdvmActiveMode == MMDVM_MODE_DMR2NXDN;
      dmrSetText(dmrLoginStatus, String(mmdvmModeName(mmdvmActiveMode)) + " (no DMR network)");
      addLogMessage(String("[DMR] Radio side of ") + mmdvmModeName(mmdvmActiveMode) + ": the network is the " +
                    (nx ? "NXDN" : "YSF") + " reflector");
    }
    dmrStandby = true;                            // logged out: a switch to DMR logs in again
    return DMR_RUN_FULL;
  }
  if (mmdvmActiveMode == MMDVM_MODE_DMR) {
    if (dmrParked) {
      dmrParked = false;
      if (!dmrLoggedIn) {
        dmrResumeNow = true;
        dmrSetText(dmrLoginStatus, "Connecting");
        addLogMessage("[DMR] Active mode again - logging in");
      } else {
        addLogMessage("[DMR] Active mode again (still logged in)");
      }
    }
    dmrStandby = false;
    return DMR_RUN_FULL;
  }
  bool keepNet = mmdvmDmrNetworkWanted() && !dmrServerEspNow;
  if (!dmrParked) {
    endRfToNet("mode change");
    netRxActive = false;
    if (dmrTxActive) { writeDMRStart(false); dmrTxActive = false; }
    dmrRfRxActive = false;
    dmrTxHead = 0;
    dmrTxTail = 0;
    rfCallSrc[1] = rfCallSrc[2] = 0;
    dmrParked = true;
    if (keepNet) addLogMessage("[DMR] Modem handed to " + String(mmdvmModeName(mmdvmActiveMode)) +
                               ": the DMR network login stays up");
  }
  if (keepNet) {
    if (dmrStandby) {                             // e.g. YSF -> C4FM > DMR: log in again at once
      dmrStandby = false;
      dmrResumeNow = true;
      dmrSetText(dmrLoginStatus, "Connecting");
    }
    return DMR_RUN_NET_ONLY;
  }
  if (!dmrStandby) {
    if (!dmrServerEspNow && dmrLoggedIn) {
      uint8_t pkt[9];
      memcpy(pkt, "RPTCL", 5);
      putId(pkt + 5, getDmrIdToSend());
      dmrSendToMaster(pkt, sizeof(pkt));
      addLogMessage("[DMR] Network session closed (RPTCL): another mode is active");
    }
    dmrLoggedIn = false;
    dmrState = DMR_STATE::DISCONNECTED;
    dmrSetText(dmrLoginStatus, "Standby");
    dmrStandby = true;
  }
  while (dmrUdp.parsePacket() > 0) dmrUdp.flush();    // nothing from an old session piles up
  return DMR_RUN_PARKED;
}

void dmrTask(void *parameter)
{
  // Buffer for incoming modem serial frames
  uint8_t modemRxBuffer[512];
  int modemRxPtr = 0;
  addLogMessage("[DMR Task] Started - waiting for modem and network...");
  publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"started\"}");

  // Wait for modem to be ready; keep waiting (instead of giving up for good) if the init is slow
  int modemWaitCount = 0;
  while (!mmdvmReady)
  {
    vTaskDelay(100 / portTICK_PERIOD_MS);
    if (++modemWaitCount == 100)
    {
      addLogMessage("[DMR Task] WARNING: modem not ready after 10 s, still waiting");
      publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"error\",\"reason\":\"modem_not_ready\"}");
    }
  }

  addLogMessage("[DMR Task] Modem firmware: " + modemFirmwareVersion);

  if (dmrServerEspNow)
  {
    // ESP-NOW relay mode: BrandMeister is not used.
    // Frames arrive via the ESP-NOW receive queue and are processed by
    // handleDMRNetwork() → processDMRDPacket() on every loop iteration.
    // WiFi driver must be up for ESP-NOW (handled by initEspNow()), but we
    // do not need a routed internet connection.
    addLogMessage("[DMR Task] ESP-NOW relay mode — BrandMeister disabled, receiving via ESP-NOW");
    publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"espnow_relay_ready\"}");
    dmrSetText(dmrLoginStatus, "ESP-NOW Relay");
  }
  else
  {
    // Wait for any network connection (WiFi OR Ethernet)
    while (WiFi.status() != WL_CONNECTED && !ethConnected)
    {
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    addLogMessage("[DMR Task] Network connected - starting DMR network login...");
    publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"network_ready\"}");
  }

  while (true)
  {
    DmrRun run = dmrParkStep();
    if (run == DMR_RUN_PARKED) { vTaskDelay(50 / portTICK_PERIOD_MS); continue; }
    bool netOnly = run == DMR_RUN_NET_ONLY;       // C4FM / NXDN > DMR owns the modem: network only here
    unsigned long now = millis();

    // ===== 1. Handle incoming DMR network packets (UDP or ESP-NOW queue) =====
    handleDMRNetwork();
    if (netOnly) {                                // C4FM / NXDN > DMR: its bursts to the master (already paced)
      uint8_t bp[55];
      while (ysf2dmrToNetwork(bp) || nxdn2dmrToNetwork(bp)) {
        if (!dmrLoggedIn || dmrState != DMR_STATE::CONNECTED) continue;
        putId(bp + 11, getDmrIdToSend());
        dmrSendToMaster(bp, sizeof(bp));
        dmrLastNetTxMs = millis();
      }
    }

    // ===== 2. Login timeout and retry logic (BrandMeister only) =====
    if (!dmrServerEspNow && !dmrLoggedIn && !dmrLocal())
    {
      if (dmrState == DMR_STATE::WAITING_LOGIN ||
          dmrState == DMR_STATE::WAITING_AUTH ||
          dmrState == DMR_STATE::WAITING_CONFIG ||
          dmrState == DMR_STATE::WAITING_OPTIONS)
      {
        // Check for login timeout
        if (now - lastLoginAttempt >= DMR_LOGIN_TIMEOUT)
        {
          if (loginAttempts < DMR_LOGIN_MAX_RETRIES)
          {
            loginAttempts++;
            addLogMessage("[DMR] Login timeout - retrying (" + String(loginAttempts) + "/" + String(DMR_LOGIN_MAX_RETRIES) + ")");
            dmrSetText(dmrLoginStatus, "Retrying (" + String(loginAttempts) + "/" + String(DMR_LOGIN_MAX_RETRIES) + ")");
            publishMqtt(mqttDmrTaskTopic.c_str(),
                        ("{\"event\":\"login_retry\",\"attempt\":" + String(loginAttempts) +
                         ",\"max\":" + String(DMR_LOGIN_MAX_RETRIES) + "}").c_str());
            connectToDMRNetwork();
          }
          else
          {
            addLogMessage("[DMR] Login failed after " + String(DMR_LOGIN_MAX_RETRIES) + " attempts on " + dmrActiveServer);
            dmrNetStats.loginFailures++;
            // next round on the other master, when one is configured
            if (dmrServer2.length() > 0 && !dmrXlxActive()) {
              dmrActiveServer = (dmrActiveServer == dmrServer) ? dmrServer2 : dmrServer;
              addLogMessage("[DMR] Next attempt on the fallback master " + dmrActiveServer);
            }
            publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"login_failed\",\"reason\":\"max_retries\"}");
            dmrSetText(dmrLoginStatus, "Login Failed");
            dmrState = DMR_STATE::DISCONNECTED;
            if (!dmrServerEspNow) wifiNetworkSilent();   // Wi-Fi "connected" but dead? (system_wifi.h)
          }
        }
      }
      else if (dmrState == DMR_STATE::DISCONNECTED)
      {
        // Auto-reconnect: immediate on first boot, 30s delay after a disconnect
        static unsigned long lastReconnectAttempt = 0;
        static bool firstConnect = true;
        if (firstConnect || dmrReconnectNow || dmrResumeNow || (now - lastReconnectAttempt >= 30000))
        {
          dmrReconnectNow = false;
          if (firstConnect)
            addLogMessage("[DMR] Connecting to the DMR network...");
          else {
            addLogMessage("[DMR] Reconnecting to the DMR network...");
            dmrNetStats.reconnects++;
          }
          firstConnect = false;
          dmrResumeNow = false;
          publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"reconnecting\"}");
          loginAttempts = 0;
          connectToDMRNetwork();
          lastReconnectAttempt = now;
        }
      }
    }

    // ===== 3. Keepalive (BrandMeister only) =====
    // (a running jitter test asks for one extra ping per second, see system_extras)
    bool jitterPing = jitterTick(now, !dmrServerEspNow && dmrLoggedIn && dmrState == DMR_STATE::CONNECTED);
    if (!dmrServerEspNow && dmrLoggedIn && dmrState == DMR_STATE::CONNECTED)
    {
      if (now - lastKeepalive >= DMR_KEEPALIVE_INTERVAL || jitterPing)
      {
        sendDMRKeepalive();
        lastKeepalive = now;
      }
      // The master answers every ping; silence means the connection is dead (master restarted without
      // MSTCL, network gone). Drop to DISCONNECTED: the reconnect logic above logs in again.
      // (signed: a packet handled earlier in this loop pass can be a few ms newer than `now`)
      if ((int32_t)(now - lastMasterRxMs) >= (int32_t)DMR_MASTER_TIMEOUT)
      {
        addLogMessage("[DMR] No answer from the master for " + String(DMR_MASTER_TIMEOUT / 1000) + " s - connection lost, reconnecting");
        publishMqtt(mqttDmrTaskTopic.c_str(), "{\"event\":\"connection_lost\",\"reason\":\"master_timeout\"}");
        dmrLoggedIn = false;
        dmrNetStats.timeouts++;
        dmrSetText(dmrLoginStatus, "Connection lost");
        dmrState = DMR_STATE::DISCONNECTED;
      }
    }

    // ===== 4. TX / RX timeouts =====
    // RF RX: clear if no DMR data frame received from modem for 500ms (the busy flags belong to the
    // mode core while another mode owns the modem)
    if (!netOnly && dmrRfRxActive && (millis() - dmrRfRxLastFrameMs > 500))
    {
      dmrRfRxActive = false;
      // terminator lost: end the RF call and its network stream here
      if (rfCallSrc[1] != 0 || rfCallSrc[2] != 0) rfQualityReport();
      else rfQualityReset();                          // RF without a decoded call: start clean next time
      endRfToNet(rfDataOn ? "data, last block missing" : "no terminator");
      rfDataOn = false;
      rfDataLeft = 0;
      rfCallSrc[1] = rfCallSrc[2] = 0;
      rfEmbeddedLcReset();                            // late entry: start fresh next time
    }
    // Network call quiet without terminator: keep the transmitter up for a while (netStallCheck)
    if (!netOnly) netStallCheck();
    // Network layer: end session after 3s silence — stop modem TX here (once per call),
    // NOT on a per-frame timer. Calling writeDMRStart(false/true) mid-call resets the modem's
    // m_frameCount and causes a 1.2s startup silence every time. MMDVM_HS does NOT fill gaps by
    // itself: an empty TX buffer switches its transmitter off, hence the jitter handling above.
    // The TX STOP waits until the modem has played its queue out: a STOP while its queue is still
    // full (a backlog after "TX buffer full" drops) left the modem silent holding that queue, and the
    // next call stalled until the stall reset. Wait for the queue to report empty (the largest space
    // seen this boot = the empty queue), at most 5 s; a new call cancels the waiting STOP and goes on
    // in the same transmission. (Port of upstream a6d6647, PD2EMC.)
    static bool txStopPending = false;
    static unsigned long txStopSinceMs = 0, txStopPollMs = 0;
    if (txStopPending) {
      unsigned long nowS = millis();
      if (!dmrTxActive || netRxActive || dmrTxTail != dmrTxHead) {
        txStopPending = false;                       // stopped elsewhere, or the next call keeps this TX
      } else if (nowS - txStopPollMs >= 100 && !pocsagTxInProgress) {
        txStopPollMs = nowS;
        modemRxPtr = 0;
        int sp = dmrModemTxSpace();
        if (sp >= 0) dmrLastSpace = sp;
        bool empty = sp >= 0 && dmrNetStats.modemQueueMax > 0 && sp >= dmrNetStats.modemQueueMax;
        bool late = nowS - txStopSinceMs > 5000;
        if (empty || late) {
          txStopPending = false;
          if (late && !empty) addLogMessage("[DMR] Modem queue not empty after 5 s (space " + String(dmrLastSpace) +
                                            " of " + String(dmrNetStats.modemQueueMax) + ") - TX STOP anyway");
          writeDMRStart(false);
          dmrTxActive = false;
        }
      }
    }
    if (netRxActive && (millis() - netRxLastPktTime > NET_RX_IDLE_MS))
    {
      netRxActive = false;
      netVoiceOn = false;
      netDataOn = false;
      netDataLeft = 0;
      if (dmrTxActive && !netOnly) {
        txStopPending = true;
        txStopSinceMs = millis();
        txStopPollMs = 0;
      }
#if DMR_TX_FLOW_CONTROL
      // drop leftovers so a late frame of this call never leaks into the next one
      dmrTxHead = 0;
      dmrTxTail = 0;
#endif
      addLogMessage("[DMR] Net→RF ended: " + String(netRxSrcId) + "→" + String(netRxDstId) +
                    (netQBits ? ", " + String(100.0f * netQLost / netQFrames, 1) + "% packet loss, BER " +
                                String(100.0f * netQErrs / netQBits, 1) + "%" : String("")));
      netQualityShow(netRxSrcId);
      String json = "{\"event\":\"ended\""
                    ",\"src\":" + String(netRxSrcId) +
                    ",\"dst\":" + String(netRxDstId) +
                    ",\"callsign\":\"" + jsonStr(dmrText(netRxCallsign)) + "\"}";
      publishMqtt(mqttDmrTaskTopic.c_str(), json.c_str());
    }

    // ===== 4a. Unlink (web, console, TFT button) =====
    if (dmrUnlinkRequested) {
      dmrUnlinkRequested = false;
      if (rfCallBusy() || rfNetActive || bridgeRfBusy()) {
        addLogMessage("[DMR] Unlink refused: your radio is transmitting");
      } else {
        bool ok = sendNetUnlink(2);
        if (dmrLinkedTg[1]) ok = sendNetUnlink(1) && ok;
#if BOARD_HAS_TFT
        tftNotify(TFT_N("TALKGROUPS"), ok ? TFT_N("Disconnected (4000)") : TFT_N("Not connected"), "", 2500);
#endif
      }
    }

    if (!rfNetActive && !bridgeRfBusy()) netShortCallTick();   // hotspot's own short calls (link / unlink)

    // Private call mode ends after 10 minutes without a call from the radio
    if (dmrPrivateTarget && !rfNetActive && !rfCallBusy() && millis() - dmrPrivateTargetMs > DMR_PRIVATE_IDLE_MS)
      dmrSetPrivateTarget(0, nullptr, "10 minutes without a call");

    // XLX: link the module after each login, and when another module was chosen
    if (dmrXlxActive() && dmrLoggedIn && dmrState == DMR_STATE::CONNECTED && !rfCallBusy() && !rfNetActive &&
        !netShortCallBusy()) {
      if (xlxLinkDueMs && (int32_t)(millis() - xlxLinkDueMs) >= 0) {
        xlxLinkDueMs = 0;
        xlxModuleChangeRequested = false;
        xlxLinkModule("after the login");
      } else if (xlxModuleChangeRequested && !xlxLinkDueMs) {
        xlxModuleChangeRequested = false;
        xlxLinkModule("module changed");
      }
    }

    if (dmrLinkTgRequested) {
      uint32_t tg = dmrLinkTgRequested;
      dmrLinkTgRequested = 0;
      if (rfCallBusy() || rfNetActive || bridgeRfBusy()) addLogMessage("[DMR] Link refused: your radio is transmitting");
      else linkTalkgroup(tg);
    }

    // ===== 4a2. Reconnect with new settings (configuration profiles) =====
    if (dmrReconnectRequested && !rfCallBusy() && !rfNetActive) {
      dmrReconnectRequested = false;
      if (!dmrServerEspNow) {
        if (dmrLoggedIn) {
          dmrSendClose();
          addLogMessage("[DMR] Logged out of the master (RPTCL) to apply new settings");
        }
        dmrLoggedIn = false;
        dmrSetText(dmrLoginStatus, "Reconnecting...");
        dmrActiveServer = "";                         // start again on the (new) main master
        dmrLinkedTg[1] = dmrLinkedTg[2] = 0;          // dynamic talkgroups stay with the old session
        dmrState = DMR_STATE::DISCONNECTED;
        dmrReconnectNow = true;
      }
    }
    // Talkgroup of the profile: linked 3 s after the new login, like a short key-up on it
    static unsigned long tgAfterSinceMs = 0;
    if (dmrTgAfterLogin && !dmrReconnectRequested && dmrLoggedIn && dmrState == DMR_STATE::CONNECTED) {
      if (!tgAfterSinceMs) tgAfterSinceMs = now ? now : 1;
      else if (now - tgAfterSinceMs > 3000 && !rfCallBusy() && !rfNetActive) {
        dmrLinkTgRequested = dmrTgAfterLogin;
        dmrTgAfterLogin = 0;
        tgAfterSinceMs = 0;
      }
    } else {
      tgAfterSinceMs = 0;
    }

    // ===== 4b. DMR test transmission (requested from the web interface) =====
    if (dmrTestTxRequested) {
      dmrTestTxRequested = false;
      if (netOnly) addLogMessage(String("[DMR] Test transmission refused: the modem is in ") + mmdvmModeName(mmdvmActiveMode) + " mode");
      else startDmrTestTx();
    }
    if (netOnly) { vTaskDelay(10 / portTICK_PERIOD_MS); continue; }   // the modem belongs to the mode core

    // ===== 5. DMR TX to modem (skip if POCSAG owns modem) =====
    static unsigned long lastTxPaced = 0;
#if DMR_TX_FLOW_CONTROL
    // Modem-paced: every 10 ms ask the modem for its DMR queue space and send one frame only when it
    // has room for two. The modem plays out exactly one frame per 60 ms on its own clock, so its queue
    // stays full and absorbs Wi-Fi bursts. A fixed 55 ms timer on the ESP side drifts against the modem
    // clock and lets its queue run dry mid-call (choppy, robotic audio on the radio).
    // Fallback: no status reply for 300 ms -> one frame per 60 ms, so speech never stalls.
    static unsigned long lastStatusMs = 0, lastStatusReplyMs = 0, lastFallbackMs = 0;
    static bool modemPrimed = false;   // the modem queue held 2+ frames during this call
    bool haveFrames = dmrTxTail != dmrTxHead;
    // While a network call is on air keep asking even with our queue empty: that is how a gap in the
    // incoming stream (Wi-Fi, internet) shows up as a modem underrun in the statistics.
    if ((haveFrames || (dmrTxActive && netRxActive)) && !pocsagTxInProgress && millis() - lastStatusMs >= 10)
    {
      lastStatusMs = millis();
      modemRxPtr = 0;  // the status request discards partial input (no RF RX while transmitting in simplex)
      int space = dmrModemTxSpace();
      if (space >= 0) {
        lastStatusReplyMs = millis();
        dmrLastSpace = space;
        if (space > dmrNetStats.modemQueueMax) dmrNetStats.modemQueueMax = space;
        if (dmrTxActive && dmrNetStats.modemQueueMax >= 4) {
          if (space <= dmrNetStats.modemQueueMax - 2) modemPrimed = true;
          // only while the call's voice still comes in: after the terminator the queue empties by design
          // (the call ends 3 s later), which counted one underrun per call
          else if (modemPrimed && space >= dmrNetStats.modemQueueMax) { if (netVoiceOn) dmrNetStats.modemUnderruns++; modemPrimed = false; }
        }
      } else {
        dmrNetStats.modemStatusTimeouts++;
      }
      if (!haveFrames) space = -2;     // nothing to send: this pass was only the underrun probe
      bool fallback = space == -1 && millis() - lastStatusReplyMs > 300 && millis() - lastFallbackMs >= 60;
      if (space >= 2 || fallback)
      {
        if (fallback) lastFallbackMs = millis();
        DmrTxFrame &frame = dmrTxBuffer[dmrTxTail];
        if (frame.valid)
        {
          if (!dmrTxActive)
          {
            writeDMRStart(true);
            dmrTxActive = true;
            modemPrimed = false;
            dmrNetStats.netCalls++;
          }
          sendMMDVMCommand(frame.cmd, frame.data, 34);
          frame.valid = false;
          dmrNetStats.netFrames++;
          lastTxPaced = millis();
        }
        dmrTxTail = (dmrTxTail + 1) % DMR_TX_BUFFER_SIZE;
      }
    }
#else
    if (dmrTxTail != dmrTxHead && !pocsagTxInProgress)
    {
      unsigned long nowPaced = millis();
      if (nowPaced - lastTxPaced >= 55) // ~55ms between frames = 34 bytes at 9600bps with some margin
      {
        DmrTxFrame &frame = dmrTxBuffer[dmrTxTail];
        if (frame.valid)
        {
          // Send DMR START once at beginning of transmission
          if (!dmrTxActive)
          {
            writeDMRStart(true);
            dmrTxActive = true;
          }
          sendMMDVMCommand(frame.cmd, frame.data, 34);
          frame.valid = false;
          dmrTxTail = (dmrTxTail + 1) % DMR_TX_BUFFER_SIZE;
          lastTxPaced = nowPaced;
        }
      }
    }
#endif
#if DMR_TX_FLOW_CONTROL
    // ===== 5a. Stalled modem: reset it =====
    // After a long busy stretch MMDVM_HS can keep "transmitting" while its DMR queue stops draining: the
    // radio shows a carrier with no audio and no name until a mode switch. Healthy, it takes one frame
    // per 60 ms (about 50 in 3 s). Fewer than 15 in 3 s while frames wait the whole time and the modem
    // still answers = stalled: drop the backlog (seconds old by then) and set the modem up again, as a
    // mode switch does. At most once per 10 s. (Reported by PD2EMC, upstream 0cdff44.)
    // Not tied to dmrTxActive: the modem can also stall at the start of a call, answering every poll
    // with "no room", so not one frame (and no DMR START) goes out. (Upstream 78c601d, PD2EMC.)
    {
      static unsigned long winMs = 0, lastResetMs = 0;
      static uint32_t winFrames = 0;
      unsigned long nowSt = millis();
      bool waiting = dmrTxTail != dmrTxHead && !pocsagTxInProgress && nowSt - lastStatusReplyMs < 500;
      if (!waiting) winMs = 0;
      else if (!winMs) { winMs = nowSt; winFrames = dmrNetStats.netFrames; }
      else if (nowSt - winMs >= 3000) {
        uint32_t taken = dmrNetStats.netFrames - winFrames;
        if (taken < 15 && (!lastResetMs || nowSt - lastResetMs >= 10000)) {
          dmrNetStats.modemStalls++;
          addLogMessage("[MODEM] TX stalled: " + String(taken) + " frames taken in 3 s, modem reports space " +
                        String(dmrLastSpace) + (dmrTxActive ? "" : ", TX not started") + ", resetting the modem (" +
                        String(dmrNetStats.modemStalls) + " since boot)");
          for (int i = 0; i < DMR_TX_BUFFER_SIZE; i++) dmrTxBuffer[i].valid = false;
          dmrTxHead = dmrTxTail = 0;
          if (!mmdvmModemReinit()) addLogMessage("[MODEM] Reset after the stall did not complete");
          lastResetMs = millis();
        }
        winMs = 0;
      }
    }
#endif

    // ===== 5a2. Mode hang, as MMDVMHost: the modem goes IDLE between calls =====
    // MMDVMHost puts the modem in IDLE 3 s after a network call (NetModeHang) and 10 s after a call from
    // the radio (RFModeHang). With the 250 ms status keepalive the modem would otherwise stay in DMR for
    // the whole uptime, and its radio chip is only set up again on a mode change. In IDLE MMDVM_HS still
    // listens for DMR (the only mode enabled) and takes network frames: the first one puts it back in
    // DMR by itself (SerialPort.cpp, MMDVM_DMR_DATA2). Once per quiet spell.
    {
      unsigned long nowH = millis();
      bool busy = dmrTxActive || dmrRfRxActive || netRxActive || rfCallBusy() || dmrTestTxActive ||
                  dmrTxTail != dmrTxHead || pocsagTxInProgress || mmdvmModeSwitching();
      static bool idleSent = false;
      if (busy) {
        radioNoteBusy();                              // list downloads wait (netJobAllowed)
        idleSent = false;                             // armed again for the next quiet spell
        if (dmrRfRxActive) dmrModemIdle = false;      // a call from the radio switched the modem to DMR
      } else if (!idleSent && nowH - netRxLastPktTime >= 3000 && nowH - dmrRfRxLastFrameMs >= 10000) {
        uint8_t st = MODE_IDLE;
        sendMMDVMCommand(CMD_SET_MODE, &st, 1);
        idleSent = dmrModemIdle = true;
      }
    }

    // Test transmission: all frames handed to the modem → let it finish on air, then stop TX
    if (dmrTestTxActive && dmrTxTail == dmrTxHead && millis() - lastTxPaced > 500) {
      dmrTestTxActive = false;
      if (dmrTxActive) {
        writeDMRStart(false);
        dmrTxActive = false;
      }
      addLogMessage("[DMR] Test transmission done");
    }

    // ===== 5b. Modem watchdog keepalive (port of upstream 0b644d1, PD2EMC; reported by BI7JTA) =====
    // MMDVM_HS drops from DMR to IDLE when it gets no GET_STATUS for 2 s (IO.cpp m_watchdog, reset only
    // by getStatus). The pacing poll above runs only around network audio, so during a radio call
    // longer than 2 s, and when idle, the modem fell out of DMR: DMR LED flickering, frames lost until
    // the next sync. MMDVMHost asks every 250 ms all the time; do the same. Fire and forget: the parser
    // below drops the status reply. Not while POCSAG owns the UART (the mode core case returned above).
    if (!pocsagTxInProgress && millis() - dmrLastStatusSentMs >= 250)
    {
      const uint8_t req[3] = {MMDVM_FRAME_START, 3, CMD_GET_STATUS};
      MMDVM_SERIAL.write(req, 3);
      dmrLastStatusSentMs = millis();
    }

    // ===== 6. Process incoming modem serial frames =====
    // Skip reading while POCSAG owns the UART — consuming bytes here would
    // steal the ACK responses that waitForModemAck() is expecting.
    if (pocsagTxInProgress) {
      modemRxPtr = 0; // reset partial frame so we start clean when POCSAG is done
    } else {
      while (MMDVM_SERIAL.available())
      {
        uint8_t byte = MMDVM_SERIAL.read();
        if (modemRxPtr == 0 && byte != MMDVM_FRAME_START)
        {
          continue;
        }
        modemRxBuffer[modemRxPtr++] = byte;
        if (modemRxPtr >= 2)
        {
          uint8_t frameLength = modemRxBuffer[1];
          if (modemRxPtr >= frameLength && frameLength >= 3)
          {
            uint8_t cmd = modemRxBuffer[2];
            // Any valid framed response proves the modem is there, even if the init
            // handshake missed it (late power-up, slow UART settle). No need to redo
            // the config sequence - it's clearly already running with a good config.
            if (!modemPresent) {
              modemPresent = true;
              addLogMessage("[MODEM Task] Modem responding (frame seen) - clearing NO MODEM");
            }
            switch (cmd)
            {
              case CMD_DMR_DATA1:
              case CMD_DMR_DATA2:
              {
                uint8_t slot = (cmd == CMD_DMR_DATA1) ? 1 : 2;
                // normal log: only the "[DMR] RF start/end" lines from handleRfFrame (not every frame)
                if (mmdvmDebug) logRfFrameForDebug(slot, &modemRxBuffer[3], frameLength - 3);
                handleRfFrame(slot, &modemRxBuffer[3], frameLength - 3);
                dmrRfRxActive = true;
                dmrRfRxLastFrameMs = millis();
                break;
              }
            }
            modemRxPtr = 0;
          }
        }
        if (modemRxPtr >= sizeof(modemRxBuffer))
          modemRxPtr = 0;
      }
    }

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }

}

// ===== DMR User Info Lookup (callsign, name, location, etc.) =====
// Sequence: Cache -> SQLite -> RadioID.net API -> Cache

// Callers heard on this uptime: 2000 in PSRAM (100 in internal RAM on a board without PSRAM). Plain
// text in a fixed table, not Strings: 100 short Strings lived in the internal RAM the Wi-Fi and the
// DMR network need, and on a busy talkgroup every caller past the 100th was looked up again (HTTPS at
// RadioID.net) during the call. When full, the caller heard longest ago makes room.
struct DmrUserCacheEntry {
    uint32_t dmrId;
    uint32_t lastUseMs;
    char info[96];                                 // "callsign|name|city|state|country"
};
static DmrUserCacheEntry *dmrUserCache = nullptr;
static int dmrUserCacheCap = 0;

// First string value of "key" in a RadioID.net JSON answer, with the JSON escapes decoded
// (\" \\ \/ \n \uXXXX -> UTF-8). "" when missing, null or not a string.
static String radioIdField(const String &json, const char *key)
{
  String pat = String("\"") + key + "\":";
  int i = json.indexOf(pat);
  if (i < 0) return "";
  i += pat.length();
  while (i < (int)json.length() && json[i] == ' ') i++;
  if (i >= (int)json.length() || json[i] != '"') return "";
  String out;
  for (i++; i < (int)json.length(); i++) {
    char c = json[i];
    if (c == '"') break;
    if (c != '\\' || i + 1 >= (int)json.length()) { out += c; continue; }
    char e = json[++i];
    if (e == 'n') out += ' ';
    else if (e == 't') out += ' ';
    else if (e == 'u' && i + 4 < (int)json.length()) {
      uint32_t cp = strtoul(json.substring(i + 1, i + 5).c_str(), nullptr, 16);
      i += 4;
      if (cp < 0x80) out += (char)cp;
      else if (cp < 0x800) { out += (char)(0xC0 | (cp >> 6)); out += (char)(0x80 | (cp & 0x3F)); }
      else { out += (char)(0xE0 | (cp >> 12)); out += (char)(0x80 | ((cp >> 6) & 0x3F)); out += (char)(0x80 | (cp & 0x3F)); }
    }
    else out += e;                               // \" \\ \/ and the rest: the character itself
  }
  out.trim();
  if (out == "null") out = "";
  return out;
}

// Written by the lookup task (core 0), read by the DMR and P25 tasks (core 1): one lock, or a
// String could be freed while another task copies it (heap corruption on a busy talkgroup).
static portMUX_TYPE dmrUserCacheMux = portMUX_INITIALIZER_UNLOCKED;
static SemaphoreHandle_t dmrUserCacheLock()
{
    static SemaphoreHandle_t m = nullptr;
    if (!m) {
        taskENTER_CRITICAL(&dmrUserCacheMux);
        if (!m) m = xSemaphoreCreateMutex();
        taskEXIT_CRITICAL(&dmrUserCacheMux);
    }
    return m;
}

// Called with the lock held
static bool dmrUserCacheReady()
{
    if (dmrUserCache) return true;
    int cap = psramFound() ? 2000 : DMR_USER_CACHE_SIZE;
    void *p = psramFound() ? heap_caps_calloc(cap, sizeof(DmrUserCacheEntry), MALLOC_CAP_SPIRAM)
                           : calloc(cap, sizeof(DmrUserCacheEntry));
    if (!p) return false;
    dmrUserCache = (DmrUserCacheEntry *)p;
    dmrUserCacheCap = cap;
    return true;
}

String getCachedDmrUserInfo(uint32_t dmrId) {
    String out;
    if (!dmrId || xSemaphoreTake(dmrUserCacheLock(), pdMS_TO_TICKS(50)) != pdTRUE) return out;
    if (dmrUserCacheReady()) {
        for (int i = 0; i < dmrUserCacheCap; i++) {
            DmrUserCacheEntry &e = dmrUserCache[i];
            if (e.dmrId == dmrId && e.info[0]) {
                e.lastUseMs = millis();
                out = e.info;
                break;
            }
        }
    }
    xSemaphoreGive(dmrUserCacheLock());
    return out;
}

void cacheDmrUserInfo(uint32_t dmrId, String userInfo) {
    if (!dmrId || userInfo.isEmpty()) return;
    if (xSemaphoreTake(dmrUserCacheLock(), pdMS_TO_TICKS(200)) != pdTRUE) return;
    if (dmrUserCacheReady()) {
        int slot = -1, oldest = 0;
        uint32_t now = millis();
        for (int i = 0; i < dmrUserCacheCap; i++) {
            const DmrUserCacheEntry &e = dmrUserCache[i];
            if (e.dmrId == dmrId || !e.dmrId) { slot = i; break; }
            if (now - e.lastUseMs > now - dmrUserCache[oldest].lastUseMs) oldest = i;
        }
        DmrUserCacheEntry &e = dmrUserCache[slot >= 0 ? slot : oldest];
        size_t n = userInfo.length();
        if (n >= sizeof(e.info)) {
            n = sizeof(e.info) - 1;
            while (n && ((uint8_t)userInfo[n] & 0xC0) == 0x80) n--;   // never cut a UTF-8 character
        }
        memcpy(e.info, userInfo.c_str(), n);
        e.info[n] = 0;
        e.dmrId = dmrId;
        e.lastUseMs = now;
    }
    xSemaphoreGive(dmrUserCacheLock());
}

String lookupDmrUserInfo(uint32_t dmrId, String &source) {
    source = "not_found";
    if (dmrId == 0) return "";

    // Service IDs (Parrot, talkgroup/repeater numbers): personal DMR IDs have 7 digits, so
    // anything below 1000000 is never in the SQLite DB or at RadioID.net - no SD/internet lookup.
    if (dmrId < 1000000) {
      source = "service";
      if (dmrId == 9990) {
        // cached, so later calls find it without a lookup (the network path only queues a
        // lookup once per ID in a row)
        String parrot = "PARROT|BrandMeister Parrot|||";
        cacheDmrUserInfo(dmrId, parrot);
        return parrot;
      }
      return "";
    }

    addLogMessage("[DMR-LOOKUP] Lookup for DMR ID: " + String(dmrId));

    // Step 1: Check cache
    String cached = getCachedDmrUserInfo(dmrId);
    if (cached.length() > 0) {
      addLogMessage("[DMR-LOOKUP] Found in cache: " + cached);
      source = "cache";
      return cached;
    }

    // Step 2: Try local SQLite database (if enabled)
    String userInfo = "";
#if BOARD_HAS_SQLITE
    if (sdcardEnabled) {
        addLogMessage("[DMR-LOOKUP] Trying SQLite DB for DMR ID: " + String(dmrId));
        if (sdCardMounted && SD.exists(SDCARD_SQLITE_FILE)) {
            sqlite3 *db = NULL;
            String dbPath = "/sd" + String(SDCARD_SQLITE_FILE);
            int rc = sqlite3_open(dbPath.c_str(), &db);
            if (rc == SQLITE_OK) {
                // Use correct table (radioid), indexed field (RADIO_ID), and FIRST_NAME
                // The table radioid columns: RADIO_ID, CALLSIGN, FIRST_NAME, CITY, STATE, COUNTRY
                String sql = "SELECT CALLSIGN, FIRST_NAME, CITY, STATE, COUNTRY FROM radioid WHERE RADIO_ID = ? LIMIT 1;";
                #ifdef DEBUG_DMR_LOOKUP
                addLogMessage("[DMR-LOOKUP] SQLite query: " + sql);
                #endif
                sqlite3_stmt *stmt = nullptr;
                rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);
                if (rc == SQLITE_OK) {
                    sqlite3_bind_int(stmt, 1, dmrId);
                    if (sqlite3_step(stmt) == SQLITE_ROW) {
                        String callsign = sqlite3_column_text(stmt, 0) ? String((const char*)sqlite3_column_text(stmt, 0)) : "";
                        String firstName = sqlite3_column_text(stmt, 1) ? String((const char*)sqlite3_column_text(stmt, 1)) : "";
                        String city = sqlite3_column_text(stmt, 2) ? String((const char*)sqlite3_column_text(stmt, 2)) : "";
                        String state = sqlite3_column_text(stmt, 3) ? String((const char*)sqlite3_column_text(stmt, 3)) : "";
                        String country = sqlite3_column_text(stmt, 4) ? String((const char*)sqlite3_column_text(stmt, 4)) : "";
                        addLogMessage("[DMR-LOOKUP] SQLite result: callsign=" + callsign + ", firstName=" + firstName + ", city=" + city + ", state=" + state + ", country=" + country);
                        if (callsign.length() > 0) {
                            userInfo = callsign;
                            if (firstName.length() > 0 || city.length() > 0 || state.length() > 0 || country.length() > 0) {
                                userInfo += "|" + firstName + "|" + city + "|" + state + "|" + country;
                            }
                            addLogMessage("[DMR-LOOKUP] Found in SQLite: " + userInfo);
                        }
                    } else {
                        addLogMessage("[DMR-LOOKUP] Not found in SQLite for DMR ID: " + String(dmrId));
                    }
                } else {
                    addLogMessage("[DMR-LOOKUP] SQLite prepare error for DMR ID: " + String(dmrId) + ", rc=" + String(rc));
                }
                sqlite3_finalize(stmt);
                sqlite3_close(db);
            } else {
                addLogMessage("[DMR-LOOKUP] SQLite open error for DMR ID: " + String(dmrId));
            }
        } else {
            addLogMessage("[DMR-LOOKUP] SQLite not available for DMR ID: " + String(dmrId));
        }
    }
#endif
    if (userInfo.length() > 0) {
      cacheDmrUserInfo(dmrId, userInfo);
      source = "database";
      return userInfo;
    }

    // Step 3: Fallback to RadioID.net API
    addLogMessage("[DMR-LOOKUP] Querying RadioID.net API for DMR ID: " + String(dmrId));
    // #define DMR_API_URL "https://radioid.net/api/dmr/user/?id="
    // #define DMR_API_TIMEOUT 3000
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClientSecure secureClient;
      secureClient.setInsecure(); // Skip cert verification — radioid.net HTTPS
      HTTPClient http;
      http.begin(secureClient, dmrApiUrl + String(dmrId));
      http.setTimeout(dmrApiTimeout);
      int httpCode = http.GET();
      HEAP_MARK("after GET dmr id lookup #1");
      if (httpCode == 200) {
        String payload = http.getString();
        String callsign = radioIdField(payload, "callsign");
        String name = radioIdField(payload, "name");
        if (name.length() == 0) name = radioIdField(payload, "fname");
        String city = radioIdField(payload, "city");
        String state = radioIdField(payload, "state");
        String country = radioIdField(payload, "country");
        if (callsign.length() > 0) {
          userInfo = callsign;
          if (name.length() > 0 || city.length() > 0 || state.length() > 0 || country.length() > 0) {
            userInfo += "|" + name + "|" + city + "|" + state + "|" + country;
          }
          addLogMessage("[DMR-LOOKUP] Found in RadioID.net: " + userInfo);
        } else {
          addLogMessage("[DMR-LOOKUP] No result from RadioID.net for DMR ID: " + String(dmrId));
        }
      } else {
        addLogMessage("[DMR-LOOKUP] RadioID.net HTTP error: " + String(httpCode));
      }
      http.end();
    } else {
      addLogMessage("[DMR-LOOKUP] WiFi not connected, cannot query RadioID.net");
    }
    if (userInfo.length() > 0) {
      cacheDmrUserInfo(dmrId, userInfo);
      source = "online";
      return userInfo;
    }
    addLogMessage("[DMR-LOOKUP] No user info found for DMR ID: " + String(dmrId));
    return "";
}

// Usage example:
// String userInfo = lookupDmrUserInfo(dmrId);
// Format: "callsign|name|city|state|country"

// ===== Async DMR User Lookup Task =====
// Performs blocking SQLite / HTTP lookups off the DMR task so keepalives are not delayed.

static void parseDmrUserInfo(const String &userInfo,
                              String &callsign, String &name,
                              String &city, String &state, String &country) {
    callsign = name = city = state = country = "";
    int pipe1 = userInfo.indexOf('|');
    int pipe2 = (pipe1 >= 0) ? userInfo.indexOf('|', pipe1 + 1) : -1;
    int pipe3 = (pipe2 >= 0) ? userInfo.indexOf('|', pipe2 + 1) : -1;
    int pipe4 = (pipe3 >= 0) ? userInfo.indexOf('|', pipe3 + 1) : -1;
    if (pipe1 > 0) {
        callsign = userInfo.substring(0, pipe1);
        if (pipe2 > pipe1) name = userInfo.substring(pipe1 + 1, pipe2);
        else                name = userInfo.substring(pipe1 + 1);
        if (pipe3 > pipe2) city  = userInfo.substring(pipe2 + 1, pipe3);
        if (pipe4 > pipe3) state = userInfo.substring(pipe3 + 1, pipe4);
        if (pipe4 > 0)     country = userInfo.substring(pipe4 + 1);
    } else {
        callsign = userInfo;
    }
}

bool dmrQueueUserLookup(uint32_t dmrId) {
    if (dmrLookupQueue == nullptr || dmrId == 0) return false;
    return xQueueSend(dmrLookupQueue, &dmrId, 0) == pdTRUE;
}

void dmrLookupTask(void *parameter) {
    uint32_t dmrId;
    while (true) {
        if (xQueueReceive(dmrLookupQueue, &dmrId, portMAX_DELAY)) {
            String source;
            String userInfo = lookupDmrUserInfo(dmrId, source);
            String callsign, name, city, state, country;
            if (userInfo.length() > 0) {
                parseDmrUserInfo(userInfo, callsign, name, city, state, country);
                // Update OLED display with resolved info
                setDmrTxUserInfo(callsign, String(dmrId), name, city, state, country);
                // Update stored callsign for the "ended" event
                if (dmrId == netRxSrcId) {
                    dmrSetText(netRxCallsign, callsign);
                }
            }
            // Always publish user_info for the active transmission so subscribers
            // know the lookup is complete. found:false means ID is not in any database.
            if (dmrId == netRxSrcId) {
                String json = "{\"event\":\"user_info\""
                              ",\"src\":" + String(dmrId) +
                              ",\"found\":" + (userInfo.length() > 0 ? "true" : "false") +
                              ",\"source\":\"" + source + "\"" +
                              ",\"callsign\":\"" + jsonStr(callsign) + "\"" +
                              ",\"name\":\"" + jsonStr(name) + "\"" +
                              ",\"city\":\"" + jsonStr(city) + "\"" +
                              ",\"state\":\"" + jsonStr(state) + "\"" +
                              ",\"country\":\"" + jsonStr(country) + "\"}";
                publishMqtt(mqttDmrTaskTopic.c_str(), json.c_str());
            }
        }
    }
}

// ===== Talker Alias (TA) from Embedded LC =====
// Written from the published standards, not from other implementations:
//   ETSI TS 102 361-1  Annex B  — EMB field FEC (QR 16,7,6) and the embedded LC
//                                 BPTC (Hamming(16,11,4) rows, column parity,
//                                 5-bit checksum, interleaving).
//   ETSI TS 102 361-2  7.1.1    — Talker Alias header / block FLCOs (4..7).
//
// Flow per voice frame: EMB → LCSS → collect 4 fragments of 32 bits →
// de-interleave into an 8×16 matrix → check/correct rows → check columns →
// verify checksum → 9 LC bytes → FLCO 4..7 → Talker Alias text.

// ---------------------------------------------------------------------------
// EMB: 16 bits = 7 data bits (CC[3:0], PI, LCSS[1:0]) protected by QR(16,7,6).
// QR(16,7,6) is the cyclic (15,7,5) code with generator
//   g(x) = x^8 + x^5 + x^4 + x^3 + 1
// plus one overall parity bit. We decode the 15-bit cyclic part, which corrects
// up to two bit errors. Correction patterns are generated at first use.
// ---------------------------------------------------------------------------
static constexpr uint32_t EMB_GENERATOR = 0x139U;  // x^8 + x^5 + x^4 + x^3 + 1

// Remainder of a 15-bit word divided by g(x) (polynomial long division in GF(2)).
static uint8_t embSyndrome(uint32_t word15) {
    for (int bit = 14; bit >= 8; --bit) {
        if (word15 & (1UL << bit))
            word15 ^= EMB_GENERATOR << (bit - 8);
    }
    return (uint8_t)(word15 & 0xFFU);
}

// syndrome → error pattern, for every error of weight 0, 1 or 2.
// Syndromes of heavier (uncorrectable) errors map to 0, i.e. no correction.
static uint16_t embErrorPattern[256];
static bool     embTableReady = false;

static void embBuildTable() {
    memset(embErrorPattern, 0, sizeof(embErrorPattern));
    for (int i = 0; i < 15; ++i) {
        uint16_t single = (uint16_t)(1U << i);
        embErrorPattern[embSyndrome(single)] = single;
        for (int j = i + 1; j < 15; ++j) {
            uint16_t pair = (uint16_t)(single | (1U << j));
            embErrorPattern[embSyndrome(pair)] = pair;
        }
    }
    embTableReady = true;
}

// Return the 2-bit LCSS from the EMB of a 33-byte DMR voice frame.
// EMB bits sit in the low nibble of bytes 13/14 (first half) and 18/19
// (second half), around the 32-bit embedded signalling fragment.
static uint8_t taGetLCSS(const uint8_t* f) {
    if (!embTableReady) embBuildTable();

    uint8_t hi = (uint8_t)(((f[13] & 0x0F) << 4) | (f[14] >> 4));
    uint8_t lo = (uint8_t)(((f[18] & 0x0F) << 4) | (f[19] >> 4));

    // 15-bit cyclic codeword: 7 data bits followed by 8 check bits
    // (the 16th bit, overall parity, is not needed for correction).
    uint32_t word15 = ((uint32_t)hi << 7) | (lo >> 1);
    word15 ^= embErrorPattern[embSyndrome(word15)];

    // Data bits, MSB first: CC3 CC2 CC1 CC0 PI LCSS1 LCSS0
    uint8_t data7 = (uint8_t)(word15 >> 8);
    return data7 & 0x03U;
}

// ---------------------------------------------------------------------------
// Embedded LC fragments. LCSS (ETSI TS 102 361-1 9.3.3):
//   0 = single fragment, 1 = first, 3 = continuation, 2 = last.
// A full embedded LC is four fragments: first, continuation, continuation, last.
// ---------------------------------------------------------------------------
// One collector per source: network frames (Talker Alias) and RF frames (late entry).
struct EmbLcCollector {
    bool    raw[128];     // fragments in received (interleaved) order
    uint8_t fragments;    // fragments collected so far (0 = waiting for "first")
};
static EmbLcCollector netEmb = {};
static EmbLcCollector rfEmb[3] = {};  // per slot (index 1, 2)

static uint8_t  taBuf[28]      = {};  // TA payload: 4 blocks × 7 bytes
static bool     taHaveBlock[4] = {};  // which TA blocks (header, 1, 2, 3) we have

static void taReset() {
    netEmb.fragments = 0;
    memset(netEmb.raw,  0, sizeof(netEmb.raw));
    memset(taBuf,       0, sizeof(taBuf));
    memset(taHaveBlock, 0, sizeof(taHaveBlock));
}

// The 32 embedded-signalling bits of a voice burst: low nibble of byte 14,
// bytes 15..17, high nibble of byte 18.
static void taCopyFragment(EmbLcCollector &c, const uint8_t* f, uint8_t slot) {
    uint64_t bits = ((uint64_t)(f[14] & 0x0F) << 28) |
                    ((uint64_t)f[15] << 20) |
                    ((uint64_t)f[16] << 12) |
                    ((uint64_t)f[17] << 4)  |
                    ((uint64_t)f[18] >> 4);
    bool* dst = &c.raw[slot * 32];
    for (int i = 0; i < 32; ++i)
        dst[i] = (bits >> (31 - i)) & 1U;
}

// ---------------------------------------------------------------------------
// Hamming(16,11,4) as used in the embedded-LC BPTC. Check bit k is the XOR of
// the data bits listed in its mask (bit n of a mask = data bit n, MSB-first
// numbering d0..d10 as transmitted).
// ---------------------------------------------------------------------------
static const uint16_t HAMMING_16_11_CHECKS[5] = {
    (1<<0)|(1<<1)|(1<<2)|(1<<3)|(1<<5)|(1<<7)|(1<<8),
    (1<<1)|(1<<2)|(1<<3)|(1<<4)|(1<<6)|(1<<8)|(1<<9),
    (1<<2)|(1<<3)|(1<<4)|(1<<5)|(1<<7)|(1<<9)|(1<<10),
    (1<<0)|(1<<1)|(1<<2)|(1<<4)|(1<<6)|(1<<7)|(1<<10),
    (1<<0)|(1<<2)|(1<<5)|(1<<6)|(1<<8)|(1<<9)|(1<<10),
};

// Syndrome produced by a single error in column `col` (0..15).
static uint8_t hammingColumnSyndrome(int col) {
    if (col >= 11) return (uint8_t)(1U << (col - 11));  // a check bit itself
    uint8_t s = 0;
    for (int k = 0; k < 5; ++k)
        if (HAMMING_16_11_CHECKS[k] & (1U << col)) s |= (uint8_t)(1U << k);
    return s;
}

// Check one 16-bit row in place; fixes a single error.
// Returns false if the row has an uncorrectable error.
static bool hammingFixRow(bool* row) {
    uint16_t dataMask = 0;
    for (int n = 0; n < 11; ++n)
        if (row[n]) dataMask |= (uint16_t)(1U << n);

    uint8_t syndrome = 0;
    for (int k = 0; k < 5; ++k) {
        bool expected = __builtin_parity(dataMask & HAMMING_16_11_CHECKS[k]);
        if (expected != row[11 + k]) syndrome |= (uint8_t)(1U << k);
    }
    if (syndrome == 0) return true;

    for (int col = 0; col < 16; ++col) {
        if (hammingColumnSyndrome(col) == syndrome) {
            row[col] = !row[col];
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// Embedded LC BPTC (ETSI TS 102 361-1 B.2.1): 8 rows × 16 columns.
//   rows 0..6 : 11 information bits + 5 Hamming check bits
//   row  7    : column parity
//   rows 2..6, column 10 : the 5-bit checksum (MSB in row 2)
// So rows 0..1 carry 11 LC bits and rows 2..6 carry 10 LC bits = 72 bits.
// Bits are transmitted column-wise: received bit i is matrix bit (16·i mod 127),
// except the last bit, which is matrix bit 127.
// Returns the FLCO (6 bits) or 0xFF on any error.
// ---------------------------------------------------------------------------
static uint8_t taDecodeLC(const EmbLcCollector &c, uint8_t lcOut[9]) {
    bool m[128];
    for (uint32_t i = 0; i < 127; ++i)
        m[(i * 16U) % 127U] = c.raw[i];
    m[127] = c.raw[127];

    for (int r = 0; r < 7; ++r) {
        if (!hammingFixRow(&m[r * 16]))
            return 0xFF;
    }

    for (int c = 0; c < 16; ++c) {
        bool parity = false;
        for (int r = 0; r < 8; ++r) parity ^= m[r * 16 + c];
        if (parity) return 0xFF;
    }

    // Collect the 72 LC bits row by row, MSB first, into 9 bytes.
    memset(lcOut, 0, 9);
    int out = 0;
    for (int r = 0; r < 7; ++r) {
        int width = (r < 2) ? 11 : 10;
        for (int c = 0; c < width; ++c, ++out) {
            if (m[r * 16 + c])
                lcOut[out >> 3] |= (uint8_t)(0x80U >> (out & 7));
        }
    }

    uint8_t checksum = 0;
    for (int r = 2; r < 7; ++r)
        checksum = (uint8_t)((checksum << 1) | (m[r * 16 + 10] ? 1 : 0));

    // 5-bit checksum: sum of the nine LC bytes modulo 31.
    uint32_t sum = 0;
    for (int i = 0; i < 9; ++i) sum += lcOut[i];
    if ((sum % 31U) != checksum) return 0xFF;

    return lcOut[0] & 0x3F;
}

// Store one embedded-signalling fragment. When the fourth ("last") fragment
// arrives, decode the LC and return its FLCO; otherwise return 0xFF.
static uint8_t taAccumulate(EmbLcCollector &c, const uint8_t* frame33, uint8_t lcss, uint8_t lcOut[9]) {
    if (lcss == 1) {                          // first fragment: (re)start
        taCopyFragment(c, frame33, 0);
        c.fragments = 1;
        return 0xFF;
    }
    if (c.fragments == 0) return 0xFF;        // not inside an LC

    if (lcss == 3 && c.fragments < 3) {       // continuation
        taCopyFragment(c, frame33, c.fragments);
        c.fragments++;
        return 0xFF;
    }
    if (lcss == 2 && c.fragments == 3) {      // last fragment
        taCopyFragment(c, frame33, 3);
        c.fragments = 0;
        return taDecodeLC(c, lcOut);
    }
    return 0xFF;
}

static void rfEmbeddedLcReset() {
    rfEmb[1].fragments = rfEmb[2].fragments = 0;
}

// RF late entry: feed one voice frame B-F of `slot`; returns true with the caller and destination
// when a complete voice embedded LC (FLCO 0 group / 3 private) passed its checks.
static bool rfEmbeddedLc(uint8_t slot, const uint8_t* frame33, uint32_t &src, uint32_t &dst, bool &group) {
    uint8_t lc[9] = {};
    uint8_t flco = taAccumulate(rfEmb[slot], frame33, taGetLCSS(frame33), lc);
    if (flco != 0 && flco != 3) return false;
    dst   = ((uint32_t)lc[3] << 16) | ((uint32_t)lc[4] << 8) | lc[5];
    src   = ((uint32_t)lc[6] << 16) | ((uint32_t)lc[7] << 8) | lc[8];
    group = (flco == 0);
    return src != 0;
}

// ---------------------------------------------------------------------------
// Talker Alias text (ETSI TS 102 361-2 7.2.18). The first byte of the header
// block holds format (bits 7-6) and length in characters (bits 5-1); text
// starts right after it — in 7-bit mode it starts at the last bit of byte 0.
// Formats: 0 = 7-bit, 1 = ISO-8859-1, 2 = UTF-8, 3 = UTF-16BE.
// ---------------------------------------------------------------------------
static bool taBit(uint32_t index) {           // bit `index` of taBuf, MSB first
    return (taBuf[index >> 3] >> (7 - (index & 7))) & 1U;
}

static String taDecodeText() {
    uint8_t format = (taBuf[0] >> 6) & 0x03;
    uint8_t length = (taBuf[0] >> 1) & 0x1F;
    if (length == 0 || length > 27) return "";

    String text;
    if (format == 0) {
        // Character k occupies bits 7k .. 7k+6; character 0 is the header.
        for (uint32_t k = 1; k <= length; ++k) {
            uint8_t ch = 0;
            for (uint32_t b = 0; b < 7; ++b)
                ch = (uint8_t)((ch << 1) | (taBit(7 * k + b) ? 1 : 0));
            if (ch >= 0x20) text += (char)ch;
        }
    } else if (format == 1 || format == 2) {
        for (uint32_t i = 1; i <= length && i < sizeof(taBuf); ++i) {
            if (taBuf[i] == 0) break;
            if (taBuf[i] < 0x20 || taBuf[i] == 0x7F) continue;   // control chars / padding (CR etc.)
            text += (char)taBuf[i];
        }
    } else {
        // UTF-16BE: keep Latin-1 code units, replace anything else with '?'.
        for (uint32_t k = 0; k < length && 2 * k + 2 < sizeof(taBuf); ++k) {
            uint8_t hi = taBuf[2 * k + 1], lo = taBuf[2 * k + 2];
            if (hi == 0 && (lo < 0x20 || lo == 0x7F)) continue;   // control chars / padding
            text += (hi == 0) ? (char)lo : '?';
        }
    }
    text.trim();
    return text;
}

// Main TA extraction entry point. Call once per incoming DMRD voice frame.
// frame33: 33-byte voice frame (packet[20..52]).
// isNewTx: true for the first frame of a new transmission (resets state).
// Returns TA text when newly decoded, empty string while accumulating or on error.
static String tryExtractTA(const uint8_t* frame33, bool isNewTx) {
    if (isNewTx) { taReset(); netCallerTaSeen = false; }

    uint8_t lcss = taGetLCSS(frame33);
    uint8_t lcBytes[9] = {};
    uint8_t flco = taAccumulate(netEmb, frame33, lcss, lcBytes);
    if (flco == 0xFF) return "";

    // FLCO 4 = TA header, 5/6/7 = TA blocks 1..3
    if (flco < 4 || flco > 7) return "";
    netCallerTaSeen = true;                    // the caller has their own: ours stops (talkerAliasRewrite)

    uint32_t block = flco - 4;
    if (!taHaveBlock[block]) {
        // LC bytes 2..8 are the TA payload (byte 0 = FLCO, byte 1 = FID)
        memcpy(taBuf + block * 7, lcBytes + 2, 7);
        taHaveBlock[block] = true;
    }

    // The header block tells us the format and length
    if (!taHaveBlock[0]) return "";

    return taDecodeText();
}

void initDmrLookupTask() {
    dmrLookupQueue = xQueueCreate(4, sizeof(uint32_t));
    BaseType_t result = xTaskCreatePinnedToCore(
        dmrLookupTask,
        "DMR Database",
        8192,
        NULL,
        1,    // low priority — blocking is fine here
        NULL,
        0     // core 0 — network I/O
    );
    if (result != pdPASS)
        log_e("[DMR Lookup] Task creation FAILED! Free heap: %u", ESP.getFreeHeap());
}
