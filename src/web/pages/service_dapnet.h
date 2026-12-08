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
 * DAPNET Service Page
 * Configure DAPNET network client and view received paging messages.
 * DAPNET is an incoming paging service — it connects to the DAPNET network
 * and queues received calls for POCSAG transmission via the modem.
 */

#ifndef WEB_SERVICE_DAPNET_H
#define WEB_SERVICE_DAPNET_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern bool modePocsagEnabled;
extern bool dapnetEnabled;
extern bool pocsagServerEspNow;
extern String dapnetServer;
extern uint16_t dapnetPort;
extern String dapnetNodeCs;
extern String dapnetAuthKey;
extern String userCallsign;

String getServiceDapnetPageHTML()
{
  HtmlOut html;
  html.reserve(35000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>DAPNET Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-dapnet");
  html += "<div class='container'>"
          "<h1>DAPNET Configuration</h1>"
          "<p>DAPNET is an incoming paging network — messages received from DAPNET are queued for POCSAG transmission via the modem.</p>"
          "<div class='admin-grid'>";

  // Card 1: DAPNET Network Settings
  {
    String nodeCs = dapnetNodeCs.length() > 0 ? dapnetNodeCs : userCallsign;
    const char* dapnetServers[] = {
      "dapnet.afu.rwth-aachen.de",
      "137.226.79.100",
      "db0dbn.ig-funk-siebengebirge.de",
      "dapnet.db0sda.ampr.org",
      "node1.dapnet-italia.it"
    };
    // Ensure a valid server is selected; fall back to first if unknown
    bool isKnownServer = false;
    for (int i = 0; i < 5; i++) {
      if (dapnetServer == String(dapnetServers[i])) { isKnownServer = true; break; }
    }
    String activeServer = isKnownServer ? dapnetServer : String(dapnetServers[0]);

    html += "<div class='card'>"
            "<h3>DAPNET Network</h3>";

    // Notice banner — hidden when POCSAG is enabled
    html += "<div id='dapnet-pocsag-notice' style='background:#fff3cd;border:1px solid #ffc107;border-radius:6px;padding:8px 12px;margin-bottom:10px;font-size:0.88em;color:#856404;" + String(modePocsagEnabled ? "display:none;" : "") + "'>";
    html += "&#9888; POCSAG mode must be enabled before activating DAPNET."
            "</div>";

    // Enable toggle
    html += "<div class='metric'>"
            "<span class='metric-label'>Enable DAPNET Client:</span>"
            "<label class='switch'>";
    html += "<input type='checkbox' id='dapnet-enable'" + String(dapnetEnabled ? " checked" : "") + String(!modePocsagEnabled ? " disabled" : "") + ">";
    html += "<span class='slider'></span>"
            "</label>"
            "</div>";

    // Source: radio buttons (mirrors DMR source selector)
    html += "<div class='metric' style='margin-bottom:12px;'>"
            "<span class='metric-label'>Source:</span>"
            "<label style='margin-right:16px;cursor:pointer;'>";
    html += "<input type='radio' name='dapnet_source' value='server'" + String(!pocsagServerEspNow ? " checked" : "") + " onchange='updateDapnetSource()'> DAPNET Server";
    html += "</label>"
            "<label style='cursor:pointer;'>";
    html += "<input type='radio' name='dapnet_source' value='espnow'" + String(pocsagServerEspNow ? " checked" : "") + " onchange='updateDapnetSource()'> ESP-NOW Relay";
    html += "</label>"
            "</div>";

    // DAPNET-server-specific fields (hidden in ESP-NOW mode)
    html += "<div id='dapnet-server-fields'" + String(pocsagServerEspNow ? " style='display:none;'" : "") + ">";

    // Server dropdown
    html += "<div class='metric'><span class='metric-label'>Server:</span>"
            "<select id='dapnet_server' style='width:220px;'>";
    for (int i = 0; i < 5; i++) {
      bool sel = (activeServer == String(dapnetServers[i]));
      html += "<option value='" + String(dapnetServers[i]) + "'" + (sel ? " selected" : "") + ">" + String(dapnetServers[i]) + "</option>";
    }
    html += "</select>"
            "</div>";

    // Port
    html += "<div class='metric'>"
            "<span class='metric-label'>Port:</span>";
    html += "<input type='text' id='dapnet_port' value='" + String(dapnetPort) + "' maxlength='5' style='width:120px;' oninput=\"this.value=this.value.replace(/[^0-9]/g,'');\" onblur=\"if(!this.value||parseInt(this.value)<1)this.value='43434';\">";
    html += "</div>";

    // Callsign
    html += "<div class='metric'>"
            "<span class='metric-label'>Callsign:</span>";
    html += "<input type='text' id='dapnet_cs' value='" + htmlEscape(nodeCs) + "' maxlength='16' style='width:120px;'>";
    html += "</div>";

    // AuthKey (text so the saved value is always visible)
    html += "<div class='metric'>"
            "<span class='metric-label'>AuthKey:</span>";
    html += "<input type='password' id='dapnet_key' value='" + htmlEscape(dapnetAuthKey) + "' maxlength='64' style='width:180px;'>";
    html += "</div>";

    html += "</div>"; // end dapnet-server-fields

    html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
            "<button class='btn btn-success' onclick='saveDapnetSettings()'>Save &amp; Reboot</button>"
            "<button class='btn btn-danger' onclick='resetDapnetSettings()'>Reset to Defaults</button>"
            "</div>"
            "<div id='dapnetResult' style='margin-top:8px;font-size:0.9em;'></div>"
            "</div>";
  }

  // Card 2: Received Message History
  html += "<div class='card'>"
          "<h3>Received Messages</h3>"
          "<div id='historyTable' style='margin-top:6px;'><p style='color:#888;font-size:0.9em;'>Loading...</p></div>"
          "<div class='action-buttons-vertical' style='margin-top:10px;'>"
          "<button class='btn btn-primary' onclick='refreshHistory()'>Refresh</button>"
          "</div>"
          "</div>";

  html += "</div>"; // close admin-grid
  html += "<script src='/js/service-dapnet-1.js?v=" WEB_ASSETS_HASH "'></script>\n</div>";   // web/js/service-dapnet-1.js
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_DAPNET_H
