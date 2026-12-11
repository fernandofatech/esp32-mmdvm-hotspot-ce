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
 * System Firmware Page
 * Firmware update and version information with OTA support
 */

#ifndef WEB_SYSTEM_FIRMWARE_H
#define WEB_SYSTEM_FIRMWARE_H

#include "src/system/system_ceupdate.h"
#include <Arduino.h>
#include <Esp.h>
#include <esp_ota_ops.h>
#include <esp_partition.h>
#include <Preferences.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "include/config.h"
#include "src/system/system_fwcheck.h"

// External references
extern String firmwareVersion;
extern String modemFirmwareVersion;

// Get current OTA settings
extern bool arduinoOtaEnabled;
extern String arduinoOtaPassword;
extern int arduinoOtaPort;

String getSystemFirmwarePageHTML()
{
  HtmlOut html;
  html.reserve(63000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Firmware Update - ESP32 MMDVM</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-firmware");

  html += "<div class='container'>"
          "<h1>Firmware Update</h1>"
          "<p>Upload new firmware to update the device over the air (OTA).</p>"
          "<div class='admin-grid'>";

  // Card 1 : OTA Firmware Update
  html += "<div class='card'>"
          "<h3>ESP32 Firmware</h3>";
  const esp_partition_t *running = esp_ota_get_running_partition();
  size_t running_size = running ? running->size : 0;
  size_t sketch_size = ESP.getSketchSize();
  bool isBetaVersion = String(firmwareVersion).indexOf("_BETA") != -1;
  // Community Edition: the latest release is read from GitHub by the hotspot (/api/ce-update), so the
  // page works the same over the LAN, the access point or a phone without internet.
  html += "<div class='metric'><span class='metric-label'>Chip Model:</span><span class='metric-value'>" + String(ESP.getChipModel()) + "</span></div>";
  html += "<div class='metric'><span class='metric-label'>Partition Size:</span><span class='metric-value'>" + String(running_size) + " bytes</span></div>";
#ifdef CE_EDITION_BM
  // People install this edition by mistake and then look for the way back: say what it is and offer
  // the complete one in one press (settings stay).
  html += "<div style='border:2px solid #f08c00;border-radius:8px;padding:10px 12px;margin:0 0 12px;'>"
          "<b>This hotspot runs the BrandMeister Edition</b>"
          "<div style='margin-top:4px;'>It has DMR on BrandMeister only. The Community Edition is the complete firmware, with YSF, FCS, D-Star, P25, NXDN, M17, C4FM to DMR and every DMR network.</div>"
          "<div style='margin-top:8px;'><a href='javascript:void(0)' onclick='ceFull()' class='btn btn-success'>Install the Community Edition (complete)</a></div>"
          "<div style='font-size:0.85em;opacity:0.8;margin-top:4px;'>It installs like an update, the newest version. Your settings stay.</div></div>";
#endif
  html += "<div class='metric'><span class='metric-label'>Version:</span><span class='metric-value'>" CE_EDITION_NAME " " + String(ceVersion()) + " (" + firmwareVersion + ")</span></div>";
  html += "<div class='metric'><span class='metric-label'>Build Date:</span><span class='metric-value'>" + String(__DATE__) + " " + String(__TIME__) + "</span></div>";
  html += "<div class='metric'><span class='metric-label'>Firmware Size:</span><span class='metric-value'>" + String(sketch_size) + " bytes</span></div>";
  html += "<div class='metric'><span class='metric-label'>Update channel:</span><span class='metric-value'>"
          "<select id='ce-chan' onchange='ceChan(this.value)' style='padding:4px;border:1px solid var(--border-color);border-radius:4px;background:var(--input-bg);color:var(--text-color);'>"
          "<option value='stable'>Stable</option><option value='beta'>Beta (test versions)</option></select></span></div>";
#if CE_EDITION_SWITCH
  html += "<div class='metric'><span class='metric-label'>Edition:</span><span class='metric-value'>"
          "<select id='ce-ed' onchange='ceEd(this.value)' style='padding:4px;border:1px solid var(--border-color);border-radius:4px;background:var(--input-bg);color:var(--text-color);'>"
          "<option value='ce'>Community Edition (complete)</option><option value='bm'>BrandMeister Edition (DMR on BrandMeister only)</option></select></span></div>"
          "<div id='ce-ed-note' style='display:none;font-size:0.85em;opacity:0.85;margin:4px 0 8px;'>The other edition installs like an update: pick a version and the hotspot restarts into it. Your settings stay. You can come back the same way.</div>";
#endif
  html += "<div class='metric'><span class='metric-label'>Newest in this channel:</span><span class='metric-value'><span id='ce-latest'>checking...</span> "
          "<a href='#' onclick='ceCheck();return false;'>Check now</a></span></div>";
  html += "<div class='status-badge-wrap'><div id='ce-status' class='status-badge badge-warning'>Checking for updates...</div></div>";
  html += "<div id='ce-install-wrap' style='display:none;margin:8px 0;'><a href='javascript:void(0)' onclick='ceInstall(\"\")' class='btn btn-success'>Install the update and restart</a>"
          "<div style='font-size:0.85em;opacity:0.8;margin-top:4px;'>The update goes into the other firmware slot, replacing what is there. Your settings stay.</div></div>";
  html += "<details style='margin-top:8px;'><summary style='cursor:pointer;color:#007bff;font-size:0.9em;'>Choose a version (rollback)</summary>"
          "<div style='font-size:0.85em;opacity:0.8;margin:6px 0;'>Any version listed here can be installed, older ones too. Stable versions are tested by more people. Beta versions bring the newest changes first.</div>"
          "<div id='ce-list' style='font-size:0.9em;'>Check first</div></details>";
  // texts the list is built from: in the page so the translation covers them
  html += "<span id='ce-t' hidden><span>Install</span><span>installed</span><span>stable</span><span>beta</span><span>newest</span><span>Install this edition</span></span><script src='/js/system-firmware-1.js?v=" WEB_ASSETS_HASH "'></script><details style='margin-top:10px;'><summary style='cursor:pointer;color:#007bff;font-size:0.9em;'>Other update options</summary><div style='margin-top:8px;'><p>Download first, flash when you confirm:</p><div style='margin-bottom: 10px;'><label for='version-select' style='display: block; margin-bottom: 5px; font-weight: bold;'>Update Version:</label><select id='version-select' style='width: 100%; padding: 8px; border: 1px solid var(--border-color); border-radius: 4px; background: var(--input-bg); color: var(--text-color);'><option value='ce' selected>Community Edition (latest release)</option><option value='original'>Original firmware (PD2EMC &amp; PD8JO)</option>";   // web/js/system-firmware-1.js
#if !BOARD_HAS_TFT
  html += "<option value='factory'>Factory Setup</option>";   // ETH-Elite tool, not for TFT boards
#endif
  html += "</select>"
          "</div>"
          "<div class='action-buttons-vertical'>"
          "<a href='javascript:void(0)' onclick='startOnlineUpdate()' class='btn btn-success'>Online Update</a>"
          "<a href='javascript:void(0)' onclick='document.getElementById(\"firmware-file\").click()' class='btn btn-primary'>Upload File</a>";

  html += "</div>"
          "<input type='file' id='firmware-file' accept='.bin' style='display: none;' />"
          "<div id='update-status' style='margin-top: 10px; padding: 10px; display: none;'></div>";

  //html += "<hr style='border:0;border-top:1px solid var(--border-color);margin:15px 0;'>";
  //html += "<div style='font-size:0.85em;color:#888;margin-top:5px;'>OTA URL: " + ota_url + "</div>";
  html += "</div>"
          "</details>"
          "</div>";

  // // Card 1: ESP32 Firmware OTA
  // html += "<div class='card'>";
  // html += "<h3>ESP32 Firmware</h3>";
  // html += "<div><strong>Current Version:</strong> " + firmwareVersion + "</div>";
  // html += "<div><strong>Build Date:</strong> " + String(__DATE__) + " " + String(__TIME__) + "</div>";
  // html += "<br>";
  // html += "<div><strong>Stable Version:</strong> <span id='latest-version'>Checking...</span></div>";
  // html += "<div><strong>Beta Version:</strong> <span id='latest-beta-version'>Checking...</span></div>";
  // html += "<br>";
  // html += "<div id='update-status-text' style='text-align: center; font-size: 0.9em; display: flex; justify-content: center;'></div>";
  // html += "<p>Over-the-Air (OTA) firmware update options:</p>";
  // html += "<div style='margin-bottom: 10px;'>";
  // html += "<label for='version-select' style='display: block; margin-bottom: 5px; font-weight: bold;'>Update Version:</label>";
  // html += "<select id='version-select' style='width: 100%; padding: 8px; border: 1px solid var(--border-color); border-radius: 4px; background: var(--input-bg); color: var(--text-color);'>";
  // // Auto-select beta if current version contains _BETA
  // bool isBetaVersion = String(firmwareVersion).indexOf("_BETA") != -1;
  // if (isBetaVersion)
  // {
  //   html += "<option value='stable'>Stable Release</option>";
  //   html += "<option value='beta' selected>Beta Release</option>";
  //   html += "<option value='rtos'>RTOS Development</option>";
  //   html += "<option value='factory'>Factory Setup</option>";
  // }
  // else
  // {
  //   html += "<option value='stable' selected>Stable Release</option>";
  //   html += "<option value='beta'>Beta Release</option>";
  //   html += "<option value='rtos'>RTOS Development</option>";
  //   html += "<option value='factory'>Factory Setup</option>";
  // }
  // html += "</select>";
  // html += "</div>";
  // html += "<div class='action-buttons-vertical'>";
  // html += "<a href='javascript:void(0)' onclick='startOnlineUpdate()' class='btn btn-success'>Online Update</a>";
  // html += "<a href='javascript:void(0)' onclick='document.getElementById(\"firmware-file\").click()' class='btn btn-primary'>Upload File</a>";
  // html += "</div>";
  // html += "<input type='file' id='firmware-file' accept='.bin' style='display: none;' />";
  // html += "<div id='update-status' style='margin-top: 10px; padding: 10px; display: none;'></div>";
  // html += "</div>";

  // Card 2: MMDVM Modem Firmware
  html += "<div class='card'>"
          "<h3>MMDVM Modem Firmware</h3>";

  // Parse modem firmware version into structured fields (same as system_status)
  if (modemFirmwareVersion.length() > 0) {
    String fw = modemFirmwareVersion;
    int dashV = fw.indexOf("-v");
    if (dashV > 0) {
      String modemHw = fw.substring(0, dashV);
      String rest = fw.substring(dashV + 1);
      String modemVer = "";
      int s1 = rest.indexOf(' ');
      if (s1 > 0) { modemVer = rest.substring(0, s1); rest = rest.substring(s1 + 1); }
      else { modemVer = rest; rest = ""; }
      String modemDate = "";
      int s2 = rest.indexOf(' ');
      if (s2 > 0) {
        modemDate = rest.substring(0, s2);
        if (modemDate.length() == 8)
          modemDate = modemDate.substring(6, 8) + "-" + modemDate.substring(4, 6) + "-" + modemDate.substring(0, 4);
        rest = rest.substring(s2 + 1);
      }
      String modemCrystal = "";
      int s3 = rest.indexOf(' ');
      if (s3 > 0) { modemCrystal = rest.substring(0, s3); rest = rest.substring(s3 + 1); }
      String modemChip = "";
      int s4 = rest.indexOf(' ');
      if (s4 > 0) { modemChip = rest.substring(0, s4); }
      String modemFwBy = "";
      int fwBy = fw.indexOf("FW by ");
      int gi = fw.indexOf("GitID ");
      if (fwBy > 0) {
        int fwByEnd = (gi > fwBy) ? gi : fw.length();
        modemFwBy = fw.substring(fwBy + 6, fwByEnd);
        modemFwBy.trim();
      }
      String modemGitId = "";
      if (gi > 0) { modemGitId = fw.substring(gi + 6); }

      html += "<div class='metric'><span class='metric-label'>Modem:</span><span class='metric-value'>" + modemHw + "</span></div>";
      html += "<div class='metric'><span class='metric-label'>Version:</span><span class='metric-value'>" + modemVer + "</span></div>";
      if (modemDate.length() > 0)
        html += "<div class='metric'><span class='metric-label'>Build Date:</span><span class='metric-value'>" + modemDate + "</span></div>";
      if (modemCrystal.length() > 0)
        html += "<div class='metric'><span class='metric-label'>Crystal:</span><span class='metric-value'>" + modemCrystal + "</span></div>";
      if (modemChip.length() > 0)
        html += "<div class='metric'><span class='metric-label'>Chip:</span><span class='metric-value'>" + modemChip + "</span></div>";
      if (modemFwBy.length() > 0)
        html += "<div class='metric'><span class='metric-label'>FW by:</span><span class='metric-value'>" + modemFwBy + "</span></div>";
      if (modemGitId.length() > 0)
        html += "<div class='metric'><span class='metric-label'>Git ID:</span><span class='metric-value'>" + modemGitId + "</span></div>";
      html += "<div class='metric'><span class='metric-label'>Latest Version:</span><span class='metric-value'>1.6.1</span></div>";
      // Compare version: extract numeric part from e.g. "v1.6.1"
      String verNum = modemVer;
      if (verNum.startsWith("v")) verNum = verNum.substring(1);
      // Parse major.minor.patch for comparison
      int dot1 = verNum.indexOf('.');
      int dot2 = verNum.indexOf('.', dot1 + 1);
      int curMajor = 0, curMinor = 0, curPatch = 0;
      if (dot1 > 0) {
        curMajor = verNum.substring(0, dot1).toInt();
        if (dot2 > 0) {
          curMinor = verNum.substring(dot1 + 1, dot2).toInt();
          curPatch = verNum.substring(dot2 + 1).toInt();
        } else {
          curMinor = verNum.substring(dot1 + 1).toInt();
        }
      }
      // Latest is 1.6.1
      if (curMajor > 1 || (curMajor == 1 && curMinor > 6) || (curMajor == 1 && curMinor == 6 && curPatch >= 1)) {
        html += "<div class='status-badge-wrap'><div class='status-badge badge-success'>Modem firmware up to date</div></div>"
                "<details style='margin-top:10px;'>";
      } else {
        html += "<div class='status-badge-wrap'><div class='status-badge badge-danger'>Modem update available</div></div>"
                "<details style='margin-top:10px;' open>";
      }
    } else {
      html += "<div class='metric'><span class='metric-label'>Firmware:</span><span class='metric-value'>" + fw + "</span></div>";
      html += "<div class='metric'><span class='metric-label'>Latest Version:</span><span class='metric-value'>1.6.1</span></div>"
              "<details style='margin-top:10px;' open>";
    }
  } else {
    html += "<div class='metric'><span class='metric-label'>Firmware:</span><span class='metric-value'>Not detected</span></div>"
            "<div class='metric'><span class='metric-label'>Latest Version:</span><span class='metric-value'>1.6.1</span></div>"
            "<div class='status-badge-wrap'><div class='status-badge badge-warning'>Modem not detected</div></div>"
            "<details style='margin-top:10px;' open>";
  }
  html += "<summary style='cursor:pointer;color:#007bff;font-size:0.9em;'>Update Options</summary>"
          "<div style='margin-top:8px;'>"
          "<div id='modem-update-status' style='text-align: center; font-size: 0.9em; display: flex; justify-content: center;'></div>"
          "<p>Flash firmware to your MMDVM modem (STM32):</p>"
          "<div style='margin-bottom: 10px;'>"
          "<label for='modem-firmware-select' style='display: block; margin-bottom: 5px; font-weight: bold;'>Firmware Version:</label>"
          "<select id='modem-firmware-select' style='width: 100%; padding: 8px; border: 1px solid var(--border-color); border-radius: 4px; background: var(--input-bg); color: var(--text-color);'>"
          "<option value=''>Select firmware version...</option>";
  html += "<option value='" + String(MMDVM_FIRMWARE_SINGLE_V161_URL) + "'>Single MMDVM Modem v1.6.1</option>";
  html += "<option value='" + String(MMDVM_FIRMWARE_DUAL_V161_URL) + "'>Dual MMDVM Modem v1.6.1</option>";
  html += "<option value='" + String(MMDVM_FIRMWARE_SINGLE_V152_URL) + "'>Single MMDVM Modem v1.5.2</option>";
  html += "<option value='custom'>Enter custom URL...</option>"
          "</select>"
          "</div>"
          "<input type='text' id='modem-custom-url' placeholder='Enter custom firmware URL...' style='display: none; width: 100%; padding: 8px; margin: 10px 0; border: 1px solid var(--border-color); border-radius: 4px; background: var(--input-bg); color: var(--text-color);' />"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-success' onclick='flashModemFromURL()'>Download & Flash</button>"
          "<button class='btn btn-primary' onclick='document.getElementById(\"modem-file-input\").click()'>Upload File</button>"
          "<button class='btn btn-info' onclick='testMmdvm()'>Test MMDVM</button>"
          "</div>"
          "<input type='file' id='modem-file-input' accept='.bin' style='display: none;' />";

  html += "<div id='modem-flash-progress' class='progress-container' style='display:none;'>"
          "  <div class='progress-bar'>"
          "    <div id='modem-progress-bar' class='progress-fill'></div>"
          "    <div id='modem-progress-text' class='progress-text'>0%</div>"
          "  </div>"
          "</div>";

  html += "<div id='modem-flash-status' style='margin-top: 10px; padding: 10px; display: none; border-radius: 4px;'></div>"
          "</div>"
          "</details>"
          "</div>";

  // Card 3: Partition Management
  html += "<div class='card'>"
          "<h3>Partition Management</h3>"
          "<p>Switch between firmware versions:</p>";

  // Get partition info
  // 'running' already declared above
  const esp_partition_t *boot = esp_ota_get_boot_partition();
  const esp_partition_t *app0 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_0, NULL);
  const esp_partition_t *app1 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_1, NULL);

  String runningLabel = running ? String(running->label) : "Unknown";
  String bootLabel = boot ? String(boot->label) : "Unknown";

  // Get firmware versions from NVS (stored on each boot)
  String app0_version = "Empty";
  String app1_version = "Empty";

  // Read versions from NVS
  Preferences prefs;
  prefs.begin("mmdvm", true); // Read-only
  if (app0)
  {
    app0_version = prefs.getString("fw_app0", "Unknown");
  }
  if (app1)
  {
    app1_version = prefs.getString("fw_app1", "Unknown");
  }
  prefs.end();

  // For the currently running partition, use current firmware version
  if (running && strcmp(running->label, "app0") == 0)
  {
    app0_version = firmwareVersion;
  }
  else if (running && strcmp(running->label, "app1") == 0)
  {
    app1_version = firmwareVersion;
  }

  html += "<div class='metric'><span class='metric-label'>Running Partition:</span><span class='metric-value'>" + runningLabel + "</span></div>";
  html += "<div class='metric'><span class='metric-label'>Boot Partition:</span><span class='metric-value'>" + bootLabel + "</span></div>";

  // Show app0 info
  if (app0)
  {
    String app0Label = (running && strcmp(running->label, "app0") == 0) ? "app0 (Current):" : "app0:";
    html += "<div class='metric'><span class='metric-label'>" + app0Label + "</span><span class='metric-value'>" + app0_version + "</span></div>";
  }
  // Show app1 info
  if (app1)
  {
    String app1Label = (running && strcmp(running->label, "app1") == 0) ? "app1 (Current):" : "app1:";
    html += "<div class='metric'><span class='metric-label'>" + app1Label + "</span><span class='metric-value'>" + app1_version + "</span></div>";
  }

  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>";
  if (app0)
  {
    String app0Class = (running && strcmp(running->label, "app0") == 0) ? "btn btn-success" : "btn btn-primary";
    String app0BtnText = (running && strcmp(running->label, "app0") == 0) ? "app0 (Running)" : "Boot app0";
    html += "<a href='javascript:void(0)' onclick='switchPartition(\"app0\")' class='" + app0Class + "'>" + app0BtnText + "</a>";
  }
  if (app1)
  {
    String app1Class = (running && strcmp(running->label, "app1") == 0) ? "btn btn-success" : "btn btn-primary";
    String app1BtnText = (running && strcmp(running->label, "app1") == 0) ? "app1 (Running)" : "Boot app1";
    html += "<a href='javascript:void(0)' onclick='switchPartition(\"app1\")' class='" + app1Class + "'>" + app1BtnText + "</a>";
  }
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Switch partitions to rollback to a previous firmware version.</p>"
          "</div>";

  // Card 4: ArduinoOTA Settings
  html += "<div class='card'>"
          "<h3>ArduinoOTA Settings</h3>";

  html += "<div class='metric'>"
          "<span class='metric-label'>OTA Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='ota-enabled' " + String(arduinoOtaEnabled ? "checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>";

  html += "<form onsubmit='return false;'>"
          "<input type='text' name='username' id='ota-username' value='' autocomplete='username' style='position:absolute;left:-9999px;width:1px;height:1px;opacity:0;' tabindex='-1' aria-hidden='true'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>OTA Password:</span>";
  html += "<input type='password' id='ota-password' value='" + htmlEscape(arduinoOtaPassword) + "' placeholder='Leave empty for no password' style='width: 120px; padding-right: 24px;' autocomplete='current-password'>";
  html += "<span id='ota-password-eye' style=\"position:absolute; right:8px; top:50%; transform:translateY(-50%); cursor:pointer;\" onclick=\"togglePasswordVisibility('ota-password', this)\"><svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg></span></div></form><script src='/js/system-firmware-2.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/system-firmware-2.js

  html += "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>OTA Port:</span>";
  html += "<input type='text' id='ota-port' value='" + String(arduinoOtaPort) + "' style='width: 120px; padding-right: 24px;'>";
  html += "</div>";

  html += "<p style='font-size:0.85em;color:#666;margin-top:10px;'>ArduinoOTA allows firmware uploads from Arduino IDE over WiFi/Ethernet.</p>";

  html += "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' id='ota-save-btn' onclick='saveOtaSettings()'>Save</button>"
          "<button class='btn btn-danger' id='ota-reset-btn' onclick='resetOtaSettings()'>Reset to Default</button>"
          "</div>"
          "<div id='ota-settings-status' style='margin-top: 10px; padding: 10px; display: none;'></div>"
          "</div>";

  html += "</div>"; // Close admin-grid

  // Warning message
  html += "<div class='info' style='background: var(--info-bg); border-left-color: #ffc107; color: var(--text-color);'>"
          "<strong>Warning:</strong> Firmware updates will cause the system to restart. "
          "Make sure you have saved any important configuration changes before proceeding."
          "</div>";

  // JavaScript functions
  html += "<script>";
  // Modal helpers (from system_wifi.h)
  html += "window.showModal = function(contentFn) { var overlay = document.createElement('div'); overlay.className = 'modal-overlay'; var box = document.createElement('div'); box.className = 'modal-box'; contentFn(box, function() { document.body.removeChild(overlay); }); overlay.appendChild(box); overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); }); document.body.appendChild(overlay); return overlay; };"
          "window.showAlert = function(msg) { showModal(function(box, close) { box.innerHTML = '<h4>' + msg + '</h4>'; var btns = document.createElement('div'); btns.className = 'modal-buttons'; var ok = document.createElement('button'); ok.textContent = 'OK'; ok.className = 'btn btn-primary'; ok.onclick = close; btns.appendChild(ok); box.appendChild(btns); }); };"
          "window.showConfirm = function(msg, onYes, onNo) { showModal(function(box, close) { box.innerHTML = '<h4>' + msg + '</h4>'; var btns = document.createElement('div'); btns.className = 'modal-buttons'; var yes = document.createElement('button'); yes.textContent = 'Yes'; yes.className = 'btn btn-success'; yes.onclick = function() { close(); if(onYes)onYes(); }; var no = document.createElement('button'); no.textContent = 'Cancel'; no.className = 'btn btn-danger'; no.onclick = function() { close(); if(onNo)onNo(); }; btns.appendChild(yes); btns.appendChild(no); box.appendChild(btns); }); };";

  // ESP32 OTA Update functions
  html += "function startOnlineUpdate() {"
          "  var selectedVersion = document.getElementById('version-select').value;"
          "  var versionText = selectedVersion === 'original' ? 'the original' : selectedVersion === 'factory' ? 'Factory Setup' : 'the Community Edition';"
          "  showConfirm('Download ' + versionText + ' firmware update from GitHub? This will check for the latest version.', function() {"
          "    disableFwButtons();"
          "    document.getElementById('update-status').style.display = 'block';"
          "    document.getElementById('update-status').innerHTML = '<div class=\"status status-info\"><strong>Downloading ' + versionText + ' firmware from GitHub...</strong><br><br><div class=\"progress-bar\"><div id=\"progress-bar\" class=\"progress-fill\"></div><div id=\"progress-text\" class=\"progress-text\">0%</div></div><div id=\"progress-status\">Initializing download...</div></div>';"
          "    var startTime = Date.now();"
          "    var progressInterval = setInterval(() => {"
          "      var elapsed = Math.floor((Date.now() - startTime) / 1000);"
          "      var fakeProgress = Math.min(90, elapsed * 3);"
          "      document.getElementById('progress-bar').style.width = fakeProgress + '%';"
          "      document.getElementById('progress-text').textContent = fakeProgress + '%';"
          "      document.getElementById('progress-status').textContent = 'Downloading... (' + elapsed + 's)';"
          "    }, 1000);"
          "    fetch('/download-update', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: 'version=' + encodeURIComponent(selectedVersion)}).then(response => response.text()).then(data => {"
          "      clearInterval(progressInterval);"
          "      if (data.includes('SUCCESS')) {"
          "        document.getElementById('progress-bar').style.width = '100%';"
          "        document.getElementById('progress-text').textContent = '100%';"
          "        document.getElementById('progress-status').textContent = 'Download complete!';"
          "        setTimeout(() => {"
          "showConfirm('Firmware downloaded successfully!\\n\\nSize: ' + data.split('(')[1]?.split(')')[0] + '\\n\\nFlash the new firmware now?', function() { confirmFlash(); }, function() { fetch('/cancel-flash',{method:'POST'}); enableFwButtons(); document.getElementById('update-status').innerHTML = '<div class=\\\"status status-success\\\">Download complete! <button onclick=\\\"confirmFlash()\\\" class=\\\"btn btn-danger\\\">Flash Now</button></div>'; });";
  //  html += "          showConfirm('Firmware downloaded successfully!\\n\\nSize: ' + data.split('(')[1]?.split(')')[0] + '\\n\\nFlash the new firmware now?', function() { confirmFlash(); }, function() { document.getElementById('update-status').innerHTML = '<div class=\\"status status-success\\">Download complete! <button onclick=\\"confirmFlash()\\" class=\\"btn btn-danger\\">Flash Now</button></div>'; });";
  html += "        }, 500);"
          "      } else {"
          "        enableFwButtons();"
          "        document.getElementById('update-status').innerHTML = '<div class=\"status status-danger\"><strong>ERROR: Download failed</strong><br>' + data + '</div>';"
          "      }"
          "    }).catch(err => {"
          "      clearInterval(progressInterval);"
          "      enableFwButtons();"
          "      document.getElementById('update-status').innerHTML = '<div class=\"status status-danger\"><strong>ERROR: Network error</strong><br>' + err + '</div>';"
          "    });"
          "  });"
          "}";

  html += "function disableFwButtons() {"
          "  document.querySelectorAll('.btn').forEach(function(b) { b.classList.add('btn-disabled'); b.style.pointerEvents = 'none'; b.style.opacity = '0.5'; });"
          "}"
          "function enableFwButtons() {"
          "  document.querySelectorAll('.btn').forEach(function(b) { b.classList.remove('btn-disabled'); b.style.pointerEvents = ''; b.style.opacity = ''; });"
          "}";

  html += "function rebootESP32() {"
          "  fetch('/flash-firmware', {method: 'POST'}).then(() => {"
          "    document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;flex-direction:column;\"><div style=\"margin-bottom:20px;font-size:32px;font-weight:bold;\">Rebooting...</div><div>Page will reload in 10 seconds.</div></div>';"
          "    setTimeout(() => { location.reload(); }, 10000);"
          "  });"
          "}";

  html += "function confirmFlash() {"
          "  showConfirm('WARNING: This will flash new firmware and reboot the system.\\n\\nThe hotspot will be unavailable for 1-2 minutes during update.\\n\\nContinue with firmware flash?', function() {"
          "    document.getElementById('update-status').innerHTML = '<div class=\"status status-warning\">FLASHING FIRMWARE... DO NOT POWER OFF!</div>';"
          "    fetch('/flash-firmware', {method: 'POST'}).then(() => {"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;flex-direction:column;\"><div style=\"margin-bottom:20px;font-size:32px;font-weight:bold;\">Rebooting...</div><div>Page will reload in 10 seconds.</div></div>';"
          "      setTimeout(() => { location.reload(); }, 10000);"
          "    });"
          "  }, function() { fetch('/cancel-flash',{method:'POST'}); enableFwButtons(); document.getElementById('update-status').innerHTML = '<div class=\"status status-success\">Download complete! <button onclick=\"confirmFlash()\" class=\"btn btn-danger\">Flash Now</button></div>'; });"
          "}";

  // Version check functions
  html += "function checkLatestVersion() {";
  html += "  fetch('" + String(OTA_VERSION_URL) + "')";
  html += "    .then(response => response.text())"
          "    .then(data => {"
          "      var latestVersion = data.trim();";
  html += "      var currentVersion = '" + firmwareVersion + "';";
  html += "      var latestSpan = document.getElementById('latest-version');"
          "      var statusDiv = document.getElementById('update-status-text');"
          "      latestSpan.innerHTML = latestVersion;"
          "      var currentBase = currentVersion.replace('_BETA', '').replace('_RTOS', '');"
          "      if (latestVersion === currentVersion) {"
          "        statusDiv.innerHTML = '<div class=\"status-badge badge-success\">Up to date</div>';"
          "      } else if (currentBase < latestVersion) {"
          "        statusDiv.innerHTML = '<div class=\"status-badge badge-danger\">Update available</div>';"
          "      } else {"
          "        statusDiv.innerHTML = '<div class=\"status-badge badge-warning\">Development Build</div>';"
          "      }"
          "    })"
          "    .catch(err => {"
          "      document.getElementById('latest-version').innerHTML = '<span style=\"color: #dc3545;\">Error checking version</span>';"
          "    });"
          "}";

  html += "function checkLatestBetaVersion() {";
  html += "  fetch('" + String(OTA_VERSION_BETA_URL) + "')";
  html += "    .then(response => response.text())"
          "    .then(data => {"
          "      var latestBetaVersion = data.trim();"
          "      var latestBetaSpan = document.getElementById('latest-beta-version');"
          "      latestBetaSpan.innerHTML = latestBetaVersion;"
          "    })"
          "    .catch(err => {"
          "      document.getElementById('latest-beta-version').innerHTML = '<span style=\"color: #dc3545;\">Error checking version</span>';"
          "    });"
          "}";

  // Partition switching function
  html += "function switchPartition(partition) {"
          "  showConfirm('Switch boot partition to ' + partition + '?\\n\\nThe system will reboot and start from ' + partition + '.\\n\\nContinue?', function() {"
          "    fetch('/switch-partition', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: 'partition=' + partition})"
          "      .then(r => r.text())"
          "      .then(msg => {"
          "        if (msg.includes('SUCCESS')) {"
          "          showAlert('Boot partition set to ' + partition + '. Rebooting...');"
          "          setTimeout(() => { window.location.href = '/'; }, 10000);"
          "        } else {"
          "          showAlert('Error: ' + msg);"
          "        }"
          "      })"
          "      .catch(err => {"
          "        showAlert('Rebooting to ' + partition + '...');"
          "        setTimeout(() => { window.location.href = '/'; }, 10000);"
          "      });"
          "  });"
          "}";

  html += "function uploadFirmware() {"
          "  var fileInput = document.getElementById('firmware-file');"
          "  var file = fileInput.files[0];"
          "  if (!file) { showAlert('Please select a firmware file (.bin)'); return; }"
          "  if (!file.name.endsWith('.bin')) { showAlert('Please select a valid .bin firmware file'); return; }"
          "  showConfirm('Upload and flash firmware: ' + file.name + ' (' + (file.size / 1024).toFixed(1) + ' KB)?', function() {"
          "    disableFwButtons();"
          "    var formData = new FormData();"
          "    formData.append('firmware', file);"
          "    document.getElementById('update-status').style.display = 'block';"
          "    document.getElementById('update-status').innerHTML = '<div class=\"status status-info\"><strong>Uploading firmware...</strong><br><br><div class=\"progress-bar\"><div id=\"upload-progress-bar\" class=\"progress-fill\"></div><div id=\"upload-progress-text\" class=\"progress-text\">0%</div></div></div>';"
          "    var xhr = new XMLHttpRequest();"
          "    xhr.upload.onprogress = function(e) {"
          "      if (e.lengthComputable) {"
          "        var percent = Math.round((e.loaded / e.total) * 100);"
          "        document.getElementById('upload-progress-bar').style.width = percent + '%';"
          "        document.getElementById('upload-progress-text').textContent = percent + '%';"
          "      }"
          "    };"
          "    xhr.onload = function() {"
          "      if (xhr.responseText.includes('SUCCESS')) {"
          "        document.getElementById('update-status').innerHTML = '<div class=\"status status-success\">' + xhr.responseText + '</div>';"
          "        setTimeout(() => {"
          "          showConfirm('Firmware uploaded successfully!\\n\\nSize: ' + (file.size / 1024).toFixed(1) + ' KB\\n\\nFlash the new firmware now?', function() { rebootESP32(); }, function() { fetch('/cancel-flash',{method:'POST'}); enableFwButtons(); document.getElementById('update-status').innerHTML = '<div class=\"status status-success\">Upload complete! <button onclick=\"rebootESP32()\" class=\"btn btn-danger\">Flash Now</button></div>'; });"
          "        }, 500);"
          "      } else {"
          "        enableFwButtons();"
          "        document.getElementById('update-status').innerHTML = '<div class=\"status status-danger\">' + xhr.responseText + '</div>';"
          "      }"
          "    };"
          "    xhr.onerror = function() {"
          "      enableFwButtons();"
          "      document.getElementById('update-status').innerHTML = '<div class=\"status status-danger\">Upload error</div>';"
          "    };"
          "    xhr.open('POST', '/upload-firmware?size=' + file.size);"
          "    xhr.send(formData);"
          "  });"
          "}";

  html += "document.getElementById('firmware-file').onchange = function(e) {"
          "  var file = e.target.files[0];"
          "  if (!file) { return; }"
          "  if (!file.name.endsWith('.bin')) { showAlert('Please select a valid .bin firmware file'); e.target.value = ''; return; }"
          "  uploadFirmware();"
          "};";

  html += "document.getElementById('modem-file-input').onchange = function(e) {"
          "  var file = e.target.files[0];"
          "  if (!file) { return; }"
          "  if (!file.name.endsWith('.bin')) { showAlert('Please select a valid .bin file'); return; }"
          "  showConfirm('Upload and flash modem firmware: ' + file.name + '?\\n\\nThis will update your MMDVM modem.', function() {"
          "    disableFwButtons();"
          "    var formData = new FormData();"
          "    formData.append('firmware', file);"
          "    document.getElementById('modem-flash-progress').style.display = 'block';"
          "    document.getElementById('modem-flash-status').style.display = 'block';"
          "    document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-info\">Uploading firmware to ESP32...</div>';"
          "    var xhr = new XMLHttpRequest();"
          "    xhr.upload.onprogress = function(e) {"
          "      if (e.lengthComputable) {"
          "        var percent = Math.round((e.loaded / e.total) * 100);"
          "        document.getElementById('modem-progress-bar').style.width = (percent * 0.1) + '%';"
          "        document.getElementById('modem-progress-text').textContent = 'Uploading...';"
          "      }"
          "    };"
          "    xhr.onload = function() {"
          "      if (xhr.status >= 400) {"
          "        enableFwButtons();"
          "        document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-danger\">' + xhr.responseText + '</div>';"
          "        return;"
          "      }"
          "      document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-info\">File uploaded, flashing modem...</div>';"
          "      var flashDone = false;"
          "      var pollInterval = setInterval(function() {"
          "        if (flashDone) return;"
          "        fetch('/flash-modem-status').then(r => r.json()).then(data => {"
          "          if (flashDone) return;"
          "          if (data.progress >= 100) {"
          "            flashDone = true;"
          "            clearInterval(pollInterval);"
          "            document.getElementById('modem-progress-bar').style.width = '100%';"
          "            document.getElementById('modem-progress-text').textContent = '100%';"
          "            document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-success\">' + data.status + '</div>';"
          "            setTimeout(() => {"
          "              showConfirm('Modem firmware flashed successfully!\\n\\nReboot ESP32 now to reinitialize?', function() { rebootESP32(); }, function() { fetch('/cancel-flash',{method:'POST'}); enableFwButtons(); document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-success\">Modem flash complete! <button onclick=\"rebootESP32()\" class=\"btn btn-danger\">Reboot Now</button></div>'; });"
          "            }, 500);"
          "            return;"
          "          }"
          "          document.getElementById('modem-progress-bar').style.width = data.progress + '%';"
          "          document.getElementById('modem-progress-text').textContent = data.progress + '%';"
          "          if (data.status) {"
          "            document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-info\">' + data.status + '</div>';"
          "          }"
          "          if (!data.inProgress && data.status && data.status.includes('ERROR')) {"
          "            flashDone = true;"
          "            clearInterval(pollInterval);"
          "            enableFwButtons();"
          "            document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-danger\">' + data.status + '</div>';"
          "          }"
          "        }).catch(err => console.error('Status poll error:', err));"
          "      }, 500);"
          "    };"
          "    xhr.onerror = function() {"
          "      enableFwButtons();"
          "      document.getElementById('modem-flash-status').innerHTML = '<div class=\"status status-danger\">Upload error</div>';"
          "    };"
          "    xhr.open('POST', '/flash-modem-upload?size=' + file.size);"
          "    xhr.send(formData);"
          "  });"
          "};";

  html += "function flashModemFromURL() {"
          "  var select = document.getElementById('modem-firmware-select');"
          "  var customInput = document.getElementById('modem-custom-url');"
          "  var url = select.value === 'custom' ? customInput.value : select.value;"
          "  if (!url) { showAlert('Please select or enter a firmware URL'); return; }"
          "  var selectedText = select.value === 'custom' ? 'Custom URL' : select.options[select.selectedIndex].text;"
          "  showConfirm('Download and flash modem firmware from:\\n' + selectedText + '?\\n\\nThis will update your MMDVM modem.', function() {"
          "    disableFwButtons();"
          "    document.getElementById('modem-flash-progress').style.display = 'block';"
          "    document.getElementById('modem-flash-status').style.display = 'block';"
          "    document.getElementById('modem-flash-status').innerHTML = '<div style=\"color: #007bff;\">Downloading firmware...</div>';"
          "    fetch('/flash-modem-url', {"
          "      method: 'POST',"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},"
          "      body: 'url=' + encodeURIComponent(url)"
          "    });"
          "    var pollInterval = setInterval(function() {"
          "      fetch('/flash-modem-status').then(r => r.json()).then(data => {"
          "        console.log('Flash status:', data);"
          "        if (data.progress >= 100 || (data.status && data.status.toLowerCase().includes('reboot'))) {"
          "          clearInterval(pollInterval);"
          "          document.getElementById('modem-flash-progress').style.display = 'none';"
          "          document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;flex-direction:column;\"><div style=\"margin-bottom:20px;font-size:32px;font-weight:bold;\">Rebooting...</div><div>Page will reload in 10 seconds.</div></div>';"
          "          setTimeout(() => { location.reload(); }, 10000);"
          "          return;"
          "        }"
          "        document.getElementById('modem-progress-bar').style.width = data.progress + '%';"
          "        document.getElementById('modem-progress-text').textContent = data.progress + '%';"
          "        if (data.status) {"
          "          document.getElementById('modem-flash-status').innerHTML = '<div style=\"color: #007bff;\">' + data.status + '</div>';"
          "        }"
          "        if (!data.inProgress && data.status && data.status.includes('ERROR')) {"
          "          clearInterval(pollInterval);"
          "          enableFwButtons();"
          "          document.getElementById('modem-flash-status').innerHTML = '<div style=\"color: #dc3545;\">' + data.status + '</div>';"
          "        }"
          "      }).catch(err => console.error('Status poll error:', err));"
          "    }, 500);"
          "  });"
          "}";

  html += "function testMmdvm() {"
          "  showAlert('MMDVM test started. Check the Serial Monitor for results.');"
          "  fetch('/test-mmdvm', {method: 'POST'});"
          "}";

  html += "function saveOtaSettings() {"
          "  var enabled = document.getElementById('ota-enabled').checked ? '1' : '0';"
          "  var password = document.getElementById('ota-password').value;"
          "  var port = document.getElementById('ota-port').value;"
          "  if (port < 1 || port > 65535) { showAlert('Port must be 1-65535'); return; }"
          "  showConfirm('Save ArduinoOTA settings and reboot?', function() {"
          "    var statusDiv = document.getElementById('ota-settings-status');"
          "    statusDiv.style.display = 'block';"
          "    statusDiv.innerHTML = '<div style=\"color: #007bff;\">Saving...</div>';"
          "    fetch('/api/save-ota-settings', {"
          "      method: 'POST',"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},"
          "      body: 'enabled=' + enabled + '&password=' + encodeURIComponent(password) + '&port=' + port"
          "    }).then(r => r.text()).then(msg => {"
          "      if (msg.includes('saved') || msg.includes('SUCCESS')) {"
          "        statusDiv.innerHTML = '<div style=\"color: #28a745;\">' + msg + '<br>Device will reboot in 10 seconds.</div>';"
          "        document.getElementById('ota-save-btn').disabled = true;"
          "        document.getElementById('ota-reset-btn').disabled = true;"
          "        setTimeout(function() {"
          "          fetch('/api/reboot', {method: 'POST'});"
          "          document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;flex-direction:column;\"><div style=\"margin-bottom:20px;font-size:32px;font-weight:bold;\">Rebooting...</div><div>Page will reload in 10 seconds.</div></div>';"
          "          setTimeout(function() { location.reload(); document.getElementById('ota-save-btn').disabled = false; document.getElementById('ota-reset-btn').disabled = false; }, 10000);"
          "        }, 1000);"
          "      } else {"
          "        statusDiv.innerHTML = '<div style=\"color: #dc3545;\">' + msg + '</div>';"
          "        document.getElementById('ota-save-btn').disabled = false;"
          "        document.getElementById('ota-reset-btn').disabled = false;"
          "      }"
          "    }).catch(err => {"
          "      statusDiv.innerHTML = '<div style=\"color: #dc3545;\">Error: ' + err + '</div>';"
          "      document.getElementById('ota-save-btn').disabled = false;"
          "      document.getElementById('ota-reset-btn').disabled = false;"
          "    });"
          "  });"
          "}";

  html += "function resetOtaSettings() {"
          "  showConfirm('Reset ArduinoOTA settings to default and reboot?', function() {"
          "    fetch('/api/reset-ota-settings', {method: 'POST'}).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '\\n\\nThe device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;flex-direction:column;\"><div style=\"margin-bottom:20px;font-size:32px;font-weight:bold;\">Rebooting...</div><div>Page will reload in 10 seconds.</div></div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}";

  html += "</script>";

  html += getFooter();
  html += "</div>"; // Close container
  html += "</body></html>";

  return html;
}

#endif // WEB_SYSTEM_FIRMWARE_H
