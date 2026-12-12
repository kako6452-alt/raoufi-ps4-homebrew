# Fonts

- `DejaVuSans.ttf`, `DejaVuSans-Bold.ttf` — bundled. Cover **English** and
  **Swedish** (Latin) correctly.

## Persian (فارسی)

For correct Persian you need two things:

1. **A Persian-capable font.** Add `Vazirmatn-Regular.ttf` here (from
   https://github.com/rastikerdar/vazirmatn) and uncomment its line in
   `homebrew.gp4`. `render.c` already tries to load it.
2. **Complex-script shaping.** SDL_ttf draws glyphs one by one and does **not**
   join Arabic-script letters or apply bidi. Without a shaping pass, Persian
   appears as isolated, unjoined glyphs. Proper rendering requires integrating
   **HarfBuzz** (shaping) + **FriBidi** (bidi ordering). The `shape_fa()` hook in
   `render.c` is where that goes. This is the main known limitation of the
   native app and is tracked in the top-level README.
