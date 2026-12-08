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
 * HamPager Service Page
 * Configure HamPager credentials and send outgoing DAPNET paging messages
 * via the HamPager REST API (hampager.de).
 */

#ifndef WEB_SERVICE_HAMPAGER_H
#define WEB_SERVICE_HAMPAGER_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern String userCallsign;
extern String hampagerUser;
extern String hampagerPassword;
extern String hampagerTxGroup;

String getServiceHampagerPageHTML()
{
  HtmlOut html;
  html.reserve(34000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>HamPager Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-hampager");
  html += "<div class='container'>"
          "<h1>HamPager</h1>"
          "<p>Send outgoing paging messages to any callsign via the <a href='http://hampager.de' target='_blank' style='color:var(--link-color);'>HamPager</a> REST API.</p>"
          "<div class='admin-grid'>";

  // Card 1: HamPager Credentials
  html += "<div class='card'>"
          "<h3>Credentials</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Your HamPager account credentials.</p>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Username:</span>";
  html += "<input type='text' id='hp_user' value='" + htmlEscape(hampagerUser) + "' maxlength='32' autocomplete='username' style='width:130px;padding-right:8px;' placeholder='your-callsign'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Password:</span>";
  html += "<input type='password' id='hp_pass' value='" + htmlEscape(hampagerPassword) + "' maxlength='64' autocomplete='current-password' style='width:130px;padding-right:8px;' placeholder='hampager password'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>TX Group:</span>";
  html += "<input type='text' id='hp_txg' value='" + htmlEscape(hampagerTxGroup) + "' maxlength='32' style='width:130px;padding-right:8px;' placeholder='all'>";
  html += "</div>"
          "<p style='font-size:0.80em;color:#888;margin-top:2px;margin-bottom:8px;'>E.g. <code>all</code>, <code>pa-nh</code>, <code>dl-all</code></p>";

  html += "<div class='action-buttons-vertical' style='margin-top:12px;'>"
          "<button class='btn btn-success' onclick='saveHampagerSettings()'>Save Credentials</button>"
          "<button class='btn btn-danger' onclick='resetHampagerSettings()'>Reset to Defaults</button>"
          "</div>"
          "<div id='hampagerSaveResult' style='margin-top:6px;font-size:0.9em;'></div>"
          "</div>";

  // Card 2: Send Message
  html += "<div class='card'>"
          "<h3>Send Message</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Send a paging message to any callsign via HamPager.</p>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>To Callsign:</span>";
  html += "<input type='text' id='hp_dest' value='" + htmlEscape(userCallsign) + "' maxlength='16' style='width:130px;padding-right:8px;' placeholder='N0CALL'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>TX Group:</span>";
  html += "<input type='text' id='hp_send_txg' value='" + htmlEscape(hampagerTxGroup) + "' maxlength='32' style='width:130px;padding-right:8px;' placeholder='all'>";
  html += "</div>";

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Message:</span>"
          "<input type='text' id='hp_msg' value='' maxlength='160' style='width:200px;padding-right:8px;' placeholder='Your message here'>"
          "</div>";

  html += "<div class='action-buttons-vertical' style='margin-top:12px;'>"
          "<button class='btn btn-primary' onclick='sendHampager()'>Send via HamPager</button>"
          "</div>"
          "<div id='hampagerSendResult' style='margin-top:6px;font-size:0.9em;'></div>"
          "</div>";

  html += "</div>"; // close admin-grid
  html += "<script src='/js/service-hampager-1.js?v=" WEB_ASSETS_HASH "'></script>\n</div>";   // web/js/service-hampager-1.js
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_HAMPAGER_H
