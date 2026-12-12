/*
 * catalog.h — portable data model for RAOUFI PS4.
 * Content (apps, firmware, payloads, GoldHEN info) + search/filter helpers.
 * No SDK/SDL dependency. Unit-tested on host.
 */
#ifndef RAOUFI_CATALOG_H
#define RAOUFI_CATALOG_H

#include "core/i18n.h"

typedef enum {
  CAT_SYSTEM = 0, CAT_TOOLS, CAT_EMULATION, CAT_GAMES, CAT_MEDIA, CAT_PLUGINS,
  CAT_COUNT, CAT_ALL = -1
} Category;

typedef struct {
  const char *id;
  const char *name;
  Category    category;
  const char *author;
  const char *version;
  const char *license;
  const char *homepage;     /* documentation / project page */
  const char *download;     /* official download, or NULL if none */
  const char *desc[LANG_COUNT];
} HbApp;

typedef struct {
  const char *version;      /* e.g. "14.02" */
  int         verified;     /* 0 = not verified by this app (default) */
  const char *note[LANG_COUNT]; /* informational, community-sourced */
} FwEntry;

typedef struct {
  const char *name;
  const char *purpose[LANG_COUNT];
  const char *source;       /* official source link */
} PayloadInfo;

/* ---- content accessors ---- */
int           catalog_app_count(void);
const HbApp  *catalog_app(int index);
const char   *catalog_category_key(Category c);  /* maps to i18n StrId via helper */
StrId         catalog_category_str(Category c);

int           catalog_fw_count(void);
const FwEntry*catalog_fw(int index);

int           catalog_payload_count(void);
const PayloadInfo *catalog_payload(int index);

/* GoldHEN informational fields (strings are static). */
const char   *catalog_goldhen_version(void);
const char   *catalog_goldhen_fw_range(void);
const char   *catalog_goldhen_official(void);

/* ---- query helpers (tested) ----
 * Fills 'out' (capacity 'cap') with indices of apps matching category
 * (CAT_ALL for any) and case-insensitive term (NULL/"" for any, matched
 * against name/author). Returns the number written. */
int catalog_filter(Category category, const char *term, int *out, int cap);

#endif
