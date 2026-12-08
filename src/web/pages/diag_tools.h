/*
 * diag_tools.h - "Diagnostics" card of the System Status page: network jitter test and support file
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (ideas from Pi-Star / WPSD). Data: /api/jitter, /api/support-bundle.
 */
#ifndef WEB_DIAG_TOOLS_H
#define WEB_DIAG_TOOLS_H

#include <Arduino.h>

inline String getDiagToolsHTML()
{
  String h;
  h.reserve(4200);
  h += "<div class='card' id='diag-tools' style='margin-top:20px;'>";
  h += "<h3>Diagnostics</h3>";
  h += "<p style='font-size:0.9em;'>Network jitter test: 30 pings to the DMR master, one per second. Shows whether your internet connection is steady enough for clean voice.</p>";
  h += "<button class='btn' id='jit-btn' onclick='jitStart()'>Run jitter test</button>";
  h += "<div id='jit-run' style='display:none;margin:8px 0;'><span>Testing...</span> <span id='jit-prog'></span></div>";
  h += "<div id='jit-err' style='display:none;margin:8px 0;color:#dc3545;'>The connection to the master was lost during the test.</div>";
  h += "<div id='jit-nc' style='display:none;margin:8px 0;color:#dc3545;'>Not connected to a DMR master: the test needs a working connection.</div>";
  h += "<div id='jit-busy' style='display:none;margin:8px 0;'>A test is already running.</div>";
  h += "<div id='jit-res' style='display:none;margin:8px 0;'>";
  h += "<div class='metric'><span class='metric-label'>Round trip</span><span class='metric-value'><span>min</span> <b id='jit-min'></b> ms &middot; <span>avg</span> <b id='jit-avg'></b> ms &middot; <span>max</span> <b id='jit-max'></b> ms</span></div>";
  h += "<div class='metric'><span class='metric-label'>Jitter</span><span class='metric-value'><b id='jit-jit'></b> ms</span></div>";
  h += "<div class='metric'><span class='metric-label'>Lost pings</span><span class='metric-value'><b id='jit-lost'></b></span></div>";
  h += "<div class='metric'><span class='metric-label'>Verdict</span><span class='metric-value'>";
  h += "<b id='jit-v0' style='display:none;color:#28a745;'>Good for voice</b>";
  h += "<b id='jit-v1' style='display:none;color:#fd7e14;'>May sound robotic</b>";
  h += "<b id='jit-v2' style='display:none;color:#dc3545;'>Bad: expect broken audio</b>";
  h += "</span></div></div>";
  h += "<hr style='margin:15px 0;border:none;border-top:1px solid var(--border-color);'>";
  h += "<p style='font-size:0.9em;'>Support file: version, status, diagnosis, counters, settings and the recent log in one text file. Passwords, keys and tokens are removed. Attach it to your bug report.</p>";
  h += "<a class='btn' href='/api/support-bundle' style='display:inline-block;text-decoration:none;'>Download support file</a>";
  h += "</div>";
  h += "<script>";
  h += "var jitTimer=null;";
  h += "function jitShow(id,on){var e=document.getElementById(id);if(e)e.style.display=on?'':'none';}";
  h += "function jitPoll(){fetch('/api/jitter').then(function(r){return r.json();}).then(function(d){";
  h += "if(d.state==='running'){jitShow('jit-run',1);document.getElementById('jit-prog').textContent=(d.sent||0)+'/'+d.total;jitTimer=setTimeout(jitPoll,1000);return;}";
  h += "jitShow('jit-run',0);document.getElementById('jit-btn').disabled=false;";
  h += "if(d.state==='aborted'){jitShow('jit-err',1);return;}";
  h += "if(d.state!=='done')return;";
  h += "['min','avg','max'].forEach(function(k){document.getElementById('jit-'+k).textContent=d[k];});";
  h += "document.getElementById('jit-jit').textContent=d.jitter;";
  h += "document.getElementById('jit-lost').textContent=d.lost+' / '+d.sent+' ('+d.loss_pct+' %)';";
  h += "for(var i=0;i<3;i++)jitShow('jit-v'+i,d.verdict===i);jitShow('jit-res',1);";
  h += "}).catch(function(){jitTimer=setTimeout(jitPoll,2000);});}";
  h += "function jitStart(){jitShow('jit-err',0);jitShow('jit-nc',0);jitShow('jit-busy',0);jitShow('jit-res',0);";
  h += "fetch('/api/jitter',{method:'POST'}).then(function(r){return r.text().then(function(t){return {ok:r.ok,t:t};});}).then(function(x){";
  h += "if(!x.ok){jitShow(x.t.indexOf('running')>=0?'jit-busy':'jit-nc',1);if(x.t.indexOf('running')>=0)jitPoll();return;}";
  h += "document.getElementById('jit-btn').disabled=true;clearTimeout(jitTimer);jitPoll();});}";
  h += "jitPoll();";
  h += "</script>";
  return h;
}

#endif // WEB_DIAG_TOOLS_H
