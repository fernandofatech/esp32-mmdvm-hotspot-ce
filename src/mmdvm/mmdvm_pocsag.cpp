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
 * MMDVM POCSAG Protocol Module Implementation
 * POCSAG encoding per ITU-R M.584-2; modem commands per the MMDVM serial protocol
 */

#include "include/config.h"
#include "src/system/system_logger.h"
#include "src/system/system_modem.h"
#include "src/system/system_oled.h"
#include "src/mmdvm/mmdvm_pocsag.h"
#include "src/mmdvm/pocsag_yd1053.h"
#include "src/mmdvm/pocsag_codec.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/mmdvm/mmdvm_mode.h"      // active mode, core TX state (a page waits for every mode)
#include "src/mmdvm/mmdvm_ysf.h"
#include "src/mmdvm/mmdvm_dstar.h"
#include "src/mmdvm/mmdvm_m17.h"
#include "src/mmdvm/mmdvm_p25.h"
#include "src/mmdvm/mmdvm_nxdn.h"
#include "src/system/time_mark.h"
#include <WiFi.h>
#include "src/system/system_eth.h"
#include <vector>
#include <cstdio>
#include "src/services/service_mqtt.h"
#include "src/services/service_telegram.h"
#include "src/services/system_espnow.h"

extern bool espnowSenderEnabled;
extern bool espnowPocsagEnabled;

// External references to runtime settings (defined in main .ino)
extern String mqttPocsagTaskTopic;

// Whitelist/Blacklist
extern String pocsagBlacklist;
extern String pocsagWhitelist;
extern bool pocsagChinesePager;   // YD/T 1053 text for Chinese pagers (POCSAG page)

// External settings for restoring modem after POCSAG
extern uint32_t dmrRxFreq;
extern uint32_t dmrTxFreq;
extern uint8_t dmrRfPower;
extern uint8_t dmrColorCode;
extern bool modeDstarEnabled, modeDmrEnabled, modeYsfEnabled;
extern bool modeP25Enabled, modeNxdnEnabled, modePocsagEnabled;
extern bool modeM17Enabled;   // src/mmdvm/mmdvm_mode.cpp

// Functional codes (defined in mmdvm_pocsag.h, mirrored here for internal use)
#ifndef FUNCTIONAL_NUMERIC
#define FUNCTIONAL_NUMERIC       0U
#define FUNCTIONAL_ALERT1        1U
#define FUNCTIONAL_ALERT2        2U
#define FUNCTIONAL_ALPHANUMERIC  3U
#endif

// --- Helper: write a uint32_t to a byte buffer (big-endian) ---
static void wordToBytes(uint32_t word, uint8_t *buf)
{
  buf[0] = (word >> 24) & 0xFF;
  buf[1] = (word >> 16) & 0xFF;
  buf[2] = (word >>  8) & 0xFF;
  buf[3] = (word >>  0) & 0xFF;
}

// --- Set modem to POCSAG mode and configure frequency ---
void setModemPocsagMode()
{
  addLogMessage("[POCSAG] Setting modem to IDLE then setting POCSAG frequency");

  // Step 1: Force modem to IDLE so CMD_POCSAG_DATA will trigger
  // the modem's internal setMode(STATE_POCSAG) which configures the ADF7021
  // for POCSAG at the frequency we set below.
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read(); // flush stale RX data
  uint8_t idleData[1] = { MODE_IDLE };
  sendMMDVMCommand(CMD_SET_MODE, idleData, 1);
  if (!waitForModemAck(1000)) {
    addLogMessage("[POCSAG] WARNING: No ACK for SET_MODE(IDLE)");
  }
  vTaskDelay(50 / portTICK_PERIOD_MS);

  // Step 2: Set POCSAG frequency BEFORE sending data so the ADF7021 is
  // tuned to the right channel when setMode(POCSAG) runs internally.
  // Send frequency with POCSAG frequency included
  extern uint32_t pocsagFrequency;
  uint32_t pocsagFreq = pocsagFrequency;
  addLogMessage(String("[POCSAG] Setting POCSAG frequency to ") + String(pocsagFreq) + " Hz");

  // Build frequency data: matches sendFrequency() format but with POCSAG freq
  // Byte 0: flags (0x00)
  // Bytes 1-4: RX freq (little-endian) - use POCSAG freq for both
  // Bytes 5-8: TX freq (little-endian) - use POCSAG freq
  // Byte 9: RF power level
  // Bytes 10-13: POCSAG freq (little-endian)
  // Frequency correction (same as sendFrequency()): RX offset for bytes 1-4, TX offset for 5-8 / 10-13
  extern int32_t mmdvmRxOffset;
  extern int32_t mmdvmTxOffset;
  uint32_t pocsagRx = (uint32_t)((int64_t)pocsagFreq + mmdvmRxOffset);
  uint32_t pocsagTx = (uint32_t)((int64_t)pocsagFreq + mmdvmTxOffset);
  uint8_t freqData[14];
  memset(freqData, 0, sizeof(freqData));
  freqData[0]  = 0x00;
  freqData[1]  = (pocsagRx >>  0) & 0xFF;
  freqData[2]  = (pocsagRx >>  8) & 0xFF;
  freqData[3]  = (pocsagRx >> 16) & 0xFF;
  freqData[4]  = (pocsagRx >> 24) & 0xFF;
  freqData[5]  = (pocsagTx >>  0) & 0xFF;
  freqData[6]  = (pocsagTx >>  8) & 0xFF;
  freqData[7]  = (pocsagTx >> 16) & 0xFF;
  freqData[8]  = (pocsagTx >> 24) & 0xFF;
  freqData[9]  = dmrRfPower; // RF power level (from configured value)
  freqData[10] = (pocsagTx >>  0) & 0xFF;
  freqData[11] = (pocsagTx >>  8) & 0xFF;
  freqData[12] = (pocsagTx >> 16) & 0xFF;
  freqData[13] = (pocsagTx >> 24) & 0xFF;

  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read(); // flush before SET_FREQ
  sendMMDVMCommand(CMD_SET_FREQ, freqData, 14);

  if (!waitForModemAck(1000)) {
    addLogMessage("[POCSAG] WARNING: No ACK for SET_FREQ(POCSAG)");
  } else {
    addLogMessage("[POCSAG] POCSAG frequency accepted by modem");
  }
  vTaskDelay(50 / portTICK_PERIOD_MS);

  // Step 3: Force m_pocsagEnable = true in the modem firmware.
  // CMD_POCSAG_DATA only writes to the TX buffer if m_pocsagEnable is set.
  // m_pocsagEnable is controlled by bit 5 of CMD_SET_CONFIG byte 1.
  // If modePocsagEnabled is false in NVS, setupMMDVM() sent bit5=0 and the modem
  // will silently drop CMD_POCSAG_DATA without NAK-ing.  Force it on here.
  uint8_t cfg[23];
  memset(cfg, 0, sizeof(cfg));
  cfg[0] = 0x80;  // simplex
  uint8_t modeEnables = 0x20;  // always enable POCSAG (bit 5)
  if (modeDstarEnabled) modeEnables |= 0x01;
  if (modeDmrEnabled)   modeEnables |= 0x02;
  if (modeYsfEnabled)   modeEnables |= 0x04;
  if (modeP25Enabled)   modeEnables |= 0x08;
  if (modeNxdnEnabled)  modeEnables |= 0x10;
  if (modeM17Enabled)   modeEnables |= 0x40;
  cfg[1]  = modeEnables;
  cfg[2]  = MMDVM_TX_DELAY;
  cfg[3]  = MODE_IDLE;       // modemState = IDLE (won't call io.ifConf, won't reset ADF7021)
  cfg[4]  = 0xFF;  cfg[5]  = 0xFF;
  cfg[6]  = dmrColorCode;
  cfg[9]  = modemTxLevelByte();  cfg[10] = modemTxLevelByte(); cfg[11] = modemTxLevelByte();
  cfg[12] = modemTxLevelByte();  cfg[15] = modemTxLevelByte();
  cfg[17] = 128;   // POCSAG TX level (max)
  cfg[21] = modemTxLevelByte();
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read(); // flush before SET_CONFIG
  sendMMDVMCommand(CMD_SET_CONFIG, cfg, 23);
  if (!waitForModemAck(1000)) {
    addLogMessage("[POCSAG] WARNING: No ACK for SET_CONFIG (POCSAG enable)");
  } else {
    addLogMessage("[POCSAG] POCSAG enabled in modem config");
  }
  vTaskDelay(50 / portTICK_PERIOD_MS);
}

// --- Build and send a single POCSAG frame (no modem setup/teardown) ---
static void sendPocsagFrame(uint32_t ric, const String &message, uint8_t functional)
{
  const char *encName = (functional == FUNCTIONAL_NUMERIC) ? "NUMERIC" : "ALPHANUMERIC";
  addLogMessage(String("[POCSAG] TX: RIC=") + String(ric) + " ENC=" + encName + " MSG='" + message + "'");
  String escapedMsg = jsonEscape(message);   // also line breaks and other control characters
  String pocsagJson = String("{\"ric\":") + ric + ",\"functional\":" + functional + ",\"message\":\"" + escapedMsg + "\"}";
  publishMqtt(mqttPocsagTaskTopic.c_str(), pocsagJson);


  // Pack message into data words using the correct encoding
  std::vector<uint32_t> msgWords;
  if (functional == FUNCTIONAL_NUMERIC) {
    msgWords = packNumeric(message.c_str());
  } else if (pocsagChinesePager && message.length() > 0) {
    // Chinese pagers (YD/T 1053): applied here, at the air interface, so every source
    // (DAPNET, ESP-NOW relay, test page, API) gets it once while the queue, MQTT, Telegram
    // and the web history keep the readable UTF-8 text.
    char enc[POCSAG_MSG_MAX_LEN + 1];
    size_t n = pocsagYd1053Encode(message.c_str(), enc, sizeof(enc));
    addLogMessage(String("[POCSAG] Chinese pager encoding: ") + String(message.length()) + " -> " + String(n) + " bytes");
    msgWords = packASCII(enc);
  } else {
    msgWords = packASCII(message.c_str());
  }

  // One batch per CMD_POCSAG_DATA; the modem sends them back to back
  std::vector<uint32_t> words = pocsagBuildBatches(ric, functional, msgWords);
  const size_t batches = words.size() / POCSAG_FRAME_WORDS;

  // Reset modem to IDLE before every CMD_POCSAG_DATA.
  // The firmware's IO.process() calls io.ifConf(prev_state) after each POCSAG
  // TX completes, which reconfigures the ADF7021 away from POCSAG mode.
  // CMD_POCSAG_DATA only calls setMode(STATE_POCSAG) — and therefore
  // io.ifConf(STATE_POCSAG) — when the modem is in STATE_IDLE.
  // Without this, frames 2+ transmit with wrong ADF7021 configuration.
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read();
  uint8_t idleCmd[1] = { MODE_IDLE };
  sendMMDVMCommand(CMD_SET_MODE, idleCmd, 1);
  waitForModemAck(1000);
  vTaskDelay(50 / portTICK_PERIOD_MS);

  // Update OLED display with this message's RIC and text
  setPocsagTxInfo(String(ric), message);

  // Send via MMDVM serial protocol. A batch is 453 ms on the air (544 bits at 1200 baud), and the next one
  // is in the modem's buffer well before that.
  for (size_t b = 0; b < batches; b++) {
    uint8_t frameBytes[POCSAG_FRAME_BYTES];
    for (unsigned int i = 0U; i < POCSAG_FRAME_WORDS; i++)
      wordToBytes(words[b * POCSAG_FRAME_WORDS + i], &frameBytes[i * 4]);
    if (POCSAG_INVERT_POLARITY)
      for (unsigned int i = 0U; i < POCSAG_FRAME_BYTES; i++) frameBytes[i] ^= 0xFF;
    sendMMDVMCommand(CMD_POCSAG_DATA, frameBytes, POCSAG_FRAME_BYTES);
    waitForModemAck(b + 1 < batches ? 50 : 200);   // no ACK on success, only NAK on failure
  }

  // Wait for RF transmission to complete (~1.1s + guard, more for a long page)
  vTaskDelay((2500 + (batches - 1) * 460) / portTICK_PERIOD_MS);
}

// --- Restore modem to normal mode after POCSAG ---
static void restoreModemAfterPocsag()
{
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read(); // flush before SET_FREQ
  sendFrequency(dmrRxFreq, dmrTxFreq, dmrRfPower);
  waitForModemAck(1000);
  vTaskDelay(50 / portTICK_PERIOD_MS);

  // The active mode's own settings (levels, hang time, YSF low deviation), as a mode switch sends them
  uint8_t config[23];
  mmdvmFillModemConfig(mmdvmActiveMode, MODE_IDLE, config);
  while (MMDVM_SERIAL.available()) MMDVM_SERIAL.read(); // flush before SET_CONFIG
  sendMMDVMCommand(CMD_SET_CONFIG, config, 23);
  waitForModemAck(1000);
  vTaskDelay(50 / portTICK_PERIOD_MS);
  addLogMessage("[POCSAG] Modem restored to idle");
}

// --- Public: send a single POCSAG message (full setup + teardown) ---
void sendPocsagMessageToModem(uint32_t ric, const String &message, uint8_t functional)
{
  pocsagTxInProgress = true;
  setModemPocsagMode();
  sendPocsagFrame(ric, message, functional);
  restoreModemAfterPocsag();
  pocsagTxInProgress = false;
}

TaskHandle_t pocsagTaskHandle = NULL;
volatile bool pocsagTxInProgress = false;

// The pages that wait. All use of it under pocsagQueueMux (queue by PD2EMC, pocsag_queue.h)
static PocsagPageQueue pocsagPages;
static portMUX_TYPE pocsagQueueMux = portMUX_INITIALIZER_UNLOCKED;

int pocsagWaitingCount() {
  taskENTER_CRITICAL(&pocsagQueueMux);
  int n = pocsagPages.count;
  taskEXIT_CRITICAL(&pocsagQueueMux);
  return n;
}

bool pocsagWaitingGet(int i, PocsagQueueItem &out) {
  taskENTER_CRITICAL(&pocsagQueueMux);
  bool ok = i >= 0 && i < pocsagPages.count;
  if (ok) out = pocsagPages.items[i];
  taskEXIT_CRITICAL(&pocsagQueueMux);
  return ok;
}

// Task only: the first page leaves the queue
static bool pocsagPageTake(PocsagQueueItem &item) {
  taskENTER_CRITICAL(&pocsagQueueMux);
  bool ok = pocsagPages.start(item);
  if (ok) pocsagPages.finish();
  taskEXIT_CRITICAL(&pocsagQueueMux);
  return ok;
}

// Check whether a RIC appears in a comma-separated list string
static bool ricInList(uint32_t ric, const String& list) {
  if (list.length() == 0) return false;
  String target = String(ric);
  int idx = 0;
  while (idx < (int)list.length()) {
    int comma = list.indexOf(',', idx);
    if (comma < 0) comma = (int)list.length();
    String token = list.substring(idx, comma);
    token.trim();
    if (token == target) return true;
    idx = comma + 1;
  }
  return false;
}

// Queue a POCSAG message for transmission (non-blocking)
bool queuePocsagMessage(uint32_t ric, const String& message, uint8_t functional, bool own)
{
  if (ric < 1 || ric > POCSAG_RIC_MAX) {           // e.g. a 7-digit DMR ID: no pager can have this number
    addLogMessage("[POCSAG] RIC " + String(ric) + " is not possible (1 to 2097151) - dropped");
    return false;
  }

  // Whitelist / blacklist gate — checked before anything hits the queue
  // extern String pocsagBlacklist;
  // extern String pocsagWhitelist;
  if (ricInList(ric, pocsagBlacklist)) {
    addLogMessage("[POCSAG] RIC " + String(ric) + " blocked by blacklist - dropped");
    String pocsagJson = String("{\"event\":\"blacklist_drop\",\"ric\":") + ric + ",\"functional\":" + functional + ",\"message\":\"" + jsonEscape(message) + "\"}";
    publishMqtt(mqttPocsagTaskTopic.c_str(), pocsagJson);
    return false;
  }
  if (pocsagWhitelist.length() > 0 && !ricInList(ric, pocsagWhitelist)) {
    addLogMessage("[POCSAG] RIC " + String(ric) + " not in whitelist - dropped");
    String pocsagJson = String("{\"event\":\"whitelist_drop\",\"ric\":") + ric + ",\"functional\":" + functional + ",\"message\":\"" + jsonEscape(message) + "\"}";
    publishMqtt(mqttPocsagTaskTopic.c_str(), pocsagJson);
    return false;
  }

  // Forward to Telegram if this RIC is in the watch list
  checkTelegramRicForward(ric, functional, message.c_str());

  PocsagQueueItem item;
  item.ric = ric;
  item.functional = functional;
  strlcpy(item.message, message.c_str(), sizeof(item.message));

  static uint32_t lastId = 0;
  uint32_t dropped = 0;
  taskENTER_CRITICAL(&pocsagQueueMux);
  if (++lastId == 0) lastId = 1;
  item.id = lastId;
  item.own = own;
  bool renewed = pocsagPages.renewTime(item);
  bool ok = renewed || pocsagPages.add(item, dropped);
  int waiting = pocsagPages.count;
  taskEXIT_CRITICAL(&pocsagQueueMux);

  if (!ok) {
    addLogMessage("[POCSAG] Queue full - message dropped");
    return false;
  }
  if (dropped) addLogMessage("[POCSAG] Queue full - network page to RIC " + String(dropped) + " dropped, your own page goes first");
  if (renewed) addLogMessage("[POCSAG] Newer time for RIC " + String(ric) + ", the old one that waited is replaced");
  else addLogMessage(String("[POCSAG] Message queued (") + String(waiting) + "/" + String(POCSAG_QUEUE_SIZE) + " in queue" + (own ? ", own page)" : ")"));

#if ESPNOW_SENDER
  if (espnowSenderEnabled && espnowPocsagEnabled)
    espnowSendPocsagPacket(ric, functional, message);
#endif

  return true;
}

void initPocsagTask()
{
  BaseType_t result = xTaskCreatePinnedToCore(
      pocsagTask,
      "POCSAG Task",
      MMDVM_POCSAG_STACK,
      NULL,
      MMDVM_POCSAG_PRIORITY,
      &pocsagTaskHandle,
      1 // Run on core 1
  );
  if (result != pdPASS)
    log_e("[POCSAG] Task creation FAILED! Free heap: %u", ESP.getFreeHeap());
}

// ---------------------------------------------------------------------------
// A page only goes out when the hotspot is idle in every mode, with the hang times of MMDVMHost: 3 s after a
// network call, 10 s after the user's radio. Idea from upstream (PD2EMC); before, only DMR TX was waited for.
// ---------------------------------------------------------------------------
static const uint32_t POCSAG_NET_HANG_MS = 3000;
static const uint32_t POCSAG_RF_HANG_MS  = 10000;
// A talkgroup relayed nearly nonstop never gives 3 s of quiet: a page that waited this long takes the first
// short pause between two network calls. The user's own radio keeps its 10 s.
static const uint32_t POCSAG_MAX_WAIT_MS  = 60000;
static const uint32_t POCSAG_NET_SHORT_MS = 500;
static unsigned long lastNetBusyMs = 0;            // 0 = never busy since boot
static unsigned long lastRfBusyMs  = 0;

// The hotspot transmits, or a mode switch runs. The core's TX state is only kept up to date while one of
// its modes is active; with DMR active dmrTxActive tells it.
static bool pocsagNetBusy() {
  bool coreTx = mmdvmModeOps(mmdvmActiveMode) != nullptr && mmdvmModemTransmitting();
  return dmrTxActive || coreTx || mmdvmModeSwitching();
}

// The user's radio transmits into the hotspot (only the active mode can be true)
static bool pocsagRfBusy() {
  return dmrRfRxActive || ysfRfActive() || dstarRfActive() || m17RfActive() || p25RfActive() || nxdnRfActive();
}

// Note when the radio was last busy; called every 100 ms, also while the queue is empty
static void pocsagTrackRadio() {
  unsigned long now = millis();
  if (pocsagNetBusy()) lastNetBusyMs = timeMark(now);
  if (pocsagRfBusy())  lastRfBusyMs  = timeMark(now);
}

static bool pocsagRadioQuiet(uint32_t netHangMs = POCSAG_NET_HANG_MS) {
  pocsagTrackRadio();
  unsigned long now = millis();
  return !timeMarkWithin(lastNetBusyMs, now, netHangMs) &&
         !timeMarkWithin(lastRfBusyMs, now, POCSAG_RF_HANG_MS);
}

/*
 * TASK: POCSAG Protocol Handler
 * Priority: Medium - Paging protocol, less time-critical than voice
 */
void pocsagTask(void *parameter)
{
  addLogMessage("[POCSAG Task] Started - waiting for network connection...");

  // Wait for any network connection (WiFi STA, Ethernet, or SoftAP)
  while (WiFi.status() != WL_CONNECTED && !ethConnected &&
         WiFi.softAPIP() == IPAddress(0, 0, 0, 0))
  {
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }

  addLogMessage("[POCSAG Task] Network ready - initializing POCSAG protocol");

  // Wait 5 seconds before blinking to separate from LED task
  vTaskDelay(5000 / portTICK_PERIOD_MS);

  // Blink LED 3 times to show task is running
  pinMode(LED_PIN, OUTPUT);
  for (int i = 0; i < 3; i++)
  {
    digitalWrite(LED_PIN, HIGH);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    digitalWrite(LED_PIN, LOW);
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }

  addLogMessage("[POCSAG Task] Initialized - Ready for POCSAG traffic");

  // Main loop. A page stays in the queue until the radio is quiet, so an own page can still go before it
  PocsagQueueItem item;
  bool modemInPocsagMode = false;
  bool waiting = false, longWait = false;          // a page waits; it waited POCSAG_MAX_WAIT_MS
  unsigned long waitStart = 0;

  auto restoreModem = [&]() {
    if (!modemInPocsagMode) return;
    restoreModemAfterPocsag();
    modemInPocsagMode = false;
    pocsagTxInProgress = false;
  };

  while (true)
  {
    if (pocsagWaitingCount() == 0) {
      restoreModem();                              // once for a batch, not after every page
      waiting = longWait = false;
      pocsagTrackRadio();
      vTaskDelay(100 / portTICK_PERIOD_MS);
      continue;
    }

    // Wait until the hotspot is idle in every mode: 3 s after a network call, 10 s after the radio
    if (!pocsagRadioQuiet(longWait ? POCSAG_NET_SHORT_MS : POCSAG_NET_HANG_MS)) {
      if (!waiting) {
        bool rf = timeMarkWithin(lastRfBusyMs, millis(), POCSAG_RF_HANG_MS);
        addLogMessage(String("[POCSAG Task] Waiting: ") + (rf ? "radio transmitting into the hotspot" : "call on the air") + "...");
        waiting = true;
        waitStart = millis();
      }
      restoreModem();                              // a call came in between two pages of a batch
      if (millis() - waitStart >= POCSAG_MAX_WAIT_MS) longWait = true;
      vTaskDelay(100 / portTICK_PERIOD_MS);
      continue;
    }
    if (waiting) addLogMessage(longWait ? "[POCSAG Task] Busy for 60 s, using a short pause between calls"
                                        : "[POCSAG Task] Radio quiet (3 s after network / 10 s after RF) - proceeding");
    waiting = longWait = false;

    // Set up POCSAG mode once for a batch of messages.
    // Set pocsagTxInProgress BEFORE setup so the DMR task stops reading
    // MMDVM_SERIAL — otherwise it consumes the ACK bytes we're waiting for.
    if (!modemInPocsagMode) {
      // If modemTask is using the modem for CW ID (or similar), wait for it
      // to finish before we start sending POCSAG commands. Without this guard
      // a POCSAG message arriving during CW ID would immediately cut the CW off.
      if (pocsagTxInProgress) {
        addLogMessage("[POCSAG Task] Waiting for modem to become free (CW ID in progress)...");
        while (pocsagTxInProgress) {
          vTaskDelay(100 / portTICK_PERIOD_MS);
        }
      }
      pocsagTxInProgress = true;
      modemInPocsagMode = true;
      setModemPocsagMode();
    }

    if (!pocsagPageTake(item)) continue;
    addLogMessage(String("[POCSAG Task] Processing message (") + String(pocsagWaitingCount()) + " remaining in queue)");
    sendPocsagFrame(item.ric, String(item.message), item.functional);
  }
}
