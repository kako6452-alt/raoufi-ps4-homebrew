/*
 * sysinfo.h — system/application information for RAOUFI PS4.
 * Reports userland-available facts only (app build version, CPU cores). The
 * console firmware shown in the UI comes from the firmware selector, not from
 * any privileged query. No security interaction.
 */
#ifndef RAOUFI_SYSINFO_H
#define RAOUFI_SYSINFO_H

typedef struct {
  char app_version[16];
  char build_date[24];
  int  cpu_cores;
} SysInfo;

/* Fill 'out' with what is reliably available in userland. */
void sysinfo_collect(SysInfo *out);

#endif
