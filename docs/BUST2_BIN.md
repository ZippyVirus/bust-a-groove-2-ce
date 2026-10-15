# BUST2.BIN: the game's data archive [USA unless noted]

One 80,300,032-byte file holding almost all game data except audio (XA/) and the opening video (STR/).
It has **no filenames**: everything is addressed by **entry number**, and the exe/overlays hold tables of entry numbers.
Status tags as in RESEARCH.md: **Confirmed**, **Likely**, **Unknown**. Last updated 2026-10-14.

## 1. Container format "DF2_" **Confirmed** (all entries, both regions)
```
0x00  char[4]  "DF2_"
0x04  u32      entry count N          (USA 501, JPN 467)
0x08  N x { u32 offset; u32 size }    (byte offsets from the start of BUST2.BIN, little-endian)
```
- Entries are contiguous; each starts at the previous end rounded up to 0x800 (one CD sector, so the game can read
  an entry with whole-sector CD reads). First data entry at 0x1000.
- Top-level entry types [USA]: `DFS_` 494, `DBI_` 5, `BPE_` 2.

## 2. What can be inside an entry
| Magic (first bytes) | What | Notes |
|---|---|---|
| `DFS_` | nested archive | same layout as DF2_ (count, then offset/size pairs), offsets relative to the DFS_ start. Most entries are one of these. |
| `DBI_` | code overlay (MIPS code loaded at run time) | `DBI_`, u32 body size, u32 BSS size. RESEARCH.md → Overlays |
| `BPE_` | compressed entry | Byte Pair Encoding; size field is **big-endian**. tools/bpe.py |
| `10 00 00 00` | TIM image (PS1 texture) | tools/tim2png.py; 38 of 801 are palette-only (no pixels): that is why tim2png reported 38 failures |
| `pBAV` | VAB sound bank | not parsed yet |
| `SEDT` | unknown (190 blocks) | **Unknown** |
| `NN 00 00 00 FF FF FF FF` | 3D model (node count, then -1 = "no parent") | MODEL_FORMAT.md, tools/bag2model.py |
| `NNNN 00 00 1C 00 00 00` | animation clip list | MODEL_FORMAT.md → Animation (**Likely** for blocks not yet decoded) |

Whole archive, recursively [USA]: 2,023 items, 1,524 leaves (TIM 801, SEDT 190, DBI_ 104, other 429).

## 3. Entry map [USA]
"18 characters" = 12 regular + 6 hidden; "x2" = each character twice (player-1 and player-2 copies, or two costumes).

| Entries | Contents (sub-items) | Role | Status |
|---|---|---|---|
| 0 | DFS_ [2 TIM] | ? (overlay mode 5 points here but it isn't code) | Unknown |
| 1 | DFS_ [2 SEDT] | ? | Unknown |
| 2-6 | DBI_ | top-level code overlays: #2 title/options/credits, #3 **stage play + ending**, #4 game flow, #5 character select, #6 mode 1 | Likely (roles from strings + mode table) |
| 7-14 | small DFS_ (TIMs, SEDT), 9 and 13 BPE_ | menus / UI graphics? | Unknown |
| 15-50 | 36 x DFS_ [2 non-TIM blocks] | 18 characters x 2; first block looks like an animation clip list. Loaded via u16 table exe `0x80056704` (2 per character) at `0x80031480` | Unknown role, table Confirmed |
| 51-86 | 36 x DFS_ [2-6 TIM] | 18 characters x 2, images only (portraits / select screen?) | Unknown (USA-only content) |
| 87-122 | 36 x DFS_ [DBI_, 2 SEDT, 2-4 TIM] | **main costume**: character code overlay + textures. Texture entry = model entry - 36 | Confirmed |
| 123-158 | 36 x DFS_ [model, animation, extras] | **main costume 3D models + dances** | Confirmed |
| 159-194 | as 87-122 | **second costume** code + textures | Confirmed |
| 195-230 | as 123-158 | **second costume** models + dances | Confirmed |
| 231-245 | 15 x DFS_ [DBI_, SEDT, 6-14 TIM, model, camera/anim] | **stages** (see section 4) | Confirmed |
| 246-251 | small TIM-only DFS_ | ending show: font + Japanese script text images (Bi-O's ending seen) | Likely |
| 252-498 | repeating groups: DBI_ block, model, many 1-TIM entries | **cut ending show** (host, props, Japanese interview images) | Confirmed (ENDINGS.md) |
| 499-500 | DFS_ [model, animation], identical size | ? | Unknown |

Main-costume model entries per character (**Likely**, from theme order): 0 Heat 129, 1 Strike 143, 2 Comet 127,
3 Tsutomu 145, 4 Kelly 133, 5 Shorty 141, 6 Pander 137, 7 Kitty-N 135, 8 Hiro 131, 9 Bi-O 123, 10 Capoeira 125, 11 Robo-Z 139.

## 4. Stages (entries 231-245)
Each stage entry: `[0]` DBI_ stage code, `[1]` SEDT, `[2..]` TIM textures, then the model, then a camera/animation block.

The game picks the entry through the **stage table** at exe `0x80056958` (u16 per stage number, read by the scene
loader at `0x800341ac`-`0x800341c4`; random-of-3 list at `0x80056974` read at `0x80034170`). **Confirmed (static).**
The full stage-number → entry list is in ANSWER_KEY_STAGES.md while Dylan works through it (ASSIGNMENTS A10);
it moves here afterwards. Stage number = character number (0 Heat ... 11 Robo-Z, 12 ending TV studio); stage 6 (Pander) = random of 238/239/240,
which differ only in the TV photo textures. **Confirmed** (static + DuckStation breakpoint + Dylan's identification).

## 5. How the game finds entries
No names: code builds a table address (`lui`+`addiu`), reads an entry number, and calls the loader `0x8001F5E8`.
| Table (exe) | USA | JPN | Used for |
|---|---|---|---|
| overlay mode → entry | `0x80052CBC` | `0x80051934` | top-level code overlays (#2-#6) |
| character model (costume x 18) | `0x80056850` | `0x80055258` | 123-158 / 195-230 |
| character overlay, P1 / P2 | `0x80056778` | `0x80055180` | 87-122 / 159-194 |
| ending host per winner | `0x80056808` | `0x80055210` | ending show |
| ending props per winner | `0x80056910` | `0x80055318` | ending show |
| stage (0-12) | `0x80056958` | `0x80055360` | 231-245 |

## 6. Regional differences
345 USA entries are byte-identical to a JPN entry; 156 USA-only; 122 JPN-only. JPN numbering differs (467 entries),
so never reuse a USA entry number on JPN. Details: REGIONAL_DIFFERENCES.md.

## 7. Texture export (2026-10-14)
All 801 TIMs: `tools\bag2textures.py` → `BAG2_decoded\textures_USA\` (one zip per group + index.csv with VRAM positions).
763 images, 3,000 PNGs counting palette variants; 38 palette-only TIMs listed in index.csv without a PNG.

## 8. Tools (in `C:\Bust a Groove 2 CE\tools\`)
`bust2bin.py` list/extract/compare top-level entries · `bust2inv.py` recursive inventory · `bpe.py` decompress ·
`tim2png.py` TIM → PNG (`--dump`) · `bag2gltf.py` models → .glb · `overlays.py` DBI_ code overlays · `build.py` rebuild.
