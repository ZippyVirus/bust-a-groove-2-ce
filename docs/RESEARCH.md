# RESEARCH.md: Verified findings

Status tags: **Confirmed**, **Likely**, **Unknown**. Region tags: [USA], [JPN], [both].
Session-2 playback findings are kept in ANSWER_KEY_SESSION_2.md until we've walked through them together; they'll be merged here afterwards.
The 3D model format has its own document: **MODEL_FORMAT.md** (summary below). The endings have their own: **ENDINGS.md** (summary below).

## Source images
- [USA] `Bust A Groove 2 (USA).bin/.cue`: one MODE2/2352 data track, no CD-DA tracks. **Confirmed** (cue sheet)
- [JPN] `Bust A Move 2 - Dance Tengoku Mix (Japan).bin/.cue`: same layout. **Confirmed**
- Extracted with dumpsxiso into `extracted/USA`, `extracted/JPN`. The layout XMLs are `extracted/USA.xml` and `extracted/JPN.xml` (needed for rebuilding).

## Disc file layout [both]
```
SYSTEM.CNF          boot config
SLUS_011.59 / SLPM_862.19   main executable
BUST2.BIN           packed data archive (DF2_ format, see below)
XA/BUST2_01..04.XA  XA audio streams (type "mixed")
XA/BUST2E01..24.XA  XA audio streams (cut endings, see XA_AUDIO_MAP.md)
STR/BUST2_OP.STR    opening FMV
DUMMY.BIN           27,648,000-byte filler file of zeros; neither SLUS_011.59 nor BUST2.BIN names it (checked 2026-11-12). CE test builds leave it out: notes/disc_compact_20261112/HANDOFF.md
```

## Boot: SYSTEM.CNF [both] **Confirmed**
`BOOT = cdrom:\<exe>;1`, `TCB = 4`, `EVENT = 16`, `STACK = 801FFF00`. Identical except for the exe name.

## Main executable: PS-X EXE header **Confirmed**
| | USA SLUS_011.59 | JPN SLPM_862.19 |
|---|---|---|
| file size | 323,584 | 317,440 |
| entry point (pc0) | 0x80038270 | 0x80035D98 |
| load address | 0x80010000 | 0x80010000 |
| text size | 0x4E800 | 0x4D000 |
| BSS end | 0x8008F6C0 | 0x8008E780 |
| region marker | "for North America area" | "for Japan area" |
| MD5 | 60d9dceed04bf4e8c5a9812b4342acba | d4f5eae90753a18ab42251b1c27dd1de |

- Contains the Sony library string "Library Programs (c) 1993-1997", so it was built with the official PsyQ SDK. **Confirmed** (string)
- Filename strings in the exe: [USA] `BUST2.BIN`, `\XA\BUST2_01..04.XA;1`. [JPN] the same plus `\XA\BUST2E01..24.XA;1`. **Confirmed**

## Ghidra setup [USA]
Raw Binary, `MIPS:LE:32:default:default`, base `0x80010000`, file offset `0x800`, length `0x4E800`. Import verified by MD5 and address range. Project at `C:\BAG2_ghidra\BAG2CE`.

## Startup code [USA] **Confirmed** (read in Ghidra)
- `0x80038270` entry: standard PsyQ startup.
- `0x80038280` loop zeroes BSS `0x8005E2E0`-`0x8008F6C0`.
- `0x800382FC` calls `0x8004B5FC` (likely heap init); `0x80038310` calls `0x8001E840`, **likely** `main()`.

## XA file lookup [USA]
- `0x80010E00`-`0x80010E3C`: the four XA filename strings. **Confirmed**
- `0x80056B78`: table of 4 pointers to them (`BUST2_01` first). **Confirmed**
- `0x8003564C`: loops over that table at startup (counter `s0` = 3 at `0x8003567C`), calling `0x80040FCC` (**likely** the SDK's CdSearchFile) for each file, and stores each file's disc position at `0x8008A338` (4 entries × 4 bytes). **Likely** (static reading; called from `0x8001E8D8`)
- [JPN] the equivalent pointer table has **28** entries at `0x80055538`-`0x800555A4`; positions at `0x80089270`. **Confirmed**
- Per-track tables: length (halfwords) USA `0x80056B88` ×32 / JPN `0x800555A8` ×224; volume (bytes, read by USA `0x80035BE0`) USA `0x80056BC8` ×32 / JPN `0x80055768` ×224. **Confirmed**

## Game states and overlays **Confirmed (static)** unless noted
- **State table** (34 individual function pointers, with init/update at consecutive state numbers): USA exe `0x8004F778`, JPN `0x8004E400`. The current state index is kept at USA `0x8005E7B4` / JPN `0x8005D3D4`. USA dispatch at `0x8001E980` multiplies the state by 4, not 8 (rechecked 2026-10-15). Ending init is state 26, update is state 27.
- **Mode change:** a mode is (overlay mode byte, state index): USA `0x80060CC4`/`0x80060CC0`, JPN `0x8005F7CC`/`0x8005F7C8`. State 33 (USA `0x8002A798`) loads the overlay for the mode via `0x8002A6C0` and switches state.
- **Overlay mode → BUST2.BIN entry:** USA exe `0x80052CBC` = {4, 6, 5, 3, 2, 0}; JPN `0x80051934` = {5, 8, 7, 4, 2, 6}. Modes 0-4 match by content (USA #4 = JPN #5 game flow, #6 = #8, #5 = #7 character select, #3 = #4 stage, #2 = #2 title). JPN mode 5 = entry #6 (BPE-compressed, a "disc lid open" error screen, Shift-JIS text); USA mode 5 points at entry #0 (not code).
- [JPN] entry #3 (4.3 KB) is a resident overlay loaded at the BSS end `0x8008E780`, just below the main overlay area `0x8008F890` (exe table `0x80010CDC`). USA has no such overlay (the US exe calls those functions directly). **Likely**

## Overlays: code loaded at run time
- Real US code calls addresses beyond the end of the executable (`0x8005E800`) and beyond BSS (`0x8008F6C0`). For example, `0x80035518` calls `0x80091C30`, and `0x8001E20C` calls `0x80093954`. **Confirmed** (static)
- The overlays are the **`DBI_` blocks** in BUST2.BIN. Header: `DBI_`, u32 body size, u32 BSS size (zeroed after the body by the installer USA `0x8001F7E0` / JPN `0x8001FA6C`) for nested overlays; top-level overlays have a larger third word (meaning **Unknown**). All 104 (USA) contain MIPS code. **Confirmed** (static)
- Load addresses, from the exe table at USA `0x80010E50` (JPN `0x80010CE0`) and jal alignment: top-level overlays `0x8008F6C0` (JPN `0x8008F890`); character overlay player 1 `0x801CC510` (JPN `0x801CC090`), player 2 `0x801D3B64` (`0x801D37D0`), stage overlay `0x801DB1B8` (`0x801DAF10`). **Likely** (static; confirm in DuckStation)
- Each character has two copies of its overlay (`/N/1` for player 1, `/N/0` for player 2), built for the two addresses. **Likely**
- Guessed roles, from the strings inside and the mode table:

| Entry | Size | Strings | Role |
|---|---|---|---|
| #2 | 57,589 | `\STR\BUST2_OP.STR`, `SOUND OPTION`, `GREAT` | title/options/opening/credits (mode 4) |
| #3 | 44,157 | none | **stage play and the ending scene** (mode 3) |
| #4 | 63,303 | `STAGE`, `CONTINUE`, `RETRY`, `CONTROLLER` | game flow / continue (mode 0) |
| #5 | 30,216 | `RANDOM`, `ROBO-Z GOLD`, `CAPOEIRA`, `KITTY-N` | character select (mode 2) |
| #6 | 12,040 | `FEVER1-5`, `LOSE3` | mode 1 (Unknown) |
| #87-#122, #159-#194 | 9-25 KB | (pairs) | per-character code, stored with that character's textures (see 3D models) |
| #231-#245 | | | per-stage block: code overlay + data (#245 = stage 12, the ending TV studio) |

## BUST2.BIN archive format ("DF2_") **Confirmed** (verified across all entries in both regions)
Full entry map and lookup tables: **BUST2_BIN.md**.
```
0x00  char[4]  "DF2_"
0x04  u32      entry count N   (USA 501, JPN 467)
0x08  N x { u32 offset; u32 size }   (byte offsets within BUST2.BIN)
```
- Entries are contiguous; each starts at the previous end rounded up to 0x800 (one CD sector).
- First data entry is at 0x1000.
- Top-level entry magics [USA]: `DFS_` 494, `DBI_` 5, `BPE_` 2.
- USA vs JPN by content hash (tools/bust2bin.py compare): 345 USA entries have an identical copy in JPN; 156 are USA-only; 122 are JPN-only. **Confirmed**

### Sub-formats (tools/bust2inv.py) **Confirmed** unless noted
| Magic | What | Layout |
|---|---|---|
| `DFS_` | nested archive | same as DF2_: count, then (offset, size) pairs, offsets relative to the DFS_ start |
| `BPE_` | compressed entry | `BPE_`, u32 **big-endian** total entry size, then Philip Gage (1994) Byte Pair Encoding blocks. All 5 (USA 2, JPN 3) decompress cleanly, consuming exactly the stated size. Decompressor: tools/bpe.py |
| `DBI_` | code overlay | see Overlays above |
| TIM | PS1 image | standard TIM; tools/tim2png.py converts it (763 of 801 USA TIMs; the 38 failures are not yet investigated) |
| `pBAV` | VAB sound bank | standard PsyQ format (not yet parsed) |
| `SEDT` | unknown | 190 blocks |
| model | 3D model (no magic; starts with the node count) | **219 blocks**, see MODEL_FORMAT.md. tools/bag2model.py |
| other | unknown | ~210 blocks; most sit next to a model (probably animation, **Unknown**) |

Whole archive, recursively [USA]: 2,023 items, 1,524 leaves (TIM 801, SEDT 190, DBI_ 104, other 429). [JPN]: 1,860 items (TIM 671, DBI_ 106).

### Scene loader tables (exe) **Confirmed (static)**
The scene loader (USA `0x80033324`, JPN `0x800342DC`) loads models/overlays from these BUST2.BIN entry tables:
| Table | USA | JPN |
|---|---|---|
| character model (costume × 18) | `0x80056850` | `0x80055258` |
| character overlay, player 1 / player 2 | `0x80056778` | `0x80055180` |
| ending host block per winner (game type 5, P2 = `0x12`) | `0x80056808` | `0x80055210` |
| ending props per winner | `0x80056910` | `0x80055318` |
| stage (index 0-12; 6 = random of 3) | `0x80056958` | `0x80055360` |

### Cut ending assets are still in USA BUST2.BIN **Confirmed**
- Images of the "FAMILY TV PROGRAM! DANCING HEROES!" ending show (Japanese text naming host JAMES SUNEOKA, the interview scenes) are present in USA top-level entries such as **#270, #314 and #419** (seen after TIM conversion).
- Those entries are byte-identical to JPN entries. So the ending visuals as well as the ending audio (BUST2E*.XA) survive on the US disc.
- The ending show's **3D models** also survive in USA BUST2.BIN: the host (red suit; costume variants) and each character's props (cake, piano, tuna, binoculars...) in entries #253-#486. **Confirmed** (exported and viewed)
- The ending dialogue is **baked into images, in Japanese**. Restoring the endings in English would mean redrawing those images, not editing a text table. **Likely**

## Endings (full detail: ENDINGS.md) **Confirmed (static)** unless noted
- The ending is **state 26/27** in overlay mode 3 (stage overlay). The game-flow overlay switches to it after the last stage in **both** regions (USA `0x80096BE0`, JPN `0x80096BA8`).
- Ending set-up: USA `0x80092450`, JPN `0x8009269C`. Game type 5, stage 12 (TV studio), player 2 = character `0x12` (host), player 1 = the winner.
- JPN takes 10 script pointers from `table[t][character]` (`0x8009A1CC`). **USA hard-codes them** (`0x80092540`-`0x80092708`): character 6 keeps his own scripts, everyone else gets the "no ending" scripts JPN uses for the hidden characters 12-17 (credits theme at 0 s). The USA copy of the tables survives at `0x80099EAC` (relocated, all 180 targets match) with no code references.
- The music list (slot 0; USA var `0x801C9D88`, JPN `0x801CA138`) is `(time in 1/60 s, XA track)` pairs. Each character's list plays BUST2E clips (tracks 32-208), then the credits (track 31), then an epilogue clip. Character 6 (Pander, **Likely**) has no BUST2E audio in either region.
- The US ending update (`0x800927F8`) no longer processes script slots 6-8 (host actions and, **Likely**, sound effects).
- Character numbering follows the theme order 0 Heat ... 11 Robo-Z. **Likely** (4 model checks agree).

## 3D models **Confirmed** (full spec: MODEL_FORMAT.md)
- **Not encrypted.** Highest entropy of any block is 7.36 bits/byte (encrypted data is ~8.0). The format is custom (not Sony TMD), which is likely why it was called "encrypted".
- Read from the game's own code: loader `0x80022170`/`0x80022290`, mesh fixup `0x80021E24`, GPU-packet builder `0x8001FF34`, draw dispatcher `0x80029588`, 32 primitive renderers `0x80036230`-`0x8003804C`.
- 219 model blocks parse to the exact last byte; all 193,085 primitives have valid vertex/normal indices.
- Characters: entries 123-158 (main costume) and 195-230 (second costume); textures in entry - 36. Stages: 231-245. Ending show: 253-486.
- Exported to glTF 2.0 (.glb, skeleton + skinned mesh + textures): `C:\Bust a Groove 2 CE\BAG2_decoded\models\` (105 files, 18 characters x 2 costumes, 15 stages, ending host and props).
- **Animations decoded** (2026-10-12): each character's `/1` block is a list of ~100 dance clips, delta-encoded per
  joint (variable-length codes). All ~217,000 streams decode exactly. Rotation order Rz*Ry*Rx **Confirmed** from
  `0x8001EEF8`. Node mapping comes from per-character overlay code (char+0x7CC). Exported as glTF animations.
  Details: MODEL_FORMAT.md → Animation.
- Every dancer's **second skeleton root holds the hands** (swappable hand meshes) and held props; the game attaches
  them to the forearms at run time (**Likely**). The third root is a simplified body (probably the shadow).

## XA audio files **Confirmed** (parsed and decoded with tools/xa_info.py and tools/xa_split.py)
- dumpsxiso writes "mixed" files as 2336-byte sectors: an 8-byte subheader (file, channel, submode, coding) followed by the payload.
- Each file interleaves up to 8 channels, one sector per channel in rotation (0,1,2,...,7,0,1,...). Each channel is an independent stereo, 37.8 kHz, 4-bit ADPCM stream.
- This is why VLC plays them wrong: it treats the interleaved channels as one stream.
- Sectors with submode 0 (non-audio) appear on channel 0. Their purpose (filler or padding) is Unknown.
- Full channel-by-channel contents for both regions: see **XA_AUDIO_MAP.md**. Key points:
  - The US disc moved the Japanese themes of Comet, Kelly, Shorty and Kitty-N from `BUST2_01` to `BUST2_03` (same channel numbers) and put the English versions in `BUST2_01`. **Confirmed** (hash + listening)
  - All 24 `BUST2E` files are byte-identical in both regions. **Confirmed** (hash)
  - (Earlier hypothesis "US BUST2_03 holds the English themes" was **disproved** by listening.)

## USA ↔ JPN function map **Likely** (tools/funcmatch.py, notes/funcmap_USA_JPN.csv)
- 721 USA / 683 JPN functions found. 640 matched: 112 byte-identical, 247 identical apart from addresses, 79 through the call graph, 202 by similarity (score in CSV). 81 USA-only.
- **Link order differs** between the builds: some blocks of functions moved. For example, USA `80035C48` = JPN `80018CD0`. Never assume addresses line up between regions.
- Spot-checked: USA `8003564C` = JPN `800357A4` (XA lookup; JPN loops over the 28-entry name table at `0x80055538`). The XA playback functions also match (see the answer key).

## PsyQ library functions **Confirmed** (tools/psyq_sigmatch.py, docs/PSYQ_SIGNATURES.md)
- The USA exe was linked with PsyQ Library 4.7 (Confirmed) and the JPN exe with 4.4 (Likely), found by comparing eight releases (3.0 to 4.7) with tools/psyq_compare.py.
- 377 USA library functions are Confirmed by matching 4.7 `.LIB` modules with relocations masked; 141 call targets cross-check with no disagreement. Names in `decomp/main_executable/psyq_symbols_USA.csv` (JPN: `psyq_symbols_JPN.csv`), applied to the Studio Main Executable.
- CE builds reuse 32 library functions that have no callers in retail (DrawOTag, SetDrawEnv, InitPAD, ...).

## Build pipeline **Confirmed** (Linux test; Windows test pending)
- `tools\build.py` applies `patches\*.patch` (each line checks the original bytes first) to copies, writes a mkpsxiso XML, and builds `C:\BAG2_build\BAG2CE_USA.bin/.cue` plus MANIFEST.txt.
- Patches can target BUST2.BIN with raw offsets (`@0x...`). For overlay #3 (USA): file offset = `0x64000 + 12 + (RAM address − 0x8008F6C0)`.
- Unmodified rebuild: 612,411,408 bytes (same size as the original), MD5 `a91343a99ddc96854a556df6461a1587`. Whether it is byte-identical to the original .bin is **Unknown** until the original's MD5 is checked on Windows.
- Tested: a wrong original byte stops the build; a patched byte lands at the right place in the rebuilt disc; untouched files stay identical.

## Tools (in `tools\`)
| Script | Purpose |
|---|---|
| `xa_info.py` | list XA channels from sector headers |
| `xa_split.py` | decode each XA channel to WAV |
| `bust2bin.py` | list / extract / compare BUST2.BIN top-level entries |
| `bust2inv.py` | recursive inventory of BUST2.BIN (DFS_/BPE_ aware); `--overlays`, `--csv` |
| `bpe.py` | decompress BPE_ entries |
| `tim2png.py` | TIM → PNG; `--dump BUST2.BIN outdir` converts every image (needs Pillow) |
| `funcmatch.py` | match functions between two executables → CSV |
| `psyq_sigmatch.py` | find PsyQ SDK library functions in an exe (relocations masked) → JSON report + symbol CSV |
| `psyq_compare.py` | match several PsyQ library releases against exes → which release each module came from |
| `overlays.py` | list/extract DBI_ code overlays with auto-detected load base; `--calls ADDR` finds overlays calling a function |
| `build.py` | apply patches and build a disc image |
| `bag2model.py` | parse a model block (node tree, meshes, primitive lists) |
| `bag2gltf.py` | export models to glTF 2.0 .glb with skeleton, textures and dance animations (needs numpy, Pillow); `all` = whole archive |
| `bag2anim.py` | decode a character's animation clip list |
| `bag2ovlmap.py` | recover each character's node -> animation-track list by emulating its overlay code |
| `bag2_primtable.json` | record layout of the 32 primitive types (generated from the game code by `tools\derive\`) |
| `glbpreview.py` / `glbcheck.py` | render a .glb to PNG (also posed: `posed_prims`) / structural validation |
| `bag2endings.py` | ending evidence: USA vs JPN script-pointer tables, per-character ending music lists (ENDINGS.md) |
