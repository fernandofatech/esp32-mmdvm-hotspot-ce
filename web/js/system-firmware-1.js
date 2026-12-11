function ceT(i){
  return document.getElementById('ce-t').children[i].textContent;
}
function ceList(d){
  var l=document.getElementById('ce-list');
  if(!d.releases||!d.releases.length)return;
  l.textContent='';
  var busy=d.state=='downloading'||d.state=='restarting'||d.state=='checking';
  d.releases.forEach(function(r){
    var row=document.createElement('div');
    row.style.cssText='display:flex;align-items:center;gap:8px;padding:4px 0;border-bottom:1px solid var(--border-color);';
    var t=document.createElement('b');
    t.textContent=r.tag;
    row.appendChild(t);
    var c=document.createElement('span');
    c.className='status-badge '+(r.beta?'badge-warning':'badge-success');
    c.style.cssText='padding:1px 6px;font-size:0.8em;';
    c.textContent=r.beta?ceT(3):ceT(2);
    row.appendChild(c);
    var dt=document.createElement('span');
    dt.style.opacity='0.7';
    dt.textContent=r.date+(r.tag==d.latest?' • '+ceT(4):'');
    row.appendChild(dt);
    var sp=document.createElement('span');
    sp.style.flex='1';
    row.appendChild(sp);
    if(d.edition==d.build_edition&&d.current.indexOf(r.tag)==0&&(d.current.length==r.tag.length||d.current.charAt(r.tag.length)=='-'&&d.current.substr(r.tag.length,5)!='-beta')){
      var i=document.createElement('i');
      i.textContent=ceT(1);
      row.appendChild(i);
    } else if(!busy){
      var a=document.createElement('a');
      a.href='javascript:void(0)';
      a.className='btn btn-primary';
      a.style.cssText='padding:2px 10px;font-size:0.85em;';
      a.textContent=d.edition!=d.build_edition?ceT(5):ceT(0);
      a.onclick=function(){
        ceInstall(r.tag);
      };
      row.appendChild(a);
    }
    l.appendChild(row);
  });
}
function ceShow(d){
  var s=document.getElementById('ce-status'),w=document.getElementById('ce-install-wrap');
  document.getElementById('ce-latest').textContent=d.latest||'-';
  document.getElementById('ce-chan').value=d.channel;
  var ed=document.getElementById('ce-ed');
  if(ed){
    ed.value=d.edition;
    document.getElementById('ce-ed-note').style.display=d.edition!=d.build_edition?'block':'none';
  }
  w.style.display='none';
  var m={
    checking:['badge-warning','Checking GitHub...'],up_to_date:['badge-success','Up to date'],available:['badge-danger','Update available:',d.latest],check_failed:['badge-warning','Could not check:',d.error],downloading:['badge-warning','Downloading, do not power off:',d.target||d.latest],install_failed:['badge-danger','Update failed:',d.error],restarting:['badge-success','Restarting to install',d.target||d.latest],idle:['badge-warning','Not checked yet']
  }
  [d.state];
  s.className='status-badge '+m[0];
  s.textContent='';
  var t=document.createElement('span');
  t.textContent=m[1];
  s.appendChild(t);
  if(m[2])s.appendChild(document.createTextNode(' '+m[2]));
  if(d.state=='available'||d.state=='install_failed'||d.state=='check_failed')w.style.display='block';
  ceList(d);
  if(d.state=='checking'||d.state=='downloading')setTimeout(cePoll,1500);
  if(d.state=='restarting')setTimeout(function(){
    location.reload();
  },
  70000);
}
function cePoll(){
  fetch('/api/ce-update').then(function(r){
    return r.json();
  }).
  then(ceShow).catch(function(){
    setTimeout(cePoll,3000);
  });
}
function cePost(b){
  return fetch('/api/ce-update',{
    method:'POST',headers:{
      'Content-Type':'application/x-www-form-urlencoded'
    },
    body:b
  });
}
function ceCheck(){
  cePost('action=check').then(function(){
    setTimeout(cePoll,800);
  });
}
function ceChan(c){
  cePost('action=channel&channel='+c).then(ceCheck);
}
function ceEd(e){
  cePost('action=edition&edition='+e).then(function(){
    setTimeout(cePoll,800);
  });
}
function ceFull(){
  cePost('action=edition&edition=ce').then(function(){
    ceInstall('');
  });
}
function ceInstall(tag){
  showConfirm('Install this version now? The hotspot restarts, downloads it and restarts again (about a minute). Your settings stay.',function(){
    cePost('action=install'+(tag?'&tag='+encodeURIComponent(tag):'')).then(function(){
      setTimeout(cePoll,800);
    });
  });
}
window.addEventListener('load',ceCheck);
