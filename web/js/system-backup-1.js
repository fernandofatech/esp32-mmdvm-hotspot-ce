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
window.showFilenamePrompt = function(defaultName, onOk) {
  showModal(function(box, close) {
    box.innerHTML = '<h4>Choose filename for export:</h4>';
    var input = document.createElement('input');
    input.type = 'text';
    input.value = defaultName;
    input.style.width = '90%';
    input.style.margin = '10px 0';
    input.className = 'form-control';
    var btns = document.createElement('div');
    btns.className = 'modal-buttons';
    var ok = document.createElement('button');
    ok.textContent = 'Export';
    ok.className = 'btn btn-success';
    ok.onclick = function() {
      var val = input.value.trim();
      if(val) {
        close();
        onOk(val);
      }
    };
    var cancel = document.createElement('button');
    cancel.textContent = 'Cancel';
    cancel.className = 'btn btn-danger';
    cancel.onclick = close;
    btns.appendChild(ok);
    btns.appendChild(cancel);
    box.appendChild(input);
    box.appendChild(btns);
    input.focus();
    input.select();
  });
};
function showPreferences() {
  fetch('/api/show-prefs').then(function(r) {
    return r.text();
  }).
  then(function(data) {
    showPrefsInline('NVS Preferences', data);
  });
}
function showPreferencesRaw() {
  fetch('/api/show-prefs-raw').then(function(r) {
    return r.text();
  }).
  then(function(data) {
    showPrefsInline('NVS Preferences RAW', data);
  });
}
function showPrefsInline(title, data) {
  var container = document.querySelector('.container');
  container.innerHTML = '<h1>' + title + '</h1>';
  container.innerHTML += '<button class="btn btn-primary" onclick="location.reload()" style="margin-bottom:15px;">Back to Administration</button>';
  var content = document.createElement('div');
  content.className = 'card';
  content.style.fontFamily = 'monospace';
  content.style.fontSize = '13px';
  content.style.overflowX = 'auto';
  content.innerHTML = data;
  container.appendChild(content);
  var backBtn = document.createElement('button');
  backBtn.className = 'btn btn-primary';
  backBtn.textContent = 'Back to Administration';
  backBtn.style.marginTop = '15px';
  backBtn.onclick = function() {
    location.reload();
  };
  container.appendChild(backBtn);
  window.scrollTo(0, 0);
}
function repairPreferences() {
  showConfirm('Repair Preferences\n\nThis will check all preference keys and add any missing ones with defaults from config.h.\n\nYour existing preferences will be preserved!\n\nContinue?', function() {
    fetch('/api/repair-prefs', {
      method: 'POST'
    }).
    then(function(r) {
      return r.text();
    }).
    then(function(msg) {
      showAlert(msg);
      if (msg.indexOf('Repaired') >= 0 || msg.indexOf('added') >= 0) {
        setTimeout(function() {
          location.reload();
        },
        2000);
      }
    });
  });
}
function exportConfig() {
  var mdns = window.mdnsHostname || 'mmdvm';
  var now = new Date();
  var pad = n => n.toString().padStart(2, '0');
  var ts = now.getFullYear() + pad(now.getMonth()+1) + pad(now.getDate()) + '_' + pad(now.getHours()) + pad(now.getMinutes()) + pad(now.getSeconds());
  var defaultName = mdns + '-' + ts + '.txt';
  window.showFilenamePrompt(defaultName, function(fname) {
    fetch('/api/export-config').then(function(r) {
      return r.blob();
    }).
    then(function(blob) {
      var url = window.URL.createObjectURL(blob);
      var a = document.createElement('a');
      a.href = url;
      a.download = fname;
      a.click();
      window.URL.revokeObjectURL(url);
    });
  });
}
function importConfig() {
  var fileInput = document.getElementById('config-file');
  var file = fileInput.files[0];
  if (!file) return;
  showConfirm('Import configuration from: ' + file.name + '?\n\nWARNING: This will overwrite ALL current settings!\n\nThis action CANNOT be undone!\n\nContinue?', function() {
    var reader = new FileReader();
    reader.onload = function(e) {
      fetch('/api/import-config', {
        method: 'POST', headers: {
          'Content-Type': 'text/plain'
        },
        body: e.target.result
      }).
      then(function(r) {
        return r.text();
      }).
      then(function(msg) {
        showConfirm(msg + '\n\nDo you want to reboot now?', function() {
          fetch('/api/reboot', {
            method: 'POST'
          }).
          then(function() {
            document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Configuration imported. Rebooting... Page will reload in 10 seconds.</div>';
            setTimeout(function() {
              location.reload();
            },
            10000);
          });
        },
        function() {
          showAlert('Configuration imported. Please review settings before rebooting.');
        });
      });
    };
    reader.readAsText(file);
  },
  function() {
    fileInput.value = '';
  });
}
document.getElementById('config-file').addEventListener('change', function(e) {
  var file = e.target.files[0];
  if (!file) return;
  if (!file.name.match(/\.(txt|cfg|conf)$/i)) {
    showAlert('Please select a valid configuration file (.txt, .cfg, or .conf)');
    e.target.value = '';
    return;
  }
  importConfig();
});
function prefsReset() {
  showConfirm('Reset All Settings\n\nThis will clear ALL preferences in NVS.\n\nAre you sure you want to proceed?', function() {
    showConfirm('FINAL CONFIRMATION\n\nAll preferences will be erased.\n\nProceed with reset?', function() {
      fetch('/api/prefs-reset', {
        method: 'POST'
      }).
      then(function() {
        showConfirm('Preferences have been cleared.\n\nDo you want to reboot now?', function() {
          fetch('/api/reboot', {
            method: 'POST'
          }).
          then(function() {
            document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
            setTimeout(function() {
              location.reload();
            },
            10000);
          });
        },
        function() {
          showAlert('Preferences have been cleared. Please review settings before rebooting.');
        });
      });
    });
  });
}
function formatKB(kb) {
  if (kb >= 1024*1024) return (kb/1024/1024).toFixed(1) + ' GB';
  if (kb >= 1024) return (kb/1024).toFixed(1) + ' MB';
  return kb + ' KB';
}
function loadSnapshotList(storage) {
  var listId  = storage === 'sd' ? 'sd-snapshot-list'  : 'flash-snapshot-list';
  var infoId  = storage === 'sd' ? 'sd-storage-info'   : 'flash-storage-info';
  if (!document.getElementById(listId)) return;
  /* that storage is not on this page (SD card off) */  fetch('/api/snapshots/list?storage=' + storage).then(r => r.json()).then(data => {
    if (storage === 'sd') {
      var badge = document.getElementById('sd-badge');
      badge.textContent = data.mounted ? 'Mounted' : 'Not mounted';
      badge.style.background = data.mounted ? '#28a745' : '#dc3545';
    }
    var infoEl = document.getElementById(infoId);
    if (data.totalKB > 0) {
      infoEl.textContent = formatKB(data.freeKB) + ' free of ' + formatKB(data.totalKB);
    }
    var el = document.getElementById(listId);
    if (!data.files || data.files.length === 0) {
      el.innerHTML = '<small style="color:#aaa">No snapshots saved yet</small>';
      return;
    }
    data.files.sort(function(a, b) {
      return a.name.localeCompare(b.name);
    });
    var html = '<table style="width:100%;font-size:13px;border-collapse:collapse">';
    data.files.forEach(function(f) {
      html += '<tr style="border-bottom:1px solid #444">';
      html += '<td style="padding:4px 6px">' + f.name + '</td>';
      html += '<td style="padding:4px 6px;color:#aaa;font-size:11px">' + (f.size/1024).toFixed(1) + ' KB</td>';
      html += '<td style="padding:4px 2px;text-align:right">';
      html += '<button class="btn btn-primary" style="padding:2px 8px;font-size:12px;margin-right:4px" onclick="loadSnapshot(\'' + storage + '\',\'' + f.name + '\')">Load</button>';
      html += '<button class="btn btn-secondary" style="padding:2px 8px;font-size:12px;margin-right:4px" onclick="downloadSnapshot(\'' + storage + '\',\'' + f.name + '\')">DL</button>';
      html += '<button class="btn btn-danger" style="padding:2px 8px;font-size:12px" onclick="deleteSnapshot(\'' + storage + '\',\'' + f.name + '\')">Del</button>';
      html += '</td></tr>';
    });
    html += '</table>';
    el.innerHTML = html;
  }).
  catch(function() {
    document.getElementById(listId).innerHTML = '<small style="color:#dc3545">Error loading list</small>';
  });
}
function saveSnapshot(storage) {
  var inputId = storage === 'sd' ? 'sd-save-name' : 'flash-save-name';
  var name = document.getElementById(inputId).value.trim();
  if (!name) {
    showAlert('Please enter a name for the snapshot');
    return;
  }
  fetch('/api/snapshots/save?storage=' + storage + '&name=' + encodeURIComponent(name), {
    method:'POST'
  })
  .then(r => r.text()).then(msg => {
    showAlert(msg);
    loadSnapshotList(storage);
  })
  .catch(() => showAlert('Error saving snapshot'));
}
function downloadSnapshot(storage, name) {
  var a = document.createElement('a');
  a.href = '/api/snapshots/download?storage=' + storage + '&name=' + encodeURIComponent(name);
  a.download = name + '.txt';
  a.click();
}
function downloadAllSnapshots(storage) {
  var callsign = (window.userCallsign || 'config').toUpperCase().replace(/[^A-Z0-9]/gi, '');
  var ssid = window.userDmrSsid || 0;
  var label = storage === 'sd' ? 'sd' : 'flash';
  var defaultName = 'config-' + callsign + '-' + ssid + '-' + label + '.zip';
  window.showFilenamePrompt(defaultName, function(fname) {
    if (!fname.toLowerCase().endsWith('.zip')) fname += '.zip';
    var a = document.createElement('a');
    a.href = '/api/snapshots/download-all?storage=' + storage + '&filename=' + encodeURIComponent(fname);
    a.download = fname;
    a.click();
  });
}
function handleZipUpload(storage, file) {
  if (!file) return;
  var label = storage === 'sd' ? 'SD card' : 'internal flash';
  showConfirm('Upload "' + file.name + '" to ' + label + '?\n\nSnapshots in the ZIP will be added. Existing snapshots with the same name will be overwritten.', function() {
    var fd = new FormData();
    fd.append('file', file);
    fetch('/api/snapshots/upload-zip?storage=' + storage, {
      method: 'POST', body: fd
    })
    .then(function(r) {
      return r.text();
    })
    .then(function(msg) {
      showAlert(msg);
      loadSnapshotList(storage);
    })
    .catch(function() {
      showAlert('Upload failed');
    });
  });
}
var _sdZipInput = document.getElementById('sd-zip-file');
if (_sdZipInput) _sdZipInput.addEventListener('change', function(e) {
  handleZipUpload('sd', e.target.files[0]);
  e.target.value = '';
});
document.getElementById('flash-zip-file').addEventListener('change', function(e) {
  handleZipUpload('flash', e.target.files[0]);
  e.target.value = '';
});
function loadSnapshot(storage, name) {
  showConfirm('Load snapshot "' + name + '" from ' + (storage==='sd'?'SD card':'internal flash') + '?\n\nThis will overwrite ALL current settings and reboot the device.', function() {
    fetch('/api/snapshots/load?storage=' + storage + '&name=' + encodeURIComponent(name), {
      method:'POST'
    })
    .then(r => r.text()).then(function(msg) {
      document.body.innerHTML = '<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:22px">' + msg + '<br>Page reloads in 10s.</div>';
      setTimeout(function() {
        location.reload();
      },
      10000);
    }).
    catch(() => showAlert('Error loading snapshot'));
  });
}
function deleteSnapshot(storage, name) {
  showConfirm('Delete snapshot "' + name + '"?', function() {
    fetch('/api/snapshots/delete?storage=' + storage + '&name=' + encodeURIComponent(name), {
      method:'POST'
    })
    .then(r => r.text()).then(function(msg) {
      showAlert(msg);
      loadSnapshotList(storage);
    })
    .catch(() => showAlert('Error deleting snapshot'));
  });
}
window.onload = function() {
  loadSnapshotList('sd');
  loadSnapshotList('flash');
};
