var currentSlot = 0;
window.onload = function() {
  function loadSlot(slot) {
    fetch('/api/get-wifi-slot?slot=' + slot)
      .then(function(r) { return r.json(); })
      .then(function(data) {
        document.getElementById('labelInput').value = data.label || '';
        document.getElementById('ssidInput').value = data.ssid || '';
        document.getElementById('passwordInput').value = data.password || '';
        document.getElementById('currentSlot').value = slot;
        currentSlot = slot;
      })
      .catch(function() {
        document.getElementById('labelInput').value = '';
        document.getElementById('ssidInput').value = '';
        document.getElementById('passwordInput').value = '';
      });
  }
  document.getElementById('slotSelector').addEventListener('change', function() {
    loadSlot(parseInt(this.value));
  });
  window.loadSlot = loadSlot;
  window.togglePasswordVisibility = function(id, icon) {
    var input = document.getElementById(id);
    if (input.type === 'password') {
      input.type = 'text';
      icon.innerHTML = "<svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg>";
    } else {
      input.type = 'password';
      icon.innerHTML = "<svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg>";
    }
  };
  window.escHtml = function(t) {
    return String(t).replace(/[&<>"']/g, function(c) { return '&#' + c.charCodeAt(0) + ';'; });
  };
  window.pickScanned = function(i) {
    var n = (window._scanned || [])[i];
    if (n) promptAddNetwork(n.ssid, n.rssi, n.encryption);
  };
  window.renderNetworks = function(data) {
    var h = '';
    if (data.networks.length === 0) {
      h = '<div class="network-item">No networks found</div>';
    } else {
      data.networks.forEach(function(network, idx) {
        var sq = '';
        if (network.rssi >= -50) sq = 'Excellent';
        else if (network.rssi >= -60) sq = 'Good';
        else if (network.rssi >= -70) sq = 'Fair';
        else sq = 'Weak';
        /* the SSID comes from the air: shown as text, never as HTML, and the click finds it by index */
        h += '<div style="cursor:pointer;margin-bottom:8px;padding:8px;border:1px solid var(--border-color);border-radius:6px;" onclick="pickScanned(' + idx + ')">'
          + '<div><strong>' + escHtml(network.ssid) + '</strong></div>'
          + '<div style="font-size:0.85em;color:var(--text-muted);margin-top:4px;">' + network.rssi + ' dBm (' + sq + ') &bull; ' + escHtml(network.encryption) + '</div>'
        + '</div>';
      });
      window._scanned = data.networks;
    }
    return h;
  };
  window.showModal = function(contentFn) {
    var overlay = document.createElement('div');
    overlay.className = 'modal-overlay';
    var box = document.createElement('div');
    box.className = 'modal-box';
    contentFn(box, function() { document.body.removeChild(overlay); });
    overlay.appendChild(box);
    overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); });
    document.body.appendChild(overlay);
    return overlay;
  };
  window.showAlert = function(msg) {
    showModal(function(box, close) {
      box.innerHTML = '<h4>' + msg + '</h4>';
      var btns = document.createElement('div');
      btns.className = 'modal-buttons';
      var ok = document.createElement('button');
      ok.textContent = 'OK';
      ok.className = 'btn btn-primary';
      ok.onclick = close;
      btns.appendChild(ok);
      box.appendChild(btns);
    });
  };
  window.showConfirm = function(msg, onYes) {
    showModal(function(box, close) {
      box.innerHTML = '<h4>' + msg + '</h4>';
      var btns = document.createElement('div');
      btns.className = 'modal-buttons';
      var yes = document.createElement('button');
      yes.textContent = 'Yes';
      yes.className = 'btn btn-success';
      yes.onclick = function() { close(); onYes(); };
      var no = document.createElement('button');
      no.textContent = 'Cancel';
      no.className = 'btn btn-danger';
      no.onclick = close;
      btns.appendChild(yes);
      btns.appendChild(no);
      box.appendChild(btns);
    });
  };
  window.promptAddNetwork = function(ssid, rssi, encryption) {
    function showSlotPopup(ssid, password) {
      showModal(function(box, close) {
        box.innerHTML = '<h4>Add network <b>' + escHtml(ssid) + '</b></h4>';
        var lbl = document.createElement('div');
        lbl.textContent = 'Select slot:';
        lbl.style.marginBottom = '8px';
        box.appendChild(lbl);
        var sel = document.createElement('select');
        for (var i = 0; i < 6; i++) {
          var label = document.getElementById('slotSelector').options[i].text;
          sel.options.add(new Option(label, i));
        }
        box.appendChild(sel);
        var btns = document.createElement('div');
        btns.className = 'modal-buttons';
        var okBtn = document.createElement('button');
        okBtn.textContent = 'Save';
        okBtn.className = 'btn btn-success';
        okBtn.onclick = function() { close(); saveScannedNetworkToSlot(ssid, password, sel.value); };
        var cancelBtn = document.createElement('button');
        cancelBtn.textContent = 'Cancel';
        cancelBtn.className = 'btn btn-danger';
        cancelBtn.onclick = close;
        btns.appendChild(okBtn);
        btns.appendChild(cancelBtn);
        box.appendChild(btns);
      });
    }
    if (encryption === 'Open') { showSlotPopup(ssid, ''); return; }
    showModal(function(box, close) {
      box.innerHTML = '<h4>Password for <b>' + escHtml(ssid) + '</b></h4>';
      var pwInput = document.createElement('input');
      pwInput.type = 'password';
      pwInput.placeholder = 'WiFi password';
      box.appendChild(pwInput);
      var btns = document.createElement('div');
      btns.className = 'modal-buttons';
      var okBtn = document.createElement('button');
      okBtn.textContent = 'Next';
      okBtn.className = 'btn btn-success';
      okBtn.onclick = function() { var pw = pwInput.value; close(); showSlotPopup(ssid, pw); };
      var cancelBtn = document.createElement('button');
      cancelBtn.textContent = 'Cancel';
      cancelBtn.className = 'btn btn-danger';
      cancelBtn.onclick = close;
      btns.appendChild(okBtn);
      btns.appendChild(cancelBtn);
      box.appendChild(btns);
      setTimeout(function() { pwInput.focus(); }, 100);
    });
  };
  window.saveScannedNetworkToSlot = function(ssid, password, slot) {
    var label = ssid;
    fetch('/api/save-wifi-slot', {
      method: 'POST',
      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
      body: 'slot=' + slot + '&label=' + encodeURIComponent(label) + '&ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(password)
    }).then(function(r) { return r.text(); }).then(function(msg) {
      showAlert(msg);
      loadSlot(slot);
      var sel = document.getElementById('slotSelector');
      sel.options[slot].text = 'Slot ' + (parseInt(slot) + 1) + ': ' + label + ' (' + ssid + ')';
    }).catch(function(err) { showAlert('Error: ' + err); });
  };
  window.scanNetworks = function() { document.getElementById('scan-results').style.display = 'block'; document.getElementById('networks').innerHTML = 'Scanning...'; fetch('/api/wifiscan').then(r => r.json()).then(data => { document.getElementById('networks').innerHTML = renderNetworks(data); }).catch(e => { document.getElementById('networks').innerHTML = '<div class="network-item">Scan failed</div>'; }); };
  window.selectNetwork = function(ssid) { document.getElementById('ssidInput').value = ssid; document.getElementById('passwordInput').focus(); };
  window.saveWifiSlot = function() {
    var slot = document.getElementById('currentSlot').value;
    var label = document.getElementById('labelInput').value;
    var ssid = document.getElementById('ssidInput').value;
    var password = document.getElementById('passwordInput').value;
    fetch('/api/save-wifi-slot', {
      method: 'POST',
      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
      body: 'slot=' + slot + '&label=' + encodeURIComponent(label) + '&ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(password)
    }).then(function(r) { return r.text(); }).then(function(msg) {
      showAlert(msg);
      /* the slot list shows the new name at once (no extra request) */
      var sel = document.getElementById('slotSelector');
      var o = sel && sel.options[parseInt(slot, 10)];
      if (o) o.text = 'Slot ' + (parseInt(slot, 10) + 1) + ': ' + (label ? label : '-') + (ssid ? ' (' + ssid + ')' : '');
    }).catch(function(err) { showAlert('Error: ' + err); });
  };
  window.resetSlot = function() {
    showConfirm('Reset this slot to its default values from config?', function() {
      fetch('/api/reset-wifi-slot', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'slot=' + currentSlot
      }).then(function(r) { return r.json(); }).then(function(data) {
        document.getElementById('labelInput').value = data.label || '';
        document.getElementById('ssidInput').value = data.ssid || '';
        document.getElementById('passwordInput').value = data.password || '';
        var sel = document.getElementById('slotSelector');
        var optText = 'Slot ' + (currentSlot + 1) + ': ' + (data.label || '');
        if (data.ssid) optText += ' (' + data.ssid + ')';
        sel.options[currentSlot].text = optText;
        showAlert('Slot reset to default');
      }).catch(function(err) { showAlert('Error: ' + err); });
    });
  };
  window.saveWifiApSettings = function() {
    var ssid = document.getElementById('wifi-ap-ssid').value;
    var password = document.getElementById('wifi-ap-password').value;
    var channel = document.getElementById('wifi-ap-channel').value;
    var retries = document.getElementById('wifi-max-retries').value;
    if (!ssid || ssid.length < 3) { showAlert('WiFi AP SSID must be at least 3 characters'); return; }
    if (!password || password.length < 8) { showAlert('WiFi AP password must be at least 8 characters'); return; }
    if (channel < 1 || channel > 13) { showAlert('WiFi AP channel must be 1-13'); return; }
    if (retries < 1 || retries > 20) { showAlert('Max retries must be 1-20'); return; }
    showConfirm('Save WiFi AP settings and reboot?', function() {
      fetch('/api/save-wifi-ap-settings', {
        method: 'POST',
        headers: {'Content-Type': 'application/x-www-form-urlencoded'},
        body: 'ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(password) + '&channel=' + channel + '&retries=' + retries
      }).then(r => r.text()).then(msg => {
        showAlert(msg + '<br><br>The device will now reboot.');
        fetch('/api/reboot', {method: 'POST'});
        document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
        setTimeout(function() { location.reload(); }, 10000);
      });
    });
  };
  window.resetWifiApSettings = function() {
    showConfirm('Reset WiFi AP settings to default and reboot?', function() {
      fetch('/api/reset-wifi-ap-settings', {method: 'POST'}).then(r => r.text()).then(msg => {
        showAlert(msg + '<br><br>The device will now reboot.');
        fetch('/api/reboot', {method: 'POST'});
        document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
        setTimeout(function() { location.reload(); }, 10000);
      });
    });
  };
  window.saveAllWifiSettings = function() {
    var ssid = document.getElementById('wifi-ap-ssid').value;
    var password = document.getElementById('wifi-ap-password').value;
    var channel = document.getElementById('wifi-ap-channel').value;
    var retries = document.getElementById('wifi-max-retries').value;
    if (!ssid || ssid.length < 3) { showAlert('WiFi AP SSID must be at least 3 characters'); return; }
    if (!password || password.length < 8) { showAlert('WiFi AP password must be at least 8 characters'); return; }
    if (channel < 1 || channel > 13) { showAlert('WiFi AP channel must be 1-13'); return; }
    if (retries < 1 || retries > 20) { showAlert('Max retries must be 1-20'); return; }
    showConfirm('Save current WiFi slot and AP settings, then reboot?', function() {
      var slot = document.getElementById('currentSlot').value;
      var label = document.getElementById('labelInput').value;
      var slotSsid = document.getElementById('ssidInput').value;
      var slotPass = document.getElementById('passwordInput').value;
      var post = function(url, body) { return fetch(url, {method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body:body}).then(function(r) { if (r.ok) return r; return r.text().then(function(t) { throw t || ('HTTP ' + r.status); }); }); };
      post('/api/save-wifi-slot', 'slot=' + slot + '&label=' + encodeURIComponent(label) + '&ssid=' + encodeURIComponent(slotSsid) + '&password=' + encodeURIComponent(slotPass))
      .then(function() { return post('/api/save-wifi-ap-settings', 'ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(password) + '&channel=' + channel + '&retries=' + retries); })
      .then(function() {
        showAlert('All WiFi settings saved.<br><br>The device will now reboot.');
        fetch('/api/reboot', {method: 'POST'});
        document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
        setTimeout(function() { location.reload(); }, 10000);
      }).catch(function(err) { showAlert('Error saving settings: ' + err); });
    });
  };
};
