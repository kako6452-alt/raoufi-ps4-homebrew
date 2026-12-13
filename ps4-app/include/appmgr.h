/*
 * appmgr.h — application management for RAOUFI PS4.
 * Maintains a user-editable list of installed titles (by title id) and launches
 * one via the documented system-service launch interface. It only launches
 * already-installed titles; it does not enable or sign anything.
 */
#ifndef RAOUFI_APPMGR_H
#define RAOUFI_APPMGR_H

#define APP_TID_MAX   16
#define APP_NAME_MAX  48
#define APP_LIST_MAX  32

typedef struct {
  char title_id[APP_TID_MAX];   /* e.g. "CUSA00001" */
  char name[APP_NAME_MAX];
} AppEntry;

typedef struct {
  AppEntry items[APP_LIST_MAX];
  int      count;
} AppList;

void appmgr_init(AppList *l);
int  appmgr_add(AppList *l, const char *title_id, const char *name); /* 0 ok, <0 */
int  appmgr_count(const AppList *l);
const AppEntry *appmgr_get(const AppList *l, int i);
void appmgr_clear(AppList *l);

/* Validate a PS4 title id: 9 chars, 4 uppercase letters + 5 digits (CUSAxxxxx).
 * Returns 1 if valid, 0 otherwise. */
int  appmgr_valid_titleid(const char *tid);

/* Launch an installed title by id. Returns 0 on success, <0 on failure.
 * On PS4 this calls the documented system-service launch API; on host it is a
 * no-op returning -1 (nothing to launch). */
int  appmgr_launch(const char *title_id);

#endif
