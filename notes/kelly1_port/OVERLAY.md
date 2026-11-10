# Kelly (1G): BAG1 Kelly's overlay and its C port (2026-11-07)

C: `decomp/kelly1/overlay/kelly1_overlay.c`, `kelly1_attack.c/.h` (NEW CE code). Tool: `tools/kelly1_overlay.py`
(`install(dbi, base)`, Pinky's placement on BAG2 Kelly's overlay). Tests: `tools/test_kelly1_overlay.py` (18, pass).
Listings (read-only helpers, regenerate with `python notes/bdog_port/ovl_listing.py <bin> <base> ...`):
`overlay/usa_kery_p1.lst` (USA, base 801DA778), `overlay/jpn_kery_p1.lst` (JP, base 801D5888). The DBI_ bodies they were made from are disc data
(extract them with `notes/frida_port_research/overlays/bag1ovl.py find_dbi`); they are not kept.

## 1. Files, layout, USA vs JP (Confirmed)

| | USA `PLAYER1E/P_KERYA1.DFS` | JP `PLAYER1/P_KERYA1.DFS` |
|---|---|---|
| DBI_ child 3 body / bss | 10472 / 412 | 11788 / 448 |
| P1 / P2 base | 801DA778 / 801DDF94 | 801D5888 / 801D9340 |
| node map, hand, attack, frame, init | 801DB7F8, 801DB8EC, 801DBD28, 801DCDEC, 801DCEC8 | 801D6A74, 801D6B60, 801D7010, 801D8428, 801D84F8 |
| exe tables [4] | 80057EC4, 800593B4, 80059424, 80055924, 80057F34 | 80053BDC, 8005509C, 8005510C, 80051700, 80053C4C (+0x10) |

The JP overlay has the same 17 routines in the same order with the same constants (billboard args 0xB3, 0x180,
u/v 0x58/0x60, size 0x30, the rand moduli), but different instruction scheduling and register allocation
(JP was built by an older compiler pass: about 20% more instructions, mnemonic-sequence similarity 0.47..0.68).
That is code generation only, so the USA overlay is the decompilation source. Her clips (PLAYER2/P_KERYA2 child 1)
carry the same events in both regions, and the SFX/name banks have the same ids.

## 2. Routine map (Confirmed: disassembly)

| BAG1 (USA P1) | what | C |
|---|---|---|
| 801DB7F8 | node/track map (immediates) | `kelly1_node_map` |
| 801DB8EC | hand handler, jump table 801DA8FC (codes 0..0x6A) | `kelly1_hand` |
| 801DBD28 | attack events 0 / 2 | `kelly1_effect_attack` |
| 801DBF70 | draw-only while paused (table 801DD058[1]) | `effect_draw_paused` |
| 801DC040 | per-frame driver (table 801DD058[0]); state table 801DD050 = {801DC4F8, 801DC880} | `effect_update` |
| 801DC170 | spawn one sparkle (calls vector setter 801DC4E8) | `sparkle_spawn` |
| 801DC4F8 / 801DC64C | state 0: orbit her left hand / its velocity | `sparkle_orbit` / `orbit_velocity` |
| 801DC880 / 801DC9FC / 801DCC08 | state 1: fly / homing step / arrival | `sparkle_fly` / `sparkle_home` / `sparkle_arrive` |
| 801DC958 | launch distance (SquareRoot0) | `sparkle_aim` |
| 801DCCE8 | eye blink (hand codes 104..106) | `kelly1_blink` |
| 801DCDEC | per-frame hook | `kelly1_effect_frame` |
| 801DCEC8 | init: node copies 20->24, 23->25, 20->26, 23->27; hand 0; blink reset; 801DD1F7 = 1 | `kelly1_init` + `kelly1_effect_reset` |
| exe 80035A30 | billboard (no BAG2 twin; `notes/bdog_port/bag1_billboard.c`) | `star_draw` |

**801DAAA8..801DB7F4 (six routines: 801DAAA8, 801DABB8, 801DAC8C, 801DAD8C, 801DB3BC, 801DB5A0) is her pose with
the hair spring** (corrected 2026-11-10, s9): no table row and no jal inside the overlay reaches it, but BAG1's
executable calls 801DB5A0 directly for id 4 (80031100, P2 copy 801DEDBC at 80031128). The 2026-11-07 reading looked
for table rows and overlay calls only and judged the window unreached.

Her overlay plays no sound: there is no call to Sfx_Play 800350E4 / 80034F40. Her sounds come from clip events.

## 3. Node map, hands, face (Confirmed unless marked)

- Roots 1/2 (+0x36B4 -> BAG2 +0x7CC): 0,1,2,3,255,4,5,..,12,255x4,13..18; root 3 (+0x36D2 -> +0x7EA): 0,1,2,3,5,7,9,21,
  18,12,19,20,22,23 (= `bag1_maps.json` "KERY", both costumes). +0x36F2 = 13, +0x36F3 = 9 -> +0x80A/+0x80B.
- +0x80C/+0x80D (BAG2-only feet pair): 8 and 6. Her model (P_KERYA2 child 0, 42 nodes) has legs 2->7->8 and
  3->5->6; BAG2 Kelly's model has 2->6->7 and 3->4->5 and her map writes 7, 5, so the same order gives 8, 6 (Likely).
- Hand codes: 1..3 set node 19's child (left hand) to 20/24/26 **and** root-3 track 11 to the same node (BAG1
  +0x36DD), and keep it in 801DD0A6; 4..6 set node 22's child (right hand) to 23/25/27 and root-3 track 13
  (+0x36DF). 0 = both defaults plus both face places frame 0. Her clips send **2, 4, 5, 6** (clips 62, 77, 80, 82,
  83); keep type-1 values 0..6 when renumbering events.
- Face: codes 101..103 / 104..106 MoveImage a 20x56 (VRAM units) frame from her second model TIM (record 1 pixel
  origin, frames 56 lines apart) onto the first (record 0) at (+0x28, +0x58) / (+0, +0x1A). The blink sends
  104..106; nothing sends 101..103 (kept as BAG1 has them).

## 4. The attack (Confirmed: code; the look is read from it, not yet seen in either game)

Her attack clip is BAG1 clip 63 with two type-0x10 events: **value 0 at frame 10, value 2 at frame 66**.

- Event 0: six sparkles (0x34-byte records, 801DD0B0) spawn at (hand.x + -(256..767)) * 4, height (0..511) * 4,
  (hand.z + -(256..767)) * 4, each with a random orbit angle, axis, mirror and kind 0..3 (orbit spin (4-kind)*28,
  easing divisor kind+6). Only the first is shown at once; a delay counter adds the next one each time it reaches
  32 while its rate grows by 1 (joins after 32, 16, 11, 8, 7 frames).
- State 0: each shown sparkle eases (1/divisor per frame) towards a point on a circle around her left hand whose
  radius is 4096 / shrink, shrink growing by one per frame to 12 (radius 4096 -> 341); kept above the floor.
- Event 2 (with a2 = the request's remaining frames): every sparkle's launch point is where it is, its target the
  opponent's position (+0x36F4/F8/FC), speed kind*2+48, and one shared acceleration so that
  speed*t + accel*t^2/2 = distance at t = frames (computed per sparkle, the last one's kept, as BAG1 does).
- State 1: straight flight, speed += accel per frame; when it has covered the distance it snaps to the target and
  is gone (also when it drops below the floor).
- Draw: the 48x48 star at u/v (+0x58, +0x60) of the common page (BAG1 80058FF4 record 0 = kyotu00 page; CLUT =
  record 3 (kyotu12) + 0x180 = 6 rows down), additive (ABR 1), billboard size factor 0xB3, grey 0x80.
- The victim's reaction is the executable's: **80054E78[4] = (201, 2)**: state 201, effect 2 = pink hearts.

BAG2 side: the common records are `g_common_sprites` 80055FCC (Gas-O's stage particles read the same +0x16/+0xA4
there; `notes/gaso_port/STAGE.md` s3, Likely). BAG2 row 8 children 1/4 sit at the same VRAM places as BAG1's
G_COMM_E children 1/4 and CLUT row 6 is byte-identical; the star itself is BAG2's slightly retouched version of the
same four-point star at the same spot (925 of 2304 texels differ; BAG2's own art, not BAG1 2D artwork).

## 5. BAG2 mapping and deviations

Mapping table: header of `kelly1_attack.c`. Lengths convert by base/131 (`len()`, her BAG1 actor scale 800558FC[4]
= 131): spawn offsets and heights, orbit radius, launch speed, billboard size. Positions from nodes/dancers do not.

Deviations: the floor is her spawn height +0x1528 (BAG1 literal 0; as heat1_attack.c); divisions by zero give 0
(GCC's code traps, BAG1's did not); no opponent object -> fly back to herself; the billboard composes the camera
with her stage frame +0x14C4 (as Pinky's cards / Burger Dog's hot dog; BAG1 drew in world space). State is
zero-initialised data inside the effect block (reloads with the overlay), as Pinky's; BAG1 init clears only the
blink and turns the driver on, and so does this (a match restarted without reloading the overlay keeps whatever
sparkles were alive, as in BAG1).

## 6. Facts for the asset side (Confirmed: SCUS_942.63 bytes and her banks)

| | value |
|---|---|
| BAG1 id / file stem | 4 / KERY |
| actor scale 800558FC[4] | 131 (Heat 128) -> draw_param 85*131/128 = 86 |
| winner voice 80054E3C[4] | 0x1403 (her bank sound 3) |
| victim reaction 80054E78[4] | (201, 2) |
| name calls 80059B78[4] | 0x2040 / 0x2041 (P_KERYA1 child 7 holds 0x2040, 0x2041, 0x20F0) |
| SFX bank (P_KERYA1 child 6) | 0x1400..0x1408 (9 sounds), same in JP; renumber to 0x28xx (winner -> 0x2803) |
| clip events | type 2 sounds 0x1400..0x1408 except 0x1403, plus common 0x00..0x1F; type 1 hand codes 2, 4, 5, 6; type 0x10 0 and 2 (clip 63) |

## 7. Sizes (both sides identical)

| block | offset | bytes / room |
|---|---|---|
| kelly1_node_map | +0x3DBC | 282 / 552 |
| kelly1_hand | +0x3FE4 | 388 / 2700 |
| kelly1_frame | +0x4D24 | 8 / 244 |
| kelly1_init | +0x4E1C | 154 / 240 |
| kelly1_attack | +0x4A70 | 8 / 8 |
| kelly1_pose (exe 8002C128, id-4 pose branch) | +0x3AEC | 492 / 720 |
| effect (kelly1_attack.c + kelly1_hair.c + state) | +0x1E4 | 7960 / 14600 (ends at the pose entry) |

## 8. Not verified

Nothing here has run. Open: the look against a BAG1 run (sparkle size, the x4 spawn swoop, the arrival), whether
`g_common_sprites` record 0/3 hold the kyotu00 page and kyotu12 CLUT during a match on every stage (Gas-O's stage
uses them; a native stage was not checked), the feet pair 8/6, and the face places on her converted TIMs.

## 9. Her pose and hair spring (2026-11-10; C `kelly1_hair.c`, NEW CE code)

**Who calls it (Confirmed: bytes).** BAG1's per-dancer pose 80031040 sends id 4 to 800310D0: it stores the dancer in
8006937C and calls 801DB5A0 (P2 801DEDBC) with the generic pose's arguments (root node +0x14, frame +0x4388, scale
+0x43A8, world +0x3694, blend [+0x43EA], root position +0x36F4) **instead of** the generic pose 8001602C. BAG2's pose
selector 8002C0EC does the same for id 4 at 8002C128: dancer into 80060E1C, then BAG2 Kelly's overlay +0x3AEC
(801CFFFC / 801D7650) with the arguments of 80012AE0 (root [+0x28], frame +0x14A4, scale, world +0x7AC, blend
[+0x1546], root position +0x810). The composite 80012E7C follows on every path.

**What the routines are (Confirmed: listings read against the C).**

| BAG1 | what | C |
|---|---|---|
| 801DB5A0 | = generic pose 8001602C with her own node counter 801DD0A5 and recursion | `kelly1_pose` (BAG2 80012AE0's shape) |
| 801DB3BC | = 80016284: scale, offset, compose into the node; after the 14th..17th node visited calls 801DAD8C(dancer, 0..3) | `kelly1_pose_node` (BAG2 80012D34's shape) |
| 801DAD8C | one hair segment (below) | `hair_segment` |
| 801DAC8C | segment tip: translation + 4 * ((-6281 * y axis) >> 19), rounding towards zero (about 196 down the y axis) | `tip` |
| 801DAAA8 / 801DABB8 | orthonormalize keeping y / normalize with the overlay's 1/sqrt table (the same code as Shorty's 801DC2F8 / 801DC408) | `ortho_y` / `normalize` |
| exe 80019AC0 | where the line p0 -> p1 crosses the plane through q0, q1, q2 (1 = none) | `line_plane` |
| exe 80019E2C | both terms of the ratio shifted right by (17 - fewer leading sign bits) & 31 | `ratio_scale` |

`hair_segment(k)`: segment k is node 14 + k under node 13 + k (her hair chain 12 -> 13 -> .. -> 17; the test checks both
converted costumes and that visit n is node n). On her first posed frame the lagging tip (801DD060 + 16k) is just put
at the segment's tip. Otherwise: kept at or above the floor; held outside her body by a plane through a point 1/48
(segments 0, 1) or 1/32 (2, 3) of the anchor's z axis behind the anchor node (node 9, 1, 0, 0), spanned by the anchor's
x and y axes (when the tip is behind it, it moves to where the line along the anchor's z axis crosses the plane); the
segment's y axis is aimed from the tip to the node (+32 in y) plus the parent's y axis / (4k + 4), x and z are the
parent's, the matrix is made orthonormal around y, and the tip is taken again. While her depth scale is below its
base (flattened by an attack: BAG1 +0x43B0 < +0x43C0, BAG2 +0x14EC < +0x151C) the segment is pushed back by the
head node's z axis / 64.

**BAG2 side.** `kelly1_pose` stands at +0x3AEC (room 0x2D0 up to the node map), so the effect room now ends there
(both stay inside Pinky's audited dead range). Her registry record has `"template_branches": true`
(`tools/roster_template_branches.py`: BRANCH[slot] = 4), which sends her roster slot to 8002C128; template 4 has no
other id-specific executable branch (companions and the clip-request mirror are ids 5/6/10/14). New twins:
OuterProduct0 8004B408 = 80047B4C (byte-identical, 22 words); Pose_BlendMatrix 80015718 = 80012140 and LoadAverage12
8004A7CC = 800479DC (the same calls at the same places of 8001602C / 80012AE0).

Deviations: floor = her spawn height +0x1528 (BAG1 literal 0); no wind (BAG1 stage 2 only, as Shorty (1G)); lengths
stay BAG1's (her BAG1 actor scale 131 is within 3% of BAG2's size).

