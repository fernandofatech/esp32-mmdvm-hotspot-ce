/*
 * dmr_profiles.h - "Profiles" card of the DMR page (configuration profiles, system_profiles.h)
 *
 * Save the current network/radio settings as a profile, load, rename and delete profiles. The card
 * reads /api/profiles; passwords never come back to the browser (only "password saved").
 * Requested by users (like the profile manager of WPSD).
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#ifndef WEB_DMR_PROFILES_H
#define WEB_DMR_PROFILES_H

#include <Arduino.h>

inline String getDmrProfilesCardHTML()
{
  return R"PROFCARD(
<div class='card' id='profiles'>
<h3>Profiles</h3>
<p>A profile keeps the network and radio settings of one place: DMR network, server and fallback, port, password, options, hotspot ID suffix, frequencies, color code, RF power, favourite talkgroups, one talkgroup at a time and the talkgroup linked now. Wi-Fi, web login, screen and services are not part of it.</p>
<div id='prof-list'></div>
<div class='metric'><select id='prof-slot' style='width:32%'></select>
<input id='prof-name' type='text' maxlength='16' placeholder='Profile name' style='width:62%'></div>
<p style='font-size:0.9em'><span>Saving stores the settings in use now:</span> <b id='prof-cur' data-noi18n='1'></b></p>
<div class='action-buttons-vertical'>
<button class='btn btn-success' type='button' onclick='profSave()'>Save current settings as this profile</button></div>
<p style='font-size:0.85em;opacity:0.8'>The name does not choose the network. To make a profile for another network: set that network (server and its password) in the DMR network card and save it, wait for it to connect, then save it here under a new number.</p>
<p style='font-size:0.85em;opacity:0.8'>Loading a profile saves its settings as the current ones and logs in to its network again, without a restart (a restart only when it switches between a network and the ESP-NOW relay).
On the hotspot: push the knob, Profiles. Console: <code>profile list</code>, <code>profile load 2</code>.</p>
</div>
<script>
var profData = null;
function profPost(url, body, then) {
  fetch(url, {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: body})
    .then(function(r) { return r.text(); }).then(function(t) { showAlert(t); if (then) then(t); profLoad(); });
}
function profMhz(hz) { return (hz / 1000000).toFixed(4) + ' MHz'; }
function profLoad() {
  fetch('/api/profiles').then(function(r) { return r.json(); }).then(function(d) {
    profData = d;
    document.getElementById('prof-cur').textContent = d.cur_network + (d.cur_server && d.cur_server != d.cur_network ? ' (' + d.cur_server + ')' : '') + ' · ' + profMhz(d.cur_tx);
    var box = document.getElementById('prof-list'); box.innerHTML = '';
    if (!d.profiles.length) {
      var e = document.createElement('p'); e.style.opacity = '0.8';
      e.textContent = 'No profiles yet: choose a number, give it a name and save the current settings.';
      box.appendChild(e);
    }
    d.profiles.forEach(function(p) {
      var r = tgEl('div', '', 'metric'); r.style.flexWrap = 'wrap';
      var act = p.n == d.active;
      var t = tgEl('span', (act ? '● ' : '') + p.n + '  ' + p.name, 'metric-label');
      t.setAttribute('data-noi18n', '1');
      if (act) t.style.color = '#6ee696';
      var info = tgEl('span', '');
      info.setAttribute('data-noi18n', '1');
      info.style.fontSize = '0.85em'; info.style.opacity = '0.85'; info.style.width = '100%';
      var parts = [p.espnow ? 'ESP-NOW' : p.network + (p.server && p.server != p.network ? ' (' + p.server + ')' : ''),
        p.rx == p.tx ? profMhz(p.tx) : 'RX ' + profMhz(p.rx) + ' / TX ' + profMhz(p.tx), 'CC ' + p.cc,
        p.tg ? 'TG ' + p.tg : '', p.favs + ' ★'];
      info.textContent = parts.filter(function(x) { return x; }).join(' · ');
      r.appendChild(t);
      r.appendChild(tgBtn('Load', 'btn-success', function() { profPost('/api/profile-load', 'n=' + p.n); }));
      r.appendChild(tgBtn('Rename', 'btn-primary', function() {
        var nm = prompt('New name (up to 16 characters)', p.name);
        if (nm) profPost('/api/profile-rename', 'n=' + p.n + '&name=' + encodeURIComponent(nm));
      }));
      r.appendChild(tgBtn('Delete', 'btn-danger', function() {
        showConfirm('Delete this profile?', function() { profPost('/api/profile-delete', 'n=' + p.n); });
      }));
      r.appendChild(info);
      box.appendChild(r);
    });
    var sel = document.getElementById('prof-slot'), keep = sel.value; sel.innerHTML = '';
    for (var n = 1; n <= d.max; n++) {
      var p = d.profiles.filter(function(x) { return x.n == n; })[0];
      var o = document.createElement('option'); o.value = n;
      o.textContent = n + (p ? ': ' + p.name : '');
      sel.appendChild(o);
    }
    sel.value = keep || d.free || d.active || 1;
  });
}
function profSave() {
  var n = document.getElementById('prof-slot').value, nm = document.getElementById('prof-name').value;
  var used = profData && profData.profiles.some(function(x) { return x.n == n; });
  var go = function() {
    profPost('/api/profile-save', 'n=' + n + '&name=' + encodeURIComponent(nm), function() {
      document.getElementById('prof-name').value = '';
    });
  };
  // a name that names another network than the one in use: almost always a mistake
  var nets = ['brandmeister', 'tgif', 'freedmr', 'adn', 'systemx', 'freestar', 'xlx', 'dmr+', 'quadnet', 'phoenix'];
  var cur = ((profData && profData.cur_network) || '').toLowerCase().replace(/\s/g, '');
  var other = nets.filter(function(x) { return nm.toLowerCase().replace(/\s/g, '').indexOf(x) >= 0 && cur.indexOf(x) < 0; })[0];
  var ask = function() { if (used) showConfirm('Replace this profile with the current settings?', go); else go(); };
  if (other) showConfirm('The network in use now is ' + profData.cur_network + ', not ' + nm + '. This profile would connect to ' + profData.cur_network + '. Save it anyway?', ask);
  else ask();
}
profLoad();
</script>
)PROFCARD";
}

#endif // WEB_DMR_PROFILES_H
