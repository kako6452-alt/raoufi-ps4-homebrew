/* sw.js — service worker for offline caching of the app shell.
   Cache-first for the shell; network-first fall-back to cache for config.
   Note: some older PS4 browser builds do not support service workers; the
   dashboard still works fully online when this is unavailable. */

var CACHE = "raoufi-ps4-homebrew-v1";
var SHELL = [
  "./",
  "./index.html",
  "./css/style.css",
  "./css/responsive.css",
  "./js/loader.js",
  "./js/languages.js",
  "./js/firmware.js",
  "./js/library.js",
  "./js/controller.js",
  "./js/app.js",
  "./config/firmwares.json",
  "./config/apps.json",
  "./manifest.json"
];

self.addEventListener("install", function (e) {
  e.waitUntil(
    caches.open(CACHE).then(function (c) { return c.addAll(SHELL); }).then(function () {
      return self.skipWaiting();
    })
  );
});

self.addEventListener("activate", function (e) {
  e.waitUntil(
    caches.keys().then(function (keys) {
      return Promise.all(keys.map(function (k) {
        if (k !== CACHE) { return caches.delete(k); }
      }));
    }).then(function () { return self.clients.claim(); })
  );
});

self.addEventListener("fetch", function (e) {
  if (e.request.method !== "GET") { return; }
  e.respondWith(
    caches.match(e.request).then(function (cached) {
      var net = fetch(e.request).then(function (res) {
        if (res && res.status === 200 && res.type === "basic") {
          var copy = res.clone();
          caches.open(CACHE).then(function (c) { c.put(e.request, copy); });
        }
        return res;
      }).catch(function () { return cached; });
      return cached || net;
    })
  );
});
