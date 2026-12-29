/* Site-wide polish: numbered steps, wide tables that scroll on a phone, jump cards on the
   hardware page, reveal on scroll and the sticky Install button. Vanilla, no libraries.
   Re-runs on Material's document$ so it also works with instant navigation. */
(function () {
  "use strict";
  var still = window.matchMedia && window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  var io = null;

  /* a language picked in the menu is kept: the home page opens in it (overrides/main.html) */
  document.addEventListener("click", function (e) {
    var a = e.target.closest && e.target.closest("a.md-select__link[hreflang]");
    if (a) try { localStorage.setItem("site_lang", a.getAttribute("hreflang")); } catch (err) {}
  });

  function steps(article) {
    var hs = Array.prototype.filter.call(article.querySelectorAll("h2"), function (h) {
      return !h.closest(".ce-home") && /^\s*\d+\.\s/.test(h.textContent);
    });
    if (hs.length < 2) return;
    hs.forEach(function (h) {
      if (h.classList.contains("ce-step-h")) return;
      var node = h.firstChild;
      while (node && node.nodeType !== 3) node = node.nextSibling;
      if (!node) return;
      var m = node.nodeValue.match(/^\s*(\d+)\.\s+/);
      if (!m) return;
      node.nodeValue = node.nodeValue.slice(m[0].length);
      var n = document.createElement("span");
      n.className = "ce-step-n";
      n.setAttribute("aria-hidden", "true");
      n.textContent = m[1];
      h.insertBefore(n, h.firstChild);
      h.classList.add("ce-step-h");
      /* wrap the step and everything up to the next h2 */
      var sec = document.createElement("section");
      sec.className = "ce-stepsec";
      h.parentNode.insertBefore(sec, h);
      var el = h;
      while (el && !(el !== h && (el.tagName === "H2" || el.tagName === "SECTION"))) {
        var next = el.nextSibling;
        sec.appendChild(el);
        el = next;
      }
    });
  }

  function tables(article) {
    article.querySelectorAll("table").forEach(function (t) {
      if (t.closest(".ce-home")) return;
      var ths = t.querySelectorAll("thead th");
      var empty = ths.length && Array.prototype.every.call(ths, function (th) { return !th.textContent.trim(); });
      if (empty && t.querySelector("img")) { t.classList.add("ce-imgtable"); return; }
      var wrap = t.closest(".md-typeset__scrollwrap");
      if (!wrap) return;
      wrap.classList.add("ce-scrollhint");
      if (ths.length >= 3) wrap.classList.add("ce-wide");
    });
  }

  function jump(article) {
    if (!article.querySelector(":scope > .ce-pm--hardware") || article.querySelector(".ce-jump")) return;
    var hs = Array.prototype.slice.call(article.querySelectorAll(":scope > h2")).slice(1);
    if (hs.length < 2) return;
    var box = document.createElement("nav");
    box.className = "ce-jump";
    hs.forEach(function (h, i) {
      if (!h.id) return;
      var a = document.createElement("a");
      a.href = "#" + h.id;
      var b = document.createElement("b");
      b.textContent = i + 1;
      a.appendChild(b);
      a.appendChild(document.createTextNode(h.textContent.replace(/¶/g, "").trim()));
      box.appendChild(a);
    });
    var first = article.querySelector(":scope > h2");
    article.insertBefore(box, first);
  }

  function reveal(article) {
    if (still || !("IntersectionObserver" in window) || article.querySelector(".ce-home")) return;
    if (io) io.disconnect();
    io = new IntersectionObserver(function (entries) {
      entries.forEach(function (e) { if (e.isIntersecting) { e.target.classList.add("is-in"); io.unobserve(e.target); } });
    }, { rootMargin: "0px 0px -6% 0px", threshold: 0.05 });
    var fold = window.innerHeight;
    var sel = ".grid.cards > ul > li, .grid > .card, .admonition, details, .md-typeset__scrollwrap, video, .ce-jump a, .ce-quick, p > img";
    article.querySelectorAll(sel).forEach(function (el) {
      if (el.getBoundingClientRect().top < fold) return;   /* never hide what is already on screen */
      el.classList.add("ce-rv");
      io.observe(el);
    });
    document.documentElement.classList.add("ce-armed");
  }

  function fab() {
    var b = document.querySelector("[data-ce-fab]");
    var foot = document.querySelector(".md-footer");
    if (!b || !foot || !("IntersectionObserver" in window)) return;
    new IntersectionObserver(function (e) { b.classList.toggle("is-hidden", e[0].isIntersecting); }).observe(foot);
  }

  function init() {
    var article = document.querySelector("article.md-content__inner");
    if (!article) return;
    steps(article);
    tables(article);
    jump(article);
    reveal(article);
    fab();
  }

  if (window.document$ && typeof window.document$.subscribe === "function") {
    window.document$.subscribe(init);
  } else if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
