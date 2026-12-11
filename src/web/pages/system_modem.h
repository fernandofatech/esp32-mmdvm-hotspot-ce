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
 * MMDVM Modem Settings Page
 * Configure RF frequencies, modem serial pins/baudrate, and CW ID.
 * Station identity and hotspot location → /system-hotspot
 */

#ifndef WEB_SYSTEM_MODEM_H
#define WEB_SYSTEM_MODEM_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "src/web/include/board_presets.h"
#include "src/boards/board.h"
#include "src/system/system_rfcmd.h"

extern String userCallsign;
extern uint32_t dmrRxFreq;
extern uint32_t dmrTxFreq;
extern uint8_t dmrColorCode;
extern uint8_t dmrRfPower;
extern bool cwidEnabled;
extern uint8_t cwidIntervalMin;
extern bool cwidAtBoot;
extern bool mmdvmDebug;
extern int32_t mmdvmRxOffset;
extern int32_t mmdvmTxOffset;
extern int mmdvmRxPin;
extern int mmdvmTxPin;
extern int mmdvmBootPin;
extern int mmdvmResetPin;
extern int mmdvmWakeupPin;
extern int mmdvmBaudrate;
extern uint16_t rfTotSeconds;

String getSystemModemPageHTML()
{
  HtmlOut html;
  html.reserve(41000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Modem Settings</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-modem");

  html += "<div class='container'>"
          "<h1>Modem Settings</h1>"
          "<p>Configure MMDVM modem RF, serial hardware, and CW ID. For station identity see <a href='/system-hotspot' style='color:var(--link-color);'>Hotspot Config</a>.</p>";

  html += "<div class='admin-grid'>";

  // Card 1: RF Settings
  html += "<div class='card'>"
          "<h3>RF Settings</h3>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>RX Freq (Hz):</span>";
  html += "<input type='text' id='rx-freq' value='" + String(dmrRxFreq) + "' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>TX Freq (Hz):</span>";
  html += "<input type='text' id='tx-freq' value='" + String(dmrTxFreq) + "' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Color Code (0-15):</span>";
  html += "<input type='text' id='color-code' value='" + String(dmrColorCode) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>RF Power (0-255):</span>";
  html += "<input type='text' id='rf-power' value='" + String(dmrRfPower) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>RX correction (Hz):</span>";
  html += "<input type='text' id='rx-offset' value='" + String(mmdvmRxOffset) + "' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>TX correction (Hz):</span>";
  html += "<input type='text' id='tx-offset' value='" + String(mmdvmTxOffset) + "' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>TX time limit (s):</span>";
  html += "<input type='text' id='rf-tot' value='" + String(rfTotSeconds) + "' inputmode='numeric' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Frequency in Hz (e.g. 434000000 for 434 MHz). Color Code typically 1. "
          "RX/TX correction: small offset in Hz (e.g. -150) added to what is sent to the modem, for a modem that is slightly off frequency. Normally 0.</p>"
          "<p style='font-size:0.85em;color:#666;'>TX time limit: a transmission from your radio longer than this stops going to the network until you release PTT, in every mode, so a stuck PTT does not block the talkgroup. 0 turns it off, default 180.</p>";
  {
    bool onAir;
    float ber = dmrRfBer(onAir);
    html += "<div class='metric'><span class='metric-label'>BER of the last RF call:</span>";
    if (ber < 0) html += "<b>none yet</b>";
    else html += "<b style='color:" + String(ber < 1 ? "#28a745" : ber < 3 ? "#fd7e14" : "#dc3545") + ";'>" + String(ber, 1) + " %</b>";
    html += "</div>"
            "<p style='font-size:0.85em;color:#666;'>Choppy audio from your radio or a high BER? Calibrate on the hotspot: knob menu, Calibrate. Key up on your radio and turn the knob until the BER is lowest.</p>"
            "<p style='font-size:0.85em;color:#666;'>Console: <code>calib</code>, <code>set rxoffset -150</code></p>";
  }
  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveRfSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetRfSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 2: Modem Settings
  html += "<div class='card'>"
          "<h3>Modem Settings</h3>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Serial Baudrate:</span>";
  html += "<input type='text' id='mmdvm-baudrate' value='" + String(mmdvmBaudrate) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Modem debug log:</span>";
  html += "<label class='switch'><input type='checkbox' id='mmdvm-debug'" + String(mmdvmDebug ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>";
  // Board presets: fill in the modem pins for a known board (then Save). Values: RX, TX, BOOT0, RESET, WAKEUP.
  {
    // Shared with the setup wizard: src/web/include/board_presets.h
    int match = currentPinPreset(mmdvmRxPin, mmdvmTxPin, mmdvmBootPin, mmdvmResetPin, mmdvmWakeupPin);
    html += "<div class='metric'>"
            "<span class='metric-label'>Board preset:</span>"
            "<select id='mmdvm-preset' onchange='applyModemPreset(this)' style='max-width:60%;'>";
    html += "<option value=''" + String(match < 0 ? " selected" : "") + ">Custom</option>";
    for (int i = 0; i < PIN_PRESET_COUNT; i++) {
      const PinPreset &p = PIN_PRESETS[i];
      // Presets for the other firmware build (TFT vs ETH-Elite) are shown but cannot be picked
      bool otherBuild = p.tft != (bool)BOARD_HAS_TFT;
      html += "<option value='" + String(p.rx) + "," + String(p.tx) + "," + String(p.boot) + "," + String(p.reset) + "," +
              String(p.wakeup) + "," + String(p.flip) + "," + String(p.encA) + "," + String(p.encB) + "'" +
              (match == i ? " selected" : "") + (otherBuild ? " disabled" : "") + ">" + p.name +
              (otherBuild ? String(" (needs the ") + (p.tft ? "TFT" : "ETH-Elite") + " firmware)" : String("")) + "</option>";
    }
    html += "</select>"
            "</div>";
    html += "<p style='font-size:0.8em;color:#666;margin:4px 0 0;'>Pick your board and press Save. "
            "The commercial 1.9\" board uses GPIO 15 as modem wakeup (on a LilyGO T-Display-S3 that pin powers the display).</p>";
  }
  html += "<details style='margin-top:10px;'>"
          "<summary style='cursor:pointer;color:var(--link-color);font-size:0.9em;'>Advanced Pin Configuration</summary>"
          "<div style='margin-top:8px;'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>MMDVM RX Pin:</span>";
  html += "<input type='text' id='mmdvm-rx-pin' value='" + String(mmdvmRxPin) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>MMDVM TX Pin:</span>";
  html += "<input type='text' id='mmdvm-tx-pin' value='" + String(mmdvmTxPin) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>MMDVM BOOT Pin:</span>";
  html += "<input type='text' id='mmdvm-boot-pin' value='" + String(mmdvmBootPin) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>MMDVM RESET Pin:</span>";
  html += "<input type='text' id='mmdvm-reset-pin' value='" + String(mmdvmResetPin) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>MMDVM WAKEUP Pin:</span>";
  html += "<input type='text' id='mmdvm-wakeup-pin' value='" + String(mmdvmWakeupPin) + "' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "</div>"
          "</details>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Configure MMDVM modem serial pins and baudrate.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveModemSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetModemSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 3: CW ID
  html += "<div class='card'>"
          "<h3>CW ID</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable CW ID:</span>";
  html += "<label class='switch'><input type='checkbox' id='cwid-enabled'" + String(cwidEnabled ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Interval (min):</span>";
  html += "<input type='number' id='cwid-interval' value='" + String(cwidIntervalMin) + "' min='1' max='60' style='width:120px;padding-right:8px;'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>CW ID at startup:</span>";
  html += "<label class='switch'><input type='checkbox' id='cwid-boot'" + String(cwidAtBoot ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>";
  html += "Transmits your callsign (<b>" + userCallsign + "</b>) in Morse code at the set interval for regulatory compliance. ";
  html += "Uses the DMR TX frequency, or the POCSAG frequency when POCSAG-only mode is active. "
          "<i>CW ID at startup</i> sends your callsign once when the hotspot starts (only with a callsign set)."
          "</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveCwidSettings()'>Save</button>"
          "<button class='btn btn-primary' onclick='testCwid()'>Test Now</button>"
          "<button class='btn btn-danger' onclick='resetCwidSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  html += "</div>"; // close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllModemSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> Use <b>Save All &amp; Reboot</b> to save all cards at once, or use the individual Save buttons on each card."
          "</div>";

  // JavaScript functions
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

  // RF Settings
  html += "function saveRfSettings() {\n"
          "  var rxFreq = document.getElementById('rx-freq').value;\n"
          "  var txFreq = document.getElementById('tx-freq').value;\n"
          "  var colorCode = document.getElementById('color-code').value;\n"
          "  var rfPower = document.getElementById('rf-power').value;\n"
          "  if (!rxFreq || !/^[0-9]{8,9}$/.test(rxFreq)) { showAlert('RX Frequency must be 8-9 digits (Hz)'); return; }\n"
          "  if (!txFreq || !/^[0-9]{8,9}$/.test(txFreq)) { showAlert('TX Frequency must be 8-9 digits (Hz)'); return; }\n"
          "  if (colorCode < 0 || colorCode > 15) { showAlert('Color Code must be 0-15'); return; }\n"
          "  if (rfPower < 0 || rfPower > 255) { showAlert('RF Power must be 0-255'); return; }\n"
          "  var rxOffset = document.getElementById('rx-offset').value || '0';\n"
          "  var txOffset = document.getElementById('tx-offset').value || '0';\n"
          "  if (!/^-?[0-9]{1,6}$/.test(rxOffset) || Math.abs(rxOffset) > 100000) { showAlert('RX correction must be -100000..100000 Hz'); return; }\n"
          "  if (!/^-?[0-9]{1,6}$/.test(txOffset) || Math.abs(txOffset) > 100000) { showAlert('TX correction must be -100000..100000 Hz'); return; }\n"
          "  var tot = document.getElementById('rf-tot').value || '0';\n"
          "  if (!/^[0-9]{1,4}$/.test(tot) || tot > 3600) { showAlert('TX time limit must be 0-3600 s'); return; }\n"
          "  showConfirm('Save RF settings?<br>RX: ' + rxFreq + ' Hz<br>TX: ' + txFreq + ' Hz<br>CC: ' + colorCode + '<br>Power: ' + rfPower + '<br>Correction RX/TX: ' + rxOffset + ' / ' + txOffset + ' Hz', function() {\n"
          "    fetch('/api/save-rf-settings', {\n"
          "      method: 'POST',\n"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n"
          "      body: 'rxfreq=' + rxFreq + '&txfreq=' + txFreq + '&colorcode=' + colorCode + '&rfpower=' + rfPower + '&rxoffset=' + rxOffset + '&txoffset=' + txOffset + '&tot=' + tot\n"
          "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n"
          "function resetRfSettings() {\n";
  html += "  showConfirm('Reset RF settings to defaults?<br><br>RX Freq: " + String(DMR_RX_FREQ) + " Hz<br>TX Freq: " + String(DMR_TX_FREQ) + " Hz<br>Color Code: " + String(DMR_COLOR_CODE) + "<br>RF Power: " + String(DMR_RF_POWER) + "', function() {\n";
  html += "    fetch('/api/reset-rf-settings', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n";

  // Modem Settings
  html += "function saveModemSettings() {\n"
          "  var rxPin = document.getElementById('mmdvm-rx-pin').value;\n"
          "  var txPin = document.getElementById('mmdvm-tx-pin').value;\n"
          "  var bootPin = document.getElementById('mmdvm-boot-pin').value;\n"
          "  var resetPin = document.getElementById('mmdvm-reset-pin').value;\n"
          "  var wakeupPin = document.getElementById('mmdvm-wakeup-pin').value;\n"
          "  var baudrate = document.getElementById('mmdvm-baudrate').value;\n"
          "  showConfirm('Save modem settings?<br>RX Pin: ' + rxPin + '<br>TX Pin: ' + txPin + '<br>BOOT Pin: ' + bootPin + '<br>RESET Pin: ' + resetPin + '<br>WAKEUP Pin: ' + wakeupPin + '<br>Baudrate: ' + baudrate, function() {\n"
          "    fetch('/api/save-modem-settings', {\n"
          "      method: 'POST',\n"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n"
          "      body: 'rxpin=' + rxPin + '&txpin=' + txPin + '&bootpin=' + bootPin + '&resetpin=' + resetPin + '&wakeuppin=' + wakeupPin + '&baudrate=' + baudrate + '&debug=' + (document.getElementById('mmdvm-debug').checked ? '1' : '0') + presetFlipArg()\n"
          "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n"
          "function resetModemSettings() {\n"
          "  showConfirm('Reset modem settings to defaults?', function() {\n"
          "    fetch('/api/reset-modem-settings', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n";

  // Preset chosen: also send its screen rotation (6th value) with Save
  html += "function presetFlipArg() { var s = document.getElementById('mmdvm-preset'); if (!s || !s.value) return ''; var v = s.value.split(','); return (v.length > 5 ? '&tftflip=' + v[5] : '') + (v.length > 7 ? '&enca=' + v[6] + '&encb=' + v[7] : ''); }\n";
  // Board preset → fill in the pin fields (saved with the normal Save button)
  html += "function applyModemPreset(sel) {\n"
          "  if (!sel.value) return;\n"
          "  var v = sel.value.split(',');\n"
          "  ['mmdvm-rx-pin','mmdvm-tx-pin','mmdvm-boot-pin','mmdvm-reset-pin','mmdvm-wakeup-pin'].forEach(function(id, i) { document.getElementById(id).value = v[i]; });\n"
          "  var d = sel.closest('.card').querySelector('details'); if (d) d.open = true;\n"
          "}\n";

  // CW ID Settings
  html += "function saveCwidSettings() {\n"
          "  var enabled = document.getElementById('cwid-enabled').checked;\n"
          "  var interval = parseInt(document.getElementById('cwid-interval').value);\n"
          "  if (isNaN(interval) || interval < 1 || interval > 60) { showAlert('Interval must be 1-60 minutes'); return; }\n"
          "  showConfirm('Save CW ID settings?<br>Enabled: ' + (enabled ? 'Yes' : 'No') + '<br>Interval: ' + interval + ' min<br>At startup: ' + (document.getElementById('cwid-boot').checked ? 'Yes' : 'No'), function() {\n"
          "    fetch('/api/save-cwid-settings', {\n"
          "      method: 'POST',\n"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n"
          "      body: 'enabled=' + (enabled ? '1' : '0') + '&interval=' + interval + '&boot=' + (document.getElementById('cwid-boot').checked ? '1' : '0')\n"
          "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n"
          "function resetCwidSettings() {\n";
  html += "  showConfirm('Reset CW ID settings to defaults?<br><br>Enabled: No<br>Interval: " + String(CWID_INTERVAL_MIN) + " min<br>At startup: No', function() {\n";
  html += "    fetch('/api/reset-cwid-settings', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n"
          "  });\n"
          "}\n"
          "function testCwid() {\n";
  html += "  showConfirm('Transmit CW ID test now?<br><br>Callsign: " + userCallsign + "<br><br>Listen for Morse on your radio!', function() {\n";
  html += "    fetch('/api/test-cwid', {method: 'POST'}).then(r => r.text()).then(msg => { showAlert(msg); });\n"
          "  });\n"
          "}\n";

  // Save All & Reboot
  html += "function saveAllModemSettings() {\n"
          "  showConfirm('Save all modem settings and reboot?', function() {\n"
          "    var post = function(url, body) {\n"
          "      return fetch(url, { method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: body });\n"
          "    };\n"
          "    var rxFreq = document.getElementById('rx-freq').value;\n"
          "    var txFreq = document.getElementById('tx-freq').value;\n"
          "    var colorCode = document.getElementById('color-code').value;\n"
          "    var rfPower = document.getElementById('rf-power').value;\n"
          "    var rxPin = document.getElementById('mmdvm-rx-pin').value;\n"
          "    var txPin = document.getElementById('mmdvm-tx-pin').value;\n"
          "    var bootPin = document.getElementById('mmdvm-boot-pin').value;\n"
          "    var resetPin = document.getElementById('mmdvm-reset-pin').value;\n"
          "    var wakeupPin = document.getElementById('mmdvm-wakeup-pin').value;\n"
          "    var baudrate = document.getElementById('mmdvm-baudrate').value;\n"
          "    var cwidOn = document.getElementById('cwid-enabled').checked;\n"
          "    var cwidInterval = parseInt(document.getElementById('cwid-interval').value);\n"
          "    post('/api/save-rf-settings', 'rxfreq=' + rxFreq + '&txfreq=' + txFreq + '&colorcode=' + colorCode + '&rfpower=' + rfPower + '&rxoffset=' + (document.getElementById('rx-offset').value || '0') + '&txoffset=' + (document.getElementById('tx-offset').value || '0') + '&tot=' + (document.getElementById('rf-tot').value || '0'))\n"
          "    .then(function() { return post('/api/save-modem-settings', 'rxpin=' + rxPin + '&txpin=' + txPin + '&bootpin=' + bootPin + '&resetpin=' + resetPin + '&wakeuppin=' + wakeupPin + '&baudrate=' + baudrate + '&debug=' + (document.getElementById('mmdvm-debug').checked ? '1' : '0')); })\n"
          "    .then(function() { return post('/api/save-cwid-settings', 'enabled=' + (cwidOn ? '1' : '0') + '&interval=' + cwidInterval + '&boot=' + (document.getElementById('cwid-boot').checked ? '1' : '0')); })\n"
          "    .then(function() {\n"
          "      showAlert('All modem settings saved.<br><br>The device will now reboot.');\n"
          "      fetch('/api/reboot', {method: 'POST'});\n"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';\n"
          "      setTimeout(function() { location.reload(); }, 10000);\n"
          "    }).catch(function(err) { showAlert('Error saving settings: ' + err); });\n"
          "  });\n"
          "}\n";

  html += "</script>";

  html += "</div>"; // close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_MODEM_H
