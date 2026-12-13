/*
 * config.h — persistent key/value configuration for RAOUFI PS4.
 * Portable (standard C file I/O). Simple "key=value" lines, '#' comments.
 * On PS4 the file lives under the app's writable data path; the path is
 * chosen by the caller (see config_default_path()).
 */
#ifndef RAOUFI_CONFIG_H
#define RAOUFI_CONFIG_H

#define CFG_MAX_ENTRIES 32
#define CFG_KEY_MAX     48
#define CFG_VAL_MAX     128

typedef struct {
  char key[CFG_KEY_MAX];
  char val[CFG_VAL_MAX];
} CfgEntry;

typedef struct {
  CfgEntry entries[CFG_MAX_ENTRIES];
  int      count;
} Config;

/* Default on-disk path for the config file (PS4 data dir, or ./ on host). */
const char *config_default_path(void);

void config_init(Config *c);                       /* empty config */
int  config_load(Config *c, const char *path);     /* 0 ok, <0 if unreadable */
int  config_save(const Config *c, const char *path);/* 0 ok, <0 on write error */

/* Accessors. get returns 'fallback' if missing. */
const char *config_get(const Config *c, const char *key, const char *fallback);
int   config_get_int(const Config *c, const char *key, int fallback);
int   config_get_bool(const Config *c, const char *key, int fallback);

/* Setters. Return 0 on success, <0 if the table is full. Overwrite existing. */
int   config_set(Config *c, const char *key, const char *val);
int   config_set_int(Config *c, const char *key, int val);
int   config_set_bool(Config *c, const char *key, int val);

/* Parse a single "key=value" line into dst (exposed for tests). Returns 1 on a
 * real entry, 0 for blank/comment, <0 on malformed. */
int   config_parse_line(const char *line, CfgEntry *dst);

#endif
