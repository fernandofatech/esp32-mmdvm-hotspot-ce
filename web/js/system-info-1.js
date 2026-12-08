var _tsd={
};
function sortTaskTable(th,col,type){
  var dir=_tsd[col]==='asc'?'desc':'asc';
  _tsd={
  };
  _tsd[col]=dir;
  var tbody=document.getElementById('tasks-table').querySelector('tbody');
  var rows=Array.from(tbody.querySelectorAll('tr'));
  function toB(s){
    var m=s.match(/([\d.]+)\s*(KB|B)/);
    if(!m)return 0;
    return m[2]==='KB'?parseFloat(m[1])*1024:parseFloat(m[1]);
  }
  rows.sort(function(a,b){
    var av=a.cells[col].textContent.trim();
    var bv=b.cells[col].textContent.trim();
    if(type==='num'){
      av=parseFloat(av)||0;
      bv=parseFloat(bv)||0;
    } else if(type==='bytes'){
      av=toB(av);
      bv=toB(bv);
    }
    if(av<bv)return dir==='asc'?-1:1;
    if(av>bv)return dir==='asc'?1:-1;
    return 0;
  });
  rows.forEach(function(r){
    tbody.appendChild(r);
  });
  document.getElementById('tasks-table').querySelectorAll('th .si').forEach(function(s,i){
    s.textContent=i===col?(dir==='asc'?' ▲':' ▼'):'';
  });
}
