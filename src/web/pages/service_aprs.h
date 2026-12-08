/*
 * service_aprs.h - APRS-IS position report settings (Messaging > APRS)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (idea from Pi-Star / WPSD). Internet only: the hotspot never transmits APRS
 * on RF. Data: GET /api/aprs, POST /api/aprs (save), POST /api/aprs-now.
 */
#ifndef WEB_SERVICE_APRS_H
#define WEB_SERVICE_APRS_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

inline String getServiceAprsPageHTML()
{
  String h;
  h.reserve(12000);
  h += "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>";
  h += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  h += "<title>APRS Position</title>";
  h += getSharedStyles();
  h += "</head><body>";
  h += getNavigation("service-aprs");
  h += "<div class='container'>";
  h += "<h1>APRS Position</h1>";
  h += "<p>Reports the hotspot position to the APRS-IS internet network, so it shows on maps such as aprs.fi.</p>";
  h += "<div class='info'><strong>Internet only:</strong> the position goes to APRS-IS over the internet. Nothing is transmitted on RF.</div>";
  h += "<div class='admin-grid'>";

  h += "<div class='card'><h3>Position report</h3>";
  h += "<div class='metric'><span class='metric-label'>Enable:</span><label class='switch'><input type='checkbox' id='ap-en'><span class='slider'></span></label></div>";
  h += "<div class='metric'><span class='metric-label'>Station:</span><span class='metric-value' id='ap-login'></span></div>";
  h += "<div class='metric'><span class='metric-label'>SSID:</span><input type='number' id='ap-ssid' min='0' max='15' style='width:70px;'></div>";
  h += "<p style='font-size:0.82em;color:#888;'>Use 0 for no SSID. 10 is the usual SSID for internet-only stations.</p>";
  h += "<div class='metric'><span class='metric-label'>Interval (min):</span><input type='number' id='ap-int' min='10' max='1440' style='width:80px;'></div>";
  h += "<div class='metric'><span class='metric-label'>Symbol:</span><input type='text' id='ap-sym' maxlength='2' style='width:60px;font-family:monospace;'></div>";
  h += "<p style='font-size:0.82em;color:#888;'>Two characters: table and code. /r is the usual hotspot and repeater symbol.</p>";
  h += "<div class='metric'><span class='metric-label'>Comment:</span><input type='text' id='ap-cmt' maxlength='60' style='width:220px;'></div>";
  h += "<p style='font-size:0.82em;color:#888;'><span>Leave empty for:</span> <span id='ap-defcmt' data-noi18n></span></p>";
  h += "</div>";

  h += "<div class='card'><h3>Location</h3>";
  h += "<div class='metric'><span class='metric-label'>Latitude:</span><input type='text' id='ap-lat' placeholder='52.0907' style='width:140px;'></div>";
  h += "<div class='metric'><span class='metric-label'>Longitude:</span><input type='text' id='ap-lon' placeholder='5.1214' style='width:140px;'></div>";
  h += "<p style='font-size:0.82em;color:#888;'>Decimal degrees, south and west negative. Leave empty to use the location in Hotspot Config.</p>";
  h += "<button class='btn btn-primary' onclick='apGeo()'>Use this phone's location</button>";
  h += "<div id='ap-geo-wait' style='display:none;margin-top:8px;'>Asking the browser for the location...</div>";
  h += "<div id='ap-geo-ok' style='display:none;margin-top:8px;color:#28a745;'>Location filled in. Press Save to keep it.</div>";
  h += "<div id='ap-geo-no' style='display:none;margin-top:8px;color:#dc3545;'>The browser did not give the location. Most browsers only allow it on secure (https) pages: type the coordinates instead.</div>";
  h += "</div>";

  h += "<div class='card'><h3>Status</h3>";
  h += "<div class='metric'><span class='metric-label'>Server:</span><span class='metric-value'>rotate.aprs2.net:14580</span></div>";
  h += "<div class='metric'><span class='metric-label'>Last result:</span><span class='metric-value' id='ap-res' data-noi18n></span></div>";
  h += "<div class='metric'><span class='metric-label'>Last sent:</span><span class='metric-value' id='ap-ago'></span></div>";
  h += "<div class='metric'><span class='metric-label'>Sent since boot:</span><span class='metric-value' id='ap-cnt'></span></div>";
  h += "<div class='action-buttons-vertical' style='margin-top:15px;'><button class='btn btn-primary' onclick='apNow()'>Send now</button></div>";
  h += "</div>";

  h += "</div>";   // admin-grid
  h += "<div class='action-buttons-vertical' style='margin-top:20px;'><button class='btn btn-success' onclick='apSave()'>Save</button></div>";
  h += "<div id='ap-saved' style='display:none;margin-top:10px;color:#28a745;'>Saved.</div>";
  h += "<div id='ap-bad' style='display:none;margin-top:10px;color:#dc3545;'>Not saved: check the latitude, longitude, SSID, symbol and interval.</div>";
  h += "<div id='ap-sent' style='display:none;margin-top:10px;'>Position report requested. The result shows here in a few seconds.</div>";
  h += "</div>";

  h += "<script>";
  h += "function $(i){return document.getElementById(i);}";
  h += "function msg(id){['ap-saved','ap-bad','ap-sent'].forEach(function(x){$(x).style.display=x===id?'':'none';});}";
  h += "function apLoad(fill){fetch('/api/aprs').then(function(r){return r.json();}).then(function(d){";
  h += "if(fill){$('ap-en').checked=d.enabled;$('ap-ssid').value=d.ssid;$('ap-int').value=d.interval;$('ap-sym').value=d.symbol;$('ap-cmt').value=d.comment;";
  h += "$('ap-lat').value=d.lat;$('ap-lon').value=d.lon;$('ap-lat').placeholder=d.hs_lat||'52.0907';$('ap-lon').placeholder=d.hs_lon||'5.1214';}";
  h += "$('ap-login').textContent=d.login;$('ap-defcmt').textContent=d.default_comment;";
  h += "$('ap-res').textContent=d.last_result;$('ap-cnt').textContent=d.sent;";
  h += "$('ap-ago').innerHTML=d.last_ago<0?'-':d.last_ago<120?'<span>'+d.last_ago+'</span> <span>s ago</span>':'<span>'+Math.floor(d.last_ago/60)+'</span> <span>min ago</span>';";
  h += "}).catch(function(){});}";
  h += "function apSave(){var b=new URLSearchParams();b.append('en',$('ap-en').checked?'1':'0');b.append('ssid',$('ap-ssid').value);";
  h += "b.append('int',$('ap-int').value);b.append('sym',$('ap-sym').value);b.append('cmt',$('ap-cmt').value);b.append('lat',$('ap-lat').value);b.append('lon',$('ap-lon').value);";
  h += "fetch('/api/aprs',{method:'POST',body:b}).then(function(r){msg(r.ok?'ap-saved':'ap-bad');apLoad(false);}).catch(function(){msg('ap-bad');});}";
  h += "function apNow(){fetch('/api/aprs-now',{method:'POST'}).then(function(){msg('ap-sent');setTimeout(function(){apLoad(false);},6000);setTimeout(function(){apLoad(false);},15000);});}";
  h += "function apGeo(){['ap-geo-ok','ap-geo-no'].forEach(function(x){$(x).style.display='none';});";
  h += "if(!navigator.geolocation||!window.isSecureContext){$('ap-geo-no').style.display='';return;}";
  h += "$('ap-geo-wait').style.display='';";
  h += "navigator.geolocation.getCurrentPosition(function(p){$('ap-geo-wait').style.display='none';";
  h += "$('ap-lat').value=p.coords.latitude.toFixed(5);$('ap-lon').value=p.coords.longitude.toFixed(5);$('ap-geo-ok').style.display='';},";
  h += "function(){$('ap-geo-wait').style.display='none';$('ap-geo-no').style.display='';},{enableHighAccuracy:true,timeout:15000});}";
  h += "apLoad(true);setInterval(function(){apLoad(false);},10000);";
  h += "</script>";
  h += getFooter();
  h += "</body></html>";
  return h;
}

#endif // WEB_SERVICE_APRS_H
