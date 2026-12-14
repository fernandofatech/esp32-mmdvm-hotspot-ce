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
window.onload = function() {
  checkSDCardStatus();
  sdBrsNavigate('/');
};
function checkSDCardStatus() {
  fetch('/api/sdcard/status').then(r=>r.json()).then(data=>{
    const statusEl = document.getElementById('card-status');
    if(data.available) {
      statusEl.textContent = 'Available';
      statusEl.style.color = '#4CAF50';
      if(data.type) document.getElementById('card-type').textContent = data.type;
      if(data.sizeGB) document.getElementById('card-size').textContent = data.sizeGB.toFixed(2) + ' MB';
      if(data.totalGB) document.getElementById('card-total').textContent = data.totalGB.toFixed(2) + ' MB';
      if(data.usedGB) document.getElementById('card-used').textContent = data.usedGB.toFixed(2) + ' MB';
      if(data.freeGB) document.getElementById('card-free').textContent = data.freeGB.toFixed(2) + ' MB';
      refreshFileList();
      loadOwnerInfo();
    } else {
      statusEl.textContent = 'Not Available';
      statusEl.style.color = '#dc3545';
    }
  }).
  catch(e=>{
    const statusEl = document.getElementById('card-status');
    statusEl.textContent = 'Error checking status';
    statusEl.style.color = '#dc3545';
  });
}
function refreshFileList() {
  sdBrsRefresh();
}
function loadOwnerInfo() {
  fetch('/api/sdcard/owner').then(r=>r.text()).then(data=>{
    document.getElementById('owner-info').textContent = data;
  }).
  catch(e=>{
    document.getElementById('owner-info').textContent = 'Could not read owner.txt';
  });
}
function writeOwner() {
  var btn = document.getElementById('save-owner-btn');
  btn.disabled = true;
  fetch('/api/sdcard/writeowner', {
    method: 'POST'
  }).
  then(r=>r.json()).then(data=>{
    if (data && data.success) {
      showAlert('owner.txt written');
    } else {
      showAlert('Error: ' + (data ? data.message : 'Unknown'));
    }
    loadOwnerInfo();
    refreshFileList();
    btn.disabled = false;
  }).
  catch(e=>{
    showAlert('Error writing owner.txt: ' + e.message);
    btn.disabled = false;
  });
}
// Format the SD card: typed confirmation, then follow the SD card task until it is done (from upstream, PD2EMC)
function sdFormat() {
  var t = prompt('Format the SD card as FAT32?\n\nEVERYTHING on the card will be erased (database, logos, files).\n\nType FORMAT to continue:');
  if (t === null) return;
  if (t.trim().toUpperCase() !== 'FORMAT') { showAlert('Not formatted: type FORMAT to confirm'); return; }
  var btn = document.getElementById('sd-format-btn'), st = document.getElementById('sd-format-status');
  btn.disabled = true; st.style.color = ''; st.textContent = 'Starting...';
  var fd = new FormData(); fd.append('confirm', 'FORMAT');
  fetch('/api/sdcard/format', { method: 'POST', body: fd }).then(r=>r.json()).then(d=>{
    if (!d.success) { st.textContent = d.message; st.style.color = '#dc3545'; btn.disabled = false; return; }
    var started = Date.now();
    (function poll() {
      fetch('/api/sdcard/format/status').then(r=>r.json()).then(s=>{
        if (s.state === 'running') {
          st.textContent = s.message + ' ' + Math.round((Date.now() - started) / 1000) + ' s (a large card can take a minute)';
          setTimeout(poll, 1500); return;
        }
        st.textContent = s.message; st.style.color = s.state === 'done' ? '#4CAF50' : '#dc3545';
        btn.disabled = false;
        if (s.state === 'done') { showAlert(s.message); checkSDCardStatus(); sdBrsNavigate('/'); }
      }).catch(()=>setTimeout(poll, 2000));   // the hotspot may be slow to answer while writing
    })();
  }).catch(e=>{ st.textContent = 'Error: ' + e.message; st.style.color = '#dc3545'; btn.disabled = false; });
}
function sdBrsFormatSize(b) {
  if (b >= 1048576) return (b/1048576).toFixed(1) + ' MB';
  if (b >= 1024) return (b/1024).toFixed(1) + ' KB';
  return b + ' B';
}
function sdBrsParentPath(p) {
  if (p === '/') return '/';
  var t = p.endsWith('/') ? p.slice(0,-1) : p;
  var i = t.lastIndexOf('/');
  return i <= 0 ? '/' : t.substring(0, i);
}
var sdBrsCurrentPath = '/';
function sdBrsRefresh() {
  sdBrsNavigate(sdBrsCurrentPath);
}
function sdBrsGoUp() {
  sdBrsNavigate(sdBrsParentPath(sdBrsCurrentPath));
}
function sdBrsNavThis(el) {
  sdBrsNavigate(el.dataset.path);
}
function sdBrsDelThis(el) {
  sdBrsDeleteFile(el.dataset.path);
}
function sdBrsNavigate(path) {
  sdBrsCurrentPath = path;
  document.getElementById('sd-browser-path').textContent = path;
  document.getElementById('sd-browser-up-btn').disabled = (path === '/');
  var tbody = document.getElementById('sd-browser-body');
  tbody.innerHTML = '<tr><td colspan="3" style="color:#aaa;padding:8px;text-align:center">Loading...</td></tr>';
  fetch('/api/sdcard/ls?path=' + encodeURIComponent(path))    .then(function(r) {
    return r.json();
  })
  .then(function(data) {
    if (data.mounted === false) {
      tbody.innerHTML = '<tr><td colspan="3" style="color:#dc3545;padding:8px;text-align:center">SD card not mounted</td></tr>';
      return;
    }
    var entries = data.entries || [];
    entries.sort(function(a,b) {
      if(a.isDir!==b.isDir) return a.isDir?-1:1;
      return a.name.localeCompare(b.name);
    });
    var rows = '';
    entries.forEach(function(e) {
      rows += '<tr style="border-bottom:1px solid #333">';
      if (e.isDir) {
        rows += '<td style="padding:4px 6px;cursor:pointer;color:#5b9bd5" data-path="' + e.path + '" onclick="sdBrsNavThis(this)">&#128193; ' + e.name + '/</td>';
        rows += '<td style="padding:4px 6px;color:#aaa;font-size:11px">dir</td>';
        rows += '<td style="padding:4px 2px;text-align:right"><button class="btn btn-danger" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px" onclick="sdBrsDelThis(this)">Del</button></td>';
      } else {
        rows += '<td style="padding:4px 6px">&#128196; ' + e.name + '</td>';
        rows += '<td style="padding:4px 6px;color:#aaa;font-size:11px">' + sdBrsFormatSize(e.size) + '</td>';
        var isBootLogoSd = /^bootlogo.*\.bin$/i.test(e.name);
        rows += '<td style="padding:4px 2px;text-align:right;white-space:nowrap">';
        if (isBootLogoSd) rows += '<button class="btn btn-success" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px;margin-right:4px" onclick="sdBrsSetBoot(this)">&#x1F5A5; Boot</button>';
        rows += '<a href="/api/sdcard/browse/download?path=' + encodeURIComponent(e.path) + '" download="' + e.name + '" class="btn btn-secondary" style="padding:2px 8px;font-size:12px;text-decoration:none;display:inline-block;margin-right:4px">DL</a>';
        rows += '<button class="btn btn-danger" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px" onclick="sdBrsDelThis(this)">Del</button>';
        rows += '</td>';
      }
      rows += '</tr>';
    });
    if (!rows) rows = '<tr><td colspan="3" style="color:#aaa;padding:8px;text-align:center">Empty directory</td></tr>';
    tbody.innerHTML = rows;
  })
  .catch(function() {
    tbody.innerHTML = '<tr><td colspan="3" style="color:#dc3545;padding:8px">Error loading directory</td></tr>';
  });
}
function sdBrsDeleteFile(path) {
  showConfirm('Delete: ' + path + '?', function() {
    fetch('/api/sdcard/browse/delete?path=' + encodeURIComponent(path), {
      method:'POST'
    })
    .then(function(r) {
      return r.text();
    })
    .then(function(msg) {
      showAlert(msg);
      sdBrsRefresh();
    })
    .catch(function() {
      showAlert('Error deleting file');
    });
  });
}
function doSetBootlogo(apiUrl, label) {
  showConfirm('Set "' + label + '" as boot logo?\nThis overwrites /bootlogo.bin on flash.', function() {
    fetch(apiUrl, {
      method:'POST'
    })
    .then(function(r) {
      return r.text();
    })
    .then(function(msg) {
      showConfirm(msg + '\n\nReboot now to apply the new boot logo?', function() {
        fetch('/api/reboot', {
          method:'POST'
        });
      });
    })
    .catch(function() {
      showAlert('Error setting boot logo');
    });
  });
}
function sdBrsSetBoot(el) {
  doSetBootlogo('/api/sdcard/set-bootlogo?path=' + encodeURIComponent(el.dataset.path), el.dataset.path);
}
function sdBrsMkdirShow() {
  var row = document.getElementById('sd-mkdir-row');
  if (row.style.display === 'none' || row.style.display === '') {
    document.getElementById('sd-upload-row').style.display = 'none';
    document.getElementById('sd-upload-status').style.display = 'none';
    row.style.display = 'flex';
    document.getElementById('sd-mkdir-input').value = '';
    document.getElementById('sd-mkdir-input').focus();
  } else {
    row.style.display = 'none';
  }
}
function sdBrsUploadShow() {
  var row = document.getElementById('sd-upload-row');
  if (row.style.display === 'none' || !row.style.display) {
    document.getElementById('sd-mkdir-row').style.display = 'none';
    row.style.display = 'flex';
    document.getElementById('sd-upload-file').value = '';
    document.getElementById('sd-upload-status').style.display = 'none';
  } else {
    row.style.display = 'none';
  }
}
function sdBrsUploadHide() {
  document.getElementById('sd-upload-row').style.display = 'none';
  document.getElementById('sd-upload-status').style.display = 'none';
}
function sdBrsUpload() {
  var fi = document.getElementById('sd-upload-file');
  if (!fi.files.length) {
    showAlert('Please select a file');
    return;
  }
  var file = fi.files[0];
  var fd = new FormData();
  fd.append('file', file, file.name);
  var st = document.getElementById('sd-upload-status');
  st.style.display = 'block';
  st.style.color = '#aaa';
  st.textContent = 'Uploading...';
  var xhr = new XMLHttpRequest();
  xhr.upload.onprogress = function(e) {
    if (e.lengthComputable) st.textContent = 'Uploading ' + Math.round(e.loaded*100/e.total) + '%';
  };
  xhr.onload = function() {
    var ok = xhr.status === 200;
    st.style.color = ok ? '#2e7d32' : '#c62828';
    st.textContent = xhr.responseText;
    if (ok) {
      fi.value = '';
      document.getElementById('sd-upload-row').style.display = 'none';
      sdBrsRefresh();
    }
  };
  xhr.onerror = function() {
    st.style.color = '#c62828';
    st.textContent = 'Network error';
  };
  xhr.open('POST', '/api/sdcard/upload?path=' + encodeURIComponent(sdBrsCurrentPath));
  xhr.send(fd);
}
function sdBrsMkdir() {
  var name = document.getElementById('sd-mkdir-input').value.trim();
  if (!name) return;
  var path = (sdBrsCurrentPath === '/' ? '/' : sdBrsCurrentPath + '/') + name;
  fetch('/api/sdcard/browse/mkdir?path=' + encodeURIComponent(path), {
    method:'POST'
  })
  .then(function(r) {
    return r.text();
  })
  .then(function(msg) {
    showAlert(msg);
    document.getElementById('sd-mkdir-row').style.display = 'none';
    sdBrsRefresh();
  })
  .catch(function() {
    showAlert('Error creating directory');
  });
}
