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
 * system_rfcmd.cpp - Remote commands from the radio, calibration state, CW text (see system_rfcmd.h)
 */

#include "src/system/system_rfcmd.h"
#include "src/system/system_logger.h"
#include "src/system/system_modem.h"
#include "src/system/system_eth.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/services/service_mqtt.h"
#include "src/boards/board.h"
#include <WiFi.h>
#if BOARD_HAS_TFT
#include "src/display/tft_display.h"
#endif
#ifndef TFT_N
#define TFT_N(s) (s)                                 // boards without a screen: plain text
#endif

extern String mqttDmrTaskTopic;

bool rfCmdEnabled = false;
bool calibTxFollowEnabled = true;
volatile bool dmrCalibActive = false;
volatile bool modemRetuneRequested = false;

__attribute__((weak)) bool profileNext() { return false; }

// ---- CW text ----
static portMUX_TYPE cwMux = portMUX_INITIALIZER_UNLOCKED;
static char cwText[40] = "";

void cwidSendText(const String &text) {
  String t = text;
  t.toUpperCase();                                   // the modem only knows upper case
  portENTER_CRITICAL(&cwMux);
  strlcpy(cwText, t.c_str(), sizeof(cwText));
  portEXIT_CRITICAL(&cwMux);
  cwidTestRequested = true;                          // same path as "Send CW ID"
}

bool cwidTakeText(String &out) {
  char buf[sizeof(cwText)];
  portENTER_CRITICAL(&cwMux);
  strlcpy(buf, cwText, sizeof(buf));
  cwText[0] = 0;
  portEXIT_CRITICAL(&cwMux);
  if (!buf[0]) return false;
  out = buf;
  return true;
}

// ---- Remote commands ----
const char *rfCmdName(uint32_t cmd) {
  switch (cmd) {
    case RFCMD_RESTART:   return "restart";
    case RFCMD_PROFILE:   return "next profile";
    case RFCMD_RECONNECT: return "reconnect";
    case RFCMD_CW_IP:     return "IP address in CW";
    case RFCMD_SINGLE_TG: return "one TG at a time";
    default:              return "?";
  }
}

static void notify(const char *line1, const char *line2, uint32_t ms) {
#if BOARD_HAS_TFT
  tftNotify(TFT_N("REMOTE COMMAND"), line1, line2, ms);
#else
  (void)line1; (void)line2; (void)ms;
#endif
}

static String currentIp() {
  if (WiFi.status() == WL_CONNECTED) return WiFi.localIP().toString();
  if (ethConnected) return ETH.localIP().toString();
  if (WiFi.getMode() & WIFI_MODE_AP) return WiFi.softAPIP().toString();
  return "";
}

static void runCommand(uint32_t cmd) {
  extern void saveSettings();
  addLogMessage("[RFCMD] Command " + String(cmd) + " (" + rfCmdName(cmd) + ") from your radio");
  publishMqtt(mqttDmrTaskTopic.c_str(),
              ("{\"event\":\"rf_command\",\"id\":" + String(cmd) + ",\"command\":\"" + rfCmdName(cmd) + "\"}").c_str());
  switch (cmd) {
    case RFCMD_RESTART:
      notify(TFT_N("Restarting"), TFT_N("asked by your radio"), 4000);
      vTaskDelay(pdMS_TO_TICKS(3000));               // the radio unkeys, the message is seen
      ESP.restart();
      break;
    case RFCMD_PROFILE:
      if (profileNext()) notify(TFT_N("Next profile"), "", 3000);
      else { notify(TFT_N("No profiles"), "", 3000); addLogMessage("[RFCMD] No profiles in this firmware"); }
      break;
    case RFCMD_RECONNECT:
      dmrLoggedIn = false;
      dmrState = DMR_STATE::DISCONNECTED;
      notify(TFT_N("Reconnecting"), TFT_N("to the DMR network"), 3000);
      break;
    case RFCMD_CW_IP: {
      char text[24];
      if (!rfCmdCwIpText(currentIp().c_str(), text, sizeof(text))) {
        notify(TFT_N("No IP address"), "", 3000);
        addLogMessage("[RFCMD] No IP address to send");
        break;
      }
      notify(TFT_N("IP address in CW"), text, 5000);
      addLogMessage(String("[RFCMD] Sending the IP address in CW: ") + text);
      extern String userCallsign;
      String cs = userCallsign;
      cs.trim();
      cwidSendText(cs.length() ? cs + " " + text : String(text));   // callsign first: a proper ID
      break;
    }
    case RFCMD_SINGLE_TG:
      dmrSingleTg = !dmrSingleTg;
      saveSettings();
      notify(TFT_N("One TG at a time"), dmrSingleTg ? TFT_N("on") : TFT_N("off"), 3000);
      addLogMessage(String("[RFCMD] One TG at a time ") + (dmrSingleTg ? "on" : "off"));
      break;
  }
}

static QueueHandle_t rfCmdQueue = nullptr;

static void rfCmdTask(void *) {
  uint32_t cmd;
  for (;;) {
    if (xQueueReceive(rfCmdQueue, &cmd, portMAX_DELAY) == pdTRUE) runCommand(cmd);
  }
}

bool rfCmdPost(uint32_t cmd) {
  if (!rfCmdQueue) {                                 // first command: start the worker (only the DMR task posts)
    rfCmdQueue = xQueueCreate(4, sizeof(uint32_t));
    if (!rfCmdQueue) return false;
    if (xTaskCreatePinnedToCore(rfCmdTask, "rfcmd", 4096, nullptr, 1, nullptr, 1) != pdPASS) return false;
  }
  return xQueueSend(rfCmdQueue, &cmd, 0) == pdTRUE;
}
