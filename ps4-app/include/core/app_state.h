/*
 * app_state.h — portable UI state machine for RAOUFI PS4.
 * Tabs, focus movement, language/accent/motion, firmware & category selection.
 * No SDK/SDL dependency. Unit-tested on host.
 */
#ifndef RAOUFI_APP_STATE_H
#define RAOUFI_APP_STATE_H

#include "core/i18n.h"
#include "core/catalog.h"

typedef enum {
  TAB_HOME = 0, TAB_GOLDHEN, TAB_FIRMWARE, TAB_LIBRARY,
  TAB_PAYLOADS, TAB_TOOLS, TAB_SETTINGS, TAB_SYSTEM,
  TAB_COUNT
} Tab;

typedef enum { ACCENT_BLUE = 0, ACCENT_PURPLE, ACCENT_TEAL, ACCENT_GOLD, ACCENT_COUNT } Accent;

typedef enum { NAV_UP, NAV_DOWN, NAV_LEFT, NAV_RIGHT } NavDir;

typedef struct {
  Tab      tab;
  int      focus;        /* index of focused item within current tab */
  int      focus_count;  /* number of focusable items in current tab */
  Lang     lang;
  Accent   accent;
  int      reduce_motion;
  Category category;     /* library filter */
  int      firmware_sel; /* index into catalog firmware list */
  char     search[64];
  int      ftp_running;  /* 1 when the FTP server is active (set by runtime) */
  int      ftp_port;     /* active FTP port, for display */
} AppState;

void app_state_init(AppState *s);

/* Recomputes focus_count for the current tab and clamps focus. Call after any
 * change that alters how many items are focusable (tab switch, filter, search). */
void app_state_refresh_focus(AppState *s);

/* L1 / R1 — previous / next tab, wrapping. Resets focus to 0. */
void app_state_tab(AppState *s, int delta);
void app_state_set_tab(AppState *s, Tab tab);

/* D-pad / stick movement within the current tab's focus list. */
void app_state_move(AppState *s, NavDir dir);

/* Settings mutators (wrap where enumerated). */
void app_state_cycle_accent(AppState *s, int delta);
void app_state_toggle_motion(AppState *s);

/* Library helpers. */
void app_state_set_category(AppState *s, Category c);
int  app_state_visible_apps(const AppState *s, int *out, int cap);

const char *app_state_tab_title(const AppState *s, Tab t);

#endif
