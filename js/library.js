/*
 * library.js — homebrew application catalog (information only).
 * Loads config/apps.json and exposes query helpers. Displays metadata and
 * links to each project's official page. Hosts/launches/downloads nothing.
 */
(function (global) {
  "use strict";

  // Embedded fallback so the dashboard still works from a file:// origin.
  var FALLBACK = {
    categories: [
      { id: "system", icon: "gear" },
      { id: "tools", icon: "wrench" },
      { id: "emulation", icon: "chip" },
      { id: "games", icon: "gamepad" },
      { id: "media", icon: "film" },
      { id: "plugins", icon: "puzzle" }
    ],
    apps: [
      { id: "retroarch", name: "RetroArch", category: "emulation", author: "Libretro Team", license: "GPL-3.0", homepage: "https://www.retroarch.com/", desc: { en: "Front-end for classic console and arcade emulators.", fa: "رابط یکپارچه برای شبیه‌سازهای کلاسیک.", sv: "Gränssnitt för klassiska emulatorer." } },
      { id: "apollo", name: "Apollo Save Tool", category: "tools", author: "bucanero", license: "GPL-3.0", homepage: "https://github.com/bucanero/apollo-ps4", desc: { en: "Back up and restore game saves.", fa: "پشتیبان‌گیری و بازیابی ذخیره بازی.", sv: "Säkerhetskopiera och återställ sparningar." } }
    ]
  };

  var catalog = null;

  function catIndex() {
    var map = {};
    var cats = (catalog && catalog.categories) ? catalog.categories : FALLBACK.categories;
    for (var i = 0; i < cats.length; i++) { map[cats[i].id] = cats[i]; }
    return map;
  }

  var Library = {
    load: function (cb) {
      global.Loader.json("config/apps.json", function (err, data) {
        catalog = (!err && data && data.apps && data.apps.length) ? data : FALLBACK;
        if (cb) cb(catalog);
      });
    },
    categories: function () {
      return (catalog && catalog.categories) ? catalog.categories : FALLBACK.categories;
    },
    categoryIcon: function (id) {
      var m = catIndex();
      return m[id] ? m[id].icon : "gear";
    },
    apps: function () {
      return (catalog && catalog.apps) ? catalog.apps : FALLBACK.apps;
    },
    query: function (categoryId, term) {
      var all = this.apps();
      var out = [];
      var q = (term || "").toLowerCase();
      for (var i = 0; i < all.length; i++) {
        var a = all[i];
        if (categoryId && categoryId !== "all" && a.category !== categoryId) { continue; }
        if (q) {
          var hay = (a.name + " " + a.author + " " + (a.category || "")).toLowerCase();
          if (hay.indexOf(q) === -1) { continue; }
        }
        out.push(a);
      }
      return out;
    },
    describe: function (app, lang) {
      if (!app || !app.desc) return "";
      return app.desc[lang] || app.desc.en || "";
    }
  };

  global.Library = Library;
})(window);
