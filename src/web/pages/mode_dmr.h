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
 * DMR Mode Configuration Page
 * Enable/disable DMR mode and configure BrandMeister network connection.
 * Station identity and hotspot location → /system-hotspot
 */

#ifndef WEB_MODE_DMR_H
#define WEB_MODE_DMR_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "src/web/include/bm_servers.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/web/pages/dmr_profiles.h"
#include "src/web/pages/mode_dmr_bm.h"

extern String dmrServer;
extern String dmrPassword;
extern String dmrServer2;
extern String dmrOptions;
extern uint16_t dmrPort;
extern uint32_t dmrRxFreq;
extern uint32_t dmrTxFreq;
extern uint8_t dmrColorCode;
extern uint8_t dmrRfPower;
extern bool modeDmrEnabled;
extern bool dmrServerEspNow;
extern uint32_t userDmrId;
extern String userCallsign;

String getModeDmrPageHTML()
{
  String html;
  html.reserve(38000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>DMR Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("mode-dmr");
  html += "<div class='container'>";
  html += "<h1>DMR Configuration</h1>";
  html += "<p>Configure DMR mode and BrandMeister network. For station identity and location see <a href='/system-hotspot' style='color:var(--link-color);'>Hotspot Config</a>.</p>";
  html += "<div class='admin-grid'>";

  // Card 1: DMR Mode Status & Enable
  html += "<div class='card'>";
  html += "<h3>DMR Status</h3>";
  html += "<div class='metric'><span class='metric-label'>Status:</span><span class='metric-value'>" + String(modeDmrEnabled ? "Enabled" : "Disabled") + "</span></div>";
  html += "<div class='metric'>";
  html += "<span class='metric-label'>Enable DMR:</span>";
  html += "<label class='switch'>";
  html += "<input type='checkbox' id='mode-dmr'" + String(modeDmrEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>";
  html += "</label>";
  html += "</div>";
  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>";
  html += "<button class='btn btn-success' onclick='saveDmrMode()'>Save &amp; Reboot</button>";
  html += "<button class='btn btn-danger' onclick='resetDmrMode()'>Reset to Defaults</button>";
  html += "</div>";
  html += "</div>";

  // Card 2: BrandMeister Network / ESP-NOW Relay
  html += "<div class='card'>";
  html += "<h3>DMR Network</h3>";
  html += "<form id='form-network' onsubmit='return saveDmrNetwork(event)'>";
  // Source selector
  html += "<div class='metric' style='margin-bottom:12px;'>";
  html += "<span class='metric-label'>DMR Source:</span>";
  html += "<label style='margin-right:16px;cursor:pointer;'>";
  html += "<input type='radio' name='dmr_source' value='brandmeister'" + String(!dmrServerEspNow ? " checked" : "") + " onchange='updateSourceMode()'> Network (Homebrew)";
  html += "</label>";
  html += "<label style='cursor:pointer;'>";
  html += "<input type='radio' name='dmr_source' value='espnow'" + String(dmrServerEspNow ? " checked" : "") + " onchange='updateSourceMode()'> ESP-NOW Relay";
  html += "</label>";
  html += "</div>";
  bool xlxOn = dmrXlx.num[0] != 0;            // XLX reflector instead of the master (mmdvm_dmr.h)
  bool isKnownServer = false;
  for (int i = 0; i < bmServerCount; i++) {
    if (dmrServer == String(bmServers[i].address)) { isKnownServer = true; break; }
  }
  // BrandMeister-only fields (hidden in ESP-NOW mode)
  html += "<div id='bm-fields'" + String(dmrServerEspNow ? " style='display:none;'" : "") + ">";
  html += "<div class='metric'><span class='metric-label'>Server:</span>";
  html += "<select id='serverSelect' style='width:60%;margin-right:8px;' onchange='updateServerField()'>";
  html += "<option value='custom'" + String(!isKnownServer && !xlxOn ? " selected" : "") + ">Custom Server (enter below)</option>";
  // Grouped by network; data-port / data-pw let the page fill the port and the public password
  const char *group = "";
  for (int i = 0; i < bmServerCount; i++) {
    if (strcmp(group, bmServers[i].network) != 0) {
      if (*group) html += "</optgroup>";
      group = bmServers[i].network;
      html += "<optgroup label='" + String(group) + "'>";
    }
    html += "<option value='" + String(bmServers[i].address) + "' data-port='" + String(bmServers[i].port) + "'";
    if (bmServers[i].password) html += " data-pw='" + String(bmServers[i].password) + "'";
    if (!xlxOn && dmrServer == String(bmServers[i].address)) html += " selected";
    html += ">" + String(bmServers[i].name) + "</option>";
  }
  if (*group) html += "</optgroup>";
  html += "<optgroup label='XLX'><option value='xlx'" + String(xlxOn ? " selected" : "") + ">XLX reflector (choose below)</option></optgroup>";
  html += "</select>";
  html += "<input type='text' id='serverInput' name='dmr_server' placeholder='IP or FQDN' value='" + dmrServer + "' style='width:38%;display:" +
          String(xlxOn ? "none" : "inline-block") + ";'>";
  html += "</div>";
  // XLX: reflector (number, from the list) and module; the master fields below stay as they are
  html += "<div id='xlx-fields'" + String(xlxOn ? "" : " style='display:none;'") + ">";
  html += "<div class='metric'><span class='metric-label'>XLX reflector:</span>";
  html += "<input type='text' id='xlx-num' list='xlx-list' maxlength='6' placeholder='e.g. 950' value='" + String(dmrXlx.num) +
          "' oninput='xlxPicked()' style='width:30%'><datalist id='xlx-list'></datalist>";
  html += "<select id='xlx-mod' style='width:22%;margin-left:8px;'>";
  for (char m = 'A'; m <= 'Z'; m++)
    html += "<option" + String(m == dmrXlx.module ? " selected" : "") + ">" + String(m) + "</option>";
  html += "</select></div>";
  html += "<p id='xlx-info' style='font-size:0.85em;opacity:0.8;'></p>";
  html += "<button class='btn btn-primary' type='button' onclick='xlxLinkNow()'>Link now (no restart)</button>";
  html += "<p style='font-size:0.85em;opacity:0.8;'>After every login the hotspot links the module with a private call (4001 to 4026 for modules A to Z). On the radio: TG 6, TS2, group call. Your BrandMeister server and password are kept for later.</p>";
  html += "</div>";
  html += "<div id='master-fields'" + String(xlxOn ? " style='display:none;'" : "") + ">";
  // The stored password never goes back to the browser: empty = keep the current one
  html += "<div class='metric'><span class='metric-label'>Port:</span><input type='text' name='dmr_port' value='" + String(dmrPort) + "' maxlength='5' pattern='\\d{1,5}'></div>";
  html += "<div class='metric'><span class='metric-label'>Password:</span><input type='password' name='dmr_password' autocomplete='new-password' placeholder='" +
          String(dmrPassword.length() ? "(saved, leave empty to keep)" : "hotspot password") + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Fallback server:</span><input type='text' name='dmr_server2' placeholder='optional, same network' value='" + htmlEscape(dmrServer2) + "'></div>";
  html += "<div class='metric'><span class='metric-label'>Options (RPTO):</span><input type='text' name='dmr_options' maxlength='255' placeholder='e.g. TS2=91;SINGLE=1 (FreeDMR)' value='" + htmlEscape(dmrOptions) + "'></div>";
  html += "<p id='net-hint' style='font-size:0.85em;opacity:0.8;'></p>";
  html += "</div>"; // end master-fields
  html += "</div>"; // end bm-fields
  html += "<div class='metric'><span class='metric-label'>RX Frequency (Hz):</span><input type='text' name='dmr_rx_freq' value='" + String(dmrRxFreq) + "' required maxlength='10' pattern='\\d{1,10}' title='Enter up to 10 digits'></div>";
  html += "<div class='metric'><span class='metric-label'>TX Frequency (Hz):</span><input type='text' name='dmr_tx_freq' value='" + String(dmrTxFreq) + "' required maxlength='10' pattern='\\d{1,10}' title='Enter up to 10 digits'></div>";
  html += "<div class='metric'><span class='metric-label'>Color Code (1-15):</span><input type='text' name='dmr_color_code' value='" + String(dmrColorCode) + "' required maxlength='2' pattern='1[0-5]|[1-9]' title='Enter 1-15'></div>";
  html += "<div class='metric'><span class='metric-label'>RF Power (0-255):</span><input type='text' name='dmr_rf_power' value='" + String(dmrRfPower) + "' required maxlength='3' pattern='25[0-5]|2[0-4][0-9]|1[0-9]{2}|[0-9]{1,2}' title='Enter 0-255'></div>";  html += "<div class='action-buttons-vertical'>";
  html += "<button class='btn btn-success' type='submit'>Save</button>";
  html += "<button class='btn btn-danger' type='button' onclick='resetDmrNetwork()'>Reset to Default</button>";
  html += "</div>";
  html += "</form>";
  html += "<div id='network-status' style='margin-top:10px;padding:10px;display:none;'></div>";
  html += "</div>";

  // Card: talkgroups. Link / drop talkgroups from the hotspot, favourites, BrandMeister catalogue
  html += R"TGCARD(
<div class='card'>
<h3>Talkgroups</h3>
<p>Linked from this hotspot: <b id='tg-linked'>-</b></p>
<div id='tg-favs'></div>
<div class='metric'><input id='tg-num' type='text' inputmode='numeric' maxlength='8' placeholder='TG number' style='width:40%'>
<button class='btn btn-success' type='button' onclick='tgLink(tgNum())'>Link</button>
<button class='btn btn-primary' type='button' onclick='tgFav(tgNum(),"")'>&#9733; Add</button></div>
<details id='tg-browse' ontoggle='tgBrowse()'><summary>Browse BrandMeister talkgroups</summary>
<div class='metric'><select id='tg-country' onchange='tgFilter()' style='width:48%'><option value=''>All countries</option></select>
<input id='tg-q' type='text' placeholder='Search name or number' oninput='tgFilter()' style='width:48%'></div>
<div id='tg-results' style='max-height:320px;overflow:auto'></div></details>
<div class='action-buttons-vertical' style='margin-top:12px'>
<button class='btn btn-danger' type='button' onclick='dmrUnlink()'>Disconnect talkgroups (4000)</button></div>
<div class='metric' style='margin-top:12px'><span class='metric-label'>One talkgroup at a time:</span>
<label class='switch'><input type='checkbox' id='dmr-single' onchange='dmrSingle(this.checked)'><span class='slider'></span></label></div>
<p style='font-size:0.85em;opacity:0.8'>Linking sends a short call with no audio to the talkgroup, like keying up on it from the radio.
With "one talkgroup at a time" the hotspot sends 4000 first, so only the new one stays linked.
On the hotspot: push the knob for the menu (Talkgroups, Disconnect TG, or Link TG of the station just heard). Console: <code>tg 91</code>, <code>unlink</code>.</p>
<div class='metric' style='margin-top:12px'><span class='metric-label'>Remote commands from my radio:</span>
<label class='switch'><input type='checkbox' id='dmr-rfcmd' onchange='dmrRfcmd(this.checked)'><span class='slider'></span></label></div>
<p style='font-size:0.85em;opacity:0.8'>A private call from your own DMR ID runs a command on the hotspot and is not sent to the network:
999001 restart, 999003 reconnect to the network, 999004 send the IP address in CW, 999005 one talkgroup at a time on/off.
Calls from other radios are ignored.</p>
</div>
<script>
var tgFavs = [], tgCat = null;
function tgNum() { return parseInt(document.getElementById('tg-num').value, 10) || 0; }
function tgEl(tag, text, cls) { var e = document.createElement(tag); if (text) e.textContent = text; if (cls) e.className = cls; return e; }
function tgBtn(text, cls, fn) { var b = tgEl('button', text, 'btn ' + cls); b.type = 'button'; b.style.margin = '2px'; b.onclick = fn; return b; }
function tgRow(tg, name, linked, buttons) {
  var r = tgEl('div', '', 'metric');
  var t = tgEl('span', (linked ? '● ' : '') + 'TG ' + tg + (name ? '  ' + name : ''), 'metric-label');
  if (linked) t.style.color = '#6ee696';
  r.appendChild(t); buttons.forEach(function(b) { r.appendChild(b); }); return r;
}
function tgLoad() {
  fetch('/api/tg-favs').then(function(r) { return r.json(); }).then(function(d) {
    tgFavs = d.favs;
    document.getElementById('tg-linked').textContent = d.xlx ? d.xlx : d.linked ? 'TG ' + d.linked : 'none';
    document.getElementById('dmr-single').checked = d.single;
    document.getElementById('dmr-rfcmd').checked = d.rfcmd;
    var box = document.getElementById('tg-favs'); box.innerHTML = '';
    tgFavs.forEach(function(f, i) {
      box.appendChild(tgRow(f.tg, f.name, f.tg == d.linked, [
        tgBtn('Link', 'btn-success', function() { tgLink(f.tg); }),
        tgBtn('✕', 'btn-danger', function() { tgFavs.splice(i, 1); tgSaveFavs(); })]));
    });
  });
}
function tgSaveFavs() {
  var s = tgFavs.map(function(f) { return f.tg + (f.name ? '=' + f.name.replace(/[;=]/g, ' ').slice(0, 23) : ''); }).join(';');
  fetch('/api/tg-favs', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'},
    body: 'favs=' + encodeURIComponent(s)}).then(tgLoad);
}
function tgFav(tg, name) {
  if (!tg) return;
  if (!name && tgCat && tgCat[tg]) name = tgCat[tg];
  if (tgFavs.some(function(f) { return f.tg == tg; })) return;
  tgFavs.push({tg: tg, name: name || ''}); tgSaveFavs();
}
function tgLink(tg) {
  if (!tg) return;
  fetch('/api/dmr-link?tg=' + tg, {method: 'POST'}).then(function(r) { return r.text(); })
    .then(function(t) { showAlert(t); setTimeout(tgLoad, 1500); });
}
function tgBrowse() {
  if (tgCat || !document.getElementById('tg-browse').open) return;
  document.getElementById('tg-results').textContent = 'Loading...';
  fetch('https://api.brandmeister.network/v2/talkgroup').then(function(r) { return r.json(); }).then(function(c) {
    tgCat = c;
    var sel = document.getElementById('tg-country');
    Object.keys(c).filter(function(k) { return k.length == 3 && +k >= 200; })
      .sort(function(a, b) { return c[a].localeCompare(c[b]); })
      .forEach(function(k) { var o = tgEl('option', c[k] + ' (' + k + ')'); o.value = k; sel.appendChild(o); });
    tgFilter();
  }).catch(function() { document.getElementById('tg-results').textContent = 'Could not load the list (internet?)'; });
}
function tgFilter() {
  if (!tgCat) return;
  var mcc = document.getElementById('tg-country').value, q = document.getElementById('tg-q').value.trim().toLowerCase();
  var keys = Object.keys(tgCat).filter(function(k) {
    if (mcc && k.indexOf(mcc) != 0) return false;
    return !q || k.indexOf(q) == 0 || tgCat[k].toLowerCase().indexOf(q) >= 0;
  }).sort(function(a, b) { return a - b; });
  var box = document.getElementById('tg-results'); box.innerHTML = '';
  keys.slice(0, 80).forEach(function(k) {
    box.appendChild(tgRow(k, tgCat[k], false, [
      tgBtn('Link', 'btn-success', function() { tgLink(+k); }),
      tgBtn('★', 'btn-primary', function() { tgFav(+k, tgCat[k]); })]));
  });
  if (keys.length > 80) box.appendChild(tgEl('p', (keys.length - 80) + ' more: narrow the search'));
}
tgLoad();
if (location.hash == '#browse') { document.getElementById('tg-browse').open = true; tgBrowse(); }
</script>
)TGCARD";
  html += getDmrProfilesCardHTML();   // configuration profiles (needs tgEl/tgBtn of the card above)

  html += getBmManagerCardHTML();   // BrandMeister / TGIF Manager (only on those networks)

  // Card 3: test transmission (TX path check without a network call)
  html += "<div class='card'>";
  html += "<h3>Test Transmission</h3>";
  html += "<p>Transmits about 2 seconds of silence on TS2 from your own DMR ID (" + String(userDmrId) +
          ") to <b>TG 9</b> (local, does not go to BrandMeister). Your radio should show your callsign and TG 9: "
          "this checks frequency, colour code and the transmit path.</p>";
  html += "<div class='action-buttons-vertical'>";
  html += "<button class='btn btn-primary' type='button' onclick='dmrTestTx()'>Test Transmission</button>";
  html += "</div>";
  html += "</div>";

  html += "</div>"; // close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>";
  html += "<button class='btn btn-success' onclick='saveAllSettings()'>Save All &amp; Reboot</button>";
  html += "</div>";
  html += "<div class='info' style='margin-top:20px'>";
  html += "<strong>Note:</strong> After changing settings, click Save All &amp; Reboot for all changes to take effect.";
  html += "</div>";

  // ===============================
  // JavaScript
  // ===============================
  html += "<script>\n";

  // Modal helpers
  html += "function showModal(contentFn) {\n";
  html += "  var overlay = document.createElement('div');\n";
  html += "  overlay.className = 'modal-overlay';\n";
  html += "  var box = document.createElement('div');\n";
  html += "  box.className = 'modal-box';\n";
  html += "  contentFn(box, function() { document.body.removeChild(overlay); });\n";
  html += "  overlay.appendChild(box);\n";
  html += "  overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); });\n";
  html += "  document.body.appendChild(overlay);\n";
  html += "}\n";
  html += "function showAlert(msg, onOk) {\n";
  html += "  showModal(function(box, close) {\n";
  html += "    box.innerHTML = '<h4>' + msg + '</h4>';\n";
  html += "    var btns = document.createElement('div'); btns.className = 'modal-buttons';\n";
  html += "    var ok = document.createElement('button'); ok.textContent = 'OK'; ok.className = 'btn btn-primary';\n";
  html += "    ok.onclick = function() { close(); if (onOk) onOk(); };\n";
  html += "    btns.appendChild(ok); box.appendChild(btns);\n";
  html += "  });\n";
  html += "}\n";
  html += "function showConfirm(msg, onYes) {\n";
  html += "  showModal(function(box, close) {\n";
  html += "    box.innerHTML = '<h4>' + msg + '</h4>';\n";
  html += "    var btns = document.createElement('div'); btns.className = 'modal-buttons';\n";
  html += "    var yes = document.createElement('button'); yes.textContent = 'Yes'; yes.className = 'btn btn-success';\n";
  html += "    yes.onclick = function() { close(); onYes(); };\n";
  html += "    var no = document.createElement('button'); no.textContent = 'Cancel'; no.className = 'btn btn-danger';\n";
  html += "    no.onclick = close;\n";
  html += "    btns.appendChild(yes); btns.appendChild(no); box.appendChild(btns);\n";
  html += "  });\n";
  html += "}\n";
  html += "function saveAndReboot(msg) {\n";
  html += "  showAlert(msg + '<br><br>The device will now reboot.', function() {\n";
  html += "    fetch('/api/reboot', {method: 'POST'});\n";
  html += "    document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';\n";
  html += "    setTimeout(function() { location.reload(); }, 10000);\n";
  html += "  });\n";
  html += "}\n";

  // Source mode toggle (BrandMeister vs ESP-NOW Relay)
  html += "function updateSourceMode() {\n";
  html += "  var espnow = document.querySelector('[name=dmr_source]:checked').value === 'espnow';\n";
  html += "  document.getElementById('bm-fields').style.display = espnow ? 'none' : '';\n";
  html += "}\n";

  // Server dropdown helper
  html += "function updateServerField() {\n";
  html += "  var sel = document.getElementById('serverSelect');\n";
  html += "  var inp = document.getElementById('serverInput');\n";
  html += "  var xlx = sel.value === 'xlx';\n";
  html += "  document.getElementById('xlx-fields').style.display = xlx ? '' : 'none';\n";
  html += "  document.getElementById('master-fields').style.display = xlx ? 'none' : '';\n";
  html += "  inp.style.display = xlx ? 'none' : 'inline-block';\n";
  html += "  if (xlx) { xlxLoad(); return; }\n";
  html += "  if (sel.value === 'custom') { inp.value = ''; inp.focus(); return; }\n";
  html += "  inp.value = sel.value;\n";
  html += "  var o = sel.options[sel.selectedIndex];\n";
  html += "  document.querySelector('[name=dmr_port]').value = o.dataset.port || '62031';\n";
  html += "  var pw = document.querySelector('[name=dmr_password]');\n";
  html += "  var hint = document.getElementById('net-hint');\n";
  html += "  if (o.dataset.pw) { pw.value = o.dataset.pw; hint.textContent = 'Public password for ' + o.parentNode.label + ' filled in.'; }\n";
  html += "  else { pw.value = ''; hint.textContent = o.parentNode.label + ' uses your personal hotspot password from its self-care page.'; }\n";
  html += "}\n";

  html += "function dmrUnlink() { fetch('/api/dmr-unlink', {method:'POST'}).then(function(r){return r.text();}).then(showAlert); }\n";
  html += "function dmrSingle(on) { fetch('/api/dmr-single?on=' + (on ? 1 : 0), {method:'POST'}); }\n";
  html += "function dmrRfcmd(on) { fetch('/api/dmr-rfcmd?on=' + (on ? 1 : 0), {method:'POST'}); }\n";
  // XLX reflector list (datalist) and the name / startup module of the one typed
  html += "var xlxList = null;\n";
  html += "function xlxOn() { return document.getElementById('serverSelect').value === 'xlx'; }\n";
  html += "function xlxNum() { var v = document.getElementById('xlx-num').value.trim().toUpperCase().replace(/^XLX/, '').trim(); return /^[0-9]{1,2}$/.test(v) ? ('00' + v).slice(-3) : v; }\n";
  html += "function xlxLoad() {\n";
  html += "  if (xlxList) return;\n";
  html += "  var info = document.getElementById('xlx-info'); info.textContent = 'Loading the XLX list...';\n";
  html += "  fetch('/api/xlx-reflectors').then(function(r) { return r.json(); }).then(function(d) {\n";
  html += "    if (d.state !== 'ready') { info.textContent = d.state === 'failed' ? 'The XLX list could not be downloaded (internet?). You can still type the number.' : 'Loading the XLX list...'; if (d.state !== 'failed') setTimeout(xlxLoad, 3000); return; }\n";
  html += "    xlxList = {}; var dl = document.getElementById('xlx-list');\n";
  html += "    d.items.forEach(function(r) { xlxList[r[0]] = r; var o = document.createElement('option'); o.value = r[0]; o.label = 'XLX' + r[0] + (r[3] ? ' ' + r[3] : ''); dl.appendChild(o); });\n";
  html += "    xlxPicked(true);\n";
  html += "  }).catch(function() { info.textContent = 'The XLX list could not be loaded.'; });\n";
  html += "}\n";
  html += "function xlxPicked(keepModule) {\n";
  html += "  var info = document.getElementById('xlx-info'), r = xlxList && xlxList[xlxNum()];\n";
  html += "  if (!xlxList) return;\n";
  html += "  if (!r) { info.textContent = xlxNum() ? 'Not in the XLX list (' + Object.keys(xlxList).length + ' reflectors).' : Object.keys(xlxList).length + ' reflectors: type a number or pick one.'; return; }\n";
  html += "  info.textContent = 'XLX' + r[0] + '  ' + r[1] + (r[3] ? '  -  ' + r[3] : '') + (r[2] ? '  (startup module ' + r[2] + ')' : '');\n";
  html += "  if (r[2] && keepModule !== true) document.getElementById('xlx-mod').value = r[2];\n";
  html += "}\n";
  html += "function xlxExtra() { return xlxOn() ? '&xlx=' + encodeURIComponent(xlxNum()) + '&xlxmod=' + document.getElementById('xlx-mod').value : ''; }\n";
  html += "function xlxLinkNow() {\n";
  html += "  if (!xlxNum()) { showAlert('Type the XLX reflector number'); return; }\n";
  html += "  fetch('/api/xlx-link', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n";
  html += "    body: 'num=' + encodeURIComponent(xlxNum()) + '&module=' + document.getElementById('xlx-mod').value})\n";
  html += "    .then(function(r) { return r.text(); }).then(function(t) { showAlert(t); setTimeout(tgLoad, 4000); });\n";
  html += "}\n";
  html += "if (xlxOn()) xlxLoad();\n";
  html += "function netExtra() {\n";
  html += "  var v = function(n) { return encodeURIComponent(document.querySelector('[name=' + n + ']').value); };\n";
  html += "  return '&port=' + v('dmr_port') + '&server2=' + v('dmr_server2') + '&options=' + v('dmr_options') + xlxExtra();\n";
  html += "}\n";

  // Card 1: DMR mode toggle
  html += "function saveDmrMode() {\n";
  html += "  var enable = document.getElementById('mode-dmr').checked;\n";
  html += "  showConfirm('Save DMR mode and reboot?', function() {\n";
  html += "    fetch('/api/mode-toggle', {\n";
  html += "      method: 'POST',\n";
  html += "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n";
  html += "      body: 'mode=dmr&enable=' + enable\n";
  html += "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); })\n";
  html += "      .catch(function() { showAlert('Failed to save settings.'); });\n";
  html += "  });\n";
  html += "}\n";
  html += "function resetDmrMode() {\n";
  html += "  showConfirm('Disable DMR mode and reboot?', function() {\n";
  html += "    fetch('/api/mode-toggle', {\n";
  html += "      method: 'POST',\n";
  html += "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n";
  html += "      body: 'mode=dmr&enable=false'\n";
  html += "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); })\n";
  html += "      .catch(function() { showAlert('Failed to reset settings.'); });\n";
  html += "  });\n";
  html += "}\n";

  // Card 2: DMR Network save/reset
  html += "function saveDmrNetwork(e) {\n";
  html += "  e.preventDefault();\n";
  html += "  var source = document.querySelector('[name=dmr_source]:checked').value;\n";
  html += "  var rxfreq = document.querySelector('[name=dmr_rx_freq]').value;\n";
  html += "  var txfreq = document.querySelector('[name=dmr_tx_freq]').value;\n";
  html += "  var colorcode = document.querySelector('[name=dmr_color_code]').value;\n";
  html += "  var rfpower = document.querySelector('[name=dmr_rf_power]').value;\n";
  html += "  if (!rxfreq || !/^\\d{1,10}$/.test(rxfreq)) { showAlert('RX Frequency must be numeric'); return false; }\n";
  html += "  if (!txfreq || !/^\\d{1,10}$/.test(txfreq)) { showAlert('TX Frequency must be numeric'); return false; }\n";
  html += "  if (!colorcode || colorcode < 1 || colorcode > 15) { showAlert('Color Code must be 1-15'); return false; }\n";
  html += "  var body = 'source=' + source + '&rxfreq=' + rxfreq + '&txfreq=' + txfreq + '&colorcode=' + colorcode + '&rfpower=' + rfpower;\n";
  html += "  var confirmMsg;\n";
  html += "  if (source === 'espnow') {\n";
  html += "    confirmMsg = 'Save DMR network settings?<br><br>Source: ESP-NOW Relay';\n";
  html += "  } else {\n";
  html += "    var server = document.getElementById('serverInput').value;\n";
  html += "    var password = document.querySelector('[name=dmr_password]').value;\n";
  html += "    if (xlxOn() && !xlxNum()) { showAlert('Type the XLX reflector number'); return false; }\n";
  html += "    if (!server && !xlxOn()) { showAlert('Server address is required'); return false; }\n";
  html += "    body += '&server=' + encodeURIComponent(server) + '&password=' + encodeURIComponent(password) + netExtra();\n";
  html += "    confirmMsg = 'Save DMR network settings?<br><br>' + (xlxOn() ? 'XLX' + xlxNum() + ' module ' + document.getElementById('xlx-mod').value : 'Server: ' + server);\n";
  html += "  }\n";
  html += "  showConfirm(confirmMsg, function() {\n";
  html += "    fetch('/api/save-dmr-network', {\n";
  html += "      method: 'POST',\n";
  html += "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},\n";
  html += "      body: body\n";
  html += "    }).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n";
  html += "  });\n";
  html += "  return false;\n";
  html += "}\n";
  html += "function resetDmrNetwork() {\n";
  html += "  showConfirm('Reset BrandMeister network settings to defaults?', function() {\n";
  html += "    fetch('/api/reset-dmr-network', {method: 'POST'}).then(r => r.text()).then(msg => { saveAndReboot(msg); });\n";
  html += "  });\n";
  html += "}\n";

  html += "function dmrTestTx() {\n";
  html += "  showConfirm('Transmit a DMR test now?<br><br>From " + userCallsign + " (" + String(userDmrId) + ") to TG 9, TS2, about 2 seconds.<br><br>Set your radio to TS2 / TG 9 and listen.', function() {\n";
  html += "    fetch('/api/dmr-test-tx', {method: 'POST'}).then(r => r.text()).then(msg => { showAlert(msg); });\n";
  html += "  });\n";
  html += "}\n";

  // Save All & Reboot
  html += "function saveAllSettings() {\n";
  html += "  showConfirm('Save all DMR settings and reboot?', function() {\n";
  html += "    var post = function(url, body) {\n";
  html += "      return fetch(url, { method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: body });\n";
  html += "    };\n";
  html += "    var enable = document.getElementById('mode-dmr').checked;\n";
  html += "    var source = document.querySelector('[name=dmr_source]:checked').value;\n";
  html += "    var rxfreq = document.querySelector('[name=dmr_rx_freq]').value;\n";
  html += "    var txfreq = document.querySelector('[name=dmr_tx_freq]').value;\n";
  html += "    var colorcode = document.querySelector('[name=dmr_color_code]').value;\n";
  html += "    var rfpower = document.querySelector('[name=dmr_rf_power]').value;\n";
  html += "    var netBody = 'source=' + source + '&rxfreq=' + rxfreq + '&txfreq=' + txfreq + '&colorcode=' + colorcode + '&rfpower=' + rfpower;\n";
  html += "    if (source !== 'espnow') {\n";
  html += "      var server = document.getElementById('serverInput').value;\n";
  html += "      var password = document.querySelector('[name=dmr_password]').value;\n";
  html += "      netBody += '&server=' + encodeURIComponent(server) + '&password=' + encodeURIComponent(password) + netExtra();\n";
  html += "    }\n";
  html += "    post('/api/mode-toggle', 'mode=dmr&enable=' + enable)\n";
  html += "    .then(function() { return post('/api/save-dmr-network', netBody); })\n";
  html += "    .then(function() {\n";
  html += "      showAlert('All DMR settings saved.<br><br>The device will now reboot.');\n";
  html += "      fetch('/api/reboot', {method: 'POST'});\n";
  html += "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';\n";
  html += "      setTimeout(function() { location.reload(); }, 10000);\n";
  html += "    }).catch(function(err) { showAlert('Error saving settings: ' + err); });\n";
  html += "  });\n";
  html += "}\n";

  html += "</script>\n";

  html += "</div>";
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_MODE_DMR_H
