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
 * Hotspot Configuration Page
 * Station identity (callsign, DMR ID, SSID) and hotspot location/info.
 * These settings are shared across all modes.
 * DMR network settings → /mode-dmr
 */

#ifndef WEB_SYSTEM_HOTSPOT_H
#define WEB_SYSTEM_HOTSPOT_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "include/config.h"

extern String userCallsign;
extern uint32_t userDmrId;
extern uint8_t userDmrSsid;
extern String hotspotCallsign;
extern String hotspotSuffix;
extern String hotspotLatitude;
extern String hotspotLongitude;
extern int hotspotHeight;
extern String hotspotLocation;
extern String hotspotDescription;
extern String hotspotUrl;

String getSystemHotspotPageHTML()
{
  HtmlOut html;
  html.reserve(38000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Hotspot Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-hotspot");
  html += "<div class='container'>"
          "<h1>Hotspot Configuration</h1>"
          "<p>Station identity and location settings shared across all modes.</p>"
          "<div class='admin-grid'>";

  // Card 1: Station Information
  html += "<div class='card'>"
          "<h3>Station Information</h3>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Callsign:</span>";
  html += "<input type='text' id='callsign' value='" + htmlEscape(userCallsign) + "' maxlength='10' style='width:120px;padding-right:8px;text-transform:uppercase;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>DMR ID:</span>";
  html += "<input type='text' id='dmrid' value='" + String(userDmrId) + "' maxlength='7' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>SSID (0-99):</span>";
  html += "<input type='text' id='ssid' value='" + String(userDmrSsid) + "' maxlength='2' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Your amateur radio callsign, DMR ID, and SSID.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveStationInfo()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetStationInfo()'>Reset to Default</button>"
          "</div>"
          "<div id='station-result' style='margin-top:8px;font-size:0.9em;'></div>"
          "</div>";

  // Card 2: Hotspot Location & Info
  html += "<div class='card'>"
          "<h3>Hotspot Location &amp; Info</h3>"
          "<form id='form-hotspot' onsubmit='return saveHotspotInfo(event)'>";
  html += "<div class='metric'><span class='metric-label'>Hotspot Callsign:</span><input type='text' name='hs_callsign' value='" + htmlEscape(hotspotCallsign) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Suffix:</span><input type='text' name='hs_suffix' value='" + htmlEscape(hotspotSuffix) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Latitude:</span><input type='text' name='hs_latitude' value='" + htmlEscape(hotspotLatitude) + "' placeholder='0.0'></div>";
  html += "<div class='metric'><span class='metric-label'>Longitude:</span><input type='text' name='hs_longitude' value='" + htmlEscape(hotspotLongitude) + "' placeholder='0.0'></div>";
  html += "<div class='metric'><span class='metric-label'>Height (meters):</span><input type='number' name='hs_height' value='" + String(hotspotHeight) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Location:</span><input type='text' name='hs_location' value='" + htmlEscape(hotspotLocation) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Description:</span><input type='text' name='hs_desc' value='" + htmlEscape(hotspotDescription) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>URL:</span><input type='text' name='hs_url' value='" + htmlEscape(hotspotUrl) + "'></div>";
  html += "<div class='action-buttons-vertical'>"
          "<button class='btn btn-success' type='submit'>Save</button>"
          "<button class='btn btn-danger' type='button' onclick='resetHotspotInfo()'>Reset to Default</button>"
          "</div>"
          "</form>"
          "<div id='hotspot-status' style='margin-top:10px;padding:10px;display:none;'></div>"
          "</div>";

  html += "</div>"; // close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllHotspotSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> After changing settings, click Save All &amp; Reboot for all changes to take effect."
          "</div>";
  html += "<p style='text-align:center;font-size:0.9em;margin-top:16px'>New board, moved house or starting over? "
          "<a href='/setup' style='color:var(--link-color)'>Run the setup wizard again</a></p>";

  // ===============================
  // JavaScript
  // ===============================
  html += "<script>\n";

  // Modal helpers
  html += "function showModal(contentFn) {\n"
          "  var overlay = document.createElement('div');\n"
          "  overlay.className = 'modal-overlay';\n"
          "  var box = document.createElement('div');\n"
          "  box.className = 'modal-box';\n"
          "  contentFn(box, function() { document.body.removeChild(overlay); });\n"
          "  overlay.appendChild(box);\n"
          "  overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); });\n"
          "  document.body.appendChild(overlay);\n"
          "}\n"
          "function showAlert(msg, onOk) {\n"
          "  showModal(function(box, close) {\n"
          "    box.innerHTML = '<h4>' + msg + '</h4>';\n"
          "    var btns = document.createElement('div'); btns.className = 'modal-buttons';\n"
          "    var ok = document.createElement('button'); ok.textContent = 'OK'; ok.className = 'btn btn-primary';\n"
          "    ok.onclick = function() { close(); if (onOk) onOk(); };\n"
          "    btns.appendChild(ok); box.appendChild(btns);\n"
          "  });\n"
          "}\n"
          "function showConfirm(msg, onYes) {\n"
          "  showModal(function(box, close) {\n"
          "    box.innerHTML = '<h4>' + msg + '</h4>';\n"
          "    var btns = document.createElement('div'); btns.className = 'modal-buttons';\n"
          "    var yes = document.createElement('button'); yes.textContent = 'Yes'; yes.className = 'btn btn-success';\n"
          "    yes.onclick = function() { close(); onYes(); };\n"
          "    var no = document.createElement('button'); no.textContent = 'Cancel'; no.className = 'btn btn-danger';\n"
          "    no.onclick = close;\n"
          "    btns.appendChild(yes); btns.appendChild(no); box.appendChild(btns);\n"
          "  });\n"
          "}\n"
          "function saveAndReboot(msg) {\n"
          "  showAlert(msg + '<br><br>The device will now reboot.', function() {\n"
          "    fetch('/api/reboot', {method: 'POST'});\n"
          "    document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';\n"
          "    setTimeout(function() { location.reload(); }, 10000);\n"
          "  });\n"
          "}\n";

  // Card 1: Station Info
  html += "function saveStationInfo() {\n"
          "  var callsign = document.getElementById('callsign').value.toUpperCase();\n"
          "  var dmrid = document.getElementById('dmrid').value;\n"
          "  var ssid = document.getElementById('ssid').value;\n"
          "  if (callsign.length < 3) { showAlert('Callsign must be at least 3 characters'); return; }\n"
          "  if (!dmrid || !/^[0-9]{1,7}$/.test(dmrid)) { showAlert('DMR ID must be 1-7 digits'); return; }\n"
          "  if (ssid === '' || !/^[0-9]{1,2}$/.test(ssid) || ssid < 0 || ssid > 99) { showAlert('SSID must be 0-99'); return; }\n"
          "  showConfirm('Save station info: ' + callsign + '-' + ssid + ' / ' + dmrid + '?', function() {\n"
          "    fetch('/api/save-station', {\n"
          "      method: 'POST',\n"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n"
          "      body: 'callsign=' + encodeURIComponent(callsign) + '&dmrid=' + dmrid + '&ssid=' + ssid\n"
          "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n"
          "function resetStationInfo() {\n";
  html += "  showConfirm('Reset station info to defaults?<br><br>Callsign: " + String(DMR_CALLSIGN) + "-" + String(DMR_SSID) + "<br>DMR ID: " + String(DMR_ID) + "', function() {\n";
  html += "    fetch('/api/reset-station', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n";

  // Card 2: Hotspot Info
  html += "function saveHotspotInfo(e) {\n"
          "  e.preventDefault();\n"
          "  var hs_callsign = document.querySelector('[name=hs_callsign]').value;\n"
          "  var hs_suffix = document.querySelector('[name=hs_suffix]').value;\n"
          "  var hs_latitude = document.querySelector('[name=hs_latitude]').value;\n"
          "  var hs_longitude = document.querySelector('[name=hs_longitude]').value;\n"
          "  var hs_height = document.querySelector('[name=hs_height]').value;\n"
          "  var hs_location = document.querySelector('[name=hs_location]').value;\n"
          "  var hs_desc = document.querySelector('[name=hs_desc]').value;\n"
          "  var hs_url = document.querySelector('[name=hs_url]').value;\n"
          "  showConfirm('Save hotspot info?<br><br>Callsign: ' + hs_callsign + '-' + hs_suffix, function() {\n"
          "    fetch('/api/save-hotspot', {\n"
          "      method: 'POST',\n"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n"
          "      body: 'hs_callsign=' + encodeURIComponent(hs_callsign) + '&hs_suffix=' + encodeURIComponent(hs_suffix) + '&hs_latitude=' + hs_latitude + '&hs_longitude=' + hs_longitude + '&hs_height=' + hs_height + '&hs_location=' + encodeURIComponent(hs_location) + '&hs_desc=' + encodeURIComponent(hs_desc) + '&hs_url=' + encodeURIComponent(hs_url)\n"
          "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "  return false;\n"
          "}\n"
          "function resetHotspotInfo() {\n"
          "  showConfirm('Reset hotspot info to defaults?', function() {\n"
          "    fetch('/api/reset-hotspot', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n";

  // Save All & Reboot
  html += "function saveAllHotspotSettings() {\n"
          "  showConfirm('Save all hotspot settings and reboot?', function() {\n"
          "    var post = function(url, body) {\n"
          "      return fetch(url, { method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: body });\n"
          "    };\n"
          "    var callsign = document.getElementById('callsign').value.toUpperCase();\n"
          "    var dmrid = document.getElementById('dmrid').value;\n"
          "    var ssid = document.getElementById('ssid').value;\n"
          "    var hs_callsign = document.querySelector('[name=hs_callsign]').value;\n"
          "    var hs_suffix = document.querySelector('[name=hs_suffix]').value;\n"
          "    var hs_latitude = document.querySelector('[name=hs_latitude]').value;\n"
          "    var hs_longitude = document.querySelector('[name=hs_longitude]').value;\n"
          "    var hs_height = document.querySelector('[name=hs_height]').value;\n"
          "    var hs_location = document.querySelector('[name=hs_location]').value;\n"
          "    var hs_desc = document.querySelector('[name=hs_desc]').value;\n"
          "    var hs_url = document.querySelector('[name=hs_url]').value;\n"
          "    post('/api/save-station', 'callsign=' + encodeURIComponent(callsign) + '&dmrid=' + dmrid + '&ssid=' + ssid)\n"
          "    .then(function() { return post('/api/save-hotspot', 'hs_callsign=' + encodeURIComponent(hs_callsign) + '&hs_suffix=' + encodeURIComponent(hs_suffix) + '&hs_latitude=' + hs_latitude + '&hs_longitude=' + hs_longitude + '&hs_height=' + hs_height + '&hs_location=' + encodeURIComponent(hs_location) + '&hs_desc=' + encodeURIComponent(hs_desc) + '&hs_url=' + encodeURIComponent(hs_url)); })\n"
          "    .then(function() {\n"
          "      showAlert('All hotspot settings saved.<br><br>The device will now reboot.');\n"
          "      fetch('/api/reboot', {method: 'POST'});\n"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';\n"
          "      setTimeout(function() { location.reload(); }, 10000);\n"
          "    }).catch(function(err) { showAlert('Error saving settings: ' + err); });\n"
          "  });\n"
          "}\n";

  html += "</script>\n";

  html += "</div>";
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_HOTSPOT_H
