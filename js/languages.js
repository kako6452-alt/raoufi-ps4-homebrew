/*
 * languages.js — i18n dictionaries and helpers
 * Languages: English (en), Arabic (ar, RTL).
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
    ar: {
      _dir: "rtl",
      _label: "العربية",
      app_title: "لوحة RAOUFI PS4 هومبرو",
      app_short: "RAOUFI هومبرو",
      nav_dashboard: "اللوحة",
      nav_library: "المكتبة",
      nav_firmware: "الإصدار",
      nav_settings: "الإعدادات",
      dash_welcome: "مرحبًا",
      dash_subtitle: "اكتشف وأدِر تطبيقات الهومبرو مفتوحة المصدر.",
      dash_total_apps: "تطبيقات في المكتبة",
      dash_categories: "الفئات",
      dash_firmware: "الإصدار المعروض",
      dash_browse: "تصفّح المكتبة",
      dash_disclaimer: "هذه لوحة معلومات واكتشاف فقط. لا تقوم بكسر الحماية أو الاستغلال أو تعديل نظامك، ولا تستضيف أي حمولات.",
      lib_title: "مكتبة الهومبرو",
      lib_all: "الكل",
      lib_search: "ابحث عن تطبيقات",
      lib_empty: "لا توجد تطبيقات مطابقة للفلتر.",
      lib_open: "فتح صفحة المشروع",
      lib_author: "المطور",
      lib_license: "الرخصة",
      lib_category: "الفئة",
      fw_title: "معلومات الإصدار",
      fw_intro: "اختر رقم إصدار لعرضه. هذا للعلم فقط — لا يتم اكتشاف أو تغيير أي شيء في نظامك.",
      fw_auto: "مُكتشَف من المتصفح",
      fw_manual: "اختيار يدوي",
      fw_selected: "الإصدار المعروض",
      fw_generation: "الجيل",
      fw_unknown: "غير متاح من المتصفح",
      fw_browser: "المتصفح",
      set_title: "الإعدادات",
      set_language: "اللغة",
      set_theme: "لون التمييز",
      set_motion: "تقليل الحركة",
      set_offline: "التخزين دون اتصال",
      set_offline_on: "مُفعّل",
      set_offline_off: "غير متاح في هذا المتصفح",
      set_reset: "إعادة ضبط الإعدادات",
      set_saved: "تم الحفظ",
      cat_system: "النظام",
      cat_tools: "الأدوات",
      cat_emulation: "المحاكاة",
      cat_games: "الألعاب",
      cat_media: "الوسائط",
      cat_plugins: "الإضافات",
      hint_nav: "لوحة الاتجاهات / الأسهم: تنقّل",
      hint_select: "X / Enter: اختيار",
      hint_back: "O / Esc: رجوع",
      footer_credit: "تطوير Afghanistan Boy"
    }
  };

  var current = "en";

  var I18N = {
    available: function () {
      return [
        { code: "en", label: STRINGS.en._label },
        { code: "ar", label: STRINGS.ar._label }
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
