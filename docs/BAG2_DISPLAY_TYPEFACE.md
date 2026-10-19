# BAG2 Display CE lettering studio, revision 2

Updated 2026-10-19. The first renderer enlarged thresholded pixel masks and
added square outlines. Revision 2 traces curves from the original game artwork,
uses smooth contours in the browser and fonts, and retains the native color ramp
in exported game textures. It is a reconstruction from hand-lettered word images,
not a recovered complete original font. Original word-specific spacing and shapes
vary; the modular font normalizes proportions and spacing.

## Use

Open `BAG2_build/generated/typeface/BAG2_Lettering_Studio.html`. It works offline.
The existing localhost preview uses the same file, so refresh an already-open tab.

- Type words and choose the texture dimensions or a preset.
- The default preview shows smooth curves. **Show native game pixels** displays
  the actual low-resolution 4bpp output, enlarged without smoothing.
- **PNG (4x)** exports a transparent editing image at four times the game dimensions.
  **SVG** is resolution independent. **Game texture** exports a native-size TIM.
- **Original game references** displays unmodified original menu/name images.
  Character-select and VS versions are available separately for all 18 names.
- Orange character buttons and asterisks on the glyph sheet identify reconstructions.

Multiline names are centered with compact gaps, including a centered ampersand
for stacked names.

The tool only exports assets. Importing one into a game slot still needs the
correct upload coordinates, archive insertion, and an existing or new draw record.

## Original game sources

Everything is read from `extracted/USA/BUST2.BIN` without altering it.

- Character-select names: entry 13, children 41-43, with rectangles from overlay 5
  at `0x80096B00`, stride eight. These supply most letter shapes.
- Options / Sound Option / Memory Card / Load Save headings: entry 11, child 1.
  These supply additional lowercase e/m/n/o/p/v variants and an O without adjacent
  character-name fragments.
- VS names: entries 51-85, child 4, cross-checked against the corresponding
  select-screen names. All 18 pairs are exported as original references.
- Gameplay messages: entry 8, child 3, supplying F/V/W plus original 3/4/5 and !.
- GAME OVER: entry 8, child 8, supplying G.

`font.json` records the exact selected crop, source entry, other references,
shared cases, and provenance for each glyph. `references/` contains the original
crops and complete word graphics. `source_reference_sheet.png` pairs select and
VS lettering for visual comparison. Original crops are preserved pixel for pixel;
the scalable contours are traced approximations of those crops.

J/Q/X were not identified in the inspected matching display artwork. They are
reconstructed using the source's tapered I/K strokes, O bowls, and irregular
terminals. Q derives from O with a tail. Digits 0/1/2/6/7/8/9 and punctuation
`?.,:'` are reconstructed. Original 3/4/5/!, ampersand and hyphen are source-derived.
A missing glyph never silently falls back to a different system font.

## Rendering and font files

The source palette's intermediate colors are used to recover edge coverage before
tracing. The build uses VTracer spline contours with limited smoothing to remove
pixel stair steps. Round contour offsets replace square mask dilation.

The TTF files now contain quadratic curves, rather than horizontal pixel-row
rectangles. `BAG2DisplayCE-Regular.ttf` is monochrome; `BAG2DisplayCE-Color.ttf`
uses COLR/CPAL layers. Color-font support depends on the editor. Use SVG or the
studio for consistent colored lettering.

The pack has 70 visible characters plus space. Some letter cases share shapes;
this reflects the mixed-case hand lettering in the source images. PNG masks in
`glyphs/` are 8x coverage caches, including padding. Their scale, padding, path,
advance and baseline are recorded in `font.json`. Editing just a cache does not
change the vector preview. Change source crops or reconstruction paths and rebuild
when updating the font consistently.

Game textures remain 4bpp: transparency is index 0, rust is index 5, yellow is
index 15, and indices 7-14 supply the native transition ramp. Low-resolution TIM
output still has a finite pixel grid; smooth SVG/TTF output is independent of it.
Template exports preserve dimensions, all palette rows, upload coordinates and
PS1 semi-transparency bits.

## Commands

A font-pack build needs Pillow, NumPy, FontTools, VTracer and aggdraw:

```powershell
uv run --with pillow --with numpy --with fonttools --with vtracer --with aggdraw python tools/bag2font.py build
```

Ordinary rendering from an existing pack needs only Pillow and NumPy:

```powershell
python tools/bag2font.py render "Groove Mix!" --out BAG2_build/generated/typeface/custom/groove_mix
python tools/bag2font.py render "Chichi\n&\nSally" --out BAG2_build/generated/typeface/custom/chichi_sally --fit 160x64 --canvas 160x64
```

CLI renders export native PNG, SVG, TIM, packed `.4bpp` pixels and JSON metadata.
The studio's PNG is explicitly 4x instead. Widths are padded to a multiple of four
pixels for TIM packing. `--template FILE.tim` fits an existing 4bpp TIM and preserves
its headers/palette. It replaces that texture's entire pixel payload, so use an
individual label template rather than a sheet containing unrelated graphics.

`--image-xy X Y` uses VRAM word coordinates for X; `--clut-xy X Y` sets the palette.
Default zero positions are standalone export placeholders, not tested safe slots.

## Frida import

Frida's existing loader expects 144x27, no CLUT, image position (832,482):

```powershell
python tools/bag2font.py render "Frida" --out BAG2_build/generated/typeface/import/frida_select --fit 144x27 --canvas 144x27 --image-xy 832 482 --no-clut
```

To use the new texture in a disc build, copy its TIM to
`BAG2_build/generated/frida_assets/frida_out/select_name_label.tim`, then use the
normal candidate build/test workflow. The ready-made override takes priority;
otherwise the select-art generator assembles Frida from the current font pack.
This revision updated the studio/font pack only. It did not replace the active
Frida override, rebuild a disc, or change a memory card.

## Verification

Eleven tests pass with:

```powershell
uv run --with pillow --with numpy --with fonttools --with vtracer --with aggdraw python tools/test_bag2font.py
```

Coverage includes every declared character, exact retail reference pixels,
nonempty antialiased coverage masks, real off-curve TTF control points, native
palette edge shades, packed TIM round trips, template palette/header preservation,
Frida container insertion, export bounds, actual font rasterization, and byte
agreement between the browser and Python TIM encoders. Browser previews, source
reference selection, pixel-preview mode, preset sizing and invalid-character
handling were checked visually. The revision's new game textures have not yet
been cold-boot tested in a disc.
