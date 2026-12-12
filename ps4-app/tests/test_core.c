/* test_core.c — host unit tests for the portable RAOUFI PS4 core.
 * Builds with a normal host compiler (no PS4 SDK). Run via scripts or:
 *   gcc -I include -std=c11 source/core (all .c) with tests/test_core.c -o test_core
 */
#include "core/i18n.h"
#include "core/catalog.h"
#include "core/app_state.h"
#include <stdio.h>
#include <string.h>

static int fails = 0, checks = 0;
#define CHECK(cond, msg) do { checks++; if (!(cond)) { fails++; \
  printf("  FAIL: %s\n", msg); } } while (0)

static void test_i18n(void) {
  printf("i18n:\n");
  for (int k = 0; k < STR_COUNT; k++)
    for (int l = 0; l < LANG_COUNT; l++) {
      const char *s = i18n((StrId)k, (Lang)l);
      if (!s || !s[0]) { printf("  missing key %d lang %d\n", k, l); fails++; }
      checks++;
    }
  CHECK(i18n_is_rtl(LANG_AR) == 1, "AR must be RTL");
  CHECK(i18n_is_rtl(LANG_EN) == 0, "EN must be LTR");
  CHECK(LANG_COUNT == 2, "only two languages (EN, AR)");
  CHECK(strcmp(i18n(S_TAB_SETTINGS, LANG_AR), "الإعدادات") == 0, "AR settings label");
}

static void test_catalog(void) {
  printf("catalog:\n");
  CHECK(catalog_app_count() >= 8, "at least 8 apps");
  CHECK(catalog_fw_count() == 20, "20 firmware entries (9.00..14.02)");
  CHECK(catalog_payload_count() >= 1, "payload directory populated");

  /* No firmware verified by default (honesty rule). */
  int verified = 0;
  for (int i = 0; i < catalog_fw_count(); i++)
    if (catalog_fw(i)->verified) verified++;
  CHECK(verified == 0, "no firmware marked verified by default");

  /* Newest firmware present. */
  CHECK(strcmp(catalog_fw(catalog_fw_count()-1)->version, "14.02") == 0, "last fw is 14.02");

  int buf[256];
  int all = catalog_filter(CAT_ALL, NULL, buf, 256);
  CHECK(all == catalog_app_count(), "CAT_ALL returns all apps");
  int emu = catalog_filter(CAT_EMULATION, NULL, buf, 256);
  CHECK(emu == 1, "one emulation app");
  int ftp = catalog_filter(CAT_ALL, "ftp", buf, 256);
  CHECK(ftp == 1, "search 'ftp' finds one");
  int FTP = catalog_filter(CAT_ALL, "FTP", buf, 256);
  CHECK(FTP == 1, "search is case-insensitive");
  int none = catalog_filter(CAT_ALL, "zzzzz", buf, 256);
  CHECK(none == 0, "no match returns 0");

  /* Every app must have all three descriptions. */
  int descok = 1;
  for (int i = 0; i < catalog_app_count(); i++) {
    const HbApp *a = catalog_app(i);
    for (int l = 0; l < LANG_COUNT; l++)
      if (!a->desc[l] || !a->desc[l][0]) descok = 0;
  }
  CHECK(descok, "all apps have EN/FA/SV descriptions");
}

static void test_state(void) {
  printf("app_state:\n");
  AppState s;
  app_state_init(&s);
  CHECK(s.tab == TAB_HOME, "init tab = HOME");
  CHECK(s.firmware_sel == catalog_fw_count()-1, "default fw = newest");

  /* L1 from HOME wraps to last tab. */
  app_state_tab(&s, -1);
  CHECK(s.tab == TAB_SYSTEM, "L1 from HOME wraps to SYSTEM");
  /* R1 wraps back to HOME. */
  app_state_tab(&s, +1);
  CHECK(s.tab == TAB_HOME, "R1 wraps back to HOME");
  /* Cycle through every tab with R1. */
  for (int i = 0; i < TAB_COUNT; i++) app_state_tab(&s, +1);
  CHECK(s.tab == TAB_HOME, "full R1 cycle returns to start");

  /* Focus movement wraps within a tab. */
  app_state_set_tab(&s, TAB_FIRMWARE);
  CHECK(s.focus_count == catalog_fw_count(), "firmware focus = fw count");
  s.focus = 0;
  app_state_move(&s, NAV_UP);
  CHECK(s.focus == s.focus_count-1, "NAV_UP from 0 wraps to last");
  app_state_move(&s, NAV_DOWN);
  CHECK(s.focus == 0, "NAV_DOWN wraps back to 0");

  /* Library focus count follows filter. */
  app_state_set_tab(&s, TAB_LIBRARY);
  app_state_set_category(&s, CAT_EMULATION);
  CHECK(s.focus_count == 1, "library focus_count follows category filter");
  CHECK(s.focus == 0, "changing category resets focus");
  app_state_set_category(&s, CAT_ALL);
  CHECK(s.focus_count == catalog_app_count(), "CAT_ALL shows all apps");

  /* Settings cyclers wrap. */
  app_state_init(&s);
  app_state_cycle_lang(&s, -1);
  CHECK(s.lang == LANG_AR, "lang cycles backward with wrap (EN -> AR)");
  app_state_cycle_accent(&s, +1);
  CHECK(s.accent == ACCENT_PURPLE, "accent advances");
  app_state_toggle_motion(&s);
  CHECK(s.reduce_motion == 1, "motion toggles on");
}

int main(void) {
  test_i18n();
  test_catalog();
  test_state();
  printf("\n%d checks, %d failures\n", checks, fails);
  return fails ? 1 : 0;
}
