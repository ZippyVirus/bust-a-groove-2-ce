# Robo-Z (1G): BAG1 Robo-Z's overlay and its C port (2026-11-14)

C: `decomp/robo1/overlay/robo1_overlay.c` (entries, node map, hand codes, node copies), `robo1_attack.c/.h` (rings,
cylinder, sparks, sounds, result states, camera shake, parry reflect, stage-11 hook). All NEW CE code. Tool:
`tools/robo1_overlay.py` (`install(dbi, base)`, `compile_side(base)`, Kitty-N (1G)'s API). Tests:
`tools/test_robo1_overlay.py` (41, pass; 6 run BAG1's own code and the compiled C side by side in unicorn).
Listings and helpers (research, read-only): `overlay/usa_robo_p1.lst` (BAG1 USA, 801DA778),
`overlay/bag2_robo_p1.lst` / `bag2_robo_p2.lst` (BAG2 Robo-Z Gold rows 103 / 104), `overlay/fdiff.py` (BAG1 routine ->
best BAG2 P2 match; pass row 104's DBI_), `overlay/bag1_child5_rows.png` (BAG1 P_ROBOA1 child 5, CLUT rows 0, 3,
4..9, 11, 10, 2, 1). Listings made with `notes/kittyn1_port/overlay/lst.py`. Nothing here has run in the emulator.

## 1. Files and layout (Confirmed)

| | BAG1 USA `PLAYER1E/P_ROBOA1.DFS` child 3 | BAG2 Robo-Z Gold rows 103 (P1) / 104 (P2) |
|---|---|---|
| body / bss | 8646 / 0x68D (body ends inside the VECTOR 801DC934: trailing zeros trimmed) | 23152 / 7138, both sides |
| base | 801DA778 (P2 copy P_ROBOB1: 801DDF94) | 801CC510 / 801D3B64 |
| start | word 0x15, data +0x4..+0x48 (quad, spark frames, jump table) | word 0x14 / 0x27, tables +0x14.. |
| code / command data | +0x48..+0x21BC / - | +0x4..+0x4C54 code, data to +0x4D0C; lists +0x4D0C.., tables +0x56F8.. |

- BAG1: P_ROBOB1 differs only by relocation; P_ROBOA3 (costume 2) and the F/G/I/S folders hold the same DBI_.
- BAG2: **one layout on both sides** (masked-identical), entries at the same offsets. Rows 175 / 176 = 103 / 104.
- BAG2 Robo-Z Gold does **not** descend from BAG1's code (fdiff best matches 0.11..0.47; another model, hands 16/19,
  copies 20..23). Shared only: feet +0x80C/+0x80D = 7, 5 and hand code 0x834 = camera shake 0x18 (801D0ED0).

BAG1 per-id tables (USA, [side*14 + 11]): node map 80057EC4 -> 801DA7C0; hand 800593B4 -> 801DA8B8; attack 80059424 ->
801DA9A4; frame 80055924 -> 801DACB8; init 80057F34 -> 801DAD24. Actor scale 800558FC[11] = 128; victim 80054E78[11] =
(200, 255) (JP the same); winner voice 0x1B01. **No exe-direct call** into his overlay in either game (BAG2
EXE_DIRECT_CALLS has no id 11; no BAG1 jal reaches his routines): no `template_branches`. BAG2 Robo-Z Gold's stage
(row 241) never references the character windows. Exe absolute reads into the windows: Capoeira's only.

## 2. Routine map (Confirmed: disassembly; C in robo1_attack.c unless noted)

| BAG1 USA | reached from | what | C |
|---|---|---|---|
| 801DA7C0 | table, node map | roots 1/2 0..18, root 3 (14 entries), +0x36F2/3 = 12, 8 | `robo1_node_map` (overlay.c) |
| 801DA8B8 | table, hand | codes 0..6 hands, 2100 shake | `robo1_hand` + `robo1_camera_shake` |
| 801DA9A4 | table, attack | value 0 starts; (re)start the volley; stop old sounds | `robo1_effect_attack`, `volley_start`, `stop_sounds` |
| 801DACB8 | table, frame | result state, then update/draw | `robo1_effect_frame` |
| 801DAD24 | table, init | node copies 15->19, 18->20, 15->21, 18->22; hand 0; state off | `robo1_init` (overlay.c) + `robo1_effect_reset` |
| 801DAE9C | jal | result states 0..3 | `result_update` |
| 801DB0D8 | jal | ring i: source, velocity, heading/pitch | `ring_spawn`, `volley_source` |
| 801DB2E4 | jal | phase switch, cylinder-sound fade | `update_draw` |
| 801DB564 | jal | phase 1 | `rings` |
| 801DB924 | jal | ring POLY_GT4 | `ring_draw` |
| 801DBBF0 / 801DBD88 / 801DBD04 / 801DC104 | jal | cylinder grow / points+walls / draw / wall POLY_FT4 | `cyl_update` / `cyl_points` / `cyl_draw` / `quad_draw` |
| 801DC358 (+ table 801DA7AC) | jal | phase 3 sparks | `sparks` (switch) |
| exe 80035A30 | jal | billboard (no BAG2 twin) | `billboard` |

## 3. What his code does (the attack)

Attack event: clip 63, frame 43, type 0x10 value 0 (`frames` = frames left in the request).
1. **Rings**: 8 additive rings (record 1 (0,0) 32x32, CLUT row 0, quad 128x128) leave his head node 12 at local
   (0, 200, 320), one every 4 frames, fly straight to the opponent's root in `frames` frames each, facing their path
   and growing (scale 0x960, +400/frame); at the target each fades in 4 frames. Sound 0x1B02.
2. **Cylinder** (after the 8th fades): open octagonal energy wall round the victim (both dancers of a pair), radius
   victim base scale y*4+200, record 1 wave band (0,32) 33x48, CLUT row 3, rising from the victim's spawn height by
   sin*15/16 up to 3840 in 32 frames, fading after 6. Sound 0x1B03 vol 0x6E, faded from angle 0x300.
3. **Sparks**: 64x64 additive lightning billboards (frames at (0x20/0x60/0xA0, 0x18), size 0xC0) at centre,
   +x+y, -x-y, -x+y, +x-y (0x80), 9 frames each, frames 0,1,2,(none),0, CLUT row cycling 4..12. Sound 0x1B0A.
Result: resolving frame state 0->1; next frame dodge -> effect off (stop 0x1B02), hit -> kept until the victim's
knock-down timer (BAG2 recover_bars +0x22) is 0, then all sounds stop.
**Victim (exe side)**: (200, 255): state 200 = the first hit-reaction state (BAG2 80028150: 200..204 -> clips 85..93;
BAG2 Capoeira uses 200 too); effect 255 = none (BAG2 Actor_StartEffect default case stores 0xFF in +0x1724, starts
nothing; BAG2 natives write 0 for none). Not looked at in BAG1 (s4 rule).
**Parry (NEW CE)**: `port_pair_arm` at the attack; `judge()` = `port_result` once per frame. On reflect the volley
restarts from the parrier's +0x80B node at his root, ring flight = arrive - 28 so the last ring lands at
`port_reflect_arrive()`; cylinder/sparks then on him; a reflected hit waits for his recover_bars.

## 4. BAG2 placement (offsets both sides, used / room)

| block | offset | bytes / room | reached from |
|---|---|---|---|
| effect (robo1_attack.c, helpers, state 0x690 B) | +0x4 | 9016 / 18068 | the routines |
| `robo1_node_map` | +0x4698 | 190 / 280 | CharOverlay_Init |
| `robo1_hand` | +0x47B0 | 200 / 664 | CharOverlay_Event |
| `robo1_attack` (`j`) | +0x4A48 | 8 / 40 | CharOverlay_HandlerC |
| `robo1_handler_a` (`jr ra`) | +0x4A70 | 8 / 32 | CharOverlay_HandlerA (BAG2's ran his own code) |
| `robo1_frame` (`j`) | +0x4A90 | 8 / 44 | CharOverlay_HandlerB |
| `robo1_init` | +0x4ABC | 116 / 592 | CharOverlay_Setup |

DEAD = +0x4..+0x4D0C (sha256 P1 da349804e79a6705, P2 81fb41e6a3b11fd1; audit 213 inside / 151 bss refs, all from
inside). Kept: word +0 and the command data (repack's lowest range = +0x4D0C, tested).

## 5. BAG1 -> BAG2 mapping and deviations

Mapping table: header of `robo1_attack.c`. New twins: Sfx_StopSlot 8002D2DC = BAG1 80035198 and Sfx_SetSlotVolume
8002D3C0 = 80035290 (Likely: same slot table, other internals); g_camera_shake 8005E4C8 = 800613AC (Confirmed);
g_stage_id 8005FB56. Lengths: ring scale, +200, rise height, spark offsets/size via `bag1_len` (base +0x1514 / 128).
Frames: rings in his frame (opponent carried in), cylinder/sparks in the victim's frame. Deviations: div by 0 -> 0;
no records -> nothing drawn; pair = second object present and active (BAG1 ids 10/5); spark u/v add record 1's u/v
(BAG1's is page-aligned, 0/0); **CLUT row 12 not drawn** (one past the TIM's 12 rows; BAG1 reads VRAM (976,12) /
(976,28)); slot numbers outside 0..13 read as free.

## 6. Stage-11 hooks (BAG1 tests `*(800979D4)->id == 11`, 8 sites; no CPU-flag (+5) test, no scale/rise code)

| BAG1 site | stage 11 | other stages |
|---|---|---|
| attack 801DAB04 | spark size 0x80 | 0xC0 |
| phase 2 801DB350 | cylinder on target 0 only | every pair member |
| phase 3 801DB414 | sparks on target 0 only | every pair member |
| sparks 5 cases 801DC570.. | y = victim spawn y (+0x43CC) + 0x40 / 0xC0 / -0x40 / 0xC0 / -0x40 | victim y +0 / +0x80 / -0x80 / +0x80 / -0x80 |

All go through `robo1_bag1_stage11()` (robo1_attack.c): `g_stage_id == 25` (his stage, PLAN.md), 1P and VS alike as
BAG1. Change only that function if the stage work wants another rule. Also: hand code 2100 (camera shake 24 frames)
comes from clip 84 (0x54) frame 44 = the giant's rise clip BAG1 80030244 plays for motion 0x69 (GIANT on any stage):
the overlay only shakes the camera; the rise is exe/stage work.

## 7. Not verified (runtime)

- Nothing has run. In a match (CPU 80, P1 and P2): ring launch point vs his head (offset (0,200,320) in node 12's
  frame), ring size, cylinder radius/height against the victim, spark sizes (BAG1 billboard formula), sounds.
- Record 1 placement (texture page alignment, CLUT rows 0..11) and whether BAG1's row 12 was blank.
- `g_stage_id` holding 25 on his stage during the match; the frame conversion on a BAG1-framed stage.
- Sfx_StopSlot / Sfx_SetSlotVolume semantics (volume scale BAG2 >>19 vs BAG1 >>12).
