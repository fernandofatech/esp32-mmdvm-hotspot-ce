function showModal(contentFn){
  var overlay=document.createElement('div');
  overlay.className='modal-overlay';
  var box=document.createElement('div');
  box.className='modal-box';
  contentFn(box,function(){document.body.removeChild(overlay);});
  overlay.appendChild(box);
  overlay.addEventListener('click',function(e){if(e.target===overlay)document.body.removeChild(overlay);});
  document.body.appendChild(overlay);
}
function showAlert(msg,onOk){
  showModal(function(box,close){
    box.innerHTML='<h4>'+msg+'</h4>';
    var btns=document.createElement('div');btns.className='modal-buttons';
    var ok=document.createElement('button');ok.textContent='OK';ok.className='btn btn-primary';
    ok.onclick=function(){close();if(onOk)onOk();};
    btns.appendChild(ok);box.appendChild(btns);
  });
}
function showConfirm(msg,onYes){
  showModal(function(box,close){
    box.innerHTML='<h4>'+msg+'</h4>';
    var btns=document.createElement('div');btns.className='modal-buttons';
    var yes=document.createElement('button');yes.textContent='Yes';yes.className='btn btn-success';
    yes.onclick=function(){close();onYes();};
    var no=document.createElement('button');no.textContent='Cancel';no.className='btn btn-danger';
    no.onclick=close;
    btns.appendChild(yes);btns.appendChild(no);box.appendChild(btns);
  });
}
function saveAndReboot(msg){
  showAlert(msg+'<br><br>The device will now reboot.',function(){
    fetch('/api/reboot',{method:'POST'});
    document.body.innerHTML='<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';
    setTimeout(function(){location.reload();},10000);
  });
}
function savePocsagSettings(){
  var enable=document.getElementById('mode-pocsag').checked;
  showConfirm('Save POCSAG settings and reboot?',function(){
    fetch('/api/mode-toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode=pocsag&enable='+enable})
    .then(r=>r.text()).then(msg=>{saveAndReboot(msg);})
    .catch(function(){showAlert('Failed to save settings.');});
  });
}
function resetPocsagDefaults(){
  showConfirm('Reset POCSAG settings to defaults and reboot?',function(){
    fetch('/api/mode-toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode=pocsag&enable=false'})
    .then(r=>r.text()).then(msg=>{saveAndReboot(msg);})
    .catch(function(){showAlert('Failed to reset settings.');});
  });
}
function savePocsagModemSettings(){
  var freqHz=Math.round(parseFloat(document.getElementById('pocsag_freq_mhz').value)*1000000);
  var body='dapnet_ric='+encodeURIComponent(document.getElementById('dapnet_ric').value)
    +'&pocsag_freq='+encodeURIComponent(freqHz)
    +'&pocsag_wlist='+encodeURIComponent(document.getElementById('pocsag_wlist').value)
    +'&pocsag_blist='+encodeURIComponent(document.getElementById('pocsag_blist').value)
    +'&pocsag_cn='+(document.getElementById('pocsag_cn').checked?'1':'0');
  fetch('/api/save-pocsag-settings',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body})
    .then(r=>r.text()).then(msg=>{document.getElementById('pocsagModemResult').innerHTML='<span style=\'color:green\'>'+msg+'</span>';})
    .catch(function(){document.getElementById('pocsagModemResult').innerHTML='<span style=\'color:red\'>Save failed</span>';});
}
function resetPocsagNetSettings(){
  showConfirm('Reset POCSAG settings to defaults?',function(){
    fetch('/api/reset-pocsag-settings',{method:'POST'})
    .then(r=>r.text()).then(msg=>{showAlert(msg+'<br>Reload to see defaults.');})
    .catch(function(){showAlert('Reset failed.');});
  });
}
function sendPocsagTest(e){
  e.preventDefault();
  var ric=document.getElementById('pocsagRic').value;
  var msg=document.getElementById('pocsagMsg').value;
  var enc=document.getElementById('pocsagEnc').value;
  var result=document.getElementById('pocsagTestResult');
  result.innerHTML='Sending...';
  fetch('/api/send-pocsag',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'ric='+encodeURIComponent(ric)+'&message='+encodeURIComponent(msg)+'&encoding='+enc})
  .then(r=>r.json())
  .then(j=>{
    if(j.success)result.innerHTML='<span style=\'color:green\'>Message sent!</span>';
    else result.innerHTML='<span style=\'color:red\'>Error: '+(j.error||'Unknown error')+'</span>';
  })
  .catch(function(){result.innerHTML='<span style=\'color:red\'>Request failed</span>';});
  return false;
}
function pollPocsagTx(){
  fetch('/api/pocsag-tx-history').then(function(r){return r.json();}).then(function(d){
    var cnt=document.getElementById('pocsag-tx-count');if(cnt)cnt.textContent=d.count+' / 15';
    var tbody=document.getElementById('pocsag-tx-body');if(!tbody)return;
    if(!d.items||d.items.length===0){tbody.innerHTML='<tr><td colspan="3" style="padding:8px 6px;color:#888;">No messages yet</td></tr>';return;}
    var rows='';
    for(var i=0;i<d.items.length;i++){
      var p=d.items[i];var bg=(i%2===0)?'':'background:rgba(128,128,128,0.05);';
      rows+='<tr style="'+bg+'"><td style="padding:4px 6px;color:#888;white-space:nowrap;">'+(p.time||'')+'</td>';
      rows+='<td style="padding:4px 6px;font-weight:bold;white-space:nowrap;">'+(p.ric||'')+'</td>';
      rows+='<td style="padding:4px 6px;word-break:break-word;">'+(p.msg||'')+'</td></tr>';
    }
    tbody.innerHTML=rows;
  }).catch(function(){});
}
setInterval(pollPocsagTx,5000);
pollPocsagTx();
function refreshQueue(){
  fetch('/api/pocsag-queue').then(r=>r.json()).then(function(d){
    document.getElementById('queueCount').textContent=d.count+' / '+d.capacity;
    var tbl=document.getElementById('queueTable');
    if(d.count===0){tbl.innerHTML='<p style=\'color:#888;font-size:0.9em;\'>Queue is empty</p>';return;}
    var html='<table style=\'width:100%;font-size:0.85em;border-collapse:collapse;\'>';
    html+='<tr><th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>RIC</th>';
    html+='<th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>Type</th>';
    html+='<th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>Message</th></tr>';
    var types=['Numeric','Alert1','Alert2','Alpha'];
    for(var i=0;i<d.items.length;i++){
      var item=d.items[i];
      html+='<tr><td style=\'padding:3px;\'>'+item.ric+'</td>';
      html+='<td style=\'padding:3px;\'>'+(types[item.func]||item.func)+'</td>';
      html+='<td style=\'padding:3px;word-break:break-all;\'>'+item.msg+'</td></tr>';
    }
    html+='</table>'; tbl.innerHTML=html;
  }).catch(function(){document.getElementById('queueCount').textContent='error';});
}
refreshQueue();
setInterval(refreshQueue,2000);
function saveAllPocsagSettings(){
  showConfirm('Save all POCSAG settings and reboot?',function(){
    var post=function(url,body){return fetch(url,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body});};
    var pocsagOn=document.getElementById('mode-pocsag').checked;
    var freqHz=Math.round(parseFloat(document.getElementById('pocsag_freq_mhz').value)*1000000);
    var body='pocsag_freq='+encodeURIComponent(freqHz)
      +'&dapnet_ric='+encodeURIComponent(document.getElementById('dapnet_ric').value)
      +'&pocsag_wlist='+encodeURIComponent(document.getElementById('pocsag_wlist').value)
      +'&pocsag_blist='+encodeURIComponent(document.getElementById('pocsag_blist').value)
      +'&pocsag_cn='+(document.getElementById('pocsag_cn').checked?'1':'0');
    post('/api/mode-toggle','mode=pocsag&enable='+pocsagOn)
      .then(function(){return post('/api/save-pocsag-settings',body);})
      .then(function(){saveAndReboot('All POCSAG settings saved.');})
      .catch(function(){showAlert('Failed to save settings.');});
  });
}
