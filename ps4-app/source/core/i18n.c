/* i18n.c — translation tables for RAOUFI PS4 (EN / FA / SV). Portable. */
#include "core/i18n.h"
#include <stddef.h>

/* Order of columns: EN, FA, SV — must match the Lang enum. */
static const char *TBL[STR_COUNT][LANG_COUNT] = {
  /* S_APP_TITLE   */ { "RAOUFI PS4 HOMEBREW", "RAOUFI PS4 هوم‌برو", "RAOUFI PS4 HOMEBREW" },
  /* S_TAB_HOME    */ { "Home", "خانه", "Hem" },
  /* S_TAB_GOLDHEN */ { "GoldHEN", "گلدهن", "GoldHEN" },
  /* S_TAB_FIRMWARE*/ { "Firmware", "فریمور", "Firmware" },
  /* S_TAB_LIBRARY */ { "Library", "کتابخانه", "Bibliotek" },
  /* S_TAB_PAYLOADS*/ { "Payloads", "پی‌لودها", "Payloads" },
  /* S_TAB_TOOLS   */ { "Tools", "ابزارها", "Verktyg" },
  /* S_TAB_SETTINGS*/ { "Settings", "تنظیمات", "Inställningar" },
  /* S_TAB_SYSTEM  */ { "System", "سیستم", "System" },

  /* S_CAT_SYSTEM    */ { "System", "سیستم", "System" },
  /* S_CAT_TOOLS     */ { "Tools", "ابزارها", "Verktyg" },
  /* S_CAT_EMULATION */ { "Emulation", "شبیه‌سازی", "Emulering" },
  /* S_CAT_GAMES     */ { "Games", "بازی‌ها", "Spel" },
  /* S_CAT_MEDIA     */ { "Media", "رسانه", "Media" },
  /* S_CAT_PLUGINS   */ { "Plugins", "افزونه‌ها", "Tillägg" },

  /* S_LBL_VERSION  */ { "Version", "نسخه", "Version" },
  /* S_LBL_AUTHOR   */ { "Author", "سازنده", "Skapare" },
  /* S_LBL_LICENSE  */ { "License", "مجوز", "Licens" },
  /* S_LBL_COMPAT   */ { "Compatibility", "سازگاری", "Kompatibilitet" },
  /* S_LBL_DOCS     */ { "Documentation", "مستندات", "Dokumentation" },
  /* S_LBL_DOWNLOAD */ { "Download", "دانلود", "Ladda ner" },
  /* S_LBL_SEARCH   */ { "Search", "جستجو", "Sök" },
  /* S_LBL_VERIFIED */ { "Verified", "تأییدشده", "Verifierad" },
  /* S_LBL_UNVERIFIED*/{ "Unverified", "تأییدنشده", "Overifierad" },
  /* S_LBL_ALL      */ { "All", "همه", "Alla" },

  /* S_HINT_SELECT  */ { "Cross: Select", "ضربدر: انتخاب", "Kryss: Välj" },
  /* S_HINT_BACK    */ { "Circle: Back", "دایره: بازگشت", "Cirkel: Tillbaka" },
  /* S_HINT_TABS    */ { "L1/R1: Tabs", "L1/R1: زبانه‌ها", "L1/R1: Flikar" },
  /* S_HINT_INFO    */ { "Triangle: Info", "مثلث: اطلاعات", "Triangel: Info" },

  /* S_GH_TITLE     */ { "GoldHEN", "گلدهن", "GoldHEN" },
  /* S_GH_VERSION   */ { "Version info", "اطلاعات نسخه", "Versionsinfo" },
  /* S_GH_COMPAT    */ { "Firmware compatibility", "سازگاری فریمور", "Firmware-kompatibilitet" },
  /* S_GH_INSTALL   */ { "Installation guidance", "راهنمای نصب", "Installationsguide" },
  /* S_GH_TROUBLE   */ { "Troubleshooting", "عیب‌یابی", "Felsökning" },
  /* S_GH_STATUS    */ { "Status", "وضعیت", "Status" },
  /* S_GH_RES       */ { "Official resources", "منابع رسمی", "Officiella resurser" },

  /* S_SET_LANGUAGE */ { "Language", "زبان", "Språk" },
  /* S_SET_ACCENT   */ { "Accent color", "رنگ تاکیدی", "Accentfärg" },
  /* S_SET_MOTION   */ { "Reduce animations", "کاهش انیمیشن", "Minska animationer" },
  /* S_SET_ON       */ { "On", "روشن", "På" },
  /* S_SET_OFF      */ { "Off", "خاموش", "Av" },

  /* S_SYS_TITLE    */ { "System information", "اطلاعات سیستم", "Systeminformation" },
  /* S_SYS_FW       */ { "Firmware (shown)", "فریمور (نمایش)", "Firmware (visad)" },
  /* S_SYS_HEN      */ { "HEN", "هن", "HEN" },
  /* S_SYS_APP      */ { "Application", "برنامه", "Applikation" },
  /* S_SYS_BROWSER  */ { "Environment", "محیط", "Miljö" },

  /* S_DISCLAIMER   */ {
    "Information dashboard only. It does not jailbreak, exploit, or modify the system, and hosts no payloads.",
    "فقط داشبورد اطلاعاتی. سیستم را جیلبریک، اکسپلویت یا تغییر نمی‌دهد و پی‌لودی میزبانی نمی‌کند.",
    "Endast informationspanel. Den jailbreakar, exploaterar eller ändrar inte systemet och lagrar inga payloads." },
  /* S_FOOTER       */ { "Developed by Afghanistan Boy", "توسعه توسط Afghanistan Boy", "Utvecklad av Afghanistan Boy" },

  /* S_FW_INTRO     */ {
    "Firmware information only. Compatibility below is informational — verify against official sources.",
    "فقط اطلاعات فریمور. سازگاری زیر اطلاعاتی است — با منابع رسمی بررسی کنید.",
    "Endast firmware-information. Kompatibiliteten nedan är informativ — verifiera mot officiella källor." },
  /* S_PAY_INTRO    */ {
    "Directory of publicly documented payloads. Links only — nothing is hosted or executed here.",
    "فهرست پی‌لودهای مستند عمومی. فقط پیوند — چیزی میزبانی یا اجرا نمی‌شود.",
    "Katalog över offentligt dokumenterade payloads. Endast länkar — inget lagras eller körs här." },
  /* S_TOOLS_INTRO  */ {
    "Utilities and helpful homebrew tools.",
    "ابزارها و برنامه‌های کمکی هوم‌برو.",
    "Verktyg och användbara homebrew-verktyg." },
  /* S_HOME_WELCOME */ { "Welcome", "خوش آمدید", "Välkommen" },
  /* S_HOME_SUB     */ {
    "Discover GoldHEN info, firmware compatibility and open-source homebrew.",
    "اطلاعات گلدهن، سازگاری فریمور و هوم‌برو متن‌باز را کشف کنید.",
    "Upptäck GoldHEN-info, firmware-kompatibilitet och homebrew med öppen källkod." }
};

static const char *LANG_LABEL[LANG_COUNT] = { "English", "فارسی", "Svenska" };

const char *i18n(StrId key, Lang lang) {
  if (key < 0 || key >= STR_COUNT) return "";
  if (lang < 0 || lang >= LANG_COUNT) lang = LANG_EN;
  const char *s = TBL[key][lang];
  if (s && s[0]) return s;
  if (TBL[key][LANG_EN] && TBL[key][LANG_EN][0]) return TBL[key][LANG_EN];
  return "";
}

const char *i18n_lang_label(Lang lang) {
  if (lang < 0 || lang >= LANG_COUNT) return "";
  return LANG_LABEL[lang];
}

int i18n_is_rtl(Lang lang) { return lang == LANG_FA ? 1 : 0; }
