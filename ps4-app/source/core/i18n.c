/* i18n.c — English string table for RAOUFI PS4. Portable. */
#include "core/i18n.h"
#include <stddef.h>

static const char *TBL[STR_COUNT] = {
  /* S_APP_TITLE   */ "RAOUFI PS4 HOMEBREW",
  /* S_TAB_HOME    */ "Home",
  /* S_TAB_GOLDHEN */ "GoldHEN",
  /* S_TAB_FIRMWARE*/ "Firmware",
  /* S_TAB_LIBRARY */ "Library",
  /* S_TAB_PAYLOADS*/ "Payloads",
  /* S_TAB_TOOLS   */ "Tools",
  /* S_TAB_SETTINGS*/ "Settings",
  /* S_TAB_SYSTEM  */ "System",

  /* S_CAT_SYSTEM    */ "System",
  /* S_CAT_TOOLS     */ "Tools",
  /* S_CAT_EMULATION */ "Emulation",
  /* S_CAT_GAMES     */ "Games",
  /* S_CAT_MEDIA     */ "Media",
  /* S_CAT_PLUGINS   */ "Plugins",

  /* S_LBL_VERSION  */ "Version",
  /* S_LBL_AUTHOR   */ "Author",
  /* S_LBL_LICENSE  */ "License",
  /* S_LBL_COMPAT   */ "Compatibility",
  /* S_LBL_DOCS     */ "Documentation",
  /* S_LBL_DOWNLOAD */ "Download",
  /* S_LBL_SEARCH   */ "Search",
  /* S_LBL_VERIFIED */ "Verified",
  /* S_LBL_UNVERIFIED*/"Unverified",
  /* S_LBL_ALL      */ "All",

  /* S_HINT_SELECT  */ "Cross: Select",
  /* S_HINT_BACK    */ "Circle: Back",
  /* S_HINT_TABS    */ "L1/R1: Tabs",
  /* S_HINT_INFO    */ "Triangle: Info",

  /* S_GH_TITLE     */ "GoldHEN",
  /* S_GH_VERSION   */ "Version info",
  /* S_GH_COMPAT    */ "Firmware compatibility",
  /* S_GH_INSTALL   */ "Installation guidance",
  /* S_GH_TROUBLE   */ "Troubleshooting",
  /* S_GH_STATUS    */ "Status",
  /* S_GH_RES       */ "Official resources",

  /* S_SET_LANGUAGE */ "Language",
  /* S_SET_ACCENT   */ "Accent color",
  /* S_SET_MOTION   */ "Reduce animations",
  /* S_SET_ON       */ "On",
  /* S_SET_OFF      */ "Off",

  /* S_SYS_TITLE    */ "System information",
  /* S_SYS_FW       */ "Firmware (shown)",
  /* S_SYS_HEN      */ "HEN",
  /* S_SYS_APP      */ "Application",
  /* S_SYS_BROWSER  */ "Environment",

  /* S_DISCLAIMER   */ "Information dashboard only. It does not jailbreak, exploit, or modify the system, and hosts no payloads.",
  /* S_FOOTER       */ "Developed by Afghanistan Boy",

  /* S_FW_INTRO     */ "Firmware information only. Compatibility below is informational — verify against official sources.",
  /* S_PAY_INTRO    */ "Directory of publicly documented payloads. Links only — nothing is hosted or executed here.",
  /* S_TOOLS_INTRO  */ "Utilities and helpful homebrew tools.",
  /* S_HOME_WELCOME */ "Welcome",
  /* S_HOME_SUB     */ "Discover GoldHEN info, firmware compatibility and open-source homebrew."
};

const char *i18n(StrId key, Lang lang) {
  (void)lang;
  if (key < 0 || key >= STR_COUNT) return "";
  return TBL[key] ? TBL[key] : "";
}
