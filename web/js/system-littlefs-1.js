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
  checkLittleFSStatus();
  loadOwnerInfo();
  lfsNavigate('/');
};
function checkLittleFSStatus() {
  fetch('/api/littlefs/info').then(r=>r.json()).then(data=>{
    var statusEl = document.getElementById('lfs-status');
    statusEl.textContent = 'Available';
    statusEl.style.color = '#4CAF50';
    var usedPct = data.totalKB > 0 ? Math.round(data.usedKB * 100 / data.totalKB) : 0;
    var freePct = 100 - usedPct;
    document.getElementById('lfs-total').textContent = data.totalKB.toLocaleString() + ' KB';
    document.getElementById('lfs-used').textContent  = data.usedKB.toLocaleString()  + ' KB (' + usedPct + '%)';
    document.getElementById('lfs-free').textContent  = data.freeKB.toLocaleString()  + ' KB (' + freePct + '%)';
  }).
  catch(function() {
    var statusEl = document.getElementById('lfs-status');
    statusEl.textContent = 'Error checking status';
    statusEl.style.color = '#dc3545';
  });
}
function lfsFormatSize(b) {
  if (b >= 1048576) return (b/1048576).toFixed(1) + ' MB';
  if (b >= 1024) return (b/1024).toFixed(1) + ' KB';
  return b + ' B';
}
function lfsParentPath(p) {
  if (p === '/') return '/';
  var t = p.endsWith('/') ? p.slice(0,-1) : p;
  var i = t.lastIndexOf('/');
  return i <= 0 ? '/' : t.substring(0, i);
}
var lfsCurrentPath = '/';
function lfsRefresh() {
  lfsNavigate(lfsCurrentPath);
}
function lfsGoUp() {
  lfsNavigate(lfsParentPath(lfsCurrentPath));
}
function lfsNavThis(el) {
  lfsNavigate(el.dataset.path);
}
function lfsDelThis(el) {
  lfsDeleteFile(el.dataset.path);
}
function lfsNavigate(path) {
  lfsCurrentPath = path;
  document.getElementById('lfs-browser-path').textContent = path;
  document.getElementById('lfs-up-btn').disabled = (path === '/');
  var tbody = document.getElementById('lfs-browser-body');
  tbody.innerHTML = '<tr><td colspan="3" style="color:#aaa;padding:8px;text-align:center">Loading...</td></tr>';
  fetch('/api/littlefs/ls?path=' + encodeURIComponent(path))    .then(function(r) {
    return r.json();
  })
  .then(function(data) {
    var entries = data.entries || [];
    entries.sort(function(a,b) {
      if(a.isDir!==b.isDir) return a.isDir?-1:1;
      return a.name.localeCompare(b.name);
    });
    var rows = '';
    entries.forEach(function(e) {
      rows += '<tr style="border-bottom:1px solid #333">';
      if (e.isDir) {
        rows += '<td style="padding:4px 6px;cursor:pointer;color:#5b9bd5" data-path="' + e.path + '" onclick="lfsNavThis(this)">&#128193; ' + e.name + '/</td>';
        rows += '<td style="padding:4px 6px;color:#aaa;font-size:11px">dir</td>';
        rows += '<td style="padding:4px 2px;text-align:right"><button class="btn btn-danger" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px" onclick="lfsDelThis(this)">Del</button></td>';
      } else {
        rows += '<td style="padding:4px 6px">&#128196; ' + e.name + '</td>';
        rows += '<td style="padding:4px 6px;color:#aaa;font-size:11px">' + lfsFormatSize(e.size) + '</td>';
        var isBootLogo = /^bootlogo.*\.bin$/i.test(e.name) && e.path !== '/bootlogo.bin' && e.path !== '/bootlogo_tft.bin';
        rows += '<td style="padding:4px 2px;text-align:right;white-space:nowrap">';
        if (isBootLogo) rows += '<button class="btn btn-success" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px;margin-right:4px" onclick="lfsSetBoot(this)">&#x1F5A5; Boot</button>';
        rows += '<a href="/api/littlefs/download?path=' + encodeURIComponent(e.path) + '" download="' + e.name + '" class="btn btn-secondary" style="padding:2px 8px;font-size:12px;text-decoration:none;display:inline-block;margin-right:4px">DL</a>';
        rows += '<button class="btn btn-danger" data-path="' + e.path + '" style="padding:2px 8px;font-size:12px" onclick="lfsDelThis(this)">Del</button>';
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
function lfsDeleteFile(path) {
  showConfirm('Delete: ' + path + '?', function() {
    fetch('/api/littlefs/delete?path=' + encodeURIComponent(path), {
      method:'POST'
    })
    .then(function(r) {
      return r.text();
    })
    .then(function(msg) {
      showAlert(msg);
      lfsRefresh();
      checkLittleFSStatus();
    })
    .catch(function() {
      showAlert('Error deleting file');
    });
  });
}
function doSetBootlogo(apiUrl, label) {
  showConfirm('Set "' + label + '" as boot logo?\nThis overwrites /bootlogo.bin (OLED logo) or /bootlogo_tft.bin (colour logo) on flash.', function() {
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
function lfsSetBoot(el) {
  doSetBootlogo('/api/littlefs/set-bootlogo?path=' + encodeURIComponent(el.dataset.path), el.dataset.path);
}
function lfsMkdirShow() {
  var row = document.getElementById('lfs-mkdir-row');
  if (row.style.display === 'none' || row.style.display === '') {
    document.getElementById('lfs-upload-row').style.display = 'none';
    document.getElementById('lfs-upload-status').style.display = 'none';
    row.style.display = 'flex';
    document.getElementById('lfs-mkdir-input').value = '';
    document.getElementById('lfs-mkdir-input').focus();
  } else {
    row.style.display = 'none';
  }
}
function lfsMkdir() {
  var name = document.getElementById('lfs-mkdir-input').value.trim();
  if (!name) return;
  var path = (lfsCurrentPath === '/' ? '/' : lfsCurrentPath + '/') + name;
  fetch('/api/littlefs/mkdir?path=' + encodeURIComponent(path), {
    method:'POST'
  })
  .then(function(r) {
    return r.text();
  })
  .then(function(msg) {
    showAlert(msg);
    document.getElementById('lfs-mkdir-row').style.display = 'none';
    lfsRefresh();
  })
  .catch(function() {
    showAlert('Error creating directory');
  });
}
function lfsUploadShow() {
  var row = document.getElementById('lfs-upload-row');
  if (row.style.display === 'none' || !row.style.display) {
    document.getElementById('lfs-mkdir-row').style.display = 'none';
    row.style.display = 'flex';
    document.getElementById('lfs-upload-file').value = '';
    document.getElementById('lfs-upload-status').style.display = 'none';
  } else {
    row.style.display = 'none';
  }
}
function lfsUploadHide() {
  document.getElementById('lfs-upload-row').style.display = 'none';
  document.getElementById('lfs-upload-status').style.display = 'none';
}
function lfsUpload() {
  var fi = document.getElementById('lfs-upload-file');
  if (!fi.files.length) {
    showAlert('Please select a file');
    return;
  }
  var file = fi.files[0];
  var fd = new FormData();
  fd.append('file', file, file.name);
  var st = document.getElementById('lfs-upload-status');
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
      document.getElementById('lfs-upload-row').style.display = 'none';
      lfsRefresh();
      checkLittleFSStatus();
    }
  };
  xhr.onerror = function() {
    st.style.color = '#c62828';
    st.textContent = 'Network error';
  };
  xhr.open('POST', '/api/littlefs/upload?path=' + encodeURIComponent(lfsCurrentPath));
  xhr.send(fd);
}
function loadOwnerInfo() {
  fetch('/api/littlefs/owner').then(r=>r.text()).then(data=>{
    document.getElementById('owner-info').textContent = data;
  }).
  catch(function() {
    document.getElementById('owner-info').textContent = 'Could not read owner.txt';
  });
}
function writeOwner() {
  var btn = document.getElementById('save-owner-btn');
  btn.disabled = true;
  fetch('/api/littlefs/writeowner', {
    method:'POST'
  }).
  then(r=>r.json()).then(data=>{
    if (data && data.success) {
      showAlert('owner.txt written');
    } else {
      showAlert('Error: ' + (data ? data.message : 'Unknown'));
    }
    loadOwnerInfo();
    lfsRefresh();
    btn.disabled = false;
  }).
  catch(function(e) {
    showAlert('Error: ' + e.message);
    btn.disabled = false;
  });
}
