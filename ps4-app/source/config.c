/* config.c — persistent key/value configuration. Portable, host-tested. */
#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const char *config_default_path(void) {
  /* On PS4, /data is the app-writable sandbox dir under GoldHEN/OpenOrbis.
   * On host (tests/dev) fall back to the working directory. */
#if defined(__ORBIS__) || defined(RAOUFI_PS4)
  return "/data/raoufi.cfg";   /* /data is app-writable under the HEN sandbox */
#else
  return "raoufi.cfg";
#endif
}

void config_init(Config *c) { if (c) c->count = 0; }

static char *trim(char *s) {
  while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
  char *end = s + strlen(s);
  while (end > s) {
    char ch = end[-1];
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') { *--end = '\0'; }
    else break;
  }
  return s;
}

int config_parse_line(const char *line, CfgEntry *dst) {
  if (!line || !dst) return -1;
  char buf[CFG_KEY_MAX + CFG_VAL_MAX + 8];
  strncpy(buf, line, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';
  char *s = trim(buf);
  if (s[0] == '\0' || s[0] == '#') return 0;   /* blank or comment */
  char *eq = strchr(s, '=');
  if (!eq) return -1;                          /* malformed */
  *eq = '\0';
  char *k = trim(s);
  char *v = trim(eq + 1);
  if (k[0] == '\0') return -1;
  strncpy(dst->key, k, CFG_KEY_MAX - 1); dst->key[CFG_KEY_MAX - 1] = '\0';
  strncpy(dst->val, v, CFG_VAL_MAX - 1); dst->val[CFG_VAL_MAX - 1] = '\0';
  return 1;
}

int config_load(Config *c, const char *path) {
  if (!c || !path) return -1;
  config_init(c);
  FILE *f = fopen(path, "r");
  if (!f) return -1;
  char line[CFG_KEY_MAX + CFG_VAL_MAX + 16];
  while (fgets(line, sizeof(line), f)) {
    CfgEntry e;
    int r = config_parse_line(line, &e);
    if (r == 1 && c->count < CFG_MAX_ENTRIES) {
      /* later duplicate keys overwrite earlier ones */
      config_set(c, e.key, e.val);
    }
  }
  fclose(f);
  return 0;
}

int config_save(const Config *c, const char *path) {
  if (!c || !path) return -1;
  FILE *f = fopen(path, "w");
  if (!f) return -1;
  fprintf(f, "# RAOUFI PS4 configuration\n");
  for (int i = 0; i < c->count; i++)
    fprintf(f, "%s=%s\n", c->entries[i].key, c->entries[i].val);
  fclose(f);
  return 0;
}

static int find(const Config *c, const char *key) {
  for (int i = 0; i < c->count; i++)
    if (strcmp(c->entries[i].key, key) == 0) return i;
  return -1;
}

const char *config_get(const Config *c, const char *key, const char *fallback) {
  if (!c || !key) return fallback;
  int i = find(c, key);
  return (i >= 0) ? c->entries[i].val : fallback;
}

int config_get_int(const Config *c, const char *key, int fallback) {
  const char *v = config_get(c, key, NULL);
  return v ? atoi(v) : fallback;
}

int config_get_bool(const Config *c, const char *key, int fallback) {
  const char *v = config_get(c, key, NULL);
  if (!v) return fallback;
  return (v[0] == '1' || v[0] == 't' || v[0] == 'T' || v[0] == 'y' || v[0] == 'Y') ? 1 : 0;
}

int config_set(Config *c, const char *key, const char *val) {
  if (!c || !key || !val) return -1;
  int i = find(c, key);
  if (i < 0) {
    if (c->count >= CFG_MAX_ENTRIES) return -1;
    i = c->count++;
    strncpy(c->entries[i].key, key, CFG_KEY_MAX - 1);
    c->entries[i].key[CFG_KEY_MAX - 1] = '\0';
  }
  strncpy(c->entries[i].val, val, CFG_VAL_MAX - 1);
  c->entries[i].val[CFG_VAL_MAX - 1] = '\0';
  return 0;
}

int config_set_int(Config *c, const char *key, int val) {
  char b[24]; snprintf(b, sizeof(b), "%d", val);
  return config_set(c, key, b);
}

int config_set_bool(Config *c, const char *key, int val) {
  return config_set(c, key, val ? "1" : "0");
}
