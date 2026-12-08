function showModal(contentFn){var o=document.createElement('div');o.className='modal-overlay';var b=document.createElement('div');b.className='modal-box';contentFn(b,function(){document.body.removeChild(o);});o.appendChild(b);o.addEventListener('click',function(e){if(e.target===o)document.body.removeChild(o);});document.body.appendChild(o);}
function showAlert(msg,onOk){showModal(function(b,close){b.innerHTML='<h4>'+msg+'</h4>';var btn=document.createElement('button');btn.textContent='OK';btn.className='btn btn-primary';btn.onclick=function(){close();if(onOk)onOk();};b.appendChild(btn);});}
function showConfirm(msg,onYes){showModal(function(b,close){b.innerHTML='<h4>'+msg+'</h4>';var btns=document.createElement('div');btns.className='modal-buttons';var y=document.createElement('button');y.textContent='Yes';y.className='btn btn-success';y.onclick=function(){close();onYes();};var n=document.createElement('button');n.textContent='Cancel';n.className='btn btn-danger';n.onclick=close;btns.appendChild(y);btns.appendChild(n);b.appendChild(btns);});}
function saveHampagerSettings(){
  var body='hp_user='+encodeURIComponent(document.getElementById('hp_user').value)
    +'&hp_pass='+encodeURIComponent(document.getElementById('hp_pass').value)
    +'&hp_txg='+encodeURIComponent(document.getElementById('hp_txg').value);
  fetch('/api/save-hampager-settings',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body})
    .then(r=>r.text()).then(msg=>{document.getElementById('hampagerSaveResult').innerHTML='<span style=\'color:green\'>'+msg+'</span>';})
    .catch(function(){document.getElementById('hampagerSaveResult').innerHTML='<span style=\'color:red\'>Save failed</span>';});
}
function resetHampagerSettings(){
  showConfirm('Reset HamPager settings to defaults?',function(){
    fetch('/api/reset-hampager-settings',{method:'POST'})
    .then(r=>r.text()).then(msg=>{document.getElementById('hampagerSaveResult').innerHTML='<span style=\'color:green\'>'+msg+'</span>';})
    .catch(function(){document.getElementById('hampagerSaveResult').innerHTML='<span style=\'color:red\'>Reset failed</span>';});
  });
}
function sendHampager(){
  var dest=document.getElementById('hp_dest').value.trim();
  var msg=document.getElementById('hp_msg').value.trim();
  var txg=document.getElementById('hp_send_txg').value.trim();
  var result=document.getElementById('hampagerSendResult');
  if(!dest||!msg){result.innerHTML='<span style=\'color:red\'>Callsign and message are required</span>';return;}
  result.innerHTML='Sending...';
  var body='callsign='+encodeURIComponent(dest)+'&text='+encodeURIComponent(msg)+'&txg='+encodeURIComponent(txg);
  fetch('/api/send-hampager',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body})
    .then(function(r){
      return r.json().then(function(j){
        if(r.ok){
          result.innerHTML='<span style=\'color:green\'>Sent to '+dest+'!</span>';
        } else {
          var errMsg='Send failed';
          if(j.violations&&j.violations.length>0){
            var v=j.violations[0];
            errMsg=(v.constraint==='ValidCallSignNames')?'Callsign <b>'+dest+'</b> is not registered in DAPNET.':(v.message||j.message||'Unknown error');
          } else if(j.message){errMsg=j.message;}
          result.innerHTML='<span style=\'color:red\'>'+errMsg+'</span>';
          showAlert(errMsg);
        }
      });
    })
    .catch(function(){result.innerHTML='<span style=\'color:red\'>Request failed</span>';});
}
