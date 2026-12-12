/* render.c — SDL2 + SDL_ttf presentation for RAOUFI PS4. PS4 layer.
 *
 * NOTE ON PERSIAN (FA): SDL_ttf renders glyph-by-glyph without complex-script
 * shaping. English and Swedish (Latin) render correctly. Persian is laid out
 * right-to-left here, but correct Arabic-script *joining* requires a shaping
 * pass (HarfBuzz + FriBidi). See README "Known limitations". The hook
 * shape_fa() below is where that integration goes; today it passes text
 * through unchanged. */
#include "render.h"
#include "core/i18n.h"
#include "core/catalog.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

typedef struct { Uint8 r, g, b, a; } Col;

static SDL_Window   *g_win = NULL;
static SDL_Renderer *g_ren = NULL;
static TTF_Font     *g_big = NULL, *g_reg = NULL, *g_small = NULL, *g_fa = NULL;

static const Col BG      = { 10, 14, 26, 255 };
static const Col CARD    = { 17, 23, 40, 255 };
static const Col CARD2   = { 24, 32, 58, 255 };
static const Col TEXT    = { 238, 243, 255, 255 };
static const Col MUTED   = { 154, 167, 196, 255 };
static const Col LINE    = { 44, 54, 82, 255 };

static Col accent_of(Accent a) {
  switch (a) {
    case ACCENT_PURPLE: return (Col){ 169, 107, 255, 255 };
    case ACCENT_TEAL:   return (Col){ 21, 214, 192, 255 };
    case ACCENT_GOLD:   return (Col){ 255, 204, 77, 255 };
    case ACCENT_BLUE:
    default:            return (Col){ 30, 155, 255, 255 };
  }
}

/* Try several candidate paths so the same build runs on PS4 (/app0) and on a
 * desktop dev checkout (relative path). Returns an opened font or NULL. */
static TTF_Font *open_font(const char *name, int pt) {
  char path[256];
  const char *dirs[] = { "/app0/assets/fonts/", "assets/fonts/", "./" };
  for (unsigned i = 0; i < sizeof(dirs) / sizeof(dirs[0]); i++) {
    snprintf(path, sizeof(path), "%s%s", dirs[i], name);
    TTF_Font *f = TTF_OpenFont(path, pt);
    if (f) return f;
  }
  return NULL;
}

int render_init(void) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
    return 1;
  }
  if (TTF_Init() != 0) {
    fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
    return 2;
  }
  g_win = SDL_CreateWindow("RAOUFI PS4", SDL_WINDOWPOS_CENTERED,
                           SDL_WINDOWPOS_CENTERED, SCREEN_W, SCREEN_H,
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_SHOWN);
  if (!g_win) { fprintf(stderr, "Window: %s\n", SDL_GetError()); return 3; }
  g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!g_ren) { fprintf(stderr, "Renderer: %s\n", SDL_GetError()); return 4; }
  SDL_RenderSetLogicalSize(g_ren, SCREEN_W, SCREEN_H);

  g_big   = open_font("DejaVuSans-Bold.ttf", 52);
  g_reg   = open_font("DejaVuSans.ttf", 30);
  g_small = open_font("DejaVuSans.ttf", 22);
  g_fa    = open_font("Vazirmatn-Regular.ttf", 30); /* optional; falls back */
  if (!g_big || !g_reg || !g_small) {
    fprintf(stderr, "Fonts missing in assets/fonts (see README).\n");
    return 5;
  }
  return 0;
}

void render_shutdown(void) {
  if (g_big) TTF_CloseFont(g_big);
  if (g_reg) TTF_CloseFont(g_reg);
  if (g_small) TTF_CloseFont(g_small);
  if (g_fa) TTF_CloseFont(g_fa);
  if (g_ren) SDL_DestroyRenderer(g_ren);
  if (g_win) SDL_DestroyWindow(g_win);
  TTF_Quit();
  SDL_Quit();
}

/* ---- primitives ---- */
static void set_col(Col c) { SDL_SetRenderDrawColor(g_ren, c.r, c.g, c.b, c.a); }

static void fill(int x, int y, int w, int h, Col c) {
  SDL_Rect r = { x, y, w, h };
  set_col(c);
  SDL_RenderFillRect(g_ren, &r);
}

static void border(int x, int y, int w, int h, Col c, int t) {
  fill(x, y, w, t, c);
  fill(x, y + h - t, w, t, c);
  fill(x, y, t, h, c);
  fill(x + w - t, y, t, h, c);
}

/* Placeholder for complex-script shaping (see file header). */
static const char *shape_fa(const char *s) { return s; }

/* Draw UTF-8 text; align 0=left,1=center,2=right. Returns drawn width. */
static int text(TTF_Font *f, const char *s, int x, int y, Col c, int align) {
  if (!f || !s || !s[0]) return 0;
  SDL_Color sc = { c.r, c.g, c.b, c.a };
  SDL_Surface *surf = TTF_RenderUTF8_Blended(f, s, sc);
  if (!surf) return 0;
  SDL_Texture *tex = SDL_CreateTextureFromSurface(g_ren, surf);
  int w = surf->w, h = surf->h;
  SDL_FreeSurface(surf);
  if (!tex) return 0;
  int dx = x;
  if (align == 1) dx = x - w / 2;
  else if (align == 2) dx = x - w;
  SDL_Rect dst = { dx, y, w, h };
  SDL_RenderCopy(g_ren, tex, NULL, &dst);
  SDL_DestroyTexture(tex);
  return w;
}

/* Language-aware line: RTL languages are right-aligned at x_right. */
static void line_i18n(const AppState *s, StrId key, int x_left, int x_right,
                      int y, Col c, int big) {
  Lang l = s->lang;
  TTF_Font *f = big ? g_big : g_reg;
  const char *str = i18n(key, l);
  if (i18n_is_rtl(l)) {
    TTF_Font *ff = g_fa ? g_fa : f;
    text(ff, shape_fa(str), x_right, y, c, 2);
  } else {
    text(f, str, x_left, y, c, 0);
  }
}

/* ---- layout constants ---- */
#define PAD 48
#define TOPBAR_H 96
#define HINTS_H 64

static void draw_topbar(const AppState *s) {
  Col ac = accent_of(s->accent);
  fill(0, 0, SCREEN_W, TOPBAR_H, CARD);
  fill(0, TOPBAR_H - 2, SCREEN_W, 2, LINE);
  /* logo mark */
  fill(PAD, 26, 44, 44, ac);
  text(g_big, "R", PAD + 10, 20, BG, 0);
  text(g_reg, "RAOUFI PS4", PAD + 64, 30, TEXT, 0);

  /* tab strip (right side on LTR, mirrored feel on RTL via right alignment) */
  int tabx = PAD + 320;
  for (int t = 0; t < TAB_COUNT; t++) {
    const char *label = app_state_tab_title(s, (Tab)t);
    int w = text(g_small, label, tabx, 36, (t == (int)s->tab) ? TEXT : MUTED, 0);
    if (t == (int)s->tab) fill(tabx, 70, w, 4, ac);
    tabx += w + 34;
  }
}

static void draw_hints(const AppState *s) {
  int y = SCREEN_H - HINTS_H;
  fill(0, y, SCREEN_W, HINTS_H, CARD);
  fill(0, y, SCREEN_W, 2, LINE);
  int x = PAD;
  x += text(g_small, i18n(S_HINT_TABS, s->lang), x, y + 20, MUTED, 0) + 40;
  x += text(g_small, i18n(S_HINT_SELECT, s->lang), x, y + 20, MUTED, 0) + 40;
  x += text(g_small, i18n(S_HINT_BACK, s->lang), x, y + 20, MUTED, 0) + 40;
  text(g_small, i18n(S_HINT_INFO, s->lang), x, y + 20, MUTED, 0);
  text(g_small, i18n(S_FOOTER, s->lang), SCREEN_W - PAD, y + 20, MUTED, 2);
}

/* A focusable row/card at list index 'idx'. */
static void row(const AppState *s, int idx, int y, const char *title,
                const char *sub) {
  Col ac = accent_of(s->accent);
  int x = PAD, w = SCREEN_W - PAD * 2, h = 86;
  fill(x, y, w, h, (idx == s->focus) ? CARD2 : CARD);
  if (idx == s->focus) border(x, y, w, h, ac, 3);
  int rtl = i18n_is_rtl(s->lang);
  if (rtl) {
    TTF_Font *f = g_fa ? g_fa : g_reg;
    text(f, shape_fa(title), x + w - 24, y + 14, TEXT, 2);
    if (sub) text(g_small, sub, x + w - 24, y + 52, MUTED, 2);
  } else {
    text(g_reg, title, x + 24, y + 14, TEXT, 0);
    if (sub) text(g_small, sub, x + 24, y + 52, MUTED, 0);
  }
}

/* ---- per-tab content ---- */
static void content_home(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_HOME_WELCOME, PAD, SCREEN_W - PAD, y, TEXT, 1);
  line_i18n(s, S_HOME_SUB, PAD, SCREEN_W - PAD, y + 70, MUTED, 0);
  const StrId cards[4] = { S_TAB_GOLDHEN, S_TAB_FIRMWARE, S_TAB_LIBRARY, S_TAB_PAYLOADS };
  int ry = y + 150;
  for (int i = 0; i < 4; i++) { row(s, i, ry, i18n(cards[i], s->lang), NULL); ry += 100; }
}

static void content_goldhen(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_GH_TITLE, PAD, SCREEN_W - PAD, y, TEXT, 1);
  char buf[160];
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_GH_VERSION, s->lang), catalog_goldhen_version());
  row(s, 0, y + 90, buf, NULL);
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_GH_COMPAT, s->lang), catalog_goldhen_fw_range());
  row(s, 1, y + 190, buf, NULL);
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_GH_RES, s->lang), catalog_goldhen_official());
  row(s, 2, y + 290, buf, i18n(S_GH_INSTALL, s->lang));
}

static void content_firmware(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_TAB_FIRMWARE, PAD, SCREEN_W - PAD, y, TEXT, 1);
  line_i18n(s, S_FW_INTRO, PAD, SCREEN_W - PAD, y + 64, MUTED, 0);
  int n = catalog_fw_count();
  /* simple window of up to 6 rows around focus */
  int first = s->focus - 2; if (first < 0) first = 0;
  if (first > n - 6) first = (n > 6) ? n - 6 : 0;
  int ry = y + 130;
  for (int i = first; i < n && i < first + 6; i++) {
    const FwEntry *f = catalog_fw(i);
    char sub[96];
    snprintf(sub, sizeof(sub), "%s", f->verified ? i18n(S_LBL_VERIFIED, s->lang)
                                                  : i18n(S_LBL_UNVERIFIED, s->lang));
    row(s, i, ry, f->version, sub);
    ry += 96;
  }
}

static void content_library(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_TAB_LIBRARY, PAD, SCREEN_W - PAD, y, TEXT, 1);
  int idx[64];
  int n = app_state_visible_apps(s, idx, 64);
  int first = s->focus - 2; if (first < 0) first = 0;
  if (first > n - 6) first = (n > 6) ? n - 6 : 0;
  int ry = y + 90;
  for (int i = first; i < n && i < first + 6; i++) {
    const HbApp *a = catalog_app(idx[i]);
    char sub[160];
    snprintf(sub, sizeof(sub), "%s  |  v%s  |  %s",
             i18n(catalog_category_str(a->category), s->lang), a->version, a->author);
    row(s, i, ry, a->name, sub);
    ry += 96;
  }
}

static void content_payloads(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_TAB_PAYLOADS, PAD, SCREEN_W - PAD, y, TEXT, 1);
  line_i18n(s, S_PAY_INTRO, PAD, SCREEN_W - PAD, y + 64, MUTED, 0);
  int n = catalog_payload_count();
  int ry = y + 130;
  for (int i = 0; i < n; i++) {
    const PayloadInfo *p = catalog_payload(i);
    row(s, i, ry, p->name, p->purpose[s->lang] ? p->purpose[s->lang] : p->purpose[0]);
    ry += 96;
  }
}

static void content_tools(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_TAB_TOOLS, PAD, SCREEN_W - PAD, y, TEXT, 1);
  line_i18n(s, S_TOOLS_INTRO, PAD, SCREEN_W - PAD, y + 64, MUTED, 0);
  const char *tools[3] = { "RetroArch", "PS4 Xplore", "Apollo Save Tool" };
  int ry = y + 130;
  for (int i = 0; i < 3; i++) { row(s, i, ry, tools[i], NULL); ry += 96; }
}

static void content_settings(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_TAB_SETTINGS, PAD, SCREEN_W - PAD, y, TEXT, 1);
  char buf[160];
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_SET_LANGUAGE, s->lang), i18n_lang_label(s->lang));
  row(s, 0, y + 90, buf, NULL);
  const char *acc[ACCENT_COUNT] = { "Blue", "Purple", "Teal", "Gold" };
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_SET_ACCENT, s->lang), acc[s->accent]);
  row(s, 1, y + 190, buf, NULL);
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_SET_MOTION, s->lang),
           s->reduce_motion ? i18n(S_SET_ON, s->lang) : i18n(S_SET_OFF, s->lang));
  row(s, 2, y + 290, buf, NULL);
  row(s, 3, y + 390, "Reset", NULL);
}

static void content_system(const AppState *s) {
  int y = TOPBAR_H + PAD;
  line_i18n(s, S_SYS_TITLE, PAD, SCREEN_W - PAD, y, TEXT, 1);
  const FwEntry *f = catalog_fw(s->firmware_sel);
  char buf[160];
  snprintf(buf, sizeof(buf), "%s: %s", i18n(S_SYS_FW, s->lang), f ? f->version : "-");
  row(s, 0, y + 90, buf, i18n(S_DISCLAIMER, s->lang));
}

void render_frame(const AppState *s) {
  set_col(BG);
  SDL_RenderClear(g_ren);
  draw_topbar(s);
  switch (s->tab) {
    case TAB_HOME:     content_home(s); break;
    case TAB_GOLDHEN:  content_goldhen(s); break;
    case TAB_FIRMWARE: content_firmware(s); break;
    case TAB_LIBRARY:  content_library(s); break;
    case TAB_PAYLOADS: content_payloads(s); break;
    case TAB_TOOLS:    content_tools(s); break;
    case TAB_SETTINGS: content_settings(s); break;
    case TAB_SYSTEM:   content_system(s); break;
    default: break;
  }
  draw_hints(s);
  SDL_RenderPresent(g_ren);
}
