/*
 * languages.js — i18n dictionaries and helpers
 * Languages: English (en), Persian/Farsi (fa, RTL), Swedish (sv)
 * No external dependencies. Works in the PS4 Internet Browser.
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
    },
    fa: {
      _dir: "rtl",
      _label: "فارسی",
      app_title: "داشبورد هوم‌برو RAOUFI PS4",
      app_short: "هوم‌برو RAOUFI",
      nav_dashboard: "داشبورد",
      nav_library: "کتابخانه",
      nav_firmware: "فریمور",
      nav_settings: "تنظیمات",
      dash_welcome: "خوش آمدید",
      dash_subtitle: "برنامه‌های هوم‌برو متن‌باز را کشف و مدیریت کنید.",
      dash_total_apps: "برنامه در کتابخانه",
      dash_categories: "دسته‌ها",
      dash_firmware: "فریمور نمایش‌داده‌شده",
      dash_browse: "مرور کتابخانه",
      dash_disclaimer: "این یک داشبورد اطلاعات و کشف است. سیستم شما را جیلبریک، اکسپلویت یا تغییر نمی‌دهد و هیچ پی‌لودی میزبانی نمی‌کند.",
      lib_title: "کتابخانه هوم‌برو",
      lib_all: "همه",
      lib_search: "جستجوی برنامه‌ها",
      lib_empty: "برنامه‌ای با فیلتر شما مطابقت ندارد.",
      lib_open: "باز کردن صفحه پروژه",
      lib_author: "سازنده",
      lib_license: "مجوز",
      lib_category: "دسته",
      fw_title: "اطلاعات فریمور",
      fw_intro: "یک شماره فریمور را برای نمایش انتخاب کنید. این فقط اطلاعاتی است — چیزی روی سیستم شما شناسایی یا تغییر داده نمی‌شود.",
      fw_auto: "شناسایی‌شده از مرورگر",
      fw_manual: "انتخاب دستی",
      fw_selected: "فریمور نمایش‌داده‌شده",
      fw_generation: "نسل",
      fw_unknown: "توسط مرورگر ارائه نشده",
      fw_browser: "مرورگر",
      set_title: "تنظیمات",
      set_language: "زبان",
      set_theme: "رنگ تاکیدی",
      set_motion: "کاهش انیمیشن‌ها",
      set_offline: "ذخیره‌سازی آفلاین",
      set_offline_on: "فعال",
      set_offline_off: "در این مرورگر در دسترس نیست",
      set_reset: "بازنشانی تنظیمات",
      set_saved: "ذخیره شد",
      cat_system: "سیستم",
      cat_tools: "ابزارها",
      cat_emulation: "شبیه‌سازی",
      cat_games: "بازی‌ها",
      cat_media: "رسانه",
      cat_plugins: "افزونه‌ها",
      hint_nav: "دی‌پد / جهت‌نما: حرکت",
      hint_select: "ضربدر / Enter: انتخاب",
      hint_back: "دایره / Esc: بازگشت",
      footer_credit: "توسعه توسط Afghanistan Boy"
    },
    sv: {
      _dir: "ltr",
      _label: "Svenska",
      app_title: "RAOUFI PS4 HOMEBREW-PANEL",
      app_short: "RAOUFI HOMEBREW",
      nav_dashboard: "Panel",
      nav_library: "Bibliotek",
      nav_firmware: "Firmware",
      nav_settings: "Inställningar",
      dash_welcome: "Välkommen",
      dash_subtitle: "Upptäck och hantera homebrew-appar med öppen källkod.",
      dash_total_apps: "Appar i biblioteket",
      dash_categories: "Kategorier",
      dash_firmware: "Visad firmware",
      dash_browse: "Bläddra i biblioteket",
      dash_disclaimer: "Detta är en informations- och upptäcktspanel. Den jailbreakar, exploaterar eller ändrar inte ditt system och lagrar inga payloads.",
      lib_title: "Homebrew-bibliotek",
      lib_all: "Alla",
      lib_search: "Sök appar",
      lib_empty: "Inga appar matchar ditt filter.",
      lib_open: "Öppna projektsidan",
      lib_author: "Skapare",
      lib_license: "Licens",
      lib_category: "Kategori",
      fw_title: "Firmware-information",
      fw_intro: "Välj ett firmware-nummer för att visa det. Endast information — inget identifieras eller ändras på ditt system.",
      fw_auto: "Identifierad från webbläsaren",
      fw_manual: "Manuellt val",
      fw_selected: "Visad firmware",
      fw_generation: "Generation",
      fw_unknown: "Exponeras inte av webbläsaren",
      fw_browser: "Webbläsare",
      set_title: "Inställningar",
      set_language: "Språk",
      set_theme: "Accentfärg",
      set_motion: "Minska animationer",
      set_offline: "Offline-cachning",
      set_offline_on: "Aktiverad",
      set_offline_off: "Ej tillgänglig i denna webbläsare",
      set_reset: "Återställ inställningar",
      set_saved: "Sparad",
      cat_system: "System",
      cat_tools: "Verktyg",
      cat_emulation: "Emulering",
      cat_games: "Spel",
      cat_media: "Media",
      cat_plugins: "Tillägg",
      hint_nav: "D-Pad / Pilar: Flytta",
      hint_select: "Kryss / Enter: Välj",
      hint_back: "Cirkel / Esc: Tillbaka",
      footer_credit: "Utvecklad av Afghanistan Boy"
    }
  };

  var current = "en";

  var I18N = {
    available: function () {
      return [
        { code: "en", label: STRINGS.en._label },
        { code: "fa", label: STRINGS.fa._label },
        { code: "sv", label: STRINGS.sv._label }
      ];
    },
    set: function (code) {
      if (STRINGS[code]) { current = code; }
      return current;
    },
    get: function () { return current; },
    dir: function (code) {
      var c = code || current;
      return STRINGS[c] ? STRINGS[c]._dir : "ltr";
    },
    t: function (key, code) {
      var c = code || current;
      var table = STRINGS[c] || STRINGS.en;
      if (table[key] != null) { return table[key]; }
      if (STRINGS.en[key] != null) { return STRINGS.en[key]; }
      return key;
    }
  };

  global.I18N = I18N;
})(window);
