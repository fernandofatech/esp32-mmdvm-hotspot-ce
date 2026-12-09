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
 * System Network Page
 * Network, Ethernet, Time/NTP, and Web Security settings.
 */

#ifndef WEB_SYSTEM_NETWORK_H
#define WEB_SYSTEM_NETWORK_H

#include <Arduino.h>
#include "src/boards/board.h"
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/timezones.h"
#include "src/web/include/utils.h"

// --- Network ---
extern bool dnsFallbackEnabled;
extern String dnsFallbackIp;
extern String mdnsHostname;
extern bool mdnsEnabled;

// --- Ethernet ---
extern int ethAddr;
extern int ethConnectTimeout;
extern int ethCsPin;
extern bool ethDebug;
extern bool ethEnabled;
extern int ethIntPin;
extern int ethMisoPin;
extern int ethMosiPin;
extern int ethRstPin;
extern int ethSclkPin;

// --- Time/NTP ---
extern int32_t ntpDaylightOffsetSec;
extern int32_t ntpGmtOffsetSec;
extern bool ntpEnabled;
extern String ntpServer;
extern uint32_t ntpSyncIntervalMs;
extern String ntpTimezone;

// --- Web Auth ---
extern bool webEnabled;
extern String webUsername;
extern String webPassword;
extern uint16_t webServerPort;

String getSystemNetworkPageHTML()
{
  HtmlOut html;
  html.reserve(49000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Network Settings</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-network");

  html += "<div class='container'>"
          "<h1>Network Settings</h1>";
#if BOARD_HAS_TFT
  html += "<p>Configure network discovery, time synchronisation, and web security</p>";
#else
  html += "<p>Configure network discovery, Ethernet, time synchronisation, and web security</p>";
#endif

  html += "<div class='admin-grid'>";

  // Card 1: Network Settings
  html += "<div class='card'>"
          "<h3>Network Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>mDNS Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='mdns-enabled' " + String(mdnsEnabled ? "checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>mDNS Hostname:</span>";
  html += "<input type='text' id='hostname' value='" + htmlEscape(mdnsHostname) + "' maxlength='32' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>DNS Fallback Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='dns-fallback-enabled'" + String(dnsFallbackEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Fallback DNS IP:</span>";
  html += "<input type='text' id='dns-fallback-ip' value='" + htmlEscape(dnsFallbackIp) + "' placeholder='8.8.8.8' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>mDNS enables network discovery. DNS fallback is used if primary fails.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveNetworkSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetNetworkSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 2: Time Settings
  html += "<div class='card'>"
          "<h3>Time Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>NTP Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='ntp-enabled'" + String(ntpEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>NTP Server:</span>";
  html += "<input type='text' id='ntp-server' list='ntp-servers' value='" + htmlEscape(ntpServer) + "' style='width: 120px; padding-right: 8px;'>";
  html += "<datalist id='ntp-servers'><option value='pool.ntp.org'><option value='time.google.com'>"
          "<option value='time.cloudflare.com'><option value='time.windows.com'><option value='a.st1.ntp.br'>"
          "<option value='ntp.time.nl'></datalist>";
  html += "</div>";
  // Time zone: POSIX rules, summer time switches by itself. "Custom" shows the offset fields.
  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Time zone:</span>";
  html += "<select id='ntp-tz' onchange='tzChanged()' style='max-width:60%;'>" + timeZoneOptions(ntpTimezone) + "</select>";
  html += "</div>";
  html += "<div id='ntp-custom' style='display:" + String(ntpTimezone.length() ? "none" : "block") + "'>";
  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>GMT Offset (s):</span>";
  html += "<input type='text' id='ntp-gmt' value='" + String(ntpGmtOffsetSec) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>DST Offset (s):</span>";
  html += "<input type='text' id='ntp-dst' value='" + String(ntpDaylightOffsetSec) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>";
  html += "</div>"; // ntp-custom
  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Sync Interval (ms):</span>";
  html += "<input type='text' id='ntp-sync' value='" + String(ntpSyncIntervalMs) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>";
  html += "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Pick your time zone: summer time switches by itself. "
          "pool.ntp.org finds a time server near you. Custom: GMT offset in seconds, e.g. -10800 = UTC-3.</p>";
  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveTimeSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetTimeSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 3: Web Security
  html += "<div class='card'>"
          "<h3>Web Security</h3>"
          "<p>Authentication and access control</p>"
          "<form onsubmit='return false;'>"
          "<div class='metric'>"
          "<span class='metric-label'>Web Auth Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='web-auth-enabled'" + String(webEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Web Port:</span>";
  html += "<input type='text' id='web-port' value='" + String(webServerPort) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Username:</span>";
  html += "<input type='text' id='web-username' value='" + htmlEscape(webUsername) + "' maxlength='32' style='width: 120px; padding-right: 8px;' autocomplete='username'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Password:</span>";
  html += "<input type='password' id='web-password' value='" + htmlEscape(webPassword) + "' maxlength='64' style='width: 104px; padding-right: 24px;' autocomplete='current-password'>";
  html += "<span id='web-password-eye' style=\"position:absolute; right:8px; top:50%; transform:translateY(-50%); cursor:pointer;\" onclick=\"togglePasswordVisibility('web-password', this)\"><svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg></span>"
          "</div>"
          "</form>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Web server port and credentials for web interface access.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveSecuritySettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetSecuritySettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 4: Ethernet Settings (TFT boards have no Ethernet chip; only the LilyGO T-ETH-Elite has a W5500.
  // The card stays in the page, hidden, so "Save All" keeps working.)
#if BOARD_HAS_TFT
  html += "<div class='card' style='display:none;'>";
#else
  html += "<div class='card'>";
#endif
  html += "<h3>Ethernet Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Ethernet Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='eth-enabled'" + String(ethEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Ethernet Debug:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='eth-debug'" + String(ethDebug ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<details style='margin-top:10px;'>"
          "<summary style='cursor:pointer;color:var(--link-color);font-size:0.9em;'>Advanced Pin Configuration</summary>"
          "<div style='margin-top:8px;'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH MISO Pin:</span>";
  html += "<input type='text' id='eth-miso' value='" + String(ethMisoPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH MOSI Pin:</span>";
  html += "<input type='text' id='eth-mosi' value='" + String(ethMosiPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH SCLK Pin:</span>";
  html += "<input type='text' id='eth-sclk' value='" + String(ethSclkPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH CS Pin:</span>";
  html += "<input type='text' id='eth-cs' value='" + String(ethCsPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH INT Pin:</span>";
  html += "<input type='text' id='eth-int' value='" + String(ethIntPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH RST Pin:</span>";
  html += "<input type='text' id='eth-rst' value='" + String(ethRstPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>ETH Address:</span>";
  html += "<input type='text' id='eth-addr' value='" + String(ethAddr) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Connect Timeout:</span>";
  html += "<input type='text' id='eth-conn-timeout' value='" + String(ethConnectTimeout) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "</div>"
          "</details>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Configure Ethernet (W5500) SPI interface pins and settings.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveEthSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetEthSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";


  // Card: anonymous statistics (system_telemetry.h). Saves on each switch, no reboot.
  {
    extern bool telemetryEnabled, telemetryMap;
    html += "<div class='card'><h3>Statistics and map</h3>"
            "<div class='metric'><span class='metric-label'>Send anonymous statistics:</span><label class='switch'>"
            "<input type='checkbox' id='tel-on' onchange='telSave()'" + String(telemetryEnabled ? " checked" : "") + ">"
            "<span class='slider'></span></label></div>"
            "<div class='metric'><span class='metric-label'>Show on the map (callsign + location ~10 km):</span><label class='switch'>"
            "<input type='checkbox' id='tel-map' onchange='telSave()'" + String(telemetryMap ? " checked" : "") + ">"
            "<span class='slider'></span></label></div>"
            "<p style='font-size:0.85em;color:#666;margin-top:10px;'>A minute after it starts and then every 6 hours the hotspot tells "
            "<a href='https://hotspot.moretes.com/map/' target='_blank'>hotspot.moretes.com</a> that it is running: a random ID, "
            "version, board, voice mode, network name, Wi-Fi signal and error counters. From the internet connection the server keeps "
            "only the country, city and provider, and the community map shows one anonymous dot per city, with how many installs and "
            "updates each version had. The IP address, DMR ID, Wi-Fi names and passwords are never sent or kept; the callsign and a location "
            "rounded to ~10 km only with <b>Show on the map</b> on. Turning statistics off deletes this hotspot's record. "
            "The console command <code>telemetry</code> prints exactly what is sent. "
            "<a href='https://hotspot.moretes.com/privacy/' target='_blank'>Privacy</a></p>"
            "<span id='tel-msg' style='font-size:0.85em'></span></div>"
            "<script>function telSave(){var b=new URLSearchParams();b.set('on',document.getElementById('tel-on').checked?'1':'0');"
            "b.set('map',document.getElementById('tel-map').checked?'1':'0');fetch('/api/telemetry',{method:'POST',body:b})"
            ".then(function(r){document.getElementById('tel-msg').textContent=r.ok?'Saved':'Error';});}</script>";
  }

  html += "</div>"; // close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllNetworkSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> All network settings require a reboot to take effect. Use <b>Save All &amp; Reboot</b> to save all cards at once, or use the individual Save buttons on each card."
          "</div>";

  // JavaScript
  html += "<script src='/js/system-network-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/system-network-1.js

  html += "</div>"; // close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_NETWORK_H
