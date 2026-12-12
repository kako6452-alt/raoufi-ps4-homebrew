/* textshape.c — Arabic-capable text layout (FreeType + HarfBuzz + bidi-lite).
 *
 * Connected Arabic letters come from HarfBuzz applying the font's GSUB tables.
 * RTL/LTR ordering (incl. Latin/number runs embedded in Arabic) is handled by a
 * compact bidi implementation below ("bidi-lite") — the "equivalent solution"
 * allowed in place of FriBidi for this app's strings. The shaping + ordering is
 * SDL-independent and host-tested; see tests/test_shape.c. */
#include "textshape.h"
#include "hb_min.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <stdlib.h>
#include <string.h>

static FT_Library  g_ft;
static FT_Face     g_face_latin, g_face_arabic;
static hb_font_t  *g_hb_latin, *g_hb_arabic;
static int         g_have_arabic;

/* ---------------- UTF-8 / classification (exposed for tests) ---------------- */
int textshape_utf8_decode(const char *s, unsigned *out, int cap) {
  int n = 0;
  const unsigned char *p = (const unsigned char *)s;
  while (*p && n < cap) {
    unsigned cp; int len;
    if (p[0] < 0x80)              { cp = p[0];        len = 1; }
    else if ((p[0] & 0xE0) == 0xC0){ cp = p[0] & 0x1F; len = 2; }
    else if ((p[0] & 0xF0) == 0xE0){ cp = p[0] & 0x0F; len = 3; }
    else if ((p[0] & 0xF8) == 0xF0){ cp = p[0] & 0x07; len = 4; }
    else { p++; continue; }
    int ok = 1;
    for (int i = 1; i < len; i++) {
      if ((p[i] & 0xC0) != 0x80) { ok = 0; len = i; break; }
      cp = (cp << 6) | (p[i] & 0x3F);
    }
    out[n++] = ok ? cp : 0xFFFD;
    p += len;
  }
  return n;
}

char textshape_class(unsigned cp) {
  if ((cp >= 0x0600 && cp <= 0x06FF) || (cp >= 0x0750 && cp <= 0x077F) ||
      (cp >= 0x08A0 && cp <= 0x08FF) || (cp >= 0xFB50 && cp <= 0xFDFF) ||
      (cp >= 0xFE70 && cp <= 0xFEFF))
    return 'R';
  if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z') ||
      (cp >= '0' && cp <= '9') || (cp >= 0x00C0 && cp <= 0x024F))
    return 'L';
  return 'N';
}

int textshape_base_rtl(const unsigned *cp, int n) {
  for (int i = 0; i < n; i++) {
    char c = textshape_class(cp[i]);
    if (c == 'R') return 1;
    if (c == 'L') return 0;
  }
  return 0;
}

/* ---------------- lifecycle ---------------- */
static int cp_to_utf8(unsigned cp, char *b) {
  if (cp < 0x80)      { b[0] = (char)cp; return 1; }
  if (cp < 0x800)     { b[0] = (char)(0xC0 | (cp >> 6)); b[1] = (char)(0x80 | (cp & 0x3F)); return 2; }
  if (cp < 0x10000)   { b[0] = (char)(0xE0 | (cp >> 12)); b[1] = (char)(0x80 | ((cp >> 6) & 0x3F)); b[2] = (char)(0x80 | (cp & 0x3F)); return 3; }
  b[0] = (char)(0xF0 | (cp >> 18)); b[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
  b[2] = (char)(0x80 | ((cp >> 6) & 0x3F)); b[3] = (char)(0x80 | (cp & 0x3F)); return 4;
}

int textshape_init(const char *latin_path, const char *arabic_path) {
  if (FT_Init_FreeType(&g_ft)) return 1;
  if (FT_New_Face(g_ft, latin_path, 0, &g_face_latin)) return 2;
  FT_Select_Charmap(g_face_latin, FT_ENCODING_UNICODE); /* ensure Unicode cmap */
  g_hb_latin = hb_ft_font_create((void *)g_face_latin, NULL);
  if (!g_hb_latin) return 3;

  g_have_arabic = 0;
  if (arabic_path && FT_New_Face(g_ft, arabic_path, 0, &g_face_arabic) == 0) {
    FT_Select_Charmap(g_face_arabic, FT_ENCODING_UNICODE);
    g_hb_arabic = hb_ft_font_create((void *)g_face_arabic, NULL);
    if (g_hb_arabic) g_have_arabic = 1;
  }
  return 0;
}

void textshape_shutdown(void) {
  if (g_hb_latin)  hb_font_destroy(g_hb_latin);
  if (g_hb_arabic) hb_font_destroy(g_hb_arabic);
  if (g_face_latin)  FT_Done_Face(g_face_latin);
  if (g_face_arabic) FT_Done_Face(g_face_arabic);
  if (g_ft) FT_Done_FreeType(g_ft);
  g_hb_latin = g_hb_arabic = NULL;
  g_face_latin = g_face_arabic = NULL;
  g_ft = NULL; g_have_arabic = 0;
}

int textshape_has_arabic(void) { return g_have_arabic; }

unsigned textshape_arabic_cmap_gid(unsigned cp) {
  if (!g_have_arabic) return 0;
  return (unsigned)FT_Get_Char_Index(g_face_arabic, (FT_ULong)cp);
}

/* ---------------- bidi-lite ---------------- */
/* Resolve a 0(LTR)/1(RTL) level per codepoint, resolving neutrals to their
 * surrounding strong direction (or the base direction at boundaries). */
static void resolve_levels(const unsigned *cp, int n, int base_rtl, int *lvl) {
  for (int i = 0; i < n; i++) {
    char c = textshape_class(cp[i]);
    lvl[i] = (c == 'R') ? 1 : (c == 'L') ? 0 : -1;
  }
  for (int i = 0; i < n; i++) {
    if (lvl[i] != -1) continue;
    int p = base_rtl, q = base_rtl, j;
    for (j = i - 1; j >= 0; j--) if (lvl[j] != -1) { p = lvl[j]; break; }
    for (j = i + 1; j < n; j++) if (lvl[j] != -1) { q = lvl[j]; break; }
    lvl[i] = (p == q) ? p : base_rtl;
  }
}

/* ---------------- glyph list growth ---------------- */
static int push_glyph(TsLine *out, int *cap, TsGlyph g) {
  if (out->count >= *cap) {
    int nc = *cap ? *cap * 2 : 64;
    TsGlyph *ng = (TsGlyph *)realloc(out->glyphs, (size_t)nc * sizeof(TsGlyph));
    if (!ng) return 0;
    out->glyphs = ng; *cap = nc;
  }
  out->glyphs[out->count++] = g;
  return 1;
}

/* Shape one run [start,start+len) at level 'rtl' and append its glyphs to out,
 * advancing *pen. Returns 0 on allocation failure. */
static int shape_run(const unsigned *cp, int start, int len, int rtl, int px,
                     TsLine *out, int *cap, int *pen) {
  FT_Face   face = (rtl && g_have_arabic) ? g_face_arabic : g_face_latin;
  hb_font_t *hbf = (rtl && g_have_arabic) ? g_hb_arabic : g_hb_latin;

  FT_Set_Pixel_Sizes(face, 0, (FT_UInt)px);
  hb_ft_font_changed(hbf);

  /* re-encode this run to UTF-8 for HarfBuzz */
  char utf8[1024]; int bl = 0;
  for (int i = 0; i < len && bl < (int)sizeof(utf8) - 4; i++)
    bl += cp_to_utf8(cp[start + i], utf8 + bl);
  utf8[bl] = '\0';

  hb_buffer_t *buf = hb_buffer_create();
  hb_buffer_add_utf8(buf, utf8, bl, 0, bl);
  hb_buffer_set_direction(buf, rtl ? HB_DIRECTION_RTL : HB_DIRECTION_LTR);
  hb_buffer_set_script(buf, rtl ? HB_SCRIPT_ARABIC : HB_SCRIPT_LATIN);
  hb_shape(hbf, buf, NULL, 0);

  unsigned gn = hb_buffer_get_length(buf);
  hb_glyph_info_t     *gi = hb_buffer_get_glyph_infos(buf, NULL);
  hb_glyph_position_t *gp = hb_buffer_get_glyph_positions(buf, NULL);

  int rc = 1;
  for (unsigned i = 0; i < gn; i++) {
    unsigned gid = gi[i].codepoint;
    int adv  = gp[i].x_advance >> 6;
    int xoff = gp[i].x_offset  >> 6;
    int yoff = gp[i].y_offset  >> 6;

    TsGlyph g; memset(&g, 0, sizeof(g));
    g.gid = gid;
    g.pen_x = *pen + xoff;
    if (FT_Load_Glyph(face, gid, FT_LOAD_RENDER) == 0) {
      FT_Bitmap *bm = &face->glyph->bitmap;
      g.w = (int)bm->width; g.h = (int)bm->rows;
      g.left = face->glyph->bitmap_left;
      g.top  = face->glyph->bitmap_top + yoff;
      if (g.w > 0 && g.h > 0 && bm->buffer) {
        g.gray = (unsigned char *)malloc((size_t)g.w * g.h);
        if (g.gray) {
          for (int row = 0; row < g.h; row++)
            memcpy(g.gray + row * g.w, bm->buffer + row * bm->pitch, (size_t)g.w);
        }
      }
    }
    if (!push_glyph(out, cap, g)) { free(g.gray); rc = 0; break; }
    *pen += adv;
  }
  hb_buffer_destroy(buf);
  return rc;
}

int textshape_layout(const char *utf8, int px, TsLine *out) {
  if (!out) return 1;
  memset(out, 0, sizeof(*out));
  if (!utf8 || !utf8[0]) return 0;

  unsigned cp[512];
  int n = textshape_utf8_decode(utf8, cp, 512);
  if (n <= 0) return 0;

  int base_rtl = textshape_base_rtl(cp, n);
  out->base_rtl = base_rtl;

  int levels[512];
  resolve_levels(cp, n, base_rtl, levels);

  /* group into runs of equal level */
  int run_start[256], run_len[256], run_lvl[256], runs = 0;
  for (int i = 0; i < n; ) {
    int j = i + 1;
    while (j < n && levels[j] == levels[i]) j++;
    if (runs < 256) {
      run_start[runs] = i; run_len[runs] = j - i; run_lvl[runs] = levels[i]; runs++;
    }
    i = j;
  }

  /* metrics from latin face at this size */
  FT_Set_Pixel_Sizes(g_face_latin, 0, (FT_UInt)px);
  out->ascent = (int)(g_face_latin->size->metrics.ascender >> 6);
  out->height = (int)((g_face_latin->size->metrics.ascender -
                       g_face_latin->size->metrics.descender) >> 6);

  int cap = 0, pen = 0, rc = 0;
  /* visual order: RTL base -> last run first (rightmost = logically first) */
  if (base_rtl) {
    for (int r = runs - 1; r >= 0; r--)
      if (!shape_run(cp, run_start[r], run_len[r], run_lvl[r], px, out, &cap, &pen)) { rc = 1; break; }
  } else {
    for (int r = 0; r < runs; r++)
      if (!shape_run(cp, run_start[r], run_len[r], run_lvl[r], px, out, &cap, &pen)) { rc = 1; break; }
  }
  out->width = pen;
  return rc;
}

void textshape_free(TsLine *line) {
  if (!line || !line->glyphs) return;
  for (int i = 0; i < line->count; i++) free(line->glyphs[i].gray);
  free(line->glyphs);
  line->glyphs = NULL; line->count = 0;
}
