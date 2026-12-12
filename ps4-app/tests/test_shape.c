/* test_shape.c — host test for the text-shaping engine.
 * Links real FreeType + runtime HarfBuzz. An Arabic font is optional (pass as
 * argv[1]); without it, Arabic-joining output can't be fully verified here, but
 * the bidi/ordering logic and the FreeType+HarfBuzz pipeline are exercised. */
#include "textshape.h"
#include <stdio.h>
#include <string.h>

static int fails = 0, checks = 0;
#define CHECK(c,m) do { checks++; if(!(c)){ fails++; printf("  FAIL: %s\n", m);} } while(0)

int main(int argc, char **argv) {
  const char *latin  = "assets/fonts/DejaVuSans.ttf";
  /* DejaVu Sans maps Arabic and carries init/medi/fina joining, so it is the
   * default Arabic face too. Pass a nicer Arabic font (Amiri/Noto) as argv[1]. */
  const char *arabic = (argc > 1) ? argv[1] : "assets/fonts/DejaVuSans.ttf";

  printf("pure logic:\n");
  unsigned cp[64];
  int n = textshape_utf8_decode("Hi", cp, 64);
  CHECK(n == 2, "decode ASCII length");
  CHECK(textshape_class('A') == 'L', "latin letter is L");
  CHECK(textshape_class('5') == 'L', "digit treated as strong LTR");
  CHECK(textshape_class(' ') == 'N', "space is neutral");
  CHECK(textshape_class(0x0645) == 'R', "arabic MEEM is R");       /* م */
  n = textshape_utf8_decode("مرحبا", cp, 64);                      /* 5 arabic cps */
  CHECK(n == 5, "decode arabic length");
  CHECK(textshape_base_rtl(cp, n) == 1, "arabic string base RTL");
  n = textshape_utf8_decode("GoldHEN", cp, 64);
  CHECK(textshape_base_rtl(cp, n) == 0, "latin string base LTR");

  printf("engine:\n");
  if (textshape_init(latin, arabic) != 0) {
    printf("  FAIL: textshape_init (font missing?)\n");
    return 1;
  }
  printf("  arabic face loaded: %s\n", textshape_has_arabic() ? "yes" : "no (pass a .ttf to fully verify joining)");

  TsLine L;
  /* Latin: real glyphs must be produced and rasterized. */
  CHECK(textshape_layout("Hello", 32, &L) == 0, "layout latin ok");
  CHECK(L.count >= 4, "latin produced glyphs");
  CHECK(L.width > 0, "latin has positive width");
  CHECK(L.base_rtl == 0, "latin base LTR");
  int raster = 0;
  for (int i = 0; i < L.count; i++) if (L.glyphs[i].gray && L.glyphs[i].w > 0) raster = 1;
  CHECK(raster, "at least one latin glyph rasterized (FT+HB pipeline live)");
  /* glyph pen positions must be monotonic non-decreasing (visual L->R) */
  int mono = 1;
  for (int i = 1; i < L.count; i++) if (L.glyphs[i].pen_x < L.glyphs[i-1].pen_x) mono = 0;
  CHECK(mono, "latin glyphs laid left-to-right");
  textshape_free(&L);

  /* Arabic: pipeline must run and report RTL base. */
  CHECK(textshape_layout("مرحبا", 32, &L) == 0, "layout arabic ok");
  CHECK(L.base_rtl == 1, "arabic base RTL");
  CHECK(L.count >= 1, "arabic produced a glyph run");
  if (textshape_has_arabic()) {
    int ar_raster = 0;
    for (int i = 0; i < L.count; i++) if (L.glyphs[i].gray && L.glyphs[i].w > 0) ar_raster = 1;
    CHECK(ar_raster, "arabic glyph rasterized (needs arabic font)");
  }
  textshape_free(&L);

  /* Joining proof: in a connected word, HarfBuzz substitutes contextual
   * (initial/medial/final) forms, so at least one shaped glyph id must differ
   * from the isolated cmap glyph id of its letter. */
  if (textshape_has_arabic()) {
    TsLine Lg;
    const char *word = "بحر"; /* beh-hah-reh: all three connect */
    unsigned wcp[8]; int wn = textshape_utf8_decode(word, wcp, 8);
    CHECK(textshape_layout(word, 32, &Lg) == 0, "layout connected arabic word ok");
    int substituted = 0;
    for (int i = 0; i < Lg.count; i++) {
      int isolated = 0;
      for (int k = 0; k < wn; k++)
        if (Lg.glyphs[i].gid == textshape_arabic_cmap_gid(wcp[k])) isolated = 1;
      if (!isolated) substituted = 1; /* a non-isolated (joined) form appeared */
    }
    CHECK(substituted, "HarfBuzz substituted contextual forms (joining verified)");
    textshape_free(&Lg);
  }

  /* Mixed: RTL base with embedded Latin number run. */
  CHECK(textshape_layout("النسخة 2.4", 32, &L) == 0, "layout mixed ok");
  CHECK(L.base_rtl == 1, "mixed base RTL (arabic first)");
  CHECK(L.count >= 2, "mixed produced glyphs across runs");
  textshape_free(&L);

  textshape_shutdown();
  printf("\n%d checks, %d failures\n", checks, fails);
  return fails ? 1 : 0;
}
