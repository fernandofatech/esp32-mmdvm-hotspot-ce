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
 * Main Web Page HTML
 * Separate HTML content for easier maintenance and adding more pages
 */

#ifndef WEB_MAIN_H
#define WEB_MAIN_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "src/web/include/country_codes.h"

// Generate the main page HTML
String getMainPageHTML(int requestCount, float cpuUsage, uint32_t heapSize)
{
  extern String userCallsign;
  extern bool modePocsagEnabled;
  extern bool dapnetEnabled;
  extern bool modeDmrEnabled, modeDstarEnabled, modeYsfEnabled;
  extern bool modeP25Enabled, modeNxdnEnabled;
  bool anyVoiceModeEnabled = modeDmrEnabled || modeDstarEnabled || modeYsfEnabled || modeP25Enabled || modeNxdnEnabled;
  extern String hotspotLocation;
  extern uint8_t userDmrSsid;
  // Which hotspot this is: "PU2TQF (02) - Shack". ESSID only when set, Location only when filled in (it also
  // goes to the DMR master at login). The host name was the same on every hotspot (idea by PD2EMC, 67493e7).
  String station = userCallsign;
  if (userDmrSsid > 0) station += " (" + String(userDmrSsid < 10 ? "0" : "") + String(userDmrSsid) + ")";
  String loc = hotspotLocation;
  loc.trim();
  if (loc.length()) station += " - " + loc;
  String stationJs;                                      // the same text for a JS '...' string
  for (size_t i = 0; i < station.length(); i++) {
    char c = station[i];
    if (c == '\\' || c == '\'') { stationJs += '\\'; stationJs += c; }
    else if (c == '<') stationJs += "\\x3c";
    else if ((uint8_t)c >= 0x20) stationJs += c;
  }
  HtmlOut html;
  html.reserve(59000);
  html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>" + htmlEscape(station) + "</title>";

  // Add shared styles
  html += getSharedStyles();

  // Page-specific styles
  html += "<style>"
          ".hero{text-align:center;padding:30px 20px 20px 20px}"
          ".hero h1{font-size:2.5em;margin-bottom:20px;color:var(--text-primary)}"
          ".hero p{font-size:1.2em;color:var(--text-secondary);margin-bottom:40px}"
          ".feature{background:var(--bg-secondary);padding:30px;border-radius:10px;border:1px solid var(--border-color)}"
          ".feature h3{color:var(--text-primary);margin-top:0}"
          ".feature p{color:var(--text-secondary)}"
          "</style>"
          "</head><body>";

  html += getNavigation("home");

  html += "<div class='container'>"
          "<div class='hero'>";
  html += "<h1>" + htmlEscape(station) + "</h1>";

  // Page for N0CALL with no callsign set up yet
  if (userCallsign == "N0CALL") {
    html += "<p style='color:var(--text-secondary);margin-bottom:0;'>Multi-mode digital voice hotspot</p>";
    html += "</div>"; // end hero
    html += "<div style='display:flex;flex-direction:column;gap:20px;margin-bottom:30px;'>"
            "<div class='feature'>"
            "<h3 style='margin-top:0;'>Welcome to ESP32 MMDVM</h3>"
            "<p style='color:var(--text-secondary);margin-bottom:16px;'>This is an <strong style='color:var(--text-primary);'>ESP32-based MMDVM hotspot</strong> for amateur radio operators. It connects your station to digital radio networks and amateur paging systems over the internet &mdash; all configured and monitored from this web interface.</p>"
            "<p style='color:var(--text-secondary);font-size:0.85em;font-weight:bold;margin-bottom:8px;letter-spacing:0.05em;text-transform:uppercase;'>Digital Voice &amp; Paging</p>"
            "<div style='display:flex;flex-direction:column;gap:8px;margin-bottom:16px;'>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>DMR &mdash; Digital Mobile Radio</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Connect to worldwide talkgroups via BrandMeister or DMR+ networks. Talk to amateur radio operators around the globe with your DMR radio.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>DAPNET &mdash; Decentralised Amateur Paging Network</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Receive paging messages from the DAPNET network, used by amateur radio operators and emergency services across Europe and beyond.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>POCSAG &mdash; RF Pager Transmitter</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Transmit DAPNET messages over the air via POCSAG to compatible pager receivers in your area &mdash; turning this hotspot into a local POCSAG transmitter (with API support, no DAPNET needed).</span></div></div>"
            "</div>"
            "<p style='color:var(--text-secondary);font-size:0.85em;font-weight:bold;margin-bottom:8px;letter-spacing:0.05em;text-transform:uppercase;'>Connectivity &amp; Integration</p>"
            "<div style='display:flex;flex-direction:column;gap:8px;margin-bottom:16px;'>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>MQTT</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Publish DMR activity, POCSAG messages, and system events to any MQTT broker. Integrate with Home Assistant, Node-RED, or your own automation.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>WireGuard VPN</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Built-in WireGuard client. Securely connect your hotspot to a private network or access it remotely without port forwarding.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>WiFi &amp; Ethernet</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Connect via WiFi or wired Ethernet. Supports mDNS for easy local hostname access.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>OLED Display</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Optional OLED screen shows live call info, callsign, and system status. Preview the display in real time from this web interface.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>SD Card &mdash; DMR User Database</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Store the full DMR user database on a microSD card for fast local callsign lookups. Users are resolved from an in-memory cache first, then from the SD card, with a fallback to RadioID.net for any missing entries.</span></div></div>"
            "</div>"
            "<p style='color:var(--text-secondary);font-size:0.85em;font-weight:bold;margin-bottom:8px;letter-spacing:0.05em;text-transform:uppercase;'>Firmware Updates</p>"
            "<div style='display:flex;flex-direction:column;gap:8px;margin-bottom:4px;'>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>ESP32 OTA &mdash; Over-the-Air Updates</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Update the ESP32 firmware directly from this web interface or via Arduino IDE OTA &mdash; no USB cable, no disassembly needed.</span></div></div>"
            "<div style='display:flex;gap:12px;align-items:flex-start;'><span style='color:#28a745;font-size:1.1em;flex-shrink:0;'>&#9679;</span><div><strong style='color:var(--text-primary);'>Modem Firmware OTA</strong><br><span style='color:var(--text-secondary);font-size:0.9em;'>Flash the MMDVM modem firmware over the air directly from the web interface, keeping your modem up to date without any tools.</span></div></div>"
            "</div>"
            "</div>"
            "<div class='feature'>"
            "<h3 style='margin-top:0;color:#dc3545;'>&#9888; First-time Setup</h3>"
            "<p style='color:var(--text-secondary);margin-bottom:16px;'>Enter your callsign and DMR ID to get started. All other settings can be configured from the menu afterwards.</p>"
            "<div style='display:flex;flex-direction:column;gap:12px;max-width:320px;'>"
            "<div><label style='display:block;font-size:0.85em;color:var(--text-secondary);margin-bottom:4px;'>Callsign</label>"
            "<input id='setup-callsign' type='text' maxlength='10' placeholder='e.g. N0CALL' style='width:100%;box-sizing:border-box;background:var(--bg-primary);color:var(--text-primary);border:1px solid var(--border-color);border-radius:6px;padding:8px 10px;font-size:1em;text-transform:uppercase;'></div>"
            "<div><label style='display:block;font-size:0.85em;color:var(--text-secondary);margin-bottom:4px;'>DMR ID</label>"
            "<input id='setup-dmrid' type='number' min='1' max='9999999' placeholder='e.g. 1234567' style='width:100%;box-sizing:border-box;background:var(--bg-primary);color:var(--text-primary);border:1px solid var(--border-color);border-radius:6px;padding:8px 10px;font-size:1em;'></div>"
            "<div id='setup-msg' style='font-size:0.85em;min-height:1.2em;'></div>"
            "<button onclick='saveSetup()' style='background:#28a745;color:#fff;border:none;border-radius:6px;padding:10px 20px;font-size:1em;font-weight:bold;cursor:pointer;width:fit-content;'>Save &amp; Continue &#8594;</button>"
            "</div></div>";
    html += "</div>"; // end setup cards
    html += "<script src='/js/main-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/main-1.js
  } else {
    html += "</div>"; // end hero

    html += "<div style='display:flex;flex-direction:column;gap:20px;margin-bottom:30px;'>";
  //
  // Page after callsign is configured - stacked cards section
  // Stacked cards section
  if (anyVoiceModeEnabled) {
    // Card 1: On Air
    html += "<div class='feature' id='onair-card' style='transition:box-shadow 0.4s,border-color 0.4s;'>"
            "<div style='display:flex;align-items:center;margin-bottom:16px;'>"
            "<div style='flex:1;'><a href='/live' title='Full screen page for a tablet or phone' style='font-size:0.85em;color:var(--text-secondary);text-decoration:none;'>&#x26F6; Live</a></div>"
            "<div id='onair-badge' style='display:inline-block;padding:6px 20px;border-radius:20px;font-size:1.1em;font-weight:bold;background:#555;color:#fff;'>IDLE</div>"
            "<div style='flex:1;display:flex;justify-content:flex-end;'><span id='onair-timer' style='font-size:1.1em;font-weight:bold;letter-spacing:1px;'></span></div>"
            "</div>"
            "<div id='onair-info' style='display:flex;align-items:center;justify-content:center;gap:10px;flex-wrap:wrap;min-height:2em;'></div>"
            "</div>";

    // Card 2: Last 15 Calls
    html += "<div class='feature'>"
            "<div style='display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;'>"
            "<h3 style='margin:0;'>Last 15 Calls</h3>"
            "<select id='dur-filter' style='background:var(--bg-primary);color:var(--text-secondary);border:1px solid var(--border-color);border-radius:6px;padding:3px 8px;font-size:0.8em;cursor:pointer;'>"
            "<option value='0'>All</option>"
            "<option value='1'>&gt; 1s</option>"
            "<option value='2'>&gt; 2s</option>"
            "<option value='3'>&gt; 3s</option>"
            "<option value='4'>&gt; 4s</option>"
            "<option value='5'>&gt; 5s</option>"
            "</select>"
            "</div>"
            "<div style='overflow-x:auto;'>"
            "<table style='width:100%;border-collapse:collapse;font-size:0.85em;'>"
            "<thead><tr style='border-bottom:1px solid var(--border-color);'>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Time</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Dur.</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);' title='Bit error rate (AMBE errors, as MMDVMHost)'>BER</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);' title='Network calls: voice packets that did not arrive'>Loss</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Callsign</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>TG</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Name</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>City</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Country</th>"
            "</tr></thead>"
            "<tbody id='call-history-body'><tr><td colspan='9' style='padding:8px 6px;color:var(--text-secondary);'>Loading...</td></tr></tbody>"
            "</table></div></div>";
  } else if (!dapnetEnabled && !modePocsagEnabled) {
    // No voice mode, no DAPNET, no POCSAG — nothing else will render below, show the notice
    html += "<div class='feature' style='text-align:center;padding:30px 20px;'>"
            "<div style='font-size:2.4em;margin-bottom:12px;'>&#128263;</div>"
            "<h3 style='margin-top:0;color:var(--text-secondary);'>No Mode Enabled</h3>"
            "<p style='color:var(--text-secondary);margin-bottom:20px;'>Enable at least one digital voice mode &mdash; DMR, D-STAR, YSF, P25, or NXDN &mdash; or POCSAG / DAPNET to see live activity here.</p>"
            "<button onclick=\"setTimeout(function(){document.getElementById('menuDropdown').classList.add('active');var s=document.querySelectorAll('.dropdown-submenu');s.forEach(function(e){e.classList.remove('active');});for(var i=0;i<s.length;i++){var sp=s[i].querySelector('span');if(sp&&sp.textContent.indexOf('Mode')>=0){s[i].classList.add('active');break;}}},0)\" style='padding:8px 22px;background:#007bff;color:#fff;border:none;border-radius:6px;font-size:0.95em;cursor:pointer;'>Go to Mode Settings</button>"
            "</div>";
  }

  if (modePocsagEnabled) {
    // Card 3: Last Received DAPNET Messages (only if DAPNET client is enabled)
    if (dapnetEnabled) {
    html += "<div class='feature'>"
            "<div style='display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;'>"
            "<h3 style='margin:0;'>Last Received DAPNET</h3>"
            "<span id='dapnet-hist-count' style='font-size:0.8em;color:var(--text-secondary);'></span>"
            "</div>"
            "<div style='overflow-x:auto;'>"
            "<table style='width:100%;border-collapse:collapse;font-size:0.85em;'>"
            "<thead><tr style='border-bottom:1px solid var(--border-color);'>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);white-space:nowrap;'>Time</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>RIC</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Message</th>"
            "</tr></thead>"
            "<tbody id='dapnet-hist-body'><tr><td colspan='3' style='padding:8px 6px;color:var(--text-secondary);'>No messages yet</td></tr></tbody>"
            "</table></div></div>";
    } // end if (dapnetEnabled)

    // Card 4: POCSAG Queue
    html += "<div class='feature'>"
            "<div style='display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;'>"
            "<h3 style='margin:0;'>POCSAG Queue</h3>"
            "<span id='queue-status' style='font-size:0.8em;color:var(--text-secondary);'>0 / 0</span>"
            "</div>"
            "<div style='overflow-x:auto;'>"
            "<table style='width:100%;border-collapse:collapse;font-size:0.85em;'>"
            "<thead><tr style='border-bottom:1px solid var(--border-color);'>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>RIC</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Message</th>"
            "</tr></thead>"
            "<tbody id='pocsag-queue-body'><tr><td colspan='2' style='padding:8px 6px;color:var(--text-secondary);'>Queue empty</td></tr></tbody>"
            "</table></div></div>";

    // Card 4: Last 15 Transmitted POCSAG
    html += "<div class='feature'>"
            "<div style='display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;'>"
            "<h3 style='margin:0;'>Last 15 Transmitted POCSAG</h3>"
            "<span id='pocsag-count' style='font-size:0.8em;color:var(--text-secondary);'></span>"
            "</div>"
            "<div style='overflow-x:auto;'>"
            "<table style='width:100%;border-collapse:collapse;font-size:0.85em;'>"
            "<thead><tr style='border-bottom:1px solid var(--border-color);'>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);white-space:nowrap;'>Time</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>RIC</th>"
            "<th style='text-align:left;padding:4px 6px;color:var(--text-secondary);'>Message</th>"
            "</tr></thead>"
            "<tbody id='pocsag-tx-body'><tr><td colspan='3' style='padding:8px 6px;color:var(--text-secondary);'>No messages yet</td></tr></tbody>"
            "</table></div></div>";
  }

  // Cards 5/6/7: row grid
  html += "<div style='display:grid;grid-template-columns:repeat(auto-fit,minmax(280px,1fr));gap:20px;'>";

#if BOARD_HAS_TFT
  // Card 5: live TFT display (TFT boards)
  html += "<div class='feature'>"
          "<h3 style='margin-top:0;margin-bottom:14px;'>TFT Display</h3>"
          "<div style='display:flex;justify-content:center;'>"
          "<div style='background:#1a1a2e;border-radius:8px;padding:12px;border:2px solid #333;box-shadow:0 4px 15px rgba(0,0,0,0.5);max-width:100%;'>"
          "<canvas id='tft-canvas' width='320' height='170' style='display:block;width:100%;max-width:320px;border-radius:4px;'></canvas>"
          "</div>"
          "</div>";
  // Controls: same as the OLED card (power + 3 brightness steps), also on the device's button 1
  html += "<div style='display:flex;align-items:center;justify-content:center;gap:10px;margin-top:12px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Display power</span>"
          "<label style='position:relative;display:inline-block;width:44px;height:24px;'>"
          "<input type='checkbox' id='tft-power-toggle' style='opacity:0;width:0;height:0;' onchange='toggleTftPower()'>"
          "<span id='tft-power-slider' style='position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background:#555;border-radius:24px;transition:0.3s;'>"
          "<span style='position:absolute;height:18px;width:18px;left:3px;bottom:3px;background:#fff;border-radius:50%;transition:0.3s;display:block;' id='tft-power-knob'></span></span></label>"
          "</div>"
          "<div style='display:flex;align-items:center;justify-content:center;gap:8px;margin-top:10px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Brightness</span>"
          "<button id='tft-br-dim'  onclick='setTftBrightness(\"dim\")'  style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Dim</button>"
          "<button id='tft-br-mid'  onclick='setTftBrightness(\"mid\")'  style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Mid</button>"
          "<button id='tft-br-full' onclick='setTftBrightness(\"full\")' style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Full</button>"
          "</div>"
          "<div style='display:flex;align-items:center;justify-content:center;gap:8px;margin-top:10px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Screen timeout</span>"
          "<select id='tft-timeout' onchange='setTftTimeout(this.value)' style='font-size:0.8em;padding:2px 6px;'>"
          "<option value='0'>Never</option><option value='1'>1 min</option><option value='5'>5 min</option>"
          "<option value='15'>15 min</option><option value='30'>30 min</option><option value='60'>60 min</option></select>"
          "</div>"
          "<div style='display:flex;align-items:center;justify-content:center;gap:8px;margin-top:10px;'>"
          "<label style='font-size:0.85em;color:var(--text-secondary);cursor:pointer;'><input type='checkbox' id='tft-flip' onchange='setTftFlip(this.checked)'> Rotate screen 180&deg;</label>"
          "</div>";
  // Remote control: same as the rotary encoder (turn left / push / turn right)
  html += "<div style='display:flex;align-items:center;justify-content:center;gap:8px;margin-top:10px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Control</span>"
          "<button onclick='tftInput(\"left\")' title='Turn left: previous screen / move up' style='padding:3px 12px;border-radius:6px;border:1px solid #555;cursor:pointer;'>&#9664;</button>"
          "<button onclick='tftInput(\"push\")' title='Push: menu / select' style='padding:3px 12px;border-radius:6px;border:1px solid #555;cursor:pointer;'>&#9679;</button>"
          "<button onclick='tftInput(\"right\")' title='Turn right: next screen / move down' style='padding:3px 12px;border-radius:6px;border:1px solid #555;cursor:pointer;'>&#9654;</button>"
          "<button onclick='tftInput(\"hold\")' title='Hold: back' style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;'>&#8617;</button>"
          "</div>"
          "</div>";

#else
  // Card 5: Virtual OLED Display
  html += "<div class='feature'>"
          "<h3 style='margin-top:0;margin-bottom:14px;'>OLED Display</h3>"
          "<div style='display:flex;justify-content:center;'>"
          "<div style='background:#1a1a2e;border-radius:8px;padding:12px 16px;border:2px solid #333;box-shadow:0 4px 15px rgba(0,0,0,0.5);'>"
          "<canvas id='oled-canvas' width='256' height='128' style='display:block;border-radius:4px;image-rendering:pixelated;'></canvas>"
          "</div>"
          "</div>"
          "<div style='display:flex;align-items:center;justify-content:center;gap:10px;margin-top:12px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Display power</span>"
          "<label style='position:relative;display:inline-block;width:44px;height:24px;'>"
          "<input type='checkbox' id='oled-power-toggle' style='opacity:0;width:0;height:0;' onchange='toggleOledPower(this.checked)'>"
          "<span id='oled-power-slider' style='position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background:#555;border-radius:24px;transition:0.3s;'>"
          "<span style='position:absolute;height:18px;width:18px;left:3px;bottom:3px;background:#fff;border-radius:50%;transition:0.3s;display:block;' id='oled-power-knob'></span></span></label>"
          "</div>"
          "<div style='display:flex;align-items:center;justify-content:center;gap:8px;margin-top:10px;'>"
          "<span style='font-size:0.85em;color:var(--text-secondary);'>Brightness</span>"
          "<button id='oled-br-dim'  onclick='setOledBrightness(\"dim\")'  style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Dim</button>"
          "<button id='oled-br-mid'  onclick='setOledBrightness(\"mid\")'  style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Mid</button>"
          "<button id='oled-br-full' onclick='setOledBrightness(\"full\")' style='padding:3px 10px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.8em;'>Full</button>"
          "</div>"
          "</div>";

#endif
  // Card 6: Mode Status
  // The active mode with its state on top, then the other modes as chips grouped by the radio they are for
  // (as the Cross Modes menu): click + confirm switches. Only one voice mode runs at a time, so a DISABLED
  // badge on every other row was only noise. Idea and code of upstream 4a7b2e8 (PD2EMC).
  html += "<div class='feature'>"
          "<h3 style='margin-top:0;margin-bottom:14px;'>Modes</h3>"
          "<div id='mode-status-active' style='display:flex;flex-direction:column;gap:8px;margin-bottom:12px;'>"
          "<span style='color:var(--text-secondary);font-size:0.85em;'>Loading...</span>"
          "</div>"
          "<div id='mode-status-list' style='display:flex;flex-direction:column;gap:10px;'></div>"
          // POCSAG is not one of the exclusive voice modes (it borrows the modem briefly to send a page)
          "<div id='mode-status-pocsag' style='display:flex;flex-direction:column;gap:8px;margin-top:10px;'></div>";
  // Active voice mode (multi-mode core): one at a time, switched without a reboot
  html += "<div style='display:flex;align-items:center;justify-content:space-between;margin-top:12px;'>"
          "<span style='font-size:0.9em;'>Active mode</span>"
          "<select id='active-mode' onchange='selectMode(this.value)' style='background:var(--bg-primary);color:var(--text-primary);border:1px solid var(--border-color);border-radius:6px;padding:3px 8px;'></select>"
          "</div>"
          "</div>";

  // Card 7: Service Status
  html += "<div class='feature'>"
          "<h3 style='margin-top:0;margin-bottom:14px;'>Services</h3>"
          "<div id='service-status-list' style='display:flex;flex-direction:column;gap:8px;'>"
          "<span style='color:var(--text-secondary);font-size:0.85em;'>Loading...</span>"
          "</div>"
          "</div>";

  html += "</div>"; // end cards 5/6/7 row

  // Card: BrandMeister talkgroups active now (like hose.brandmeister.network). Requested by users.
  // The hotspot only connects to the BrandMeister feed while "Watch" is on and this tab is visible.
  html += "<div class='feature' id='hose-card' style='margin-top:16px;'><div style='display:flex;flex-wrap:wrap;gap:8px;justify-content:space-between;align-items:center;margin-bottom:10px;'><h3 style='margin:0;'>Active talkgroups (BrandMeister)</h3><div style='display:flex;gap:8px;align-items:center;'><select id='hose-filter' onchange='hoseFilter(this.value)' style='padding:3px 6px;border-radius:6px;'><option value='0' id='hose-opt-country'>My country</option><option value='1'>All of BrandMeister</option></select><button id='hose-btn' onclick='hoseToggle()' style='padding:3px 12px;border-radius:6px;border:1px solid #555;cursor:pointer;'>Watch</button></div></div><div id='hose-state' style='color:var(--text-secondary);font-size:0.85em;margin-bottom:6px;'>Press Watch to see which talkgroups are busy on BrandMeister right now.</div><div style='overflow-x:auto;'><table id='hose-table' style='width:100%;border-collapse:collapse;font-size:0.9em;'></table></div></div><script src='/js/main-2.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/main-2.js

  html += "</div>"; // end stacked cards section

  } // end else (configured callsign)

#if BOARD_HAS_TFT
  // Live TFT JavaScript: RGB565 little-endian framebuffer → canvas, once per second
  html += "<script>"
          "(function(){"
          "var c=document.getElementById('tft-canvas'); if(!c) return;"
          "var ctx=c.getContext('2d'); var img=ctx.createImageData(320,170); var started=false;";
  // The ESP32 web server handles one request at a time: ask for the next frame only after the previous one has
  // arrived (or failed), and pause while the tab is hidden
  html += "function next(){setTimeout(poll,1000);}"
          "function poll(){if(document.hidden){next();return;}"
          "fetch('/api/tft-framebuffer').then(function(r){return r.ok?r.arrayBuffer():null;}).then(function(ab){"
          "if(!ab) return; var dv=new DataView(ab), d=img.data, n=Math.min(ab.byteLength>>1,320*170);"
          "for(var i=0;i<n;i++){var p=dv.getUint16(i*2,true),j=i*4;"
          "d[j]=((p>>11)&31)*255/31; d[j+1]=((p>>5)&63)*255/63; d[j+2]=(p&31)*255/31; d[j+3]=255;}"
          "ctx.putImageData(img,0,0);}).catch(function(){}).then(next);}";
  // Started by the call list script after its first answer, so the 108 KB frames do not delay the call list
  html += "window.tftLiveStart=function(){if(started) return; started=true; poll();};";
  html += anyVoiceModeEnabled ? "setTimeout(window.tftLiveStart,5000);" : "window.tftLiveStart();";
  html += "})();";
  // TFT power / brightness controls (state also follows the device button: refreshed every 5 s)
  html += "function setTftState(d){"
          "var cb=document.getElementById('tft-power-toggle'); if(!cb) return; cb.checked=d.on;"
          "document.getElementById('tft-power-slider').style.background=d.on?'#28a745':'#555';"
          "document.getElementById('tft-power-knob').style.transform=d.on?'translateX(20px)':'translateX(0)';"
          "['dim','mid','full'].forEach(function(l){var b=document.getElementById('tft-br-'+l); var a=d.on&&d.level===l;"
          "b.style.background=a?'#007bff':''; b.style.color=a?'#fff':''; b.style.borderColor=a?'#007bff':'#555';});}"
          "function refreshTftState(){fetch('/api/tft-brightness').then(function(r){return r.json();}).then(setTftState).catch(function(){});}"
          "function toggleTftPower(){fetch('/api/tft-power',{method:'POST'}).then(function(){setTimeout(refreshTftState,300);}).catch(function(){});}"
          "function setTftBrightness(l){fetch('/api/tft-brightness?level='+l,{method:'POST'}).then(function(r){return r.json();}).then(setTftState).catch(function(){});}"
          "refreshTftState(); setInterval(refreshTftState,5000);"
          "function setTftTimeout(m){fetch('/api/tft-timeout?min='+m,{method:'POST'}).catch(function(){});}"
          "function setTftFlip(on){fetch('/api/tft-flip?on='+(on?1:0),{method:'POST'}).catch(function(){});}"
          "function tftInput(k){fetch('/api/tft-input?key='+k,{method:'POST'}).catch(function(){});}"
          "fetch('/api/tft-flip').then(function(r){return r.json();}).then(function(d){var c=document.getElementById('tft-flip'); if(c) c.checked=d.on;}).catch(function(){});"
          "fetch('/api/tft-timeout').then(function(r){return r.json();}).then(function(d){var s=document.getElementById('tft-timeout'); if(!s) return;"
          "if(![].some.call(s.options,function(o){return o.value==d.min;})){var o=document.createElement('option');o.value=d.min;o.text=d.min+' min';s.add(o);} s.value=d.min;}).catch(function(){});";
  // (script tag stays open: the DMR activity JS below continues in the same <script>, as with the OLED)

#else
  // Virtual OLED JavaScript
  html += "<script>"
          "var oledCanvas = document.getElementById('oled-canvas');"
          "var oledCtx = oledCanvas.getContext('2d');"
          "oledCtx.fillStyle = '#000';"
          "oledCtx.fillRect(0, 0, 256, 128);"
          "function renderOled(buf) {"
          "  var img = oledCtx.createImageData(128, 64);"
          "  for (var page = 0; page < 8; page++) {"
          "    for (var x = 0; x < 128; x++) {"
          "      var b = buf[page * 128 + x];"
          "      for (var bit = 0; bit < 8; bit++) {"
          "        var y = page * 8 + bit;"
          "        var on = (b >> bit) & 1;"
          "        var idx = (y * 128 + x) * 4;"
          "        img.data[idx] = on ? 0 : 0;"
          "        img.data[idx+1] = on ? 191 : 0;"
          "        img.data[idx+2] = on ? 255 : 0;"
          "        img.data[idx+3] = 255;"
          "      }"
          "    }"
          "  }"
          "  var tmp = document.createElement('canvas');"
          "  tmp.width = 128; tmp.height = 64;"
          "  tmp.getContext('2d').putImageData(img, 0, 0);"
          "  oledCtx.imageSmoothingEnabled = false;"
          "  oledCtx.drawImage(tmp, 0, 0, 256, 128);"
          "}"
          "function pollOled() {"
          "  fetch('/api/oled-framebuffer').then(function(r) { return r.arrayBuffer(); }).then(function(ab) {"
          "    renderOled(new Uint8Array(ab));"
          "  }).catch(function(){});"
          "}"
          "setInterval(pollOled, 500);"
          "pollOled();"
          "function setOledToggleState(on) {"
          "  var cb = document.getElementById('oled-power-toggle'); if(!cb) return;"
          "  cb.checked = on;"
          "  var sl = document.getElementById('oled-power-slider');"
          "  var kn = document.getElementById('oled-power-knob');"
          "  if(sl) sl.style.background = on ? '#28a745' : '#555';"
          "  if(kn) kn.style.transform = on ? 'translateX(20px)' : 'translateX(0)';"
          "}"
          "function toggleOledPower(on) {"
          "  fetch('/api/oled-power', {method:'POST'}).then(function(r){return r.json();}).then(function(d){ setOledToggleState(d.on); }).catch(function(){});"
          "}"
          "fetch('/api/oled-power').then(function(r){return r.json();}).then(function(d){ setOledToggleState(d.on); }).catch(function(){});"
          "function setOledBrightnessState(level) {"
          "  var btns = {dim:'oled-br-dim',mid:'oled-br-mid',full:'oled-br-full'};"
          "  Object.keys(btns).forEach(function(k) {"
          "    var b = document.getElementById(btns[k]); if(!b) return;"
          "    b.style.background = (k === level) ? '#28a745' : '';"
          "    b.style.color      = (k === level) ? '#fff'    : '';"
          "    b.style.borderColor= (k === level) ? '#28a745' : '#555';"
          "  });"
          "}"
          "function setOledBrightness(level) {"
          "  fetch('/api/oled-brightness?level='+level, {method:'POST'}).then(function(r){return r.json();}).then(function(d){ setOledBrightnessState(d.level); }).catch(function(){});"
          "}"
          "fetch('/api/oled-brightness').then(function(r){return r.json();}).then(function(d){ setOledBrightnessState(d.level); }).catch(function(){});";

#endif
  // DMR activity JS — only injected when at least one voice mode is enabled
  if (anyVoiceModeEnabled) {
  html += "var dmrHistory = [];"
          "var dmrLoaded = false; var dmrErr = '';";
  html += getCountryFlagJS();
  html += "var onairCallsign = '';"
          "var onairStart = 0;";
  html += "var titleBase = '" + stationJs + "';";
  html += "var titleIdle = titleBase;";

  // Live On Air timer (ticks every second)
  html += "function fmtSec(s) { return Math.floor(s/60)+':'+(s%60<10?'0':'')+s%60; }"
          "setInterval(function() {"
          "  if (onairStart > 0) {"
          "    var elapsed = Math.floor((Date.now() - onairStart) / 1000);"
          "    var col = elapsed <= 120 ? '#28a745' : elapsed <= 150 ? '#fd7e14' : '#dc3545';"
          "    var txt = fmtSec(elapsed);"
          "    var timer = document.getElementById('onair-timer'); if(timer){timer.textContent=txt;timer.style.color=col;}"
          "    var liveDur = document.getElementById('live-dur'); if(liveDur){liveDur.textContent=txt;liveDur.style.color=col;}"
          "  }"
          "}, 1000);";

  // Render history table
  // Callsign as a link to its QRZ.com page (new tab). Only a real callsign (letters and digits, 3-8
  // characters, at least one of each): a bare DMR ID or a POCSAG RIC stays plain text. Suffixes such as
  // /P, -ESP or the D-Star module letter after a space are left out of the link. From upstream (PD2EMC).
  html += "function qrzLink(cs) {"
          "  cs = cs || ''; var b = cs.trim().split(/[\\/\\s-]/)[0].toUpperCase();"
          "  if (!/^[A-Z0-9]{3,8}$/.test(b) || !/[A-Z]/.test(b) || !/[0-9]/.test(b)) return cs;"
          "  return '<a href=\"https://www.qrz.com/db/' + b + '\" target=\"_blank\" rel=\"noopener\" title=\"' + b + ' on QRZ.com\" style=\"color:inherit;text-decoration:none;\" onmouseover=\"this.style.textDecoration=\\'underline\\'\" onmouseout=\"this.style.textDecoration=\\'none\\'\">' + cs + '</a>';"
          "}";

  html += "function renderHistory() {"
          "  var minDur = parseInt(document.getElementById('dur-filter').value, 10);"
          "  var tbody = document.getElementById('call-history-body');"
          "  if (!tbody) return;"
          "  var filtered = dmrHistory.filter(function(h, i) {"
          "    var isActiveLive = (i === 0 && onairStart > 0 && h.duration === 0);"
          "    return isActiveLive || h.duration >= minDur;"
          "  });"
          "  if (filtered.length === 0) {"
          "    tbody.innerHTML = '<tr><td colspan=\"9\" style=\"padding:8px 6px;color:var(--text-secondary);\">'+(!dmrLoaded?'Loading... (no answer from the hotspot yet, retrying' + (dmrErr ? ': ' + dmrErr : '') + ')':dmrHistory.length===0?'No calls yet':'No calls match filter')+'</td></tr>';"
          "    return;"
          "  }"
          "  var rows = '';"
          "  for (var i = 0; i < filtered.length; i++) {"
          "    var h = filtered[i];"
          "    var isLive = (i === 0 && onairStart > 0 && onairCallsign && h.callsign === onairCallsign && h.duration === 0);"
          "    var bg = isLive ? 'background:rgba(220,53,69,0.07);' : (i%2===0 ? '' : 'background:rgba(128,128,128,0.05);');"
          "    var durHtml, durStyle;"
          "    if (isLive) {"
          "      var el0 = Math.floor((Date.now() - onairStart) / 1000);"
          "      var lc = el0 <= 120 ? '#28a745' : el0 <= 150 ? '#fd7e14' : '#dc3545';"
          "      durHtml = '<span id=\"live-dur\" style=\"color:'+lc+';font-weight:bold;\">'+fmtSec(el0)+'</span>';"
          "      durStyle = 'padding:4px 6px;white-space:nowrap;';"
          "    } else {"
          "      durHtml = (h.duration > 0) ? fmtSec(h.duration) : '-';"
          "      durStyle = 'padding:4px 6px;color:var(--text-secondary);white-space:nowrap;';"
          "    }"
          "    rows += '<tr style=\"' + bg + '\">';"
          "    rows += '<td style=\"padding:4px 6px;color:var(--text-secondary);white-space:nowrap;\">' + (h.time||'') + (isLive ? ' <span style=\"color:#dc3545;font-size:0.7em;\">&#9679;</span>' : '') + '</td>';"
          "    rows += '<td style=\"'+durStyle+'\">' + durHtml + '</td>';";
  // BER: green < 1 %, orange < 3 %, red above. Loss (network calls): green < 1 %, orange < 5 %, red above
  html += "    var berHtml = '';"
          "    if (h.ber !== null && h.ber !== undefined) { var bc = h.ber < 1 ? '#28a745' : h.ber < 3 ? '#fd7e14' : '#dc3545'; berHtml = '<span style=\"color:'+bc+';\">' + h.ber.toFixed(1) + '%</span>'; }"
          "    rows += '<td style=\"padding:4px 6px;white-space:nowrap;\">' + berHtml + '</td>';"
          "    var lossHtml = '';"
          "    if (h.loss !== null && h.loss !== undefined) { var lcl = h.loss < 1 ? '#28a745' : h.loss < 5 ? '#fd7e14' : '#dc3545'; lossHtml = '<span style=\"color:'+lcl+';\">' + h.loss.toFixed(1) + '%</span>'; }"
          "    rows += '<td style=\"padding:4px 6px;white-space:nowrap;\">' + lossHtml + '</td>';"
          "    var flag = countryFlag(h.country||'');"
          "    var flagHtml = flag ? '<span title=\"'+(h.country||'')+'\" style=\"cursor:default;\">'+flag+'</span> ' : '';"
          "    rows += '<td style=\"padding:4px 6px;font-weight:bold;\">' + flagHtml + qrzLink(h.callsign) + '</td>';";
  // TG column: destination + direction (RF = from the user's radio, NET = from BrandMeister)
  html += "    var dir = h.rf ? '<span style=\"background:#28a745;color:#fff;border-radius:3px;padding:0 4px;font-size:0.75em;margin-left:4px;\">RF</span>' : '<span style=\"background:#6c757d;color:#fff;border-radius:3px;padding:0 4px;font-size:0.75em;margin-left:4px;\">NET</span>';"
          "    var tg = (h.mode && h.mode !== 'dmr') ? '<span style=\"background:#6f42c1;color:#fff;border-radius:3px;padding:0 4px;font-size:0.75em;margin-right:4px;\">' + h.mode.toUpperCase() + '</span>' + (h.dest||'') : h.tg ? ((h.group ? 'TG ' : '') + h.tg) : '';"
          // BrandMeister talkgroup name, cut to keep the column narrow; full name on hover (from upstream, PD2EMC)
          "    if (h.tgn) { var te = function(x){return String(x).replace(/[&<>\"']/g, function(c){return {'&':'&amp;','<':'&lt;','>':'&gt;','\"':'&quot;',\"'\":'&#39;'}[c];});}; tg += ' <span title=\"' + te(h.tgn) + '\" style=\"opacity:0.7;\">' + (h.tgn.length > 18 ? te(h.tgn.substring(0, 17)) + '&hellip;' : te(h.tgn)) + '</span>'; }"
          "    rows += '<td style=\"padding:4px 6px;white-space:nowrap;\">' + tg + dir + '</td>';"
          "    rows += '<td style=\"padding:4px 6px;\">' + (h.name||'') + '</td>';"
          "    rows += '<td style=\"padding:4px 6px;\">' + (h.city||'') + '</td>';"
          "    rows += '<td style=\"padding:4px 6px;\">' + (h.country||'') + '</td>';"
          "    rows += '</tr>';"
          "  }"
          "  tbody.innerHTML = rows;"
          "}"
          "var durFilter = document.getElementById('dur-filter');"
          "var savedDur = localStorage.getItem('durFilter');"
          "if (savedDur !== null) { durFilter.value = savedDur; }"
          "durFilter.addEventListener('change', function() {"
          "  localStorage.setItem('durFilter', durFilter.value);"
          "  renderHistory();"
          "});";

  // DMR activity poll
  // Self-scheduling: the next request starts 2 s after the previous one ended, never overlapping
  html += "function pollDmrActivity() {"
          "  var ac = new AbortController(); var to = setTimeout(function(){ac.abort();}, 10000);"
          "  fetch('/api/dmr-activity', {signal: ac.signal}).then(function(r){if(!r.ok) throw new Error('HTTP '+r.status); return r.json();}).then(function(d){"
          "    dmrLoaded = true;";
  // On Air badge
  html += "    var badge = document.getElementById('onair-badge');"
          "    if (badge) {"
          "      if (d.active && d.current.rf) { badge.textContent='RF \u2192 NET'; badge.style.background='#28a745'; badge.style.fontSize='1.1em'; badge.style.padding='6px 20px'; }"
          "      else if (d.active) { badge.textContent='ON AIR'; badge.style.background='#dc3545'; badge.style.fontSize='1.1em'; badge.style.padding='6px 20px'; }"
          "      else          { badge.textContent='IDLE';   badge.style.background='#555';    badge.style.fontSize='1.1em'; badge.style.padding='6px 20px'; }"
          "    }"
          "    document.title = (d.active && d.current.callsign) ? '>>' + d.current.callsign + '<< - ' + titleBase : titleIdle;";
  // On Air timer: reset on new callsign, clear on IDLE
  html += "    var c = d.current;"
          "    if (d.active && c.callsign && c.callsign !== onairCallsign) {"
          "      onairCallsign = c.callsign;"
          "      onairStart = Date.now() - (d.elapsed || 0) * 1000;"
          "      var initSec = d.elapsed || 0;"
          "      var col = initSec <= 120 ? '#28a745' : initSec <= 150 ? '#fd7e14' : '#dc3545';"
          "      var timer=document.getElementById('onair-timer'); if(timer){timer.textContent=fmtSec(initSec);timer.style.color=col;}"
          "    } else if (!d.active && onairCallsign !== '') {"
          "      onairCallsign = '';"
          "      onairStart = 0;"
          "      var timer=document.getElementById('onair-timer'); if(timer)timer.textContent='';"
          "    }";
  // Current call info — card glow + info line
  html += "    var loc = [c.city, c.country].filter(Boolean).join(', ');"
          "    var card = document.getElementById('onair-card');"
          "    if(card) {"
          "      var gc = (d.active && c.rf) ? '#28a745' : '#dc3545', gs = (d.active && c.rf) ? 'rgba(40,167,69,0.25)' : 'rgba(220,53,69,0.25)';"
          "      card.style.borderColor = d.active ? gc : '';"
          "      card.style.boxShadow   = d.active ? '0 0 0 1px '+gc+',0 4px 24px '+gs : '';"
          "    }"
          "    var info = document.getElementById('onair-info');"
          "    if(info) {"
          "      if(d.active && c.callsign) {"
          "        var flag = countryFlag(c.country||'');"
          "        var ih = '';"
          "        if(flag) ih += '<span style=\"font-size:2.2em;line-height:1;\" title=\"'+(c.country||'')+'\">'+flag+'</span>';"
          "        ih += '<span style=\"font-size:1.6em;font-weight:bold;letter-spacing:2px;color:var(--text-primary);\">'+qrzLink(c.callsign)+'</span>';"
          "        if(c.name) ih += '<span style=\"color:var(--text-secondary);padding:0 4px;\">·</span><span style=\"font-size:1em;\">'+c.name+'</span>';"
          "        if(loc)    ih += '<span style=\"color:var(--text-secondary);padding:0 4px;\">·</span><span style=\"font-size:0.9em;color:var(--text-secondary);\">'+loc+'</span>';"
          "        if(c.mode && c.mode !== 'dmr') ih += '<span style=\"color:var(--text-secondary);padding:0 4px;\">·</span><span style=\"background:#6f42c1;color:#fff;border-radius:3px;padding:0 6px;font-size:0.8em;\">'+c.mode.toUpperCase()+'</span> <span style=\"font-size:0.9em;\">'+(c.dest||'')+'</span>';"
          "        info.innerHTML = ih;"
          "      } else { info.innerHTML = ''; }"
          "    }";
  // Update history and re-render
  html += "    dmrHistory = d.history || [];"
          "    renderHistory();"
          "  }).catch(function(e){ dmrErr = (e && e.name === 'AbortError') ? 'timeout after 10 s' : (e && e.message) || 'error'; if (!dmrLoaded) renderHistory(); }).then(function(){"
          "    clearTimeout(to);"
          "    if (window.tftLiveStart) window.tftLiveStart();"
          "    setTimeout(pollDmrActivity, 2000);"
          "  });"
          "}"
          "pollDmrActivity();";
  } // end anyVoiceModeEnabled JS block

  // POCSAG TX history polling
  html += "function pollPocsagTx() {"
          "  fetch('/api/pocsag-tx-history').then(function(r){return r.json();}).then(function(d){"
          "    var cnt = document.getElementById('pocsag-count'); if(cnt) cnt.textContent = d.count+' / 15';"
          "    var tbody = document.getElementById('pocsag-tx-body'); if(!tbody) return;"
          "    if (!d.items || d.items.length===0) { tbody.innerHTML='<tr><td colspan=\"3\" style=\"padding:8px 6px;color:var(--text-secondary);\">No messages yet</td></tr>'; return; }"
          "    var rows='';"
          "    for(var i=0;i<d.items.length;i++){"
          "      var p=d.items[i]; var bg=(i%2===0)?'':'background:rgba(128,128,128,0.05);';"
          "      rows+='<tr style=\"'+bg+'\"><td style=\"padding:4px 6px;color:var(--text-secondary);white-space:nowrap;\">'+(p.time||'')+'</td>';"
          "      rows+='<td style=\"padding:4px 6px;font-weight:bold;white-space:nowrap;\">'+(p.ric||'')+'</td>';"
          "      rows+='<td style=\"padding:4px 6px;word-break:break-word;\">'+(p.msg||'')+'</td></tr>';"
          "    }"
          "    tbody.innerHTML=rows;"
          "  }).catch(function(){});"
          "}"
          "setInterval(pollPocsagTx, 5000);"
          "pollPocsagTx();";

  // POCSAG queue polling
  html += "function pollPocsagQueue() {"
          "  fetch('/api/pocsag-queue').then(function(r){return r.json();}).then(function(d){"
          "    var st=document.getElementById('queue-status'); if(st) st.textContent=d.count+' / '+d.capacity;"
          "    var tbody=document.getElementById('pocsag-queue-body'); if(!tbody) return;"
          "    if(!d.items||d.items.length===0){tbody.innerHTML='<tr><td colspan=\"2\" style=\"padding:8px 6px;color:var(--text-secondary);\">Queue empty</td></tr>';return;}"
          "    var rows='';"
          "    for(var i=0;i<d.items.length;i++){"
          "      var q=d.items[i]; var bg=(i%2===0)?'':'background:rgba(128,128,128,0.05);';"
          "      rows+='<tr style=\"'+bg+'\"><td style=\"padding:4px 6px;font-weight:bold;white-space:nowrap;\">'+(q.ric||'')+'</td>';"
          "      rows+='<td style=\"padding:4px 6px;word-break:break-word;\">'+(q.msg||'')+'</td></tr>';"
          "    }"
          "    tbody.innerHTML=rows;"
          "  }).catch(function(){});"
          "}"
          "setInterval(pollPocsagQueue, 3000);"
          "pollPocsagQueue();";

  // DAPNET received message history polling
  html += "function pollDapnetHistory() {"
          "  var tbody=document.getElementById('dapnet-hist-body'); if(!tbody) return;"
          "  fetch('/api/dapnet-history').then(function(r){return r.json();}).then(function(d){"
          "    var cnt=document.getElementById('dapnet-hist-count'); if(cnt) cnt.textContent=d.count+' / 15';"
          "    if(!d.items||d.items.length===0){tbody.innerHTML='<tr><td colspan=\"3\" style=\"padding:8px 6px;color:var(--text-secondary);\">No messages yet</td></tr>';return;}"
          "    var rows='';"
          "    for(var i=d.items.length-1;i>=0;i--){"
          "      var m=d.items[i]; var bg=(i%2===0)?'':'background:rgba(128,128,128,0.05);';"
          "      rows+='<tr style=\"'+bg+'\">';"
          "      rows+='<td style=\"padding:4px 6px;white-space:nowrap;\">'+m.time+'</td>';"
          "      rows+='<td style=\"padding:4px 6px;font-weight:bold;\">'+m.ric+'</td>';"
          "      rows+='<td style=\"padding:4px 6px;word-break:break-word;\">'+m.msg+'</td>';"
          "      rows+='</tr>';"
          "    }"
          "    tbody.innerHTML=rows;"
          "  }).catch(function(){});"
          "}"
          "setInterval(pollDapnetHistory, 10000);"
          "pollDapnetHistory();";

  // Service status polling
  html += "function renderStatusList(listId, items) {"
          "  var list = document.getElementById(listId); if(!list) return;"
          "  items.sort(function(a,b){"
          "    function pri(m){ if(!m.enabled)return 3; if(m.nomodem)return -1; if('connected'in m&&!m.connected)return 0; if('connected'in m&&m.connected)return 1; return 2; }"
          "    var d=pri(a)-pri(b); return d!==0?d:a.label.localeCompare(b.label);"
          "  });"
          "  var h='';"
          "  for(var i=0;i<items.length;i++){"
          "    var m=items[i]; var col,txt;"
          "    if(!m.enabled){ col='#555'; txt='DISABLED'; }"
          "    else if(m.nomodem){ col='#dc3545'; txt='NO MODEM'; }"
          "    else if('connected'in m&&!m.connected){ col='#fd7e14'; txt='NOT CONNECTED'; }"
          "    else if('connected'in m&&m.connected&&m.softap){ col='#17a2b8'; txt='SOFTAP'; }"
          "    else if('connected'in m&&m.connected){ col='#28a745'; txt='CONNECTED'; }"
          "    else{ col='#28a745'; txt='ENABLED'; }"
          "    h+='<div style=\"display:flex;align-items:center;justify-content:space-between;\">';"
          "    h+='<span style=\"font-weight:bold;font-size:0.9em;\">'+m.label+'</span>';"
          "    h+='<span style=\"font-size:0.75em;font-weight:bold;padding:2px 10px;border-radius:12px;background:'+col+';color:#fff;\">'+txt+'</span>';"
          "    h+='</div>';"
          "  }"
          "  list.innerHTML=h;"
          "}"
          "function pollServiceStatus() {"
          "  fetch('/api/service-status').then(function(r){return r.json();}).then(function(d){"
          "    renderStatusList('service-status-list', d);"
          "  }).catch(function(){});"
          "}"
          "setInterval(pollServiceStatus, 5000);"
          "pollServiceStatus();";

  // Mode status polling
  html += "function pollModeStatus() {"
          "  fetch('/api/mode-status').then(function(r){return r.json();}).then(function(d){"
          "    renderModeCard(d.filter(function(m){ return m.id !== 'pocsag'; }));"
          "    renderStatusList('mode-status-pocsag', d.filter(function(m){ return m.id === 'pocsag'; }));"
          "  }).catch(function(){});"
          "}";
  // Modes grouped by the radio they are for (keys of /api/mode-core = ids of /api/mode-status); a mode
  // missing here (a new one) lands in "Other". Upstream 4a7b2e8 (PD2EMC), with the CE's plain confirm().
  html += R"JS(
var MODE_GROUPS=[['DMR radio',['dmr','dmr2ysf','dmr2nxdn']],['Yaesu C4FM',['ysf','ysf2dmr','ysf2nxdn','ysf2p25']],
  ['NXDN radio',['nxdn','nxdn2dmr','nxdn2ysf']],['P25 radio',['p25','p252ysf']],['D-Star / M17',['dstar','m17']]];
function modeGroupsFor(keys){
  var g=[],seen={};
  MODE_GROUPS.forEach(function(x){ var k=x[1].filter(function(id){ return keys.indexOf(id)>=0; });
    k.forEach(function(id){ seen[id]=1; }); if(k.length) g.push([x[0],k]); });
  var rest=keys.filter(function(id){ return !seen[id]; }); if(rest.length) g.push(['Other',rest]);
  return g;
}
function modeChip(id,label){
  return "<span data-k='"+id+"' onclick='pickMode(this)' title='Make this the active mode' style='cursor:pointer;"+
    "font-size:0.78em;padding:2px 9px;border-radius:12px;border:1px solid var(--border-color);color:var(--text-secondary);white-space:nowrap;'>"+label+"</span>";
}
function renderModeCard(items){
  var by={},keys=[]; items.forEach(function(m){ by[m.id]=m; keys.push(m.id); });
  var act=items.filter(function(m){ return m.enabled; });
  if(act.length) renderStatusList('mode-status-active',act);
  else document.getElementById('mode-status-active').innerHTML="<span style='font-size:0.9em;color:var(--text-secondary);'>No voice mode active (Off)</span>";
  var h='';
  modeGroupsFor(keys).forEach(function(g){
    var c='';
    g[1].forEach(function(id){ if(!by[id].enabled) c+=modeChip(id,by[id].label); });
    // The group name on its own line: the chips get the whole card width
    if(c) h+="<div><div style='font-size:0.78em;color:var(--text-secondary);margin-bottom:4px;'>"+g[0]+
             "</div><div style='display:flex;flex-wrap:wrap;gap:5px;'>"+c+"</div></div>";
  });
  document.getElementById('mode-status-list').innerHTML=h;
}
function pickMode(el){
  var k=el.getAttribute('data-k');
  if(!confirm(el.textContent+': make this the active mode?')) return;
  var s=document.getElementById('active-mode'); if(s) s.value=k;
  selectMode(k);
}
function pollModeCore() {
  fetch('/api/mode-core').then(function(r){return r.json();}).then(function(d){
    var s=document.getElementById('active-mode'); if(!s||document.activeElement===s) return;
    var name={},keys=[]; d.modes.forEach(function(m){ if(m.implemented){ name[m.key]=m.name; keys.push(m.key); } });
    var o='';
    modeGroupsFor(keys).forEach(function(g){ o+='<optgroup label="'+g[0]+'">';
      g[1].forEach(function(k){ o+='<option value="'+k+'">'+name[k]+'</option>'; }); o+='</optgroup>'; });
    o+='<option value="off">Off</option>';
    if(s.getAttribute('data-o')!==o){ s.innerHTML=o; s.setAttribute('data-o',o); } s.value=d.active;
  }).catch(function(){});
}
)JS";
  html += "function selectMode(m) {"
          "  fetch('/api/mode-select',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode='+m}).then(function(){setTimeout(function(){pollModeStatus();pollModeCore();},2500);});"
          "}"
          "setInterval(pollModeStatus, 5000);"
          "pollModeStatus();"
          "setInterval(pollModeCore, 5000);"
          "pollModeCore();";

  html += "</script>";

  html += "</div>";
  html += getFooter();
  html += "</body></html>";

  return html;
}

#endif // WEB_MAIN_H
