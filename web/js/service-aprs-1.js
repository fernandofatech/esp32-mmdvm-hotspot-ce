function $(i){
  return document.getElementById(i);
}
function msg(id){
  ['ap-saved','ap-bad','ap-sent'].forEach(function(x){
    $(x).style.display=x===id?'':'none';
  });
}
function apLoad(fill){
  fetch('/api/aprs').then(function(r){
    return r.json();
  }).
  then(function(d){
    if(fill){
      $('ap-en').checked=d.enabled;
      $('ap-ssid').value=d.ssid;
      $('ap-int').value=d.interval;
      $('ap-sym').value=d.symbol;
      $('ap-cmt').value=d.comment;
      $('ap-lat').value=d.lat;
      $('ap-lon').value=d.lon;
      $('ap-lat').placeholder=d.hs_lat||'52.0907';
      $('ap-lon').placeholder=d.hs_lon||'5.1214';
    }
    $('ap-login').textContent=d.login;
    $('ap-defcmt').textContent=d.default_comment;
    $('ap-res').textContent=d.last_result;
    $('ap-cnt').textContent=d.sent;
    $('ap-ago').innerHTML=d.last_ago<0?'-':d.last_ago<120?'<span>'+d.last_ago+'</span> <span>s ago</span>':'<span>'+Math.floor(d.last_ago/60)+'</span> <span>min ago</span>';
  }).
  catch(function(){
  });
}
function apSave(){
  var b=new URLSearchParams();
  b.append('en',$('ap-en').checked?'1':'0');
  b.append('ssid',$('ap-ssid').value);
  b.append('int',$('ap-int').value);
  b.append('sym',$('ap-sym').value);
  b.append('cmt',$('ap-cmt').value);
  b.append('lat',$('ap-lat').value);
  b.append('lon',$('ap-lon').value);
  fetch('/api/aprs',{
    method:'POST',body:b
  }).
  then(function(r){
    msg(r.ok?'ap-saved':'ap-bad');
    apLoad(false);
  }).
  catch(function(){
    msg('ap-bad');
  });
}
function apNow(){
  fetch('/api/aprs-now',{
    method:'POST'
  }).
  then(function(){
    msg('ap-sent');
    setTimeout(function(){
      apLoad(false);
    },
    6000);
    setTimeout(function(){
      apLoad(false);
    },
    15000);
  });
}
function apGeo(){
  ['ap-geo-ok','ap-geo-no'].forEach(function(x){
    $(x).style.display='none';
  });
  if(!navigator.geolocation||!window.isSecureContext){
    $('ap-geo-no').style.display='';
    return;
  }
  $('ap-geo-wait').style.display='';
  navigator.geolocation.getCurrentPosition(function(p){
    $('ap-geo-wait').style.display='none';
    $('ap-lat').value=p.coords.latitude.toFixed(5);
    $('ap-lon').value=p.coords.longitude.toFixed(5);
    $('ap-geo-ok').style.display='';
  },
  function(){
    $('ap-geo-wait').style.display='none';
    $('ap-geo-no').style.display='';
  },
  {
    enableHighAccuracy:true,timeout:15000
  });
}
apLoad(true);
setInterval(function(){
  apLoad(false);
},
10000);
