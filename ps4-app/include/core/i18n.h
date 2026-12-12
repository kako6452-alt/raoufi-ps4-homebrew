/*
 * i18n.h — string table for RAOUFI PS4. English only.
 * (Kept as a small table so sections stay data-driven; language switching and
 * RTL/Arabic support were removed.)
 */
#ifndef RAOUFI_I18N_H
#define RAOUFI_I18N_H

typedef enum { LANG_EN = 0, LANG_COUNT = 1 } Lang;

typedef enum {
  S_APP_TITLE = 0,
  S_TAB_HOME, S_TAB_GOLDHEN, S_TAB_FIRMWARE, S_TAB_LIBRARY,
  S_TAB_PAYLOADS, S_TAB_TOOLS, S_TAB_SETTINGS, S_TAB_SYSTEM,
  S_CAT_SYSTEM, S_CAT_TOOLS, S_CAT_EMULATION, S_CAT_GAMES, S_CAT_MEDIA, S_CAT_PLUGINS,
  S_LBL_VERSION, S_LBL_AUTHOR, S_LBL_LICENSE, S_LBL_COMPAT, S_LBL_DOCS, S_LBL_DOWNLOAD,
  S_LBL_SEARCH, S_LBL_VERIFIED, S_LBL_UNVERIFIED, S_LBL_ALL,
  S_HINT_SELECT, S_HINT_BACK, S_HINT_TABS, S_HINT_INFO,
  S_GH_TITLE, S_GH_VERSION, S_GH_COMPAT, S_GH_INSTALL, S_GH_TROUBLE, S_GH_STATUS, S_GH_RES,
  S_SET_LANGUAGE, S_SET_ACCENT, S_SET_MOTION, S_SET_ON, S_SET_OFF,
  S_SYS_TITLE, S_SYS_FW, S_SYS_HEN, S_SYS_APP, S_SYS_BROWSER,
  S_DISCLAIMER, S_FOOTER,
  S_FW_INTRO, S_PAY_INTRO, S_TOOLS_INTRO, S_HOME_WELCOME, S_HOME_SUB,
  STR_COUNT
} StrId;

/* Localized string for key/lang (lang is always English). Never NULL. */
const char *i18n(StrId key, Lang lang);

#endif
