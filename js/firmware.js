/*
 * firmware.js — firmware information module (display only)
 * Reads a firmware number from the browser user-agent when the browser
 * legitimately exposes one, and otherwise supports manual selection.
 * It performs NO detection of exploitability and changes NOTHING on the system.
 */
(function (global) {
  "use strict";

  var DEFAULT_FIRMWARES = [
    "5.05","6.72","7.02","7.50","7.55","8.00","8.03","8.50","9.00","9.03",
    "9.50","10.00","10.01","10.50","10.70","11.00","11.02","11.50","12.00",
    "12.02","12.50","12.52","13.00","13.02","13.50","14.00","14.02"
  ];

  var list = [];      // [{version, generation}]
  var detected = null; // string or null

  function genFor(v) {
    var n = parseFloat(v);
    if (n < 6) return "Gen 1";
    if (n < 8) return "Gen 2";
    if (n < 10) return "Gen 3";
    if (n < 11.5) return "Gen 4";
    return "Gen 5";
  }

  function fallbackList() {
    var out = [];
    for (var i = 0; i < DEFAULT_FIRMWARES.length; i++) {
      out.push({ version: DEFAULT_FIRMWARES[i], generation: genFor(DEFAULT_FIRMWARES[i]) });
    }
    return out;
  }

  // Parse "PlayStation 4 7.51" style tokens from the UA, if present.
  function detectFromUA() {
    try {
      var ua = navigator.userAgent || "";
      var m = ua.match(/PlayStation\s*4[\s\/]*([0-9]+\.[0-9]+)/i);
      if (m && m[1]) { return m[1]; }
    } catch (e) {}
    return null;
  }

  function isPS4Browser() {
    try {
      return /PlayStation\s*4/i.test(navigator.userAgent || "");
    } catch (e) { return false; }
  }

  var Firmware = {
    load: function (cb) {
      detected = detectFromUA();
      global.Loader.json("config/firmwares.json", function (err, data) {
        if (!err && data && data.firmwares && data.firmwares.length) {
          list = data.firmwares;
        } else {
          list = fallbackList();
        }
        if (cb) cb(list);
      });
    },
    list: function () { return list.length ? list : fallbackList(); },
    detected: function () { return detected; },
    isPS4Browser: isPS4Browser,
    generationFor: function (v) {
      var all = this.list();
      for (var i = 0; i < all.length; i++) {
        if (all[i].version === v) { return all[i].generation; }
      }
      return genFor(v);
    }
  };

  global.Firmware = Firmware;
})(window);
