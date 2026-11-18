# Gas-O overlay routines and attack effect in C (native id 22, Bi-O template)

Status 2026-10-29: **static only** (compiled, linked, audited, unit-tested). Not built into a
candidate, not seen in the running game.

Files:
- `decomp/gaso/overlay/gaso_overlay.c` - node map, hand handler, init, per-frame hook, attack
  wrapper, empty HandlerA.
- `decomp/gaso/overlay/gaso_attack.c` / `.h` - the BAG1 effects (jar, gas burst, victim smoke,
  cough, result state machine, 0x76E body puffs).
- `tools/gaso_overlay.py` - compile/link per side, dead-range audit, `install(dbi, base)`.
- `tools/test_gaso_overlay.py` - 24 tests (`python -m unittest test_gaso_overlay` from tools/;
  pytest is not installed in this Python, the class is pytest-compatible).
- Source listing: `notes/gaso_port/research/gas_overlay.asm` (BAG1 P_GAS_A1 DBI_, body 801DA778).

Labels: **Confirmed** = read in the code of both games / byte comparison; **Likely** = strong
evidence, not runtime-tested; **Unknown** = open.

## 1. Bi-O's overlay and the six entries (Confirmed, disassembly + retail tables)

- Rows 87 (P1) / 88 (P2); costume-2 rows 159/160 carry byte-identical DBI_ children (test).
- P1 body 23988 B, P2 13480 B, bss 1040 both. P2 = P1 without P1's prefix code +0x80..+0xBEC
  (calls into 8009xxxx; entered only through its own header table +0xC..+0x1C, which only it
  reads; nothing in the exe or any BUST2.BIN DBI_ references it: unreachable, left untouched)
  and with less data. Every P1 offset = P2 offset + 0xB88.
- Exe tables at id 9 (P1 / P2), roles:

| table | P1 | P2 (offset) | Bi-O role | Gas-O |
|---|---|---|---|---|
| Init 80054964 | 801CF1E8 | 801D5CB4 (+0x2150) | node/track map | `gaso_node_map` (BAG1 801DA7BC) |
| Event 800565DC | 801CF2F0 | 801D5DBC (+0x2258) | hand handler (0-6, 0x385-7, 0x76C-E, 0x776-0x782) | `gaso_hand` (801DA8B0) |
| HandlerC 80056674 | 801CF55C | 801D6028 (+0x24C4) | attack wrapper (swaps a1/a2 into his head throw +0x498) | `j gas_attack` (801DAAA4) |
| HandlerA 80052CE0 | 801CF584 | 801D6050 (+0x24EC) | head/hair update (+0x178) | `jr ra` (no BAG1 counterpart) |
| HandlerB 80052D78 | 801CF5A4 | 801D6070 (+0x250C) | per-frame effect (+0x934) | `j gas_frame` (801DAF54) |
| Setup 800549FC | 801CF5C4 | 801D6090 (+0x252C) | node copies, Event(0), resets | `gaso_init` (801DB078) |

  Bi-O's HandlerA is NOT empty (unlike Kelly's): it ran his head update and is now a plain return.
- id 22 inherits these six rows (native_tables.TEMPLATES {22: 9}); test checks each lands on the
  Gas-O routine. CommandTableShort/Long rows for id 9 point at Bi-O data (P2 >= +0x2720), untouched.
- Exe direct j/jal into the windows: the same 24 id-gated sites as Pinky's census (ids 2,3,4,5,6,
  7,12,14); none for 9 or 22. Exe absolute data reads into the windows: only 80028E68.. (Capoeira,
  +0x3EA7/8), outside both state ranges.

## 2. Dead-range proof (Confirmed, `audit_dead_range`, run by every install)

EFFECT = P2 +0x64..+0x2150 (P1 +0xBEC..+0x2CD8), sha256-guarded (P1 3f72557eebc5e70c,
P2 9c11ca2f5e890e1d). Every j/jal, pointer word and lui pair into EFFECT or into the bss window
comes from inside EFFECT (46), from a replaced routine's old body (6: the six entries), or from
Bi-O's 13 header switch-table words (P2 +0x4..+0x34, P1 +0x20..+0x50), which only EFFECT code
reads; bss references (96) only from EFFECT/replaced code. install() then clears EFFECT, the six
old bodies (P2 +0x2150..+0x2720) and the 13 table words to zero before writing Gas-O's blocks:
no Bi-O instruction remains in those ranges (test), and the relink cannot follow dead code.

## 3. Placement and budgets (both sides identical sizes)

| block | P2 off / P1 off | used / room |
|---|---|---|
| gaso_node_map | +0x2150 / +0x2CD8 | 192 / 264 |
| gaso_hand | +0x2258 / +0x2DE0 | 292 / 620 |
| gaso_attack (`j gas_attack; nop`) | +0x24C4 / +0x304C | 8 / 40 |
| gaso_handler_a (`jr ra; nop`) | +0x24EC / +0x3074 | 8 / 32 |
| gaso_frame (`j gas_frame; nop`) | +0x250C / +0x3094 | 8 / 32 |
| gaso_init | +0x252C / +0x30B4 | 140 / 500 |
| effect (gaso_attack.c + node-map tables) | +0x64 / +0xBEC | 6826 / 8428 |
| state (NOLOAD bss) | +0x34A8 / +0x5DB8 | 2176 B |

DBI_ header bss: 1040 -> 2176 (P2) / 2180 (P1). The DBI loader 8001F7E0 zeroes header.bss bytes
after the body (Confirmed); body+bss = 15656 / 26168 <= the 30292-byte window (native overlays
use up to 30290, so the whole window is reserved for character overlays). Body size and DBI_
length are unchanged.

## 4. Function and global map

Resident addresses are linker symbols at runtime (relinked) addresses: `relayout.linked()`, and
CharTexSlots' native_tables home; reused from pinky_overlay where identical.

| BAG1 | BAG2 | evidence |
|---|---|---|
| 8004ACCC ApplyMatrixLV, 8004BA5C RotMatrix, 8004AB6C CompMatrix, 8004AFFC/8004B08C Set{Rot,Trans}Matrix, 8004B56C RotTransPers4, 8004FB0C SetPolyFT4, 8004FA0C SetSemiTrans, 800500FC rand, 800350E4 Sfx_Play | as pinky_overlay.FUNCTIONS | Confirmed (pinky test) |
| 80049E1C rsin | 80044FCC | Confirmed: identical but internal j/jal |
| 80049EEC rcos | 8004509C | Confirmed: identical but table address; quarter-wave tables 8005BD60 / 80058CE0 identical |
| 80035F10 billboard (80035A30 = same + world matrix) | Sprite_Billboard 8002DDE4 | Likely: same 13 arguments, calls RotTransPers 800460AC (byte-identical to BAG1 8004B47C); BAG2 scales sprite size by projection distance 8006EE84 (BAG1 uses otz only). Native stage 233 draws this very smoke through 8002DB48 (matrix-setting twin) |
| 80016988 prop matrices | PropMatrices 80013430 | Hamm runtime; Bi-O uses it |
| 8002DC18 prop draw | PropDraw 80029D84 (= 80029D4C + depth test) | Confirmed bytes (80029D4C), Hamm runtime |
| (none) | SetColorMat 80045FAC, SetBackColor 8004603C, g_light 80060CB8 | BAG2 prop lighting as Hamm's burger |
| 80069390 actors | g_actor 80060E30 | Confirmed |
| 80069380 / 80069388 prop | g_prop 80060E20 [side][2] | Confirmed (both loaders) |
| prop node +0xEC (second jar) | +0x9C | Confirmed: BAG1 loader 800397E8/800398B4 builds two one-node jars for id 9; BAG2 FUN_80030A4C does the same for ids 7/15 |
| 800774E8 / 800674A4 / 800613B8 / 800774E4 / 80056D48 | g_frame_step / g_paused / g_screen_mat / g_ot / g_prim_next | Confirmed |
| 80057E54[side][id] | g_tex_slots[side][id] (CharTexSlots [2][32]) | Confirmed layout |
| 80058FF4 HUD/effect records | g_hud_tex 80055FCC (initialised data, not moved) | Confirmed: native stage overlays draw the same 16-frame smoke table with +0xA4 + 0x2C0 and +0x16 |
| 80068704 & 2 (attack resolved) | g_match_side[own].attack_state +0x2C != 1 | as Hamm (runtime) |
| 80068758+opp*0x14 +6&0x80 / +0xA | MatchSide[opp] hit_flag +0x2D / recover_bars +0x22 >= 2 | as Hamm (runtime) |
| 800693A8 actor record +0x34/+0x38 (root-travel radius) | none | not ported (BAG2 clamp has no per-actor radius) |

Character struct: +2/+3 -> +4/+5; +0x36F4/+0x36FC -> +0x810/+0x818; +0x43B8/BC/C0 base scale ->
+0x1514/18/1C; **+0x43CC = spawn Y -> +0x1528** (Confirmed: BAG1 actor setup 80032178..90 and BAG2
8002B4F0..1C store position, spawn and anchor from the same words); +0x36F2 -> +0x80A; nodes
inline +0x14/0x100 -> *(+0x28)/0xB0, child +0xE8 -> +0x98, sibling +0xE4 -> +0x94; root-3 track
list +0x36D2 -> +0x7EA (Bi-O's own handler writes +0x7F5/+0x7F7 the same way: Confirmed).

BAG1 lengths: actor scale 800558FC[9] = 116 (Confirmed). Every BAG1 constant length is converted by
base/116 (`own_len`, Pinky's pattern); terms BAG1 builds from a dancer's base scale or node
matrices carry the BAG2 size already.

## 5. What the attack is (Confirmed from the code)

Attack clip event type 0x10 value 1 (frames = request length): the jar starts 16 frames before the
request ends.
1. A glass jar (his prop) falls from spawnY+0x1000 onto the opponent (gravity 32, follows the
   victim's x/z until it lands); for a pair (BAG1: Kapoeira, or Shorty with her companion) a
   second jar falls on the second object. Jar scale: x/z = victim base*12 + 230, y = per-victim
   height table *4.
2. On landing: a gas burst - 8 additive quads between a floor ring (radius base*4+200) and a top
   ring that expands (+100 + base per frame) and rises (vy = 2*base, slowing by base/8); fades
   from frame 6 over ~8 frames; texture u+0xAE..0xCD, v 0..0x3F growing, CLUT row 15 of his first
   model TIM; OT 500 slots nearer.
3. 33 frames after landing: smoke puffs from the victim's head (node +0x80A, offset along its Y
   axis) - four at a time, one every 9 updates, rising 17 updates, respawned in sets; 32x32 at
   u+0xC2/v+0xA0, CLUT row 14, additive; cough sound 0x180A (-> 0x240A) restarted every <=33
   frames or at random.
4. Result: once the attack is resolved, sound 0x1806 (-> 0x2406); dodged -> effect off at once;
   hit -> stays until the victim recovers.
Hand code 0x76E (dance clips): four jets of 8 puffs from node 8 (two downward, two backward, random
spread +-11 deg), HUD smoke sheet frames 0..15, released one per frame, fading over 64 frames.
Codes 0x76C/0x76D swap head (node 11 sibling 12 -> 25) and hands (15 -> 22, 18 -> 26).

Deviations (all documented in gaso_attack.c): pair = second opponent object exists and active
(byte 0 == 1) instead of BAG1 ids 10/5; jar heights by BAG2 id (BAG1 value of the same
character, else 0x186); BAG1's wider jar for BAG1 stage 11 / BAG1 id 13 dropped; gas OT index
clamped at 0; no opponent -> nothing targeted; smoke-sheet u/v add the HUD record's u/v (as the
BAG2 native users do); +0x80C/+0x80D = feet 7/5 (BAG2-only, as Frida/Hamm/Pinky; Likely).

## 6. Prop loader (Confirmed retail; change needed on the exe side)

Retail FUN_80030A4C: copy count s1 = 1 for ids 3,4,5,8,9,10,11,12,14,16 (80031104..80031160),
2 for ids 7/15 (80031164..80031174), else 0 -> g_prop[side] = 0. **id 22 is in neither list, so
no jar would be loaded.** Required: id 22 -> s1 = 2 (two one-node copies, copy 2 linked at
copy1 +0x9C, as BAG1 does for Gas-O). The CE build already hooks 80031104 ("id 0 with costume
>= 4"); extend that hook (or the 7/15 branch) with `id == 22 -> s1 = 2`. With one copy only
target 0's jar is drawn (code returns on a null +0x9C); with none no jar at all.

## 7. Victim hit reaction

**2026-10-30 (user report: the victim's animation in the jar is not BAG1's). Seen in BAG1, then
ported.** Evidence and scripts: `notes/gaso_port/runtime/bag1_jar/`.
- BAG1, cold boot, 2PLAYER GAME, Gas-O (P1, Triangle on the downbeat = attack, command list
  80056CA0[mode][7] -> action 110) vs Heat (P2 idle): breakpoint at 80022578 (attacker 9 ->
  state 0x7B), then per-frame log `heat1/log.json` + `heat1/f*.png`. The victim plays **clip 70**
  (state table 8005589C + 0x7B - 100 = 800558B3), 2 frames, both keys equal: a static **choking
  pose** - right arm thrown up over the head, left hand at the mouth, knees bent in (f032, f128,
  f260) - not a still stance. It blends in from the dance (blend 0x400 +0x100 per frame: weight
  0x500 on the first frame, full after ~12 frames), the request stretches the clip to 7 beats
  ahead (204 vsyncs here), the state is re-requested once a bar later (i=104 in log.json; the
  jar was briefly gone at i=96: Likely the attack clip's second 0x10 event re-running the
  effect), it is held while the knock-down timer (+0xA, counted in bars) is above 0, and on the
  bar it reaches
  0 the victim gets clip 0 (blend 0x200 +0x40) on the same frame the jar goes (i=307).
- Data: clip 70 has the same 19 joint angles in 12 of BAG1's 14 clip sets (Strike's second key
  and Kitty-N's keys differ in track 5 only); only the root differs (`clip70_all.py`). No BAG2
  clip is close: Heat's nearest of 101 is 226 angle units (~20 deg) off on average, his stance
  71 391 units, clip 78 (BAG2 state 0x7B, an idle wait) 592 (`pose_match.py`).
- BAG2 port: `HitReactionClip[22] = (0x6C, 0)`. State 0x6C plays clip slot 70 (80052C00), a
  pre-song stance never requested mid-song, default blend 0x400/+0x100 (BAG1 0x7B's). His overlay
  lends the slot BAG1 Heat's clip 70 (348 bytes, `bag1_pose`) from his attack event (value 1, a
  bar or more before the hit request) until the effect ends: victim +0x824[70] -> a copy in his
  bss with the victim's stance (clip 71) root x/z and root y * `pose_hip` (BAG1 y70/y60 of the
  same character, else the median 3808/4096), +0x828[70] = 2, +0x82C[70] = its event list
  (80012490's rule). The exe then requests (3 bars), holds and releases it as any hit. The slot
  goes back on a dodge, a new attack, or the frame the victim plays any other clip after the pose
  (`pose_watch`, which also covers a song ending mid-trap); init forgets the loan (tables rebuilt).
  BAG2's clip decoder caches by clip pointer (8002B7C4..8002B994), so a swapped pointer is simply
  decoded afresh; blends start from the pose snapshot +0x3EC.
- Jar timing: BAG2's victim gets up a bar after recover_bars reaches 0 (the old port's jar left a
  bar before the victim did). The jar now stays while the victim plays the pose and goes on the
  frame it leaves it, as in BAG1; without a lent pose it keeps the recover_bars rule.
- Prototype on the ff36e10 candidate by RAM writes (`bag2_lend_proto.py`, `proto1/`): Comet in the
  jar takes BAG1's choking pose (proto1_130.png), blend 0x500 -> 0x1000 over 22 frames, hips 906
  -> 862, slot 70 played for exactly 3 bars (i=73..381), then dancing resumed.
- The compiled C itself, injected into the ff36e10 candidate (private copy) at the DBI loader's
  return before any of his code ran (`bag2_inject_test.py`, `inj1/`; HitReactionClip byte set to
  0x6C by RAM): Gas-O P1 (DEBUG CPU 80) vs Comet, his first jar landed. Slot 70 lent on his attack
  event (i=1: +0x824[70] -> G.pose, frames 2; pose root -18/1675/1), hit at i=71 (clip 70, blend
  0x500 -> 0x1000 by i=93, hips 841 -> 862), held 3 bars; at i=379 Comet requested clip 6 (her
  dance, blend 0x240) and one frame later (i=381) the jar went (G.active 0), slot 70 was back to
  her own clip (801939AC, 33 frames), seen 2. Screens inj1_130/200 (choking in the jar), 379, 400
  (dancing, no jar). Injecting into an overlay already running crashed (bus error at 8001F0C8 via
  PropMatrices): DuckStation kept its translation of the old `j gas_frame` wrapper, which landed
  mid-jar_draw; MCP memory writes do not invalidate translated code. Not a property of the C.
- Limits: one copy of the pose (a pair's second object uses the first one's root; two copies
  would reach P2 +0x3EA7, the bytes the exe reads for Capoeira); Strike/Kitty-N get the shared
  track 5; Frida/Hamm as Heat costumes take Heat's hip ratio; when Gas-O himself is hit by a
  countered jar he plays his own slot 70 (BAG1's stance clip 60 by the ROLE map), not the pose.
- Gate: bag1_ports.json `attack` (`victim` [108, 0], `bag1_victim_clip` 70, `victim_clip` 70,
  checked in both executables by check_port_compatibility.check_attacks), test_gaso_port
  `test_victim_chokes_in_bag1_pose`, test_gaso_overlay `test_victim_pose_is_bag1_clip_70` (pose
  bytes = BAG1 Heat clip 70, pose_hip = BAG1 ratios).

**2026-10-29 (superseded 2026-10-30; user report: the victim dropped to the floor instead of being
trapped):** BAG1 gives
attacker 9 its own victim state 0x7B (exe 80022564; clip 70, a 2-frame static standing pose shared
by all BAG1 dancers; effect call skipped), held while the knock-down timer +0xA is above 0; the
overlay keeps the jar on the same test (801DB3C8 `bgtz`). BAG2 now: `HitReactionClip[22] = (0x6A,
0)`: state 0x6A plays clip 71, the native still stance (80052BFE), no follow-on, held through
recover_bars; `victim_hold` (gaso_attack.c) holds its frame (clip controller 80060CC8+side*0x98,
+0x14 speed = 0) from 8 frames after the hit while that clip plays, and both the jar and the hold
end when recover_bars reaches 0 (was `>= 2`, Hamm's rule). Gated by bag1_ports.json `attack` and
test_gaso_port. Research scripts: the session scratchpad (victim/), not kept.

Earlier recommendation (superseded for byte [0]):

HitReactionClip[22] inherits Bi-O's (202, 1): reaction 1 = BAG2 dizzy chicks/stars, a Bi-O/BAG2
remnant on top of Gas-O's own victim effect (jar + gas + head smoke + cough, all overlay-side).
Recommend `OVERRIDES['HitReactionClip'][(22, 1)] = 0` (no exe-side effect; natives 2,6,7,10,13,
14,15 use 0, 80019AE0 does nothing for it). Keep byte [0] (victim clip 202) unless a runtime check
shows a better BAG1-like reaction.

## 8. Needs from the asset/exe side

- Prop loader change (section 6); package child 2 = his jar (P_GAS_A2 child 2, bag1conv).
- First model TIM (texture record 0) keeps all 16 CLUT rows (gas row 15, smoke row 14; Bi-O's has
  13) and the texels u 0xAE..0xCD v 0..0x3F and u 0xC2..0xE1 v 0xA0..0xBF, in both costumes;
  check the 16-row CLUT does not collide in VRAM for id 22 on either side.
- Clips keep hand codes 0-6 and 0x76C-0x76E (done in gaso_assets.HAND_CODES) and the attack
  event type 0x10 value 1.
- SFX 0x2406 / 0x240A present in his bank (gaso_assets.SFX).
- HitReactionClip override (section 7).

## 9. Must still be runtime-tested (cold boot; P1 CPU 80; both sides; both costumes)

- Jar size/height vs native victims (own_len and the BAG2 sprite/prop scaling are Likely), lands
  on the victim, both jars vs Capoeira, Shorty+companion, Chichi & Sally, Pander (pair rule);
  the second jar needs the 2-copy loader.
- Gas burst texture/CLUT row 15 and smoke CLUT row 14 from his TIM; HUD smoke frames for 0x76E.
- Draw order (gas OT bias), frame composition (victim +0x14C4) on a scrolling stage and BAG1
  stages; pause during the effect (draw only); replay (init resets); two attacks in a row.
- Result timing: dodge clears at once; hit keeps the jar while the victim plays the lent pose
  (section 7); sounds 0x2406/0x240A; cough loop stops with the effect.
- Hand codes 0x76C/0x76D (head/hand swaps animate: root-3 tracks 11/13), 0x76E jets.
- Feet +0x80C/+0x80D = 7/5 (exe 80028370 compares their heights).
- Movement/anchor log through the attack (AGENTS.md), and no Bi-O behaviour (head throw, head
  update, Bi-O sounds) anywhere.

## 10. 2026-11-17 changes (NEW CE; record notes/gaso_jar_timing_20261117/HANDOFF.md)

- **The jar waits until the attack is judged a hit** (`jar_fall`): BAG1 dropped it 16 frames before
  the attack request ended, so it landed, blew its gas and started the cough before the target's
  response bar was judged; a reflected jar (`gas_reflect`, native arrival time = 4/5 of a bar) did the
  same over Gas-O. Now the jar falls from 0x1000 to `JAR_HOVER` = 0xA00 above the target's floor and
  holds there (vy 0) while `G.hit != 2`; on a hit it falls the rest (~13 frames). A dodge ends the
  effect before it lands (hit_update state 3), a re-counter re-aims it (`gas_reflect`). Same for his
  own attack and for a reflect.
- **Jar size for the BAG2 natives** (`jar_height`): sized from each native's retail model and
  CharDrawParam (actor scale), relative to Heat's 0x19A, never below the BAG1 value; the top 4 bits
  widen the jar by n/16 for wide models (`jar_draw`). Bi-O: 0x204, +5/16 (was 0x186, +0). Table and
  script: `notes/gaso_jar_timing_20261117/jar_sizes.py` / `.txt`.
