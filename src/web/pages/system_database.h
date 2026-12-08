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
 * system_database.h - Database Management Page
 *
 * Provides interface for:
 * - Managing database files (CSV and SQLite)
 * - File browser with upload, delete and mkdir
 * - DMR Radio ID search
 */

#ifndef WEB_SYSTEM_DATABASE_H
#define WEB_SYSTEM_DATABASE_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

String getSystemDatabasePageHTML()
{
  HtmlOut html;
  html.reserve(52000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Database Management</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-database");

  html += "<div class='container'>"
          "<h1>Database Management</h1>"
          "<p>Manage database files and search DMR Radio IDs.</p>"
          "<div class='admin-grid'>";

  // Card 1: SD Card File Browser
  html += "<div class='card'>"
          "<h3>SD Card Browser</h3>"
          "<span id='sd-browser-path' style='display:inline-block;font-size:12px;font-family:monospace;padding:2px 8px;border-radius:10px;background:#1565c0;color:#fff;margin-bottom:6px'>/</span>"
          "<p>Browse, download and delete files on the SD card</p>"
          "<div style='overflow-x:auto;margin-bottom:10px;'>"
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
          "</div>"
          "<div style='display:flex;gap:6px;align-items:center;flex-wrap:wrap;'>"
          "  <button id='sd-browser-refresh-btn' class='btn btn-primary' onclick='sdBrsRefresh()' style='padding:3px 10px;font-size:0.85em;'>&#8635; Refresh</button>"
          "  <button id='sd-browser-upload-btn' class='btn btn-primary' onclick='sdBrsUploadShow()' style='padding:3px 10px;font-size:0.85em;background:#1565c0;border-color:#1565c0;'>&#8679; Upload</button>"
          "</div>"
          "<div id='sd-upload-row' style='display:none;align-items:center;gap:6px;margin-top:6px;'>"
          "  <input type='file' id='sd-upload-file' style='flex:1;font-size:12px;min-width:0;'>"
          "  <button class='btn btn-success' onclick='sdBrsUpload()' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Upload</button>"
          "  <button class='btn btn-secondary' onclick='sdBrsUploadHide()' style='padding:3px 10px;font-size:0.85em;flex-shrink:0;'>Cancel</button>"
          "</div>"
          "<div id='sd-upload-status' style='display:none;font-size:12px;margin-top:4px;padding:0 2px;'></div>";
  html += "</div>"; // close SD browser card

  // Card 2: SQLite Database Download
  html += "<div class='card'>"
          "<h3>SQLite Database Download</h3>"
          "<div id='sqlite-db-info'><p>Loading...</p></div>"
          "<div class='action-buttons-vertical'>"
          "  <button class='btn btn-primary' id='check-sqlite-btn' onclick='checkSQLiteUpdate()'>Check for Updates</button>"
          "  <button class='btn btn-success' id='download-sqlite-btn' onclick='startDownloadSQLite()'>Download SQLite Database</button>"
          "  <button class='btn btn-danger' id='delete-sqlite-btn' onclick='deleteSQLiteDatabase()' style='display:none'>Delete SQLite Database</button>"
          "</div>"
          "<div id='sqlite-progress-container' class='progress-container'>"
          "  <div class='progress-bar'>"
          "    <div id='sqlite-progress-fill' class='progress-fill'></div>"
          "    <div id='sqlite-progress-text' class='progress-text'>0%</div>"
          "  </div>"
          "  <p id='sqlite-bytes' style='margin-top:5px; font-size:0.9em'>0 / 0 bytes</p>"
          "  <p id='sqlite-status-text' style='margin-top:5px; font-size:0.9em'>Starting...</p>"
          "</div>"
          "</div>";

  // Card 3: CSV Database Download
  html += "<div class='card'>"
          "<h3>CSV Database Download</h3>"
          "<div id='csv-db-info'><p>Loading...</p></div>"
          "<div class='action-buttons-vertical'>"
          "  <button class='btn btn-primary' id='check-csv-btn' onclick='checkCSVUpdate()'>Check for Updates</button>"
          "  <button class='btn btn-success' id='download-csv-btn' onclick='startDownloadCSV()'>Download CSV Database</button>"
          "  <button class='btn btn-danger' id='delete-csv-btn' onclick='deleteCSVDatabase()' style='display:none'>Delete CSV Database</button>"
          "</div>"
          "<div id='csv-progress-container' class='progress-container'>"
          "  <div class='progress-bar'>"
          "    <div id='csv-progress-fill' class='progress-fill'></div>"
          "    <div id='csv-progress-text' class='progress-text'>0%</div>"
          "  </div>"
          "  <p id='csv-bytes' style='margin-top:5px; font-size:0.9em'>0 / 0 bytes</p>"
          "  <p id='csv-status-text' style='margin-top:5px; font-size:0.9em'>Starting...</p>"
          "</div>"
          "</div>";

  // Card 4: DMR Radio ID Search (SQLite)
  html += "<div class='card'>"
          "<h3>DMR Radio ID Search (SQLite)</h3>"
          "<p>Search for a DMR user by Radio ID (7 digits) in SQLite database:</p>"
          "<input type='text' id='sqlite-search-id' placeholder='1234567' maxlength='7' autocomplete='off'>"
          "<button class='btn btn-primary' id='sqlite-search-btn' onclick='searchSQLite()'>Search</button>"
          "<div id='sqlite-result' style='margin-top:15px'></div>"
          "</div>";

  // Card 5: DMR Radio ID Search (CSV)
  html += "<div class='card'>"
          "<h3>DMR Radio ID Search (CSV)</h3>"
          "<p>Search for a DMR user by Radio ID (7 digits):</p>"
          "<input type='text' id='search-id' placeholder='1234567' maxlength='7' autocomplete='off'>"
          "<button class='btn btn-primary' id='search-btn' onclick='searchRadioId()'>Search</button>"
          "<div id='search-result' style='margin-top:15px'></div>"
          "</div>";

  html += "</div>"; // Close admin-grid

  html += "<script>";

  // Styled modal helpers (matching system_wifi / system_admin)
  html += "window.showModal = function(contentFn) {"
          "  var overlay = document.createElement('div');"
          "  overlay.className = 'modal-overlay';"
          "  var box = document.createElement('div');"
          "  box.className = 'modal-box';"
          "  contentFn(box, function() { document.body.removeChild(overlay); });"
          "  overlay.appendChild(box);"
          "  overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); });"
          "  document.body.appendChild(overlay);"
          "  return overlay;"
          "};"
          "window.showAlert = function(msg) {"
          "  showModal(function(box, close) {"
          "    box.innerHTML = '<h4>' + msg + '</h4>';"
          "    var btns = document.createElement('div');"
          "    btns.className = 'modal-buttons';"
          "    var ok = document.createElement('button');"
          "    ok.textContent = 'OK';"
          "    ok.className = 'btn btn-primary';"
          "    ok.onclick = close;"
          "    btns.appendChild(ok);"
          "    box.appendChild(btns);"
          "  });"
          "};"
          "window.showConfirm = function(msg, onYes) {"
          "  showModal(function(box, close) {"
          "    box.innerHTML = '<h4>' + msg + '</h4>';"
          "    var btns = document.createElement('div');"
          "    btns.className = 'modal-buttons';"
          "    var yes = document.createElement('button');"
          "    yes.textContent = 'Yes';"
          "    yes.className = 'btn btn-success';"
          "    yes.onclick = function() { close(); onYes(); };"
          "    var no = document.createElement('button');"
          "    no.textContent = 'Cancel';"
          "    no.className = 'btn btn-danger';"
          "    no.onclick = close;"
          "    btns.appendChild(yes);"
          "    btns.appendChild(no);"
          "    box.appendChild(btns);"
          "  });"
          "};";

  html += "window.onload = function() {"
          "  loadSDCardInfo();"
          "  fetch('/api/sdcard/browse/mkdir?path=/database', {method:'POST'})"
          "    .then(function(){ sdBrsNavigate('/database'); })"
          "    .catch(function(){ sdBrsNavigate('/database'); });"
          "};";

  // Helper functions to disable/enable all buttons during download
  html += "function disableAllButtons() {"
          "  var btns = ['sd-browser-refresh-btn','sd-browser-upload-btn','check-csv-btn','download-csv-btn','delete-csv-btn','check-sqlite-btn','download-sqlite-btn','delete-sqlite-btn','search-btn','sqlite-search-btn'];"
          "  btns.forEach(function(id){ var b=document.getElementById(id); if(b) b.disabled=true; });"
          "  document.querySelectorAll('#sd-browser-body button, #sd-browser-body a.btn').forEach(function(b){ b.disabled=true; b.style.pointerEvents='none'; b.style.opacity='0.4'; });"
          "}"
          "function enableAllButtons() {"
          "  var btns = ['sd-browser-refresh-btn','sd-browser-upload-btn','check-csv-btn','download-csv-btn','delete-csv-btn','check-sqlite-btn','download-sqlite-btn','delete-sqlite-btn','search-btn','sqlite-search-btn'];"
          "  btns.forEach(function(id){ var b=document.getElementById(id); if(b) b.disabled=false; });"
          "  document.querySelectorAll('#sd-browser-body button, #sd-browser-body a.btn').forEach(function(b){ b.disabled=false; b.style.pointerEvents=''; b.style.opacity=''; });"
          "}";

  // Load SD card info (CSV and SQLite database status)
  html += "function loadSDCardInfo() {"
          "  fetch('/api/sdcard/info').then(r=>r.json()).then(data=>{"
          "    updateDBInfo(data);"
          "  }).catch(e=>{"
          "    console.error('Error loading SD info:', e);"
          "    document.getElementById('csv-db-info').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "    document.getElementById('sqlite-db-info').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "  });"
          "}";

  // Update display with database info
  html += "function updateDBInfo(data) {"
          "  var csvHtml = '<div class=\"metric\"><span class=\"metric-label\">File exists:</span><span class=\"metric-value\">'+(data.csv_exists?'YES':'NO')+'</span></div>';"
          "  if(data.csv_exists) csvHtml += '<div class=\"metric\"><span class=\"metric-label\">Local size:</span><span class=\"metric-value\">'+data.csv_local_size.toLocaleString()+' bytes</span></div>';"
          "  if(data.csv_remote_size>0) {"
          "    csvHtml += '<div class=\"metric\"><span class=\"metric-label\">Remote size:</span><span class=\"metric-value\">'+data.csv_remote_size.toLocaleString()+' bytes</span></div>';"
          "    if(data.csv_update_available) { csvHtml += '<p class=\"update-available\">Update available!</p>'; document.getElementById('download-csv-btn').style.background='#4CAF50'; }"
          "    else csvHtml += '<p class=\"up-to-date\">Database is up to date</p>';"
          "  }"
          "  document.getElementById('csv-db-info').innerHTML = csvHtml;"
          "  document.getElementById('delete-csv-btn').style.display = data.csv_exists ? 'block' : 'none';"
          "  var sqlHtml = '<div class=\"metric\"><span class=\"metric-label\">File exists:</span><span class=\"metric-value\">'+(data.sqlite_exists?'YES':'NO')+'</span></div>';"
          "  if(data.sqlite_exists) sqlHtml += '<div class=\"metric\"><span class=\"metric-label\">Local size:</span><span class=\"metric-value\">'+data.sqlite_local_size.toLocaleString()+' bytes</span></div>';"
          "  if(data.sqlite_remote_size>0) {"
          "    sqlHtml += '<div class=\"metric\"><span class=\"metric-label\">Remote size:</span><span class=\"metric-value\">'+data.sqlite_remote_size.toLocaleString()+' bytes</span></div>';"
          "    if(data.sqlite_update_available) { sqlHtml += '<p class=\"update-available\">Update available!</p>'; document.getElementById('download-sqlite-btn').style.background='#4CAF50'; }"
          "    else sqlHtml += '<p class=\"up-to-date\">Database is up to date</p>';"
          "  }"
          "  document.getElementById('sqlite-db-info').innerHTML = sqlHtml;"
          "  document.getElementById('delete-sqlite-btn').style.display = data.sqlite_exists ? 'block' : 'none';"
          "}";

  // Refresh/check for updates (calls remote server - now automatic)
  html += "function checkCSVUpdate() {"
          "  document.getElementById('check-csv-btn').disabled = true;"
          "  document.getElementById('check-sqlite-btn').disabled = true;"
          "  document.getElementById('csv-db-info').innerHTML = '<p>Checking for updates...</p>';"
          "  document.getElementById('sqlite-db-info').innerHTML = '<p>Checking for updates...</p>';"
          "  fetch('/api/sdcard/info').then(r=>r.json()).then(data=>{"
          "    document.getElementById('check-csv-btn').disabled = false;"
          "    document.getElementById('check-sqlite-btn').disabled = false;"
          "    updateDBInfo(data);"
          "  }).catch(e=>{"
          "    document.getElementById('check-csv-btn').disabled = false;"
          "    document.getElementById('check-sqlite-btn').disabled = false;"
          "    document.getElementById('csv-db-info').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "    document.getElementById('sqlite-db-info').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "  });"
          "}";
  html += "function checkSQLiteUpdate() { checkCSVUpdate(); }"; // Same function, checks both

  // Refresh file list — delegates to the browser card
  html += "function refreshFileList() { sdBrsRefresh(); }";

  // CSV Database download
  html += "var csvPollInterval;"
          "function startDownloadCSV() {"
          "  disableAllButtons();"
          "  document.getElementById('csv-progress-container').style.display = 'block';"
          "  document.getElementById('csv-progress-fill').style.width = '0%';"
          "  document.getElementById('csv-progress-text').textContent = '0%';"
          "  document.getElementById('csv-bytes').textContent = '0 / 0 bytes';"
          "  document.getElementById('csv-status-text').textContent = 'Starting...';"
          "  fetch('/api/sdcard/download/csv');"
          "  csvPollInterval = setInterval(updateCSVStatus, 500);"
          "}"
          "function updateCSVStatus() {"
          "  fetch('/api/sdcard/status/csv')"
          "    .then(r => { console.log('CSV API response:', r.status); return r.json(); })"
          "    .then(data => {"
          "      console.log('CSV data:', data);"
          "      document.getElementById('csv-progress-fill').style.width = data.progress + '%';"
          "      document.getElementById('csv-progress-text').textContent = data.progress + '%';"
          "      var bytes = data.bytesWritten.toLocaleString() + ' / ' + data.bytesTotal.toLocaleString() + ' bytes';"
          "      document.getElementById('csv-bytes').textContent = bytes;"
          "      document.getElementById('csv-status-text').textContent = data.status;"
          "      if(!data.active && data.progress >= 100) {"
          "        clearInterval(csvPollInterval);"
          "        enableAllButtons();"
          "        setTimeout(()=>{ loadSDCardInfo(); refreshFileList(); document.getElementById('csv-progress-container').style.display = 'none'; }, 5000);"
          "      } else if(!data.active && data.status.includes('ERROR')) {"
          "        clearInterval(csvPollInterval);"
          "        enableAllButtons();"
          "      }"
          "    })"
          "    .catch(err => console.error('CSV status error:', err));"
          "}";

  // SQLite Database download
  html += "var sqlitePollInterval;"
          "function startDownloadSQLite() {"
          "  disableAllButtons();"
          "  document.getElementById('sqlite-progress-container').style.display = 'block';"
          "  document.getElementById('sqlite-progress-fill').style.width = '0%';"
          "  document.getElementById('sqlite-progress-text').textContent = '0%';"
          "  document.getElementById('sqlite-bytes').textContent = '0 / 0 bytes';"
          "  document.getElementById('sqlite-status-text').textContent = 'Starting...';"
          "  fetch('/api/sdcard/download/sqlite');"
          "  sqlitePollInterval = setInterval(updateSQLiteStatus, 500);"
          "}"
          "function updateSQLiteStatus() {"
          "  fetch('/api/sdcard/status/sqlite')"
          "    .then(r => { console.log('SQLite API response:', r.status); return r.json(); })"
          "    .then(data => {"
          "      console.log('SQLite data:', data);"
          "      document.getElementById('sqlite-progress-fill').style.width = data.progress + '%';"
          "      document.getElementById('sqlite-progress-text').textContent = data.progress + '%';"
          "      var bytes = data.bytesWritten.toLocaleString() + ' / ' + data.bytesTotal.toLocaleString() + ' bytes';"
          "      document.getElementById('sqlite-bytes').textContent = bytes;"
          "      document.getElementById('sqlite-status-text').textContent = data.status;"
          "      if(!data.active && data.progress >= 100) {"
          "        clearInterval(sqlitePollInterval);"
          "        enableAllButtons();"
          "        setTimeout(()=>{ loadSDCardInfo(); refreshFileList(); document.getElementById('sqlite-progress-container').style.display = 'none'; }, 5000);"
          "      } else if(!data.active && data.status.includes('ERROR')) {"
          "        clearInterval(sqlitePollInterval);"
          "        enableAllButtons();"
          "      }"
          "    })"
          "    .catch(err => console.error('SQLite status error:', err));"
          "}";

  // Delete CSV database
  html += "function deleteCSVDatabase() {"
          "  showConfirm('Delete CSV database file?', function() {"
          "    fetch('/api/sdcard/delete/csv').then(r=>r.json()).then(data=>{"
          "      showAlert(data.message);"
          "      loadSDCardInfo();"
          "      refreshFileList();"
          "    });"
          "  });"
          "}";

  // Delete SQLite database
  html += "function deleteSQLiteDatabase() {"
          "  showConfirm('Delete SQLite database file?', function() {"
          "    fetch('/api/sdcard/delete/sqlite').then(r=>r.json()).then(data=>{"
          "      showAlert(data.message);"
          "      loadSDCardInfo();"
          "      refreshFileList();"
          "    });"
          "  });"
          "}";

  // Search Radio ID (CSV)
  html += "function searchRadioId() {"
          "  var id = document.getElementById('search-id').value.trim();"
          "  if(!id) { showAlert('Please enter a Radio ID'); return; }"
          "  if(!/^[0-9]{7}$/.test(id)) { showAlert('Radio ID must be exactly 7 digits (0-9)'); return; }"
          "  document.getElementById('search-btn').disabled = true;"
          "  document.getElementById('search-result').innerHTML = '<p>Searching...</p>';"
          "  fetch('/api/dmr/user/?id=' + id).then(r=>r.json()).then(data=>{"
          "    document.getElementById('search-btn').disabled = false;"
          "    if(data.results && data.results.length > 0) {"
          "      var r = data.results[0];"
          "      var html = '<table>';"
          "      html += '<tr><td style=\"font-weight:bold\">Radio ID:</td><td>' + r.radio_id + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Callsign:</td><td>' + r.callsign + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Name:</td><td>' + r.name + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">City:</td><td>' + r.city + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">State:</td><td>' + (r.state || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Country:</td><td>' + r.country + '</td></tr>';"
          "      html += '</table>';"
          "      document.getElementById('search-result').innerHTML = html;"
          "    } else {"
          "      document.getElementById('search-result').innerHTML = '<p style=\"color:#dc3545\">No results found for Radio ID: ' + id + '</p>';"
          "    }"
          "  }).catch(e=>{"
          "    document.getElementById('search-btn').disabled = false;"
          "    document.getElementById('search-result').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "  });"
          "}";

  // Search SQLite
  html += "function searchSQLite() {"
          "  var id = document.getElementById('sqlite-search-id').value.trim();"
          "  if(!id) { showAlert('Please enter a Radio ID'); return; }"
          "  if(!/^[0-9]{7}$/.test(id)) { showAlert('Radio ID must be exactly 7 digits (0-9)'); return; }"
          "  document.getElementById('sqlite-search-btn').disabled = true;"
          "  document.getElementById('sqlite-result').innerHTML = '<p>Searching...</p>';"
          "  fetch('/api/sqlite/search?field=radio_id&value=' + id).then(r=>r.json()).then(data=>{"
          "    document.getElementById('sqlite-search-btn').disabled = false;"
          "    if(data.error) {"
          "      document.getElementById('sqlite-result').innerHTML = '<p style=\"color:#dc3545\">Error: ' + data.error + '</p>';"
          "      return;"
          "    }"
          "    if(data.results && data.results.length > 0) {"
          "      var r = data.results[0];"
          "      var html = '<table>';"
          "      html += '<tr><td style=\"font-weight:bold\">Radio ID:</td><td>' + (r.radio_id || r.RADIO_ID || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Callsign:</td><td>' + (r.callsign || r.CALLSIGN || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Name:</td><td>' + (r.first_name || r.FIRST_NAME || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">City:</td><td>' + (r.city || r.CITY || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">State:</td><td>' + (r.state || r.STATE || 'N/A') + '</td></tr>';"
          "      html += '<tr><td style=\"font-weight:bold\">Country:</td><td>' + (r.country || r.COUNTRY || 'N/A') + '</td></tr>';"
          "      html += '</table>';"
          "      document.getElementById('sqlite-result').innerHTML = html;"
          "    } else {"
          "      document.getElementById('sqlite-result').innerHTML = '<p style=\"color:#dc3545\">No results found for Radio ID: ' + id + '</p>';"
          "    }"
          "  }).catch(e=>{"
          "    document.getElementById('sqlite-search-btn').disabled = false;"
          "    document.getElementById('sqlite-result').innerHTML = '<p style=\"color:#dc3545\">Error: ' + e.message + '</p>';"
          "  });"
          "}";

  // SD card browser JS
  html += "function sdBrsFormatSize(b) {"
          "  if (b >= 1048576) return (b/1048576).toFixed(1) + ' MB';"
          "  if (b >= 1024) return (b/1024).toFixed(1) + ' KB';"
          "  return b + ' B';"
          "}"
          "var sdBrsCurrentPath = '/';"
          "function sdBrsRefresh() { sdBrsNavigate(sdBrsCurrentPath); }"
          "function sdBrsNavThis(el) { sdBrsNavigate(el.dataset.path); }"
          "function sdBrsDelThis(el) { sdBrsDeleteFile(el.dataset.path); }"
          "function sdBrsNavigate(path) {"
          "  sdBrsCurrentPath = path;"
          "  document.getElementById('sd-browser-path').textContent = path;"
          "  var tbody = document.getElementById('sd-browser-body');"
          "  tbody.innerHTML = '<tr><td colspan=\"3\" style=\"color:#aaa;padding:8px;text-align:center\">Loading...</td></tr>';"
          "  fetch('/api/sdcard/ls?path=' + encodeURIComponent(path))"
          "    .then(function(r) { return r.json(); })"
          "    .then(function(data) {"
          "      if (data.mounted === false) {"
          "        tbody.innerHTML = '<tr><td colspan=\"3\" style=\"color:#dc3545;padding:8px;text-align:center\">SD card not mounted</td></tr>';"
          "        return;"
          "      }"
          "      var entries = data.entries || [];"
          "      entries.sort(function(a,b) { if(a.isDir!==b.isDir) return a.isDir?-1:1; return a.name.localeCompare(b.name); });"
          "      var rows = '';"
          "      entries.forEach(function(e) {"
          "        rows += '<tr style=\"border-bottom:1px solid #333\">';"
          "        if (e.isDir) {"
          "          rows += '<td style=\"padding:4px 6px;cursor:pointer;color:#5b9bd5\" data-path=\"' + e.path + '\" onclick=\"sdBrsNavThis(this)\">&#128193; ' + e.name + '/</td>';"
          "          rows += '<td style=\"padding:4px 6px;color:#aaa;font-size:11px\">dir</td>';"
          "          rows += '<td style=\"padding:4px 2px;text-align:right\"><button class=\"btn btn-danger\" data-path=\"' + e.path + '\" style=\"padding:2px 8px;font-size:12px\" onclick=\"sdBrsDelThis(this)\">Del</button></td>';"
          "        } else {"
          "          rows += '<td style=\"padding:4px 6px\">&#128196; ' + e.name + '</td>';"
          "          rows += '<td style=\"padding:4px 6px;color:#aaa;font-size:11px\">' + sdBrsFormatSize(e.size) + '</td>';"
          "          var isBootLogoSd = /^bootlogo.*\\.bin$/i.test(e.name);"
          "          rows += '<td style=\"padding:4px 2px;text-align:right;white-space:nowrap\">';"
          "          if (isBootLogoSd) rows += '<button class=\"btn btn-success\" data-path=\"' + e.path + '\" style=\"padding:2px 8px;font-size:12px;margin-right:4px\" onclick=\"sdBrsSetBoot(this)\">&#x1F5A5; Boot</button>';"
          "          rows += '<a href=\"/api/sdcard/browse/download?path=' + encodeURIComponent(e.path) + '\" download=\"' + e.name + '\" class=\"btn btn-secondary\" style=\"padding:2px 8px;font-size:12px;text-decoration:none;display:inline-block;margin-right:4px\">DL</a>';"
          "          rows += '<button class=\"btn btn-danger\" data-path=\"' + e.path + '\" style=\"padding:2px 8px;font-size:12px\" onclick=\"sdBrsDelThis(this)\">Del</button>';"
          "          rows += '</td>';"
          "        }"
          "        rows += '</tr>';"
          "      });"
          "      if (!rows) rows = '<tr><td colspan=\"3\" style=\"color:#aaa;padding:8px;text-align:center\">Empty directory</td></tr>';"
          "      tbody.innerHTML = rows;"
          "    })"
          "    .catch(function() { tbody.innerHTML = '<tr><td colspan=\"3\" style=\"color:#dc3545;padding:8px\">Error loading directory</td></tr>'; });"
          "}"
          "function sdBrsDeleteFile(path) {"
          "  showConfirm('Delete: ' + path + '?', function() {"
          "    fetch('/api/sdcard/browse/delete?path=' + encodeURIComponent(path), {method:'POST'})"
          "      .then(function(r) { return r.text(); })"
          "      .then(function(msg) { showAlert(msg); sdBrsRefresh(); })"
          "      .catch(function() { showAlert('Error deleting file'); });"
          "  });"
          "}"
          "function doSetBootlogo(apiUrl, label) {"
          "  showConfirm('Set \"' + label + '\" as boot logo?\\nThis overwrites /bootlogo.bin on flash.', function() {"
          "    fetch(apiUrl, {method:'POST'})"
          "      .then(function(r) { return r.text(); })"
          "      .then(function(msg) {"
          "        showConfirm(msg + '\\n\\nReboot now to apply the new boot logo?', function() {"
          "          fetch('/api/reboot', {method:'POST'});"
          "        });"
          "      })"
          "      .catch(function() { showAlert('Error setting boot logo'); });"
          "  });"
          "}"
          "function sdBrsSetBoot(el) {"
          "  doSetBootlogo('/api/sdcard/set-bootlogo?path=' + encodeURIComponent(el.dataset.path), el.dataset.path);"
          "}"
          "function sdBrsUploadShow() {"
          "  var row = document.getElementById('sd-upload-row');"
          "  if (row.style.display === 'none' || !row.style.display) {"
          "    row.style.display = 'flex';"
          "    document.getElementById('sd-upload-file').value = '';"
          "    document.getElementById('sd-upload-status').style.display = 'none';"
          "  } else { row.style.display = 'none'; }"
          "}"
          "function sdBrsUploadHide() {"
          "  document.getElementById('sd-upload-row').style.display = 'none';"
          "  document.getElementById('sd-upload-status').style.display = 'none';"
          "}"
          "function sdBrsUpload() {"
          "  var fi = document.getElementById('sd-upload-file');"
          "  if (!fi.files.length) { showAlert('Please select a file'); return; }"
          "  var file = fi.files[0];"
          "  var fd = new FormData(); fd.append('file', file, file.name);"
          "  var st = document.getElementById('sd-upload-status');"
          "  st.style.display = 'block'; st.style.color = '#aaa'; st.textContent = 'Uploading...';"
          "  var xhr = new XMLHttpRequest();"
          "  xhr.upload.onprogress = function(e) { if (e.lengthComputable) st.textContent = 'Uploading ' + Math.round(e.loaded*100/e.total) + '%'; };"
          "  xhr.onload = function() {"
          "    var ok = xhr.status === 200;"
          "    st.style.color = ok ? '#2e7d32' : '#c62828'; st.textContent = xhr.responseText;"
          "    if (ok) { fi.value = ''; document.getElementById('sd-upload-row').style.display = 'none'; sdBrsRefresh(); }"
          "  };"
          "  xhr.onerror = function() { st.style.color = '#c62828'; st.textContent = 'Network error'; };"
          "  xhr.open('POST', '/api/sdcard/upload?path=' + encodeURIComponent(sdBrsCurrentPath));"
          "  xhr.send(fd);"
          "}";

  html += "</script>";

  html += getFooter();
  html += "</div>"; // Close container
  html += "</body></html>";

  return html;
}

#endif // WEB_SYSTEM_DATABASE_H
