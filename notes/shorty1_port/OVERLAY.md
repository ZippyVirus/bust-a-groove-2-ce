# Shorty (1G): BAG1 Shorty's overlay and its C port (2026-11-09)

C: `decomp/shorty1/overlay/shorty1_overlay.c`, `shorty1_attack.c/.h`, `shorty1_hair.c` (NEW CE code). Tool:
`tools/shorty1_overlay.py` (`install(dbi, base)`, Strike (BAG1)'s dead-range placement on BAG2 Shorty's overlay).
Tests: `tools/test_shorty1_overlay.py` (28, pass). Listings: `research/usa_syow_p1.lst` (BAG1 USA, base 801DA778),
`overlay/bag2_shorty_p1.lst` (BAG2 Shorty row 105, base 801CC510), `overlay/bag1_exe_80036AE8.lst` (BAG1's
projected sprite). Bodies: `overlay/bag1_syow_usa_p1.bin`, `overlay/bag2_shorty_105.bin` (disc data, read-only helpers).
Nothing here has run in the emulator.

## 1. Files and layout (Confirmed)

| | BAG1 USA `PLAYER1E/P_SYOWA1.DFS` child 3 | BAG2 Shorty rows 105 / 106 (177 / 178 identical) |
|---|---|---|
| body / bss | 11660 / 1226 | 21212 / 656 |
| P1 / P2 base | 801DA778 / 801DDF94 | 801CC510 / 801D3B64 |
| +0x0..+0x184 | a word (0xF) and libgte's 1/sqrt table | the same table (word 0xE) |

BAG1 actor scale 800558FC[5] = **122**; victim reaction 80054E78[5] = **(202, 1)** (state 202, chicks);
winner voice 80054E3C[5] = 0x1506.

## 2. BAG1 routine map (Confirmed: disassembly)

| BAG1 (USA P1) | reached from | what | C |
|---|---|---|---|
| 801DA8FC | exe table 80057EC4[5] | node map (= bag1_maps.json SYOW): +0x36F2 = 12, +0x36F3 = 8 | `shorty1_node_map` |
| 801DA9F0 | exe 800392B8, **id 12** side 0 | Columbo's node map (in her file because he is her second actor) | not ported |
| 801DAA9C | exe table 800593B4[5] | hand handler: 0, 101..103, 107..109, 1500, 0x10000, 0x10001 | `shorty1_hand` |
| 801DAED0 | hand code 1500 | Columbo jumps off her (needs his second actor) | `shorty1_columbo_release` |
| 801DB00C | exe table 80059424[5] | attack event: starts a candy wave | `shorty1_effect_attack` |
| 801DB16C / 801DB3E4 | static table 801DD4FC[pause] | wave draw-only (paused) / wave update | `wave_draw_paused` / `wave_update` |
| 801DB21C, 801DB22C | jal | vector setter, candy spawn | `candy_spawn` |
| 801DB614 / 801DBA10 | static table 801DD4EC[state] | candy falling / bouncing | `candy_fall` / `candy_bounce` |
| 801DBD88 | jal | next free candy | `candy_next` |
| 801DBE44 / 801DBF7C | static tables 801DD4E0 / 801DD4F4[fading] | opaque / additive fading draw | `candy_draw` / `candy_fade` |
| 801DC0F0 / 801DC1F4 | frame hook | blink A (codes 101..) / blink B (codes 107..) | `shorty1_blink` |
| 801DC2F8, 801DC408 | jal | orthonormalize keeping y (GTE OP) / normalize with the table | `ortho_y` / `normalize` |
| 801DC4DC, 801DC5E8 | jal | pigtail tip (two identical copies) | `tip` |
| **801DC6F4** | **exe 80031194, id 5 side 0** (P2 801DFF10) | pigtail spring, nodes 13/14 | `shorty1_hair_spring` |
| 801DCFA8 | exe table 80055924[5] | per-frame hook | `shorty1_effect_frame` |
| 801DD2C0 | exe table 80057F34[5] | init | `shorty1_init` + `shorty1_effect_reset` |
| exe 80036AE8 | jal | projected rotated sprite (no BAG2 twin) | `sprite` |

RESEARCH.md s4 listed 15 routines and missed two: the **exe calls 801DC6F4 and 801DA9F0 directly** (jal to a
fixed overlay address, gated by id 5 / id 12 and side 0). The same pattern exists for Kelly: BAG1 80031100 calls
801DB5A0 for id 4, inside the range `notes/kelly1_port/OVERLAY.md` s2 calls never entered (out of this task).

## 3. What her code does

- **Attack** (clip 63 sends attack event 1 at frame 1; the value is not read): a wave of candies over the opponent,
  starting 24 frames before the attack request ends. Candies appear at a random point of a circle (radius 256)
  around the opponent, 0x6C0 above his head node (+0x80A) and 0x200 towards -z, the first at once, then one every
  4 frames widening to 14; each falls (gravity 6), plays the landing sound 0x1507 on the floor, bounces off in a
  random direction at 0.6 of its speed, spinning, then fades (additive) and bounces at 0.7 each time, slower sideways,
  until faded or four bounces. Eight candies per wave (a gone one is reused until all eight are up at once); three
  waves can overlap. Sprite: 64 x 26 texels of her second model TIM (record 1 u, v + 0x38), CLUT row 2, 6 or 7 below
  record 1's, half extents 0x40 x 0x1A at size 0x100, rotated. The landing sound is restarted on the same voice
  (Sfx_PlayOnVoice) while it still plays and spaced by a widening interval.
- **Blinks**: two independent places, each 1/256 per frame (not paused): half / shut / half for 6 counts each.
  Place A (codes 101..103) copies 14 x 56 VRAM units from record 1 (+0 / +0xE / +0x1C) to record 0 (+0x32, +0x18);
  place B (107..109) 6 x 32 units from +0x2A / +0x30 / +0x36 to (+0x31, +0x80). Code 0 redraws both frame 0, place B
  at x +0x32 (BAG1 801DAEA4; one VRAM unit off the blink's +0x31, reproduced).
- **Columbo**: her model (41 nodes) has 21..26 = her body with Columbo on it (23/24 Columbo, 21/22/25/26 stand in for
  1/8/9/10; init copies their transforms and links). Init shows it (code 0x10000); hand code 1500 (clip 44, BAG2
  clip 46) — only when BAG1's game mode 80061560 != 4, the side record 80068758[side] +4 >= 7 and once per overlay
  load (the jump counter stops when he lands and only init clears it) — switches back to the plain body (0x10001), turns on her second actor (Columbo, BAG1 id 12, model = her
  model package child 2, **byte-identical to P_PET_A2 child 0**), puts it at node 22 and plays 0x1504 panned to her
  side; the frame hook makes him jump (up for 24 frames, then down to his floor) and drift outwards 10 a frame.
- **Pigtails** (exe-called every frame after posing): nodes 13/14 (children of head 12) follow a lagging tip 392
  units down their y axis (velocity += difference / 32, capped 32, above the floor); a fast head turn (> 149/4096
  per frame) grows a fling counter to 6 that swings them out along the head's z axis by counter^2 / 64; the
  matrices are re-orthonormalized around the new y axis. On BAG1 stage 2 a wind term blows them sideways.

## 4. BAG2 placement (tools/shorty1_overlay.py)

| block | offset | bytes / room | reached from |
|---|---|---|---|
| effect (shorty1_attack.c, helpers, hair data and state) | +0x184 | 7668 / 9376 | the routines |
| shorty1_node_map | +0x2624 | 282 / 520 | CharOverlay_Init |
| shorty1_columbo_map (`jr ra`) | +0x282C | 8 / 180 | exe 800308D8 (id 12, side 0) |
| shorty1_hand | +0x28E0 | 252 / 2232 | CharOverlay_Event |
| shorty1_attack (`j`) | +0x3198 | 8 / 2004 | CharOverlay_HandlerC |
| shorty1_hair_spring (+ hair code) | +0x396C | 2240 / 2716 | exe 8002C1EC (**id-5 pose branch**, side 0) |
| HandlerA (BAG2 Shorty's `jr ra`) | +0x4408 | kept | CharOverlay_HandlerA |
| shorty1_columbo_pose (`jr ra`) | +0x4410 | 8 / 32 | exe 8002C0D4 (id 12, side 2) |
| shorty1_frame (`j`) | +0x4430 | 8 / 340 | CharOverlay_HandlerB |
| shorty1_init | +0x4584 | 184 / 240 | CharOverlay_Setup |

DEAD = +0x184..+0x4408 and +0x4410..+0x4674 (BAG2 Shorty's code and the data only it reads), audited on the bytes
(sha256 P1 f8a3451d700f72b1, P2 b273310634428594: no reference into it from outside) and cleared; `compile_side`
returns both ranges whole, so the relink keeps all of it as built. Kept: +0..+0x184, HandlerA, the command lists
+0x4674..+0x52DC (bag1_commands.read_lists/repack work on them, tested). State is zero-initialised data in the
image; the DBI_ header (size, bss) is unchanged. The only exe data reads into the window are Capoeira's
+0x3EA7/+0x3EA8 (id 10 only), now inside the hair block.

## 5. BAG1 -> BAG2 mapping and deviations

Mapping tables: headers of `shorty1_attack.c` and `shorty1_hair.c`. New twins found here (all checked by the test):
TransposeMatrix 8004BA1C = 800462FC (byte-identical), dot product 80019D0C = 80035C48 (byte-identical),
8004A0A8 = 800478BC (identical apart from calls; orthonormalize from z), ratan2 8004C45C = 8004765C (88/93),
SFX pan 8008760E = **80080676** (both clip-event players store it the same way before Sfx_Play), char +1 (first
posed frame) = BAG2 **+3** (BAG1 80031060 / BAG2 8002BF94), actor pose frame +0x4388 = **+0x14A4** (Confirmed
2026-11-10: the frame each game's pose branch passes to the pose; the first reading, +0x14C4, was wrong and left
Columbo hanging: TEMPLATE_BRANCHES.md s6).

Lengths: the candies run in BAG1 units (unlen() in, len() out; BAG1 floor 0 = her spawn height +0x1528); hair
speed cap and fling converted with len() (Likely). Deviations: no Columbo unless her own second actor exists and has
id 12 (BAG1's mode and level conditions have no known BAG2 twin, not checked); Columbo's stage-11 divisor 8 not
reproduced; no hair wind (BAG1 stage 2 only); voice indexes past BAG2's 14 slots read as "not this sound";
divisions by 0 give 0; no opponent: candies fall over her.

## 6. Open (needs the executable / runtime)

- **Her hair only runs from the executable's id-5 pose branch** (8002C0F4 `beq id, 5` -> 8002C1AC: pose 80012AE0,
  then 801CFE7C / 801D74D0, then 80012E7C). Her slot is id 25/26 and takes the generic branch (8002C2C4), so until
  that branch also routes slots bound to template 5 (a roster/Studio change, not in this task) the pigtails do not
  swing (they stay in their animated pose). HandlerA is called before posing (8002C0A8) and HandlerB after the draw
  (8002C750), so neither can host it.
- **Columbo** never appears for her: BAG2 (like BAG1) creates the second actor only for id 5; g_actor[side][1] is
  zeroed at match setup (800330EC / 80033120) and no roster path sets it. She keeps Columbo on her body all match.
  The registry `prop` field would only load his model into the prop slot (80060E20/28), which her overlay never
  draws: **prop 0** unless second-actor support is added.
- Not seen: the candies' size and height against a BAG1 run, the face places on her converted TIMs, the CLUT rows,
  the landing-sound spacing, Sfx_PlayOnVoice's mapping (Likely, Pinky's), the second-actor frame offsets.

## 7. Corrections after the first runtime look (2026-11-10)

- **normalize (801DC408) used the wrong GTE shift.** BAG1's commands are SQR(0) (0x4AA00428) and GPF0 (0x4B90003D):
  neither product is shifted right by 12. The first C shifted both, so every axis `ortho_y` returned was 64 times too
  short and both pigtails were scaled to nothing: they were missing on screen, which the 2026-11-09 checks (entry hit,
  node 13 changed) could not show. Found on Kelly (1G)'s hair, which shares the code. Fixed in both files and pinned
  by `test_normalize_uses_unshifted_gte_commands`. Build 8: a pigtail hangs behind her as in BAG1
  (`runtime/shots/rosterdebug_03_debug_match.png` against `bag1_intro_12.png`).
- **Columbo's jump** moves his pose frame, not +0x14C4 (TEMPLATE_BRANCHES.md s6); the release is on.
- s6's two open points (the id-5 pose branch and Columbo's second actor) were closed by the template branches.
