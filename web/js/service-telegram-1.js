window.showModal=function(fn){
  var o=document.createElement('div');
  o.className='modal-overlay';
  var b=document.createElement('div');
  b.className='modal-box';
  fn(b,function(){
    document.body.removeChild(o);
  });
  o.appendChild(b);
  o.addEventListener('click',function(e){
    if(e.target===o)document.body.removeChild(o);
  });
  document.body.appendChild(o);
  return o;
};
window.showAlert=function(msg){
  showModal(function(b,close){
    b.innerHTML='<h4>'+msg+'</h4>';
    var d=document.createElement('div');
    d.className='modal-buttons';
    var ok=document.createElement('button');
    ok.textContent='OK';
    ok.className='btn btn-primary';
    ok.onclick=close;
    d.appendChild(ok);
    b.appendChild(d);
  });
};
window.showConfirm=function(msg,onYes){
  showModal(function(b,close){
    b.innerHTML='<h4>'+msg+'</h4>';
    var d=document.createElement('div');
    d.className='modal-buttons';
    var y=document.createElement('button');
    y.textContent='Yes';
    y.className='btn btn-success';
    y.onclick=function(){
      close();
      onYes();
    };
    var n=document.createElement('button');
    n.textContent='Cancel';
    n.className='btn btn-danger';
    n.onclick=close;
    d.appendChild(y);
    d.appendChild(n);
    b.appendChild(d);
  });
};
function saveTgService(){
  var en=document.getElementById('tg-enabled').checked?'1':'0';
  showConfirm('Save Telegram service setting?',function(){
    fetch('/api/save-telegram-service',{
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'enabled='+en
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
    });
  });
}
function resetTgService(){
  showConfirm('Reset Telegram service to default?',function(){
    fetch('/api/reset-telegram-service',{
      method:'POST'
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
      location.reload();
    });
  });
}
function saveTgBot(){
  var token=document.getElementById('tg-token').value.trim();
  var chatid=document.getElementById('tg-chatid').value.trim();
  if(token.length<10){
    showAlert('Bot token is too short');
    return;
  }
  if(!chatid){
    showAlert('Chat ID cannot be empty');
    return;
  }
  showConfirm('Save bot credentials?',function(){
    fetch('/api/save-telegram-bot',{
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'token='+encodeURIComponent(token)+'&chatid='+encodeURIComponent(chatid)
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
    });
  });
}
function resetTgBot(){
  showConfirm('Clear bot credentials?',function(){
    fetch('/api/reset-telegram-bot',{
      method:'POST'
    }).
    then(r=>r.text()).then(msg=>{
      document.getElementById('tg-token').value='';
      document.getElementById('tg-chatid').value='';
      showAlert(msg);
    });
  });
}
function sendTgTest(){
  var el=document.getElementById('tg-test-result');
  el.style.color='#666';
  el.textContent='Sending...';
  fetch('/api/telegram-test',{
    method:'POST'
  }).
  then(r=>r.text()).then(msg=>{
    el.style.color=msg.startsWith('OK')?'#2e7d32':'#c62828';
    el.textContent=msg;
  });
}
function saveTgRic(){
  var en=document.getElementById('tg-ric-en').checked?'1':'0';
  var list=document.getElementById('tg-ric-list').value.trim();
  var cd=document.getElementById('tg-cooldown').value;
  if(cd<10||cd>3600){
    showAlert('Cooldown must be 10-3600 seconds');
    return;
  }
  showConfirm('Save RIC forward settings?',function(){
    fetch('/api/save-telegram-ric',{
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'ric_en='+en+'&ric_list='+encodeURIComponent(list)+'&cooldown='+cd
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
    });
  });
}
function resetTgRic(){
  showConfirm('Reset RIC forward settings to default?',function(){
    fetch('/api/reset-telegram-ric',{
      method:'POST'
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
      location.reload();
    });
  });
}
function saveAllTelegram(){
  var token=document.getElementById('tg-token').value.trim();
  var chatid=document.getElementById('tg-chatid').value.trim();
  if(token.length>0&&token.length<10){
    showAlert('Bot token is too short');
    return;
  }
  var cd=document.getElementById('tg-cooldown').value;
  if(cd<10||cd>3600){
    showAlert('Cooldown must be 10-3600 seconds');
    return;
  }
  showConfirm('Save all Telegram settings?',function(){
    var post=function(url,body){
      return fetch(url,{
        method:'POST',headers:{
          'Content-Type':'application/x-www-form-urlencoded'
        },
        body:body
      });
    };
    var en=document.getElementById('tg-enabled').checked?'1':'0';
    var ricEn=document.getElementById('tg-ric-en').checked?'1':'0';
    var list=document.getElementById('tg-ric-list').value.trim();
    post('/api/save-telegram-service','enabled='+en).then(function(){
      return post('/api/save-telegram-bot','token='+encodeURIComponent(token)+'&chatid='+encodeURIComponent(chatid));
    }).
    then(function(){
      return post('/api/save-telegram-ric','ric_en='+ricEn+'&ric_list='+encodeURIComponent(list)+'&cooldown='+cd);
    }).
    then(function(){
      showAlert('All Telegram settings saved.');
    }).
    catch(function(err){
      showAlert('Error saving settings: '+err);
    });
  });
}
