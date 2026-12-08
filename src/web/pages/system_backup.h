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
 * System Admin Page
 * Backup and restore functions
 */

#ifndef WEB_SYSTEM_BACKUP_H
#define WEB_SYSTEM_BACKUP_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

// External references to runtime settings
extern String mdnsHostname;
extern String userCallsign;
extern uint8_t userDmrSsid;

String getSystemBackupPageHTML()
{
  HtmlOut html;
  html.reserve(44000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>System Backup</title>";
  html += getSharedStyles();
  // Inject mdnsHostname as JS variable for export filename
  html += "<script>window.mdnsHostname = '" + mdnsHostname + "'; window.userCallsign = '" + userCallsign + "'; window.userDmrSsid = " + String(userDmrSsid) + ";</script>";
  html += "</head><body>";
  html += getNavigation("system-backup");

  html += "<div class='container'>"
          "<h1>System Backup</h1>"
          "<p>Export and import configuration, manage saved snapshots, and reset preferences.</p>"
          "<div class='admin-grid'>";

  // Card 1: Configuration Management
  html += "<div class='card'>"
          "<h3>Configuration Management</h3>"
          "<p>Manage system configuration and preferences</p>"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-primary' onclick='showPreferences()'>Show Preferences</button>"
          "<button class='btn btn-success' onclick='exportConfig()'>Export Config</button>"
          "<button class='btn btn-secondary' onclick='document.getElementById(\"config-file\").click()'>Import Config</button>"
          "<button class='btn btn-warning' onclick='repairPreferences()'>Repair Preferences</button>"
          "<button class='btn btn-danger' onclick='prefsReset()'>Reset All Settings</button>"
          "</div>"
          "<input type='file' id='config-file' accept='.txt,.cfg,.conf' style='display:none;'>"
          "</div>";

  // Card 2: SD Card Configurations
  if (sdcardEnabled){
  html += "<div class='card'>"
          "<h3>SD Card Configurations</h3>"
          "<span id='sd-badge' style='display:inline-block;font-size:12px;padding:2px 8px;border-radius:10px;background:#6c757d;color:#fff;margin-bottom:6px'>checking...</span>"
          "<p>Save and restore named configuration snapshots to the SD card</p>"
          "<div id='sd-storage-info' style='font-size:11px;color:#aaa;margin-bottom:8px'></div>"
          "<div id='sd-snapshot-list' style='margin-bottom:10px'><small style='color:#aaa'>Loading...</small></div>"
          "<div style='display:flex;gap:6px;align-items:center'>"
          "<input type='text' id='sd-save-name' placeholder='my-config' maxlength='48' class='form-control' style='flex:1'>"
          "<button class='btn btn-success' onclick='saveSnapshot(\"sd\")'>Save to SD</button>"
          "</div>"
          "<div style='display:flex;gap:6px;margin-top:8px'>"
          "<button class='btn btn-secondary' style='flex:1' onclick='downloadAllSnapshots(\"sd\")'>Download All (ZIP)</button>"
          "<button class='btn btn-info' style='flex:1' onclick='document.getElementById(\"sd-zip-file\").click()'>Upload ZIP</button>"
          "</div>"
          "<input type='file' id='sd-zip-file' accept='.zip' style='display:none'>"
          "</div>";
  }
  // Card 3: Internal Flash Configurations
  html += "<div class='card'>"
          "<h3>Flash Configurations</h3>"
          "<span style='display:inline-block;font-size:12px;padding:2px 8px;border-radius:10px;background:#28a745;color:#fff;margin-bottom:6px'>always available</span>"
          "<p>Save and restore named configuration snapshots to internal flash</p>"
          "<div id='flash-storage-info' style='font-size:11px;color:#aaa;margin-bottom:8px'></div>"
          "<div id='flash-snapshot-list' style='margin-bottom:10px'><small style='color:#aaa'>Loading...</small></div>"
          "<div style='display:flex;gap:6px;align-items:center'>"
          "<input type='text' id='flash-save-name' placeholder='my-config' maxlength='48' class='form-control' style='flex:1'>"
          "<button class='btn btn-success' onclick='saveSnapshot(\"flash\")'>Save to Flash</button>"
          "</div>"
          "<div style='display:flex;gap:6px;margin-top:8px'>"
          "<button class='btn btn-secondary' style='flex:1' onclick='downloadAllSnapshots(\"flash\")'>Download All (ZIP)</button>"
          "<button class='btn btn-info' style='flex:1' onclick='document.getElementById(\"flash-zip-file\").click()'>Upload ZIP</button>"
          "</div>"
          "<input type='file' id='flash-zip-file' accept='.zip' style='display:none'>"
          "</div>";

  // End of grid
  html += "</div>"; // Close admin-grid

  // JavaScript functions
  html += "<script src='/js/system-backup-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/system-backup-1.js

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_BACKUP_H
