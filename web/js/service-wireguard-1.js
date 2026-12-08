window.showModal = function(contentFn) {
  var overlay = document.createElement('div');
  overlay.className = 'modal-overlay';
  var box = document.createElement('div');
  box.className = 'modal-box';
  contentFn(box, function() {
    document.body.removeChild(overlay);
  });
  overlay.appendChild(box);
  overlay.addEventListener('click', function(e) {
    if (e.target === overlay) document.body.removeChild(overlay);
  });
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
    yes.onclick = function() {
      close();
      onYes();
    };
    var no = document.createElement('button');
    no.textContent = 'Cancel';
    no.className = 'btn btn-danger';
    no.onclick = close;
    btns.appendChild(yes);
    btns.appendChild(no);
    box.appendChild(btns);
  });
};
function saveWgService() {
  var enabled = document.getElementById('wg-enabled').checked ? '1' : '0';
  showConfirm('Save WireGuard service setting and reboot?', function() {
    fetch('/api/save-wg-service', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'enabled=' + enabled
    }).
    then(r => r.text()).then(msg => {
      showAlert(msg + '<br><br>The device will now reboot.');
      fetch('/api/reboot', {
        method: 'POST'
      });
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    });
  });
}
function resetWgService() {
  showConfirm('Reset WireGuard service to default and reboot?', function() {
    fetch('/api/reset-wg-service', {
      method: 'POST'
    }).
    then(r => r.text()).then(msg => {
      showAlert(msg + '<br><br>The device will now reboot.');
      fetch('/api/reboot', {
        method: 'POST'
      });
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    });
  });
}
function saveWgConfig() {
  var localIp = document.getElementById('wg-local-ip').value;
  var privateKey = document.getElementById('wg-private-key').value;
  var publicKey = document.getElementById('wg-public-key').value;
  var endpoint = document.getElementById('wg-endpoint').value;
  var port = document.getElementById('wg-endpoint-port').value;
  if (!localIp) {
    showAlert('Local IP is required');
    return;
  }
  if (!privateKey) {
    showAlert('Private key is required');
    return;
  }
  if (!publicKey) {
    showAlert('Peer public key is required');
    return;
  }
  if (!endpoint) {
    showAlert('Endpoint address is required');
    return;
  }
  if (port < 1 || port > 65535) {
    showAlert('Port must be 1-65535');
    return;
  }
  showConfirm('Save WireGuard configuration and reboot?<br><br>Endpoint: ' + endpoint + ':' + port, function() {
    fetch('/api/save-wg-config', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'local_ip=' + encodeURIComponent(localIp) + '&private_key=' + encodeURIComponent(privateKey) + '&public_key=' + encodeURIComponent(publicKey) + '&endpoint=' + encodeURIComponent(endpoint) + '&port=' + port + '&dns=' + encodeURIComponent(document.getElementById('wg-dns').value) + '&allowed_ips=' + encodeURIComponent(document.getElementById('wg-allowed-ips').value)
    }).
    then(r => r.text()).then(msg => {
      showAlert(msg + '<br><br>The device will now reboot.');
      fetch('/api/reboot', {
        method: 'POST'
      });
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    });
  });
}
function resetWgConfig() {
  showConfirm('Reset WireGuard configuration to defaults and reboot?', function() {
    fetch('/api/reset-wg-config', {
      method: 'POST'
    }).
    then(r => r.text()).then(msg => {
      showAlert(msg + '<br><br>The device will now reboot.');
      fetch('/api/reboot', {
        method: 'POST'
      });
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    });
  });
}
function saveAllWgSettings() {
  var localIp = document.getElementById('wg-local-ip').value;
  var privateKey = document.getElementById('wg-private-key').value;
  var publicKey = document.getElementById('wg-public-key').value;
  var endpoint = document.getElementById('wg-endpoint').value;
  var port = document.getElementById('wg-endpoint-port').value;
  if (!localIp) {
    showAlert('Local IP is required');
    return;
  }
  if (!privateKey) {
    showAlert('Private key is required');
    return;
  }
  if (!publicKey) {
    showAlert('Peer public key is required');
    return;
  }
  if (!endpoint) {
    showAlert('Endpoint address is required');
    return;
  }
  if (port < 1 || port > 65535) {
    showAlert('Port must be 1-65535');
    return;
  }
  showConfirm('Save all WireGuard settings and reboot?', function() {
    var enabled = document.getElementById('wg-enabled').checked ? '1' : '0';
    var dns = document.getElementById('wg-dns').value;
    var allowedIps = document.getElementById('wg-allowed-ips').value;
    fetch('/api/save-wg-service', {
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'enabled='+enabled
    })
    .then(function() {
      return fetch('/api/save-wg-config', {
        method:'POST',headers:{
          'Content-Type':'application/x-www-form-urlencoded'
        },
        body:'local_ip='+encodeURIComponent(localIp)+'&private_key='+encodeURIComponent(privateKey)+'&public_key='+encodeURIComponent(publicKey)+'&endpoint='+encodeURIComponent(endpoint)+'&port='+port+'&dns='+encodeURIComponent(dns)+'&allowed_ips='+encodeURIComponent(allowedIps)
      });
    })
    .then(function() {
      showAlert('All WireGuard settings saved.<br><br>The device will now reboot.');
      fetch('/api/reboot', {
        method: 'POST'
      });
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    }).
    catch(function(err) {
      showAlert('Error saving settings: ' + err);
    });
  });
}
