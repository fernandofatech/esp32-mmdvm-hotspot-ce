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
function saveMqttService() {
  var enabled = document.getElementById('mqtt-enabled').checked ? '1' : '0';
  showConfirm('Save MQTT service setting and reboot?', function() {
    fetch('/api/save-mqtt-service', {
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
function resetMqttService() {
  showConfirm('Reset MQTT service to default and reboot?', function() {
    fetch('/api/reset-mqtt-service', {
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
function saveMqttBroker() {
  var broker = document.getElementById('mqtt-broker').value;
  var port = document.getElementById('mqtt-port').value;
  if (!broker || broker.length < 3) {
    showAlert('Broker address must be at least 3 characters');
    return;
  }
  if (port < 1 || port > 65535) {
    showAlert('Port must be 1-65535');
    return;
  }
  showConfirm('Save MQTT broker settings and reboot?<br><br>Broker: ' + broker + '<br>Port: ' + port, function() {
    fetch('/api/save-mqtt-broker', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'broker=' + encodeURIComponent(broker) + '&port=' + port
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
function resetMqttBroker() {
  showConfirm('Reset MQTT broker to default and reboot?', function() {
    fetch('/api/reset-mqtt-broker', {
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
function saveMqttAuth() {
  var user = document.getElementById('mqtt-user').value;
  var pass = document.getElementById('mqtt-pass').value;
  showConfirm('Save MQTT authentication and reboot?', function() {
    fetch('/api/save-mqtt-auth', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'user=' + encodeURIComponent(user) + '&pass=' + encodeURIComponent(pass)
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
function resetMqttAuth() {
  showConfirm('Reset MQTT authentication to default and reboot?', function() {
    fetch('/api/reset-mqtt-auth', {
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
function saveMqttTopics() {
  var status = document.getElementById('mqtt-topic-status').value;
  var logs = document.getElementById('mqtt-topic-logs').value;
  var hw = document.getElementById('mqtt-topic-hw').value;
  var sub = document.getElementById('mqtt-topic-sub').value;
  showConfirm('Save MQTT topics and reboot?', function() {
    fetch('/api/save-mqtt-topics', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'status=' + encodeURIComponent(status) + '&logs=' + encodeURIComponent(logs) + '&hw=' + encodeURIComponent(hw) + '&sub=' + encodeURIComponent(sub)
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
function resetMqttTopics() {
  showConfirm('Reset MQTT topics to default and reboot?', function() {
    fetch('/api/reset-mqtt-topics', {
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
function saveMqttAdvanced() {
  var interval = document.getElementById('mqtt-hw-interval').value;
  var hwLog = document.getElementById('mqtt-hw-log').checked ? '1' : '0';
  if (interval < 5 || interval > 3600) {
    showAlert('Interval must be 5-3600 seconds');
    return;
  }
  showConfirm('Save MQTT advanced settings and reboot?', function() {
    fetch('/api/save-mqtt-advanced', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'interval=' + interval + '&hwlog=' + hwLog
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
function resetMqttAdvanced() {
  showConfirm('Reset MQTT advanced settings to default and reboot?', function() {
    fetch('/api/reset-mqtt-advanced', {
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
fetch('/api/get-mqtt-token').then(r => r.text()).then(t => {
  var el = document.getElementById('mqtt-cmd-token');
  el.value = t;
  el.readOnly = false;
});
function generateMqttToken() {
  var arr = new Uint8Array(16);
  crypto.getRandomValues(arr);
  var token = Array.from(arr).map(b => b.toString(16).padStart(2,'0')).join('');
  var el = document.getElementById('mqtt-cmd-token');
  el.value = token;
  el.readOnly = false;
}
function saveAllMqttSettings() {
  var broker = document.getElementById('mqtt-broker').value;
  var port = document.getElementById('mqtt-port').value;
  var interval = document.getElementById('mqtt-hw-interval').value;
  if (!broker || broker.length < 3) {
    showAlert('Broker address must be at least 3 characters');
    return;
  }
  if (port < 1 || port > 65535) {
    showAlert('Port must be 1-65535');
    return;
  }
  if (interval < 5 || interval > 3600) {
    showAlert('HW Info Interval must be 5-3600 seconds');
    return;
  }
  showConfirm('Save all MQTT settings and reboot?', function() {
    var post = function(url, body) {
      return fetch(url, {
        method:'POST', headers:{
          'Content-Type':'application/x-www-form-urlencoded'
        },
        body:body
      });
    };
    var enabled = document.getElementById('mqtt-enabled').checked ? '1' : '0';
    var user = document.getElementById('mqtt-user').value;
    var pass = document.getElementById('mqtt-pass').value;
    var status = document.getElementById('mqtt-topic-status').value;
    var logs = document.getElementById('mqtt-topic-logs').value;
    var hw = document.getElementById('mqtt-topic-hw').value;
    var sub = document.getElementById('mqtt-topic-sub').value;
    var hwLog = document.getElementById('mqtt-hw-log').checked ? '1' : '0';
    post('/api/save-mqtt-service', 'enabled=' + enabled)    .then(function() {
      return post('/api/save-mqtt-broker', 'broker=' + encodeURIComponent(broker) + '&port=' + port);
    })
    .then(function() {
      return post('/api/save-mqtt-auth', 'user=' + encodeURIComponent(user) + '&pass=' + encodeURIComponent(pass));
    })
    .then(function() {
      return post('/api/save-mqtt-topics', 'status=' + encodeURIComponent(status) + '&logs=' + encodeURIComponent(logs) + '&hw=' + encodeURIComponent(hw) + '&sub=' + encodeURIComponent(sub));
    })
    .then(function() {
      return post('/api/save-mqtt-advanced', 'interval=' + interval + '&hwlog=' + hwLog);
    })
    .then(function() {
      showAlert('All MQTT settings saved.<br><br>The device will now reboot.');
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
function saveMqttToken() {
  var token = document.getElementById('mqtt-cmd-token').value.trim();
  showConfirm('Save command token?', function() {
    fetch('/api/save-mqtt-token', {
      method: 'POST',      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: 'token=' + encodeURIComponent(token)
    }).
    then(r => r.text()).then(msg => {
      showAlert(msg);
    });
  });
}
