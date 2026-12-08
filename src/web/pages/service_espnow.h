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
 * service_espnow.h - ESP-NOW / UniversalMesh Configuration Page
 *
 * Three cards:
 *   1. Sender       — enable coordinator mode, debug log
 *   2. Mesh Status  — live coordinator/node status dots (polls /api/espnow-peer-status)
 *   3. Modes        — per-protocol forwarding toggles (DMR, POCSAG)
 *
 * No MAC address inputs — UniversalMesh auto-discovers peers via PING/PONG.
 * Receiver mode is automatic: selecting ESP-NOW as the DMR server source
 * (in DMR settings) makes this device act as a node — no separate flag needed.
 */

#ifndef WEB_SERVICE_ESPNOW_H
#define WEB_SERVICE_ESPNOW_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern bool   espnowSenderEnabled;
extern bool   espnowDebug;
extern bool   espnowDmrEnabled;
extern bool   espnowPocsagEnabled;

String getServiceEspnowPageHTML()
{
  HtmlOut html;
  html.reserve(28000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>ESP-NOW Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-espnow");

  html += "<div class='container'>"
          "<h1>ESP-NOW / UniversalMesh</h1>"
          "<p>Bridge DMR and POCSAG frames to nearby ESP32 nodes over ESP-NOW. "
          "Nodes are discovered automatically via mesh PING/PONG — no MAC addresses to configure.</p>"
          "<div class='admin-grid'>";

  // ── Card 1: Sender / Coordinator ─────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Sender</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>When enabled, this device acts as the mesh <strong>coordinator</strong> and forwards frames to all discovered nodes. WiFi must be up.</p>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable Sender:</span>";
  html += "<label class='switch'><input type='checkbox' id='en-sender'" + String(espnowSenderEnabled ? " checked" : "") + " onchange='syncSender()'><span class='slider'></span></label>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Debug Logging:</span>";
  html += "<label class='switch'><input type='checkbox' id='en-debug'" + String(espnowDebug ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<p style='font-size:0.82em;color:#888;margin-top:4px;'>Logs node announce messages. Disable unless debugging.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveSender()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetSender()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // ── Card 2: Mesh Status ───────────────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Mesh Status</h3>";
  if (espnowSenderEnabled) {
    html += "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Coordinator mode: nodes that have announced themselves. Green = seen within 2 min.</p>";
  } else {
    html += "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Node mode: coordinator connection. Green = coordinator seen within 2 min. Orange = searching.</p>";
  }
  for (int i = 0; i < 6; i++) {
    html += "<div class='metric'>";
    html += "<span id='dot-" + String(i) + "' title='Loading...' style='display:inline-block;width:10px;height:10px;border-radius:50%;background:#ccc;margin-right:8px;vertical-align:middle;cursor:default;'></span>";
    html += "<span id='mac-label-" + String(i) + "' style='font-family:monospace;font-size:0.88em;color:#555;'>&mdash;</span>";
    html += "</div>";
  }
  html += "<p style='font-size:0.8em;color:#aaa;margin-top:8px;'>Refreshes every 5 s.</p>"
          "</div>";

  // ── Card 3: Protocol Modes ────────────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Protocol Modes</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Choose which protocol frames are forwarded. Sender must be enabled.</p>"
          "<div class='metric'>"
          "<span class='metric-label'>Forward DMR:</span>";
  html += "<label class='switch'><input type='checkbox' id='en-dmr'" + String(espnowDmrEnabled ? " checked" : "") + " onchange='syncModes()'><span class='slider'></span></label>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Forward POCSAG:</span>";
  html += "<label class='switch'><input type='checkbox' id='en-pocsag'" + String(espnowPocsagEnabled ? " checked" : "") + " onchange='syncModes()'><span class='slider'></span></label>";
  html += "</div>"
          "<p style='font-size:0.82em;color:#888;margin-top:4px;'>Note: POCSAG messages over 58 chars are truncated by the 64-byte mesh payload limit.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveModes()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetModes()'>Reset to Default</button>"
          "</div>"
          "</div>";

  html += "</div>"; // close admin-grid

  html += "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> Sender and Mode settings take effect at next boot. "
          "To use this device as a receiver node, select <em>ESP-NOW</em> as the DMR server source in DMR settings — "
          "it will automatically find the coordinator via mesh PING."
          "</div>";

  // ── JavaScript ────────────────────────────────────────────────────────────
  html += "<script src='/js/service-espnow-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/service-espnow-1.js

  html += "</div>"; // close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_ESPNOW_H
