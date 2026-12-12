/*
 * textshape.h — Arabic-capable text layout for RAOUFI PS4.
 *
 * Pipeline: UTF-8 -> codepoints -> bidi-lite run ordering -> HarfBuzz shaping
 * (connected Arabic letters via the font's GSUB) -> FreeType glyph raster.
 *
 * The shaping/ordering logic is SDL-independent and host-tested. render.c
 * uploads the resulting glyph bitmaps to SDL textures and blits them.
 */
#ifndef RAOUFI_TEXTSHAPE_H
#define RAOUFI_TEXTSHAPE_H

typedef struct {
  unsigned char *gray;   /* 8-bit coverage bitmap, w*h, or NULL for blanks */
  int w, h;              /* bitmap size in pixels */
  int left, top;         /* FreeType bearings (left, top from baseline) */
  int pen_x;             /* x position within the line, visual left-to-right */
  unsigned gid;          /* shaped glyph index (after HarfBuzz substitution) */
} TsGlyph;

typedef struct {
  TsGlyph *glyphs;
  int      count;
  int      width;        /* total advance width in pixels */
  int      ascent;       /* font ascent in pixels (for baseline placement) */
  int      height;       /* line height in pixels */
  int      base_rtl;     /* 1 if the line's base direction is RTL */
} TsLine;

/* Load fonts. arabic_path may be NULL (then Arabic falls back to the Latin
 * face and will render unjoined .notdef — a correct Arabic font is required
 * for connected letters). Returns 0 on success. */
int  textshape_init(const char *latin_path, const char *arabic_path);
void textshape_shutdown(void);

/* 1 if an Arabic face was successfully loaded. */
int  textshape_has_arabic(void);

/* Lay out a UTF-8 string at pixel size px. Produces visual-order glyphs with
 * pen_x offsets. Returns 0 on success; fills 'out'. Free with textshape_free. */
int  textshape_layout(const char *utf8, int px, TsLine *out);
void textshape_free(TsLine *line);

/* ---- exposed for unit testing (pure logic, no fonts) ---- */
/* Classify a codepoint: 'R' Arabic, 'L' Latin/strong-LTR, 'N' neutral. */
char textshape_class(unsigned cp);
/* Decode UTF-8 into codepoints; returns count, writes up to cap entries. */
int  textshape_utf8_decode(const char *s, unsigned *out, int cap);
/* Base direction of a codepoint array: 1 if RTL (first strong char Arabic). */
int  textshape_base_rtl(const unsigned *cp, int n);
/* Isolated (cmap) glyph index for a codepoint in the Arabic face, or 0.
 * Used by tests to prove HarfBuzz substituted a contextual (joined) form. */
unsigned textshape_arabic_cmap_gid(unsigned cp);

#endif
