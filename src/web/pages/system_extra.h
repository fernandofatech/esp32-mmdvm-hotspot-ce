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
 * system_extra.h - Extra System Tools
 *
 * Provides interface for:
 * - Bootlogos package installer (LittleFS and SD card)
 */

#ifndef WEB_SYSTEM_EXTRA_H
#define WEB_SYSTEM_EXTRA_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern bool sdcardEnabled;

String getSystemExtraPageHTML()
{
  HtmlOut html;
  html.reserve(32000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>System Extras</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-extra");

  html += "<div class='container'>"
          "<h1>System Extras</h1>"
          "<p>Extra tools and packages for the ESP32 MMDVM hotspot.</p>"
          "<div class='admin-grid'>";

  // Card: Bootlogos installer
  html += "<div class='card'>"
          "<h3>Bootlogos Package</h3>";
  html += "<p style='font-size:0.85em;color:#666;margin-bottom:12px;'>Download the official bootlogos package from GitHub and extract it to <code>/bootlogos</code> on the target filesystem. Existing files are overwritten. "
          "<a href='https://github.com/javastraat/esp32_mmdvm_hotspot/tree/main/images/bootlogos' target='_blank' style='color:#1976d2;'>Preview available logos &rarr;</a></p>";

  html += "<button class='btn btn-primary' id='bl-lfs-btn' onclick='blInstall(\"littlefs\")' style='margin-right:8px;margin-bottom:8px;'>Install to Flash (LittleFS)</button>";
  if (sdcardEnabled) {
    html += "<button class='btn btn-primary' id='bl-sd-btn' onclick='blInstall(\"sdcard\")' style='margin-bottom:8px;'>Install to SD Card</button>";
  }

  html += "<div id='bl-progress' style='display:none;margin-top:12px;'>"
          "  <div class='progress-bar'>"
          "    <div id='bl-progress-fill' class='progress-fill'></div>"
          "    <div id='bl-progress-text' class='progress-text'>0%</div>"
          "  </div>"
          "</div>"
          "<div id='bl-status' style='margin-top:10px;font-size:0.9em;color:#aaa;'></div>"
          "</div>";

  html += "</div>"; // Close admin-grid

  html += "<script src='/js/system-extra-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/system-extra-1.js

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_EXTRA_H
