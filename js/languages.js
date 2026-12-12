/*
 * languages.js — strings and helpers. English only.
 * (Arabic and language switching were removed; RTL is no longer used.)
 */
(function (global) {
  "use strict";

  var STRINGS = {
    en: {
      _dir: "ltr",
      _label: "English",
      app_title: "RAOUFI PS4 HOMEBREW DASHBOARD",
      app_short: "RAOUFI HOMEBREW",
      nav_dashboard: "Dashboard",
      nav_library: "Library",
      nav_firmware: "Firmware",
      nav_settings: "Settings",
      dash_welcome: "Welcome",
      dash_subtitle: "Discover and manage open-source homebrew applications.",
      dash_total_apps: "Apps in library",
      dash_categories: "Categories",
      dash_firmware: "Firmware shown",
      dash_browse: "Browse library",
      dash_disclaimer: "This is an information and discovery dashboard. It does not jailbreak, exploit, or modify your system, and it hosts no payloads.",
      lib_title: "Homebrew Library",
      lib_all: "All",
      lib_search: "Search apps",
      lib_empty: "No apps match your filter.",
      lib_open: "Open project page",
      lib_author: "Author",
      lib_license: "License",
      lib_category: "Category",
      fw_title: "Firmware Information",
      fw_intro: "Select a firmware number to display it. This is informational only — nothing is detected or changed on your system.",
      fw_auto: "Detected from browser",
      fw_manual: "Manual selection",
      fw_selected: "Displayed firmware",
      fw_generation: "Generation",
      fw_unknown: "Not exposed by browser",
      fw_browser: "Browser",
      set_title: "Settings",
      set_language: "Language",
      set_theme: "Accent color",
      set_motion: "Reduce animations",
      set_offline: "Offline caching",
      set_offline_on: "Enabled",
      set_offline_off: "Unavailable in this browser",
      set_reset: "Reset settings",
      set_saved: "Saved",
      cat_system: "System",
      cat_tools: "Tools",
      cat_emulation: "Emulation",
      cat_games: "Games",
      cat_media: "Media",
      cat_plugins: "Plugins",
      hint_nav: "D-Pad / Arrows: Move",
      hint_select: "Cross / Enter: Select",
      hint_back: "Circle / Esc: Back",
      footer_credit: "Developed by Afghanistan Boy"
    }
  };

  var current = "en";

  var I18N = {
    available: function () {
      return [ { code: "en", label: STRINGS.en._label } ];
    },
    set: function (code) {
      if (STRINGS[code]) { current = code; }
      return current;
    },
    get: function () { return current; },
    dir: function () { return "ltr"; },
    t: function (key) {
      var table = STRINGS.en;
      return (table[key] != null) ? table[key] : key;
    }
  };

  global.I18N = I18N;
})(window);
