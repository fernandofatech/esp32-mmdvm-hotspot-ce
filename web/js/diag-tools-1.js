var jitTimer=null;
function jitShow(id,on){
  var e=document.getElementById(id);
  if(e)e.style.display=on?'':'none';
}
function jitPoll(){
  fetch('/api/jitter').then(function(r){
    return r.json();
  }).
  then(function(d){
    if(d.state==='running'){
      jitShow('jit-run',1);
      document.getElementById('jit-prog').textContent=(d.sent||0)+'/'+d.total;
      jitTimer=setTimeout(jitPoll,1000);
      return;
    }
    jitShow('jit-run',0);
    document.getElementById('jit-btn').disabled=false;
    if(d.state==='aborted'){
      jitShow('jit-err',1);
      return;
    }
    if(d.state!=='done')return;
    ['min','avg','max'].forEach(function(k){
      document.getElementById('jit-'+k).textContent=d[k];
    });
    document.getElementById('jit-jit').textContent=d.jitter;
    document.getElementById('jit-lost').textContent=d.lost+' / '+d.sent+' ('+d.loss_pct+' %)';
    for(var i=0;i<3;i++)jitShow('jit-v'+i,d.verdict===i);
    jitShow('jit-res',1);
  }).
  catch(function(){
    jitTimer=setTimeout(jitPoll,2000);
  });
}
function jitStart(){
  jitShow('jit-err',0);
  jitShow('jit-nc',0);
  jitShow('jit-busy',0);
  jitShow('jit-res',0);
  fetch('/api/jitter',{
    method:'POST'
  }).
  then(function(r){
    return r.text().then(function(t){
      return {
        ok:r.ok,t:t
      };
    });
  }).
  then(function(x){
    if(!x.ok){
      jitShow(x.t.indexOf('running')>=0?'jit-busy':'jit-nc',1);
      if(x.t.indexOf('running')>=0)jitPoll();
      return;
    }
    document.getElementById('jit-btn').disabled=true;
    clearTimeout(jitTimer);
    jitPoll();
  });
}
jitPoll();
