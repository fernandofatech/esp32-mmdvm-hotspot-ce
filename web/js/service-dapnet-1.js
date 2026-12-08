function showModal(contentFn){var o=document.createElement('div');o.className='modal-overlay';var b=document.createElement('div');b.className='modal-box';contentFn(b,function(){document.body.removeChild(o);});o.appendChild(b);o.addEventListener('click',function(e){if(e.target===o)document.body.removeChild(o);});document.body.appendChild(o);}
function showAlert(msg,onOk){showModal(function(b,close){b.innerHTML='<h4>'+msg+'</h4>';var btn=document.createElement('button');btn.textContent='OK';btn.className='btn btn-primary';btn.onclick=function(){close();if(onOk)onOk();};b.appendChild(btn);});}
function showConfirm(msg,onYes){showModal(function(b,close){b.innerHTML='<h4>'+msg+'</h4>';var btns=document.createElement('div');btns.className='modal-buttons';var y=document.createElement('button');y.textContent='Yes';y.className='btn btn-success';y.onclick=function(){close();onYes();};var n=document.createElement('button');n.textContent='Cancel';n.className='btn btn-danger';n.onclick=close;btns.appendChild(y);btns.appendChild(n);b.appendChild(btns);});}
function saveAndReboot(msg){showAlert(msg+'<br><br>The device will now reboot.',function(){fetch('/api/reboot',{method:'POST'});document.body.innerHTML='<div style="display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;">Rebooting... Page will reload in 10 seconds.</div>';setTimeout(function(){location.reload();},10000);});}
function updateDapnetSource(){
  var espnow=document.querySelector('input[name="dapnet_source"]:checked').value==='espnow';
  document.getElementById('dapnet-server-fields').style.display=espnow?'none':'';
}
function saveDapnetSettings(){
  var enable=document.getElementById('dapnet-enable').checked;
  var espnow=document.querySelector('input[name="dapnet_source"]:checked').value==='espnow';
  var srv=espnow?'dapnet.afu.rwth-aachen.de':document.getElementById('dapnet_server').value;
  var body='pocsag_espnow='+(espnow?'1':'0')
    +'&dapnet_server='+encodeURIComponent(srv)
    +'&dapnet_port='+encodeURIComponent(document.getElementById('dapnet_port').value)
    +'&dapnet_cs='+encodeURIComponent(document.getElementById('dapnet_cs').value)
    +'&dapnet_key='+encodeURIComponent(document.getElementById('dapnet_key').value);
  showConfirm('Save DAPNET settings and reboot?',function(){
    fetch('/api/mode-toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'mode=dapnet&enable='+enable})
    .then(function(){return fetch('/api/save-pocsag-settings',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body});})
    .then(r=>r.text()).then(msg=>{saveAndReboot(msg);})
    .catch(function(){showAlert('Failed to save settings.');});
  });
}
function resetDapnetSettings(){
  showConfirm('Reset DAPNET settings to defaults?',function(){
    fetch('/api/reset-pocsag-settings',{method:'POST'})
    .then(r=>r.text()).then(msg=>{showAlert(msg+'<br>Reload to see defaults.');}).catch(function(){showAlert('Reset failed.');});
  });
}
function refreshHistory(){
  fetch('/api/dapnet-history').then(r=>r.json()).then(function(d){
    var tbl=document.getElementById('historyTable');
    if(d.count===0){tbl.innerHTML='<p style=\'color:#888;font-size:0.9em;\'>No messages received yet</p>';return;}
    var types=['Numeric','Alert1','Alert2','Alpha'];
    var h='<table style=\'width:100%;font-size:0.85em;border-collapse:collapse;\'>';
    h+='<tr><th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>Time</th>';
    h+='<th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>RIC</th>';
    h+='<th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>Type</th>';
    h+='<th style=\'text-align:left;padding:3px;border-bottom:1px solid #ccc;\'>Message</th></tr>';
    for(var i=d.items.length-1;i>=0;i--){
      var item=d.items[i];
      h+='<tr><td style=\'padding:3px;white-space:nowrap;\'>'+item.time+'</td>';
      h+='<td style=\'padding:3px;\'>'+item.ric+'</td>';
      h+='<td style=\'padding:3px;\'>'+(types[item.func]||'f'+item.func)+'</td>';
      h+='<td style=\'padding:3px;word-break:break-all;\'>'+item.msg+'</td></tr>';
    }
    h+='</table>'; tbl.innerHTML=h;
  }).catch(function(){document.getElementById('historyTable').innerHTML='<p style=\'color:red;font-size:0.9em;\'>Error loading history</p>';});
}
refreshHistory();
setInterval(refreshHistory,10000);
