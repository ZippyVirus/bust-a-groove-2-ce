# Kitty-N (1G): BAG1 Kitty-N's overlay and its C port (2026-11-13)

C: `decomp/kittyn1/overlay/kittyn1_overlay.c` (entries), `kittyn1_attack.c/.h` (boomerang, glow, blink, face frames,
parry reflect), `kittyn1_hair.c` (pose with her ponytail spring). All NEW CE code. Tool: `tools/kittyn1_overlay.py`
(`install(dbi, base)`, `compile_side(base)`). Tests: `tools/test_kittyn1_overlay.py` (41, pass; 8 of them run BAG1's
own code and the compiled C side by side in unicorn). Listings and helpers (research, read-only):
`overlay/usa_kitty_p1.lst` (BAG1 USA, 801DA778), `overlay/bag2_kitty_p1.lst` / `bag2_kitty_p2.lst` (BAG2 Kitty-N rows
99 / 100, 801CC510 / 801D3B64), `overlay/lst.py` (Hiro's), `overlay/fdiff.py` (BAG1 routine -> best BAG2 P2 match).
Nothing here has run in the emulator.

## 1. Files and layout (Confirmed)

| | BAG1 USA `PLAYER1E/P_KITYA1.DFS` child 3 | BAG2 Kitty-N row 99 (P1) | BAG2 Kitty-N row 100 (P2) |
|---|---|---|---|
| body / bss | 8156 / 524 | 25556 / 972 | 16340 / 972 |
| base | 801DA778 (P2 copy P_KITYB1: 801DDF94) | 801CC510 | 801D3B64 |
| start | word 0x11, 1/sqrt table +0x4..+0x184, hand jump table +0x184..+0x330 | word 0x10, a P1-only state table +0x8..+0x28, 1/sqrt table +0x28 | word 0x23, 1/sqrt table +0x4 |
| code / command data | - | +0x4..+0x56F4 / +0x56F4..end | +0x4..+0x32F4 / +0x32F4..end |

- BAG1: P_KITYB1 differs from P_KITYA1 only by its base and the prop pointer it reads (80069388 for 80069380,
  801DC06C / 801DC078). Costume 2 (P_KITYA3 / P_KITYB3) holds byte-identical DBI_ children. The JP overlay is another
  compile (8664 B); the USA one is the source (PLAN.md).
- BAG2: **the two sides of Kitty-N's overlay do not share a layout** (first template so). P1 has three blocks P2 lacks:
  the table +0x8..+0x28, code +0x1EC..+0xA00 (2068 B) and +0x3B20..+0x56E8 (7112 B); everything else is one compile
  (masked diff), and every entry the executable uses is at P2 offset + 0x838 on P1. Rows 171 / 172 (costume 2) hold
  the same DBI_ children as 99 / 100.

BAG1 per-id tables (USA, [side * 14 + 7]): node map 80057EC4 -> 801DB554; hand 800593B4 -> 801DB65C; attack 80059424
-> 801DBA84; frame 80055924 -> 801DC4E4; init 80057F34 -> 801DC5C0. BAG1 actor scale 800558FC[7] = **121**; victim
80054E78[7] = **(201, 2)** (JP 800512EC the same); winner voice 80054E3C[7] = 0x1905. BAG2 Kitty-N's own
HitReactionClip row 800527D0[7] is (203, 0), so the port's (201, 2) override is needed (already in the registry).

## 2. Routine map (Confirmed: disassembly)

| BAG1 USA | reached from | what | C |
|---|---|---|---|
| 801DAAD8 / 801DABE8 / 801DACBC | jal | orthonormalise keeping y / normalise (table 801DA77C) / segment tip (t - 196 down y, y >= 0) | `ortho_y` / `normalize` / `tip` (kittyn1_hair.c) |
| 801DADCC | jal (visits 5..10) | one ponytail segment | `hair_segment` |
| 801DB0E8 | jal | node posing with the hook | `kittyn1_pose_node` |
| **801DB2FC** | **exe direct, id 7** (80031208; P2 801DEB18 from 80031230) | her pose = 8001602C with her counter 801DC8E7 | `kittyn1_pose` |
| 801DB554 | table, node map | below | `kittyn1_node_map` |
| 801DB65C | table, hand (jump table 801DA8FC, 107 entries) | hand codes 0..6, 101..106 | `kittyn1_hand` (arithmetic, no table) |
| 801DBA84 | table, attack | the throw (value ignored, a2 = frames left) | `kittyn1_effect_attack` |
| 801DBCB0 | static table 801DC74C[0] (not paused) | one frame of flight, then 801DBF90 + 801DC098 | `boomerang_update` |
| 801DBF90 | static table 801DC74C[1] (paused), and the update | the prop draw | `boomerang_draw` |
| 801DC098 | the update | the glow | `glow` |
| 801DC3C0 | jal | blink | `kittyn1_blink` |
| 801DC4E4 | table, frame | blink per frame step, then 801DC74C[g_paused] while active | `kittyn1_effect_frame` |
| 801DC5C0 | table, init | node copies 22 -> 26, 25 -> 27, 22 -> 28, 25 -> 29; hand 0; blink reset; boomerang off | `kittyn1_init` + `kittyn1_effect_reset` |

The only direct exe calls into her BAG1 overlay are the id-7 pose branch (BAG1 80031040 -> 800311DC: dancer into
80069384, then 801DB2FC instead of the generic pose 8001602C). BAG2 has the same branch for id 7 (8002C0EC ->
8002C20C: dancer into 80060E24, then BAG2 Kitty-N's +0x1224 / +0x9EC; tp.EXE_DIRECT_CALLS 8002C248 / 8002C280). Her
overlay plays **no sound** (no Sfx_Play call): every sound is a clip event; there are no SFX immediates to renumber.

## 3. What her code does

- **Node map**: roots 1/2 tracks 0..3 = nodes 0..3, tracks 11..25 = nodes 4..18 (4..10 unset = 255); root 3 = 0, 1, 2,
  3, 6, 7, 9, 11, 13, 15, 23, 20, 18, 21, 22, 24, 25 (= `bag1_maps.json` "KITY"); +0x80A = 19 (head), +0x80B = 15
  (chest). BAG2-only +0x80C/+0x80D = 14, 12: her feet (legs 2 -> 13 -> 14, 3 -> 11 -> 12), the values BAG2 Kitty-N's
  own map writes. Model (P_KITYA2 child 0, 47 nodes; P_KITYA4 the same tree): 4 -> 5 -> .. -> 10 her ponytail, arms
  17 -> 20 -> 21 -> 22 and 16 -> 23 -> 24 -> 25, other hands 26..29 (root chain), 30..46 a second set.
- **Hand codes** (her clips send 1..6, clips 49, 56, 58, 62, 77, 80, 83): 1/2/3 put hand 22/26/28 under arm node 21
  (root-3 track 14 the same), 4/5/6 hand 25/27/29 under arm node 24 (track 16) **and** make that node the boomerang's
  hand (801DC8E8); 0 = 22 and 25 plus both face places frame 0 (it does not reset the boomerang's hand); 101..103 /
  104..106 face place 0 / 1, frames 0..2: MoveImage 24 x 88 VRAM units from her **second model TIM** (record 1,
  frame 0 at (0, 0), 1 at (+0x18, 0), 2 at (0, +0x58)) onto her **first** (record 0) at (0, 0) / (0, +0x58), unless
  shown already. No costume test.
- **Blink**: 1/256 per frame step; frames 1, 2, 1 (6 counts each), 0 at both places.
- **Attack** (clip 63, type-0x10 event value 0 at frame 76): her prop, a one-node model (P_KITYA2 child 2, 1900 B) =
  a **boomerang**, leaves her hand node (0 = her hips until a code 4..6 has arrived; clip 63 itself sends none) and
  flies on a horizontal half circle around the midpoint between that node and the opponent's +0x80B node (BAG1
  +0x36F3), its height on a half sine from hers to the target's, arriving after `frames` frames (speed 0x800 /
  frames per frame; the frames left in the clip request). Then it comes back on the other half, **re-aimed at her
  hand node every frame** (it homes in as she moves), and is gone after 2 x `frames`. Drawn spinning (-256 a frame
  about its own axis), tilted 0xE80, turned along its path, scale 0x600; with it a **glow**: a 16-sided additive
  fan, centre (FF, A0, A0), rim black, radius 30000 / depth, x times 512/320, at the boomerang offset by (0x400,
  0x200, 0) along her hand node's axes (not drawn while paused: the paused path draws only the boomerang). BAG1
  never reads the attack's result.
- **Victim** (exe side): BAG1 state 201, effect 2 = pink hearts (80054E78[7]). Not looked at in BAG1 yet (s4 rule).
- **Ponytail spring** (801DADCC on visits 5..10): segment k = node 5 + k under 4 + k. A lagging tip per segment; on
  her first posed frame the tips are put at the segment tips and node 0's world matrix is kept. Each frame (not
  paused) `turn` = |heading of the segment's z axis - heading of the kept node-0 z axis| (ratan2 of x/z of the z
  column). Aim = (node - tip) / 2 + node 0's current z axis * turn / 2^17 (x, z), (32 - (tip.y - node.y)) / 2 (y);
  if y < 0 it is laid flat (x * 2, y = 0, z * 6); normalised; + parent's y axis / (3k + 4); x and z axes the
  parent's; made orthonormal about y; tip taken again (kept at y >= floor). No body plane, no depth push (unlike
  Kelly's).

**BAG2 Kitty-N kept all of this except the attack and the face** (Confirmed, fdiff.py + listings): her P2 801D4550 /
801D4334 / 801D4020 are BAG1's pose / node posing / segment at BAG2's node layout (counter 801D7BC2, dancer 80060E24,
visits 5..10, divisor 3k + 4, first-frame flag +3, pause 8005E7C4, floor literal 0 in her tip 801D3F10), her 1/sqrt
table (801D3B68) is BAG1's byte for byte, 801D3D2C / 801D3E3C are masked-identical to BAG1's ortho / normalise, her
node map 801D60D8 writes BAG1's map + feet 14, 12, her Setup 801D6CB0 makes BAG1's four node copies then hand 0,
blink reset and her claw reset (801D4844). Her attack (the claw, decomp/kitty) and the rest are BAG2's own.

## 4. BAG2 placement (tools/kittyn1_overlay.py; offsets P1 / P2, used / room)

| block | P1 | P2 | bytes / room (P2) | reached from |
|---|---|---|---|---|
| effect: attack, frame hook, reset, helpers, state (zero-initialised data) | +0x4 | +0x4 | 1844 / 2536 | the routines |
| `kittyn1_pose` + kittyn1_hair.c (+ its table and state) + boomerang update/draw/glow/reflect | +0x1224 | +0x9EC | 5020 / 7048 | exe id-7 pose branch (template_branches) |
| `kittyn1_node_map` | +0x2DAC | +0x2574 | 190 / 296 | CharOverlay_Init |
| `kittyn1_hand` + face, blink, set_hand | +0x2ED4 | +0x269C | 780 / 1804 | CharOverlay_Event |
| `kittyn1_attack` (`j`) | +0x35E0 | +0x2DA8 | 8 / 684 | CharOverlay_HandlerC |
| `kittyn1_handler_a` (`jr ra`) | +0x388C | +0x3054 | 8 / 8 | CharOverlay_HandlerA (BAG2 Kitty-N's is a `jr ra` too) |
| `kittyn1_frame` (`j`) | +0x3894 | +0x305C | 8 / 240 | CharOverlay_HandlerB |
| `kittyn1_init` | +0x3984 | +0x314C | 96 / 424 | CharOverlay_Setup |

DEAD = +0x4..+0x56F4 (P1) / +0x4..+0x32F4 (P2): all of BAG2 Kitty-N's code and the data only it reads; sha256 P1
3e809545d5f296e8, P2 59dbd1112581bd50; no j/jal, pointer word or lui pair from live bytes reaches it or the bss
(audit counts P1 315 inside / 128 bss, P2 136 / 128); the exe's only absolute reads into the windows are Capoeira's
+0x3EA7/+0x3EA8 (id 10). `compile_side` returns DEAD whole (blocks + zeros). Kept: word +0 and the command data
(CommandTableShort/Long rows of id 7 point at P1 +0x605C.., P2 +0x3C5C..; `bag1_commands.repack` works on both
layouts, tested). The DBI_ header is unchanged. P2's effect room is the tight one: the pose and hand blocks take
the overflow (`BLOCK_EXTRA`, per-function input sections).

## 5. BAG1 -> BAG2 mapping and deviations

Mapping tables: headers of `kittyn1_attack.c` and `kittyn1_hair.c`. New twins checked here: SetPolyG3 8004FAAC ->
8004AE0C, GetTPage 8004F96C -> 8004ACFC, SetDrawTPage 8004FBEC -> 8004AF6C (byte-identical); rcos 80049EEC ->
8004509C, rsin 80049E1C -> 80044FCC, SquareRoot0 8004A48C -> 800452DC, RotMatrix 8004BCEC -> 800465CC (masked-
identical); prop object 80069380/88 -> 80060E20/28 (both loaders store side 0 / 1 there: BAG1 80039924 / 80039930,
BAG2 80031324 / 80031330); pose dancer 80069384 -> 80060E24.

- **Frames (NEW CE, Likely).** BAG1 has one world; BAG2 keeps each dancer's nodes in that dancer's frame (+0x14C4;
  native Kitty-N draws her claw at the victim with the victim's frame, native Heat splits his effects likewise). All
  drawing is in her frame, so the opponent's node is carried into it (`own_point`: R_c^T (R_o p + t_o - t_c)); with
  equal frames this is the plain position.
- **Prop draw**: BAG2's prop set-up around PropMatrices / PropDraw (screen x her +0x14C4, light +0x155C, colour
  +0x157C, back colour +0x159C), as Hamm's / Burger Dog's burger and BAG2 Kitty-N's claw.
- **Lengths** (s4 rule, Pinky): prop scale 0x600 and glow size 30000 are BAG1 world sizes for her BAG1 scale 121 and
  go through `bag1_len` (x base +0x1514 / 121). The arc is built from node positions (no conversion). Hair: no
  conversion (BAG2 Kitty-N's own copy keeps the same constants at her BAG2 size).
- **Floor**: her spawn height +0x1528 for BAG1's literal 0 (the shared Kelly/Shorty rule; BAG2 Kitty-N keeps 0;
  equal while the spawn height is 0).
- **Kept as BAG1 has it**: the glow is projected with the GTE matrices the prop draw leaves (the prop node's screen
  matrix, BAG1 8002DB98 / BAG2 80029CD8), not a plain world -> screen matrix. Look at where it lands.
- Deviations: divisions by 0 give 0 (`frames` 0: speed 0); no prop object: no boomerang drawn (BAG2's PropDraw reads
  +0x88 without a null test; the flight still runs); no texture records: no face frames; the glow's OT slot otz + 4
  is capped at 0x1000 (BAG2's OT has 0x1001 entries; BAG1 indexed past otz 0xFFC unchecked).

**Parry reflect (NEW CE, `decomp/ports/port_reflect.h`)**: `port_pair_arm` at the throw (R.dst = side ^ 1 =
BAG1's opponent); `port_result` once per frame in the frame hook. On `PORT_REFLECT` the boomerang turns from where
it is (or the parrier's +0x80B node if it was already gone) onto a half circle at the new target's +0x80B node,
speed 0x800 / `port_reflect_arrive()` (native wait + flight, timer_0x24 / 5 * 4), one way: at the target it is gone
(a reflected hit is the exe's: HitReactionClip on her). A re-counter swaps again and sends it back. Hit / dodge:
nothing (BAG1). Scanned by `port_reflect_check` (one attack_state == 2 test, judge-tick reads; test_port_reflect
passes with kittyn1_overlay in its list).

## 6. Template branches: needed

BAG2's pose selector reaches her pose only for id 7. Without `template_branches`, a roster slot takes the generic pose
80012F84 and her ponytail just follows the clip tracks (no spring). With `"template_branches": true`,
BRANCH[slot] = 7: of the four sites (TEMPLATE_BRANCHES.md) only S1 has an id-7 case (8002C20C); S2 (companions
6/10/14 and 5), S3 (5) and S4 (5, 6) do nothing for 7. kittyn1_pose stands at the pose entry (+0x1224 / +0x9EC).

## 7. Tests (`python -m unittest test_kittyn1_overlay`, 41 OK)

Placement and rooms on both layouts; entries = exe tables at id 7 and the pose branch's two jal sites; BAG1's direct
calls; tail-call wrappers; HandlerA room; dead-range audit (+ rejects); costume-2 rows; command tables / repack; exe
reads; install (incl. refusing the other side's DBI_); hazards; allowlist / linked addresses / references; resident
functions are BAG1 twins; the BAG1 overlay's call set and globals; BAG1 tables and the static table 801DC74C; data
constants and immediates; GTE command words (SQR(0) / GPF0 sf = 0); hair constants; BAG2 Kitty-N keeps BAG1's spring;
model tree (visits 5..10 = nodes 5..10, both costume models), prop one node 1900 B; clip events (both regions and
costumes); per-id facts; prop pointers per side. **Differential runs (unicorn, BAG1 code vs the compiled C):** node map;
hand codes 0..6, 7, 50, 100..107, 1800 (arm children, root-3 tracks, boomerang hand, every MoveImage); blink through
the frame hook (Rand stubbed); the boomerang's whole record 801DC8F4..801DC954 and active flag frame by frame over
three flights (targets above/level/below, a moving hand for the homing return), draws stubbed; the ponytail segment
over six frames incl. first frame and a paused frame (GTE routines stubbed by one model on both sides); the reflect
(arrival at 80 frames for timer_0x24 = 100, at her node, pair swapped).

## 8. Not verified (runtime)

- Nothing has run. Look at, in a match with her on P1 (CPU 80) and on P2:
  - clip 63 frame 76: the boomerang leaves her hand node (or her hips if no code 4..6 came first), the half circle to
    the opponent's chest and the homing return; its size against her (bag1_len) and its spin/tilt; compare with BAG1.
  - the glow: whether it sits on the boomerang (projected through the prop's GTE matrices, as BAG1) and its size.
  - the victim's (201, 2) reaction (hearts) against BAG1's (not looked at in BAG1).
  - the ponytail spring (needs `template_branches`): hair swinging out on turns, never below the floor; BAG2 Kitty-N's
    own spring is the same routine, so native Kitty-N is the reference.
  - blink / face frames: 24 x 88 from record 1 to record 0; needs the asset side's TIM order (s9).
  - parry: CPU 100 both sides, a counter turns the boomerang at her and it vanishes at her chest at the next
    judgement (`notes/port_parry_reflect_20261112/reflect_rt.py`).
- If BAG2 cuts clip 63 before frame 76 the throw never happens (as BAG1 would); `frames` is BAG2's remaining frames.
- The frame conversion `own_point` (two dancers' +0x14C4) on a scrolling / BAG1-framed stage.

## 9. What the asset / registry side must provide (for the main session)

- **Clip events**: keep type-1 hand codes 1..6 as they are (her overlay handles 0..6, 101..106); keep the type-0x10
  attack event value 0 at BAG1 clip 63 frame 76 (the value is ignored; the timing is what matters). Renumber only the
  type-2 sounds 0x19xx -> 0x2Bxx (the overlay plays none).
- **Prop**: package child 2 = BAG1 P_KITYA2 child 2 (1900 B, one node) converted like the model; registry `"prop": 1`
  (one object, id 4's class) as already declared; the C reads g_prop[side][0] (80060E20 / 80060E28).
- **Textures**: texture record 0 must be BAG1 child 4 (first model TIM, 64x256, face destination) and record 1 BAG1
  child 5 (second model TIM, face frames source): BAG1 P_KITYA1's model TIMs in the places of BAG2 Kitty-N's two model
  TIMs (row 99 children 2, 3 after the 7296-byte map-icon sheet child 0; row 100 children 1, 2), the way the Hiro /
  Kelly asset tools place theirs. Costume 2: P_KITYA3's children 4/5 the same way.
- **Registry**: add `"template_branches": true` to the Kitty-N (BAG1) roster record. `attack.effect` and
  `attack.reflect.effect` strings: see the final report.
- `install(dbi, base)` takes BAG2 Kitty-N's **retail** DBI_ of that side (rows 99 / 171 for P1 801CC510, 100 / 172
  for P2 801D3B64); the sides are not interchangeable (different body sizes); Studio-edited Kitty-N bytes (the CE
  claw-hold policy) are refused by the sha guard.

## 10. Ghidra names (for the Studio session; nothing was edited)

BAG1 USA P_KITYA1 (if imported): 801DAAD8 KittyN1_OrthoY, 801DABE8 KittyN1_Normalize, 801DACBC KittyN1_HairTip,
801DADCC KittyN1_HairSegment, 801DB0E8 KittyN1_PoseNode, 801DB2FC KittyN1_Pose, 801DB554 KittyN1_NodeMap, 801DB65C
KittyN1_Hand, 801DBA84 KittyN1_Attack, 801DBCB0 KittyN1_BoomerangUpdate, 801DBF90 KittyN1_BoomerangDraw, 801DC098
KittyN1_Glow, 801DC3C0 KittyN1_Blink, 801DC4E4 KittyN1_Frame, 801DC5C0 KittyN1_Init. BAG2 Kitty-N P2 (P1 = + 0x838):
801D3D2C Kitty_HairOrthoY, 801D3E3C Kitty_HairNormalize, 801D3F10 Kitty_HairTip, 801D4020 Kitty_HairSegment,
801D4334 Kitty_PoseNode, 801D4550 Kitty_Pose, 801D60D8 Kitty_NodeMap, 801D6CB0 Kitty_Setup.
