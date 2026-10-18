# BAG2 Display CE typeface and lettering tools

Created 2026-10-17. This is an editable modular reconstruction of the display
lettering used in the character names, Options graphics and other BAG2 screens.
The inspected name/title assets store whole words, not a complete original font.
The pack isolates letter fills, normalizes their sizes, and rebuilds the shared
yellow/rust outline style. It does not reproduce every original word's custom
spacing, proportions or outline pixels exactly.

## Use the visual composer

Open `BAG2_build/generated/typeface/BAG2_Lettering_Studio.html` in a browser.
It is self-contained and works from a local file without a server or connection.

1. Type text, using actual line breaks for stacked names.
2. Choose a natural-size, title-panel, Frida-label or custom-size preset.
3. Adjust spacing if needed, then download a transparent PNG or a 4-bit TIM.
4. Import the texture into its intended asset slot. The tool does not change a disc.

The font pack also contains:

- `BAG2DisplayCE-Regular.ttf`: ordinary monochrome font for image editors.
- `BAG2DisplayCE-Color.ttf`: a COLR/CPAL font with yellow fill and rust outline.
  Editors without color-font support may show a monochrome fallback.
- `glyphs/uXXXX.png`: editable grayscale fill masks, one per character.
- `font.json`: advances, vertical placement, palette, kerning and source evidence.
- `glyph_atlas.png` and `glyph_atlas.json`: transparent atlas and cell/metric records.
- `glyph_sheet.png`: labeled atlas preview. An asterisk marks reconstructed shapes.
- `specimen.png` and `samples/`: assembled words and example PNG/TIM exports.

There are 70 visible glyphs: A-Z, a-z, 0-9, `&-!?.,:'`, plus a spacing character.
Several letter cases share the same shape. Distinct b/c/h/k/p/r/s variants were
extracted where the source gives a suitable alternative. This is deliberately a
mixed-case display style rather than a uniform block alphabet.

## Source evidence and limitations

- Name crops: USA `BUST2.BIN` entry 13, children 41-43. Name rectangles come from
  overlay 5's table at RAM `0x80096B00`, stride eight. The recipe records the exact
  name index and crop used for each letter.
- F, V and W shapes: entry 8, child 3, from gameplay lettering in another palette.
- G shape: entry 8, child 8, from GAME OVER lettering.
- The matching Options/Load Save headings are visible in entry 11, child 1.
- A-Z except J/Q/X use source letter shapes. J and X were drawn as angular
  strokes; Q uses the source O with a new tail. These are approximations.
- Digits and the added punctuation `!?.,:'` are newly drawn approximations.
  Ampersand and hyphen use retail shape crops.
- Each glyph's `provenance` distinguishes retail-derived shapes, shared cases
  and reconstructed artwork. Source-derived glyphs are isolated/scaled/reoutlined,
  not unchanged copies of complete original name graphics.
- Source CLUT colors come from the retail select-name TIM. The renderer uses
  transparent index 0, opaque rust index 5 and yellow index 15. Normal exports
  keep the native 5-bit palette words. Template imports preserve palette words,
  including the PS1 semi-transparency bit, rather than treating duplicate RGB
  colors as interchangeable.
- No unknown glyph is silently replaced by a system-font character.

## Command-line assembly

From the project root:

```powershell
python tools/bag2font.py render "Groove Mix!" --out BAG2_build/generated/typeface/custom/groove_mix
python tools/bag2font.py render "Chichi\n&\nSally" --out BAG2_build/generated/typeface/custom/chichi_sally --fit 160x64 --canvas 160x64
```

Each render creates `.png`, `.tim`, `.4bpp` and `.json` files. The raw file uses
the PS1 low-nibble-first pixel order. The JSON records dimensions and upload
coordinates. TIM widths are padded to a multiple of four pixels; content is not
stretched to fill that padding. Multiline text is left-aligned within its natural
block; fixed canvases center the whole block. Fit preserves aspect ratio and uses
nearest-neighbor resampling, matching the pixel masks.

`--image-xy X Y` uses VRAM word coordinates for X. `--clut-xy X Y` supplies an
aligned palette upload rectangle. Default zero coordinates are placeholders for
standalone assets, not a declaration that those VRAM locations are safe in-game.

To replace an existing compatible 4bpp TIM, supply `--template path/to/file.tim`.
This automatically fits the existing canvas and preserves its dimensions, header,
all palette rows and upload coordinates. The first palette row supplies the color
mapping. Do not use this for an 8bpp portrait or a texture sheet containing other
graphics: the rendered text replaces the entire image payload. A no-CLUT template
assumes the game's native name-label palette. The tool preserves that structure.

## Drop-in Frida select-label import

The Frida label loader expects a **144x27 4bpp TIM without a CLUT**, uploading to
VRAM (832,482). A generic TIM containing a CLUT is incompatible with its fixed
header offset. The composer’s Frida preset and this command produce the correct
layout:

```powershell
python tools/bag2font.py render "Frida" --out BAG2_build/generated/typeface/import/frida_select --fit 144x27 --canvas 144x27 --image-xy 832 482 --no-clut
```

Frida now uses the typeface-generated "Frida" label by default. To supply an
explicit replacement label instead, copy its TIM to:

`BAG2_build/generated/frida_assets/frida_out/select_name_label.tim`

Then build with `python tools/ce_build.py build --experiment frida` and cold-boot
the candidate as required by `docs/BUILD_WORKFLOW.md`. The existing
`build_frida_select_art.select_blob()` now accepts this optional ready-made label,
checks its exact format/size/position, and retains the existing load/draw records.
Without the optional file, it assembles "Frida" from the typeface. Moving or
removing the optional file restores the generated typeface label on the next build.

The `import/frida_select.tim` file is an example export. The active override is
`BAG2_build/generated/frida_assets/frida_out/select_name_label.tim`; it contains
the same typeface-generated "Frida" label.

For other labels, use the matching texture slot and palette. Adding a brand-new
panel still needs archive insertion and game code to load and draw it. A TIM alone
does not add a draw call.

## Rebuild and edit the font pack

The recipe is `tools/font_assets/bag2_display.json`. It contains source crop
coordinates and project-drawn polygon recipes. The source game archive is read
only. Generated artwork stays under the ignored `BAG2_build/generated/typeface/`.

The full build requires Pillow, NumPy and FontTools. With the existing uv runtime:

```powershell
uv run --with pillow --with numpy --with fonttools python tools/bag2font.py build
```

`python tools/bag2font.py build --no-ttf` needs only Pillow and NumPy. Ordinary
renders also do not need FontTools.

Edit a glyph mask or `font.json` to change subsequent CLI renders. A full `build`
regenerates and overwrites the pack from the recipe. To retain a change across
builds, update the recipe or its generator. The offline studio embeds a snapshot
of the glyphs when built; it does not reread edited PNGs from disk.

## Actual checks

`uv run --with pillow --with numpy --with fonttools python tools/test_bag2font.py`
passed eight tests covering complete declared coverage/provenance, unsupported
characters, packed TIM round trips/padding, VRAM bounds, multiple CLUT-row and
header preservation, no-CLUT imports, Frida label-container insertion and invalid
label rejection, actual TTF/COLR loading/rasterization, and JavaScript/Python TIM
encoder byte equality with and without a CLUT.

The original source crops, atlas and generated specimens were visually inspected.
The offline studio was opened in Chrome and its multiline preview, Frida preset,
unsupported-character error and disabled export controls were checked. The
browser automation's download event timed out, so a completed browser download
was not verified. Its binary encoder was separately checked byte for byte against
the Python exporter. No new disc was built or booted for this font-only task;
in-game rendering of an imported new label still needs the normal cold-boot test.
