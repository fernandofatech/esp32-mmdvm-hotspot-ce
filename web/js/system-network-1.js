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
function togglePasswordVisibility(id, icon) {
  var input = document.getElementById(id);
  if (input.type === 'password') {
    input.type = 'text';
    icon.innerHTML = "<svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg>";
  } else {
    input.type = 'password';
    icon.innerHTML = "<svg width=18 height=18 viewBox='0 0 24 24' fill='none' stroke='currentColor' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'><path d='M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z'/><circle cx='12' cy='12' r='3'/></svg>";
  }
}
function saveNetworkSettings() {
  var mdnsEn = document.getElementById('mdns-enabled').checked ? '1' : '0';
  var hostname = document.getElementById('hostname').value;
  var dnsFallback = document.getElementById('dns-fallback-enabled').checked ? '1' : '0';
  var dnsFallbackIp = document.getElementById('dns-fallback-ip').value;
  if (!hostname || hostname.length < 3) {
    showAlert('Hostname must be at least 3 characters');
    return;
  }
  showConfirm('Save network settings and reboot?', function() {
    fetch('/api/save-network-settings', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'mdns=' + mdnsEn + '&hostname=' + encodeURIComponent(hostname) + '&dnsfallback=' + dnsFallback + '&dnsfallbackip=' + encodeURIComponent(dnsFallbackIp)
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
function resetNetworkSettings() {
  showConfirm('Reset network settings to default and reboot?', function() {
    fetch('/api/reset-network-settings', {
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
function saveEthSettings() {
  var ethEn = document.getElementById('eth-enabled').checked ? '1' : '0';
  var ethDbg = document.getElementById('eth-debug').checked ? '1' : '0';
  var ethMiso = document.getElementById('eth-miso').value;
  var ethMosi = document.getElementById('eth-mosi').value;
  var ethSclk = document.getElementById('eth-sclk').value;
  var ethCs = document.getElementById('eth-cs').value;
  var ethInt = document.getElementById('eth-int').value;
  var ethRst = document.getElementById('eth-rst').value;
  var ethAddr = document.getElementById('eth-addr').value;
  var ethConnTimeout = document.getElementById('eth-conn-timeout').value;
  showConfirm('Save Ethernet settings and reboot?', function() {
    fetch('/api/save-eth-settings', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'ethenabled=' + ethEn + '&ethdebug=' + ethDbg + '&ethmiso=' + ethMiso + '&ethmosi=' + ethMosi + '&ethsclk=' + ethSclk + '&ethcs=' + ethCs + '&ethint=' + ethInt + '&ethrst=' + ethRst + '&ethaddr=' + ethAddr + '&ethconntimeout=' + ethConnTimeout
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
function resetEthSettings() {
  showConfirm('Reset Ethernet settings to default and reboot?', function() {
    fetch('/api/reset-eth-settings', {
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
function tzChanged() {
  document.getElementById('ntp-custom').style.display = document.getElementById('ntp-tz').value ? 'none' : 'block';
}
function saveTimeSettings() {
  var ntpEn = document.getElementById('ntp-enabled').checked ? '1' : '0';
  var server = document.getElementById('ntp-server').value;
  var gmt = document.getElementById('ntp-gmt').value;
  var dst = document.getElementById('ntp-dst').value;
  var sync = document.getElementById('ntp-sync').value;
  if (!server || server.length < 3) {
    showAlert('NTP server must be at least 3 characters');
    return;
  }
  if (sync < 60000 || sync > 86400000) {
    showAlert('Sync interval must be 60000-86400000 ms');
    return;
  }
  showConfirm('Save time settings and reboot?', function() {
    fetch('/api/save-time-settings', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'ntpenabled=' + ntpEn + '&server=' + encodeURIComponent(server) + '&gmt=' + gmt + '&dst=' + dst + '&sync=' + sync + '&tz=' + encodeURIComponent(document.getElementById('ntp-tz').value)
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
function resetTimeSettings() {
  showConfirm('Reset time settings to default and reboot?', function() {
    fetch('/api/reset-time-settings', {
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
function saveSecuritySettings() {
  var webAuthEn = document.getElementById('web-auth-enabled').checked ? '1' : '0';
  var webPort = document.getElementById('web-port').value;
  var username = document.getElementById('web-username').value;
  var password = document.getElementById('web-password').value;
  if (webPort < 1 || webPort > 65535) {
    showAlert('Web port must be 1-65535');
    return;
  }
  if (!username || username.length < 1) {
    showAlert('Username cannot be empty');
    return;
  }
  if (!password || password.length < 1) {
    showAlert('Password cannot be empty');
    return;
  }
  showConfirm('Save security settings and reboot?', function() {
    fetch('/api/save-security-settings', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'webenabled=' + webAuthEn + '&port=' + webPort + '&username=' + encodeURIComponent(username) + '&password=' + encodeURIComponent(password)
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
function resetSecuritySettings() {
  showConfirm('Reset security settings to default and reboot?', function() {
    fetch('/api/reset-security-settings', {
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
function saveAllNetworkSettings() {
  var hostname = document.getElementById('hostname').value;
  var server = document.getElementById('ntp-server').value;
  var sync = document.getElementById('ntp-sync').value;
  var webPort = document.getElementById('web-port').value;
  var username = document.getElementById('web-username').value;
  var password = document.getElementById('web-password').value;
  if (!hostname || hostname.length < 3) {
    showAlert('Hostname must be at least 3 characters');
    return;
  }
  if (!server || server.length < 3) {
    showAlert('NTP server must be at least 3 characters');
    return;
  }
  if (sync < 60000 || sync > 86400000) {
    showAlert('Sync interval must be 60000-86400000 ms');
    return;
  }
  if (webPort < 1 || webPort > 65535) {
    showAlert('Web port must be 1-65535');
    return;
  }
  if (!username || username.length < 1) {
    showAlert('Username cannot be empty');
    return;
  }
  if (!password || password.length < 1) {
    showAlert('Password cannot be empty');
    return;
  }
  showConfirm('Save all network settings and reboot?', function() {
    var post = function(url, body) {
      return fetch(url, {
        method:'POST', headers:{
          'Content-Type':'application/x-www-form-urlencoded'
        },
        body:body
      });
    };
    var mdnsEn = document.getElementById('mdns-enabled').checked ? '1' : '0';
    var dnsFb = document.getElementById('dns-fallback-enabled').checked ? '1' : '0';
    var dnsFbIp = document.getElementById('dns-fallback-ip').value;
    var ethEn = document.getElementById('eth-enabled').checked ? '1' : '0';
    var ethDbg = document.getElementById('eth-debug').checked ? '1' : '0';
    var eMiso = document.getElementById('eth-miso').value;
    var eMosi = document.getElementById('eth-mosi').value;
    var eSclk = document.getElementById('eth-sclk').value;
    var eCs = document.getElementById('eth-cs').value;
    var eInt = document.getElementById('eth-int').value;
    var eRst = document.getElementById('eth-rst').value;
    var eAddr = document.getElementById('eth-addr').value;
    var eCto = document.getElementById('eth-conn-timeout').value;
    var ntpEn = document.getElementById('ntp-enabled').checked ? '1' : '0';
    var gmt = document.getElementById('ntp-gmt').value;
    var dst = document.getElementById('ntp-dst').value;
    var webAuthEn = document.getElementById('web-auth-enabled').checked ? '1' : '0';
    post('/api/save-network-settings', 'mdns=' + mdnsEn + '&hostname=' + encodeURIComponent(hostname) + '&dnsfallback=' + dnsFb + '&dnsfallbackip=' + encodeURIComponent(dnsFbIp))    .then(function() {
      return post('/api/save-eth-settings', 'ethenabled=' + ethEn + '&ethdebug=' + ethDbg + '&ethmiso=' + eMiso + '&ethmosi=' + eMosi + '&ethsclk=' + eSclk + '&ethcs=' + eCs + '&ethint=' + eInt + '&ethrst=' + eRst + '&ethaddr=' + eAddr + '&ethconntimeout=' + eCto);
    })
    .then(function() {
      return post('/api/save-time-settings', 'ntpenabled=' + ntpEn + '&server=' + encodeURIComponent(server) + '&gmt=' + gmt + '&dst=' + dst + '&sync=' + sync + '&tz=' + encodeURIComponent(document.getElementById('ntp-tz').value));
    })
    .then(function() {
      return post('/api/save-security-settings', 'webenabled=' + webAuthEn + '&port=' + webPort + '&username=' + encodeURIComponent(username) + '&password=' + encodeURIComponent(password));
    })
    .then(function() {
      showAlert('All network settings saved.<br><br>The device will now reboot.');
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
