/*
 * loader.js — tiny JSON loader using XMLHttpRequest.
 * Uses XHR (not fetch) for maximum compatibility with older PS4 browsers.
 * Fails gracefully: callbacks receive (err, data) and the app falls back
 * to embedded defaults when a file cannot be read (e.g. file:// origin).
 */
(function (global) {
  "use strict";

  function json(url, cb) {
    var done = false;
    function finish(err, data) {
      if (done) return; done = true; cb(err, data);
    }
    try {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", url, true);
      xhr.onreadystatechange = function () {
        if (xhr.readyState !== 4) return;
        var ok = (xhr.status >= 200 && xhr.status < 300) || xhr.status === 0;
        if (ok && xhr.responseText) {
          try { finish(null, JSON.parse(xhr.responseText)); }
          catch (e) { finish(e, null); }
        } else {
          finish(new Error("HTTP " + xhr.status), null);
        }
      };
      xhr.onerror = function () { finish(new Error("network"), null); };
      xhr.send(null);
    } catch (e) {
      finish(e, null);
    }
  }

  global.Loader = { json: json };
})(window);
