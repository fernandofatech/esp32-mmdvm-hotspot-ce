let autoScroll=true;
let updateInterval;
function updateLogs(){
  fetch('/api/logs').then(r=>r.json()).then(logs=>{
    const logDiv=document.getElementById('log-output');
    const atBottom=logDiv.scrollHeight-logDiv.clientHeight<=logDiv.scrollTop+1;
    logDiv.innerHTML=logs.join('<br>');
    if(autoScroll||atBottom){
      logDiv.scrollTop=logDiv.scrollHeight;
    }
    document.getElementById('log-count').textContent='Messages: '+logs.length;
  }).
  catch(e=>console.error('Failed to fetch logs:',e));
}
function toggleAutoScroll(){
  autoScroll=!autoScroll;
  document.getElementById('auto-scroll-btn').textContent=autoScroll?'Auto-Scroll: ON':'Auto-Scroll: OFF';
}
function copyLogs(){
  var text=document.getElementById('log-output').innerText;
  var ta=document.createElement('textarea');
  ta.value=text;
  ta.style.position='fixed';
  ta.style.opacity='0';
  document.body.appendChild(ta);
  ta.select();
  document.execCommand('copy');
  document.body.removeChild(ta);
  var btn=document.getElementById('copy-btn');
  btn.textContent='Copied!';
  setTimeout(function(){
    btn.textContent='Copy Logs';
  },
  2000);
}
window.showModal=function(contentFn){
  var overlay=document.createElement('div');
  overlay.className='modal-overlay';
  var box=document.createElement('div');
  box.className='modal-box';
  contentFn(box,function(){
    document.body.removeChild(overlay);
  });
  overlay.appendChild(box);
  overlay.addEventListener('click',function(e){
    if(e.target===overlay)document.body.removeChild(overlay);
  });
  document.body.appendChild(overlay);
  return overlay;
};
window.showConfirm=function(msg,onYes){
  showModal(function(box,close){
    box.innerHTML='<h4>'+msg+'</h4>';
    var btns=document.createElement('div');
    btns.className='modal-buttons';
    var yes=document.createElement('button');
    yes.textContent='Yes';
    yes.className='btn btn-success';
    yes.onclick=function(){
      close();
      onYes();
    };
    var no=document.createElement('button');
    no.textContent='Cancel';
    no.className='btn btn-danger';
    no.onclick=close;
    btns.appendChild(yes);
    btns.appendChild(no);
    box.appendChild(btns);
  });
};
function clearLogs(){
  showConfirm('Clear log buffer?',function(){
    fetch('/api/logs/clear', {
      method: 'POST'
    }).
    then(()=>updateLogs());
  });
}
function toggleUpdates(){
  if(updateInterval){
    clearInterval(updateInterval);
    updateInterval=null;
    document.getElementById('toggle-btn').textContent='Start Updates';
  } else{
    updateInterval=setInterval(updateLogs,1000);
    document.getElementById('toggle-btn').textContent='Stop Updates';
    updateLogs();
  }
}
window.onload=function(){
  updateLogs();
  updateInterval=setInterval(updateLogs,1000);
};
