/* Home page motion: hero map with live "calls", the screen carousel, counters,
   reveal on scroll and the overview video tabs. Runs only on pages that have
   .ce-home. No libraries. With prefers-reduced-motion everything is shown
   still: one map frame, the first screen, final numbers, no reveal. */
(function () {
  "use strict";

  function init() {
    var home = document.querySelector(".ce-home");
    if (!home || home.dataset.ready) return;
    home.dataset.ready = "1";
    var still = window.matchMedia && window.matchMedia("(prefers-reduced-motion: reduce)").matches;
    var hasIO = "IntersectionObserver" in window;

    /* ---- Reveal on scroll ---- */
    var reveal = home.querySelectorAll(".ce-reveal");
    if (!still && hasIO) {
      home.classList.add("ce-anim");
      var ro = new IntersectionObserver(function (entries) {
        entries.forEach(function (e) {
          if (e.isIntersecting) { e.target.classList.add("is-in"); ro.unobserve(e.target); }
        });
      }, { rootMargin: "0px 0px -8% 0px", threshold: 0.08 });
      reveal.forEach(function (el) { ro.observe(el); });
    }

    /* ---- Counters ---- */
    var nums = home.querySelectorAll("[data-count]");
    function count(el) {
      var end = parseInt(el.getAttribute("data-count"), 10) || 0;
      if (still) { el.textContent = end; return; }
      var t0 = null, dur = 1100;
      function step(t) {
        if (t0 === null) t0 = t;
        var p = Math.min(1, (t - t0) / dur);
        el.textContent = Math.round(end * (1 - Math.pow(1 - p, 3)));
        if (p < 1) requestAnimationFrame(step);
      }
      el.textContent = "0";
      requestAnimationFrame(step);
    }
    if (hasIO && !still) {
      var co = new IntersectionObserver(function (entries) {
        entries.forEach(function (e) { if (e.isIntersecting) { count(e.target); co.unobserve(e.target); } });
      }, { threshold: 0.6 });
      nums.forEach(function (el) { co.observe(el); });
    }

    /* ---- Screen carousel in the device mockup ---- */
    var screen = home.querySelector(".ce-dev__screen");
    if (screen) {
      var imgs = screen.querySelectorAll("img");
      var cap = home.querySelector(".ce-dev__cap [data-cap]");
      var dotsBox = home.querySelector(".ce-dev__dots");
      var dots = [];
      if (dotsBox) {
        imgs.forEach(function () { var d = document.createElement("i"); dotsBox.appendChild(d); dots.push(d); });
      }
      var cur = 0;
      function show(n) {
        imgs[cur].classList.remove("is-on"); if (dots[cur]) dots[cur].classList.remove("is-on");
        cur = n;
        imgs[cur].classList.add("is-on"); if (dots[cur]) dots[cur].classList.add("is-on");
        if (cap) cap.textContent = imgs[cur].getAttribute("data-cap") || "";
      }
      show(0);
      if (!still && imgs.length > 1) {
        var visible = true;
        if (hasIO) new IntersectionObserver(function (e) { visible = e[0].isIntersecting; }).observe(screen);
        setInterval(function () {
          if (visible && !document.hidden) show((cur + 1) % imgs.length);
        }, 3200);
      }
    }

    /* ---- Overview video tabs ---- */
    home.querySelectorAll(".ce-player").forEach(function (box) {
      var video = box.querySelector("video");
      var pcap = box.querySelector(".ce-player__cap");
      box.querySelectorAll(".ce-player__tabs button").forEach(function (b, i, all) {
        b.addEventListener("click", function () {
          if (b.getAttribute("aria-selected") === "true") return;
          all.forEach(function (o) { o.setAttribute("aria-selected", o === b ? "true" : "false"); });
          video.pause();
          video.setAttribute("poster", b.getAttribute("data-poster"));
          video.setAttribute("src", b.getAttribute("data-src"));
          video.load();
          if (pcap) pcap.textContent = b.getAttribute("data-cap") || "";
        });
      });
    });

    /* ---- Hero background: dotted world map with calls flying between stations ---- */
    var canvas = home.querySelector(".ce-hero2__bg");
    if (canvas && canvas.getContext) heroMap(canvas, still, hasIO);
  }

  /* 80 x 34 land mask, taken from the hotspot's own idle-screen map */
  var MASK = ["00001ffff00400040000", "00047efff00001018000", "00072c0ff000081ff800", "1fff9f87e00783fffffd",
    "dffffdc7081fffffffff", "1ffff1c6003fffffffff", "0c7ff1e00137ffffff08", "001ffdf0013fffffff18",
    "000ffff001ffffffff00", "000fffc000fe6ffffe00", "000fff0003bfeffff800", "0007ff0001e5ffffe900",
    "0003fe0001f0fffff000", "0001fc0003fffffff000", "0001e00007fff3fff000", "000060000ffffcffc000",
    "0000780007ffb8638000", "0000048007ffc0618000", "000001e007fff0000800", "000001f8013fe0032000",
    "000001f8003fc0026000", "000003ff001fc0015300", "000003ff801f800001c0", "000001ff001fc0000000",
    "000001ff001fd0000680", "000000ff001fa0001f80", "000000ff000f20003fe0", "000000fe000f00003fe0",
    "000000f8000e00003fe0", "000000f00000000021c0", "000000e0000000000001", "000000c0000000000002",
    "000000c0000000000000", "00000080000000000000"];
  var MW = 80, MH = 34;
  /* Stations, in mask cells: South America, North America, Europe, Africa, Asia, Oceania */
  var STATIONS = [[28, 23], [25, 19], [16, 8], [21, 10], [12, 6], [39, 5], [42, 7], [45, 4], [43, 21],
    [47, 14], [58, 14], [62, 9], [70, 9], [66, 17], [71, 27], [76, 28], [54, 6], [35, 11]];

  function land(x, y) {
    var row = MASK[y];
    if (!row) return false;
    var nib = parseInt(row.charAt(x >> 2), 16);
    return ((nib >> (3 - (x & 3))) & 1) === 1;
  }

  function heroMap(canvas, still, hasIO) {
    var ctx = canvas.getContext("2d");
    var base = document.createElement("canvas");
    var W = 0, H = 0, dpr = 1, cell = 8, ox = 0, oy = 0;
    var arcs = [], pulses = [], last = 0, running = false, visible = true;

    function pos(s) { return [ox + (s[0] + 0.5) * cell, oy + (s[1] + 0.5) * cell]; }

    function layout() {
      var r = canvas.getBoundingClientRect();
      if (!r.width) return;
      dpr = Math.min(window.devicePixelRatio || 1, 2);
      W = r.width; H = r.height;
      canvas.width = base.width = Math.round(W * dpr);
      canvas.height = base.height = Math.round(H * dpr);
      var narrow = W < 700;
      cell = Math.max(5, Math.min(narrow ? W / MW * 1.25 : W / MW * 0.95, H / MH * 1.05));
      ox = narrow ? (W - MW * cell) / 2 : W - MW * cell - W * 0.02;
      oy = (H - MH * cell) / 2 + (narrow ? H * 0.12 : 0);
      var b = base.getContext("2d");
      b.setTransform(dpr, 0, 0, dpr, 0, 0);
      b.clearRect(0, 0, W, H);
      var rad = Math.max(1.1, cell * 0.2);
      for (var y = 0; y < MH; y++) {
        for (var x = 0; x < MW; x++) {
          b.fillStyle = land(x, y) ? "rgba(120, 190, 205, 0.34)" : "rgba(255, 255, 255, 0.045)";
          b.beginPath();
          b.arc(ox + (x + 0.5) * cell, oy + (y + 0.5) * cell, land(x, y) ? rad : rad * 0.6, 0, 6.2832);
          b.fill();
        }
      }
    }

    function newArc(t) {
      var a = STATIONS[(Math.random() * STATIONS.length) | 0], b = a;
      while (b === a) b = STATIONS[(Math.random() * STATIONS.length) | 0];
      arcs.push({ a: pos(a), b: pos(b), t0: t, dur: 1800 + Math.random() * 1400 });
    }

    function curve(p, q, k) {
      var mx = (p[0] + q[0]) / 2, my = (p[1] + q[1]) / 2;
      var d = Math.hypot(q[0] - p[0], q[1] - p[1]);
      var cx = mx, cy = my - d * 0.32;
      var u = 1 - k;
      return [u * u * p[0] + 2 * u * k * cx + k * k * q[0], u * u * p[1] + 2 * u * k * cy + k * k * q[1], cx, cy];
    }

    function frame(t) {
      ctx.setTransform(1, 0, 0, 1, 0, 0);
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      ctx.drawImage(base, 0, 0);
      ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
      /* stations */
      STATIONS.forEach(function (s, i) {
        var p = pos(s), glow = 0.55 + 0.45 * Math.sin(t / 700 + i * 1.7);
        ctx.fillStyle = "rgba(255, 180, 84, " + (0.35 + 0.5 * glow) + ")";
        ctx.beginPath(); ctx.arc(p[0], p[1], Math.max(1.6, cell * 0.28), 0, 6.2832); ctx.fill();
      });
      /* arcs with a travelling packet */
      while (arcs.length < (W < 700 ? 3 : 5)) newArc(t - Math.random() * 800);
      arcs = arcs.filter(function (a) {
        var k = (t - a.t0) / a.dur;
        if (k >= 1.35) { pulses.push({ p: a.b, t0: t }); return false; }
        var head = Math.min(1, k), tail = Math.max(0, k - 0.45);
        var c = curve(a.a, a.b, 0);
        ctx.strokeStyle = "rgba(255, 180, 84, " + (0.55 * (1 - Math.max(0, k - 1) / 0.35)) + ")";
        ctx.lineWidth = 1.4;
        ctx.beginPath();
        for (var s = tail; s <= head + 1e-6; s += 0.04) {
          var q = curve(a.a, a.b, Math.min(s, head));
          if (s === tail) ctx.moveTo(q[0], q[1]); else ctx.lineTo(q[0], q[1]);
        }
        ctx.stroke();
        if (k < 1) {
          var h = curve(a.a, a.b, head);
          ctx.fillStyle = "#ffd08a";
          ctx.shadowColor = "#f08c00"; ctx.shadowBlur = 10;
          ctx.beginPath(); ctx.arc(h[0], h[1], 2.4, 0, 6.2832); ctx.fill();
          ctx.shadowBlur = 0;
        }
        return true;
      });
      /* arrival rings */
      pulses = pulses.filter(function (p) {
        var k = (t - p.t0) / 1100;
        if (k >= 1) return false;
        ctx.strokeStyle = "rgba(47, 191, 113, " + (0.8 * (1 - k)) + ")";
        ctx.lineWidth = 1.5;
        ctx.beginPath(); ctx.arc(p.p[0], p.p[1], 3 + k * cell * 2.2, 0, 6.2832); ctx.stroke();
        return true;
      });
    }

    function loop(t) {
      if (!running) return;
      if (t - last > 30) { frame(t); last = t; }
      requestAnimationFrame(loop);
    }
    function start() { if (!running && !still) { running = true; requestAnimationFrame(loop); } }
    function stop() { running = false; }

    layout();
    if (still) {
      for (var i = 0; i < 4; i++) newArc(-900 * i);
      frame(1000);
    } else {
      if (hasIO) {
        new IntersectionObserver(function (e) {
          visible = e[0].isIntersecting;
          if (visible && !document.hidden) start(); else stop();
        }).observe(canvas);
      } else start();
      document.addEventListener("visibilitychange", function () {
        if (document.hidden) stop(); else if (visible) start();
      });
    }
    var rt;
    window.addEventListener("resize", function () {
      clearTimeout(rt);
      rt = setTimeout(function () { layout(); arcs = []; pulses = []; if (still) frame(1000); }, 150);
    });
  }

  if (window.document$ && typeof window.document$.subscribe === "function") {
    window.document$.subscribe(init);
  } else if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
