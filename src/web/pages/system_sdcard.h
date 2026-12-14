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
 * system_sdcard.h - SD Card Management Page
 *
 * Provides interface for:
 * - Viewing SD card status and files
 * - Managing database files (CSV and SQLite)
 * - File browser with upload, delete and mkdir
 * - DMR Radio ID search
 */

#ifndef WEB_SYSTEM_SDCARD_H
#define WEB_SYSTEM_SDCARD_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

String getSystemSdcardPageHTML()
{
  HtmlOut html;
  html.reserve(42000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>SD Card Management</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-sdcard");

  html += "<div class='container'>"
          "<h1>SD Card Management</h1>"
          "<p>Configure and monitor the SD card used for logging and file storage.</p>"
          "<div class='admin-grid'>";

  // Card 1: SD Card Status
  html += "<div class='card'>"
          "<h3>SD Card Status</h3>"
          "<div id='sd-status-content'>"
          "  <div class='metric'><span class='metric-label'>Status:</span><span class='metric-value' id='card-status'>Checking...</span></div>"
          "  <div class='metric'><span class='metric-label'>Card Type:</span><span class='metric-value' id='card-type'>-</span></div>"
          "  <div class='metric'><span class='metric-label'>Card Size:</span><span class='metric-value' id='card-size'>-</span></div>"
          "  <div class='metric'><span class='metric-label'>Total Space:</span><span class='metric-value' id='card-total'>-</span></div>"
          "  <div class='metric'><span class='metric-label'>Used Space:</span><span class='metric-value' id='card-used'>-</span></div>"
          "  <div class='metric'><span class='metric-label'>Free Space:</span><span class='metric-value' id='card-free'>-</span></div>"
          "</div>"
          // Format: also offered when the card is "Not Available" (a Raspberry Pi or exFAT card), that is when it helps
          "<p style='margin-top:14px;font-size:0.9em;color:var(--text-secondary);'>Format the card as FAT32 for the hotspot. <strong>Everything on the card is erased.</strong> After a format, download the DMR database again.</p>"
          "<button class='btn btn-danger' id='sd-format-btn' onclick='sdFormat()'>Format SD card</button>"
          "<div id='sd-format-status' style='margin-top:8px;font-size:0.9em;'></div>"
          "</div>";

  // Card 2: Owner Information
  html += "<div class='card'>"
          "<h3>Owner Information</h3>"
          "<p>Content of <code>owner.txt</code> file:</p>"
          "<pre id='owner-info'>Loading...</pre>"
          "<p>Write your callsign (from settings) to <code>owner.txt</code>:</p>"
          "<button class='btn btn-success' id='save-owner-btn' onclick='writeOwner()'>Write owner.txt</button>"
          "</div>";

  // Card 3: SD Card File Browser
  html += "<div class='card'>"
          "<h3>SD Card Browser</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Browse, download and delete files on the SD card.</p>";
  // Path bar (row 1: label + path)
  html += "<div style='display:flex;align-items:center;gap:8px;background:rgba(0,0,0,0.15);border-radius:4px;padding:6px 10px 2px 10px;'>"
          "  <span style='color:#aaa;font-size:0.85em;flex-shrink:0;'>Path:</span>"
          "  <span id='sd-browser-path' style='font-family:monospace;font-size:0.9em;flex:1;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;'>/</span>"
          "</div>";
  // Path bar (row 2: buttons)
  html += "<div style='display:flex;flex-wrap:wrap;align-items:center;gap:6px;margin-bottom:10px;padding:2px 10px 6px 10px;'>"
          "  <button id='sd-browser-up-btn' class='btn btn-secondary' onclick='sdBrsGoUp()' style='padding:3px 10px;font-size:0.85em;' disabled>&#8593; Up</button>"
          "  <button class='btn btn-primary' onclick='sdBrsRefresh()' style='padding:3px 10px;font-size:0.85em;'>&#8635; Refresh</button>"
          "  <button class='btn btn-success' onclick='sdBrsMkdirShow()' style='padding:3px 10px;font-size:0.85em;'>&#128193;+ Folder</button>"
          "  <button class='btn btn-primary' onclick='sdBrsUploadShow()' style='padding:3px 10px;font-size:0.85em;background:#1565c0;border-color:#1565c0;'>&#8679; Upload</button>"
          "</div>";
  // Mkdir input row (hidden by default)
  html += "<div id='sd-mkdir-row' style='display:none;align-items:center;gap:6px;margin-bottom:8px;'>"
          "  <input id='sd-mkdir-input' type='text' placeholder='New folder name' style='flex:1;padding:4px 8px;background:#1e1e1e;color:#fff;border:1px solid #555;border-radius:4px;font-size:13px;' onkeydown='if(event.key==\"Enter\")sdBrsMkdir();'>"
          "  <button class='btn btn-success' onclick='sdBrsMkdir()' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Create</button>"
          "  <button class='btn btn-secondary' onclick='document.getElementById(\"sd-mkdir-row\").style.display=\"none\"' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Cancel</button>"
          "</div>";
  // Upload row (hidden by default)
  html += "<div id='sd-upload-row' style='display:none;align-items:center;gap:6px;margin-bottom:4px;'>"
          "  <input type='file' id='sd-upload-file' style='flex:1;font-size:12px;min-width:0;'>"
          "  <button class='btn btn-success' onclick='sdBrsUpload()' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Upload</button>"
          "  <button class='btn btn-secondary' onclick='sdBrsUploadHide()' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Cancel</button>"
          "</div>"
          "<div id='sd-upload-status' style='display:none;font-size:12px;margin-bottom:6px;padding:0 2px;'></div>"
          "<div style='overflow-x:auto;'>"
          "<table style='width:100%;border-collapse:collapse;font-size:13px;'>"
          "<thead><tr style='border-bottom:2px solid #444;color:#aaa;'>"
          "  <th style='text-align:left;padding:6px;'>Name</th>"
          "  <th style='text-align:left;padding:6px;'>Size</th>"
          "  <th style='text-align:right;padding:6px;'>Actions</th>"
          "</tr></thead>"
          "<tbody id='sd-browser-body'>"
          "  <tr><td colspan='3' style='color:#aaa;padding:8px;text-align:center;'>Loading...</td></tr>"
          "</tbody>"
          "</table>"
          "</div>";
  html += "</div>"; // close SD browser card

  html += "</div>"; // Close admin-grid

  html += "<script src='/js/system-sdcard-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/system-sdcard-1.js

  html += getFooter();
  html += "</div>"; // Close container
  html += "</body></html>";

  return html;
}

#endif // WEB_SYSTEM_SDCARD_H
