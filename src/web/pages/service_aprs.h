#include "../include/web_assets.h"
#include "../include/html_out.h"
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
  HtmlOut h;
  h.reserve(12000);
  h += "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>"
       "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
       "<title>APRS Position</title>";
  h += getSharedStyles();
  h += "</head><body>";
  h += getNavigation("service-aprs");
  h += "<div class='container'>"
       "<h1>APRS Position</h1>"
       "<p>Reports the hotspot position to the APRS-IS internet network, so it shows on maps such as aprs.fi.</p>"
       "<div class='info'><strong>Internet only:</strong> the position goes to APRS-IS over the internet. Nothing is transmitted on RF.</div>"
       "<div class='admin-grid'>";

  h += "<div class='card'><h3>Position report</h3>"
       "<div class='metric'><span class='metric-label'>Enable:</span><label class='switch'><input type='checkbox' id='ap-en'><span class='slider'></span></label></div>"
       "<div class='metric'><span class='metric-label'>Station:</span><span class='metric-value' id='ap-login'></span></div>"
       "<div class='metric'><span class='metric-label'>SSID:</span><input type='number' id='ap-ssid' min='0' max='15' style='width:70px;'></div>"
       "<p style='font-size:0.82em;color:#888;'>Use 0 for no SSID. 10 is the usual SSID for internet-only stations.</p>"
       "<div class='metric'><span class='metric-label'>Interval (min):</span><input type='number' id='ap-int' min='10' max='1440' style='width:80px;'></div>"
       "<div class='metric'><span class='metric-label'>Symbol:</span><input type='text' id='ap-sym' maxlength='2' style='width:60px;font-family:monospace;'></div>"
       "<p style='font-size:0.82em;color:#888;'>Two characters: table and code. /r is the usual hotspot and repeater symbol.</p>"
       "<div class='metric'><span class='metric-label'>Comment:</span><input type='text' id='ap-cmt' maxlength='60' style='width:220px;'></div>"
       "<p style='font-size:0.82em;color:#888;'><span>Leave empty for:</span> <span id='ap-defcmt' data-noi18n></span></p>"
       "</div>";

  h += "<div class='card'><h3>Location</h3>"
       "<div class='metric'><span class='metric-label'>Latitude:</span><input type='text' id='ap-lat' placeholder='52.0907' style='width:140px;'></div>"
       "<div class='metric'><span class='metric-label'>Longitude:</span><input type='text' id='ap-lon' placeholder='5.1214' style='width:140px;'></div>"
       "<p style='font-size:0.82em;color:#888;'>Decimal degrees, south and west negative. Leave empty to use the location in Hotspot Config.</p>"
       "<button class='btn btn-primary' onclick='apGeo()'>Use this phone's location</button>"
       "<div id='ap-geo-wait' style='display:none;margin-top:8px;'>Asking the browser for the location...</div>"
       "<div id='ap-geo-ok' style='display:none;margin-top:8px;color:#28a745;'>Location filled in. Press Save to keep it.</div>"
       "<div id='ap-geo-no' style='display:none;margin-top:8px;color:#dc3545;'>The browser did not give the location. Most browsers only allow it on secure (https) pages: type the coordinates instead.</div>"
       "</div>";

  h += "<div class='card'><h3>Status</h3>"
       "<div class='metric'><span class='metric-label'>Server:</span><span class='metric-value'>rotate.aprs2.net:14580</span></div>"
       "<div class='metric'><span class='metric-label'>Last result:</span><span class='metric-value' id='ap-res' data-noi18n></span></div>"
       "<div class='metric'><span class='metric-label'>Last sent:</span><span class='metric-value' id='ap-ago'></span></div>"
       "<div class='metric'><span class='metric-label'>Sent since boot:</span><span class='metric-value' id='ap-cnt'></span></div>"
       "<div class='action-buttons-vertical' style='margin-top:15px;'><button class='btn btn-primary' onclick='apNow()'>Send now</button></div>"
       "</div>";

  h += "</div>";   // admin-grid
  h += "<div class='action-buttons-vertical' style='margin-top:20px;'><button class='btn btn-success' onclick='apSave()'>Save</button></div>"
       "<div id='ap-saved' style='display:none;margin-top:10px;color:#28a745;'>Saved.</div>"
       "<div id='ap-bad' style='display:none;margin-top:10px;color:#dc3545;'>Not saved: check the latitude, longitude, SSID, symbol and interval.</div>"
       "<div id='ap-sent' style='display:none;margin-top:10px;'>Position report requested. The result shows here in a few seconds.</div>"
       "</div>";

  h += "<script src='/js/service-aprs-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/service-aprs-1.js
  h += getFooter();
  h += "</body></html>";
  return h;
}

#endif // WEB_SERVICE_APRS_H
