/* catalog.c — RAOUFI PS4 content + query helpers. Portable, tested on host.
 *
 * All entries are INFORMATION ONLY. Download links point to each project's
 * official source. Nothing here hosts, bundles, or executes a payload, and no
 * firmware entry is marked verified by default (verify against official
 * GoldHEN releases). Descriptions are EN + AR (Arabic in logical order;
 * shaping/bidi happens at render time). */
#include "core/catalog.h"
#include <stddef.h>
#include <ctype.h>
#include <string.h>

/* ---------------- Homebrew applications ---------------- */
static const HbApp APPS[] = {
  { "retroarch", "RetroArch", CAT_EMULATION, "Libretro Team", "1.x", "GPL-3.0",
    "https://www.retroarch.com/", "https://www.retroarch.com/?page=platforms",
    { "Front-end for classic console and arcade emulators, with a unified interface.",
      "واجهة موحّدة لمحاكيات الأجهزة الكلاسيكية والآركيد." } },
  { "ps4xplore", "PS4 Xplore", CAT_TOOLS, "LightningMods", "latest", "MIT",
    "https://github.com/LightningMods/PS4-Xplorer", "https://github.com/LightningMods/PS4-Xplorer/releases",
    { "File manager for browsing, copying, and organizing files on the system.",
      "مدير ملفات لتصفّح الملفات ونسخها وتنظيمها على النظام." } },
  { "apollo", "Apollo Save Tool", CAT_TOOLS, "bucanero", "1.x", "GPL-3.0",
    "https://github.com/bucanero/apollo-ps4", "https://github.com/bucanero/apollo-ps4/releases",
    { "Manage, back up, and restore game save data with community cheat patches.",
      "إدارة ونسخ واستعادة بيانات حفظ الألعاب مع تصحيحات الغش المجتمعية." } },
  { "ftps4", "FTPS4 Server", CAT_TOOLS, "xvortex", "latest", "MIT",
    "https://github.com/xvortex/ps4-ftp-vtx", "https://github.com/xvortex/ps4-ftp-vtx/releases",
    { "Lightweight FTP server for transferring files between console and computer.",
      "خادم FTP خفيف لنقل الملفات بين الجهاز والحاسوب." } },
  { "itemzflow", "Itemzflow", CAT_GAMES, "LightningMods", "latest", "GPL-3.0",
    "https://github.com/LightningMods/Itemzflow", "https://github.com/LightningMods/Itemzflow/releases",
    { "Homebrew game and app launcher with a cover-flow library interface.",
      "مشغّل ألعاب وتطبيقات هومبرو بواجهة مكتبة بأسلوب كفر-فلو." } },
  { "debugsettings", "Debug Settings", CAT_SYSTEM, "Community", "n/a", "Open Source",
    "https://github.com/GoldHEN/GoldHEN", NULL,
    { "Enables the hidden Debug Settings menu for developer and diagnostic options.",
      "يُفعّل قائمة إعدادات التصحيح المخفية لخيارات المطوّرين والتشخيص." } },
  { "vsh", "VSH Menu", CAT_PLUGINS, "Community", "n/a", "Open Source",
    "https://github.com/GoldHEN/GoldHEN_Plugins_Repository", NULL,
    { "On-screen overlay menu for quick system shortcuts and toggles.",
      "قائمة تراكب على الشاشة لاختصارات النظام السريعة." } },
  { "vlc", "Media Player (VLC)", CAT_MEDIA, "VideoLAN", "3.x", "GPL-2.0",
    "https://www.videolan.org/vlc/", "https://www.videolan.org/vlc/",
    { "Play local and network video and audio in a wide range of formats.",
      "تشغيل الفيديو والصوت المحلي والشبكي بصيغ متعددة." } },
  { "homebrewstore", "Homebrew Index", CAT_SYSTEM, "Community", "n/a", "Open Source",
    "https://github.com/bucanero/ps4-homebrew", NULL,
    { "Community index of open-source homebrew projects and their official sources.",
      "فهرس مجتمعي لمشاريع الهومبرو مفتوحة المصدر ومصادرها الرسمية." } },
  { "prboom", "PrBoom (DOOM)", CAT_GAMES, "PrBoom Team", "2.x", "GPL-2.0",
    "https://prboom.sourceforge.net/", "https://prboom.sourceforge.net/",
    { "Open-source port of the classic DOOM engine for homebrew play.",
      "منفذ مفتوح المصدر لمحرّك DOOM الكلاسيكي لتشغيل الهومبرو." } }
};
static const int APP_N = (int)(sizeof(APPS) / sizeof(APPS[0]));

/* ---------------- Firmware entries ----------------
 * verified = 0 for ALL by default: this app verifies nothing; the note is a
 * shared, community-sourced reminder to check official sources. */
#define FW_NOTE_EN "Community-reported; not verified by this app. Check official GoldHEN releases."
#define FW_NOTE_AR "مُبلّغ من المجتمع؛ غير مؤكَّد من هذا التطبيق. راجع إصدارات GoldHEN الرسمية."
#define FW(v) { v, 0, { FW_NOTE_EN, FW_NOTE_AR } }
static const FwEntry FW_LIST[] = {
  FW("9.00"), FW("9.03"), FW("9.50"), FW("10.00"), FW("10.01"),
  FW("10.50"), FW("10.70"), FW("10.71"), FW("11.00"), FW("11.02"),
  FW("11.50"), FW("11.52"), FW("12.00"), FW("12.02"), FW("12.50"),
  FW("12.52"), FW("13.00"), FW("13.02"), FW("14.00"), FW("14.02")
};
#undef FW
static const int FW_N = (int)(sizeof(FW_LIST) / sizeof(FW_LIST[0]));

/* ---------------- Payload information directory ----------------
 * Names + official sources only. No binaries, no execution. */
static const PayloadInfo PAYLOADS[] = {
  { "GoldHEN",
    { "Homebrew Enabler payload (the project this app documents).",
      "حمولة مُفعّل الهومبرو (المشروع الذي يوثّقه هذا التطبيق)." },
    "https://github.com/GoldHEN/GoldHEN" },
  { "FTP (BinLoader-class)",
    { "FTP server payloads for file transfer, from their official repos.",
      "حمولات خادم FTP لنقل الملفات، من مستودعاتها الرسمية." },
    "https://github.com/xvortex/ps4-ftp-vtx" },
  { "Plugins (GoldHEN)",
    { "Official GoldHEN plugin repository.",
      "مستودع إضافات GoldHEN الرسمي." },
    "https://github.com/GoldHEN/GoldHEN_Plugins_Repository" }
};
static const int PAY_N = (int)(sizeof(PAYLOADS) / sizeof(PAYLOADS[0]));

/* ---------------- accessors ---------------- */
int           catalog_app_count(void) { return APP_N; }
const HbApp  *catalog_app(int i) { return (i >= 0 && i < APP_N) ? &APPS[i] : NULL; }

int           catalog_fw_count(void) { return FW_N; }
const FwEntry*catalog_fw(int i) { return (i >= 0 && i < FW_N) ? &FW_LIST[i] : NULL; }

int           catalog_payload_count(void) { return PAY_N; }
const PayloadInfo *catalog_payload(int i) { return (i >= 0 && i < PAY_N) ? &PAYLOADS[i] : NULL; }

const char *catalog_goldhen_version(void) { return "2.4b18.x series (see official releases)"; }
const char *catalog_goldhen_fw_range(void) { return "5.05 - 14.02 (community-reported; verify at source)"; }
const char *catalog_goldhen_official(void) { return "https://github.com/GoldHEN/GoldHEN"; }

StrId catalog_category_str(Category c) {
  switch (c) {
    case CAT_SYSTEM:    return S_CAT_SYSTEM;
    case CAT_TOOLS:     return S_CAT_TOOLS;
    case CAT_EMULATION: return S_CAT_EMULATION;
    case CAT_GAMES:     return S_CAT_GAMES;
    case CAT_MEDIA:     return S_CAT_MEDIA;
    case CAT_PLUGINS:   return S_CAT_PLUGINS;
    default:            return S_LBL_ALL;
  }
}

const char *catalog_category_key(Category c) {
  switch (c) {
    case CAT_SYSTEM: return "system"; case CAT_TOOLS: return "tools";
    case CAT_EMULATION: return "emulation"; case CAT_GAMES: return "games";
    case CAT_MEDIA: return "media"; case CAT_PLUGINS: return "plugins";
    default: return "all";
  }
}

/* case-insensitive substring (ASCII) */
static int ci_contains(const char *hay, const char *needle) {
  if (!needle || !needle[0]) return 1;
  if (!hay) return 0;
  size_t nl = strlen(needle);
  for (; *hay; hay++) {
    size_t k = 0;
    while (k < nl && hay[k] &&
           tolower((unsigned char)hay[k]) == tolower((unsigned char)needle[k])) k++;
    if (k == nl) return 1;
  }
  return 0;
}

int catalog_filter(Category category, const char *term, int *out, int cap) {
  int n = 0;
  for (int i = 0; i < APP_N && n < cap; i++) {
    const HbApp *a = &APPS[i];
    if (category != CAT_ALL && a->category != category) continue;
    if (term && term[0]) {
      if (!ci_contains(a->name, term) && !ci_contains(a->author, term)) continue;
    }
    out[n++] = i;
  }
  return n;
}
