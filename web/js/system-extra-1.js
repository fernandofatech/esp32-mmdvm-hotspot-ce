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
var blPollTimer = null;
function blSetBusy(busy) {
  var lfsBtn = document.getElementById('bl-lfs-btn');
  if (lfsBtn) lfsBtn.disabled = busy;
  var sdBtn = document.getElementById('bl-sd-btn');
  if (sdBtn) sdBtn.disabled = busy;
  document.getElementById('bl-progress').style.display = busy ? 'block' : 'none';
}
function blUpdateStatus(data) {
  var fill = document.getElementById('bl-progress-fill');
  var txt  = document.getElementById('bl-progress-text');
  var stat = document.getElementById('bl-status');
  if (fill) fill.style.width = data.progress + '%';
  if (txt)  txt.textContent  = data.progress + '%';
  if (stat) stat.textContent = data.status + (data.active && data.files > 0 ? ' (' + data.files + ' files)' : '');
  if (!data.active) {
    if (blPollTimer) {
      clearInterval(blPollTimer);
      blPollTimer = null;
    }
    blSetBusy(false);
    var isDone = data.status && data.status.indexOf('Done') === 0;
    if (stat) stat.style.color = isDone ? '#2e7d32' : '#c62828';
  }
}
function blPoll() {
  fetch('/api/bootlogos/status').then(function(r){
    return r.json();
  }).
  then(blUpdateStatus).catch(function(){
  });
}
function blInstall(target) {
  var dest = target === 'sdcard' ? 'SD Card' : 'Flash (LittleFS)';
  showModal(function(box, close) {
    box.innerHTML = '<h4>Install Bootlogos Package?</h4><p style="margin:8px 0 16px;font-size:0.9em;color:#666;">This will download the bootlogos package from GitHub and extract it to <b>' + dest + '</b>. Existing files will be overwritten.</p>';
    var btns = document.createElement('div');
    btns.className = 'modal-buttons';
    var ok = document.createElement('button');
    ok.textContent = 'Install';
    ok.className = 'btn btn-primary';
    var cancel = document.createElement('button');
    cancel.textContent = 'Cancel';
    cancel.className = 'btn btn-secondary';
    cancel.style.marginLeft = '8px';
    ok.onclick = function() {
      close();
      blDoInstall(target);
    };
    cancel.onclick = close;
    btns.appendChild(ok);
    btns.appendChild(cancel);
    box.appendChild(btns);
  });
}
function blDoInstall(target) {
  blSetBusy(true);
  document.getElementById('bl-status').textContent = 'Starting...';
  document.getElementById('bl-status').style.color = '#aaa';
  document.getElementById('bl-progress-fill').style.width = '0%';
  document.getElementById('bl-progress-text').textContent = '0%';
  fetch('/api/bootlogos/install?target=' + target, {
    method:'POST'
  })
  .then(function(r){
    return r.json();
  })
  .then(function(d){
    if (d.status === 'started') {
      if (blPollTimer) clearInterval(blPollTimer);
      blPollTimer = setInterval(blPoll, 1000);
    } else {
      blSetBusy(false);
      document.getElementById('bl-status').textContent = d.message || d.status;
      document.getElementById('bl-status').style.color = '#c62828';
    }
  })
  .catch(function(){
    blSetBusy(false);
    document.getElementById('bl-status').textContent = 'Network error';
    document.getElementById('bl-status').style.color = '#c62828';
  });
}
