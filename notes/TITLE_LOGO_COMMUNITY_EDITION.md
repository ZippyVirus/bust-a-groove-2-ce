# Title logo: Community Edition subtitle

2026-10-15. USA source files; **static analysis only**. No title patch has been
enabled and no artwork has been changed.

## Recommended approach

Use the user's proposal: retain the original two logo textures and draw two
additional **176x50** texture panels underneath. This separates the new caption
from the existing logo and avoids changing its source-image dimensions.

Allocate the full 50 rows, but initially put the caption within the **upper
20-24 rows**, leaving the rest transparent. In the settled title layout, the
logo occupies rows 25-74 and the first menu item starts at row 104: only 29
rows separate them. A caption visible through all 50 rows, starting at y=75,
would overlap the first menu item by 21 rows.

Two full-width panels give a combined **352x50** canvas. At the title screen's
512x240 logical resolution, x=80 and x=256 center that canvas. Alternatively,
draw widths 176 and 135 at x=105 and x=281 to match the original logo's span,
leaving the unused part of the second 176-pixel texture transparent/cropped.
The original logo is drawn 311 pixels wide; its second texture stores 136
pixels but the game samples only 135.

This adds room for artwork; scaling the existing logo alone would also scale
its letters and would not create a new subtitle area.

## Original source and drawing evidence

- BUST2.BIN entry **14** is an uncompressed DFS_ archive with seven children:
  child 0 is SEDT and children 1-6 are TIMs.
- `/14/2`, exported as `14_2.png`, is the left logo: **176x50**, 4-bit indexed.
  VRAM pixel rectangle: `(704,120,44,50)` in 16-bit VRAM-word units.
  CLUT: `(528,333,16,1)`.
- `/14/3`, exported as `14_3.png`, is the right logo: **136x50**, 4-bit indexed.
  VRAM pixel rectangle: `(517,195,34,50)`. CLUT: `(528,332,16,1)`.
- The title init is in overlay **2**, at `0x800987F8`. It reads the archive
  number **14** from `0x8009C788` at `0x8009886C`, loads it, then calls the TIM
  loader `0x800302CC` at `0x800988B8`, beginning with child 1.
- Its six TIM descriptors start at **`0x8009C638`**, stride 0x30. Logo descriptors
  are `0x8009C668` and `0x8009C698`. The terminator is at `0x8009C758`.
- Settled logo drawing: `0x8009A208`-`0x8009A3AC`.
  Left sprite x=105 (`0x69`), right sprite x=281 (`0x119`), both y=25 (`0x19`).
  Drawn widths are 176 (`0xB0`) and 135 (`0x87`); height is 50 (`0x32`).
- The common height is established at `0x8009A264`, then used by both sprites.
  Another branch at `0x8009A3B0` uses animated quad rendering and establishes
  height at `0x8009A3C0`. An additional animated path uses the same logo
  descriptors at `0x800991CC`-`0x80099360`, with height at `0x800991DC`.
- Animated quads call `0x8009AE4C`; settled sprites use `0x8004AF6C` to set up
  their draw mode. A subtitle must be included in the intended title phases,
  rather than assuming there is only one logo-drawing site.
- The first settled menu item has y=104 (`0x68`) at `0x8009A5A8`.

## Candidate space for the extra panels

All coordinates below are **VRAM words**, except texture dimensions and UVs.

| Resource | Pixel size | VRAM pixel rectangle | Texture-page origin | UV |
|---|---|---|---|---|
| New left panel | 176x50, 4-bit | (704,184,44,50) | (704,0) | (0,184) |
| New right panel | 176x50, 4-bit | (768,184,44,50) | (768,0) | (0,184) |
| New left palette | 16 colors | (768,240,16,1) | n/a | n/a |
| New right palette | 16 colors | (768,241,16,1) | n/a | n/a |

**Confirmed static:** these four rectangles do not intersect any declared TIM
pixel/palette rectangles in entry 14, nor in common menu/font banks 0,7,8.
Each new image fits inside one 256x256 texture page. The first is immediately
below the existing copyright TIM, whose upload ends at row 183.

Use matching palettes on both halves if the caption crosses their seam. For
transparency, use a palette entry whose PS1 color word is `0x0000`; PNG alpha
alone does not establish the TIM palette/index representation.

Reproduce the source and rectangle checks:

```
python tools/bag2title.py --out notes/title_research
```

The evidence JSON is `notes/title_research/audit.json`. This conservative
rectangle check does not establish which common banks are resident, and cannot
rule out runtime GPU copies or later writes. The proposed VRAM space still needs
an emulator check.

## Loading and drawing changes required

1. Append the two new TIMs as children **7 and 8** of entry 14. Keep children 0-6
   byte-identical. Rebuild the DFS_ table from seven entries to nine.
2. Load both additional pixel and CLUT rectangles during title initialization.
   The existing loader stops after six TIM descriptors. Merely appending the
   TIMs will not load them.
3. Either relocate/extend the descriptor array and update every reference, or
   add a dedicated two-TIM loading hook. The current terminator is followed by
   the archive-number field at `0x8009C788`: **there is no room to insert two
   descriptors in place without relocating subsequent data**. Do not overwrite
   this area just because the terminator contains zeros.
4. Add two subtitle draw calls using the new texture pages, UVs and CLUTs.
   For the first proof of concept, show the caption only once the logo settles
   (`0x80191CD4 == 10` in the draw branch at `0x8009A1F4`-`0x8009A204`). Later
   it can follow the logo's position and animated height through the other paths.
5. Use y=75, x=80/256 for a centered 352-pixel caption, keeping actual lettering
   within its first 20-24 rows. Transparent lower rows can be sampled without
   visually covering the menu. A full 50-pixel visible caption needs a revised
   layout, including spacing of all five menu items and the bottom copyright.
6. Locate and verify RAM/code storage for the hooks and new descriptors before
   writing them. No free-code region is established by this investigation.

Each new 4-bit TIM with its own 16-color CLUT is **4,464 bytes**. Two add 8,928
bytes, and two extra DFS_ table entries add 16 bytes: minimum archive growth is
**8,944 bytes**, before any alignment changes. Entry 14 currently has only
**1,136 bytes** of padding before entry 15, so the larger entry cannot simply
overwrite its current allocation.

Unlike entry 13 used by character select, entry 14 is not BPE_-compressed. This
subtitle approach therefore needs archive rebuilding and loader/draw hooks,
but does not itself need a BPE compressor. The existing equal-length `.patch`
pipeline alone cannot grow the archive. Relocate the enlarged entry with a
DF2_ table update, or repack the archive, using build copies.

## Alternative: taller original textures

Making the original logo images taller is possible in principle, but it is
less convenient here. Extending `/14/2` downward immediately reaches `/14/4`
(copyright) at VRAM y=170, and `/14/3` starts at y=195 with only 61 rows before
the 256-row texture-page boundary. Both texture placement and the hard-coded
50-pixel draw sizes would need attention, including the animated paths.
The separate subtitle panels avoid those particular changes.

## Verification still needed

- Runtime VRAM availability and RAM/stack clearance for the enlarged entry.
- Caption placement during initial title appearance, menu selection, transition
  out, and return from options/attract mode.
- Original title/menu/copyright pixels unchanged after loading the new panels.
- Palette matching, transparency, and the join between the two halves.
- Coexistence with the icon changes: they belong to different resource banks
  and screen states, but transitions must still be exercised.

No runtime success is claimed. This note identifies a concrete implementation
route and its remaining checks; it does not contain an enabled game patch.
