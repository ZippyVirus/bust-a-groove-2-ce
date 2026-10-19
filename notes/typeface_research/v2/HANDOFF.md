# Lettering Studio revision 2

2026-10-19, America/Chicago.

The first implementation sourced retail shapes, but discarded the edge-color
ramp, thresholded small bitmap crops, resized them with nearest-neighbor sampling,
added square mask dilation, and encoded TTFs as pixel-row rectangles. Those choices
made the studio and editor fonts visibly jagged. This revision replaces that
pipeline instead of merely changing preview CSS.

## Source audit

Read-only USA BUST2.BIN sources inspected:

- All 18 select-name graphics, entry 13 children 41-43, using the original name UV table.
- All 18 matching VS name graphics, entries 51-85 child 4.
- Entry 11 child 1, Options and save/menu headings.
- Entry 8 child 3, gameplay display messages and counters; child 8, GAME OVER.
- Common entry 0 and score/menu entry 10 were also inspected. Their generic block
  alphabets were not substituted for this display lettering.

The generated pack contains the unmodified original crops and full-word graphics
in `references/`, exact per-glyph provenance in `font.json`, and a paired source
contact sheet. The studio now has a source-reference selector with 39 original
images (18 select, 18 VS, Options, gameplay, GAME OVER).

Original 3/4/5/! artwork replaces those previous approximations. J/Q/X were not
identified in the audited matching sheets. They remain marked reconstructions,
with tapered I/K strokes, curved hooks and O bowls as reference. Other reconstructed
digits/punctuation remain explicitly marked. This audit does not prove those
letters are absent everywhere in the game. Fonts are traced/normalized
reconstructions, not an exact recovered original full alphabet.

## Changes

- `tools/bag2font_vectors.py`: source coverage extraction, spline contour tracing,
  round outline caches, SVG assembly and supersampled palette-ramp texture rendering.
- `tools/bag2font.py`: integrates the new contour pipeline; quadratic TTF contours
  replace pixel rectangles. PNG masks are 8x coverage caches. Native CLI PNG/TIM,
  SVG, raw 4bpp and metadata exports remain available.
- `tools/font_assets/bag2_display.json`: corrected ampersand crop, additional
  Options/menu variants and original gameplay punctuation/counter sources.
- `tools/font_assets/text_studio.html`: curve-based smooth preview, 4x PNG and SVG
  download controls, native game-pixel toggle, actual 4bpp ramp quantization,
  embedded original reference textures. The default preview is no longer an
  enlarged low-resolution texture.
- Existing generated folder and ZIP are updated in place. No new disc folders.

## Validation

Eleven tests pass: declared character coverage, provenance, exact original reference
pixels, nonempty antialiased glyph masks, quadratic/off-curve TTF control points,
no pixel-row contour explosion, intermediate palette shades, real font loading,
TIM packing/padding/coordinates, CLUT/header preservation, Frida container import,
and JavaScript/Python encoder byte equality. A Pillow deprecation warning from the
existing select-icon module is unrelated to these changes.

Visually inspected generated editor fonts and glyph sheet. In Chrome, checked
the new smooth preview, reconstructed `jjs`, Frida 144x27 preset, native-pixel
toggle, unsupported-character error/disabled controls, and original-reference
selector. Multiline names now center each row with compact spacing; the ampersand
in Chichi / & / Sally is centered, with its original small size retained. Screenshots are kept here.

Ordinary CLI rendering from the generated pack needs only Pillow/NumPy. Rebuilding
the pack additionally needs FontTools, VTracer and aggdraw, supplied with the uv
command in `docs/BAG2_DISPLAY_TYPEFACE.md`.

The active Frida asset override and disc images were not changed, rebuilt,
booted or published by this task. Native-size exports from the new renderer
still need cold-boot validation before replacing a game label. Other in-progress
camera/title/icon edits in the shared checkout were left untouched.
