#include "../include/web_assets.h"
#include "../include/html_out.h"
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
 * System MQTT Page
 * MQTT configuration and status
 */

#ifndef WEB_SERVICE_MQTT_H
#define WEB_SERVICE_MQTT_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

// External references to runtime MQTT settings
extern bool mqttEnabled;
extern String mqttBroker;
extern uint16_t mqttPort;
extern String mqttUser;
extern String mqttPassword;
extern String mqttStatusTopic;
extern String mqttLogsTopic;
extern String mqttHardwareTopic;
extern String mqttSubscribeTopic;
extern uint16_t mqttSendHardwareInfo;
extern bool mqttHardwareInfoLog;
String getServiceMqttPageHTML()
{
  HtmlOut html;
  html.reserve(45000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>MQTT Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-mqtt");

  html += "<div class='container'>"
          "<h1>MQTT Configuration</h1>"
          "<p>Configure MQTT broker connection and topic settings</p>";

  html += "<div class='admin-grid'>";

  // Card 1: MQTT Enable/Disable
  html += "<div class='card'>"
          "<h3>MQTT Service</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable MQTT:</span>";
  html += "<label class='switch'><input type='checkbox' id='mqtt-enabled'" + String(mqttEnabled ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>";
  html += "<div class='metric'><span class='metric-label'>Current Status:</span><span class='metric-value'>" + String(mqttEnabled ? "Enabled" : "Disabled") + "</span></div>";
  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveMqttService()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetMqttService()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 2: Broker Settings
  html += "<div class='card'>"
          "<h3>Broker Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Broker Address:</span>";
  html += "<input type='text' id='mqtt-broker' value='" + htmlEscape(mqttBroker) + "' placeholder='mqtt.example.com' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Port:</span>";
  html += "<input type='text' id='mqtt-port' value='" + String(mqttPort) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Default: 1883 (MQTT), 8883 (MQTT over TLS)</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveMqttBroker()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetMqttBroker()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 3: Authentication
  html += "<div class='card'>"
          "<h3>Authentication</h3>"
          "<form onsubmit=\"return false;\">"
          "<div class='metric'>"
          "<span class='metric-label'>Username:</span>";
  html += "<input type='text' id='mqtt-user' value='" + htmlEscape(mqttUser) + "' placeholder='username' style='width: 120px; padding-right: 8px;' autocomplete='username'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Password:</span>";
  html += "<input type='password' id='mqtt-pass' value='" + htmlEscape(mqttPassword) + "' placeholder='password' style='width: 120px; padding-right: 8px;' autocomplete='current-password'>";
  html += "</div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' type='button' onclick='saveMqttAuth()'>Save</button>"
          "<button class='btn btn-danger' type='button' onclick='resetMqttAuth()'>Reset to Default</button>"
          "</div>"
          "</form>"
          "</div>";

  // Card 4: Topics Configuration
  html += "<div class='card'>"
          "<h3>Topics Configuration</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Status Topic:</span>";
  html += "<input type='text' id='mqtt-topic-status' value='" + htmlEscape(mqttStatusTopic) + "' placeholder='mmdvm/status' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Logs Topic:</span>";
  html += "<input type='text' id='mqtt-topic-logs' value='" + htmlEscape(mqttLogsTopic) + "' placeholder='mmdvm/logs' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Hardware Topic:</span>";
  html += "<input type='text' id='mqtt-topic-hw' value='" + htmlEscape(mqttHardwareTopic) + "' placeholder='mmdvm/hardware' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Subscribe Topic:</span>";
  html += "<input type='text' id='mqtt-topic-sub' value='" + htmlEscape(mqttSubscribeTopic) + "' placeholder='mmdvm/command' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveMqttTopics()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetMqttTopics()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 5: Advanced Settings
  html += "<div class='card'>"
          "<h3>Advanced Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>HW Info Interval (s):</span>";
  html += "<input type='text' id='mqtt-hw-interval' value='" + String(mqttSendHardwareInfo) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Log MQTT Info to Serial:</span>";
  html += "<label class='switch'><input type='checkbox' id='mqtt-hw-log'" + String(mqttHardwareInfoLog ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>When disabled, reduces serial log spam</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveMqttAdvanced()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetMqttAdvanced()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 6: Command Token
  html += "<div class='card'>"
          "<h3>Command Token</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Token required in MQTT commands. Leave empty to disable token check.</p>"
          "<div class='metric'>"
          "<span class='metric-label'>Token:</span>"
          "<input type='text' id='mqtt-cmd-token' value='' placeholder='(none)' style='width:160px;padding-right:8px;font-family:monospace;' readonly>"
          "</div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-primary' onclick='generateMqttToken()'>Generate</button>"
          "<button class='btn btn-success' onclick='saveMqttToken()'>Save</button>"
          "</div>"
          "</div>";

  html += "</div>"; // Close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllMqttSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> MQTT requires a reboot to apply changes. Use <b>Save All &amp; Reboot</b> to save all cards at once, or use the individual Save buttons on each card. The Command Token card saves live without a reboot."
          "</div>";

  // JavaScript functions
  html += "<script src='/js/service-mqtt-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/service-mqtt-1.js

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_MQTT_H
