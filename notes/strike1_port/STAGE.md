# BAG1 Strike stage port (BAG1 ST_STRI.DFS -> BAG2 stage-overlay ABI)

Started 2026-11-02 (Claude, primary checkout, branch `gaso-port`, not committed). Scope: the stage
package builder `tools/strike1_stage.py`, its static tests `tools/test_strike1_stage.py` and the
research scripts in `notes/strike1_port/research/` (`stage_*.py`, `calls_map.py`, `fieldflow.py`,
`sound_banks.py`, `common_sprites.py`). Not in scope (integration session): archive row 508, the
added-stage list entry, the XA track, `native_tables` CODE_ROWS registration, `bag1_ports.json`, the
ring/route/preview, the build and the runtime tests. Recipe and layout: `tools/heat1_stage.py`
(Heat (BAG1), stage 17), the reference for this port (docs/PORTING_BAG1.md s6 and s7 "BAG1 version").

Labels: **Confirmed** (direct evidence: bytes, code, offline execution), **Likely** (strong evidence,
not runtime-verified), **Unknown**. "Offline" = checked by the tools and the tests, not in the running
game. Sections 1..7 were written before the first boot; section 8 now holds what ran. One bug surfaced at runtime that
the offline checks could not see: section 10.

Output: `python tools/strike1_stage.py` -> `BAG2_build/generated/strike1/stage/stage.dfs` (344168 B since section 10)
and `stage_report.json`. Tests: `python -m unittest test_strike1_stage` from `tools/` (35 tests, OK).

Constants: stage id 18, archive row 508, XA track 17 (BUST2_03 ch 1), Debug marker 0x92, CPU identity
0x18 (native id 24), BAG1 id 1 (song, chart, stage tables).

## 1. Source and region decision

`ST_STRI.DFS`, 7 children (Confirmed, `research/stage_inventory.py`). JP (`extracted/BAG1_JPN/STAGE`)
and USA (`extracted/BAG1_USA/STAGEE`) differ **only in child 0** (byte comparison):

| # | Size | Content | Package use |
|---|---|---|---|
| 0 | USA 4887 / JP 5023 | DBI_ stage code: USA code+data 0x130B, bss 0xC13 at 801E17B0..801E36CE; JP 0x1393 / 0xC0D at 801DCDF8 | USA body, relocated |
| 1 | 135784 | SEDT: bank 0 = effects 0x4100..0x4102, banks 1..5 = BAG1 announcer 0x3000 | shared `stage_sound_bank` -> BAG2 Heat's effects bank + BAG2 announcers (s5) |
| 2-4 | 33056 / 32864 / 4160 | three 4-bit TIMs (BAG1 records 800580F4 + 48*i) | records 0..2 |
| 5 | 15524 | model, 44 nodes | `bag1conv.convert` -> 16196 B, parses |
| 6 | 1812 | 1 camera path (intro, **150** frames) | path 0 of the 28 |

**Region decision: port the USA DBI_ (Confirmed equivalent behaviour).** The JP and USA stage
code are different compiles of the same source, not different behaviour:

- JP loads stages at **801DCDF8** (JP exe 80010D30; USA 801E17B0 at 800120A4) and references JP exe
  addresses; entries JP DRAW 801DDC60 = 80052AA8[1], INIT 801DDED8 = 80054CDC[1] (USA 801E25DC =
  80056D7C[1], 801E2810 = 80058FC4[1]).
- `research/stage_region_compare.py` splits both into functions (DRAW, INIT, every jal target):
  **13 functions in both, same order, same in-body call graph**, exe calls to the same routines
  (JP 800277F8/80028284/80032BDC/8004704C/8004707C/800470DC/80048D3C/80049ADC/8004C758 = USA
  8002A2B8/8002ACA0/80035A30/8004AFFC/8004B02C/8004B08C/8004FB0C/8004D044/800500FC), and the literal
  data after the code (light records, UV tables: 591 B) is **byte-identical**. Both bodies are fully
  reached from DRAW+INIT and have no indirect jumps in code.
- Five functions match on every feature (callees, constants, struct offsets, data refs). The other
  eight (f0 801E17B4, f3 19F4, f4 1CCC, f5 1CFC, f6 1DE8, f7 1F5C, f10 2444, f11 DRAW) were read side
  by side (`research/stage_region_diff.py`, and the paste-compares recorded in this session); every
  difference is a compile difference:
  - address materialisation: JP `lui at; addu at, index; lbu -off(at)` where USA forms the table base
    with lui/addiu (f0, f7, f11); JP absolute `lhu 80053E64/66` where USA loads record 1 `+0x28/+0x2A`
    from a base (f0: JP 80053E0C = USA 800580F4 records); JP sin table base 8004E114 reached as
    `8004EE14 + 0/-0x800` where USA uses `80051B74 + 0xD00/0x500` (f6, same two entries); JP
    80054D0C = USA 80058FF4 common sprite records (+0x16/+0xA4 in both, f7);
  - loads of the same value at a different width where only the low half is stored (f3 `lw` vs `lhu`
    before `sh`; f5 `lw` vs `lhu` frame delta before `sh`; f7 `lh`+`andi 0xFF` vs `lbu`);
  - register allocation, delay-slot scheduling, stack frame sizes, an inverted count-down loop in f4
    (JP counts the byte offset 0xBE0..0 by 0x20, USA the index 95..0: same 96 clears);
  - bss order (JP particle table at B+0x9, USA B+0x11; timer B+0xC09 vs B+0xC11; B+1/B+5 equal).
  The light-set copy in DRAW writes the same records (from the same literal data offsets D+0xB4,
  D+0x114, D+0x15C) and the same fade counters (60) into JP's light block; the hype/previous-hype
  compare, frame>>7 % 3 texture frame, particle spawn period (300) and counts (48 of 96), sprite frame
  caps (11, 15) and UV tables are identical.
- Therefore the **USA body is ported** (the shared `frida_stage_ovl` REMAP/CALLS are keyed on the
  USA exe; porting the JP one would need a JP->BAG2 map for 18 exe addresses and nothing would change
  in behaviour). The JP-only parts of Strike are in the character files (model, second TIM, overlay:
  `PORTING_LOG.md`), not in the stage. The JP-specific stage input is the **chart** (s3).
- The camera director is BAG1 USA exe code (shared `frida_camera`, every port): not region-specific
  for the stage.

## 2. Inventory (what the stage does; function map from `research/stage_body_usa.asm`)

No stage-object (800979D4), node or character (80069390) access at all (`research/fieldflow.py`:
empty), so **no struct rewrites**. He reads no BAG1 game-flow flags (80068704) and no beat index.

| Function | Role |
|---|---|
| f0 801E17B4 | texture animation: every 128 frames (frame counter >> 7, mod 3) `MoveImage`s a 16x24 frame inside record 1's page (TIM child 3) from offset (0x30,0x50)/(0x20,0x68)/(0x30,0x68) (table D+0x1BC) to (+8,+0x40); B+1 keeps the last frame (INIT sets 0xFF) |
| f1 801E1858, f2 801E18DC | inline GTE: RTPT of a 13-point row at y=0 (x = -2928 + 488*i), depth-cue (DPCT) colours from D+0x1C4/D+0x1CC |
| f3 801E19F4 | the **floor**: 20 rows x 12 tiles (z = -4880 + 488*k) of textured POLY_FT4 (record 0, 64x64 UV, edge rows from v 64), per-vertex depth-cued colour, screen-culled, linked into the OT (+0x200) from the double buffer (index 800774EC); uses the scratchpad 1F800034..1F800152 as Frida/Hamm/Pinky/Gas-O/Heat (BAG1) stages do |
| f4 801E1CCC | clears the 96 particle slots (0x20 B each at bss 801E2ACC) and the spawn timer |
| f5 801E1CFC | **hype >= 1**: every 300 frame-delta units (timer 801E36CC) spawn 48 smoke puffs from one of six random emitter positions (f6), animate (f7) all live ones (pause byte respected) |
| f6 801E1DE8 | particle init: random speed/height, fixed direction (sin table 0x500/0xD00), mirrored left/right |
| f7 801E1F5C | particle update + draw: 16 sprite frames (UV table D+0x1D0; caps 11 then 15) on the BAG1 common sprite sheet (records 80058FF4: +0x16 tpage, +0xA4 CLUT + 0x2C0 = CLUT row 11) through the billboard 80035A30 |
| f8/f9 801E23B4/23FC | random helpers (rand 800500FC) |
| f10 801E2444 | INIT helper: builds 2 x 20 x 12 POLY_FT4 (0x28 B) in the **stage heap** passed in a0, returns a0 + 0x4B00 |
| f11 DRAW 801E25DC | f0, f3, f5; if hype != previous hype: hype 1 -> light set A (3 x 32 B from D+0xB4 into the light block +0x68, 3 x 24 B from D+0x114 into +0x20), else (2, or 0 after a retry) -> light set B (3 x 32 B from D+0x15C); fade counters 60; then light-fade update 8002A2B8 |
| f12 INIT 801E2810 | light set-up 8002ACA0 (D+0, D+0xC, D+0x6C), f10 (heap), last texture frame = 0xFF, f4 |

Hype levels: 0 = floor + texture animation; 1 = light set A and smoke bursts; 2 = light set B, bursts
continue. Effects: smoke puffs (sprite), floor depth cue, light fades, VRAM texture animation.
Sounds: **none from the stage code** (no call to 80034F40/800350E4, no id immediate). His bank
0x4100..0x4102 is played only by the BAG1 exe: on stage 1 (stage object +0 == 1, s7 = 1 at 800319CC)
80031AE0..80031BF4 swaps certain dancers' move sounds (ids 0x1006, 0x1105, 0x120A, ...) for 0x4100/01/02.
BAG2 has no such path and different character sound ids: **not ported** (Unknown whether wanted).

## 3. Chart (JP, Confirmed from SLPS_012.32)

JP table 8004D980[1] = 8004D748 (the same indexing gives Hamm JP 520/6266, matching the shipped Hamm
chart): first beat frame **920**, **6264** frames, **192** beats; sections 32 both / 16 P1 / 16 P2 /
8 P1 / 8 P2 / 8 P1 / 8 P2 / 64 both / 16 P2 / 16 P1 (sum 192, no implicit tail; BAG1 type 0 -> BAG2 3).
Packed (intro beats 0) into 30 B at BASE+0x40. USA (800513DC[1] = 800511A4) starts at **955** (same
frames/beats/sections): the JP song needs the JP chart. Derived: solo ticks (16*6264+96)//192 = **522**
(frida_camera `solo_ticks`, camera.c BAG1_SOLO_TICKS); intro path 150 frames, stretched over 300
ticks by the shared camera.c (BAG1 80019774), 30-tick blend to the home shot, held to the first beat.

Song (integration): JP `XA/DANCEXA1.XA` channel 1, **2476** sectors (counted in the test; coding 0x01,
EOF on the last). Duration entry `80048CB0 + 17*2` = ceil(2476/18.75) = **133 s**; 133*60 = 7980 >
920+6264 = 7184 (tested). Song level byte: not measured (BAG1 songs are 4..8 dB low; Pinky/Hamm use 255).

## 4. Data references (36 lo fixes at 35 lui sites, 0 unmapped) and calls

Shared REMAP: sin table 80051B74, world-screen 800613B8, pause 800674A4, light-fade block (uniform
-0x8A58; new offsets 80069168/80069210/800692F8 next to Heat's 800691B0/80069220/80069308), light block
pointer 80069368, frame counter / OT / frame delta / buffer index 800774DC..EC. Port-specific:

| BAG1 | BAG2 | Status | Evidence |
|---|---|---|---|
| 800580F4 (records 0..2 + terminator; reads rec 0 +0x14/+0x16, rec 1 +0x28/+0x2A) | BASE+0x800 (801DB9B8) private records | Likely (= every port's block) | record format = BAG2 TimSprite; **+0x28/+0x2A = pixel rect x/y**, filled by BAG2's stage loader too: 80032874 passes 80055F64[stage] to TimTable_DecompressUpload 800302CC -> TimTable_LoadCore 8002FF80, which stores the rect at +0x28 (80030270); BAG1's loader 800382DC stores it at the same offset (800385DC). Tested |
| 80068714 hype | BASE+0x700 (801DB8B8) | Confirmed pattern | draw wrapper, thresholds 5000/14999 (BAG1 15000/45000 / 3) |
| 800979D0 previous hype | BASE+0x701 | Confirmed pattern (Pinky/Heat (BAG1)) | written after his draw; his draw compares the two (light-set switch) |
| 80058FF4 common sprite records | 80055FCC g_HudSprites | Likely (Gas-O, same two fields) | +0x16 / +0xA4 as BAG2 80019878/80019888; all **16** sprites he uses (Gas-O's 9 plus a second row 9..15) exist in BAG2 row 8 child 1 at the same place, 0..7% of texels retouched, CLUT row 11 identical (`research/common_sprites.py`, `particles_bag1.png` / `particles_bag2.png`) |

Calls (`research/calls_map.py`, byte search; funcmap only as a hint):

| BAG1 | BAG2 | Evidence |
|---|---|---|
| 8002A2B8, 8002ACA0 | 80022D48, 80023504 | shared light routines (field-for-field, runtime-tested on all ports) |
| 8004AFFC, 8004B02C, 8004B08C, 8004FB0C, 800500FC | shared `frida_stage_ovl.CALLS` | exact byte matches (test) |
| 8004D044 (MoveImage) | 800482F4 | masked match (Gas-O/Hamm map; libgpu-internal addresses differ) |
| 80035A30 (billboard + world matrix) | private copy 801DBA78 (628 B) | no byte twin (BAG2 8002DB48 rescales the size); Heat (BAG1)'s copy; data 80056D48/800613B8, calls 8004AFFC/8004B08C/8004B47C/8004FB0C/8004FA0C all shared |

## 5. Relocation coverage

- **Confirmed (offline):** no `jalr`, no `jr` other than `jr ra` in his code (the inventory's
  "indirect" 801E2AAC is literal data after END_CODE 801E286C), no lui/addiu pair forming an in-code
  address (fixed-point `jalr_targets` = empty, so `JALR_TARGETS = ()`); DRAW + INIT reach **1070 of
  1070** code words. `build()` asserts the empty jalr list, the empty target list and full coverage,
  so a changed derivation fails the build (Hamm's hype-2 crash cannot recur silently). The private
  copy has no `jr`/`jalr`/absolute `j` (asserted).
- No lui/lo constant pair inside 80010000..80100000 that is not an address (1F80xxxx scratchpad,
  0x00FFFFFF/0xFF000000 masks, 0xAAAAAAAB/0x68DB8BAD/0x2AAAAAAB divide constants are outside it).
- The literal data holds no pointers (tested); the bss ships zeroed; only lui/lo immediates and
  jal targets change inside the code (tested).

## 6. Package layout and host values

BASE 801DB1B8: timeline (Heat's 28 B) +0, chart +0x40, stub/init +0x100 (stub 801DB2B8, init
801DB2C0: clears hype + previous, then `j INIT` with a0 = the stage heap untouched), draw wrapper
+0x500 (801DB6B8), hype/previous +0x700/+0x701, records +0x800 (801DB9B8..801DBA78), private copy
80035A30 at **801DBA78**, camera block **801DBCF0** (state 801DE5BC, extras 801DEEF4, angle 801DEFF4),
camera.c **801DF240** (2512 B, to 801DFC10), body 801E17B0..801E36D0 (bss zeroed).
**Package end 801E36D0** (DBI 34072 B) <= PACKAGE_LIMIT 801E9DA4 (Gas-O's end; the VS loading stack
lives at ~801EAD00..801EAEE0). Copy + camera stay in the gap before the body, as heat1_stage.
Archive package 313896 B (DBI, SEDT, 3 TIMs, model, 28-path camera block): below native stage 0
(471688).

Slots (same 14 keys and order as Hamm's table; tested): 80052F10 = 80052F78 = 801DB2B8 (stub),
80052F44 = 801DB6B8 (draw), 80055F98 = 801DB2C0 (init), 8004F280 = 801DB1F8 (chart),
80052E50/80/B0/E0 = 801DB1B8/BC/C4/CC, 8005674C/50/54 = 0x600 (1536, BAG1's global stage scale
vector 80059494), **80013E18 = 0C077C90 (jal FridaCamera_Update 801DF240)**, 80055F64 = 801DB9B8.

**Host values vs Gas-O's: equal except slot 12** (80013E18, the per-frame call) - Confirmed
(`strike1_stage.gaso_comparison()` = [12]; `test_host_values_equal_gasos_except_the_call`; the call's
high half is 0x0C07 so `added_stages.low_call` accepts it: AddedStage.call = **0x7C90**). His entry can
share GasoValues as Heat (BAG1)'s does.

Textures (Confirmed, `research/stage_tims.py`): pixels (512,0,64,256), (576,0,64,256), (640,0,8,256)
inside native stage 0's pages; CLUTs (960,32)x8, (976,32)x2, (992,32)x1 inside its CLUT block
960..1023 x 32..62. The texture animation moves pixels only inside record 1's page (tested).

Camera (offline, tested): shared `camera.c` via `bag1_stage_presentation.compile_camera`;
`score_limit_patches('Strike (BAG1) - Stage', 801DBCF0)` applied; director angle -> `j
FridaCamera_Angle` + nop; solo floor executed (eye Y >= 128); BAG1 event handlers (Fever/win/lose
shots) in place at the block's 80018CB4 (only relocated/documented edits); no fixed 149/150 constant;
his intro runs to the BAG1 home shot (0,752,4000) -> (0,752,0) at tick 340 on the retail exe; retry
(g_MatchTimer smaller) replays the intro; attacks keep the BAG1 director (EXTRA+0x46 bit 0x08); 28 paths
= his intro + 21 BAG1 common + 6 native Heat (22..27, result paths 60 frames).

Sound bank (Confirmed policy): his bank 0 ids 0x4100..0x4102 are not 0x50xx, so `stage_sound_bank`
supplies BAG2 Heat's effects bank 0 and BAG2's announcers (ids equal row 234's, tested). Nothing in
the stage plays an effect; host stage 0 opens bank 0 + one random announcer bank.

## 7. Integration needs (for the integrating session)

1. **Archive row 508** = `strike1_stage.build()[0]` (313896 B, 7 children). Register it in
   `native_tables.CODE_ROWS` (name ending in `Stage`, e.g. `('Strike (BAG1) - Stage', 0x801DB1B8,
   508, 0)`) so the BSS relink rewrites 8008A2C8-style reads (he reads 8005E4D0/8005E7C4/80060xxx/
   8006EE78..90/80055FCC; without it: Pinky's black screen / bus error).
2. **Added-stage entry** `{0x92, 0x18, row, 17, GasoValues, 4, 0, STRIKE1_CALL}` with call 0x7C90
   (or `added_stages.strike1_call()` in the working tree). **Pitfall: `AddedStage.row` is a `u8`
   (decomp/pinky/stage/added_stages.h) and row 508 does not fit.** The working tree's
   `added_stages.strike1_row()` already refuses rows >= 256. Either widen the field (e.g. `u16 row`
   with `track`/`stride` packed into the other bytes so the entry stays 12 B, and update every entry
   and `AddedStage_Finish`'s `Archive_StartRead(s->row, ...)`) or give the stage a row below 256.
3. **`tools/bag1_ports.json`**: camera block base `report['camera_base']` = 801DBCF0, song duration
   133 s, track 17.
4. **Stage heap**: his INIT takes 0x4B00 B of the stage heap (BAG2 80031E38 keeps v0-a0, as BAG1);
   Heat (BAG1) takes 0x7D00 and Frida also allocates there (Likely fine; check no load fails).
5. Shared test lists (`test_ported_stage_guards.stages()` / `test_director_exit_delay_slots_stay_nop`,
   `test_ported_end_shots`) once the row exists.
6. **Exe/Studio edits for the stage itself: none.** No caves, no flag emulation, no sound wrapper.

## 8. Runtime results

All on cold boots of the test image (`HANDOFF.md` has the table). 1: Debug, campaign rival and VS all load and dance.
2: floor, depth cue and geometry looked at against BAG1. 3: hype 1 and 2 reached by score in the port; the green and red
lights and the smoke match BAG1's look (BAG1's levels were forced by RAM write, stated in `runtime/bag1_jp/attack_usa.py`).
Pause during a burst and bursts in Practice/Dance View were **not** tested. 4: smoke drawn; frames 9..15 not checked one by
one. 5: intro, solos, Fever and Retry at both moments ran; attack seen; the lose shot was not seen on this stage.

The list as first written:

1. Load via Debug Stage Select **and** the campaign/CPU route (identity 0x18) and conditional VS:
   renders, no bus error, VS loading screen survives (package end 801E36D0).
2. Floor tiles and depth cue; the texture animation every ~2 s (record 1 rect from BAG2's loader).
3. Every hype level, forcing scores in RAM if needed: leading 5000 (light set A, smoke bursts of 48
   every 300 units), 15000 (light set B); pause during a burst; bursts in Practice/Dance View (scores
   0 -> none).
4. Smoke puffs drawn with g_HudSprites' page/CLUT row 11 (Gas-O's smoke is runtime-tested with the
   first 9 frames; frames 9..15 untested).
5. Intro (150-frame path over 300 ticks), Ready/Go, solos (522 ticks), attack camera, Fever, win/lose
   shots, result paths, Retry before the first beat and mid-song.

## 9. Open questions

- Retry: hype returns to 0, so his draw applies light set B (not INIT's lights) after a retry from
  hype 1/2; whether BAG1 reloads the stage on retry is Unknown (same open item as Heat (BAG1)).
- BAG1's exe-side stage sound swap (0x4100..0x4102 for some dancers' move sounds on his stage) is not
  ported; Unknown whether the user wants it (it would need a BAG2 character-sound hook).
- Frame-delta pacing of the 300-unit spawn timer and particle motion in BAG2 (8006EE8C), same
  assumption as every port.

## 10. Bug found against BAG1: type-2 nodes drew nothing (fixed)

First boot: the floor and dancers were right but the prison was gone, leaving the struts under the floor and tiny far-away
lights. The tests passed, so this was found only by putting a BAG1 run beside it. Node positions, scales, object
matrices, GTE lights, fog and textures all matched BAG1 (`runtime/stage_probe.py`, `runtime/bag1_jp/stage_usa.py`).

The cause: 30 of his 44 nodes are type 2, "reuse the mesh of the node idx entries later" (four lamps, four wall sections
and so on share one mesh). BAG1's stage draw takes type 2 (BAG1 8002DDFC). BAG2's does not:
`Stage_DrawNodeList 80029F04 -> Stage_DrawNode 80029DBC` checks `type == 1` (80029E34), confirmed at runtime with a0
= the stage's nodes (`runtime/draw_path.py`). No native BAG2 stage sampled has type-2 nodes, and neither did any earlier
port. Only the last node of each set drew, at the far end of the corridor. Readable C:
`decomp/main_executable/readable/model_nodes.c`.

The fix is data only: `bag1conv.expand_reused_meshes` gives each such node its own copy of the mesh (model 16196 ->
46532 B, package 344168 B, under native stage 0's 471688). Guards:
`test_ported_stage_guards.test_ported_stage_models_have_no_mesh_reusing_nodes` and `test_strike1_stage`.
