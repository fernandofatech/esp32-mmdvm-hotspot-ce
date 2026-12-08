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
 * Service WireGuard Page
 * WireGuard VPN configuration and status
 */

#ifndef WEB_SERVICE_WIREGUARD_H
#define WEB_SERVICE_WIREGUARD_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

// External references to runtime WireGuard settings
extern bool wgEnabled;
extern String wgLocalIp;
extern String wgPrivateKey;
extern String wgPublicKey;
extern String wgEndpoint;
extern String wgDns;
extern String wgAllowedIps;
extern uint16_t wgEndpointPort;
extern bool wireguardConnected;

String getServiceWireguardPageHTML()
{
  HtmlOut html;
  html.reserve(38000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>WireGuard VPN</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-wireguard");

  html += "<div class='container'>"
          "<h1>WireGuard VPN</h1>"
          "<p>Configure WireGuard VPN tunnel to securely connect this hotspot to your network</p>";

  html += "<div class='admin-grid'>";

  // Card 1: WireGuard Status & Enable
  html += "<div class='card'>"
          "<h3>WireGuard Service</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable WireGuard:</span>";
  html += "<label class='switch'><input type='checkbox' id='wg-enabled'" + String(wgEnabled ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<div class='metric'><span class='metric-label'>Status:</span><span class='metric-value'>";
  if (!wgEnabled)
    html += "Disabled";
  else if (wireguardConnected)
    html += "<span style='color:var(--success-color,#28a745);'>Connected</span>";
  else
    html += "<span style='color:var(--warning-color,#ffc107);'>Connecting...</span>";
  html += "</span></div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveWgService()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetWgService()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 2: WireGuard Configuration
  html += "<div class='card'>"
          "<h3>Tunnel Configuration</h3>"
          "<form onsubmit=\"return false;\">"
          "<div class='metric'>"
          "<span class='metric-label'>Local IP:</span>";
  html += "<input type='text' id='wg-local-ip' value='" + htmlEscape(wgLocalIp) + "' placeholder='10.0.0.2' style='width: 140px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Private Key:</span>";
  html += "<input type='password' id='wg-private-key' value='" + htmlEscape(wgPrivateKey) + "' placeholder='Base64 private key' style='width: 140px; padding-right: 8px;' autocomplete='off'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Peer Public Key:</span>";
  html += "<input type='password' id='wg-public-key' value='" + htmlEscape(wgPublicKey) + "' placeholder='Base64 private key' style='width: 140px; padding-right: 8px;' autocomplete='off'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Endpoint:</span>";
  html += "<input type='text' id='wg-endpoint' value='" + htmlEscape(wgEndpoint) + "' placeholder='vpn.example.com' style='width: 140px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Endpoint Port:</span>";
  html += "<input type='text' id='wg-endpoint-port' value='" + String(wgEndpointPort) + "' placeholder='51820' style='width: 140px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>DNS Server:</span>";
  html += "<input type='text' id='wg-dns' value='" + htmlEscape(wgDns) + "' placeholder='10.0.0.1' style='width: 140px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Allowed IPs:</span>";
  html += "<input type='text' id='wg-allowed-ips' value='" + htmlEscape(wgAllowedIps) + "' placeholder='0.0.0.0/0' style='width: 140px; padding-right: 8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>WireGuard requires NTP time sync to be enabled for the handshake</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' type='button' onclick='saveWgConfig()'>Save</button>"
          "<button class='btn btn-danger' type='button' onclick='resetWgConfig()'>Reset to Default</button>"
          "</div>"
          "</form>"
          "</div>";

  html += "</div>"; // Close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllWgSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> WireGuard requires a reboot to apply changes. Use <b>Save All &amp; Reboot</b> to save both cards at once, or use the individual Save buttons on each card."
          "</div>";

  // JavaScript functions
  html += "<script src='/js/service-wireguard-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/service-wireguard-1.js

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_WIREGUARD_H
