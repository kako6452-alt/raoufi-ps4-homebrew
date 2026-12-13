/* appmgr.c — application list + launch. Portable list ops; SDK launch guarded. */
#include "appmgr.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

void appmgr_init(AppList *l) { if (l) l->count = 0; }
void appmgr_clear(AppList *l) { if (l) l->count = 0; }
int  appmgr_count(const AppList *l) { return l ? l->count : 0; }
const AppEntry *appmgr_get(const AppList *l, int i) {
  return (l && i >= 0 && i < l->count) ? &l->items[i] : NULL;
}

int appmgr_valid_titleid(const char *tid) {
  if (!tid) return 0;
  size_t n = strlen(tid);
  if (n != 9) return 0;
  for (int i = 0; i < 4; i++) if (!isupper((unsigned char)tid[i])) return 0;
  for (int i = 4; i < 9; i++) if (!isdigit((unsigned char)tid[i])) return 0;
  return 1;
}

int appmgr_add(AppList *l, const char *title_id, const char *name) {
  if (!l || !appmgr_valid_titleid(title_id)) return -1;
  if (l->count >= APP_LIST_MAX) return -1;
  AppEntry *e = &l->items[l->count];
  snprintf(e->title_id, sizeof(e->title_id), "%s", title_id);
  snprintf(e->name, sizeof(e->name), "%s", (name && name[0]) ? name : title_id);
  l->count++;
  return 0;
}

int appmgr_launch(const char *title_id) {
  if (!appmgr_valid_titleid(title_id)) return -1;
#if defined(RAOUFI_PS4)
  /* Documented launch path on an enabled console. The exact entry point is
   * provided by the OpenOrbis system-service headers; link -lSceSystemService.
   * Example:
   *   #include <orbis/SystemService.h>
   *   return sceSystemServiceLaunchApp(title_id, NULL, NULL);
   * Left guarded so the host build stays portable. */
  extern int sceSystemServiceLaunchApp(const char *, const char *const *, void *);
  return sceSystemServiceLaunchApp(title_id, 0, 0);
#else
  return -1; /* host: nothing to launch */
#endif
}
