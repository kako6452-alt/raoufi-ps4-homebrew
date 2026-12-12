/* app_state.c — portable UI state machine for RAOUFI PS4. Tested on host. */
#include "core/app_state.h"
#include <string.h>

void app_state_init(AppState *s) {
  if (!s) return;
  memset(s, 0, sizeof(*s));
  s->tab = TAB_HOME;
  s->lang = LANG_EN;
  s->accent = ACCENT_BLUE;
  s->reduce_motion = 0;
  s->category = CAT_ALL;
  s->firmware_sel = catalog_fw_count() - 1; /* default to newest (14.02) */
  if (s->firmware_sel < 0) s->firmware_sel = 0;
  s->search[0] = '\0';
  app_state_refresh_focus(s);
}

/* Number of focusable rows/cards per tab. Keep in sync with the renderer. */
static int focus_count_for(const AppState *s) {
  switch (s->tab) {
    case TAB_HOME:     return 4;  /* 4 quick cards */
    case TAB_GOLDHEN:  return 3;  /* version / compat / resources links */
    case TAB_FIRMWARE: return catalog_fw_count();
    case TAB_LIBRARY:  return app_state_visible_apps(s, NULL, 0);
    case TAB_PAYLOADS: return catalog_payload_count();
    case TAB_TOOLS:    return 3;
    case TAB_SETTINGS: return 4;  /* language / accent / motion / (reset) */
    case TAB_SYSTEM:   return 1;
    default:           return 1;
  }
}

void app_state_refresh_focus(AppState *s) {
  if (!s) return;
  int n = focus_count_for(s);
  if (n < 1) n = 1;
  s->focus_count = n;
  if (s->focus < 0) s->focus = 0;
  if (s->focus >= n) s->focus = n - 1;
}

static int wrap(int v, int n) {
  if (n <= 0) return 0;
  v %= n; if (v < 0) v += n; return v;
}

void app_state_tab(AppState *s, int delta) {
  if (!s) return;
  s->tab = (Tab)wrap((int)s->tab + delta, TAB_COUNT);
  s->focus = 0;
  app_state_refresh_focus(s);
}

void app_state_set_tab(AppState *s, Tab tab) {
  if (!s || tab < 0 || tab >= TAB_COUNT) return;
  s->tab = tab;
  s->focus = 0;
  app_state_refresh_focus(s);
}

void app_state_move(AppState *s, NavDir dir) {
  if (!s) return;
  app_state_refresh_focus(s);
  if (dir == NAV_DOWN || dir == NAV_RIGHT) {
    s->focus = wrap(s->focus + 1, s->focus_count);
  } else {
    s->focus = wrap(s->focus - 1, s->focus_count);
  }
}

void app_state_cycle_lang(AppState *s, int delta) {
  if (!s) return;
  s->lang = (Lang)wrap((int)s->lang + delta, LANG_COUNT);
}

void app_state_cycle_accent(AppState *s, int delta) {
  if (!s) return;
  s->accent = (Accent)wrap((int)s->accent + delta, ACCENT_COUNT);
}

void app_state_toggle_motion(AppState *s) {
  if (!s) return;
  s->reduce_motion = !s->reduce_motion;
}

void app_state_set_category(AppState *s, Category c) {
  if (!s) return;
  s->category = c;
  s->focus = 0;
  app_state_refresh_focus(s);
}

int app_state_visible_apps(const AppState *s, int *out, int cap) {
  if (!s) return 0;
  if (!out || cap <= 0) {
    int tmp[256];
    return catalog_filter(s->category, s->search, tmp, 256);
  }
  return catalog_filter(s->category, s->search, out, cap);
}

const char *app_state_tab_title(const AppState *s, Tab t) {
  Lang l = s ? s->lang : LANG_EN;
  switch (t) {
    case TAB_HOME:     return i18n(S_TAB_HOME, l);
    case TAB_GOLDHEN:  return i18n(S_TAB_GOLDHEN, l);
    case TAB_FIRMWARE: return i18n(S_TAB_FIRMWARE, l);
    case TAB_LIBRARY:  return i18n(S_TAB_LIBRARY, l);
    case TAB_PAYLOADS: return i18n(S_TAB_PAYLOADS, l);
    case TAB_TOOLS:    return i18n(S_TAB_TOOLS, l);
    case TAB_SETTINGS: return i18n(S_TAB_SETTINGS, l);
    case TAB_SYSTEM:   return i18n(S_TAB_SYSTEM, l);
    default:           return "";
  }
}
