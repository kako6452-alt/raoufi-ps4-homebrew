/*
 * hb_min.h — minimal HarfBuzz ABI declarations.
 *
 * The authoring environment has libharfbuzz at runtime but no dev headers, and
 * the PS4 target links the HarfBuzz portlib. HarfBuzz's C ABI is stable, so we
 * declare just the subset we use. The SAME declarations are used on host and on
 * PS4, so the exact code we test here is the code that ships. If you build with
 * the real HarfBuzz headers instead, delete this file and include <hb.h> /
 * <hb-ft.h>; the calls match the official signatures.
 */
#ifndef RAOUFI_HB_MIN_H
#define RAOUFI_HB_MIN_H
#include <stdint.h>

typedef uint32_t hb_codepoint_t;
typedef int32_t  hb_position_t;
typedef uint32_t hb_mask_t;
typedef int      hb_bool_t;
typedef uint32_t hb_script_t;   /* ISO-15924 tag; ABI is a 32-bit int */

typedef struct hb_buffer_t hb_buffer_t;
typedef struct hb_font_t   hb_font_t;
typedef struct hb_feature_t hb_feature_t;
typedef void (*hb_destroy_func_t)(void *);

typedef enum {
  HB_DIRECTION_INVALID = 0,
  HB_DIRECTION_LTR = 4,
  HB_DIRECTION_RTL = 5,
  HB_DIRECTION_TTB = 6,
  HB_DIRECTION_BTT = 7
} hb_direction_t;

/* ABI layout: 5 x 32-bit fields. We read codepoint + cluster. */
typedef struct {
  hb_codepoint_t codepoint;
  hb_mask_t      mask;
  uint32_t       cluster;
  uint32_t       var1;
  uint32_t       var2;
} hb_glyph_info_t;

/* ABI layout: 5 x 32-bit fields. We read x_advance + offsets. */
typedef struct {
  hb_position_t x_advance;
  hb_position_t y_advance;
  hb_position_t x_offset;
  hb_position_t y_offset;
  uint32_t      var;
} hb_glyph_position_t;

#define HB_TAG(a,b,c,d) ((hb_script_t)(((uint32_t)(a)<<24)|((uint32_t)(b)<<16)|((uint32_t)(c)<<8)|(uint32_t)(d)))
#define HB_SCRIPT_ARABIC HB_TAG('A','r','a','b')
#define HB_SCRIPT_LATIN  HB_TAG('L','a','t','n')
#define HB_SCRIPT_COMMON HB_TAG('Z','y','y','y')

hb_buffer_t *hb_buffer_create(void);
void         hb_buffer_destroy(hb_buffer_t *);
void         hb_buffer_clear_contents(hb_buffer_t *);
void         hb_buffer_add_utf8(hb_buffer_t *, const char *, int, unsigned, int);
void         hb_buffer_set_direction(hb_buffer_t *, hb_direction_t);
void         hb_buffer_set_script(hb_buffer_t *, hb_script_t);
void         hb_buffer_guess_segment_properties(hb_buffer_t *);
unsigned     hb_buffer_get_length(hb_buffer_t *);
hb_glyph_info_t     *hb_buffer_get_glyph_infos(hb_buffer_t *, unsigned *);
hb_glyph_position_t *hb_buffer_get_glyph_positions(hb_buffer_t *, unsigned *);
void         hb_shape(hb_font_t *, hb_buffer_t *, const hb_feature_t *, unsigned);

/* from hb-ft; ft_face passed as void* (FT_Face is a pointer, ABI-compatible). */
hb_font_t   *hb_ft_font_create(void *ft_face, hb_destroy_func_t destroy);
void         hb_ft_font_changed(hb_font_t *);
void         hb_font_destroy(hb_font_t *);

#endif
