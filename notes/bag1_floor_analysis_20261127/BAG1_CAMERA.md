# BAG1 USA in-match camera vs the CE port camera (2026-11-27)

User: "decompile the first games camera system as well to ensure that the second game ports follow those".
Static study of retail SCUS_942.63 (headless Ghidra on a disposable flat image, `BAG1FloorDump.java`; dump
`exe_camera.c`, range 80016B10..80019897) plus byte scans of every BAG1 file for callers. No emulator, no Studio.
"Confirmed" = read off the decompile/listing. "Likely" = inferred, not executed. CE side read from
`decomp/frida_stage/readable/camera.c`, `bag1_camera_pose.h`, `bag1_presentation.h`, `tools/frida_camera.py`,
`tools/bag1_event_camera.py`, `tools/bag1_camera_policy.py`, `docs/PORTING_BAG1.md` (camera bullets),
`notes/hybrid_camera_20261026`, `notes/solo_camera_20261026`, `notes/robo1_port/STAGE.md`,
`notes/capoeira1_port`.

## 0. Map (Confirmed)

| BAG1 | role | CE port (tools/frida_camera.py) |
|---|---|---|
| 80019774 | match start: home pose stored, stage intro path 0 over 300 ticks | not run; `Bag1Stage_IntroPose` (camera.c) reimplements it |
| 8001859C | director, once per frame (called just before Stage_Draw by the four mode loops) | relocated byte copy (`Bag1Camera_Direct`) |
| 80016EA8 | decode one path frame (eye, target, roll, **H**) | relocated copy (`Bag1Camera_Decode`) |
| 8001705C | path player: start / advance / interpolate / mirror / offset (mode 1) | relocated copy |
| 800173D4 | mode 2: score ("lead") framing and the (unused) dancer close-up | relocated copy, clamp immediates changed |
| 80017EE8 | mode 3: keyed spring camera (table 8005143C) | copied, never started (as BAG1) |
| 800182B0 | mode 4: linear blend to a fixed pose | relocated copy |
| 8001845C | snap to the stored home pose | relocated copy |
| 80016B80 | dancer centre for offsets | -> BAG2 Actor_GetWorldCenter 80013FC4 |
| 80016C1C | eye/target -> pitch, yaw (+ roll 0x800) | -> CE `FridaCamera_Angle`: copy pose + 128 clamp + BAG2 Camera_LookAt |
| 80016CD4 | view + world-screen matrix (x row x 1.6) | -> BAG2 Camera_BuildView 80017A50 |
| state 800612B0..80061447, statics 8005143C..80051B73 | | shadow copies in the stage's camera block |

Entry points of the camera modes (byte scan of every BAG1 file): mode 1 starts at 80018504 (4 director calls,
also BIN1/VIEW.DBI = Dance View), mode 2 at 80018524 (two director calls, both type 1), mode 4 at 8001857C (one),
home snap 8001845C. **Nothing ever calls 80018550 (mode 3) or starts mode 2 type 2**: both are dead code in retail.

## 1. BAG1's camera system

### 1a. Path format and decoder 80016EA8 (Confirmed)

```c
H(800774E0) = path->h & 0xFFF ?: 0x180;            /* projection distance per path; SetGeomScreen each frame (8003479C) */
kind = path->word0 >> 30;                            /* u16 frames at +0 */
kind 0: target = s16[3] at +4;   frame f: eye = s16[3]          roll = 0
kind 1:                          frame f: eye, target (s16[6])  roll = 0
kind 2: target = s16[3] at +4;   frame f: eye, roll (s16[4])
kind 3:                          frame f: eye, target, roll (s16[7])
-> eye 80061418/1C/20, target 80061398/9C/A0, roll 80061438
```
All 21 shared paths and the four stage intros studied use H = 384 (camera_paths.txt).

### 1b. Path player 8001705C (Confirmed)

```c
start(path, dur, off):  mode(80061408) = 1; pos = 0; off(80061360..6C) = off[0..3];
    speed = dur > 0 ? (frames << 12) / dur : -dur;   /* dur = ticks to stretch over, or -speed (0x800 = half a frame/tick) */
each frame: decode(pos >> 12); if (pos & 0xFFF && pos>>12 < frames-1) decode(+1) and lerp eye, target, roll (8004A7CC);
    pos += speed * g_FrameStep(800774E8);  if (pos >> 12 >= frames) mode = 0 (camera then holds the last pose);
    if (off.mode & 4) { eye.x = -eye.x; target.x = -target.x; }                /* P2 mirror */
    if ((off.mode & 3) == 1) eye += off, target += off;
    if ((off.mode & 3) == 2) eye += off, target += off, target.y += 80061370;  /* result shots */
    angles(target)                                                               /* 80016C1C */
```
Timing is per game frame scaled by the frame step (frame-rate independent); interpolation is linear between path
frames, roll included.

### 1c. Dancer offsets 80016B80 and the +0x36F8 / +0x43DC question (Confirmed)

- 80016B80(char, out): out = char+0x36F4/F8/FC (x, y, z) and out[3] = char+0x3700 (overwritten by the caller with
  the mode). For BAG1 character id 10 (Capoeira's alien pair) out = midpoint of the pair (80069394 + 8 * char[3]).
- Dancer init 800320C0 (called from 80030A30): +0x36F4.. = +0x43C8.. = the start position; +0x43D8/DC/E0 = the
  model's root offset (+0x2C..) x actor scale >> 12 (Hamm, id 3: y + scale more). Start positions (800309C0..):
  **x = -784 / +784** (0x310; Capoeira 0x210; sides 2/3 +-0x590), **y = 0** (id 5 +0x38, id 12 -0x40, id 13 -0x50),
  z = 0. So **0x36F8 = the dancer's standing height (0 on BAG1 stages)** and **0x43DC = the root (hip) height above
  it**; 0x43CC = a copy of the standing y.
- Used as: ordinary solo offset y = +0x36F8 (0), **but +0x43DC (hip height) when the camera was in lead framing
  (mode 2) when the solo started** (80018A34 / 80018B74). Result and Fever shots use +0x43DC too; the Fever
  close-up target height is +0x43CC + 0x43DC, or the head / hand node's y (node index +0x36F2 / +0x36F3, node stride
  0x100, +0x58). The tier-3 lead target is (+0x43C8, +0x43DC).
- Consequence for the floor question: a solo started from the duo shot (the usual case) is raised by the hip
  height; one started straight after another path (e.g. P1 solo then P2 solo) is not. Raw solo paths 13..20 go to
  -396..-2548, so BAG1 itself puts the eye under y = 0 in parts of several solos, where its floor and shadows are
  then hidden (BAG1_STAGE_DRAW.md).

### 1d. View matrix 80016C1C / 80016CD4 (Confirmed)

```c
pitch(80061410) = -ratan2(target.y - eye.y, sqrt(dx*dx + dz*dz));  yaw(80061412) = 0x400 - ratan2(dz, dx);
roll(80061414) = 0x800;                                   /* 180 deg: world +Y is up on screen */
RotMatrix(80061410, 800613E8); RotMatrixZ(roll 80061438, 800613E8);   /* path roll on top */
t = R * -eye; TransMatrix; 800613B8 = 800613E8 with row 0 (and t.x) x 0x199A/0x1000 (512-dot aspect 1.6)
```
No clamp of any kind: eye Y is only assigned in the camera code, never compared (no floor, wall or distance limit).

### 1e. Director 8001859C: what each part of a song gets (Confirmed unless marked)

Inputs: section/flags word 80068704 (bits 2..3 = 0 both / 1 P1 solo / 2 P2 solo, 0x100 result, 0x200 Fever),
last-seen copy 80061350, per-side records 80068758 +6 / +0x1A (0x08 attack, 0x80 knocked down, 0x200 winner),
scores 80068740 / 80068744, solo span 80068458..80068478 (beat times), song clock 80097A68, game type 80061560
(3, 4: no director), stage byte *(800979D4) (11 = Robo), common path list = *(80061548)+4 (G_COMM_E child 0).

| part | BAG1 behaviour |
|---|---|
| intro | 80019774: home pose stored = eye (0,752,4000), target (0,752,0); stage path 0 (stage+0x68 list) stretched over 300 ticks, offset 0 (Robo with a giant robot: mirrored, mode 4). When it ends the director blends 30 frames linearly (mode 4) to the static home 8005198C/8005199C = the same (0,752,4000)->(0,752,0) (Robo: its own pose, mirrored for P2), stores it, then starts lead framing. |
| both dancing (bits 2..3 = 0) | mode 2 type 1, 800173D4. d = P2 score - P1 score clamped to +-0x3000; tier 1 (\|d\| <= 4096): eye rotates up to ~72 deg round the duo and rises (x = -4*(sin(\|d\|/5)*1200>>12), y = ((4096-cos(\|d\|/5))>>4 + 188)*4, z = (cos(\|d\|/7)*1000>>12)*4), target (0,752,0); tier 2 (<= 8192): target slides toward the leader (x -(\|d\|-4096)/16), eye per tables 800521DA/800529DA/80052806; tier 3 (<= 12288): target blends to the leader's (+0x43C8, +0x43DC), eye lower and closer (the winner close-up). Mirrored when P2 leads. The pose eases 1/8 per frame (not frame-step scaled). Return from a solo: a cut to the last lead pose, then easing. |
| solo P1 / P2 | on the frame bits 2..3 change: path 13 + rand%8 from the common list, stretched over the section's own span (80068478 - 80068458), offset = the soloist (y per 1c), P2 mirrored (mode 5). Robo stage: stage paths (+0x68)+8 / +0x1C instead. A path that ends before the section holds its last pose. A solo only starts when the requested section type differs from the playing one. |
| attacks / hits | no own shot. While either side's record has 0x08 (attack) or 0x80 (knocked down), lead framing eases to the home shot (0,752,4000)->(0,752,0); attacks during a solo path change nothing. Camera shake 800613AC (sin wobble on eye and target, in lead framing only) is set only by Robo's dancer overlays (P_ROBOA1/B1/A3/B3 `sw 0x13AC`). |
| result (0x100) | on the first frame: winner from the 0x200 record bits (none -> snap to home 8001845C). Winner shot: common path 0..2 (rand%3), or 0/1 or 0/2 for certain id + win-clip pairs (ids 0, 1, 3, 7, 10 with clips 0x4D..0x4F), the offset moved by the win clip's root displacement (80015E24) and target y + (clip y - hip height); otherwise (the other record branch) paths 3..5 on the other dancer. All played at half speed (-0x800), mode 2 offset. |
| Fever (0x200) | dancer = 80061318 (the result winner). 1 Fever in 4 (rand&3 == 0) cuts to random close-ups in the last beats (index 0x71..0x80 when it changes, and 0x7D..0x80): eye at a random direction, distance 1000..5095 (Robo 500..1011), target height = ground+hip, head node or hand node. Otherwise every 32 entries of the beat table 800519AC (start 113, step 7 ticks, 128 entries, by the song clock) a new common path 6 + rand%7 (never the same twice running; Robo: stage list +0x30, rand%5 / %4), stretched over those 32 entries; after entry 0x80 path 10 at half speed. |
| stage events | none: the camera knows no stage events (Robo's stage-11 branches above are the only per-stage logic). |
| practice / other types (80061560 = 3, 4) | director skipped after the intro (the path player still runs): the camera holds the intro's end. |

Per-stage differences: only stage 11 (Robo: intro mirror, a path-scrubbed "lean" camera driven by the clamped
lead (+-0x1000) through stage path (+0x68)[1] when a giant is up, its own solo / Fever / result lists, close-up
distances 500..1011) and character id 10 (pair midpoint). K, H, home shot and lead framing are shared.

## 2. CE port camera vs BAG1

| BAG1 behaviour | CE port | where |
|---|---|---|
| path decode, player, interpolation, mirror, offsets, H | **same code** (relocated); H -> BAG2 g_GeomScreenH 8006EE84 | frida_camera.py |
| intro: path 0 over 300 ticks, 30-frame blend, home shot | **reimplemented in C, same result** except the end: BAG1 reaches the last frame at 300*(frames-1)/frames ticks and holds it, CE at 300 (pos = ticks*(frames-1)/300): ~2 ticks for 150 frames. CE then holds home until the first chart beat; BAG1 starts lead framing at once (same pose at 0-0). | camera.c `Bag1Stage_IntroPose`, `started` |
| matrix: BAG1 ratan2 angles + roll 0x800 + RotMatrixZ(path roll) | **differs in code**: pose copied to BAG2 globals, BAG2 Camera_LookAt, Camera_BuildView with roll 8005E560. Likely the same picture; roll sign/order unverified | camera.c `FridaCamera_Angle`, bag1_camera_pose.h |
| no eye clamp; floor + shadows hidden below y = 0 | **differs**: rendered eye Y raised to >= 128 (`BAG1_CAMERA_MIN_Y`), x/z/target unchanged | bag1_camera_pose.h |
| lead framing +-12288, tier 3 winner close-up | **differs**: lead capped at +-6144 (six guarded immediates per director) so tier 3 never runs; scores x3 into BAG1 units | bag1_camera_policy.py, camera.c EXTRA+0x20/24 |
| solo path stretched over the section's span | **differs**: a fixed BAG1_SOLO_TICKS from the port's BAG1 chart (EXTRA+0x70 = 0, +0x90 = ticks) every solo | camera.c, frida_camera.build(song_timing) |
| solo only on a section-type change | **extended**: a new same-side solo also restarts (BAG2 charts can repeat a side; BAG1 never does) | camera.c EXTRA+0xFC |
| solo offset = spawn position (+0x36F4), y = 0 or hip | **differs slightly**: BAG2 Actor_GetWorldCenter = current anchor +0x810 (moves with BAG2 movement); hip = +0x1538 (scaled 132/85) | frida_camera.py calls/fields |
| id 10 pair midpoint | **differs** for Capoeira (1G): BAG2 does the midpoint only for raw ids 10/14; the port centres on the main alien | notes/capoeira1_port OVERLAY.md |
| attacks: ease to home while 0x08 / 0x80 | **same director logic**, triggered by BAG2's attack owner byte 8005E525 (one bit for both sides, both 0x08 and 0x80); the window is BAG2's attack+hit time, not BAG1's attack / knock-down states | camera.c |
| shake 800613AC (Robo only) | BAG2 g_CameraShake applies to the native pose underneath; Robo (1G) re-applies its own | robo1_stage.c |
| result (0x100) | **BAG1 handler** (since 2026-11-02) triggered by BAG2's result byte 8005FBCA, winner from 8005FB89; BAG2's native result camera still runs underneath for its timing | camera.c `Bag1Camera_Event` |
| Fever (0x200) | **BAG1 handler**, triggered by BAG2 8005FC81 + 8005FBB0 == 1, dancer = BAG2 winner; beat table = BAG1's static 800519AC against BAG2's XA clock 8008A354; the close-up's head/hand targets all replaced by the body one (BAG2 node stride 0xB0, 80019368 patched) | camera.c, frida_camera.py |
| song end: lead framing until the result flag | **differs**: CE freezes on the ahead-beat boundary (8005FBDA > 8005FCA2) before results | camera.c |
| stage events: none | **same** (BAG2's stage-event camera cue is cleared on added stages) | PORTING_BAG1.md 2026-11-16 |
| practice / Dance View: hold after the intro | **same effect** (game types 3..5 stay on the fly-in/home shot) | camera.c |
| Robo stage-11 branches | **same code** via a fake stage object (byte 0 = 11, +0x68 = ROBO_PATHS) and giant/human trampolines | notes/robo1_port/STAGE.md |
| beat-time and lead easing per frame | same code; frame rate assumed equal (Likely) | |

Note: `docs/PORTING_BAG1.md` (hybrid bullet) still says "native BAG2 owns Fever and results"; camera.c has run
BAG1's own result/Fever handlers since 2026-11-02. The doc line is stale.

## 3. Deviations, prioritized, with the change that would follow BAG1

1. **Eye floor clamp (bag1_camera_pose.h, `BAG1_CAMERA_MIN_Y` 128).** BAG1: no clamp; below y = 0 the floor
   routine (and dancer shadows) skip themselves. Change: drop the three clamp lines in `Bag1Camera_CopyPose`; keep
   every ported floor keyed on the rendered eye (Hamm's CE_HammEyeAboveFloor style, or 8005E53C which the BAG1
   floors already read) and hide BAG2's dancer shadows while eye y <= 0 (BAG1 800314BC). Needs the user's call: the
   clamp was the fix for the 2026-10-26 "underground solo view" report, and BAG1 does show those views (with no
   floor). Gate: `test_*solo*` minimum-height checks would have to change.
2. **Lead cap +-6144 (bag1_camera_policy.py, six immediates per director).** BAG1: +-12288 with the tier-3
   leader close-up. Change: stop applying `score_limit_patches` (restore 0x2902D000/0x29023001/0x2408D000/
   0x24083000 forms). The cap was added for crops of "larger BAG2 dancers"; dancers have since been scaled to BAG1's
   132 at +-784 (`bag1_presentation.h`), so re-test before deciding.
3. **Solo length (camera.c, EXTRA+0x70/+0x90 = 0 / BAG1_SOLO_TICKS).** BAG1 stretches the solo path over the
   section's real span. Change: write the BAG2 section's start / end beat times (from BAG2's chart / beat clock)
   into EXTRA+0x70 / +0x90 when a solo starts, so a solo of another length or tempo still ends with its path.
4. **Attack window (camera.c, 8005E525 -> 0x08).** BAG1 holds the home shot exactly while the attacker's attack
   (0x08) or the victim's knock-down (0x80) lasts, per side. Change: set EXTRA+0x46/+0x5A from BAG2's per-actor
   attack and knocked-down states instead of the shared owner byte (identify those BAG2 actor fields first).
5. **Fever timing (frida_camera.py statics, 800519AC).** BAG1's beat table is BAG1's Fever track (113 + 7n
   ticks). Change: if BAG2's Fever music runs at another tempo, give each port a table built from BAG2's Fever
   beat times; and restore the head/hand close-up targets by mapping BAG1 node + 0x58 with BAG2's 0xB0 stride to
   the matching BAG2 node y (instead of the 80019368 `move v1, zero`).
6. **Capoeira (1G) centre.** BAG1 frames the pair's midpoint. Change: the optional 80013FC8 branch site in
   `notes/capoeira1_port/OVERLAY.md` (treat id 37 like 10/14 in Actor_GetWorldCenter).
7. **Offset source.** BAG1 uses the spawn position (+0x36F4); CE the current anchor (+0x810). Change, if it shows:
   map 80016B80 to the spawn fields (+0x1524.. = BAG1 0x43C8) rather than Actor_GetWorldCenter. Low priority
   (the anchor rarely leaves the spawn on BAG1 stages) and it would also change item 6.
8. **View matrix path.** Verify, not change: run BAG1 80016C1C+80016CD4 and BAG2 Camera_LookAt+Camera_BuildView
   on every frame of the 21 shared paths (kinds 2/3 carry roll) in the existing unicorn harness and compare
   800613B8 with 8005E4D0. Fix only if they differ (roll sign/order is the likely spot).
9. **Intro end (~2 ticks) and the song-end freeze.** Cosmetic; the freeze exists because BAG2's section clock runs
   four ticks ahead. Leave unless frame-exact BAG1 timing is wanted.

Cannot follow BAG1 (BAG2 needs something BAG1 never had):
- Two solos in a row for one side (BAG2 charts): BAG1 has no rule; the CE restart is required.
- BAG2's result flow waits on its native result camera (paths 22..27, quarter speed): it must keep running
  underneath even though BAG1's shot is shown.
- BAG2-only events: groove/lottery stage bonus, BAG2 attack variety (parry, dodge, jammer), 1G/VS variants. BAG1
  has no camera for these; the BAG1 rule "home shot while attacking" is the closest and is what CE uses for attacks.
- Game types BAG1 lacks (BAG2's 5, Dance View on BAG2 data): CE holds the home shot, as BAG1 does for its
  no-director types.

## Not established

- The BAG1 frame rate relative to BAG2's (lead framing eases per frame, not per frame step).
- Which record bits BAG1 sets for parry-like states (BAG1 has none known) and the exact durations of 0x08 / 0x80.
- Whether BAG1's 80068458..80068478 span is always 16 beats (CE assumes so via BAG1_SOLO_TICKS).
- Retail behaviour was not run; all of section 1 is from code.

## Applied 2026-11-27 (user: "Implement the bag1 camera system and rendering to all 1st Groove stages. Ensure that Frida and Hamm uses this shared behavior rather than their own manual implementation")

- Deviations 1 and 2 removed for every port through the shared code: `bag1_camera_pose.h` (no eye clamp),
  `tools/bag1_camera_policy.py` (BAG1's +-12288 score range; `capped_words()` records the old cap),
  `camera.c` includes `decomp/ports/bag1_fever_centre.h` itself (Frida and Hamm take the Fever centre too).
- Frida: camera.c re-imported through `tools/ce_c.py compile` + the offline C import (Bag1Camera_DirectCE placed with
  FridaCamera_Angle); her six cap words back to BAG1's.
- Hamm: `tools/bag1_shared_camera.py --offline`: camera.c at HAMM_CAMERA_C, its Fever wrapper at 801E10D0, his own
  pose helper (801DB804) cleared, director stub 801DF4BC -> camera.c FridaCamera_Angle (801DE924), cap words back,
  his floor clipper and CE_HammStageCull removed (BAG1 floor routine, retail origin test; the former far piece
  801E9560..95F0 zeroed: the dead code copy there jumps past the disc cut).
- Disc `BAG2_build/tests/combat-rebalance-an`: port gate 1011 OK (1 skipped), BAG1 compatibility for all 13 ports.
  Cold boots (`runtime/an_stage{13,14,20}*`, P1 20,000 ahead, FORCED): the eye goes below the floor on Frida's
  (-1643), Hamm's (-1565) and Kelly (1G)'s (-133) stages with the floor hidden whole, no tile rows missing
  (`runtime/shots/an_low_frames.png`); Kelly (1G)'s duo shot cuts to the leader close-up (eye y 340).
- Still open: items 3-9 above. Canonical Studio does not have these edits yet (offline edits.json, like the other
  rounds on this branch).

## Items 3-9 applied (2026-11-27, user: "Complete those open tasks")

Recipes: RECIPES.md. Disc `BAG2_build/tests/combat-rebalance-ao`: port gate 1011 OK (1 skipped), BAG1 compatibility
13 ports. Every port through the shared code (camera.c / frida_camera.py), Frida and Hamm through the C import,
`tools/bag1_shared_camera.py` and `tools/bag1_event_camera.py --offline` (their frozen baselines unchanged).

- 3 solo length: camera.c `Bag1Camera_SoloSpan`: (beats left + 1) x g_BarFrames / 4 on the solo's first frame.
- 4 attack window: `Bag1Camera_SideRecords`: per side 0x08 = attack_state, 0x80 = last_attacker != 0xFF with
  recover_bars > 0 (was BAG2's shared owner byte 8005E525). Tests: ported_stage_guards, heat1, strike1 per side.
- 5a Fever beat table: no change (the ports already play BAG1's Fever track with chart 12 = 113/895).
- 5b Fever close-ups: BAG1's three targets (hip, head node, chest node) on BAG2's node array (stride 0xB0, y +0x44);
  runtime node check `runtime/node_sign.json`: head y 750..850 and chest 630..770 above the hip 554..646.
- 6/7 offset source and Capoeira (1G): BAG1 80016B80 as a helper in the dead mode-3 range (spawn +0x1524; the live
  +0x810 during Fever; BRANCH 10/14 pairs -> BAG1's midpoint); its mode-3 dispatch nop'd. Seen in play 2026-11-27
  (FLOOR_CLIPPER.md: Capoeira (1G)'s offset = BAG1's pair midpoint at every duo-shot start; Fever close-up cuts at
  counters 117..128 on standing + hip and node targets).
- 8 view matrix: identical to BAG1 on all 3,375 frames x 2 (`tools/test_bag1_view_matrix.py`).
- 9 intro end at BAG1's frames x ticks / 300; no song-end freeze; from BAG2's result decision until BAG1's result /
  Fever handler the last BAG1 pose is kept (the native pose had shown there once the freeze was gone).
- 1b shadows: no change (BAG2 already skips dancer shadows at eye y <= 0 on every stage).
- Cold boots (`runtime/ao_stage{24,14,13}*`): solos below the floor with the floor hidden whole (eye to -2541), the
  duo framing held after the last beat until the result (Draw) shot, no crash.
