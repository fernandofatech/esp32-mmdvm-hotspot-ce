(function(){
  var on=localStorage.getItem('hoseWatch')==='1',timer=null;
  function esc(s){
    return String(s).replace(/[&<>"']/g,function(c){
      return '&#'+c.charCodeAt(0)+';';
    });
  }
  function age(r){
    if(r.live)return '<span style="color:#28a745;font-weight:600;">now</span>';
    var s=r.age;
    return s<60?s+'s':s<3600?Math.floor(s/60)+'m':Math.floor(s/3600)+'h';
  }
  function S(){
    return document.getElementById('hose-state')||{
    };
  }
  function show(d){
    var f=document.getElementById('hose-filter');
    if(f)f.value=d.all?'1':'0';
    var o=document.getElementById('hose-opt-country');
    if(o&&d.country)o.textContent=d.country;
    if(d.state==='not_bm'){
      S().textContent='BrandMeister only: the hotspot is on another DMR network.';
    } else if(d.state==='unavailable'){
      S().textContent='Feed unavailable: BrandMeister Last Heard did not answer, retrying.';
    } else if(d.state==='no_network'){
      S().textContent='No network.';
    } else if(d.state==='live'){
      if(d.rows.length)S().textContent='Live from BrandMeister Last Heard.';
      else S().textContent='Connected, waiting for the first calls.';
    } else {
      S().textContent='Connecting to BrandMeister...';
    }
    var h='';
    d.rows.forEach(function(r){
      var who=r.call||(r.id?r.id:'');
      h+='<tr style="border-top:1px solid var(--border-color,#333);"><td style="padding:4px 6px;font-weight:600;">'+r.tg+'</td>';
      h+='<td style="padding:4px 6px;color:var(--text-secondary);">'+esc(r.name)+'</td><td style="padding:4px 6px;">'+esc(who)+'</td>';
      h+='<td style="padding:4px 6px;text-align:right;">'+age(r)+'</td><td style="padding:4px 6px;text-align:right;">';
      h+=r.tg===d.linked?'&#10003;':'<button data-tg="'+r.tg+'" class="hose-link" style="padding:2px 8px;border-radius:6px;border:1px solid #555;cursor:pointer;font-size:0.85em;">Link</button>';
      h+='</td></tr>';
    });
    var t=document.getElementById('hose-table');
    if(t)t.innerHTML=h;
  }
  function poll(){
    timer=null;
    if(!on)return;
    if(document.hidden){
      timer=setTimeout(poll,2000);
      return;
    }
    fetch('/api/hose').then(function(r){
      return r.json();
    }).
    then(show).catch(function(){
    }).
    then(function(){
      if(on&&!timer)timer=setTimeout(poll,2000);
    });
  }
  function paint(){
    var b=document.getElementById('hose-btn');
    if(b){
      if(on)b.textContent='Stop';
      else b.textContent='Watch';
    }
    if(!on){
      var t=document.getElementById('hose-table');
      if(t)t.innerHTML='';
      S().textContent='Press Watch to see which talkgroups are busy on BrandMeister right now.';
    }
  }
  window.hoseToggle=function(){
    on=!on;
    localStorage.setItem('hoseWatch',on?'1':'0');
    paint();
    if(on&&!timer)poll();
  };
  window.hoseFilter=function(v){
    fetch('/api/hose-filter?all='+v,{
      method:'POST'
    }).
    then(function(r){
      return r.json();
    }).
    then(function(d){
      if(on)show(d);
    }).
    catch(function(){
    });
  };
  document.addEventListener('click',function(e){
    var b=e.target.closest&&e.target.closest('.hose-link');
    if(!b)return;
    fetch('/api/dmr-link?tg='+b.getAttribute('data-tg'),{
      method:'POST'
    }).
    then(function(){
      b.textContent='...';
    }).
    catch(function(){
    });
  });
  paint();
  if(on)poll();
})
();
