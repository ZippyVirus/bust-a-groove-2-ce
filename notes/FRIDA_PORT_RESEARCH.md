# Porting Frida (Bust a Groove 1) into BAG2 USA CE

Current select-art framing (2026-10-25): the latest supplied full image now uses
an enlarged, top-aligned upper-body crop with display-pixel compensation.
See notes/frida_framing_20261025/HANDOFF.md for source, conversion and runtime
evidence. Earlier contain/bottom-aligned art notes describe superseded framing.

Started 2026-10-16. Tags as in RESEARCH.md: **Confirmed**, **Likely**, **Unknown**. Sections 1-6 are static
analysis (capstone; the Ghidra backend was down). Sections 7 and 8 are steps 1 and 2, built and tested in
DuckStation.
Scripts and table outputs: `notes/frida_port_research/` (`charts/`, `overlays/`, `roster/`). Disassembly listings
of retail code were not kept (same rule as `*.asm` in .gitignore); the scripts regenerate them.

## 0. Summary

| Piece | Verdict |
|---|---|
| Model (both costumes) | **Done** (tool): `tools/bag1conv.py` converts BAG1 models to the BAG2 layout. All 52 BAG1 character and stage models convert and parse exactly with BAG2's parser; Frida renders correctly through `bag2gltf.py` (`frida_port_research/bag1_FRIEA.png`). |
| Textures, sound banks (SEDT/VAB), dance clips | Same formats in both games. Use them as is. Her 84 clips decode with `tools/bag2anim.py`. |
| Song chart | **Easy**: 24 bytes, converted (section 3). |
| Song audio | Same XA format. Copy BAG1 `DANCEXA1.XA` channel 2 sector for sector into a free BAG2 channel. |
| Character code overlay | **Medium**: clone a BAG2 overlay and replace 3 small functions with Frida's logic (section 4). Hair physics and blink come later. |
| New select-screen slot (id 19) | **Hard but bounded**: about 15 exe tables are sized 18 or 19 and packed back to back; the select screen needs code changes (section 5). |
| New BUST2.BIN entries | **Blocker for "new" assets**: the exe copies a fixed 501-entry TOC (section 5.4). |
| Her stage | Model and textures convert. The stage code overlay must be cloned from a BAG2 stage, the same way as the character overlay (section 6). |

## 1. BAG1 disc (USA SCUS_942.63)
Extracted to `extracted/BAG1_USA` (layout XML `extracted/BAG1_USA.xml`). Unlike BAG2, the disc has **real
filenames**, and Frida's files use the code `FRIE`.

| File | Contents |
|---|---|
| `PLAYER1E/P_FRIE{A,B}1.DFS` | 3 UI TIMs, DBI_ overlay, 2 model TIMs (4-bit 256x256), 2 SEDT sound banks |
| `PLAYER2/P_FRIE{A,B}2.DFS` | /0 model (42 nodes, 3 roots), /1 clip list (84 clips) |
| `PLAYER3E` | second-costume textures (**Confirmed**, see `FRIDA_ALT_COSTUME.md`); Frida's child 4 changes, model shared |
| `PLAYER4` | additional assets, not needed for Frida's alternate texture |
| `STAGEE/ST_FRIE.DFS` | stage DBI_, SEDT, 4 TIMs, model (27 nodes), camera block |
| `XA/DANCEXA1-5.XA` | music, 8 channels each, 37.8 kHz stereo (same as BAG2) |
| `STR/FRIE_END.STR` | her ending FMV |

- **A/B is the player slot, not the costume** (**Confirmed**): the overlays differ only in 146 relocated
  words, and the models are byte-identical.
- E/F/G/I/S directories are language variants.
- BAG1 character ids: 0 Heat, 1 Strike, **2 Frida**, 3 Hamm, 4 Kelly, 5 Shorty, 6 Pinky, 7 Kitty-N, 8 Hiro,
  9 Gas-O, 10 Kapoeira, 11 Robo-Z, 12 PET_, 13 SHOP (**Confirmed** 0-12).

## 2. Model format difference (Confirmed, code)
BAG1 mesh fixup `0x80029620` = BAG2 `0x80021E24` with **24 primitive lists instead of 32**:
- list pointers at `+0x14..+0x73`, header ints at `+0x74`, counts at `+0x8C`, data at `+0xF0`.
- BAG2 has them at `+0x94`, `+0xAC` and `+0x120`.
- The 24 record sizes, the bounding box, node types 0/2/3/4 and the 40-byte transform are unchanged.

BAG2's 8 extra primitive types (24-31) are additions, so every BAG1 primitive is valid in BAG2. Converter:
`python tools\bag1conv.py <P_FRIEA2.DFS> out.bin`.

## 3. Song chart (Confirmed)
Neither game has per-song button lists. **Button commands belong to the character** (BAG2 exe `0x8004EDCC`
/ `0x8004F00C`, `char*32 + cfg*8 + slot*4`, pointing into the character overlays). A song "chart" is a tempo
header plus a list of sections:

```
BAG2: u16 h0 first-beat frame, u16 h1 frames, u16 h2 beats, u16 h3 intro beats, then u16 (beats | type<<8) ..., 0xFFFF
BAG1: same without h3; list may stop early (rest = type 0)
types: 0 none, 1 P1 turn, 2 P2 turn, 3 (BAG2 only; Likely both dancing)
beat table: t[i] = h0 + (i*h1 + h2/2)/h2   (frames at 60 Hz, same formula in both games)
```

| | BAG2 | BAG1 |
|---|---|---|
| chart pointers | exe `0x8004F280` [13], indexed by stage; points into each stage overlay | exe `0x800513DC` [24] (12 + alternate set) |
| loader | overlay #4 `0x8009999C` | `0x800253DC` |
| how the song is picked | XA track = stage number | XA track = song index |

- **Frida (BAG1 #2, `0x800511C0`):** start 625, 7896 frames, 264 beats, about 120.4 BPM. Audio is
  `DANCEXA1.XA` ch 2.
- BAG2 form (24 bytes, the smallest chart size, so it fits over any stage's chart in place):
  `71 02 d8 1e 08 01 40 00 40 00 10 01 10 02 40 00 10 02 10 01 48 00 ff ff`
- Tool: `frida_port_research/charts/bag1_to_bag2_chart.py 2 [--mid3]`. Whether the middle break should become
  type 3: **Unknown** (playtest).
- h0 = 625 holds only if the XA channel is copied exactly (**Likely**).

## 4. Character overlay (Confirmed unless noted)

| | BAG1 | BAG2 |
|---|---|---|
| overlay base | P1 `0x801DA778`, P2 `0x801DDF94` (slot 0x381C) | P1 `0x801CC510`, P2 `0x801D3B64` (slot 0x7654) |
| char id / player / costume | +2 / +3 / +4 | +4 / +5 / +6 |
| nodes | inline at +0x14, stride 0x100, links +0xE4/E8/EC | pointer at +0x28, stride 0xB0, links +0x94/98/9C |
| slot map | +0x36B4 | +0x7CC |
| exe tables | 5 tables, 14 per player | 6 tables, 19 per player, plus records |

BAG2 table roles:
- node map `0x80054964`
- init/reset `0x800549FC`
- events `0x800565DC`
- attacks `0x80056674`
- per frame `0x80052CE0` / `0x80052D78`

**Correction to MODEL_FORMAT.md:** the node map is written by `0x80054964`, not `0x800549FC`.

Frida's overlay (15 functions):
- **Node map:** slot→track `0-12,FF,FF,13-18`; root-3 list `0 1 2 3 4 6 8 18 15 11 13 14 16 17 19 20`;
  bytes 12, 8. In BAG2 +0x80C/+0x80D are probably 7, 5 (feet) (**Likely**).
- **Init:** copies transforms 17→21, 17→23, 20→22, 20→24, 20→25.
- **Hand codes:** 1/2/3 → node 16 child = 17/21/23; 4/5/6 → node 19 child = 20/22/24; 1200 → node 19 child =
  25 (prop); 101-106 = blink frames.
- **Specials:** hair pendulum physics on nodes 13-14 (runs in place of the exe's world-matrix walk), random
  blink, and a GT4 projectile attack.
- Exe call map BAG1→BAG2: `overlays/funcmap_BAG1_BAG2.csv`. Most library calls match exactly; about 10 globals
  need remapping, some still Unknown.

**Plan:**
1. Clone a donor BAG2 overlay, so every table slot and command record stays valid.
2. Replace the donor's node-map writer, init and event handler with Frida's versions.
3. Stub the donor's per-frame hooks.

Estimate: 1-2 days to get her dancing with hand swaps (hair stiff), plus 1-2 days for hair physics, plus
0.5 day for blink. Relinking her BAG1 code instead would mean about 150-250 instruction edits.

**Open:**
- Her sound-effect events (type 2, values 0x1100+) don't fit BAG2's sound ids.
- BAG2's command records reference the donor's button commands, so she would dance the donor's command set
  unless new ones are written.

## 5. Adding a new roster slot (id 19)
Id 18 = ending host (`0x12`), so Frida = **19**. Packed id field `costume<<5 | id` holds up to 31.
Full table list: `frida_port_research/roster/roster_tables.csv`.

### 5.1 Exe tables (Confirmed static)

| Group | Tables | What id 19 needs |
|---|---|---|
| [2][19] handler tables, back to back | `0x80052CE0`, `0x80052D78`, `0x800548CC`, `0x80054964`, `0x800549FC`, `0x800565DC` | relocate to 20 wide; patch every reader's ×19 idiom |
| [18] / [2][18] tables | command `0x8004F00C`; `0x8004F41C` (CPU? Likely); `0x8004F6D4`; attack `0x80056674`; anim entries `0x80056704`; overlay `0x80056778`; model `0x80056850`; portraits `0x80056990`; voices `0x80056B2C`, `0x8005279C`; `0x800527D0`; names `0x800527F4` [19]; ending `0x80056808` / `0x80056910` | relocate |
| tables with free padding | base remap `0x80052684` → `0x80052697`; class `0x80052698` → `0x800526AB`; stage remap `0x80052E14` → `0x80052E1B` (id 19 → stage 13); stage table `0x80056958` pad `0x80056972` | write in place |
| 12-entry, opponent-indexed | e.g. `0x800527C0` | keep `0x8005FB56` = a base id, as `random_rivals` already does |

### 5.2 Save, select screen, endings, VS
- **Save** (block `0x8004F650`, 0x84 bytes):
  - Free bytes: +0x35/+0x36 (`0x8004F685`/`86`). Use one as Frida's unlock and clear flags; `0x8004F65D+19`
    would land on cleared[1].
  - Loops with limit 18 at exe `0x800243E4` and `0x800250B4`, o4 `0x80097338` and `0x800969F4`.
- **Character select (overlay #5):**
  - The grid at `0x800960D0` is 5x4 and has **two empty corners, (row 0, col 0) and (row 0, col 3)**. A 19th
    icon fits with no layout change; visually free: **Unknown**.
  - Cursor neighbour links are built from the grid, so movement wires itself.
  - Hard-coded 18s: `0x800924DC`, `0x800925F8`, `0x80092798`, `0x800927F0`, `0x80090E14`, `0x800906BC`,
    `0x80090880`, draw loop `0x80092988`.
  - Icon objects (18 x 0x1C at `0x80096CF8`) must be relocated.
  - Per-character tables (all 18): icon UVs `0x80096A30`, colours `0x80096118`, name label `0x80096B00`,
    profile `0x80096BC4`, groups `0x80096AA8`, image descriptors `0x80096160`.
  - Unlock mask built at `0x800926B4`-`0x80092768`.
- **Endings:** many [18] tables (overlay #3, CE tables). Clamp id 19 to a "no ending" id (12).
- **VS stage select:** a separate 13-entry ring, `slti 0xd` checks in overlay #5. Widen only if her stage
  should be selectable in VS.
- **Secret names** found along the way: 12 COLUMBO, 14 CHICHI & SALLY (answers an open question in
  RANDOM_OPPONENTS_RESEARCH.md).

### 5.3 Free space
CE-used areas are listed in the roster report. About 8.2 KB of new dead-code candidates were found
(`roster/dead.txt`; e.g. `0x8004A790` 812 B, `0x8002D868` 736 B, `0x800187B0` 488 B); each needs a runtime
breakpoint check before use. Relocated tables for id 19 would need roughly 1.5 KB.

### 5.4 BUST2.BIN TOC (Confirmed static)
- The exe reads the TOC with a hard-coded copy of `0xFB0` bytes (501 entries) to `0x8005E7F8` (`0x8001F59C`).
- Data follows immediately at `0x8005F7A8`. New entries need a relocated, larger TOC plus an archive
  repacker; `build.py` only patches equal-length bytes.
- Alternative: **repurpose existing entries**. For example, entries 0 and 1 are unused or Unknown, as are
  the cut-ending blocks.

## 6. Stage
Stage = opponent id (`0x8005FB56` → `0x8008A308`).
- **Adding stage 13 the full way:**
  - stage table slot `0x80056972` is free;
  - 11 stage-indexed tables are full and packed (`0x80052E1C`, `0x80052E50`, `0x80052E80`, `0x80052EB0`,
    `0x80052EE0`, `0x80052F10`, `0x80052F44`, `0x80052F78`, `0x80055F64`, `0x80055F98`, maybe `0x8005675C`);
  - XA track 13 is the title theme.
- **Donor-stage trick (recommended):**
  1. Keep the donor's stage number, so every per-stage table stays valid.
  2. Hook the stage-entry read at `0x800341A8` (like the stage-6 random branch) to load a cloned entry
     holding Frida's converted model and textures.
  3. Redirect the song in the CE XA hook `0x80035768`.
  4. Point the chart at Frida's 24 bytes.
- **Free XA channels:** USA BUST2_03 ch1/3/6 and BUST2_04 ch0-3/5 hold 9 duplicate Fever Time copies.
  Whether any are played is **Unknown** (ARCADE_TRACKS 3a).
- Her BAG1 stage overlay (13 KB) is BAG1 code, so it needs the same clone-and-patch treatment as the
  character overlay. Stage camera and effects are **Unknown**.

## 7. Step 1 done: Frida's song on Comet's stage (2026-10-16)
The experiment is opt-in and cannot be published:
```
python tools\ce_build.py build --experiment frida_song
```
- `tools/build_frida_song.py` writes:
  - `BAG2_build/generated/frida_song/BUST2_01.XA`: channel 2 (track 2, Comet's US theme) = BAG1 DANCEXA1 ch 2.
    Her 2790 sectors are copied unchanged (same channel, file number and coding), and the rest of the
    3152-sector slot holds the original filler sector.
  - `patches/experimental/frida_song/`:
    - BUST2.BIN `@0x309D9FC` (entry 233 stage overlay, RAM `0x801E4348`): Comet's 30-byte chart becomes
      Frida's 24-byte chart;
    - exe `0x80048CB4`: track 2 length 164 → 145.
  - `--mid3` turns her middle break into type 3 (built only by running the generator by hand; not tested).
- Build changes:
  - `tools/build.py` gained `--extra-patches DIR` and `--replace NAME=PATH`.
  - `tools/ce_build.py` gained `--experiment NAME`. It records the experiment in `BUILD.json`, and `publish`
    refuses a candidate that has one.
- Build: all 16 patches applied. The candidate disc was re-extracted and checked: its BUST2_01.XA is identical
  to the generated one, and the chart and length bytes are in place.

**Runtime test** (DuckStation MCP, candidate cold boot, no cheats, no save states):
- Path: 1P campaign, Heat; route byte `0x8005FB50` was already 0 (route A), so node 0 = Comet.
- XA play `0x80035760` was hit with a0 = 2, called from overlay #4 (ra `0x800987CC`). **Confirmed**
- RAM `0x801E4348` holds Frida's chart. Section pointer `0x8005FBAC` = `0x801E4350`. Beat table `0x8005F7E0`
  = 625, 655, 685, 715 … (29.9 frames per beat, 120.4 BPM). **Confirmed**
- Music timer `0x8008A354` = 2561 (beat 64 is at 2539): Heat's first command (→ → ✕) was on screen. At about
  3217, inside the P2 section, CPU Comet scored 660 and Heat showed MISS (no input). **Confirmed**
- During the middle break (timer about 3800, type 0, 64 beats) both dancers stood without commands, for about
  32 s of idle play. This suggests `--mid3` or a re-split for BAG2 pacing (**Unknown**, playtest).
- The match ran on, and the game moved normally to the lose/continue screen (state 5): no hang or crash. The
  exact end frame was not captured, because the timer reset when the next screen's music started.
- **Audio not verified by ear.** The disc bytes and the track request are confirmed; the user should listen.

Not tested:
- a played (winning) round and its grading;
- dance sync quality at 120 BPM (Comet's song is 125 BPM);
- `--mid3`;
- Comet's stage in VS mode, Dance View, and the JP-soundtrack tweak for Comet (bit 3 swaps track 2 → 18, which
  would play the JP Comet theme over Frida's chart).

## 8. Step 2 done: Frida dancing in Heat's place (2026-10-16)
The experiment is opt-in and cannot be published:
```
python tools\ce_build.py build --experiment frida_model
```
`tools/build_frida_model.py` writes `BAG2_build/generated/frida_model/BUST2.BIN`, which `build.py --replace`
uses. All 14 regular patches still apply on top. Only Heat's **main costume** changes; his second costume is
still Heat. Four entries are rebuilt in place and padded to their original sizes, so the TOC is unchanged. The
DFS rebuilder reproduces all four original entries byte for byte.
- **129 / 130 (model + clips, P1 / P2):**
  - Frida's model, converted by `bag1conv.py`.
  - Her 84 clips plus 17 empty clips, giving BAG2 Heat's 101 entries.
  - Sound events (type 2) are removed; attack-event (0x10) values are set to 0.
- **93 / 94 (textures + overlay):**
  - Her two 256x256 TIMs replace Heat's first two. Their headers carry Heat's VRAM positions.
  - Heat's overlay has 4 functions rewritten:
    - node map +0x2DE0: Frida's lists, plus clip aliasing;
    - hand handler +0x2FDC;
    - init +0x3C80;
    - per-frame hook T_b +0x3B88: returns immediately.

**New findings (Confirmed, runtime):**
- **The clip index is at char+0x154C.** Decode `0x800126B8` is called from `0x8002B7D4` with
  `table[char+0x824][index]`, and it re-runs clip init `0x800124E4` only when the clip changes.
- **Set-up order (exe `0x80030B20`-`0x80030C50`):**
  1. clip pointer table (+0x824), u16 frame table (+0x828), event pointer table (+0x82C) and count (+0x820);
  2. model load;
  3. clear +0x7CC to 0xFF (30 bytes);
  4. call the node-map function.

  So the map function can **alias clip indices** without extra data. Indices 84-100 now point at Frida clips
  (the `ALIAS` table). 0x2DE0-0x2E9F is code, followed by 64 bytes of maps and 17 bytes of aliases.
- **BAG2 uses indices above 83:**
  - The first build had empty clips at 84-100. Idle (index **89**) played an empty clip and she froze.
  - Seen in play: 0 (basic step when no input), 79 (after a mistimed command), 71 and 99 (song end), and
    70/71/72 cycling (attract demo).
  - BAG1 and BAG2 indices do not mean the same moves. No clip data is shared between BAG1 Heat and BAG2 Heat.
    Matching is by length only: BAG2 85-90 = Frida 71-76, both 44/46/44/46/44/46 frames at step 3.
- **TIM header VRAM positions are used.** Her BAG1 TIM at (512,0) overwrote a stage texture (garbage on Comet's
  stage) until her headers were given Heat's positions.
- **Char select has a command-mode prompt (EASY / NORMAL / MIX).** That is probably the `cfg` index of the
  command tables (section 3).

**Runtime test** (DuckStation MCP, candidate cold boots, no cheats, no save states):
- The map function was hit from set-up (ra `0x80030C58`, char `0x801312E8`). The RAM code was the patched
  code, and char+0x7CC..+0x80D held Frida's lists exactly.
- She loads with correct textures: vs Comet on Comet's stage (first build) and vs Kitty-N on Kitty-N's stage
  (second build).
- She animates through her own clips and plays clip 0's dance pose during her turn. Command input changed the
  clip (0 → 79 → 0). Aliased index 99 played clip 79's data (same pointer).
- Hand handler: clip-start codes 1, 4, 301 and 1001 arrive. Afterwards forearm 16 → 17 and 19 → 20 (defaults).
- The match ran to the end, and the game moved on to the attract demo. There Frida (P1) danced on Heat's stage
  against the real Heat (mirror rule → second costume). No hang or crash on either build.

**Not working / not tested:**
- The P1 HUD name label is blank: Heat's "HEAT" label is probably in a texture region now covered by her TIMs
  (**Likely**).
- Character select, portraits and the name still show Heat.
- The P2 copy (entries 94/130, Frida as CPU or player 2) was not tested.
- Hand swaps from her own clip events (codes 2, 3, 5, 6, 1200) were not observed.
- Moves do not match their meaning: she uses Heat's command set, and the clip roles are guessed.
- Hair is stiff, there is no blink, attack effects are Heat's, there are no voice/SFX (stripped), and the second
  costume is not covered.

## 9. Clip roles: BAG2 index → Frida clip (2026-10-17)
**How a clip is chosen (Confirmed, static + runtime):**
- The only writer of char+0x154C is exe `0x8002B004`, inside request function `0x8002ABA8`
  (a0 = dance struct, a1 = new-request flag, a2 = clip index). It is called from `0x800288C4`.., where the
  clip is either:
  - the raw byte dance+0x40 (when the current clip is 69/70 or 132/133), or
  - `table[dance+0x40]`, with the state → clip table at exe `0x80052C64`:
    - states 0-4 → 86, 88, 90, 93, 93;
    - states 5-23 → 0;
    - states 24-43 → 85, 98, 85, 66, 85, 71, 92, 90, 92, 98, 74, 85, 26, 53, 53, 90, 85, 98, 85.
- BAG1 equivalents: request `0x800318D0` (matches BAG2 `0x8002ABA8`), store `0x80031D7C`
  (char+0x43F0, id +2, side +3), state table `0x800558F4` (states 0-2 → 72/74/76, 3-4 → none).
- The player's command struct is at `0x8005FC18 + side*0x32` (+2 = command id). Command id does not map
  1:1 to a clip; the clip also depends on success and level.

**Runtime logs** (breakpoint on the store; attract demo plus 1P matches with no input; P1 score held at
50000 for the win case). Scripts are `cliplog.py`, `reqlog*.py`, `endlog.py` and `verify_roles.py`; the
logs are summarised in the table below.

| Role | BAG2 (Heat's 101-clip list) | BAG1 (84 clips, all characters) |
|---|---|---|
| basic step (no input) | 0 | 0 (a miss keeps it) |
| moves by level, one per 4-beat measure | 5/6 → 10/11 → 18-21 → 26 → 35/36 | groups 1-2, 3-6, 7-12, 13-20, 21-29, 30-40, 41-43 |
| finishers | 51-53, 56 | — |
| chart type-3 (both dance) / BAG1 break solos | 61, 62 | 55, 56, 58 (group 54-59) |
| after a miss | 67, 74, 76, 79, 80 | none |
| pre-song stance | 71 (with 70) | 60 |
| intro dance | 72, 73 | 62 |
| state table 0-2 | 86, 88, 90 | 72, 74, 76 |
| song end | 71, then winner **94** / loser **99** | 60, then winner **79** / loser **80** |
| after the win (next screen) | 101 (out of range; no crash, same for Heat) | — |

**Mapping built into `tools/build_frida_model.py` (`role_map`):**
- BAG2 level groups map in order onto BAG1's: 2-9 ← 1-6, 10-17 ← 7-12, 18-25 ← 13-20, 26-34 ← 21-29,
  35-45 ← 30-43.
- Other groups:
  - finishers 46-53 ← 44-50;
  - 54-56 ← 51-53;
  - both-dance 57-62 ← solos 54-59;
  - very long clips 63-66 ← 57-59;
  - pre-song 69-71 ← 60 and 72/73 ← 62;
  - state clips 85-90 ← 71-76;
  - win 94 ← 79 and lose 99 ← 80.
- Every index with no observed role, including the miss clips, plays the basic step 0, which is BAG1's own
  behaviour.
- BAG2 group bounds past the first observed clip of each level are **assumed**.
- Each Frida clip is stored once, at its first BAG2 index. The node-map function copies pointer, frame and
  event entries for the other 34 indices as (dst, src) pairs. 67 distinct clips are used, and the clip block
  shrank to 223 KB.

**Runtime test** (candidate cold boot, 1P vs Comet, no cheats except the score hold for the win):
- `verify_roles.py` checked P1's tables in RAM: 101 entries, 67 distinct pointers, **0 mismatches** against
  `ROLE`, and no zero-frame entries.
- On screen: the STAGE 1 intro showed her BAG1 intro dance (72 → 62).
- At song end: 71 → 94 (her BAG1 win clip 79), then the next screen. No hang or crash.
- Her level moves were not seen in play (no command input was automated). The mapping for 2-45 rests on the
  level-group assumption.

## 10. Recommended order
Each step is testable on its own in DuckStation.
1. **Song proof (done, section 7):** put Frida's XA channel in a free Fever Time slot. On one stage, point the song and chart at
   her song. A BAG2 character then dances to "Frida's song". This tests the chart conversion and h0.
2. **Model proof (done, section 8):** swap a BAG2 character's model, clips and textures for Frida's in a cloned donor overlay,
   with her node map, init and hand handler. Next for it: map BAG2 clip roles (log `char+0x154C` per game
   event) and pick Frida clips per role; restore the name label.
3. **Stage proof:** donor-stage hook with her converted stage model.
4. **Roster slot (built as "costume 2 of Heat", section 11):** sixth select row, names, HUD label, attack,
   announcer. Remaining: select-screen name and big art.
5. Polish: hair physics, blink, attack effect, sound effects, portraits and name, her own button commands.

## 11. Roster slot: Frida as costume 2 (2026-10-17)
`python tools\ce_build.py build --experiment frida` runs `build_frida_model.py`, `build_frida_slot.py` and
`frida_select_plan.py`, then applies `patches/experimental/frida/` and `patches/experimental/frida_select/`.

**Design.** The packed player byte (`0x8008A318` P1, `0x8008A319` P2) is `costume << 5 | id`. Frida is
**id 0 (Heat) with costume 2**, a costume value the game never uses. Every `[id]` table (commands, attack,
node map, overlay functions, ending, ...) therefore stays valid through her cloned Heat overlay, and only the
`[costume][id]` tables need a third row.
- **Packers** that build the byte from the select result add `costume << 5` from the select store
  (exe `0x8001E264`.., overlays #3, #4, #6; list in `build_frida_slot.py`).
- **Overlay and model tables** (`0x80056778` / `0x80056850`, 2 rows of 0x48) move to `0x8004A790` /
  `0x8004A868` inside a dead exe function, with a costume-2 row: overlay+textures 34 (P1) / 36 (P2), model
  37. Four `addiu` sites are repointed.
- **TOC:** rows 34 and 36-39 were byte-identical copies of 33 (the extra-animation table now points at 33).
  Frida's data is appended to BUST2.BIN and those rows repointed. Heat's own entries are untouched.

**Character select (overlay #5, `frida_select_row.patch`).** The icon group moves to `0x80097000`, the grid
gains row 6 = objects 18-21 (Frida + three locked "?"), 18 → 22 objects, unlock bit 18 always set. A
final-store fix-up turns object 18 into id 0 + costume 2. Runtime: one Down from McLoad (object 16) lands on
Frida (cursor byte `0x80096F16` = 0x12, no other writer). An earlier "jumps to Pander" report was dropped
inputs.
- **Big art and name (`build_frida_select_art.py` → `frida_select_row_art.patch`).**
  - Entry 13 (BPE) is unpacked at `0x800F8CF8`. Big-art records are `0x80096160 + 0x30k`, with CLUT and
    pixel pointers at +0x18/+0x1C. All 18 TIMs stay in RAM. On a cursor change, `0x80092100` uploads
    `rec[k]` to the player's VRAM slot ((512,0) / (640,0)).
  - Names are `0x80096B00 + 8k` = {u, v, w, h, label texture}, drawn by `0x800932B0`. The three label textures
    are entry 13 children 41-43 at VRAM (768/832/896, 256).
  - Data: TOC row 40 (another copy of row 33) holds a DFS with the FRIDA label TIM (4bpp 144x27 → VRAM
    (832,482), texture 1 rows 226+, which are free) and her 152x240 big art. It is appended to the generated
    BUST2.BIN only.
  - Code:
    - `0x8008F7F0` (start select music) → FLOAD at `0x80096E3C`: loads row 40 to `0x80098000` (the dead
      compressed entry-13 buffer), uploads the label, and continues.
    - init_hook sets desc[18] to her art.
    - names[18] = {0, 226, 144, 27, tex 1}.
  - Runtime: the cursor on Frida shows her art and the FRIDA label. Strike's panel is unchanged.
  - Cosmetic: the panel background tint for object 18 reads desc[0]'s first word, (C8,F6,08) yellow-green. Not
    fixed.

**Names and HUD label (exe helpers at `0x8004A940`).**
- VS / loading screen: portrait entries 38/39 and the string "FRIDA" for costume 2 (call sites
  `0x8003339C`, `0x8003340C`, `0x80034604`, `0x80034690`). Runtime: "FRIDA VS STRIKE".
- In-game HUD label (ovl #4 `0x80093E18`): record `{56, 168, 68, 7, slot 1}` into her second TIM, where
  `paste_label` draws FRIDA.
  - **Bug found and fixed:** the first helper used `t1`, and the caller adds `t1` (label texture table) right
    after the hook (`0x80093E3C`), so **both** players' labels broke. The helper now only touches v0/v1.
    Runtime: "FRIDA" and "STRIKE" both render.

**Attack (input R1).**
- BAG2 plays clip 74 (state 110 via `0x80052B94`), and the clip's type-0x10 event calls the attack routine
  through `0x800306B4` → `[id][side]` table `0x80056674` (Heat's `0x801CC69C`, overlay +0x18C).
- Slot 74 is now her BAG1 attack clip 63 (paintbrush out with hand code 1200). Only its first 0x10 event
  (frame 45) is kept, the frame-95 one is dropped.
- Effect: Heat's attack arms projectile slots at overlay +0x4E70, but only the per-frame hook T_b updates and
  draws them (call to +0x624). T_b was stubbed, so the attack hit with **no visible effect**. T_b is now
  `j +0x624`: projectiles only, without Heat's hair/hand fire, which needs his node indices. Those indices
  (`+0x4E49..`) are read only by his hand handler, particle and init code.
- Runtime (Heat-effect stage): Frida knocks Comet / Hiro down, 1000 points move, and Heat's fire wave shows.
- **Her own BAG1 effect (`tools/frida_fx.py`, applied by `patch_overlay`; it replaces the Heat fire above).**
  - BAG1 overlay (P1 `0x801DA778`): attack `0x801DBC1C` (exe table `0x80059424`), update `0x801DC158`, move
    `0x801DC25C`, fade `0x801DC358`, and one POLY_GT4 billboard draw `0x801DC464`.
  - Texture: her second TIM (record 1 of `0x800548CC[side][id]`), u 0-63 for the painted wolf and 64-127 for
    the leaping wolf, CLUT rows 1 and 2. It is already in VRAM.
  - Event value 1 = paint (it grows down from above her head). Value 3 = leap to the opponent with a sine
    ease-out, growing, then a two-pass left/right fade.
  - BAG2 keeps one event (value 0), so the port paints and then leaps by itself 50 frames later.
  - Placement:
    - code + state over Heat's projectile code (+0x18C, 2104 bytes);
    - the attack wrapper at +0x38D4 → `j fx_attack`;
    - T_b → `j fx_frame`.
  - The exe calls and globals are mapped to BAG2 (table in the generator). `tools/frida_extasm.py` adds the
    opcodes it needs to `build_debug_menu.Assembler`.
  - The hit, knockdown and score are exe-side. Heat's overlay attack code was visual and sound only (static
    analysis), so nothing else changes.
  - Runtime (cold boot, 1P vs Strike and vs Comet): she paints the wolf head above her and it leaps at the
    opponent, growing, then wipes out. The hit lands (Comet 630 → 150, Frida +480).
  - Sound: the leap plays `frida_fx.SFX` = `0x1006`, her BAG1 `0x1106` in her own bank (below).
  - Not done: the counter/dodge reaction (BAG1 had none either); the size on screen is large and should be
    judged by eye.

**Announcer name call.**
- The loading screen plays SFX `0x3000` / `0x3001` from `[id][side]` table `0x80056B2C` (the costume is
  ignored), via `0x8002D230`.
- Those ids live in the **name SEDT**, the last child of the overlay+texture DFS (93/6, 94/5). The P1 bank also
  holds "vs" (`0x3130`).
- `name_bank()` swaps the 0x3000 / 0x3001 sample in her entries 34/36 for BAG1's "Frida" call
  (`P_FRIEA1.DFS` child 7, ids `0x2020` / `0x2021`, 8000 / 9536 B ADPCM). It copies BAG1's tone volume,
  center note (77) and fine tune, and keeps "vs".
- Runtime: on the loading screen `0x8002D230(0x3000)` is called, and SPU RAM holds BAG1's sample byte for
  byte, with Heat's sample absent. **Pitch and volume are not yet checked by ear.**

**Character sounds (`frida_sfx_bank()`, `FRIDA_SFX`, `COMMON_SFX`, `fix_events` in build_frida_model.py).**
- A type-2 clip event's value goes straight to the SFX player: exe `0x8002ABA8` → `0x8002D230(id)`, with the
  dancer's side in `0x80080676` so both players' banks can use the same ids. ids < 0x100 are the common bank
  (BAG1 `DFS1/JOCYUS_E.DFS` child 0, BAG2 BUST2.BIN #1 child 0); 0xNNxx is the character bank (Heat 0x10xx).
  Only 0x14xx/0x18xx are remapped by costume (char+6).
- Her bank: BAG1 `P_FRIEA1.DFS` child 6 (7 samples, 47312 B) replaces Heat's in entries 34/36 (the child
  before the name SEDT), with ids renumbered:
  - 0x1100-0x1103 → 0x1000-0x1003;
  - **0x1104 → 0x1007**: BAG1's per-character table `0x80054E3C` = [0x1004, 0x1207, 0x1104 (Frida), …] and BAG2's
    `0x8005279C` = [0x1007 (Heat), …] play the same role;
  - 0x1105 → 0x1005;
  - 0x1106 → 0x1006 (attack).
  Entries 34/36 are now 193540 / 168964 B.
- Common ids: 0x00-0x0F are the same sounds in both games (same sample sizes, pitches and volumes). BAG1 0x1F →
  BAG2 0x10 (identical sample) and 0x22 → 0x02 (the 0x00-0x04 sample at pitch 82).
- Her clips keep their sound events, remapped as above (106 events: her 0x1005 ×43, claps/stomps 0x00-0x0B
  …). Kitty-N donor clips keep only their common ids.
- Runtime (cold boot, 1P):
  - all 7 of her samples are in SPU RAM;
  - the attack clip fires 0x1000 at frame 1, and voice 0 plays her sample 1;
  - level move 11 (BAG1 8) fires 0x1005 at frame 17, and voice 0 plays her sample 6;
  - clap/stomp: with move 47 (BAG1 45) forced into clip slot 0 (a RAM-only test), her dancer fires common
    0x6 at frame 10, and voice 0 plays the common bank's 0x6 sample (`0x4470`).
- Not checked by ear.

**CPU opponent and RANDOM RIVALS pool (`tools/build_frida_cpu.py` → `patches/experimental/frida_cpu/`).**
- Route value 19 means Frida.
  - Overlay #4 `0x80096374` / overlay #5 `0x80091954` call `fr_remap_v1` / `fr_remap_a0` (19 → 0, otherwise
    the CE remap). So FB56 (stage/opponent) = 0 and a value of 19 never reaches the loaders.
  - The mirror rule's "costume 0" branch at `0x80096434` calls `frida_cpu`. If FB90[cpu] == 19, it writes
    FB90 = 0, FB58 = 2 after the mirror rule, so Heat vs Frida and Frida vs Frida keep costume 2.
- Pool (the CE random-rivals stub, regenerated over random_rivals.patch's output):
  `[0-5, 7-10, 19, 12-17]`, so she is in the regular pool. Bosses are untouched, and the route map shows "?"
  for her (CE `map_icon`, value ≥ 12).
- Helpers at exe `0x800187B0` (104 of 488 bytes). This dead function was proven unreferenced in the exe and
  in every overlay of both BUST2.BINs.
- Runtime (cold boot, 1P as Heat, route node 0 forced to 19 in RAM):
  - FB56 = 0, FB58 = 01 02, A318/A319 = 0x20/0x40;
  - "HEAT VS FRIDA" with the "?" node icon;
  - CPU Frida (side 1: entries 36/37/39, P2 overlay `0x801D3B64`) dances and scores, and her HUD label shows
    FRIDA, on Heat's stage until her stage is ported.

**Her stage (`tools/build_frida_stage.py`; data = TOC row 41, code = `patches/experimental/frida_stage/`).**
- How BAG2 loads a stage (static):
  - scene loader state 4 at `0x800341A8` reads `0x80056958[stage byte 0x8008A308]` (Heat = 234) into
    `0x800DDF98`;
  - install `0x800326F8` copies the DBI_ to `0x801DB1B8`, loads the SEDT (bank 0 + one random bank) and 9 TIMs
    (records `0x80055F64[stage]`), copies the model and camera-path list (path 0 = intro fly-in) to
    `0x8009F3C0`, and builds the stage object `*0x8008A2C8`;
  - stage code is reached only through per-stage tables: update `0x80052F10`, pre-draw `0x80052F44`, post-draw
    `0x80052F78`, init `0x80055F98`, chart `0x8004F280`, clip groups/timelines `0x80052E50/E80/EB0/EE0`.
- The clone has entry 234's layout:
  - her stage overlay (see below);
  - her 7 SEDT banks, ids 0x3000 → 0x4000 and 0x420n → 0x500n;
  - her 4 TIMs plus 5 CLUT-only fillers;
  - her hut model, converted by bag1conv (27 nodes);
  - her intro camera path plus Heat's 27 dance paths.
- Hook: exe `0x800341C0` → `frida_stage` at `0x80018818` (220 bytes, in the dead function after
  build_frida_cpu's helpers). For stage 0 with `0x8008A319 & 0xE0 == 0x40` (Frida is player 2) it loads row 41
  and writes the nine stage-0 slots; otherwise it restores Heat's.
- Overlay (`tools/frida_stage_ovl.py`, relocation helper `tools/frida_reloc.py`): her BAG1 stage code is ported
  to BAG2.
  - Layout: a hook block at `0x801DB1B8` (her chart, Heat's timeline block, wrappers, trampolines and a ported
    copy of BAG1's projected-sprite function `0x80036AE8`), then her BAG1 body unrelocated at `0x801E17B0`,
    ending at `0x801E5C7C`.
  - Exe data references are remapped (97 lo / 84 lui sites) and calls retargeted.
  - BAG1 node/stage/character struct offsets are rewritten to BAG2's.
  - BAG1's crowd "hype" level is kept from BAG2's scores.
  - Stage sound ids 0x420n → 0x500n.
  - Static check (agent's interpreter): 0 GPU/OT/node/bss mismatches against her original BAG1 code over 1,500
    frames, covering 97% of her code.
- The hook also sets the stage model scale `0x8005674C/50/54` to 1536 (BAG1's; BAG2 uses 1024 everywhere,
  and Heat's value is restored otherwise).
- Song (`tools/build_frida_xa.py`): her BAG1 song (DANCEXA1 ch 2, 2,790 sectors) goes in BUST2_04.XA channel 5
  = **track 29**.
  - No exe or overlay path requests 29: every XA call was traced, and Dance View's stage + 16 stops at 28.
  - A stub at `0x8004AA44` (exe hook `0x80035768`) turns track 0 into 29 while her draw_wrap is installed in
    slot `0x80052F44`, then continues to the CE soundtrack stub.
  - CE length entry `0x80048CEA` = 145.
- Runtime (cold boot, 1P as Heat vs CPU Frida forced at node 0):
  - the song request is track 0 and reaches the CE stub as 29;
  - her full stage draws: sky, wooden floor, beach behind the fence, hut and paintings, at the right scale;
  - intro and match run stably into the song with commands.
- Runtime (RANDOM RIVALS on via `0x8004F687 |= 0x10`, new campaign, route D): randomized node 3 = 19, so the
  pool draws Frida. The fight at that node was not played, but it goes through the same per-match code as the
  node-0 test.
- Open:
  - some of Heat's 27 dance cameras look up into her roof (BAG1 had only her intro path);
  - song sync and the hype thresholds were not checked by ear or eye over a full song;
  - game mode 4's stage-0 camera branch is untested.

**Dance inputs (NORMAL mode, P1).** Mask bits: 0x20 ◯, 0x40 ✕, 0x1000 ↑, 0x2000 →, 0x4000 ↓, 0x8000 ←.
- The final button counts on the **4th beat** of the measure (beat index % 4 == 3). The judge in ovl #4
  advances its beat counter `0x8005FBDA` at `0x8009A38C`, 4 frames before each beat-table time.
- Arrows can go in at the start of the measure. `input_sequence` timing is not frame-exact while the emulator
  is paused, so presses were made from a breakpoint on `0x8009A38C`.
- Runtime: her commands id 1 (◯) → 2 (→ ◯) → 7 (↓ ◯) were accepted in three measures in a row (3 COMBO,
  1050 points). Her clip went 0 → 11 → 20 (level groups), and the next command shown was id 8 (← → ◯).
- Not yet played: ✕ commands, longer commands, MIX / EASY modes.

**Open:** select-panel tint, P2-side Frida (entries 36/39 and the 0x3001 call) untested at
runtime, her own commands per mode are untested in play, and a hair/blink port.

## 12. Tester report fixes (2026-10-18)
Tester report on the 2026-10-17 export: Comet's stage flashes, Fever Time plays Heat's solo, her voice keeps
playing in Fever Time, her moves look sped up on Strike's stage, and her SFX "keep blasting". Checked on cold
boots of the candidate (1P as Frida, P1 score held at 50000 to reach Fever Time) and in BAG1's attract demo.

**Fever Time (fixed).**
- Loader exe `0x800313EC`: entry = u16 `0x80056704[id][mode - 1]`, where mode byte `0x8005FBB0` is 1 for Fever
  Time (set by overlay #4 `0x80098C58` when the leading score passes `0x8005F7D8` × 93.75) and 2 for an entry
  that every dancer shares. The dancer is `*0x8008A31C`. Child 0 (clip list) is appended after the dancer's 101
  clips; child 1 is the same 10,180-byte block in every dancer's entry.
- The costume is ignored, so Frida loaded Heat's entry 20: three 32-beat clips (487/503/487 frames) with about
  17 voice events each (`0x1000`/`0x1001`), which her bank now answers.
- Fix: TOC row 42 (another copy of 33) = her Fever entry (`fever_entry()` in build_frida_model.py): BAG1 clips
  82, 83, 82. These are her 32-beat routines (503 / 642 frames), the same structure as BAG2's Fever clips
  (32 beat markers, first one 256). Their sound events are mapped by `fix_events`. Heat's two stub clips and the
  shared block are kept.
- Hook (`fever_patch()` in build_frida_slot.py): `0x8003147C` `jal 0x8004AA70`. The helper reads the entry and,
  for costume 2 with entry 20, uses 42 instead, then jumps to the loader `0x8001F5E8`. It lives after the XA stub,
  in the same dead function.
- Runtime: in Fever her clip count goes 101 → 106 with extra frame counts (503, 642, 503, 0, 0). She played clip
  102 (BAG1 83) to its last frame. Sounds fired were her `0x1005` and common ids only.
  Image: `frida_port_research/frida_fever_own_routine.png`.

**Speed (fixed where it was wrong).**
- The clip request (`0x8002ABA8`, arg 5 = dance+0x48) gets a duration in ticks and spreads the clip's beats over
  it (`0x8002AA5C`, beat count = u16 after the event-block header).
  - Logged on Strike's stage: about 115 ticks for 4-beat moves and about 229 for the 8-beat finishers 51-53.
  - Intro clips 71-73 free-run (duration < 0).
- BAG1 does the same: request `0x800318D0`, duration at `sp+0x50` (store `0x80031D88`). In the attract demo,
  level moves get about 120 ticks, one measure. So her ~80-frame level moves (Heat's are ~60) play at their BAG1
  speed.
- Wrong: BAG2 slots 60-62 are 8 beats, but they held her 16-beat solos 57-59 (2× speed). These now use 54-56.
  `clip_block()` asserts that every mapped clip has Heat's beat count, except `BEATS_FREE` = 1, 97 (empty in
  Heat) and 69/70. 69/70 are the 2-beat pre-song stance; BAG1 has no 2-beat clip, and they are likely
  free-running like 71 (not observed).
- Runtime: frame table +0x828[57..66] = 129, 137, 161, 129, 137, 161, 214, 250, 323, 323.
- Not confirmed: whether this is what the tester saw. No 57-62 request appeared in the logged Strike match, so a
  clip from the tester would help.

**Voice / SFX (no change outside Fever).**
- BAG1 `0x80031A7C`.. gates type-2 events with two checks. A per-side flag (`0x80068758[side*20+6] & 0x40` →
  only in state 4) was 0 in the demo. An id remap (`0x1105`, `0x1006`, … → `0x4100`-`0x4102`) only applies when
  `**0x800979D4 == 1`. Demo values were 0/2/8/9, so it is likely the stage number.
- BAG1 attract demo with Frida: 4 `0x1105` events, 4 plays. Her move voice therefore plays as often as in BAG1.
- Her bank (47,312 B) is smaller than Heat's (78,896 B), and the SFX table rows and tone attributes have the
  same format. The Fever music (`BUST2_04.XA` ch 4) is byte-identical to retail.
- The constant voice was the Fever Time issue above.

**Comet's stage flashing (not Frida-specific).**
- Frame-by-frame brightness shows the "SUSHI" neon sign blinking (2-frame alternation,
  `comet_neon_blink.png`). With Heat on the same stage there are larger white-out flashes.
- The Frida build changes no stage entry (only TOC rows 34, 36-42). The user notes that Comet's stage is
  generally unoptimized; that work is a separate to-do.

**New save, character select.**
- Booted with no card (slot swap at boot; the persistent card was not written).
- Locked secrets show white blanks, and Frida shows "?" with three blank tiles. Image: `new_save_select.png`.
- Cursor: object 9 Down → 18 (Frida); Right/Left/Down from 18 stay on 18; Up → 9. The blanks cannot be selected.
  Down from object 8 does not reach her.
- The 2026-10-17 export (15:56) predates the blank tiles (`3f8197b`, 20:26), which explains the tester's report.

## 13. Her stage: chart, hype effects, cameras (2026-10-18)
**Chart (fixed).**
- BAG1 charts list only the solos (types 1/2); type 0, including the implicit tail, is both players dancing to
  commands. In the BAG1 attract-demo request log, both dancers request moves on the same frames in a type-0
  section.
- BAG2's type 0 means no commands and type 3 means both dance. So the old chart (BAG1 types copied 1:1) gave
  64 idle beats, and her notes started only at the first solo.
- `build_frida_song.bag2_chart_both()` maps BAG1 0 → BAG2 3 after a 4-beat type-0 intro (stage 11's chart also
  uses 4): `0:4 3:60 1:16 2:16 3:64 2:16 1:16 3:72`. `frida_stage_ovl` uses it; the Comet-stage song experiment
  keeps `bag2_chart()`.
- Runtime (Heat vs CPU Frida, her stage): command bars for both players right after "GO!". Frida scored 60 by
  beat 8. Image: `frida_stage_notes_from_start.png`.

**Hype effects (fixed: two bugs).**
- draw_wrap read P2's score with `lw t2` and used it in the very next `slt`. The MIPS load delay made the
  "leading score" a stale register, so hype was effectively random/zero; seen at runtime: 11970 picked over 16000.
  A nop fixes it.
- BAG1 thresholds 15000 / 45000 are about 3× BAG2 scoring:
  - BAG1 demo CPUs reach 4800 after 40 beats; BAG2 CPU Frida reaches 1530.
  - Her whole BAG2 song as CPU ends near 16500, with 15000 only at beat 244 of 264.
  - New thresholds: 5000 / 15000.
- What hype does (her BAG1 code): light fades and a transition on level change, and particle spawns
  (`0x801E2278`, three calls per frame at level 1).
- Runtime with P1's score held (memory_watch freeze): hype 0101 at 6000 (the sky dims) and 0202 at 16000 (the scene
  darkens, leaves blow across). Image: `frida_stage_hype_levels.png`.
- Load-delay audit of all generated code (exe patches and rows 34/36/41 overlays): one more hazard, in frida_fx's
  leap-sound flag (`lbu t0, 0x4e(s0)` in a branch delay slot feeding `bne`), now with a nop. The only remaining
  hits are Heat's retail `lw t0` → `sw t0` pairs.

**Cameras (open).**
- Her BAG1 stage file has only the intro path (ST_FRIE child 7, one 1804-byte path). BAG1's dance cameras are
  generic: `DFS1/G_COMM_E.DFS` child 0 is 21 paths in the same per-frame format as BAG2's stage camera lists
  (flag 0x4000/0xC000, frames 60-240).
- BAG2 stages carry their own lists (Heat: intro + 27). Her clone uses Heat's 27, some of which look into her
  roof.
- BAG2's director is driven by the score difference (`0x80014D88` → `0x80016830(P2 - P1, byte 0x8004F41A)`), so the
  camera moves toward the leader. The path evaluator is `0x80014124` (via `0x800178A0`, writing camera position
  `0x8005E538` and target `0x8005E4A8`). `*0x8008A304` = a 16-byte schedule table at `0x8009F3C0` ({path, -1, -1,
  -1} rows), not the paths themselves.
- BAG1 attract demo on her stage: intro fly-in from behind the tiki pole, then a fixed frontal two-shot, lower and
  wider than BAG2's, with palm leaves and tiki masks in view. The demo ends before any solo.
- Next: BAG1's director (which of the 21 paths, when), then either drive BAG2's evaluator with BAG1's choices on
  her stage, or put BAG1 paths into the 27 slots by role.

**Unlock.** Her unlock requirement is still to be decided, so for now she is always unlocked (unlock bit 18 is
always set), and a completed save shows her too.

## 14. Tester fixes and BAG1 cameras (2026-10-20)

The camera decision was option 1. Implementation, Ghidra edit locations,
actual controller-input tests, the Shorty wolf projection fix, Practice-based
Debug Stage Select, and current validation limits are recorded in
[FRIDA_TESTER_FIXES.md](FRIDA_TESTER_FIXES.md). That note supersedes section
13's open camera plan and four-beat non-playable intro.

## 15. BAG1 alternate costume (2026-10-20)

Frida now retains the native Cross/Circle costume choice as green/blue, and a
CPU mirror uses the opposite costume. Her BAG1 alternate model texture is from
`PLAYER3E/P_FRIEA3.DFS`; A/B denotes player side. See
[FRIDA_ALT_COSTUME.md](FRIDA_ALT_COSTUME.md) for guarded Studio edits,
source-asset comparison, controller-input tests and limitations.
# Select art and campaign follow-up, 2026-10-25

The user supplied a replacement Frida select-art PNG, now preserved at
tools/assets/frida/select_art.png and converted through the established
152x240 contain/bottom-aligned pipeline. The same session completed the prior
campaign-map pointer repair: the independent icon-height pointer at
80034868/6C now targets native 800569FF instead of retired 8002DA37. The complete
record and runtime evidence are in notes/select_updates_20261025/HANDOFF.md.


2026-10-25: native Heat mirror comparison now excludes port-host costumes via
Main8002DB10 / Game Flow800963E4, independently of the select-side visual-group
fix. Heat versus Frida on Heat's stage cold-booted as packed0040, preserving
Frida's main costume. See notes/options_vs_debug_20261025/HANDOFF.md and the
shared docs/PORTING_BAG1.md contract before adding another host-costume port.

2026-10-26: shared stage framing now handles every native character scale and
companion, rather than accepting only scale 85. Frida's enabled C camera was
imported into its existing Studio program. See
`notes/stage_scale_20261026/HANDOFF.md` for cause, candidate and runtime evidence.
The same helper now scales native vertical offsets with the models, including
McLoad/H-Kong and companions. Stage select ends Frida, Hamm, RANDOM; the stage
ids stay 13/14 while their ring slots become 12/13.

2026-10-26 music verification: Frida's US source is about3.2 dB below the native
song median in RMS energy, within the native range. Hamm's JP source is about
8.4 dB below. Both imported audio payloads match their sources exactly and
both stages use the same live gain as Heat. No audio/volume changes applied;
see `notes/song_volume_20261026/HANDOFF.md`.

2026-10-26 attack camera: the native attacker pose was computed before the
Frida stage callback, then overwritten by its BAG1 director. The enabled C
wrapper now yields while native owner 8005E525 is nonzero, through the shared
presentation predicate. Studio imported and saved the guarded code change;
native target selection, easing, hold and matrix building remain in use.
Runtime evidence and regression scope: `notes/attack_camera_20261026/HANDOFF.md`.

2026-10-26 solo-camera floor correction: common BAG1 path15 reaches -2548Y
before its dancer offset. Forced through the existing path setter, both
Frida solos crossed below floor0 (minimum -1996). The shared pose output
`bag1_camera_pose.h` now limits rendered eyeY to128 before native LookAt,
keeping the raw spline, target, X/Z and roll intact. The guarded enabled-C
import replaces FridaCamera_Angle in Studio. Both solo sides are covered by
runtime evidence and all eight paths by executable candidate tests. Shared
Hamm correction and limitations: `notes/solo_camera_20261026/HANDOFF.md`.

2026-10-26 hybrid camera: score influence now stops at +/-6144 camera-only
BAG1 units, before the final winning-character close-up tier. Both signs
and all scheduled predecessor tests were updated through guarded Studio
edits. BAG1 solos, lower-lead motion and easing remain; BAG2 still supplies
attack/Fever/result cameras. Actual scores and stage hype are unchanged.
Shared policy and runtime evidence: `notes/hybrid_camera_20261026/HANDOFF.md`.
# 2026-10-26 result animation cleanup

The shared policy in `tools/bag1_animation_policy.py` now fills every BAG2
win/loss variant with Frida's own BAG1 clips. Previously only physical 94 and
99 used her result clips; the other variants came from Kitty-N. Hamm applies
the same policy and no longer uses Heat for BAG2-only reaction fallbacks.
The existing role/alias code ABI and Studio baselines are preserved. Runtime
evidence, build hashes and remaining limitations are recorded in
`notes/port_cleanup_20261026/HANDOFF.md`.

2026-10-28 shared campaign backup repair: preserve the autosave instruction
overlapping the old backup at 8002EF8A. The final linker retargets both backup
readers to a verified copy at 8004EF88 instead. This fixes invalid Route A
opponents without removing Studio edits. Frida ordinary campaign loading,
native Heat loading and conditional Hamm VS loading passed on the remapping
candidate. See `notes/controller_remapping_20261028/HANDOFF.md`.

