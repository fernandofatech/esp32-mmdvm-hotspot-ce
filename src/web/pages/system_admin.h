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
 * Administrative functions (reboot, reset, backup/restore)
 */

#ifndef WEB_SYSTEM_ADMIN_H
#define WEB_SYSTEM_ADMIN_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

// External references to runtime settings
extern bool modeDmrEnabled;
extern bool modeDstarEnabled;
extern bool modeYsfEnabled;
extern bool modeP25Enabled;
extern bool modeNxdnEnabled;
extern bool modePocsagEnabled;
extern bool mqttEnabled;
extern String mdnsHostname;

static inline bool anyModeEnabled()
{
  return modeDmrEnabled || modeDstarEnabled || modeYsfEnabled || modeP25Enabled || modeNxdnEnabled || modePocsagEnabled;
}

String getSystemAdminPageHTML()
{
  HtmlOut html;
  html.reserve(40000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>System Administration</title>";
  html += getSharedStyles();
  // Inject mdnsHostname as JS variable for export filename
  html += "<script>window.mdnsHostname = '" + mdnsHostname + "';</script>";
  html += "</head><body>";
  html += getNavigation("system-admin");

  html += "<div class='container'>"
          "<h1>System Administration</h1>"
          "<p>Reboot, factory reset, and system control options.</p>"
          "<div class='admin-grid'>";

  // Card 1: System Control
  html += "<div class='card'>"
          "<h3>System Control</h3>"
          "<p>Control system functions and restart services</p>"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-warning' onclick='rebootSystem()'>Reboot System</button>";
  html += "<button class='btn btn-primary' onclick='restartMMDVM()'" + String(anyModeEnabled() ? "" : " disabled") + ">Restart MMDVM</button>";
  html += "<button class='btn btn-primary' onclick='restartMQTT()'" + String(mqttEnabled ? "" : " disabled") + ">Restart MQTT</button>";
  html += "<button class='btn btn-success' onclick='restartServices()'>Restart All Services</button>"
          "<button class='btn btn-danger' onclick='factoryReset()'>Factory Reset</button>"
          "<button class='btn btn-danger' onclick='nvsCleanStart()'>Clean Start (erase all settings memory)</button>"
          "</div>"
          "<div class='info' style='margin-top:15px'>";
  html += "<small><strong>Factory Reset:</strong> our settings back to the defaults from config.h.<br>"
          "<strong>Clean Start:</strong> erases the complete settings memory (NVS), also data left by other "
          "firmware and the WiFi data. The hotspot then starts as new, as WiFi access point <b>" WIFI_AP_SSID "</b>.</small>";
  html += "</div>"
          "</div>";

  // Card 2: Configuration Management
  html += "<div class='card'>"
          "<h3>Configuration Management</h3>"
          "<p>Manage system configuration and preferences</p>"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-primary' onclick='showPreferences()'>Show Preferences</button>"
          "<button class='btn btn-primary' onclick='showPreferencesRaw()'>Show Preferences RAW</button>"
          "<button class='btn btn-success' onclick='exportConfig()'>Export Config</button>"
          "<button class='btn btn-secondary' onclick='document.getElementById(\"config-file\").click()'>Import Config</button>"
          "<button class='btn btn-warning' onclick='repairPreferences()'>Repair Preferences</button>"
          "<button class='btn btn-danger' onclick='prefsReset()'>Reset All Settings</button>"
          "</div>"
          "<input type='file' id='config-file' accept='.txt,.cfg,.conf' style='display:none;'>"
          "</div>";

  // Card 3: NVS Namespace Listing
  html += "<div class='card'>"
          "<h3>NVS Namespace Listing</h3>"
          "<p>View all NVS namespaces stored on the ESP32</p>"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-info' onclick='showNvsNamespaces()'>Refresh</button>"
          "</div>"
          "<div id='nvs-namespaces-list' style='margin-top:15px;'></div>"
          "</div>";

  // End of grid
  html += "</div>"; // Close admin-grid

  // JavaScript functions
  html += "<script>"
          "function showNvsNamespaces() {"
          "  fetch('/api/list-nvs-namespaces').then(r => r.json()).then(data => {"
          "    var out = '<div style=\"display:flex;flex-direction:column;gap:8px\">';"
          "    if (data.namespaces && data.namespaces.length > 0) {"
          "      data.namespaces.forEach(ns => { out += '<button class=\"btn btn-primary\" style=\"font-family:monospace;font-size:13px;text-align:center\" onclick=\"showNvsContents(\\'' + ns + '\\')\">' + 'Show ' + ns + '</button>'; });"
          "    } else { out += '<span>No namespaces found</span>'; }"
          "    out += '</div>';"
          "    document.getElementById('nvs-namespaces-list').innerHTML = out;"
          "  }).catch(err => { document.getElementById('nvs-namespaces-list').innerHTML = '<span style=\"color:#dc3545\">Error loading namespaces</span>'; });"
          "}"
          "function showNvsContents(ns) {"
          "  fetch('/api/show-prefs-raw?namespace=' + encodeURIComponent(ns)).then(r => r.text()).then(data => {"
          "    showPrefsInline('NVS Namespace: ' + ns, data);"
          "  }).catch(err => { showAlert('Error loading namespace: ' + ns); });"
          "}";
  // Modal helpers (from system_wifi.h)
  html += "window.showModal = function(contentFn) { var overlay = document.createElement('div'); overlay.className = 'modal-overlay'; var box = document.createElement('div'); box.className = 'modal-box'; contentFn(box, function() { document.body.removeChild(overlay); }); overlay.appendChild(box); overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); }); document.body.appendChild(overlay); return overlay; };"
          "window.showAlert = function(msg) { showModal(function(box, close) { box.innerHTML = '<h4>' + msg + '</h4>'; var btns = document.createElement('div'); btns.className = 'modal-buttons'; var ok = document.createElement('button'); ok.textContent = 'OK'; ok.className = 'btn btn-primary'; ok.onclick = close; btns.appendChild(ok); box.appendChild(btns); }); };"
          "window.showConfirm = function(msg, onYes) { showModal(function(box, close) { box.innerHTML = '<h4>' + msg + '</h4>'; var btns = document.createElement('div'); btns.className = 'modal-buttons'; var yes = document.createElement('button'); yes.textContent = 'Yes'; yes.className = 'btn btn-success'; yes.onclick = function() { close(); onYes(); }; var no = document.createElement('button'); no.textContent = 'Cancel'; no.className = 'btn btn-danger'; no.onclick = close; btns.appendChild(yes); btns.appendChild(no); box.appendChild(btns); }); };";
  // Custom filename prompt modal
  html += "window.showFilenamePrompt = function(defaultName, onOk) { showModal(function(box, close) { box.innerHTML = '<h4>Choose filename for export:</h4>'; var input = document.createElement('input'); input.type = 'text'; input.value = defaultName; input.style.width = '90%'; input.style.margin = '10px 0'; input.className = 'form-control'; var btns = document.createElement('div'); btns.className = 'modal-buttons'; var ok = document.createElement('button'); ok.textContent = 'Export'; ok.className = 'btn btn-success'; ok.onclick = function() { var val = input.value.trim(); if(val) { close(); onOk(val); } }; var cancel = document.createElement('button'); cancel.textContent = 'Cancel'; cancel.className = 'btn btn-danger'; cancel.onclick = close; btns.appendChild(ok); btns.appendChild(cancel); box.appendChild(input); box.appendChild(btns); input.focus(); input.select(); }); };";

  // Reboot System
  html += "function rebootSystem() {"
          "  showConfirm('Are you sure you want to restart the system?', function() {"
          "    fetch('/api/reboot', {method: 'POST'}).then(function() {"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}";

  // Factory Reset
  html += "function factoryReset() {"
          "  showConfirm('WARNING: Factory Reset\\n\\nThis will erase ALL saved settings and restore defaults from config.h:\\n\\n• Mode settings (DMR, D-Star, etc.)\\n• WiFi & network configuration\\n• MQTT settings\\n• Hardware pin assignments\\n• All preferences\\n\\nThis action CANNOT be undone!\\n\\nAre you sure?', function() {"
          "    showConfirm('FINAL CONFIRMATION\\n\\nAll settings will be permanently erased.\\n\\nProceed with factory reset?', function() {"
          "      fetch('/api/factory-reset', {method: 'POST'}).then(function() {"
          "        document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Factory reset complete. Rebooting... Page will reload in 10 seconds.</div>';"
          "        setTimeout(function() { location.reload(); }, 10000);"
          "      });"
          "    });"
          "  });"
          "}";

  // Clean start: complete NVS erase on the next boot
  html += "function nvsCleanStart() {";
  html += "  showConfirm('Clean Start\\n\\nThis erases the COMPLETE settings memory (NVS):\\n\\n• all hotspot settings (WiFi, DMR, callsign, ...)\\n• data left by other firmware (frees space)\\n• WiFi stack data\\n\\nAfter the reboot the hotspot starts as new: connect to WiFi " WIFI_AP_SSID " (password " WIFI_AP_PASSWORD ") and set it up again.\\n\\nTip: Export Config first.\\n\\nContinue?', function() {";
  html += "    showConfirm('FINAL CONFIRMATION\\n\\nErase the complete settings memory now?', function() {"
          "      fetch('/api/nvs-clean-start', {method: 'POST'}).then(function() {";
  html += "        document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:22px;text-align:center;\">Clean start: rebooting and erasing the settings memory.<br><br>Connect to WiFi <b>" WIFI_AP_SSID "</b> to set up the hotspot again.</div>';";
  html += "      });"
          "    });"
          "  });"
          "}";

  // Preferences Reset (Reset All Settings)
  html += "function prefsReset() {"
          "  showConfirm('Reset All Settings\\n\\nThis will clear ALL preferences in NVS.\\n\\nAre you sure you want to proceed?', function() {"
          "    showConfirm('FINAL CONFIRMATION\\n\\nAll preferences will be erased.\\n\\nProceed with reset?', function() {"
          "      fetch('/api/prefs-reset', {method: 'POST'}).then(function() {"
          "        showConfirm('Preferences have been cleared.\\n\\nDo you want to reboot now?', function() {"
          "          fetch('/api/reboot', {method: 'POST'}).then(function() {"
          "            document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "            setTimeout(function() { location.reload(); }, 10000);"
          "          });"
          "        }, function() { showAlert('Preferences have been cleared. Please review settings before rebooting.'); });"
          "      });"
          "    });"
          "  });"
          "}";

  // Restart MMDVM (all 6 mode tasks)
  html += "function restartMMDVM() {"
          "  showConfirm('Restart MMDVM protocol tasks?\\n\\nThis will stop all mode tasks and restart only the enabled ones.', function() {"
          "    fetch('/api/restart-mmdvm', {method: 'POST'}).then(function(r) { return r.text(); }).then(function(msg) {"
          "      showAlert(msg);"
          "    });"
          "  });"
          "}";

  // Restart MQTT
  html += "function restartMQTT() {"
          "  showConfirm('Restart MQTT connection?', function() {"
          "    fetch('/api/restart-mqtt', {method: 'POST'}).then(function(r) { return r.text(); }).then(function(msg) {"
          "      showAlert(msg);"
          "    });"
          "  });"
          "}";

  // Restart All Services
  html += "function restartServices() {"
          "  showConfirm('Restart MMDVM and MQTT services?\\n\\nOnly enabled services will be restarted.', function() {"
          "    fetch('/api/restart-services', {method: 'POST'}).then(function(r) { return r.text(); }).then(function(msg) {"
          "      showAlert(msg);"
          "    });"
          "  });"
          "}";

  // Show Preferences (inline)
  html += "function showPreferences() {"
          "  fetch('/api/show-prefs').then(function(r) { return r.text(); }).then(function(data) {"
          "    showPrefsInline('NVS Preferences', data);"
          "  });"
          "}";

  // Show Preferences RAW (inline)
  html += "function showPreferencesRaw() {"
          "  fetch('/api/show-prefs-raw').then(function(r) { return r.text(); }).then(function(data) {"
          "    showPrefsInline('NVS Preferences RAW', data);"
          "  });"
          "}";

  // Shared inline display for preferences
  html += "function showPrefsInline(title, data) {"
          "  var container = document.querySelector('.container');"
          "  container.innerHTML = '<h1>' + title + '</h1>';"
          "  container.innerHTML += '<button class=\"btn btn-primary\" onclick=\"location.reload()\" style=\"margin-bottom:15px;\">Back to Administration</button>';"
          "  var content = document.createElement('div');"
          "  content.className = 'card';"
          "  content.style.fontFamily = 'monospace';"
          "  content.style.fontSize = '13px';"
          "  content.style.overflowX = 'auto';"
          "  content.innerHTML = data;"
          "  container.appendChild(content);"
          "  var backBtn = document.createElement('button');"
          "  backBtn.className = 'btn btn-primary';"
          "  backBtn.textContent = 'Back to Administration';"
          "  backBtn.style.marginTop = '15px';"
          "  backBtn.onclick = function() { location.reload(); };"
          "  container.appendChild(backBtn);"
          "  window.scrollTo(0, 0);"
          "}";

  // Repair Preferences
  html += "function repairPreferences() {"
          "  showConfirm('Repair Preferences\\n\\nThis will check all preference keys and add any missing ones with defaults from config.h.\\n\\nYour existing preferences will be preserved!\\n\\nContinue?', function() {"
          "    fetch('/api/repair-prefs', {method: 'POST'}).then(function(r) { return r.text(); }).then(function(msg) {"
          "      showAlert(msg);"
          "      if (msg.indexOf('Repaired') >= 0 || msg.indexOf('added') >= 0) {"
          "        setTimeout(function() { location.reload(); }, 2000);"
          "      }"
          "    });"
          "  });"
          "}";

  // Export Config
  html += "function exportConfig() {"
          "  var mdns = window.mdnsHostname || 'mmdvm';"
          "  var now = new Date();"
          "  var pad = n => n.toString().padStart(2, '0');"
          "  var ts = now.getFullYear() + pad(now.getMonth()+1) + pad(now.getDate()) + '_' + pad(now.getHours()) + pad(now.getMinutes()) + pad(now.getSeconds());"
          "  var defaultName = mdns + '-' + ts + '.txt';"
          "  window.showFilenamePrompt(defaultName, function(fname) {"
          "    fetch('/api/export-config').then(function(r) { return r.blob(); }).then(function(blob) {"
          "      var url = window.URL.createObjectURL(blob);"
          "      var a = document.createElement('a');"
          "      a.href = url;"
          "      a.download = fname;"
          "      a.click();"
          "      window.URL.revokeObjectURL(url);"
          "    });"
          "  });"
          "}";

  // Import Config
  html += "function importConfig() {"
          "  var fileInput = document.getElementById('config-file');"
          "  var file = fileInput.files[0];"
          "  if (!file) return;"
          "  showConfirm('Import configuration from: ' + file.name + '?\\n\\nWARNING: This will overwrite ALL current settings!\\n\\nThis action CANNOT be undone!\\n\\nContinue?', function() {"
          "    var reader = new FileReader();"
          "    reader.onload = function(e) {"
          "      fetch('/api/import-config', {method: 'POST', headers: {'Content-Type': 'text/plain'}, body: e.target.result}).then(function(r) { return r.text(); }).then(function(msg) {"
          "        showAlert(msg + '\\n\\nThe device will now reboot.');"
          "        fetch('/api/reboot', {method: 'POST'});"
          "        document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Configuration imported. Rebooting... Page will reload in 10 seconds.</div>';"
          "        setTimeout(function() { location.reload(); }, 10000);"
          "      });"
          "    };"
          "    reader.readAsText(file);"
          "  }, function() { fileInput.value = ''; });"
          "}"
          "document.getElementById('config-file').addEventListener('change', function(e) {"
          "  var file = e.target.files[0];"
          "  if (!file) return;"
          "  if (!file.name.match(/\\.(txt|cfg|conf)$/i)) {"
          "    showAlert('Please select a valid configuration file (.txt, .cfg, or .conf)');"
          "    e.target.value = '';"
          "    return;"
          "  }"
          "  importConfig();"
          "});";

  html += "window.onload = function() { showNvsNamespaces(); }";

  html += "</script>";

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_ADMIN_H
