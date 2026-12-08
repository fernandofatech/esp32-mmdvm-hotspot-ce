document.getElementById('setup-callsign').addEventListener('input',function(){
  this.value=this.value.toUpperCase();
});
function saveSetup(){
  var cs=document.getElementById('setup-callsign').value.trim().toUpperCase();
  var id=document.getElementById('setup-dmrid').value.trim();
  var msg=document.getElementById('setup-msg');
  if(cs.length<3||cs.length>10){
    msg.style.color='#dc3545';
    msg.textContent='Callsign must be 3-10 characters.';
    return;
  }
  if(!id||parseInt(id)<1||parseInt(id)>9999999){
    msg.style.color='#dc3545';
    msg.textContent='Enter a valid DMR ID (1-7 digits).';
    return;
  }
  msg.style.color='var(--text-secondary)';
  msg.textContent='Saving...';
  var fd=new FormData();
  fd.append('callsign',cs);
  fd.append('dmrid',id);
  fd.append('ssid','0');
  fetch('/api/save-station',{
    method:'POST',body:fd
  }).
  then(function(r){
    return r.text();
  }).
  then(function(){
    msg.style.color='#28a745';
    msg.textContent='Saved! Reloading...';
    setTimeout(function(){
      location.reload();
    },
    1000);
  }).
  catch(function(){
    msg.style.color='#dc3545';
    msg.textContent='Save failed. Check connection.';
  });
}
