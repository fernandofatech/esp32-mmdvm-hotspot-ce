// /live: who is talking now, on a world map (TV, tablet, phone or an OBS overlay).
// One small JSON poll (/api/live): every 1.5 s during a call, every 3 s when idle, none while the tab is hidden.
// The map is drawn once; a call only moves the camera (viewBox, ~1 s of animation frames) and swaps a few SVG
// attributes. Rings and the moving dot are CSS/SMIL animations (transform and opacity only).
(function () {
  'use strict';
  var NS = 'http://www.w3.org/2000/svg', W = window.WORLD_MAP, S = W.s;
  var q = new URLSearchParams(location.search);
  var $ = function (id) { return document.getElementById(id); };
  var body = document.body, svg = $('map');
  var view = q.get('view'); if (view) body.classList.add('v-' + view);
  if (q.get('bg') === 'clear') body.classList.add('clear');
  var hideMe = q.has('hideme');
  var calm = matchMedia('(prefers-reduced-motion: reduce)').matches;

  // ---------- map ----------
  function el(tag, attrs, parent) {
    var e = document.createElementNS(NS, tag);
    for (var k in attrs) e.setAttribute(k, attrs[k]);
    if (parent) parent.appendChild(e);
    return e;
  }
  var land = el('g', {}, svg);
  var g = '';                                     // graticule every 30 degrees
  for (var lo = -180; lo <= 180; lo += 30) g += 'M' + lo * S + ' -420V290';
  for (var la = -30; la <= 60; la += 30) g += 'M-900 ' + (-la * S) + 'H900';
  el('path', { id: 'grat', d: g }, land);
  var all = ''; for (var iso in W.c) all += W.c[iso];
  var landP = el('path', { id: 'land', d: all }, land);   // every country: their outlines are the borders
  el('use', { href: '#land', x: -1800 }, land);  // copies left and right: arcs across the date line
  el('use', { href: '#land', x: 1800 }, land);
  var hl = el('g', { id: 'hl' }, land);          // the country on the air, lit up
  var hlP = el('path', { id: 'hlp' }, hl);
  el('use', { href: '#hlp', x: -1800 }, hl); el('use', { href: '#hlp', x: 1800 }, hl);
  // Box of a country for the camera: its main pieces, moved next to x (arcs use unwrapped longitudes).
  // Small pieces far away (Hawaii for the US, French Guiana for France) are left out, or the camera would
  // zoom out over half the world; Alaska is big enough to stay in.
  function countryBox(iso, x) {
    var d = W.c[iso]; if (!d) return null;
    var polys = [], re = /M(-?\d+) ?(-?\d+)l([^z]*)z/g, m, big = 0, box = null;
    while ((m = re.exec(d))) {
      var px = +m[1], py = +m[2], n = m[3].match(/-?\d+/g) || [], a = 0, b = [px, py, px, py];
      for (var i = 0; i + 1 < n.length; i += 2) {
        var nx = px + +n[i], ny = py + +n[i + 1];
        a += px * ny - nx * py; px = nx; py = ny;
        if (px < b[0]) b[0] = px; if (py < b[1]) b[1] = py; if (px > b[2]) b[2] = px; if (py > b[3]) b[3] = py;
      }
      a = Math.abs(a) / 2; if (a > big) big = a; polys.push([a, b]);
    }
    polys.forEach(function (p) {
      if (p[0] < big * 0.2) return;
      var b = p[1], k = Math.round((x - (b[0] + b[2]) / 2) / 1800) * 1800;
      box = box ? [Math.min(box[0], b[0] + k), Math.min(box[1], b[1]), Math.max(box[2], b[2] + k), Math.max(box[3], b[3])]
                : [b[0] + k, b[1], b[2] + k, b[3]];
    });
    return box;
  }
  var HD = null, lit = null;                     // sharper map, once it has arrived (see loadHd)
  function light(country) {
    lit = country;
    var iso = window.countryISO && countryISO[country], hd = HD && iso && HD.c[iso], d = hd || (iso && W.c[iso]);
    if (!d) { hl.classList.remove('on'); return; }
    hlP.setAttribute('d', d);
    if (hd) hlP.setAttribute('transform', 'scale(' + 1 / HD.f + ')'); else hlP.removeAttribute('transform');
    hl.classList.add('on');
  }
  // Sharper map (Natural Earth 50m, ~10x the embedded 110m): coastlines and borders stay crisp when the
  // camera zooms into one country. Too big for the firmware, so only the viewer's browser fetches it, from
  // the jsDelivr CDN, after the embedded map is already on screen. Offline, blocked or an old browser: the
  // embedded map simply stays. ?lowres skips it. The camera keeps using the small map (same boxes).
  var HD_URL = 'https://cdn.jsdelivr.net/gh/fernandofatech/esp32-mmdvm-hotspot-ce@main/web/map/worldmap_hd.json.gz';
  function loadHd() {
    fetch(HD_URL).then(function (r) { if (!r.ok) throw r.status; return r.arrayBuffer(); }).then(function (buf) {
      var b = new Uint8Array(buf);
      if (b[0] !== 0x1f || b[1] !== 0x8b) return JSON.parse(new TextDecoder().decode(b));   // already unpacked
      return new Response(new Blob([buf]).stream().pipeThrough(new DecompressionStream('gzip'))).json();
    }).then(function (h) {
      if (!h || !h.c || !h.f) return;
      var a = ''; for (var k in h.c) a += h.c[k];
      HD = h;
      landP.setAttribute('d', a);
      landP.setAttribute('transform', 'scale(' + 1 / h.f + ')');
      if (lit !== null) light(lit);
    }).catch(function () {});
  }
  if (window.fetch && window.DecompressionStream && !q.has('lowres')) setTimeout(loadHd, 1200);
  var seenG = el('g', {}, svg);
  var arcGlow = el('path', { id: 'arcGlow', 'class': 'arc' }, svg);
  var arcLine = el('path', { id: 'arcLine', 'class': 'arc' }, svg);
  var pkt = el('circle', { id: 'pkt', r: 0 }, svg);
  var motion = el('animateMotion', { dur: '1.8s', repeatCount: 'indefinite', rotate: 'auto' }, pkt);
  el('mpath', { href: '#arcLine' }, motion);
  function marker(id) {
    var m = el('g', { id: id, style: 'display:none' }, svg);
    var a = el('circle', { 'class': 'ring' }, m), b = el('circle', { 'class': 'ring b' }, m), d = el('circle', { 'class': 'dot' }, m);
    return { g: m, parts: [a, b, d] };
  }
  var meM = marker('me'), callerM = marker('caller');
  var distT = el('text', { id: 'distT', 'text-anchor': 'middle', style: 'display:none' }, svg);

  // ---------- camera ----------
  var cur = [-900, -420, 1800, 710], from = null, to = null, t0 = 0, raf = 0;
  function aspect() { return Math.max(0.3, (svg.clientWidth || innerWidth) / Math.max(1, svg.clientHeight || innerHeight)); }
  function free() {                               // the part of the map not covered by the bar, the card and the list
    var r = svg.getBoundingClientRect(), L = r.width * .03, T = 0, R = r.width * .97, B = r.height;
    function rect(id) { var e = $(id), b = e && e.getBoundingClientRect(); return b && b.width && b.height ? b : null; }
    var t = rect('top'), sd = rect('side'), cd = rect('card');
    if (t && t.bottom > r.top) T = t.bottom - r.top;
    if (sd && sd.left > r.left + r.width * .4 && sd.top < r.bottom) R = sd.left - r.left - 12;
    if (cd && cd.top < r.bottom && cd.bottom > r.top) B = cd.top - r.top - 12;
    if (R - L < r.width * .35) R = r.width * .97;
    if (B - T < r.height * .3) B = r.height;
    return { L: L, T: T, R: R, B: B, W: r.width || innerWidth, H: r.height || innerHeight };
  }
  function fit(box) {                              // [minx, miny, maxx, maxy] in map units -> viewBox that shows it in the free area
    var f = free(), bw = Math.max((box[2] - box[0]) * 1.15, 50 * S), bh = Math.max((box[3] - box[1]) * 1.25, 26 * S);
    var k = Math.min((f.R - f.L) / bw, (f.B - f.T) / bh), cx = (box[0] + box[2]) / 2, cy = (box[1] + box[3]) / 2;
    return [cx - (f.L + f.R) / 2 / k, cy - (f.T + f.B) / 2 / k, f.W / k, f.H / k];
  }
  function world() {                               // whole map, filling the screen height, centred on the own station
    var a = aspect(), h = 700, w = Math.max(h * a, 1500); h = w / a;
    var cx = me ? me.lon * S : 0;
    return [cx - w / 2, -60 - h / 2, w, h];
  }
  function goTo(vb) {
    if (!vb.every(isFinite)) return;              // map hidden (?view=card): nothing to move
    from = cur.slice(); to = vb; t0 = performance.now();
    if (calm) { cur = to; apply(); return; }
    if (!raf) raf = requestAnimationFrame(step);
  }
  function step(now) {
    var k = Math.min(1, (now - t0) / 1100), e = k < .5 ? 4 * k * k * k : 1 - Math.pow(-2 * k + 2, 3) / 2;
    for (var i = 0; i < 4; i++) cur[i] = from[i] + (to[i] - from[i]) * e;
    apply();
    raf = k < 1 ? requestAnimationFrame(step) : 0;
  }
  function apply() {
    svg.setAttribute('viewBox', cur.join(' '));
    var r = cur[2] / 260;                          // markers keep the same size on screen at any zoom
    meM.parts[2].setAttribute('r', r); meM.parts[0].setAttribute('r', r); meM.parts[1].setAttribute('r', r);
    callerM.parts[2].setAttribute('r', r * 1.15); callerM.parts[0].setAttribute('r', r); callerM.parts[1].setAttribute('r', r);
    pkt.setAttribute('r', arcLine.getAttribute('d') ? r * 0.8 : 0);
    arcLine.style.strokeWidth = r * 0.38; arcGlow.style.strokeWidth = r * 1.5;
    distT.style.fontSize = (r * 3.2) + 'px'; distT.setAttribute('dy', -r * 1.6);
    var dots = seenG.childNodes;
    for (var i = 0; i < dots.length; i++) dots[i].setAttribute('r', r * 0.55);
  }
  addEventListener('resize', function () { goTo(lastBox ? fit(lastBox) : world()); });

  // ---------- geometry ----------
  function xy(lat, lon) { return [lon * S, -lat * S]; }
  function arcPoints(a, b) {                       // great circle, longitudes unwrapped so it never jumps
    var R = Math.PI / 180, p1 = [a.lat * R, a.lon * R], p2 = [b.lat * R, b.lon * R];
    var d = 2 * Math.asin(Math.sqrt(Math.pow(Math.sin((p2[0] - p1[0]) / 2), 2) +
            Math.cos(p1[0]) * Math.cos(p2[0]) * Math.pow(Math.sin((p2[1] - p1[1]) / 2), 2)));
    var pts = [], prev = null;
    for (var i = 0; i <= 48; i++) {
      var f = i / 48, lat, lon;
      if (d < 1e-4) { lat = a.lat; lon = a.lon; } else {
        var A = Math.sin((1 - f) * d) / Math.sin(d), B = Math.sin(f * d) / Math.sin(d);
        var x = A * Math.cos(p1[0]) * Math.cos(p1[1]) + B * Math.cos(p2[0]) * Math.cos(p2[1]);
        var y = A * Math.cos(p1[0]) * Math.sin(p1[1]) + B * Math.cos(p2[0]) * Math.sin(p2[1]);
        var z = A * Math.sin(p1[0]) + B * Math.sin(p2[0]);
        lat = Math.atan2(z, Math.sqrt(x * x + y * y)) / R; lon = Math.atan2(y, x) / R;
      }
      if (prev !== null) while (lon - prev > 180) lon -= 360;
      if (prev !== null) while (prev - lon > 180) lon += 360;
      prev = lon; pts.push(xy(lat, lon));
    }
    return pts;
  }

  // ---------- page state ----------
  var lastKey = '', start = 0, lastBox = null, me = null, active = false, sound = localStorage.getItem('liveSound') === '1';
  function esc(s) { return String(s == null ? '' : s).replace(/[&<>"']/g, function (c) { return '&#' + c.charCodeAt(0) + ';'; }); }
  function set(id, html) { var e = $(id); if (e.innerHTML !== html) e.innerHTML = html; }
  function uniq(a) {                              // RadioID sometimes repeats the country in the city or state field
    var seen = {}; return a.filter(function (x) { var k = String(x || '').trim().toLowerCase(); if (!k || seen[k]) return false; seen[k] = 1; return true; });
  }
  function km(a, b) {                              // great-circle distance, km (caller = centre of the country: approximate)
    var R = Math.PI / 180, x = Math.sin((b.lat - a.lat) * R / 2), y = Math.sin((b.lon - a.lon) * R / 2);
    return 12742 * Math.asin(Math.sqrt(x * x + Math.cos(a.lat * R) * Math.cos(b.lat * R) * y * y));
  }
  function kmTxt(d) { return '~' + (d >= 100 ? Math.round(d / 100) * 100 : Math.round(d)).toLocaleString() + ' km'; }
  function mmss(s) { return Math.floor(s / 60) + ':' + (s % 60 < 10 ? '0' : '') + s % 60; }
  function ago(s) {
    if (s < 60) return s + ' <span>s ago</span>';
    if (s < 3600) return Math.floor(s / 60) + ' <span>min ago</span>';
    if (s < 86400) return Math.floor(s / 3600) + ' <span>h ago</span>';
    return Math.floor(s / 86400) + ' <span>d ago</span>';
  }
  function tgHtml(x) {
    if (!x.tg) return '';
    if (!x.group) return '<span class="lbl">Private call</span><b>' + esc(x.tg) + '</b>';
    return '<span class="lbl">Talkgroup</span><b>' + esc(x.tg) + '</b>' + (x.tgname ? ' <span>' + esc(x.tgname) + '</span>' : '');
  }
  function place(m, p) { placeAt(m, p ? xy(p.lat, p.lon) : null); }
  function placeAt(m, c) {                         // c in map units (an arc end may sit on a copy of the map)
    if (!c) { m.g.style.display = 'none'; return; }
    m.g.style.display = '';
    for (var i = 0; i < 3; i++) { m.parts[i].setAttribute('cx', c[0]); m.parts[i].setAttribute('cy', c[1]); }
  }
  function chime() {                               // two short tones when a call starts (off by default)
    try {
      var A = window.AudioContext || window.webkitAudioContext, ac = chime.ac || (chime.ac = new A());
      [660, 880].forEach(function (f, i) {
        var o = ac.createOscillator(), v = ac.createGain(), t = ac.currentTime + i * .12;
        o.frequency.value = f; v.gain.setValueAtTime(.0001, t); v.gain.exponentialRampToValueAtTime(.12, t + .02);
        v.gain.exponentialRampToValueAtTime(.0001, t + .11); o.connect(v); v.connect(ac.destination); o.start(t); o.stop(t + .12);
      });
    } catch (e) { }
  }

  function showCall(d, c) {
    var key = c.id + '/' + c.tg, isNew = key !== lastKey;
    body.classList.add('oncall'); body.classList.toggle('rf', !!c.rf);
    set('chip', c.rf ? '<span>RF</span>' : '<span>Network</span>');
    var f = window.countryFlag ? countryFlag(c.country || '') : '';
    set('call', (f ? '<span id="flag">' + f + '</span>' : '') + esc(c.callsign || c.id));
    set('name', esc(c.name || ''));
    set('loc', esc(uniq([c.city, c.state, c.country]).join(', ')));
    set('tg', tgHtml(c));
    $('slotw').style.display = c.slot ? '' : 'none'; set('slot', esc(c.slot || ''));
    var far = c.lat != null && me && !c.rf ? km({ lat: c.lat, lon: c.lon }, me) : 0;
    $('distw').style.display = far >= 50 ? '' : 'none'; set('dist', far >= 50 ? kmTxt(far) : '');
    set('alias', c.alias && c.alias !== c.callsign ? '<span class="lbl">Talker alias</span>' + esc(c.alias) : '');
    var hose = $('hose'), htg = d.net === 'BrandMeister' && c.group && Number(c.tg) > 90 ? Number(c.tg) : 0;
    if (htg) {                                     // Hoseline refuses TG 90 and below
      var hu = 'https://hose.brandmeister.network/?subscribe=' + htg;
      if (hose.getAttribute('href') !== hu) hose.setAttribute('href', hu);
      hose.style.display = '';
    } else hose.style.display = 'none';
    $('wait').style.display = 'none'; $('callbox').style.display = '';
    if (!isNew) return;
    lastKey = key; start = Date.now() - (d.elapsed || 0) * 1000;
    var card = $('card'); card.classList.add('in'); card.classList.remove('idle');
    void card.offsetWidth; card.classList.remove('in');
    if (sound) chime();
    var p = c.lat != null ? { lat: c.lat, lon: c.lon } : null;
    place(callerM, c.rf ? null : p);
    light(c.country || '');
    if (p && me && !c.rf) {
      var pts = arcPoints(p, me), dd = 'M' + pts.map(function (v) { return v[0].toFixed(1) + ' ' + v[1].toFixed(1); }).join('L');
      arcGlow.setAttribute('d', dd); arcLine.setAttribute('d', dd);
      placeAt(callerM, pts[0]); placeAt(meM, pts[pts.length - 1]);
      var mid = pts[24], d0 = km(p, me);
      if (d0 >= 50) { distT.textContent = kmTxt(d0); distT.setAttribute('x', mid[0]); distT.setAttribute('y', mid[1]); distT.style.display = ''; }
      else distT.style.display = 'none';
      var len = arcLine.getTotalLength();
      arcLine.style.transition = 'none'; arcLine.style.strokeDasharray = len; arcLine.style.strokeDashoffset = len;
      void arcLine.getBoundingClientRect(); arcLine.style.transition = ''; arcLine.style.strokeDashoffset = 0;
      var xs = pts.map(function (v) { return v[0]; }), ys = pts.map(function (v) { return v[1]; });
      lastBox = [Math.min.apply(0, xs), Math.min.apply(0, ys), Math.max.apply(0, xs), Math.max.apply(0, ys)];
      pkt.style.display = '';
    } else {
      arcGlow.removeAttribute('d'); arcLine.removeAttribute('d'); pkt.style.display = 'none'; distT.style.display = 'none';
      var at = c.rf ? me : p;
      lastBox = at ? [at.lon * S - 20 * S, -at.lat * S - 12 * S, at.lon * S + 20 * S, -at.lat * S + 12 * S] : null;
    }
    var cb = p && !c.rf && countryBox(window.countryISO && countryISO[c.country || ''], pts ? pts[0][0] : p.lon * S);
    if (cb && lastBox) lastBox = [Math.min(lastBox[0], cb[0]), Math.min(lastBox[1], cb[1]), Math.max(lastBox[2], cb[2]), Math.max(lastBox[3], cb[3])];
    goTo(lastBox ? fit(lastBox) : world());
  }

  function showIdle(d) {
    if (lastKey) {
      lastKey = ''; body.classList.remove('oncall', 'rf');
      arcGlow.removeAttribute('d'); arcLine.removeAttribute('d'); pkt.style.display = 'none'; distT.style.display = 'none';
      place(callerM, null); place(meM, me); light(''); lastBox = null; goTo(world()); $('card').classList.add('idle');
    }
    set('chip', '<span>Idle</span>');
    $('callbox').style.display = 'none'; $('wait').style.display = '';
    var h = (d.heard || [])[0];
    set('waitlast', h ? '<span>Last call</span>: <b>' + esc(h.callsign) + '</b> &middot; ' + ago(h.ago) : '');
  }

  function showList(d) {
    var hs = d.heard || [], html = '', dots = '';
    for (var i = 0; i < Math.min(hs.length, 8); i++) {
      var x = hs[i], f = window.countryFlag ? countryFlag(x.country || '') : '';
      html += '<div class="row' + (x.rf ? ' rf' : '') + '" data-k="' + esc(x.callsign + x.ago) + '"><span class="c">' + (f ? f + ' ' : '') + esc(x.callsign) +
        '</span><span class="t">' + (x.tg ? (x.group ? 'TG ' : '') + esc(x.tg) : '') + '</span><span class="a">' + ago(x.ago) + '</span>' +
        '<span class="n">' + esc(uniq([x.name, x.city || x.country]).join(', ')) + '</span>' +
        '<span class="d">' + (x.dur ? '&#9201; ' + mmss(x.dur) : '') + '</span></div>';
    }
    // rebuild the list only when somebody new shows up; otherwise just refresh the "ago" texts
    var sig = hs.slice(0, 8).map(function (x) { return x.callsign + '/' + x.tg + '/' + x.dur; }).join(',');
    if (sig !== showList.sig) { showList.sig = sig; $('list').innerHTML = html; }
    else { var rows = $('list').querySelectorAll('.a'); for (var j = 0; j < rows.length; j++) { var t = ago(hs[j].ago); if (rows[j].innerHTML !== t) rows[j].innerHTML = t; } }
    $('empty').style.display = hs.length ? 'none' : '';
    // dots of the last callers on the map, newer = brighter
    var have = {}, n = 0;
    while (seenG.firstChild) seenG.removeChild(seenG.firstChild);
    hs.forEach(function (x, k) {
      if (x.lat == null || have[x.lat + ',' + x.lon]) return;
      have[x.lat + ',' + x.lon] = 1; var c = xy(x.lat, x.lon);
      el('circle', { 'class': 'seen', cx: c[0], cy: c[1], r: cur[2] / 470, style: 'opacity:' + (0.7 - k * 0.05) }, seenG); n++;
    });
  }

  function show(d) {
    $('err').style.display = 'none';
    set('me1', esc(d.callsign || ''));
    set('grid', d.me && !hideMe ? esc(d.me.grid) : '');
    set('mode', esc(d.mode || '') + (d.net ? ' &middot; ' + esc(d.net) : ''));
    if (d.today) set('today', '<b>' + d.today.calls + '</b> <span>calls today</span> &middot; <b>' + Math.round(d.today.air / 60) + '</b> <span>min on air</span>');
    var m = d.me && !hideMe ? { lat: d.me.lat, lon: d.me.lon } : null;
    if (JSON.stringify(m) !== JSON.stringify(me)) { var first = !me; me = m; place(meM, me); if (first && !lastBox) goTo(world()); }
    active = !!(d.active && d.current);
    if (active) showCall(d, d.current); else showIdle(d);
    showList(d);
  }

  // ---------- polling ----------
  var timer = 0, busy = false;
  function poll() {
    timer = 0;
    if (document.hidden || busy) return;
    busy = true;
    var ac = new AbortController(), to = setTimeout(function () { ac.abort(); }, 6000);
    fetch('/api/live', { signal: ac.signal, cache: 'no-store' }).then(function (r) { if (!r.ok) throw 0; return r.json(); })
      .then(show).catch(function () { $('err').style.display = ''; })
      .then(function () { clearTimeout(to); busy = false; if (!timer) timer = setTimeout(poll, active ? 1500 : 3000); });
  }
  document.addEventListener('visibilitychange', function () {
    body.classList.toggle('paused', document.hidden);
    if (!document.hidden) { lock(); if (!timer) poll(); }
  });
  setInterval(function () {
    if (document.hidden) return;
    if (lastKey) set('dur', mmss(Math.floor((Date.now() - start) / 1000)));
    var n = new Date(); set('clock', (n.getHours() < 10 ? '0' : '') + n.getHours() + ':' + (n.getMinutes() < 10 ? '0' : '') + n.getMinutes());
  }, 500);

  // ---------- buttons ----------
  function lock() { try { if (navigator.wakeLock) navigator.wakeLock.request('screen').catch(function () { }); } catch (e) { } }
  $('bsound').classList.toggle('on', sound);
  $('bsound').onclick = function () { sound = !sound; localStorage.setItem('liveSound', sound ? '1' : '0'); this.classList.toggle('on', sound); if (sound) chime(); };
  $('bfs').onclick = function () {
    var d = document.documentElement;
    if (document.fullscreenElement) document.exitFullscreen(); else if (d.requestFullscreen) d.requestFullscreen().catch(function () { });
  };
  if (calm) body.classList.add('calm');
  goTo(world()); lock(); poll();
})();
