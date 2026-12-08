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
function saveSender(){
  var en=document.getElementById('en-sender').checked?'1':'0';
  var dbg=document.getElementById('en-debug').checked?'1':'0';
  showConfirm('Save sender settings?',function(){
    fetch('/api/save-espnow-sender',{
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'sender='+en+'&debug='+dbg
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
    });
  });
}
function resetSender(){
  showConfirm('Reset sender settings to default?',function(){
    fetch('/api/reset-espnow-sender',{
      method:'POST'
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
      location.reload();
    });
  });
}
function syncSender(){
  var on=document.getElementById('en-sender').checked;
  var lock=on?'':'0.4';
  var pe=on?'':'none';
  var dbg=document.getElementById('en-debug');
  dbg.disabled=!on;
  dbg.closest('label').style.opacity=lock;
  dbg.closest('label').style.pointerEvents=pe;
  var dmr=document.getElementById('en-dmr');
  var poc=document.getElementById('en-pocsag');
  dmr.disabled=!on;
  dmr.closest('label').style.opacity=lock;
  dmr.closest('label').style.pointerEvents=pe;
  poc.disabled=!on;
  poc.closest('label').style.opacity=lock;
  poc.closest('label').style.pointerEvents=pe;
}
syncSender();
function saveModes(){
  var dmr=document.getElementById('en-dmr').checked?'1':'0';
  var pocsag=document.getElementById('en-pocsag').checked?'1':'0';
  showConfirm('Save protocol mode settings?',function(){
    fetch('/api/save-espnow-modes',{
      method:'POST',headers:{
        'Content-Type':'application/x-www-form-urlencoded'
      },
      body:'dmr='+dmr+'&pocsag='+pocsag
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
    });
  });
}
function resetModes(){
  showConfirm('Reset protocol modes to default?',function(){
    fetch('/api/reset-espnow-modes',{
      method:'POST'
    }).
    then(r=>r.text()).then(msg=>{
      showAlert(msg);
      location.reload();
    });
  });
}
function syncModes(){
  var d=document.getElementById('en-dmr');
  var p=document.getElementById('en-pocsag');
  if(d.checked){
    p.disabled=true;
    p.closest('label').style.opacity='0.4';
    p.closest('label').style.pointerEvents='none';
  } else{
    p.disabled=false;
    p.closest('label').style.opacity='';
    p.closest('label').style.pointerEvents='';
  }
  if(p.checked){
    d.disabled=true;
    d.closest('label').style.opacity='0.4';
    d.closest('label').style.pointerEvents='none';
  } else{
    d.disabled=false;
    d.closest('label').style.opacity='';
    d.closest('label').style.pointerEvents='';
  }
}
syncModes();
var DOT_CFG={
  ok:{
    color:'#4CAF50',tip:'Active — seen within 2 minutes'
  },
  idle:{
    color:'#FF9800',tip:'Not seen recently or still searching'
  },
  fail:{
    color:'#f44336',tip:'Connection lost'
  },
  none:{
    color:'#ccc',tip:'No peer'
  }
};
function updateDots(){
  fetch('/api/espnow-peer-status').then(function(r){
    return r.json();
  }).
  then(function(data){
    for(var i=0;i<6;i++){
      var dot=document.getElementById('dot-'+i);
      var lbl=document.getElementById('mac-label-'+i);
      if(!dot||!lbl)continue;
      var entry=data[i]||{
      };
      var s=entry.status||'none';
      var cfg=DOT_CFG[s]||DOT_CFG.none;
      dot.style.background=cfg.color;
      dot.title=cfg.tip;
      lbl.textContent=(entry.mac&&entry.mac!=='')?entry.mac:'—';
    }
  }).
  catch(function(){
  });
}
updateDots();
setInterval(updateDots,5000);
