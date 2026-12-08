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
 * Monitor Page
 * Real-time monitoring of MMDVM traffic and activity
 */

#ifndef WEB_SYSTEM_SERIAL_H
#define WEB_SYSTEM_SERIAL_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

String getSystemSerialPageHTML()
{
  HtmlOut html;
  html.reserve(31000);
  html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>Serial Monitor</title>";
  html += getSharedStyles();
  html += "<style>.log-container{background:var(--bg-secondary);padding:15px;border-radius:8px;margin:20px 0}.log{background:#000;color:#0f0;padding:15px;font-family:'Courier New',monospace;font-size:12px;height:500px;overflow-y:auto;border-radius:5px;border:1px solid #333}.log-controls{margin-bottom:15px;display:flex;gap:10px}.log-controls button{padding:8px 16px;background:var(--accent-color);color:white;border:none;border-radius:4px;cursor:pointer}.log-controls button:hover{opacity:0.8}.status-bar{padding:8px;background:var(--bg-tertiary);border-radius:4px;margin-bottom:10px;font-size:13px}</style><script src='/js/system-serial-1.js?v=" WEB_ASSETS_HASH "'></script></head><body>";   // web/js/system-serial-1.js
  html += getNavigation("system-serialmonitor");
  html += "<div class='container'>"
          "<h1>Serial Monitor</h1>"
          "<p>Live serial output from the MMDVM modem for diagnostics and debugging.</p>"
          "<div class='log-container'>"
          "<div class='status-bar'>"
          "<span id='log-count'>Messages: 0</span> | "
          "<span>Updates every 1 second</span>"
          "</div>"
          "<div class='log-controls'>"
          "<button id='toggle-btn' onclick='toggleUpdates()'>Stop Updates</button>"
          "<button id='auto-scroll-btn' onclick='toggleAutoScroll()'>Auto-Scroll: ON</button>"
          "<button onclick='updateLogs()'>Refresh Now</button>"
          "<button id='copy-btn' onclick='copyLogs()'>Copy Logs</button>"
          "<button onclick='clearLogs()' style='background:#dc3545'>Clear Buffer</button>"
          "</div>"
          "<div id='log-output' class='log'>Loading...</div>"
          "</div>"
          "</div>";
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_SERIAL_H
