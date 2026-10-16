# Separate icons for the six secret characters

2026-10-15. USA source archive. **Confirmed static** means checked against the
original archive and MIPS instructions. **Runtime unverified** means no successful
DuckStation memory/VRAM read was obtained in this session. No game patch is enabled.

## Result

The menu already has 18 independent icon records. Character IDs 12-17 all select
the same 44x28 rectangle. Five additional rectangles plus replacing the original
question-mark artwork can supply six distinct icons. No roster expansion is needed.

A candidate layout fits the five extra rectangles into gaps in the existing
4-bit texture page. It does not require relocating any existing menu image.
This is a static layout proposal, not an emulator-tested implementation.

Reproduce the table and collision audit:

```
python tools/bag2icons.py --out notes/icon_research
```

Outputs: `notes/icon_research/audit.json` and `vram_plan.svg`.

## Icon selection: exact evidence

- BUST2.BIN entry 5, the character-select overlay, starts at file offset `0x7E800`.
  Its 12-byte DBI_ header precedes the body, mapped at `0x8008F6C0`.
- At `0x8008F814`, init passes the table at `0x80096A30` to `0x80092274`.
- The table contains 18 four-byte records `{u, v, width, height}`.
  IDs 12-17 each contain `2C 8C 2C 1C`, or `(44,140,44,28)`.
- The table occupies BUST2.BIN `0x85B7C` through `0x85BC3` inclusive.
- `0x800922D8`-`0x800922E8` copies each four-byte record into its own runtime
  object at +0x0C. The loop advances the object by 0x1C, the source by 4, and
  processes all 18 records (`0x800924D0`-`0x800924E4`).
- Grid drawing at `0x80092988` loops over 18 objects and reads their individual
  UV, size, palette and texture page at `0x800929F0`-`0x80092A2C`.
- Locked entries have a separate override to `(44,168,44,28)` at
  `0x800924B4`-`0x800924CC`. Replacing the shared question-mark cell does not
  itself replace this locked-entry graphic.

Thus the six-way sharing is duplicated coordinates in data, rather than a single
hard-coded sprite for every secret character. The ID-to-name correspondence for
the six secret characters has not been independently verified here. Do not assign
the six names to IDs merely from their order in the conversation.

## Texture and VRAM

- Source: BUST2.BIN `/13/bpe/1`, decoded to the user-supplied `13_bpe_1.png`.
- Entry 13 is BPE_-compressed, containing a 44-child DFS_ archive.
- TIM 1 is 4-bit indexed, 88x224 pixels, with one 16-color palette.
- Pixel upload: VRAM `(512,256)`, width **22 VRAM words**, height 224.
- Palette upload: VRAM `(512,480)`, width 16 words, height 1.
- Original TIM size: 9,920 bytes.
- The menu's generic TIM loader reads sizes from the TIM header. `0x800928B8`-
  `0x800928CC` loads TIMs beginning at child 1 through descriptor table
  `0x80096820`; it reaches children 1-10 in order. TIM descriptors are 0x30 bytes.
- Main loader `0x8002FF80` reads the TIM pixel rectangle and derives its UV,
  page and size (`0x800301DC`-`0x80030278`). The grid cell sizes come from the
  separate four-byte icon table, so widening TIM 1 need not stretch the icons.

The existing image cannot simply become three columns of contiguous icons:
neighboring TIMs already occupy part of the area immediately to its right.
Instead, use gaps in that page:

| Character ID | New UV rectangle | Table RAM address | BUST2.BIN offset |
|---|---|---|---|
| 12 | keep (44,140,44,28), replace its artwork | 0x80096A60 | 0x85BAC |
| 13 | (112,144,44,28) | 0x80096A64 | 0x85BB0 |
| 14 | (156,144,44,28) | 0x80096A68 | 0x85BB4 |
| 15 | (200,144,44,28) | 0x80096A6C | 0x85BB8 |
| 16 | (112,172,44,28) | 0x80096A70 | 0x85BBC |
| 17 | (156,172,44,28) | 0x80096A74 | 0x85BC0 |

The proposed extra rectangles correspond to these VRAM word rectangles:
`(540,400,11,28)`, `(551,400,11,28)`, `(562,400,11,28)`,
`(540,428,11,28)`, `(551,428,11,28)`.

**Confirmed static:** none intersects any pixel or CLUT rectangle declared by
any of entry 13's TIMs. All are within the same page as the original icons and
above the palette region. `bag2icons.py` checks these conditions against the
source bytes, with assertions for the original dimensions and shared records.

## Proposed implementation

1. Expand TIM 1 from 88x224 to **244x224**, retaining its origin and palette.
   Pixel width in its header becomes 61 VRAM words; update its block length too.
   New TIM size: **27,392 bytes**, an increase of **17,472 bytes**.
2. Copy the old pixel indices exactly into the original 88 columns. Preserve
   the raw indices for neighboring TIMs 2,3,5,6,7 in the portions covered by
   the expanded rectangle. Their later ordinary uploads should then reproduce
   the same data. Fill unused gaps with the original palette's transparent
   index, not an assumed index zero. Keep every original CLUT unchanged.
3. Replace the question-mark artwork with one new 44x28 icon; place the other
   five at the UV positions above, using the original icon palette initially.
   Six final artworks are required even though only five extra cells are needed.
4. Change the five coordinate records for IDs 13-17 in overlay 5. Keep the
   existing width/height bytes and palette/page setup. No instruction rewrite
   appears necessary for this approach.
5. Rebuild the DFS_ child offsets/sizes, recompress entry 13 to BPE_, and update
   the outer DF2_ entry. Validate every unchanged child byte-for-byte.
6. Package the changes through a reproducible build step operating on copies.

The existing `tools/bpe.py` **only decompresses**. `tools/build.py` applies equal-
length byte replacements and is **not** an archive repacker. PNG editing alone
cannot implement this change. Entry 13 currently has only **725 padding bytes**
before entry 14, so do not assume the recompressed replacement fits in place.
A repacker, relocation of entry 13 with a table update, or sufficient compression
must handle its final size.

## Remaining verification

- Runtime VRAM: confirm the proposed gaps remain unused on entry, selection,
  confirmation, both players, costumes, and transitions. TIM headers alone do
  not prove that no later GPU operation or another resource writes there.
- Temporary RAM: entry 13 is decompressed after its compressed copy. Original
  addresses implied by `0x80092858`-`0x8009287C` are compressed data at
  `0x80096FCC`, output at `0x800F8CF8`, output end `0x801DE950`. With unchanged
  compressed size, the larger package would end at `0x801E2D90`. Actual output
  start also moves when compressed size changes. Measure stack/work-buffer
  clearance; the TIM wrapper reserves `0x15058` stack bytes. These arithmetic
  bounds are not a demonstrated runtime allocation guarantee.
- Confirm which secret-character name belongs to each ID before assigning art.
- First runtime proof should redirect one secret character to a different
  existing icon, demonstrating independent selection without an asset rebuild.
  Then test six clearly distinguishable temporary icons before final artwork.
- Keep IDs 0-11 and the locked-entry graphic unchanged; inspect P1 and P2.
- Separate portrait, profile, name and versus-screen resources are outside this
  table. This investigation covers the character-select grid icons in the image.

DuckStation accepted a TCP connection on port 2346 but did not answer the
debugger memory requests, including after the user closed settings. The debugger
was disconnected; no memory writes, breakpoints, or game-file changes were made.
