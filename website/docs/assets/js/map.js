// Community map: hotspots in use, from GET /v1/map on hotspot.moretes.com.
// Runs only on pages with #ce-map-app; Leaflet is loaded from unpkg (with SRI) on those pages only.
// Hooked to Material's document$, so it would also work with instant navigation.
(function () {
  'use strict';

  var LEAFLET_JS = 'https://unpkg.com/leaflet@1.9.4/dist/leaflet.js';
  var LEAFLET_JS_SRI = 'sha256-20nQCchB9co0qIjJZRGuk2/Z9VM+kNiyxNV1lvTlZBo=';
  var LEAFLET_CSS = 'https://unpkg.com/leaflet@1.9.4/dist/leaflet.css';
  var LEAFLET_CSS_SRI = 'sha256-p4NxAoJBhIIN+hmNHrzRCf9tD/miZyoHS5obTRR9BMY=';
  var API_HOST = 'hotspot.moretes.com';
  var REFRESH_MS = 5 * 60 * 1000;
  // OpenStreetMap tiles (no key needed); in dark mode the tile layer is inverted by CSS (.ce-map--dark)
  var TILES = 'https://tile.openstreetmap.org/{z}/{x}/{y}.png';
  var ATTRIBUTION = '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors';

  var leafletPromise = null;
  var current = null; // {root, map, tiles, layer, timer, observer}

  function apiUrl() {
    return location.hostname === API_HOST ? '/v1/map' : 'https://' + API_HOST + '/v1/map';
  }

  function loadLeaflet() {
    if (window.L) return Promise.resolve(window.L);
    if (leafletPromise) return leafletPromise;
    leafletPromise = new Promise(function (resolve, reject) {
      var css = document.createElement('link');
      css.rel = 'stylesheet';
      css.href = LEAFLET_CSS;
      css.integrity = LEAFLET_CSS_SRI;
      css.crossOrigin = 'anonymous';
      document.head.appendChild(css);
      var js = document.createElement('script');
      js.src = LEAFLET_JS;
      js.integrity = LEAFLET_JS_SRI;
      js.crossOrigin = 'anonymous';
      js.onload = function () { resolve(window.L); };
      js.onerror = function () { leafletPromise = null; reject(new Error('Leaflet did not load')); };
      document.head.appendChild(js);
    });
    return leafletPromise;
  }

  function esc(s) {
    return String(s).replace(/[&<>"']/g, function (c) {
      return { '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c];
    });
  }

  function lang() { return document.documentElement.lang || 'en'; }

  function fmt(n) {
    var v = Number(n);
    return isFinite(v) ? v.toLocaleString(lang()) : '…';
  }

  function word(root, key) { return root.getAttribute('data-' + key) || key; }

  function plural(root, n) {
    return (n === 1 ? word(root, 'hotspot') : word(root, 'hotspots')).replace('{n}', fmt(n));
  }

  function flag(cc) {
    if (!/^[A-Za-z]{2}$/.test(cc)) return '';
    var up = cc.toUpperCase();
    return String.fromCodePoint(0x1F1E6 + up.charCodeAt(0) - 65, 0x1F1E6 + up.charCodeAt(1) - 65);
  }

  function countryName(cc) {
    try {
      var dn = new Intl.DisplayNames([lang()], { type: 'region' });
      return dn.of(cc.toUpperCase()) || cc;
    } catch (e) { return cc; }
  }

  function isDark() { return document.body.getAttribute('data-md-color-scheme') === 'slate'; }

  function setStatus(root, text, error) {
    var el = root.querySelector('.ce-map-status');
    if (!el) return;
    el.textContent = text;
    el.classList.toggle('is-error', !!error);
  }

  function fillStats(root, totals) {
    root.querySelectorAll('[data-stat]').forEach(function (el) {
      var k = el.getAttribute('data-stat');
      el.textContent = totals && totals[k] != null ? fmt(totals[k]) : '…';
    });
  }

  function fillList(root, key, obj) {
    var box = root.querySelector('[data-list="' + key + '"]');
    if (!box) return;
    box.textContent = '';
    var entries = Object.keys(obj || {}).map(function (k) { return [k, Number(obj[k]) || 0]; })
      .filter(function (e) { return e[1] > 0; })
      .sort(function (a, b) { return b[1] - a[1] || (a[0] < b[0] ? -1 : 1); })
      .slice(0, 10);
    if (!entries.length) {
      var p = document.createElement('p');
      p.className = 'ce-bars__empty';
      p.textContent = word(root, 'empty');
      box.appendChild(p);
      return;
    }
    var max = entries[0][1];
    var ol = document.createElement('ol');
    entries.forEach(function (e) {
      var name = e[0];
      if (key === 'countries') {
        var f = flag(name);
        name = (f ? f + ' ' : '') + countryName(name);
      }
      if (key === 'firmwares') name = root.getAttribute('data-fw-' + name) || name;
      var li = document.createElement('li');
      var row = document.createElement('div');
      row.className = 'ce-bar__row';
      var n = document.createElement('span');
      n.className = 'ce-bar__name';
      n.textContent = name;
      n.title = name;
      var c = document.createElement('span');
      c.className = 'ce-bar__count';
      c.textContent = fmt(e[1]);
      row.appendChild(n);
      row.appendChild(c);
      var track = document.createElement('div');
      track.className = 'ce-bar__track';
      var fill = document.createElement('div');
      fill.className = 'ce-bar__fill';
      fill.style.width = Math.max(4, Math.round(100 * e[1] / max)) + '%';
      track.appendChild(fill);
      li.appendChild(row);
      li.appendChild(track);
      ol.appendChild(li);
    });
    box.appendChild(ol);
  }

  // Installs (orange) and updates (green) per day, last 60 days: one stacked bar per day
  function fillDaily(root, days) {
    var box = root.querySelector('[data-daily]');
    if (!box) return;
    box.textContent = '';
    days = Array.isArray(days) ? days : [];
    var max = 0;
    days.forEach(function (d) { max = Math.max(max, (Number(d.i) || 0) + (Number(d.u) || 0)); });
    if (!max) {
      var p = document.createElement('p');
      p.className = 'ce-bars__empty';
      p.textContent = word(root, 'empty');
      box.appendChild(p);
      return;
    }
    var row = document.createElement('div');
    row.className = 'ce-daily';
    days.forEach(function (d) {
      var i = Number(d.i) || 0, u = Number(d.u) || 0;
      var col = document.createElement('div');
      col.className = 'ce-daily__day';
      col.title = new Date(d.d + 'T12:00:00Z').toLocaleDateString(lang(), { day: 'numeric', month: 'short' }) + ': ' +
        word(root, 'installs').replace('{n}', fmt(i)) + ', ' + word(root, 'updates').replace('{n}', fmt(u));
      if (u) { var b = document.createElement('span'); b.className = 'ce-daily__u'; b.style.height = (100 * u / max) + '%'; col.appendChild(b); }
      if (i) { var a = document.createElement('span'); a.className = 'ce-daily__i'; a.style.height = (100 * i / max) + '%'; col.appendChild(a); }
      row.appendChild(col);
    });
    box.appendChild(row);
  }

  function drawPoints(L, state, points) {
    var root = state.root;
    state.layer.clearLayers();
    var bounds = [];
    (points || []).forEach(function (p) {
      var lat = Number(p.lat), lon = Number(p.lon), n = Math.max(1, Number(p.n) || 1);
      if (!isFinite(lat) || !isFinite(lon)) return;
      var calls = Array.isArray(p.calls) ? p.calls.filter(function (c) { return typeof c === 'string' && c; }) : [];
      var named = calls.length > 0;
      var marker = L.circleMarker([lat, lon], {
        radius: Math.min(26, 5 + 3.2 * Math.sqrt(n)),
        color: isDark() ? '#0a1a2f' : '#ffffff',
        weight: 1.5,
        fillColor: named ? '#2fbf71' : '#f08c00',
        fillOpacity: 0.85,
      });
      var html = '<strong>' + esc(plural(root, n)) + '</strong>';
      // Anonymous hotspots: one dot per city of the internet connection (the country centre if the city is unknown)
      if (!named && typeof p.cc === 'string' && /^[A-Za-z]{2}$/.test(p.cc)) {
        var place = typeof p.city === 'string' && p.city ? p.city + ', ' + countryName(p.cc) : countryName(p.cc);
        html = '<strong>' + esc((flag(p.cc) ? flag(p.cc) + ' ' : '') + place) + '</strong>' + esc(plural(root, n));
      }
      if (named) html += '<span class="ce-calls">' + calls.map(esc).join(', ') + '</span>';
      marker.bindPopup(html);
      marker.addTo(state.layer);
      bounds.push([lat, lon]);
    });
    if (!state.fitted && bounds.length) {
      state.map.fitBounds(bounds, { padding: [30, 30], maxZoom: 6 });
      state.fitted = true;
    }
  }

  function refresh(L, state) {
    var root = state.root;
    fetch(apiUrl(), { headers: { Accept: 'application/json' }, cache: 'no-store' })
      .then(function (r) { if (!r.ok) throw new Error('HTTP ' + r.status); return r.json(); })
      .then(function (d) {
        if (!document.body.contains(root)) return;
        fillStats(root, d.totals || {});
        ['firmwares', 'versions', 'countries', 'cities', 'isps', 'boards', 'modes', 'networks', 'installs_by_version',
          'updates_by_version', 'installs_by_country', 'installs_by_isp'].forEach(function (k) { fillList(root, k, d[k]); });
        fillDaily(root, d.daily);
        if (L && state.map) drawPoints(L, state, d.points);
        var when = d.updated ? new Date(d.updated) : null;
        setStatus(root, word(root, 'updated').replace('{t}',
          when && !isNaN(when) ? when.toLocaleString(lang(), { dateStyle: 'medium', timeStyle: 'short' }) : '…'));
      })
      .catch(function () {
        if (!document.body.contains(root)) return;
        setStatus(root, word(root, 'unavailable'), true);
      });
  }

  function stop() {
    if (!current) return;
    clearInterval(current.timer);
    if (current.observer) current.observer.disconnect();
    if (current.map) current.map.remove();
    current = null;
  }

  function start() {
    var root = document.getElementById('ce-map-app');
    if (current && current.root === root) return;
    stop();
    if (!root) return;
    var state = { root: root, map: null, tiles: null, layer: null, timer: null, observer: null, fitted: false };
    current = state;
    setStatus(root, word(root, 'loading'));
    loadLeaflet().then(function (L) {
      if (current !== state) return;
      var el = root.querySelector('#ce-map');
      state.map = L.map(el, { worldCopyJump: true, scrollWheelZoom: false, minZoom: 1 }).setView([20, 0], 2);
      el.classList.toggle('ce-map--dark', isDark());
      state.tiles = L.tileLayer(TILES, { attribution: ATTRIBUTION, maxZoom: 10 }).addTo(state.map);
      state.layer = L.layerGroup().addTo(state.map);
      state.map.on('focus', function () { state.map.scrollWheelZoom.enable(); });
      state.map.on('blur', function () { state.map.scrollWheelZoom.disable(); });
      // Follow the light/dark switch of the site
      state.observer = new MutationObserver(function () {
        el.classList.toggle('ce-map--dark', isDark());
        state.layer.eachLayer(function (m) { m.setStyle({ color: isDark() ? '#0a1a2f' : '#ffffff' }); });
      });
      state.observer.observe(document.body, { attributes: true, attributeFilter: ['data-md-color-scheme'] });
      refresh(L, state);
    }).catch(function () {
      // No map library (offline or blocked): still show the numbers
      if (current === state) refresh(null, state);
    });
    state.timer = setInterval(function () {
      if (!document.body.contains(root)) { stop(); return; }
      refresh(window.L || null, state);
    }, REFRESH_MS);
  }

  if (window.document$ && typeof window.document$.subscribe === 'function') {
    window.document$.subscribe(start);
  } else if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', start);
  } else {
    start();
  }
})();
