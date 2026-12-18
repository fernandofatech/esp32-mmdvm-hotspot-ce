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
 * C4FM > DMR cross mode page: make it the active mode, pick the DMR talkgroup (a number or one of the
 * favourite talkgroups), state and counters. Uses /api/mode-core, /api/mode-select and
 * /api/ysf2dmr-* (web_handlers_ysf2dmr.cpp).
 */
#ifndef WEB_MODE_YSF2DMR_H
#define WEB_MODE_YSF2DMR_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "src/mmdvm/mmdvm_mode.h"
#include "src/mmdvm/mmdvm_dmr.h"
#include "src/mmdvm/mmdvm_ysf2dmr.h"
#include "src/system/system_tgdir.h"        // BrandMeister talkgroup list (/api/bm-talkgroups)

String getModeYsf2DmrPageHTML()
{
  HtmlOut html;
  html.reserve(12000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>C4FM to DMR</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("mode-ysf2dmr");

  html += "<div class='container'>"
          "<h1>C4FM to DMR (cross mode)</h1>"
          "<div id='x-msg' class='info' style='display:none;margin-bottom:15px;'></div>"
          "<p>A Yaesu C4FM radio talks on a DMR talkgroup through the DMR network you already set up. Set the radio to DN (digital narrow): VW / FR voice cannot be converted without a vocoder.</p>"
          "<div class='admin-grid'>";

  // Card 1: status and the active mode
  bool on = mmdvmActiveMode == MMDVM_MODE_YSF2DMR;
  html += "<div class='card'>"
          "<h3>Cross mode status</h3>";
  html += "<div class='metric'><span class='metric-label'>Active mode:</span><span class='metric-value' id='x-mode'>" + String(mmdvmModeName(mmdvmActiveMode)) + "</span></div>";
  html += "<div class='metric'><span class='metric-label'>Talkgroup:</span><span class='metric-value' id='x-tg'>-</span></div>"
          "<div class='metric'><span class='metric-label'>DMR network:</span><span class='metric-value' id='x-net'>-</span></div>"
          "<div class='metric'><span class='metric-label'>Now:</span><span class='metric-value' id='x-now'>-</span></div>"
          "<div class='metric'><span class='metric-label'>Calls (radio / network):</span><span class='metric-value' id='x-calls'>-</span></div>"
          "<div class='metric'><span class='metric-label'>Frames not in DN:</span><span class='metric-value' id='x-notdn'>-</span></div>"
          "<div class='metric'><span class='metric-label'>Note:</span><span class='metric-value' id='x-note'>-</span></div>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>";
  html += "<button class='btn btn-success' id='x-on' onclick='xMode(\"ysf2dmr\")'" + String(on ? " style='display:none'" : "") + ">Make C4FM to DMR the active mode</button>";
  html += "<button class='btn btn-secondary' id='x-off' onclick='xMode(\"dmr\")'" + String(on ? "" : " style='display:none'") + ">Back to DMR</button>";
  html += "</div>"
          "</div>";

  // Card 2: talkgroup
  html += "<div class='card'>"
          "<h3>DMR talkgroup</h3>";
  html += "<div class='metric'><span class='metric-label'>Talkgroup:</span><input id='x-num' type='text' maxlength='8' inputmode='numeric' value='" + String(ysf2dmrTg ? String(ysf2dmrTg) : String("")) + "'></div>";
  html += "<button class='btn btn-success' type='button' onclick='xSetTg(document.getElementById(\"x-num\").value)'>Use this talkgroup</button>";
  html += "<p style='font-size:0.85em;opacity:0.8;'>One talkgroup at a time, on time slot 2, with your DMR ID " + String(userDmrId) + ". When the mode is active the hotspot links the talkgroup on the network at once, so you hear it before you talk.</p>";
  html += "<h4 style='margin-top:15px;'>Favourite talkgroups</h4>"
          "<div id='x-favs'>";
  if (!dmrFavoriteCount) html += "<p style='font-size:0.85em;opacity:0.8;'>No favourite talkgroups yet (DMR page).</p>";
  for (int i = 0; i < dmrFavoriteCount; i++) {
    String tg = String(dmrFavorites[i].tg);
    html += "<div class='metric'><span class='metric-label'><b>TG " + tg + "</b> <span style='opacity:0.7'>" + htmlEscape(dmrFavorites[i].name) +
            "</span></span><button class='btn btn-success' style='padding:2px 10px' onclick='xSetTg(" + tg + ")'>Use</button></div>";
  }
  html += "</div>";
  // The whole BrandMeister list with a Use button (from upstream edbaef6, PD2EMC)
  html += "<h4 style='margin-top:15px;'>BrandMeister talkgroups</h4>"
          "<div class='metric'><input id='tg-q' type='text' placeholder='Search name or number' style='width:100%' oninput='tgSearchSoon()'></div>"
          "<div class='metric'><span class='metric-label'>Region:</span><select id='tg-g' onchange='tgSearch()'><option value=''>All</option></select></div>"
          "<p id='tg-state' style='font-size:0.85em;opacity:0.8;'>Loading the talkgroup list...</p>"
          "<div id='tg-list' style='max-height:320px;overflow-y:auto;'></div>"
          "</div>";
  tgDirRequest();                                  // cache (LittleFS) or download, as on the DMR page

  // Card 3: how to
  html += "<div class='card'>"
          "<h3>Radio setup</h3>"
          "<p>1. Set the radio to the hotspot frequency, digital mode DN (not VW), DG-ID 00.</p>"
          "<p>2. Make C4FM to DMR the active mode and pick the talkgroup here, on the screen or with the console command xmode tg.</p>"
          "<p>3. Talk: the call goes to the talkgroup with your DMR ID. Calls on the talkgroup come back to the radio with the callsign of the DMR station.</p>"
          "<p style='font-size:0.85em;opacity:0.8;'>TX level, hang time and low deviation are the ones of the YSF page. "
          "Needs a direct DMR network login (not DMR from the UniversalMesh).</p>"
          "</div>";

  html += "</div>";  // admin-grid

  html += R"XJS(
<script>
function showAlert(m){var e=document.getElementById('x-msg');e.textContent=m;e.style.display='';clearTimeout(e._t);e._t=setTimeout(function(){e.style.display='none';},6000);}
function post(u,b){return fetch(u,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:b||''});}
function txt(r){return r.text().then(function(t){if(!r.ok)throw t;return t;});}
function xMode(m){post('/api/mode-select','mode='+m).then(function(r){return r.text();}).then(function(t){showAlert(t);setTimeout(xStatus,1500);});}
function xSetTg(tg){post('/api/ysf2dmr-tg','tg='+encodeURIComponent(String(tg).trim())).then(txt).then(function(t){showAlert(t);setTimeout(xStatus,800);}).catch(showAlert);}
function xStatus(){
  fetch('/api/mode-core').then(function(r){return r.json();}).then(function(j){
    document.getElementById('x-mode').textContent=j.active_name+(j.switching?' ...':'');
    var on=j.active==='ysf2dmr';
    document.getElementById('x-on').style.display=on?'none':'';
    document.getElementById('x-off').style.display=on?'':'none';
  }).catch(function(){});
  fetch('/api/ysf2dmr-status').then(function(r){return r.json();}).then(function(x){
    document.getElementById('x-tg').textContent=x.tg?('TG '+x.tg):'none chosen yet';
    document.getElementById('x-net').textContent=x.mesh?'Not possible: DMR comes from the UniversalMesh':x.network?'Connected':x.active?'Not connected':'Standby (logs in when this mode is active)';
    document.getElementById('x-now').textContent=x.rf?'radio talking (C4FM > DMR)':x.net?'DMR call to the radio (DMR > C4FM)':'idle';
    document.getElementById('x-calls').textContent=x.rf_calls+' / '+x.net_calls;
    document.getElementById('x-notdn').textContent=x.not_dn;
    document.getElementById('x-note').textContent=x.notice||(x.mesh?'This mode needs a direct DMR network login: set BrandMeister (or another master) instead of the UniversalMesh on the DMR page':'-');
  }).catch(function(){});
}
var tgT=0,tgGroupsDone=false;
function tgEsc(s){return String(s).replace(/[&<>"']/g,function(c){return{'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c];});}
function tgSearchSoon(){clearTimeout(tgT);tgT=setTimeout(tgSearch,400);}
function tgSearch(){
  var q=document.getElementById('tg-q').value.trim(),g=document.getElementById('tg-g').value;
  fetch('/api/bm-talkgroups?q='+encodeURIComponent(q)+(g!==''?'&g='+g:'')).then(function(r){return r.json();}).then(function(j){
    var st=document.getElementById('tg-state');
    if(!tgGroupsDone&&j.groups.length){tgGroupsDone=true;var s=document.getElementById('tg-g');
      j.groups.forEach(function(x){var o=document.createElement('option');o.value=x.k;o.textContent=x.n+' ('+x.c+')';s.appendChild(o);});}
    if(j.state==='loading'){st.textContent='Loading the talkgroup list...';setTimeout(tgSearch,3000);}
    else if(j.state==='failed')st.textContent='The talkgroup list could not be downloaded from BrandMeister, trying again later.';
    else st.textContent=j.matched>j.items.length?j.items.length+' of '+j.matched+' shown, search to narrow down':j.matched+' talkgroups';
    var out=[];
    j.items.forEach(function(t){out.push('<div class="metric"><span class="metric-label"><b>TG '+t.tg+'</b> <span style="opacity:0.7">'+tgEsc(t.n)+'</span></span><button class="btn btn-success" style="padding:2px 10px" onclick="document.getElementById(\'x-num\').value='+t.tg+';xSetTg('+t.tg+')">Use</button></div>');});
    document.getElementById('tg-list').innerHTML=out.join('');
  }).catch(function(){setTimeout(tgSearch,5000);});
}
tgSearch();xStatus();setInterval(xStatus,3000);
</script>
)XJS";

  html += "</div>";
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_MODE_YSF2DMR_H
