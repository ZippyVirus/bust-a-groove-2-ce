# Pinky port: technical analysis

Started 2026-10-27. Labels: **Confirmed** (direct evidence, checked), **Likely**
(strong evidence, not runtime-verified), **Unknown**. "Offline" means checked by
the converters and renders, not in the running game.

Workspace: branch `claude/modest-dhawan-4191c6` (worktree). The tools run against
the main checkout's extracted discs and shared port helpers (`tools/pinky_env.py`)
and write only to `BAG2_build/pinky/` in the worktree. The authoritative candidate
`BAG2_build/candidate` and the Studio project are not modified.

## 1. Source inventory (BAG1 USA, `extracted/BAG1_USA`, read-only)

BAG1 character id **6** (Confirmed: file order in every BAG1 table, `bag1map.py`
names list, chart/song index).

| File | Children | Use |
|---|---|---|
| `PLAYER1E/P_PINKA1.DFS` | TIM portrait 162x80, TIM name 120x18, TIM 156x36, DBI overlay (7768 B), model TIM 1, model TIM 2 (eyes, name label, tarot cards), SEDT SFX bank (ids 0x1600-0x1609), SEDT name call (0x2060/0x2061, "vs" 0x20F0) | P1 texture/code row |
| `PLAYER1E/P_PINKB1.DFS` | same; child 2 differs (P2 side art) | P2 side variant (A/B = player side) |
| `PLAYER2/P_PINKA2.DFS` | model (50820 B), 84 clips | model row. **No prop model** (Hamm has a third child) |
| `PLAYER3E/P_PINKA3.DFS` | as A1, only child 4 (first model TIM) differs | costume 2 texture |
| `PLAYER4/P_PINKA4.DFS` | model (50448 B, different geometry), identical clips | costume 2 model |
| `STAGEE/ST_PINK.DFS` | DBI (7642 B code+data, 2126 B bss), SEDT (7 announcer banks, id 0x3000 each, no effects bank), TIM pinkst1, TIM pinkst2, model (24 nodes), 1 camera path (135 frames, 12 B/frame) | stage row |
| `XA/DANCEXA1.XA` ch 6 | 2718 sectors (145.0 s) | song (USA) |
| `extracted/BAG1_JPN/XA/DANCEXA1.XA` ch 6 | 2718 sectors; only 58 of 2718 payloads identical to USA | song (Japanese) |

Song chart (BAG1 USA table 800513DC[6] = 80051214; JP 8004D980[6] = 8004D7B8,
byte-identical): first beat frame 600, 7670 frames, 256 beats, sections
96 both / 16 P1 / 16 P2 / 8,8,8,8 alternating / 32 both / 16 P2 / 16 P1 / 32 both
(Confirmed from the tables). USA and JP audio differ (**language choice needed**).

## 2. Engine compatibility: character

- **Clips (Confirmed, offline).** 84 clips, same count and per-slot beat counts as
  Frida's. The frozen `ROLE`/`SLOT` map (101 BAG2 slots) therefore applies
  unchanged; `pinky_assets.clip_block` asserts the beat count of every slot.
  Attack = BAG1 clip 63 (type-0x10 events at frames 18 and 71, values 0 and 2).
  Fever = clips 82/83 (32 beats each).
- **Model (Confirmed, offline).** `bag1conv` (24 -> 32 primitive lists) parses
  exactly (`parse_model(m)[2] == len(m)`) for both costumes. Rendered with
  BAG2's exporter (`BAG2_build/pinky/preview/pinky_main.png`, `pinky_alt.png`).
  Packages 310532 / 310160 B, under Heat's 340816 B model buffer.
- **Overlay (Confirmed by disassembly of the BAG1 overlay at 801DA778).**
  Exe tables (P1, 14 entries, index 6): node map 80057EC4 -> 801DA928, hand handler
  800593B4 -> 801DAA20, init 80057F34 -> 801DC394, attack 80059424 -> 801DAEA0,
  per-frame 80055924 -> 801DC2B8.
  - Hand codes (jump table 801DA77C): 1/2/3 set node 14's child to 15/19/21;
    4/5/6 set node 17's child to 18/20/22; 0 resets; 101-106 blink (MoveImage of
    eye frames). Init copies 15->19, 18->20, 15->21, 18->22. **Identical to
    Hamm's links/copies.**
  - Attack 801DAEA0: event 0 spawns up to 3 tarot cards (state records 0x4C,
    2 sides x 0xE4 at 801DC5D4) at the hand node (801DC5C9), cards drawn from
    her second model TIM (DEVIL/FOOL/POWER/...); event 2 plays SFX 0x1603 and
    launches them (801DB340). Update/draw 801DBDA4. Needs a port like Frida's
    wolf (`frida_fx.py`) or Hamm's burger C. **Not ported yet.**
- **Sound ids.** Her bank 0x1600-0x1609 -> 0x2300-0x2309. A scan of every retail
  BAG2 SEDT found character banks 0x10xx-0x22xx only (Confirmed). Winner call:
  BAG1 table 80054E3C[6] = 0x1604.
- **Potential risk found (unverified):** Frida's 0x1Cxx ids also exist in native
  banks (rows 113/114/185/186, ids 0x1C00-0x1C09). BAG2 resolves the first
  matching id in load order, so a Frida match against that character may play
  the wrong sound. Not tested; recorded in PORTING_LOG.md.

## 3. Engine compatibility: stage (`tools/pinky_stage.py`)

Her code stays at its BAG1 address 801E17B0 inside BAG2's stage window. DRAW
801E2900 (BAG1 table 80056D7C[6]), INIT 801E3374 (80058FC4[6]) (Confirmed: same
tables give Frida's and Hamm's known entries).

- **Coverage (Confirmed, offline):** constant propagation from DRAW, INIT and the
  14 targets of the only indirect jump (switch table 801E17B4, bound `sltiu 0xE`)
  reaches all 1813 code words. No `jalr`. 62 data references fixed, 0 unmapped.
- **Data mapping:** shared Frida/Hamm REMAP for 15 addresses. New:
  - 80058844..800588D4: her stage texture records (BAG1 per-stage table
    80058FA0[4]); 2 records + terminator, filled by the loader from TIM children
    2 and 3. Private block BASE+0x800 with BAG2's record format (name pointer
    80010D54, terminator 80010D50) (Likely: same as Hamm's private block).
  - 80068714 hype and 800979D0 previous hype -> private bytes BASE+0x700/0x701,
    maintained by the draw wrapper (Frida's rising-only logic, thresholds /3).
  - 80010003 is a division magic constant, not an address (Confirmed).
- **Calls:** shared map plus six checked here: 8004FBAC = BAG2 8004AF0C and
  8001E0F0 = 8001F110 (byte-identical; the function map's 8004E360 was wrong),
  8004C11C = 80046C8C (identical except its rcossin table address; BAG2 has the
  identical 16 KB table at 80059820), 8004AB6C/FAAC/FAEC (exact). BAG1 80035F10
  (billboard sprite, no BAG2 twin) is copied after the body and relocated.
- **Struct fields (28 rewrites, each old value asserted):**
  - stage object: +0x14 -> +0x28 (8 sites), +0x0C -> +0x20 (3), +0x18 -> +0x2C (2)
    (shared table in docs/PORTING_BAG1.md section 6);
  - nodes: BAG1 stride 0x100, mesh pointer +0xDC, type +0xF0; BAG2 stride 0xB0,
    mesh +0x8C, type +0xA0 (Confirmed by comparing BAG1 loader 800299A4 with BAG2
    80022290). Node 2 mesh (a type-3 point list used for star sprites) and node 1
    type become 0x1EC and 0x150;
  - dancer colour matrix: BAG1 char+0x4420 (written by light update 8002A2B8) ->
    BAG2 char+0x157C (passed to SetColorMatrix at 8002C454, followed by
    SetBackColor from +0x159C). **Likely**; verify in RAM during a hype change.
- **Package:** `[DBI, SEDT (BAG2 effects + announcers, her bank has none), TIM,
  TIM, model, 28 camera paths (intro + 21 BAG1 + 6 native)]`, 331256 B. Overlay
  ends at 801E7578 (limit 801F0000). Stage model rendered offline
  (`stage_model.png`: star-patterned fortune-teller tent with her "P" sign).

## 3b. Tarot-card attack (blueprint for the C port; read from disassembly)

Labels: structure Confirmed from code; meanings Likely until seen at runtime.

- State: 2 sides x 3 cards, records of 0x4C at 801DC5D4 (+side*0xE4 + card*0x4C):
  +0x00 x,y,z (s32), +0x14 vertical speed, +0x20 SVECTOR spin, +0x28 scale (0x800 =
  half), +0x2C brightness (u8, fades), +0x30 semi-transparency mode, +0x3E CLUT row,
  +0x40 frame timer, +0x42 active, +0x48 card face, +0x49 state.
- Driver 801DB350 (per frame): for each active card, `jalr` through the state table
  801DC574[state] (**an indirect call table: every target must be an entry when
  porting**, see PORTING_LOG #1). States: 0 hold at hand (801DB4AC), 1 rise, then
  after 4 frames aim at the opponent and split into three cards (801DB5A8), 2 fly with
  gravity and start looping SFX 0x1609 (801DB9F8), 3 hold 0x20 frames then mode 2
  (801DBC24), 4 fade out and deactivate (801DBCC0).
- Event 0 (clip frame 18): card 0 appears at the hand node (index from the hand
  handler, 801DC5C9) using the node's world translation (node+0x40..0x48), scale
  0x800, face from a 4-entry shuffle table 801DC7A4. Event 2 (frame 71): SFX 0x1603,
  launch.
- Draw 801DBDA4: one POLY_FT4 billboard per card (quad -64..64 x -128..128, rotated
  by +0x20 and scaled by +0x28, RotTransPers4), UVs from face table 801DC5A8 plus the
  character texture record's UV offset (+0x3E/+0x3F), tpage +0x46 (with the semi
  mode), CLUT +0x44 + row*64, OT depth from sz. Texture: her second model TIM
  (cards at u 128-255).
- BAG1 inputs that need BAG2 equivalents: character texture records 80057E54
  (side*0x38, +0x18) -> BAG2 `CharTexSlots` (now 8005E4E0 after the relink);
  opponent node index char+0x36F2 -> BAG2 char+0x80A; character nodes inline at
  +0x14 stride 0x100 -> `*(char+0x28)` stride 0xB0 (world matrix +0x2C in both);
  frame step, OT, packet pointer, SFX calls (shared REMAP/CALLS). The opponent
  node offsets +0x54/+0x5C (Unknown meaning) must be checked before porting.
- Hit, knockdown and score are executable-side in BAG2 (as for Frida's wolf), so the
  port is visual and sound only.

## 4. Integration requirements (not done)

Common to both identity options:
- archive rows: tex P1/P2, alt tex P1/P2, model, alt model, stage, fever, VS P1/P2;
  all 33-copies (34, 36-50) and Heat/Hamm P2 copies are taken. Free byte-identical
  P2 model copies remain (124, 126, 128, 140, 142, 144, 148..158 even, 196..230
  even), each needing its exe references aliased first;
- XA: a free BUST2_04 channel (or another filler channel) and a duration entry
  `ceil(2718/18.75)` = 145 s; chart end 600+7670 = 8270 frames < 145*60 = 8700;
- select cell: reserved object 20 (locked), name/profile/colour/portrait;
- presentation helpers the Frida/Hamm stages received as Studio edits: actor
  framing 132/85, Ready/Go for a zero-intro chart, attack-camera yield, hybrid
  score cap (6 immediates), solo floor clearance, native result paths (already in
  the camera list);
- tarot attack effect; blink (optional polish).

Heat clone (costumes 6/7): roughly 10-15 resident hooks (loader rows x4, select
fixup, Fever, VS/HUD, CPU route/mirror, endings, Dance View, stage install) in an
executable with about 1.2 KB of free code (notes/native_ids/SCOPE.md).

Native id 19: the 17 executable tables already have capacity 32. Remaining:
costume-indexed tables (80056778, 80056808, 80056850, 80056910, 80056990,
8003B8BC), tables in the select/game-flow/ending modules, loops bounded by 18,
save-block slots with card migration (notes/native_ids/RELAYOUT.md "Not done yet").

## 5. Unresolved questions

1. Identity: decided 2026-10-27 by Dylan: native ids Frida 19, Hamm 20,
   Pinky 21; Pinky in select cell 20 (after Hamm), unlocked from the start.
2. Song region: decided 2026-10-27: Japanese (BAG1_JPN DANCEXA1 ch 6).
3. BAG2 type-3 mesh runtime layout (+4 data pointer, +8 count) assumed equal to
   BAG1's for node 2 (Likely: BAG1 code reads it that way; bag1conv keeps type 3).
4. Colour-matrix offset (Likely, above).
5. Whether the BAG2 stage init passes the same free-memory pointer her INIT uses
   for its sprite packets (Frida's and Hamm's do; Likely).
