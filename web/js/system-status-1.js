let autoRefresh = true;
function updateStatus() {
  if (!autoRefresh) return;
  fetch('/api/status').then(r => r.json()).then(data => {
    renderStatus(data);
  }).
  catch(e => console.log('Failed to fetch status:', e));
}
function renderStatus(data) {
  let html = '<div class="status-grid">';
  html += '<div class="card"><h3>Station Information</h3>';
  var callsignClass = data.station.isDefaultCallsign ? 'disconnected' : 'connected';
  var callsignText = data.station.isDefaultCallsign ? 'Callsign: N0CALL (Not Configured)' : 'Callsign: ' + data.station.callsign;
  html += '<div class="status ' + callsignClass + '">' + callsignText + '</div>';
  html += '<div class="metric"><span class="metric-label">DMR ID:</span><span class="metric-value">' + data.station.dmrId + '</span></div>';
  html += '<div class="metric"><span class="metric-label">SSID:</span><span class="metric-value">' + (data.station.ssid === 0 ? 'None' : data.station.ssid) + '</span></div>';
  var modesHtml = '<div class="mode-badges">';
  if (data.station.modes && data.station.modes.length > 0) {
    data.station.modes.forEach(function(m) {
      modesHtml += '<span class="mode-badge">' + m + '</span>';
    });
  } else {
    modesHtml += 'None';
  }
  modesHtml += '</div>';
  html += '<div class="metric"><span class="metric-label">Enabled Modes:</span><span class="metric-value">' + modesHtml + '</span></div>';
  html += '</div>';
  html += '<div class="card"><h3>WiFi Status</h3>';
  if (data.wifi.connected) {
    html += '<div class="status connected">Status: Connected</div>';
    html += '<div class="metric"><span class="metric-label">SSID:</span><span class="metric-value">' + data.wifi.ssid + '</span></div>';
    html += '<div class="metric"><span class="metric-label">IP Address:</span><span class="metric-value">' + data.wifi.ip + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Gateway:</span><span class="metric-value">' + (data.wifi.gateway || '-') + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Subnet Mask:</span><span class="metric-value">' + (data.wifi.subnet || '-') + '</span></div>';
    html += '<div class="metric"><span class="metric-label">DNS Server:</span><span class="metric-value">' + (data.wifi.dns1 || '-') + '</span></div>';
    if (data.wifi.dns2) html += '<div class="metric"><span class="metric-label">DNS 2:</span><span class="metric-value">' + data.wifi.dns2 + '</span></div>';
    if (data.wifi.dnsBackup) html += '<div class="metric"><span class="metric-label">Backup DNS:</span><span class="metric-value">' + data.wifi.dnsBackup + '</span></div>';
    var rssi = data.wifi.rssi;
    var signalQuality = (rssi >= -50) ? 'Excellent' : (rssi >= -60) ? 'Good' : (rssi >= -70) ? 'Fair' : 'Weak';
    html += '<div class="metric"><span class="metric-label">Signal Strength:</span><span class="metric-value">' + rssi + ' dBm (' + signalQuality + ')</span></div>';
    if (data.wifi.channel) html += '<div class="metric"><span class="metric-label">Channel:</span><span class="metric-value">' + data.wifi.channel + '</span></div>';
    html += '<div class="metric"><span class="metric-label">MAC Address:</span><span class="metric-value">' + data.wifi.mac + '</span></div>';
  } else if (data.wifi.apMode) {
    html += '<div class="status warning">Status: Access Point Mode</div>';
    if (data.wifi.apSSID) html += '<div class="metric"><span class="metric-label">SSID:</span><span class="metric-value">' + data.wifi.apSSID + '</span></div>';
    html += '<div class="metric"><span class="metric-label">AP IP:</span><span class="metric-value">' + data.wifi.apIP + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Clients:</span><span class="metric-value">' + data.wifi.clients + '</span></div>';
    if (data.wifi.channel) html += '<div class="metric"><span class="metric-label">Channel:</span><span class="metric-value">' + data.wifi.channel + '</span></div>';
    html += '<div class="metric"><span class="metric-label">MAC Address:</span><span class="metric-value">' + data.wifi.mac + '</span></div>';
  } else {
    html += '<div class="status disconnected">Status: Disconnected</div>';
  }
  html += '</div>';
  if (data.ethernet) {
    html += '<div class="card"><h3>Ethernet Status</h3>';
    if (data.ethernet.connected) {
      html += '<div class="status connected">Status: Connected</div>';
      html += '<div class="metric"><span class="metric-label">IP Address:</span><span class="metric-value">' + (data.ethernet.ip || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Gateway:</span><span class="metric-value">' + (data.ethernet.gateway || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Subnet Mask:</span><span class="metric-value">' + (data.ethernet.subnet || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">DNS Server:</span><span class="metric-value">' + (data.ethernet.dns1 || '-') + '</span></div>';
      if (data.ethernet.dns2) html += '<div class="metric"><span class="metric-label">DNS 2:</span><span class="metric-value">' + data.ethernet.dns2 + '</span></div>';
      if (data.ethernet.dnsBackup) html += '<div class="metric"><span class="metric-label">Backup DNS:</span><span class="metric-value">' + data.ethernet.dnsBackup + '</span></div>';
      html += '<div class="metric"><span class="metric-label">MAC Address:</span><span class="metric-value">' + (data.ethernet.mac || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Link Speed:</span><span class="metric-value">' + (data.ethernet.linkSpeed !== undefined ? data.ethernet.linkSpeed + ' Mbps' : '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Duplex:</span><span class="metric-value">' + (data.ethernet.duplex || '-') + '</span></div>';
    } else {
      html += '<div class="status disconnected">Status: Not Connected</div>';
      html += '<div class="metric"><span class="metric-label">IP Address:</span><span class="metric-value">' + (data.ethernet.ip || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Gateway:</span><span class="metric-value">' + (data.ethernet.gateway || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Subnet Mask:</span><span class="metric-value">' + (data.ethernet.subnet || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">DNS Server:</span><span class="metric-value">' + (data.ethernet.dns1 || '-') + '</span></div>';
      if (data.ethernet.dns2) html += '<div class="metric"><span class="metric-label">DNS 2:</span><span class="metric-value">' + data.ethernet.dns2 + '</span></div>';
      if (data.ethernet.dnsBackup) html += '<div class="metric"><span class="metric-label">Backup DNS:</span><span class="metric-value">' + data.ethernet.dnsBackup + '</span></div>';
      html += '<div class="metric"><span class="metric-label">MAC Address:</span><span class="metric-value">' + (data.ethernet.mac || '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Link Speed:</span><span class="metric-value">' + (data.ethernet.linkSpeed !== undefined ? data.ethernet.linkSpeed + ' Mbps' : '-') + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Duplex:</span><span class="metric-value">' + (data.ethernet.duplex || '-') + '</span></div>';
    }
    html += '</div>';
  }
  html += '<div class="card"><h3>MMDVM Hardware Status</h3>';
  var noModem = data.mmdvm.ready && data.mmdvm.present === false;
  var mmdvmClass = (data.mmdvm.ready && !noModem) ? 'connected' : 'disconnected';
  html += '<div class="status ' + mmdvmClass + '">Status: ' + (noModem ? 'No modem' : (data.mmdvm.ready ? 'Ready' : 'Not Ready')) + '</div>';
  html += '<div class="metric"><span class="metric-label">RX Frequency:</span><span class="metric-value">' + parseFloat(data.mmdvm.rxFreq).toFixed(4) + ' MHz</span></div>';
  html += '<div class="metric"><span class="metric-label">TX Frequency:</span><span class="metric-value">' + parseFloat(data.mmdvm.txFreq).toFixed(4) + ' MHz</span></div>';
  html += '<div class="metric"><span class="metric-label">Color Code:</span><span class="metric-value">' + data.mmdvm.colorCode + '</span></div>';
  html += '<div class="metric"><span class="metric-label">Power Level:</span><span class="metric-value">' + data.mmdvm.power + '</span></div>';
  if (data.mmdvm.modemHw) {
    html += '<div class="metric"><span class="metric-label">Modem:</span><span class="metric-value">' + data.mmdvm.modemHw + '</span></div>';
    if (data.mmdvm.modemVer) html += '<div class="metric"><span class="metric-label">Version:</span><span class="metric-value">' + data.mmdvm.modemVer + '</span></div>';
    if (data.mmdvm.modemDate) html += '<div class="metric"><span class="metric-label">Build Date:</span><span class="metric-value">' + data.mmdvm.modemDate + '</span></div>';
    if (data.mmdvm.modemCrystal) html += '<div class="metric"><span class="metric-label">Crystal:</span><span class="metric-value">' + data.mmdvm.modemCrystal + '</span></div>';
    if (data.mmdvm.modemChip) html += '<div class="metric"><span class="metric-label">Chip:</span><span class="metric-value">' + data.mmdvm.modemChip + '</span></div>';
    if (data.mmdvm.modemFwBy) html += '<div class="metric"><span class="metric-label">FW by:</span><span class="metric-value">' + data.mmdvm.modemFwBy + '</span></div>';
    if (data.mmdvm.modemGitId) html += '<div class="metric"><span class="metric-label">Git ID:</span><span class="metric-value">' + data.mmdvm.modemGitId + '</span></div>';
  } else if (noModem) {
    html += '<div class="metric"><span class="metric-label">Modem Firmware:</span><span class="metric-value">no response (check wiring / Modem Settings)</span></div>';
  } else if (data.mmdvm.modemFirmware) {
    html += '<div class="metric"><span class="metric-label">Modem Firmware:</span><span class="metric-value">' + data.mmdvm.modemFirmware + '</span></div>';
  }
  html += '</div>';
  html += '<div class="card"><h3>WireGuard Status</h3>';
  if (data.wireguard && data.wireguard.enabled) {
    if (data.wireguard.connected) {
      html += '<div class="status connected">Status: Connected</div>';
      html += '<div class="metric"><span class="metric-label">Local IP:</span><span class="metric-value">' + data.wireguard.localIp + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Endpoint:</span><span class="metric-value">' + data.wireguard.endpoint + ':' + data.wireguard.port + '</span></div>';
      html += '<div class="metric"><span class="metric-label">DNS:</span><span class="metric-value">' + data.wireguard.dns + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Allowed IPs:</span><span class="metric-value">' + data.wireguard.allowedIps + '</span></div>';
    } else {
      html += '<div class="status disconnected">Status: Disconnected</div>';
      html += '<div class="metric"><span class="metric-label">Local IP:</span><span class="metric-value">' + data.wireguard.localIp + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Endpoint:</span><span class="metric-value">' + data.wireguard.endpoint + ':' + data.wireguard.port + '</span></div>';
      html += '<div class="metric"><span class="metric-label">DNS:</span><span class="metric-value">' + data.wireguard.dns + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Allowed IPs:</span><span class="metric-value">' + data.wireguard.allowedIps + '</span></div>';
    }
  } else {
    html += '<div class="status disconnected">Status: Disabled</div>';
    html += '<div class="metric"><span class="metric-label">Local IP:</span><span class="metric-value">' + data.wireguard.localIp + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Endpoint:</span><span class="metric-value">' + data.wireguard.endpoint + ':' + data.wireguard.port + '</span></div>';
    html += '<div class="metric"><span class="metric-label">DNS:</span><span class="metric-value">' + data.wireguard.dns + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Allowed IPs:</span><span class="metric-value">' + data.wireguard.allowedIps + '</span></div>';
  }
  html += '</div>';
  html += '<div class="card"><h3>MQTT Status</h3>';
  if (data.mqtt.enabled) {
    var mqttClass = data.mqtt.connected ? 'connected' : 'disconnected';
    html += '<div class="status ' + mqttClass + '">Status: ' + (data.mqtt.connected ? 'Connected' : 'Disconnected') + '</div>';
    html += '<div class="metric"><span class="metric-label">Broker:</span><span class="metric-value">' + (data.mqtt.broker || 'Not configured') + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Port:</span><span class="metric-value">' + data.mqtt.port + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Username:</span><span class="metric-value">' + (data.mqtt.username || 'None') + '</span></div>';
    html += '<div class="metric"><span class="metric-label">Status Topic:</span><span class="metric-value">' + (data.mqtt.statusTopic || 'Default') + '</span></div>';
  } else {
    html += '<div class="status disconnected">Status: Disabled</div>';
    html += '<div class="metric"><span class="metric-label">Info:</span><span class="metric-value">Enable in Settings/MQTT</span></div>';
  }
  html += '</div>';
  if (data.sdCard) {
    html += '<div class="card"><h3>SD Card Status</h3>';
    if (data.sdCard.mounted) {
      html += '<div class="status connected">Status: Available</div>';
      html += '<div class="metric"><span class="metric-label">Card Type:</span><span class="metric-value">' + data.sdCard.type + '</span></div>';
      html += '<div class="metric"><span class="metric-label">Card Size:</span><span class="metric-value">' + data.sdCard.cardSizeMB + ' MB</span></div>';
      html += '<div class="metric"><span class="metric-label">Total Space:</span><span class="metric-value">' + data.sdCard.totalMB + ' MB</span></div>';
      html += '<div class="metric"><span class="metric-label">Used Space:</span><span class="metric-value">' + data.sdCard.usedMB + ' MB</span></div>';
      html += '<div class="metric"><span class="metric-label">Free Space:</span><span class="metric-value">' + data.sdCard.freeMB + ' MB</span></div>';
    } else {
      html += '<div class="status disconnected">Status: Not Available</div>';
      html += '<div class="metric"><span class="metric-label">Info:</span><span class="metric-value">No card inserted or mount failed</span></div>';
    }
    html += '</div>';
  }
  html += '</div>';
  document.getElementById('status-content').innerHTML = html;
}
function toggleAutoRefresh() {
  autoRefresh = !autoRefresh;
  document.getElementById('toggleBtn').textContent = autoRefresh ? 'Pause' : 'Resume';
  document.getElementById('refresh-status').textContent = autoRefresh ? 'Auto-refreshing every 5 seconds...' : 'Auto-refresh paused';
}
setInterval(updateStatus, 5000);
window.onload = updateStatus;
