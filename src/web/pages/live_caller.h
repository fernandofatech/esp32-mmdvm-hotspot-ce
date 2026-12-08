/*
 * live_caller.h - /live: full-screen "who is talking now" page for a tablet or phone
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (idea from Pi-Star / WPSD). Polls /api/live (current call + last 10 heard);
 * texts are translated in the browser by /i18n.js like every other page.
 */
#ifndef WEB_LIVE_CALLER_H
#define WEB_LIVE_CALLER_H

#include <Arduino.h>
#include "include/config.h"
#include "src/web/include/country_codes.h"

inline String getLiveCallerPageHTML()
{
  String h;
  h.reserve(16000);
  h += "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>";
  h += "<meta name='viewport' content='width=device-width, initial-scale=1, viewport-fit=cover'>";
  h += "<meta name='theme-color' content='#0b0f14'><meta name='apple-mobile-web-app-capable' content='yes'>";
  h += "<title>Live Caller</title>";
  h += "<style>";
  h += "html,body{margin:0;height:100%;background:#0b0f14;color:#e8edf2;font-family:-apple-system,'Segoe UI',Roboto,Helvetica,Arial,sans-serif;overflow:hidden}";
  h += "#wrap{display:flex;flex-direction:column;height:100%;box-sizing:border-box;padding:2vh 3vw}";
  h += "#top{display:flex;align-items:center;gap:2vw;font-size:clamp(14px,2.2vh,22px);color:#8a96a3}";
  h += "#top a{color:#8a96a3;text-decoration:none;border:1px solid #2a3440;border-radius:8px;padding:4px 10px}";
  h += "#chip{font-weight:700;padding:4px 14px;border-radius:999px;background:#2a3440;color:#cfd8e3;letter-spacing:1px}";
  h += "#chip.rf{background:#1f8a4c;color:#fff}#chip.net{background:#c0392b;color:#fff}";
  h += "#me{flex:1}";
  h += "#main{flex:1;display:flex;flex-direction:column;justify-content:center;align-items:center;text-align:center;min-height:0}";
  h += "#call{font-size:clamp(48px,17vh,220px);font-weight:800;letter-spacing:.04em;line-height:1;white-space:nowrap}";
  h += "#flag{font-size:.8em;margin-right:.15em;vertical-align:.05em}";
  h += "#name{font-size:clamp(22px,7vh,80px);font-weight:600;margin-top:1.5vh}";
  h += "#loc{font-size:clamp(16px,4.2vh,48px);color:#9fb0c0;margin-top:1vh}";
  h += "#route{display:flex;gap:3vw;justify-content:center;align-items:baseline;flex-wrap:wrap;margin-top:3vh;font-size:clamp(16px,4.5vh,52px)}";
  h += ".lbl{color:#7d8a97;font-size:.6em;text-transform:uppercase;letter-spacing:.08em;margin-right:.4em}";
  h += "#dur{font-variant-numeric:tabular-nums;font-weight:700}";
  h += "#alias{margin-top:2vh;font-size:clamp(14px,3vh,34px);color:#c9b458}";
  h += "#idle{display:none;flex:1;flex-direction:column;min-height:0}";
  h += "#idle h2{margin:1vh 0 1.5vh;font-size:clamp(18px,4vh,40px);color:#8a96a3;font-weight:600}";
  h += "#list{flex:1;overflow:auto}";
  h += ".row{display:grid;grid-template-columns:1.2fr 1.3fr 1.2fr .8fr;gap:2vw;align-items:baseline;padding:1vh 0;border-bottom:1px solid #1c242d;font-size:clamp(14px,3.4vh,34px)}";
  h += ".row .c{font-weight:700;white-space:nowrap}.row .n,.row .t{color:#b8c4cf;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.row .a{color:#7d8a97;text-align:right;white-space:nowrap}";
  h += ".tag{font-size:.55em;font-weight:700;border-radius:4px;padding:1px 6px;margin-left:.5em;vertical-align:.2em}";
  h += ".tag.rf{background:#1f8a4c;color:#fff}.tag.net{background:#3d4955;color:#fff}";
  h += "#empty{color:#7d8a97;font-size:clamp(16px,3.5vh,34px);margin-top:4vh;text-align:center}";
  h += "#err{display:none;color:#e67e22;font-size:clamp(12px,2vh,20px)}";
  h += "@media (orientation:portrait){.row{grid-template-columns:1.2fr 1fr .8fr}.row .t{display:none}}";
  h += "</style>";
  h += "<script src='/i18n.js?v=" + String(CE_VERSION) + "' defer></script>";
  h += "</head><body><div id='wrap'>";
  h += "<div id='top'><span id='chip'>Idle</span><span id='me'></span><span id='err'>Connection lost, retrying</span>";
  h += "<a href='#' onclick='fs();return false;' title='Full screen'>&#x26F6;</a><a href='/'>Dashboard</a></div>";
  // Active call
  h += "<div id='main' style='display:none'>";
  h += "<div id='call'></div><div id='name'></div><div id='loc'></div>";
  h += "<div id='route'><span id='tgw'></span><span id='slotw'><span class='lbl'>Slot</span><b id='slot'></b></span><span id='dur'>0:00</span></div>";
  h += "<div id='alias'></div>";
  h += "</div>";
  // Idle: last heard
  h += "<div id='idle'><h2>Last heard</h2><div id='list'></div><div id='empty' style='display:none'>Nobody heard yet</div></div>";
  h += "</div>";
  h += "<script>";
  h += getCountryFlagJS();
  h += "function esc(s){return String(s==null?'':s).replace(/[&<>\"']/g,function(c){return '&#'+c.charCodeAt(0)+';';});}";
  h += "function fs(){var d=document.documentElement;if(document.fullscreenElement){document.exitFullscreen();}else if(d.requestFullscreen){d.requestFullscreen().catch(function(){});}}";
  h += "function mmss(s){return Math.floor(s/60)+':'+(s%60<10?'0':'')+s%60;}";
  h += "function ago(s){if(s<60)return '<span>'+s+'</span> <span>s ago</span>';if(s<3600)return '<span>'+Math.floor(s/60)+'</span> <span>min ago</span>';"
       "if(s<86400)return '<span>'+Math.floor(s/3600)+'</span> <span>h ago</span>';return '<span>'+Math.floor(s/86400)+'</span> <span>d ago</span>';}";
  h += "function tgHtml(x){if(!x.tg)return '';if(!x.group)return '<span class=\"lbl\">Private call</span>'+esc(x.tg);"
       "return '<span class=\"lbl\">Talkgroup</span><b>'+esc(x.tg)+'</b>'+(x.tgname?' <span>'+esc(x.tgname)+'</span>':'');}";
  h += "var start=0,lastCall='';";
  h += "function show(d){";
  h += "  var chip=document.getElementById('chip');document.getElementById('me').textContent=d.callsign||'';";
  h += "  var a=d.active&&d.current;";
  h += "  document.getElementById('main').style.display=a?'flex':'none';document.getElementById('idle').style.display=a?'none':'flex';";
  h += "  if(a){var c=d.current;";
  h += "    chip.className=c.rf?'rf':'net';chip.innerHTML=c.rf?'<span>RF</span>':'<span>Network</span>';";
  h += "    var key=c.id+'/'+c.tg;if(key!==lastCall){lastCall=key;start=Date.now()-(d.elapsed||0)*1000;}";
  h += "    var f=countryFlag(c.country||'');";
  h += "    document.getElementById('call').innerHTML=(f?'<span id=\"flag\">'+f+'</span>':'')+esc(c.callsign||c.id);";
  h += "    document.getElementById('name').textContent=c.name||'';";
  h += "    document.getElementById('loc').textContent=[c.city,c.state,c.country].filter(Boolean).join(', ');";
  h += "    document.getElementById('tgw').innerHTML=tgHtml(c);";
  h += "    document.getElementById('slotw').style.display=c.slot?'':'none';document.getElementById('slot').textContent=c.slot||'';";
  h += "    document.getElementById('alias').innerHTML=c.alias&&c.alias!==c.callsign?'<span class=\"lbl\">Talker alias</span>'+esc(c.alias):'';";
  h += "  }else{lastCall='';chip.className='';chip.innerHTML='<span>Idle</span>';";
  h += "    var hs=d.heard||[],r='';";
  h += "    for(var i=0;i<hs.length;i++){var x=hs[i],f=countryFlag(x.country||'');";
  h += "      r+='<div class=\"row\"><span class=\"c\">'+(f?f+' ':'')+esc(x.callsign)+'<span class=\"tag '+(x.rf?'rf\">RF':'net\">NET')+'</span></span>';";
  h += "      r+='<span class=\"n\">'+esc([x.name,x.city||x.country].filter(Boolean).join(', '))+'</span>';";
  h += "      r+='<span class=\"t\">'+tgHtml(x)+'</span><span class=\"a\">'+ago(x.ago)+'</span></div>';}";
  h += "    document.getElementById('list').innerHTML=r;document.getElementById('empty').style.display=hs.length?'none':'';";
  h += "  }";
  h += "}";
  h += "setInterval(function(){if(lastCall)document.getElementById('dur').textContent=mmss(Math.floor((Date.now()-start)/1000));},500);";
  h += "function poll(){var ac=new AbortController(),to=setTimeout(function(){ac.abort();},8000);";
  h += "fetch('/api/live',{signal:ac.signal}).then(function(r){if(!r.ok)throw 0;return r.json();}).then(function(d){document.getElementById('err').style.display='none';show(d);})";
  h += ".catch(function(){document.getElementById('err').style.display='';}).then(function(){clearTimeout(to);setTimeout(poll,1000);});}";
  h += "poll();";
  // keep a tablet awake while the page is open (where the browser allows it)
  h += "try{if(navigator.wakeLock)navigator.wakeLock.request('screen').catch(function(){});}catch(e){}";
  h += "</script></body></html>";
  return h;
}

#endif // WEB_LIVE_CALLER_H
