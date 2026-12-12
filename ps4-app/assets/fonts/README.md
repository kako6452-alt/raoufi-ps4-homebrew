# Fonts

- `DejaVuSans.ttf`, `DejaVuSans-Bold.ttf` — bundled. Cover **English** (Latin)
  and **Arabic**. DejaVu Sans includes the Arabic `init/medi/fina` joining
  tables, so Arabic letters connect correctly via HarfBuzz.

## Arabic rendering

Arabic works out of the box with the bundled DejaVu Sans. The text engine
(`source/textshape.c`) does:

1. **HarfBuzz** shaping — applies the font's GSUB so letters take their
   initial / medial / final connected forms (verified in `tests/test_shape.c`:
   isolated glyph ids are substituted for contextual ones).
2. **bidi-lite** — right-to-left ordering, with embedded Latin/number runs kept
   left-to-right (the "equivalent solution" to FriBidi for this app's strings).
3. **FreeType** — rasterizes each shaped glyph by its glyph index.

### Nicer Arabic (optional)

DejaVu's Arabic is functional but plain. For a nicer typeface, drop one of
these into this folder and add it in `homebrew.gp4`; `render.c` prefers it
automatically:

- `Amiri-Regular.ttf` — https://github.com/alif-type/amiri (OFL)
- `NotoNaskhArabic-Regular.ttf` / `NotoSansArabic-Regular.ttf` — Google Noto (OFL)
