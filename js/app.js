/*
 * app.js — application controller for RAOUFI PS4 HOMEBREW DASHBOARD.
 * Information & discovery dashboard only. No jailbreak, exploit, or payload code.
 */
(function (global) {
  "use strict";

  var SETTINGS_KEY = "raoufi_ps4_settings_v1";
  var ACCENTS = {
    blue:   "#1e9bff",
    purple: "#a96bff",
    teal:   "#15d6c0",
    gold:   "#ffcc4d"
  };

  var state = {
    view: "dashboard",
    lang: "en",
    accent: "blue",
    reduceMotion: false,
    firmware: null,
    category: "all",
    term: ""
  };

  // ---------- SVG icons (no binary assets needed) ----------
  var ICONS = {
    gear: '<path d="M12 8a4 4 0 100 8 4 4 0 000-8zm8.9 4l1.8 1.4-1.8 3.1-2.2-.6-1.4.8-.5 2.3h-3.6l-.5-2.3-1.4-.8-2.2.6L3.6 15.4 5.4 14v-1.6L3.6 11l1.8-3.1 2.2.6 1.4-.8.5-2.3h3.6l.5 2.3 1.4.8 2.2-.6 1.8 3.1L20.9 12z"/>',
    wrench: '<path d="M21 6a5 5 0 01-6.6 4.7L6 19l-3-3 8.3-8.4A5 5 0 0117 3l-3 3 2 2 3-3c.6.3 1.3.6 2 1z"/>',
    chip: '<path d="M7 4h10a3 3 0 013 3v10a3 3 0 01-3 3H7a3 3 0 01-3-3V7a3 3 0 013-3zm2 5v6h6V9H9z"/>',
    gamepad: '<path d="M7 9h2v2h2v2H9v2H7v-2H5v-2h2V9zm9 .5a1.5 1.5 0 110 3 1.5 1.5 0 010-3zm2.5 3.5a1.5 1.5 0 110 3 1.5 1.5 0 010-3zM6 6h12a4 4 0 014 4v4a4 4 0 01-7 2.7H9A4 4 0 012 14v-4a4 4 0 014-4z"/>',
    film: '<path d="M4 4h16a1 1 0 011 1v14a1 1 0 01-1 1H4a1 1 0 01-1-1V5a1 1 0 011-1zm2 3v2h2V7H6zm10 0v2h2V7h-2zM6 15v2h2v-2H6zm10 0v2h2v-2h-2zM9 9h6v6H9z"/>',
    puzzle: '<path d="M11 3a2 2 0 014 0v1h3v4h-1a2 2 0 100 4h1v4h-4v-1a2 2 0 10-4 0v1H6v-4H5a2 2 0 100-4h1V4h4V3z"/>',
    home: '<path d="M3 11l9-8 9 8h-2v8h-5v-5h-4v5H5v-8H3z"/>',
    grid: '<path d="M4 4h7v7H4V4zm9 0h7v7h-7V4zM4 13h7v7H4v-7zm9 0h7v7h-7v-7z"/>',
    cpu: '<path d="M9 2h2v3H9zM13 2h2v3h-2zM9 19h2v3H9zM13 19h2v3h-2zM2 9h3v2H2zM2 13h3v2H2zM19 9h3v2h-3zM19 13h3v2h-3zM6 6h12v12H6zm3 3v6h6V9H9z"/>',
    cog: '<path d="M12 8a4 4 0 100 8 4 4 0 000-8zm8.9 4l1.8 1.4-1.8 3.1-2.2-.6-1.4.8-.5 2.3h-3.6l-.5-2.3-1.4-.8-2.2.6L3.6 15.4 5.4 14v-1.6L3.6 11l1.8-3.1 2.2.6 1.4-.8.5-2.3h3.6l.5 2.3 1.4.8 2.2-.6 1.8 3.1L20.9 12z"/>',
    external: '<path d="M14 3h7v7h-2V6.4l-8.3 8.3-1.4-1.4L17.6 5H14V3zM5 5h5v2H7v10h10v-3h2v5H5V5z"/>'
  };

  function icon(name, cls) {
    var p = ICONS[name] || ICONS.gear;
    return '<svg class="ico ' + (cls || "") + '" viewBox="0 0 24 24" aria-hidden="true">' + p + "</svg>";
  }

  // ---------- helpers ----------
  function $(sel) { return document.querySelector(sel); }
  function esc(s) {
    return String(s == null ? "" : s)
      .replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }
  function t(k) { return global.I18N.t(k, state.lang); }

  // ---------- settings persistence ----------
  function loadSettings() {
    try {
      var raw = global.localStorage.getItem(SETTINGS_KEY);
      if (raw) {
        var s = JSON.parse(raw);
        if (s.lang) state.lang = s.lang;
        if (s.accent) state.accent = s.accent;
        if (typeof s.reduceMotion === "boolean") state.reduceMotion = s.reduceMotion;
        if (s.firmware) state.firmware = s.firmware;
      }
    } catch (e) {}
  }
  function saveSettings() {
    try {
      global.localStorage.setItem(SETTINGS_KEY, JSON.stringify({
        lang: state.lang, accent: state.accent,
        reduceMotion: state.reduceMotion, firmware: state.firmware
      }));
    } catch (e) {}
  }

  // ---------- apply language + theme ----------
  function applyChrome() {
    var dir = global.I18N.dir(state.lang);
    document.documentElement.setAttribute("lang", state.lang);
    document.documentElement.setAttribute("dir", dir);
    document.body.className = "accent-" + state.accent + (state.reduceMotion ? " reduce-motion" : "");
    document.documentElement.style.setProperty("--accent", ACCENTS[state.accent] || ACCENTS.blue);
    $("#brand-text").textContent = t("app_short");
    document.title = t("app_title");
    renderNav();
    renderHints();
    $("#footer-credit").textContent = t("footer_credit");
  }

  function renderHints() {
    $("#hints").innerHTML =
      '<span class="hint">' + icon("grid") + esc(t("hint_nav")) + "</span>" +
      '<span class="hint">✕ ' + esc(t("hint_select")) + "</span>" +
      '<span class="hint">◯ ' + esc(t("hint_back")) + "</span>";
  }

  // ---------- navigation ----------
  var NAV = [
    { id: "dashboard", icon: "home", key: "nav_dashboard" },
    { id: "library", icon: "grid", key: "nav_library" },
    { id: "firmware", icon: "cpu", key: "nav_firmware" },
    { id: "settings", icon: "cog", key: "nav_settings" }
  ];

  function renderNav() {
    var html = "";
    for (var i = 0; i < NAV.length; i++) {
      var n = NAV[i];
      html += '<button class="nav-item' + (state.view === n.id ? " active" : "") +
        '" data-view="' + n.id + '">' + icon(n.icon) +
        '<span>' + esc(t(n.key)) + "</span></button>";
    }
    $("#nav").innerHTML = html;
    var items = $("#nav").querySelectorAll(".nav-item");
    for (var j = 0; j < items.length; j++) {
      items[j].addEventListener("click", function () {
        go(this.getAttribute("data-view"));
      });
    }
  }

  function go(view) {
    state.view = view;
    renderNav();
    render();
    global.Controller.focusFirst($("#view"));
  }

  // ---------- views ----------
  function render() {
    var v = $("#view");
    if (state.view === "dashboard") { v.innerHTML = viewDashboard(); bindDashboard(); }
    else if (state.view === "library") { v.innerHTML = viewLibrary(); bindLibrary(); }
    else if (state.view === "firmware") { v.innerHTML = viewFirmware(); bindFirmware(); }
    else if (state.view === "settings") { v.innerHTML = viewSettings(); bindSettings(); }
    global.Controller.refresh($("#view"));
  }

  function viewDashboard() {
    var apps = global.Library.apps();
    var cats = global.Library.categories();
    var fw = state.firmware || global.Firmware.detected() || "—";
    return '' +
      '<section class="hero">' +
        '<h1>' + esc(t("dash_welcome")) + '</h1>' +
        '<p class="sub">' + esc(t("dash_subtitle")) + '</p>' +
      '</section>' +
      '<div class="stat-row">' +
        statCard("grid", apps.length, t("dash_total_apps")) +
        statCard("puzzle", cats.length, t("dash_categories")) +
        statCard("cpu", fw, t("dash_firmware")) +
      '</div>' +
      '<div class="cat-grid">' + categoryTiles(cats) + '</div>' +
      '<button class="btn primary big" id="go-library">' + icon("grid") + esc(t("dash_browse")) + '</button>' +
      '<p class="disclaimer">' + esc(t("dash_disclaimer")) + '</p>';
  }

  function statCard(ic, value, label) {
    return '<div class="stat-card">' + icon(ic, "stat-ico") +
      '<div class="stat-value">' + esc(value) + '</div>' +
      '<div class="stat-label">' + esc(label) + '</div></div>';
  }

  function categoryTiles(cats) {
    var html = "";
    for (var i = 0; i < cats.length; i++) {
      var c = cats[i];
      html += '<button class="cat-tile focusable" data-cat="' + esc(c.id) + '">' +
        icon(global.Library.categoryIcon(c.id), "cat-ico") +
        '<span>' + esc(t("cat_" + c.id)) + '</span></button>';
    }
    return html;
  }

  function bindDashboard() {
    var b = $("#go-library");
    if (b) b.addEventListener("click", function () { go("library"); });
    var tiles = $("#view").querySelectorAll(".cat-tile");
    for (var i = 0; i < tiles.length; i++) {
      tiles[i].addEventListener("click", function () {
        state.category = this.getAttribute("data-cat");
        go("library");
      });
    }
  }

  function viewLibrary() {
    var cats = global.Library.categories();
    var chips = '<button class="chip' + (state.category === "all" ? " active" : "") +
      '" data-cat="all">' + esc(t("lib_all")) + '</button>';
    for (var i = 0; i < cats.length; i++) {
      chips += '<button class="chip' + (state.category === cats[i].id ? " active" : "") +
        '" data-cat="' + esc(cats[i].id) + '">' + esc(t("cat_" + cats[i].id)) + '</button>';
    }
    return '' +
      '<h2 class="view-title">' + esc(t("lib_title")) + '</h2>' +
      '<div class="toolbar">' +
        '<input id="search" class="search focusable" type="search" placeholder="' + esc(t("lib_search")) + '" value="' + esc(state.term) + '">' +
      '</div>' +
      '<div class="chips" id="chips">' + chips + '</div>' +
      '<div class="app-grid" id="app-grid">' + renderAppCards() + '</div>';
  }

  function renderAppCards() {
    var apps = global.Library.query(state.category, state.term);
    if (!apps.length) { return '<p class="empty">' + esc(t("lib_empty")) + '</p>'; }
    var html = "";
    for (var i = 0; i < apps.length; i++) {
      var a = apps[i];
      html += '<article class="app-card focusable" tabindex="0" data-home="' + esc(a.homepage) + '">' +
        '<div class="app-icon">' + icon(global.Library.categoryIcon(a.category), "app-ico") + '</div>' +
        '<div class="app-body">' +
          '<h3>' + esc(a.name) + '</h3>' +
          '<p class="app-desc">' + esc(global.Library.describe(a, state.lang)) + '</p>' +
          '<div class="app-meta">' +
            '<span class="tag">' + esc(t("cat_" + a.category)) + '</span>' +
            '<span class="muted">' + esc(t("lib_author")) + ': ' + esc(a.author) + '</span>' +
            '<span class="muted">' + esc(t("lib_license")) + ': ' + esc(a.license) + '</span>' +
          '</div>' +
          '<a class="btn link" href="' + esc(a.homepage) + '" target="_blank" rel="noopener">' +
            icon("external") + esc(t("lib_open")) + '</a>' +
        '</div>' +
      '</article>';
    }
    return html;
  }

  function bindLibrary() {
    var chips = $("#chips").querySelectorAll(".chip");
    for (var i = 0; i < chips.length; i++) {
      chips[i].addEventListener("click", function () {
        state.category = this.getAttribute("data-cat");
        $("#chips").innerHTML = viewLibraryChipsRefresh();
        bindChipsOnly();
        $("#app-grid").innerHTML = renderAppCards();
        global.Controller.refresh($("#view"));
      });
    }
    var s = $("#search");
    if (s) {
      s.addEventListener("input", function () {
        state.term = this.value;
        $("#app-grid").innerHTML = renderAppCards();
        global.Controller.refresh($("#view"));
      });
    }
    // Activating a card (Cross/Enter) opens its project page.
    var cards = $("#app-grid").querySelectorAll(".app-card");
    for (var k = 0; k < cards.length; k++) {
      cards[k].addEventListener("click", function (e) {
        if (e.target && e.target.closest && e.target.closest("a")) return;
        var url = this.getAttribute("data-home");
        if (url) { global.open(url, "_blank"); }
      });
    }
  }

  function viewLibraryChipsRefresh() {
    var cats = global.Library.categories();
    var chips = '<button class="chip' + (state.category === "all" ? " active" : "") +
      '" data-cat="all">' + esc(t("lib_all")) + '</button>';
    for (var i = 0; i < cats.length; i++) {
      chips += '<button class="chip' + (state.category === cats[i].id ? " active" : "") +
        '" data-cat="' + esc(cats[i].id) + '">' + esc(t("cat_" + cats[i].id)) + '</button>';
    }
    return chips;
  }
  function bindChipsOnly() {
    var chips = $("#chips").querySelectorAll(".chip");
    for (var i = 0; i < chips.length; i++) {
      chips[i].addEventListener("click", function () {
        state.category = this.getAttribute("data-cat");
        $("#chips").innerHTML = viewLibraryChipsRefresh();
        bindChipsOnly();
        $("#app-grid").innerHTML = renderAppCards();
        global.Controller.refresh($("#view"));
      });
    }
  }

  function viewFirmware() {
    var all = global.Firmware.list();
    var detected = global.Firmware.detected();
    var shown = state.firmware || detected;
    var opts = '<option value="">—</option>';
    for (var i = 0; i < all.length; i++) {
      var v = all[i].version;
      opts += '<option value="' + esc(v) + '"' + (v === shown ? " selected" : "") + ">" + esc(v) + "</option>";
    }
    var browser = global.Firmware.isPS4Browser() ? "PlayStation 4" : (navigator.userAgent ? "Generic" : "—");
    return '' +
      '<h2 class="view-title">' + esc(t("fw_title")) + '</h2>' +
      '<p class="sub">' + esc(t("fw_intro")) + '</p>' +
      '<div class="fw-panel">' +
        '<div class="fw-big" id="fw-big">' + esc(shown || "—") + '</div>' +
        '<div class="fw-rows">' +
          fwRow(t("fw_selected"), '<span id="fw-sel">' + esc(shown || t("fw_unknown")) + '</span>') +
          fwRow(t("fw_generation"), '<span id="fw-gen">' + esc(shown ? global.Firmware.generationFor(shown) : "—") + '</span>') +
          fwRow(t("fw_auto"), esc(detected || t("fw_unknown"))) +
          fwRow(t("fw_browser"), esc(browser)) +
        '</div>' +
        '<label class="field">' +
          '<span>' + esc(t("fw_manual")) + '</span>' +
          '<select id="fw-select" class="focusable">' + opts + '</select>' +
        '</label>' +
      '</div>';
  }
  function fwRow(label, val) {
    return '<div class="fw-row"><span class="muted">' + esc(label) + '</span><span>' + val + '</span></div>';
  }

  function bindFirmware() {
    var sel = $("#fw-select");
    if (sel) {
      sel.addEventListener("change", function () {
        state.firmware = this.value || null;
        saveSettings();
        $("#fw-big").textContent = state.firmware || "—";
        $("#fw-sel").textContent = state.firmware || t("fw_unknown");
        $("#fw-gen").textContent = state.firmware ? global.Firmware.generationFor(state.firmware) : "—";
      });
    }
  }

  function viewSettings() {
    var langs = global.I18N.available();
    var langOpts = "";
    for (var i = 0; i < langs.length; i++) {
      langOpts += '<option value="' + esc(langs[i].code) + '"' +
        (langs[i].code === state.lang ? " selected" : "") + ">" + esc(langs[i].label) + "</option>";
    }
    var accentBtns = "";
    for (var key in ACCENTS) {
      if (ACCENTS.hasOwnProperty(key)) {
        accentBtns += '<button class="swatch focusable' + (state.accent === key ? " active" : "") +
          '" data-accent="' + key + '" style="background:' + ACCENTS[key] + '" aria-label="' + key + '"></button>';
      }
    }
    var offline = ("serviceWorker" in navigator) ? t("set_offline_on") : t("set_offline_off");
    return '' +
      '<h2 class="view-title">' + esc(t("set_title")) + '</h2>' +
      '<div class="settings">' +
        '<label class="field">' +
          '<span>' + esc(t("set_language")) + '</span>' +
          '<select id="lang-select" class="focusable">' + langOpts + '</select>' +
        '</label>' +
        '<div class="field">' +
          '<span>' + esc(t("set_theme")) + '</span>' +
          '<div class="swatches">' + accentBtns + '</div>' +
        '</div>' +
        '<label class="field toggle">' +
          '<span>' + esc(t("set_motion")) + '</span>' +
          '<button id="motion-toggle" class="switch focusable' + (state.reduceMotion ? " on" : "") + '" role="switch" aria-checked="' + (state.reduceMotion ? "true" : "false") + '"><span class="knob"></span></button>' +
        '</label>' +
        '<div class="field"><span>' + esc(t("set_offline")) + '</span><span class="muted">' + esc(offline) + '</span></div>' +
        '<button id="reset-btn" class="btn ghost">' + esc(t("set_reset")) + '</button>' +
        '<p class="saved-note" id="saved-note" hidden>' + esc(t("set_saved")) + '</p>' +
      '</div>';
  }

  function flashSaved() {
    var n = $("#saved-note");
    if (!n) return;
    n.hidden = false;
    global.setTimeout(function () { if (n) n.hidden = true; }, 1200);
  }

  function bindSettings() {
    var lang = $("#lang-select");
    if (lang) {
      lang.addEventListener("change", function () {
        state.lang = global.I18N.set(this.value);
        saveSettings();
        applyChrome();
        render();
        global.Controller.focusFirst($("#view"));
        flashSaved();
      });
    }
    var sw = $("#view").querySelectorAll(".swatch");
    for (var i = 0; i < sw.length; i++) {
      sw[i].addEventListener("click", function () {
        state.accent = this.getAttribute("data-accent");
        saveSettings();
        applyChrome();
        render();
        flashSaved();
      });
    }
    var mt = $("#motion-toggle");
    if (mt) {
      mt.addEventListener("click", function () {
        state.reduceMotion = !state.reduceMotion;
        this.className = "switch focusable" + (state.reduceMotion ? " on" : "");
        this.setAttribute("aria-checked", state.reduceMotion ? "true" : "false");
        saveSettings();
        applyChrome();
        flashSaved();
      });
    }
    var rb = $("#reset-btn");
    if (rb) {
      rb.addEventListener("click", function () {
        state.lang = "en"; state.accent = "blue"; state.reduceMotion = false; state.firmware = null;
        global.I18N.set("en");
        saveSettings();
        applyChrome();
        render();
        flashSaved();
      });
    }
  }

  // ---------- back behaviour ----------
  function onBack() {
    if (state.view !== "dashboard") { go("dashboard"); }
  }

  // ---------- service worker (offline caching) ----------
  function registerSW() {
    if ("serviceWorker" in navigator) {
      try {
        navigator.serviceWorker.register("sw.js").catch(function () {});
      } catch (e) {}
    }
  }

  // ---------- boot ----------
  function boot() {
    loadSettings();
    global.I18N.set(state.lang);
    applyChrome();
    var pending = 2;
    function ready() { if (--pending === 0) { afterData(); } }
    global.Firmware.load(ready);
    global.Library.load(ready);
    // Safety: if data callbacks are slow, render anyway after a tick.
    global.setTimeout(function () { if (pending > 0) { pending = 0; afterData(); } }, 1500);
  }

  var booted = false;
  function afterData() {
    if (booted) return; booted = true;
    render();
    global.Controller.init(onBack);
    registerSW();
    $("#boot").parentNode && $("#boot").parentNode.removeChild($("#boot"));
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", boot, false);
  } else { boot(); }

})(window);
