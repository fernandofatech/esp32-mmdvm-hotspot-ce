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
 * POCSAG Mode Configuration Page
 * Configures the POCSAG radio modem mode (frequency, RIC, whitelist/blacklist).
 * DAPNET network settings → /service-dapnet
 * HamPager outgoing service → /service-hampager
 */

#ifndef WEB_MODE_POCSAG_H
#define WEB_MODE_POCSAG_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern bool modePocsagEnabled;
extern uint32_t pocsagFrequency;
extern uint32_t userDmrId;
extern uint32_t dapnetRic;
extern String pocsagWhitelist;
extern String pocsagBlacklist;
extern bool pocsagChinesePager;
extern String userCallsign;

String getModePocsagPageHTML()
{
  HtmlOut html;
  html.reserve(41000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>POCSAG Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("mode-pocsag");
  html += "<div class='container'>"
          "<h1>POCSAG Configuration</h1>"
          "<p>Configure POCSAG paging mode settings. For DAPNET network settings see <a href='/service-dapnet' style='color:var(--link-color);'>DAPNET</a>, for outgoing paging see <a href='/service-hampager' style='color:var(--link-color);'>HamPager</a>.</p>"
          "<div class='admin-grid'>";

  // Resolve RIC once — used by modem config and test send
  // The DMR ID was the default here, but a RIC ends at 2097151: no pager has a number above it
  uint32_t ricNum = dapnetRic > 0 ? dapnetRic : userDmrId;
  String ricVal = ricNum <= 2097151 ? String(ricNum) : String("");

  // Card 1: POCSAG Mode Status & Save
  html += "<div class='card'>"
          "<h3>POCSAG Mode</h3>";
  html += "<div class='metric'><span class='metric-label'>Status:</span><span class='metric-value' id='pocsagStatus'>" + String(modePocsagEnabled ? "Enabled" : "Disabled") + "</span></div>";
  html += "<div class='metric'>"
          "<span class='metric-label'>Enable POCSAG:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='mode-pocsag'" + String(modePocsagEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='savePocsagSettings()'>Save &amp; Reboot</button>"
          "<button class='btn btn-danger' onclick='resetPocsagDefaults()'>Reset to Defaults</button>"
          "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Enable to transmit POCSAG messages and to use DAPNET/HamPager.</p>"
          "</div>";

  // Card 2: POCSAG Modem Configuration
  html += "<div class='card'>"
          "<h3>POCSAG Configuration</h3>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Frequency (MHz):</span>";
  html += "<input type='text' id='pocsag_freq_mhz' value='" + String(pocsagFrequency / 1000000.0, 6) + "' style='width:120px;padding-right:8px;' oninput=\"this.value=this.value.replace(/[^0-9.]/g,'');\" placeholder='439.987500'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>RIC:</span>";
  html += "<input type='text' id='dapnet_ric' value='" + ricVal + "' maxlength='7' style='width:120px;padding-right:8px;' oninput=\"this.value=this.value.replace(/[^0-9]/g,'');if(this.value.length>7)this.value=this.value.slice(0,7);\" onblur=\"if(parseInt(this.value)<1||this.value==='')this.value='1';if(parseInt(this.value)>2097151)this.value='2097151';\">";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:2px;margin-bottom:6px;'>Number set in the pager (RIC), 1 to 2097151</p>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Whitelist:</span>";
  html += "<input type='text' id='pocsag_wlist' value='" + htmlEscape(pocsagWhitelist) + "' placeholder='RIC1,RIC2,...' style='width:120px;padding-right:8px;'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Blacklist:</span>";
  html += "<input type='text' id='pocsag_blist' value='" + htmlEscape(pocsagBlacklist) + "' placeholder='RIC1,RIC2,...' style='width:120px;padding-right:8px;'>";
  html += "</div>";

  html += "<div class='metric'>"
          "<span class='metric-label'>Chinese pager encoding:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='pocsag_cn'" + String(pocsagChinesePager ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:2px;margin-bottom:6px;'>YD/T 1053 (GB2312 with SI/SO shifts) for Chinese pagers. Leave off for other pagers.</p>";

  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='savePocsagModemSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetPocsagNetSettings()'>Reset to Defaults</button>"
          "</div>"
          "<div id='pocsagModemResult' style='margin-top:8px;font-size:0.9em;'></div>"
          "</div>";

  // Card 3: Send Test POCSAG Message
  html += "<div class='card'>"
          "<h3>Send Test POCSAG Message</h3>"
          "<form id='pocsagTestForm' onsubmit='return sendPocsagTest(event)'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>RIC:</span>";
  html += "<input type='text' id='pocsagRic' name='ric' placeholder='1234567' value='" + ricVal + "' maxlength='7' required style='width:120px;padding-right:8px;' oninput=\"this.value=this.value.replace(/[^0-9]/g,'');if(this.value.length>7)this.value=this.value.slice(0,7);\" onblur=\"if(parseInt(this.value)<1||this.value==='')this.value='1';if(parseInt(this.value)>2097151)this.value='2097151';\">";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Encoding:</span>"
          "<select id='pocsagEnc' name='encoding' style='width:120px;'>"
          "<option value='alpha' selected>Alphanumeric</option>"
          "<option value='numeric'>Numeric</option>"
          "</select>"
          "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Message:</span>"
          "<input type='text' id='pocsagMsg' name='message' placeholder='Test message' value='Test message' maxlength='80' required style='width:200px;padding-right:8px;'>"
          "</div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button type='submit' class='btn btn-success'>Send Message</button>"
          "</div>"
          "<div id='pocsagTestResult' style='margin-top:10px;font-size:0.95em;'></div>"
          "</form>";
  html += "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Frequency: <b>" + String(pocsagFrequency / 1000000.0, 6) + " MHz</b></p>";
  html += "</div>";

  // Card 4: POCSAG Queue Monitor
  html += "<div class='card'>"
          "<h3>POCSAG Queue</h3>"
          "<div class='metric'><span class='metric-label'>Pending:</span><span class='metric-value' id='queueCount'>-</span></div>"
          "<div id='queueTable' style='margin-top:10px;'></div>"
          "<div class='action-buttons-vertical' style='margin-top:10px;'>"
          "<button class='btn btn-primary' onclick='refreshQueue()'>Refresh</button>"
          "</div>"
          "</div>";

  // Card 5: Last 15 Transmitted POCSAG
  html += "<div class='card'>"
          "<div style='display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;'>"
          "<h3 style='margin:0;'>Last 15 Transmitted</h3>"
          "<span id='pocsag-tx-count' style='font-size:0.8em;color:#888;'></span>"
          "</div>"
          "<div style='overflow-x:auto;'>"
          "<table style='width:100%;border-collapse:collapse;font-size:0.85em;'>"
          "<thead><tr style='border-bottom:1px solid #ccc;'>"
          "<th style='text-align:left;padding:4px 6px;white-space:nowrap;'>Time</th>"
          "<th style='text-align:left;padding:4px 6px;'>RIC</th>"
          "<th style='text-align:left;padding:4px 6px;'>Message</th>"
          "</tr></thead>"
          "<tbody id='pocsag-tx-body'><tr><td colspan='3' style='padding:8px 6px;color:#888;'>No messages yet</td></tr></tbody>"
          "</table></div>"
          "</div>";

  html += "</div>"; // close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllPocsagSettings()'>Save All &amp; Reboot</button>"
          "</div>";

  // ===============================
  // JavaScript
  // ===============================
  html += "<script src='/js/mode-pocsag-1.js?v=" WEB_ASSETS_HASH "'></script>\n";   // web/js/mode-pocsag-1.js

  html += "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> Use <b>Save All &amp; Reboot</b> to save all cards at once, or use the individual Save buttons on each card."
          "</div>";

  html += "</div>";
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_MODE_POCSAG_H
