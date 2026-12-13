/* sysinfo.c — userland system/app info. Portable. */
#include "sysinfo.h"
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#ifndef RAOUFI_VERSION
#define RAOUFI_VERSION "1.00"
#endif

void sysinfo_collect(SysInfo *out) {
  if (!out) return;
  memset(out, 0, sizeof(*out));
  snprintf(out->app_version, sizeof(out->app_version), "%s", RAOUFI_VERSION);
  snprintf(out->build_date, sizeof(out->build_date), "%s", __DATE__);
  long n = sysconf(_SC_NPROCESSORS_ONLN);
  out->cpu_cores = (n > 0) ? (int)n : 0;
}
