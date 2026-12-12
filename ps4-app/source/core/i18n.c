/* i18n.c — translation tables for RAOUFI PS4 (English / Arabic). Portable. */
#include "core/i18n.h"
#include <stddef.h>

/* Columns: EN, AR — must match the Lang enum. Arabic is stored as normal
 * logical-order UTF-8; shaping/bidi happens at render time (see textshape.c). */
static const char *TBL[STR_COUNT][LANG_COUNT] = {
  /* S_APP_TITLE   */ { "RAOUFI PS4 HOMEBREW", "راؤوفي PS4 هومبرو" },
  /* S_TAB_HOME    */ { "Home", "الرئيسية" },
  /* S_TAB_GOLDHEN */ { "GoldHEN", "GoldHEN" },
  /* S_TAB_FIRMWARE*/ { "Firmware", "الإصدار" },
  /* S_TAB_LIBRARY */ { "Library", "المكتبة" },
  /* S_TAB_PAYLOADS*/ { "Payloads", "الحمولات" },
  /* S_TAB_TOOLS   */ { "Tools", "الأدوات" },
  /* S_TAB_SETTINGS*/ { "Settings", "الإعدادات" },
  /* S_TAB_SYSTEM  */ { "System", "النظام" },

  /* S_CAT_SYSTEM    */ { "System", "النظام" },
  /* S_CAT_TOOLS     */ { "Tools", "الأدوات" },
  /* S_CAT_EMULATION */ { "Emulation", "المحاكاة" },
  /* S_CAT_GAMES     */ { "Games", "الألعاب" },
  /* S_CAT_MEDIA     */ { "Media", "الوسائط" },
  /* S_CAT_PLUGINS   */ { "Plugins", "الإضافات" },

  /* S_LBL_VERSION  */ { "Version", "الإصدار" },
  /* S_LBL_AUTHOR   */ { "Author", "المطور" },
  /* S_LBL_LICENSE  */ { "License", "الرخصة" },
  /* S_LBL_COMPAT   */ { "Compatibility", "التوافق" },
  /* S_LBL_DOCS     */ { "Documentation", "التوثيق" },
  /* S_LBL_DOWNLOAD */ { "Download", "تنزيل" },
  /* S_LBL_SEARCH   */ { "Search", "بحث" },
  /* S_LBL_VERIFIED */ { "Verified", "مُؤكَّد" },
  /* S_LBL_UNVERIFIED*/{ "Unverified", "غير مؤكَّد" },
  /* S_LBL_ALL      */ { "All", "الكل" },

  /* S_HINT_SELECT  */ { "Cross: Select", "X: اختيار" },
  /* S_HINT_BACK    */ { "Circle: Back", "O: رجوع" },
  /* S_HINT_TABS    */ { "L1/R1: Tabs", "L1/R1: التبويبات" },
  /* S_HINT_INFO    */ { "Triangle: Info", "مثلث: معلومات" },

  /* S_GH_TITLE     */ { "GoldHEN", "GoldHEN" },
  /* S_GH_VERSION   */ { "Version info", "معلومات الإصدار" },
  /* S_GH_COMPAT    */ { "Firmware compatibility", "توافق الإصدارات" },
  /* S_GH_INSTALL   */ { "Installation guidance", "إرشادات التثبيت" },
  /* S_GH_TROUBLE   */ { "Troubleshooting", "استكشاف الأخطاء" },
  /* S_GH_STATUS    */ { "Status", "الحالة" },
  /* S_GH_RES       */ { "Official resources", "المصادر الرسمية" },

  /* S_SET_LANGUAGE */ { "Language", "اللغة" },
  /* S_SET_ACCENT   */ { "Accent color", "لون التمييز" },
  /* S_SET_MOTION   */ { "Reduce animations", "تقليل الحركة" },
  /* S_SET_ON       */ { "On", "تشغيل" },
  /* S_SET_OFF      */ { "Off", "إيقاف" },

  /* S_SYS_TITLE    */ { "System information", "معلومات النظام" },
  /* S_SYS_FW       */ { "Firmware (shown)", "الإصدار (المعروض)" },
  /* S_SYS_HEN      */ { "HEN", "HEN" },
  /* S_SYS_APP      */ { "Application", "التطبيق" },
  /* S_SYS_BROWSER  */ { "Environment", "البيئة" },

  /* S_DISCLAIMER   */ {
    "Information dashboard only. It does not jailbreak, exploit, or modify the system, and hosts no payloads.",
    "لوحة معلومات فقط. لا تقوم بكسر الحماية أو الاستغلال أو تعديل النظام، ولا تستضيف أي حمولات." },
  /* S_FOOTER       */ { "Developed by Afghanistan Boy", "تطوير Afghanistan Boy" },

  /* S_FW_INTRO     */ {
    "Firmware information only. Compatibility below is informational — verify against official sources.",
    "معلومات الإصدار فقط. التوافق أدناه للعلم — تحقّق من المصادر الرسمية." },
  /* S_PAY_INTRO    */ {
    "Directory of publicly documented payloads. Links only — nothing is hosted or executed here.",
    "دليل للحمولات الموثّقة علنًا. روابط فقط — لا شيء يُستضاف أو يُنفَّذ هنا." },
  /* S_TOOLS_INTRO  */ {
    "Utilities and helpful homebrew tools.",
    "أدوات ومرافق هومبرو مفيدة." },
  /* S_HOME_WELCOME */ { "Welcome", "مرحبًا" },
  /* S_HOME_SUB     */ {
    "Discover GoldHEN info, firmware compatibility and open-source homebrew.",
    "اكتشف معلومات GoldHEN وتوافق الإصدارات وبرامج الهومبرو مفتوحة المصدر." }
};

static const char *LANG_LABEL[LANG_COUNT] = { "English", "العربية" };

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

int i18n_is_rtl(Lang lang) { return lang == LANG_AR ? 1 : 0; }
