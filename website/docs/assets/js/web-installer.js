// Online installer: picks the ESP Web Tools manifest and configures the Community Edition over Web Serial.
(function () {
  const root = document.getElementById('wi');
  if (!root) return;
  const base = location.pathname.startsWith('/esp32-mmdvm-hotspot-ce/') ? '/esp32-mmdvm-hotspot-ce' : '';
  const $ = (id) => document.getElementById(id);
  const log = (t) => { const l = $('wi-log'); l.textContent += '\n' + t; l.scrollTop = l.scrollHeight; };

  const NOTES = {
    ce: 'This project. After installing, configure it in step 3.',
    bm: 'BrandMeister Edition: this project with DMR on BrandMeister only, the simplest and lightest. Wi-Fi, web page, online update and the services stay. Configure it in step 3.',
    original: 'The original firmware of PD2EMC & PD8JO, compiled by our CI from their latest source (only a file-name case fix so it builds on Linux).',
    stock: 'Writes the complete 16 MB image of the commercial TFT pocket hotspot as it is sold: bootloader, the seller\'s firmware and blank settings. Use it to go back to square one.',
  };
  let available = null;
  fetch(base + '/firmware/index.json').then((r) => r.json()).then((j) => { available = j; update(); }).catch(() => update());

  // Community Edition version: newest stable (default), newest beta, an older one (rollback) or the
  // build of the main branch. Words come from #wi-t in the page, so every language has its own.
  function word(k) { const t = $('wi-t'); return (t && t.dataset[k]) || k; }
  function fillVersions(board) {
    const sel = $('wi-ver');
    if (!sel) return;
    const keep = sel.value;
    sel.textContent = '';
    const add = (value, text) => { const o = document.createElement('option'); o.value = value; o.textContent = text; sel.appendChild(o); };
    const rel = (available && available.releases || []).filter((r) => r.boards.includes(board));
    if (available && available.stable && rel.some((r) => r.tag === available.stable))
      add('stable', available.stable + ' \u00b7 ' + word('stable') + ' (' + word('rec') + ')');
    if (available && available.beta && rel.some((r) => r.tag === available.beta))
      add('beta', available.beta + ' \u00b7 ' + word('beta'));
    rel.filter((r) => r.tag !== available.stable && r.tag !== available.beta)
      .forEach((r) => add('tag:' + r.tag, r.tag + ' \u00b7 ' + (r.beta ? word('beta') : word('stable')) + ' \u00b7 ' + r.date + ' (' + word('older') + ')'));
    add('dev', word('dev') + (available ? ' \u00b7 ' + available.version : ''));
    if ([...sel.options].some((o) => o.value === keep)) sel.value = keep;
  }

  function update() {
    const pick = document.querySelector('input[name=wi-fw]:checked').value;
    const bm = pick === 'bm';                       // BrandMeister Edition: the CE files of <board>-bm
    const fw = bm ? 'ce' : pick;
    const board = document.querySelector('input[name=wi-board]:checked').value + (bm ? '-bm' : '');
    const stockOnlyTft = fw === 'stock' && board !== 'tdisplay-s3';
    const bmOnlyTft = bm && board !== 'tdisplay-s3-bm';
    const wrap = $('wi-ver-wrap');
    if (wrap) wrap.style.display = fw === 'ce' ? '' : 'none';
    if (fw === 'ce') fillVersions(board);
    const ver = fw === 'ce' && $('wi-ver') ? $('wi-ver').value : 'dev';
    const mf = (fw === 'ce' ? '' : fw + '-') + board;
    let path = 'manifest-' + mf + '.json', shown = available ? available.version : '';
    if (ver === 'stable' || ver === 'beta') { path = 'manifest-' + ver + '-' + board + '.json'; shown = available[ver]; }
    else if (ver.startsWith('tag:')) { shown = ver.slice(4); path = 'releases/' + shown + '/manifest-' + board + '.json'; }
    const exists = !available || ver !== 'dev' || available.firmware.some((f) => f.manifest === 'manifest-' + mf + '.json');
    const btn = $('wi-button');
    btn.setAttribute('manifest', base + '/firmware/' + path);
    btn.style.display = (stockOnlyTft || bmOnlyTft || !exists) ? 'none' : '';
    $('wi-note').textContent = stockOnlyTft ? 'The factory image exists only for the TFT pocket hotspot.'
      : bmOnlyTft ? 'The BrandMeister Edition exists for the TFT pocket hotspot for now.'
      : !exists ? 'This combination is not available yet.' : NOTES[pick] + (shown && fw !== 'stock' ? '  Version: ' + shown : '');
  }
  if ($('wi-ver')) $('wi-ver').addEventListener('change', update);
  document.querySelectorAll('input[name=wi-fw], input[name=wi-board]').forEach((r) => r.addEventListener('change', update));

  // Networks and their usual port; the server stays editable
  const NETS = [
    ['', '(keep current)', '', ''],
    ['BrandMeister', 'BrandMeister', '2001.master.brandmeister.network', '62031'],
    ['TGIF', 'TGIF', 'tgif.network', '62031'],
    ['FreeDMR', 'FreeDMR (password passw0rd)', '', '62031'],
    ['ADN', 'ADN Systems (password passw0rd)', '', '62031'],
    ['DMR+', 'DMR+ IPSC2 (port 55555, password PASSWORD)', '', '55555'],
    ['SystemX', 'SystemX / FreeSTAR (password passw0rd)', 'dmr.freestar.network', '62031'],
    ['XLX', 'XLX reflector (port 62030)', '', '62030'],
  ];
  const sel = $('c-net');
  NETS.forEach(([v, label]) => { const o = document.createElement('option'); o.value = v; o.textContent = label; sel.appendChild(o); });
  sel.addEventListener('change', () => {
    const n = NETS.find((x) => x[0] === sel.value);
    if (!n || !n[0]) return;
    if (n[2]) $('c-server').value = n[2];
    $('c-port').value = n[3];
    const pw = { FreeDMR: 'passw0rd', ADN: 'passw0rd', 'DMR+': 'PASSWORD', SystemX: 'passw0rd', XLX: 'passw0rd' }[n[0]];
    if (pw) $('c-password').value = pw;
  });

  // ---- Web Serial ----
  let port = null, reader = null, buf = '';
  async function connect() {
    if (!('serial' in navigator)) { log('This browser has no Web Serial: use Chrome or Edge on a computer.'); throw new Error('no serial'); }
    if (port) return;
    port = await navigator.serial.requestPort();
    await port.open({ baudRate: 115200 });
    log('Connected.');
    const dec = new TextDecoderStream();
    port.readable.pipeTo(dec.writable).catch(() => {});
    reader = dec.readable.getReader();
    (async () => { try { for (;;) { const { value, done } = await reader.read(); if (done) break; buf += value; } } catch (e) {} })();
  }
  async function send(line, waitMs = 400, quiet = false) {
    const w = port.writable.getWriter();
    await w.write(new TextEncoder().encode(line + '\n'));
    w.releaseLock();
    await new Promise((r) => setTimeout(r, waitMs));
    const out = buf.split('\n').filter((l) => l.trim() && !l.startsWith('[')).join('\n');
    buf = '';
    log('> ' + (quiet ? line.replace(/^(set password|wifi add) .*/, '$1 ********') : line) + (out ? '\n' + out : ''));
    return out;
  }
  const q = (s) => (/[\s"]/.test(s) ? '"' + s.replace(/"/g, '') + '"' : s);
  const val = (id) => $(id).value.trim();

  $('wi-read').addEventListener('click', async () => {
    try {
      await connect(); buf = '';
      const keys = { callsign: 'c-callsign', id: 'c-id', essid: 'c-essid', cc: 'c-cc', rx: 'c-rx', tx: 'c-tx', server: 'c-server', port: 'c-port', options: 'c-options' };
      for (const [k, id] of Object.entries(keys)) {
        const out = await send('get ' + k, 300);
        const m = out.match(new RegExp('^' + k + ' = (.*)$', 'm'));
        if (m) $(id).value = m[1].trim();
      }
      for (const [k, id] of [['flip', 'c-flip'], ['single', 'c-single']]) {
        const m = (await send('get ' + k, 300)).match(/= (\d)/);
        if (m) $(id).checked = m[1] === '1';
      }
      await send('wifi list', 500);
    } catch (e) { log('Error: ' + e.message); }
  });

  $('wi-send').addEventListener('click', async () => {
    try {
      await connect(); buf = '';
      const sets = [['callsign', 'c-callsign'], ['id', 'c-id'], ['essid', 'c-essid'], ['cc', 'c-cc'], ['rx', 'c-rx'], ['tx', 'c-tx'],
                    ['server', 'c-server'], ['port', 'c-port'], ['options', 'c-options']];
      for (const [k, id] of sets) if (val(id)) await send('set ' + k + ' ' + q(val(id)));
      if (val('c-password')) await send('set password ' + q(val('c-password')), 400, true);
      await send('set flip ' + ($('c-flip').checked ? 1 : 0));
      await send('set single ' + ($('c-single').checked ? 1 : 0));
      for (const [s, p] of [['c-ssid1', 'c-pass1'], ['c-ssid2', 'c-pass2']])
        if (val(s)) await send('wifi add ' + q(val(s)) + (val(p) ? ' ' + q(val(p)) : ''), 600, true);
      await send('reboot', 300);
      log('Done. The hotspot restarts with the new settings.');
      try { reader.cancel(); await port.close(); } catch (e) {}
      port = null;
    } catch (e) { log('Error: ' + e.message); }
  });

  $('wi-diag').addEventListener('click', async () => {
    try { await connect(); buf = ''; await send('diag', 4000); } catch (e) { log('Error: ' + e.message); }
  });
  update();
})();
