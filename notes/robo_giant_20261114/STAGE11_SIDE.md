# g_Stage11Side (801EA08C): every reader on BAG2 Robo-Z Gold's stage (kind 11)

Static read only (2026-11-14), no Ghidra, no emulator. Retail USA bytes. **C** = Confirmed (read in the listing),
**L** = Likely (inferred). Sources:
- stage overlay: `notes/robo1_port/research/bag2_stage241.lst` (archive row 241, body 801DB1B8);
- executable: capstone listing of `extracted/USA/SLUS_011.59` with lui+offset resolution (same method as
  `b2stage.py`; regenerate with a 20-line script, not committed);
- Game Flow overlay (BUST2.BIN row 4): `decomp/game_flow/raw/linked/*.c` + readable C;
- a byte scan of BUST2.BIN for `lb/lbu/sb rX, -0x5F74(rY)` with `lui rY, 0x801F` within 24 words.

The listing's `; ->` annotation misses reads through a register copied by `move` (801DB57C, 801DC668 below are
not in the brief's list). A raw scan for immediate 0xA08C finds 22 overlay sites; all are covered here.
Executable addresses are retail; the CE relink did not move code (robo1_studio.py relies on that) **L**, but
re-check the bytes in the Studio "Main Executable" before patching.

## Value semantics

`g_Stage11Side` = the side whose dancer stays full size ("giant"); the other side (`side ^ 1`) is the 1/14
"rider" in the helicopter. Readers use `lb` (signed) or `lbu` + `xori 1` + sign-extend. Retail writes only 0 or 1.

Helper names used below (all **C** from the listings unless marked):
`actor[s]` = `*(80060E30 + s*8)`, companion = `*(80060E34 + s*8)`; `Heli` = struct at 801E681C
(+0 x, +2 y, +4 z (s16), +8..+F rotation, +0xA yaw, +0x10..0x18 scale words, +0x24 state, +0x26 approach done,
+0x2E, +0x30/+0x32/+0x34 event timers); `g_SectionTurn` 8005FB4A (1 P1, 2 P2, 3 both), `g_MatchWinner` 8005FB89
(1 P1, 2 P2, 3 draw), `g_FeverStarted` 8005FC81, `g_ResultPosesStarted` 8005FBCA, `g_GameType` 8005E6A4.
Stage-overlay globals around it: 801EA088 rider yaw base (s32), 801EA05C heli sequence started, 801EA05B,
801EA05D fever sequence started, 801EA084, 801EA090[] s8 path index per solo section, 801EA093 fever path index,
801EA06C path output (x,y,z), 801E65D4 path duration, 801E65D8 path index, 801E65DA hover phase, 801E65DC rotor
angle, 801EA060 light-preset request.

## Stage overlay (row 241)

### INIT 801DB290..801DB7CB (entry wrapper 801E612C)

Writes: 801DB2B0 `sb 1` (default), 801DB320/801DB35C `sb zero`, 801DB368 `sb v1 (g_ActiveSide)` **C**.

```c
side = 1;
if (g_GameType == 2) {                         /* VS */
    if (actor[0]->id == 11 && actor[1]->id != 11) side = 0;
} else if (g_GameType == 1) {                  /* 1P (retail) */
    if (g_ActiveSide != 0) side = 0;           /* 801DB314 beqz; store in the j delay slot 801DB320 */
} else if (g_GameType == 3 || g_GameType == 4)
    side = g_ActiveSide;                       /* lbu 8005FBB8 */
```
CE (tools/robo1_studio.py) replaced 801DB2DC..801DB323: game type 1 with g_CE_DebugRoute[0] == 3 takes the VS
rule; type 1 otherwise stores `g_ActiveSide == 0` (sltiu), equivalent to retail **C**.

Two more reads in INIT:
- **801DB57C** `lb v0, -0x5F74(s5)` (s5 = 0x801F0000 from 801DB2AC) **C**. If side == 0, three light tables of
  preset 2 (pointer table 801E65A8/B4/C0 → 801E633C, 801E6348, 801E63A8) are mirrored: words +4/+8 of 801E633C
  swapped, the 0x20-byte blocks 801E6368/801E6388 swapped, the 0x18-byte blocks 801E63C0/801E63D8 swapped
  (so preset 2's two dancer lights follow the giant's side) **C** (effect on screen **L**). Any nonzero value (1,
  2, -1) keeps the side-1 layout. Safe.
- Before it, 801DB47C..801DB4C4: in game types 3/4 the INIT clears the stage's per-node visibility bytes
  `(*(g_StageObject+0x14))[0]`, `[5]`, `[1]` **C**. Nodes 0/1/5 are exactly the nodes the helicopter
  controller moves (node 0 matrix = heli position/yaw, node 5 = Y rotor via RotMatrixY 80046C8C, node 1 = X rotor
  via 80046AEC; node array `*(g_StageObject+0x20)`, stride 0xB0) **C**, so practice/dance view hides the
  helicopter **L** (strong). This is the existing "one giant, no helicopter" configuration.

Wrapper 801E612C..801E61AF: after INIT, **801E6154** `lb a0`: side == 1 → light preset A
(80023504(801E61D4, 801E61E0, 801E6240)), else preset B (801E6288, 801E6294, 801E62F4) **C**. 2/-1 → preset B. Safe.

### Placement 801DB7CC..801DB98F (per-frame callback 801E6050 → jal 801DB7CC)

```c
void Stage11_Place(Stage *st) {                /* a0 = s1 */
    if (!(g_GameType == 3 || g_GameType == 4)) Stage11_HeliUpdate();   /* 801DB7EC, jal 801DC22C */
    MATRIX m0 = *(MATRIX *)0x80052000, m1 = m0;                        /* identity copies at sp+0x10/sp+0x30 */
    if (g_GameType == 1 || g_GameType == 2) {                          /* 801DB86C */
        m0.rot = (*(st+0x20))->+0x28 rotation;  m0.t = node0 translation (heli position);
        m1.t[1] = -0x1B8;                                              /* giant: origin, y -0x1B8 */
        if (side == 1) {                       /* 801DB8DC lb; bne a0, 1 */
            RotMatrixY(801EA088 + 0x400, &m0);  Actor_SetBaseMatrix(0, &m0);   /* rider = side 0 */
            Actor_SetBaseMatrix(1, &m1);
        } else {
            RotMatrixY(801EA088 + 0xC00, &m0);  Actor_SetBaseMatrix(1, &m0);   /* rider = side 1 */
            Actor_SetBaseMatrix(0, &m1);
        }
    } else {                                   /* types 3/4 (and 0/5+) */
        m0.t[1] = -0x1B8;
        Actor_SetBaseMatrix(side != 0 ? 1 : 0, &m0);                   /* 801DB94C lb; bnez */
    }
}
```
`Actor_SetBaseMatrix` = exe 8002B63C(s, m): copies the 0x20-byte matrix (8001F0C8) into `actor[s]+0x14C4` and,
if present, the companion's `+0x14C4` **C**. The rider's matrix is the helicopter node matrix; the giant's is
the identity at (0,-0x1B8,0) **C**.
Out-of-range: type 1/2 with 2/-1 → else branch: side 1 rides the helicopter, side 0 is the giant (no crash).
Types 3/4 with 2/-1 → only side 1 gets a matrix. Needs an edit for both-giant mode.

### Helicopter controller 801DC22C..801DCA93 (called only from 801DB7F4)

Reads: 801DC278 lb, 801DC3DC lbu, 801DC4C8 lb, **801DC668 lb (s5 copy, not annotated)**, 801DC70C lbu,
801DC754 lb, 801DC7E0 lb, 801DC828 lb **C**.

```c
Heli *h = 801E681C;  int go = 0;
if (g_FeverStarted != 1) {
    go = (side == 1) ? (g_SectionTurn == 1) : (g_SectionTurn == 2);   /* 801DC278: rider's solo turn */
    if (g_SectionTurn == 3 && !801EA05C) { h->state = 0; if (h->+0x2E == 1) { 801EA05B = 1; h->state = 2; } }
    if (go == 1 && !801EA05C) {                                          /* start the fly-by path */
        801EA05C = 1; h->state = 1; 801E65D8 = 801EA090[g_SoloSectionCount-1];
        801E65D4 = beat[cur+g_SectionBeatsLeft-1] - beat[cur-1];  (8005FB5C: index 4, 0x20 beats); 801EA084 = 0;
    }
} else if (!801EA05D && g_MatchWinner-1 == (s8)(side ^ 1)) {           /* 801DC3DC: rider won the Fever */
    801EA05D = 1; h->state = 1; 801E65D8 = 801EA093; 801E65D4 = 0x2E-beat span; 801EA084 = 0;
}
switch (h->state) {
case 0:  /* hover beside the giant */
    801EA088 = 0x800;  h->y = 0x686 + sin(801E65DA)*15/2048;  801E65DA += 0x32;
    g = actor[side == 1 ? 1 : 0];                                        /* 801DC4C8 */
    target.x = g->x14D8 + (side == 1 ? -1500 : +1500);  target.z = g->x14E0 - 1500 + 0x2BC;
    if (!h->x26 && !g_ResultPosesStarted) h->x26 = Heli_Approach(...);  /* 801DDA4C */
    if (!g_ResultPosesStarted && (g_SectionTurn == 0 || g_SectionTurn == 3 || !8005FC06)) {
        Heli_FaceCamera(h, eye 8005E538);  node0->matrix = identity;
        RotMatrixY(-h->yaw + (side == 1 ? 0x800 : 0x1000), node0->matrix); }   /* 801DC668 */
    break;
case 1:  /* fly-by on a stage camera path while the rider solos */
    801EA088 = 0;
    done = (8005FC07 == 1) ? 0 : Path_Follow(st->xA4[pathIdx], 801E65D4, (u8)(side ^ 1), 801EA06C);  /* 801DC70C */
    h->pos = 801EA06C;  g = actor[side];                                 /* 801DC754: lb, sll 3 -> OOB for 2/-1 */
    Heli_FaceCamera(h, g->x1524 anchor);  node0->matrix = identity;
    RotMatrixY(side == 1 ? -h->yaw - 0x800 : -h->yaw, node0->matrix);    /* 801DC7E0 (compares with s3 = 1) */
    if (done == 1) { g = actor[side == 1 ? 1 : 0] /* 801DC828 */; h->pos = beside g as in case 0; h->y = 0x6A4;
                     h->state = 0; 801EA05C = 0; }
    h->x26 = 0;  break;
}
node0 translation = h->pos; rotors: RotMatrixY/X(801E65DC) on nodes 5/1; 801E65DC += frame*32;
if (801EA05B == 1) every 4 frames 2x 801E4008 (L: smoke/sparks);  801E40D8(); 801E1790(); 801DD534();
```
For 2/-1: state 0 follows side 0 (no crash). State 1 is still entered when g_SectionTurn == 2 (the "else"
arm of 801DC278), and then **801DC754 indexes actor[side]** → 80060E40 (2) or 80060E28 (-1), a non-actor word,
then reads `+0x1524..0x152C` through it: garbage or a bus error **C** (consequence **L**). 801DC70C passes
`(u8)(side^1)` = 3 or 0xFE to Path_Follow 801E428C (stored with `andi 0xff`; use not traced) **L**.
**This function must not run in a both-giant match.**

801DD534 (called only from 801DCA5C), **801DD56C** lbu: when 801EA060 == 2 it reapplies light preset
`(s8)(side ^ 1)` through 801E3A5C(idx, 0x20) and clears 801EA060 **C**. 801E3A5C indexes 801E65A8/B4/C0 by idx*4:
idx 2/0xFE(-2) would read outside the 3-entry table **C**. Not reached if 801DC22C is skipped. Practice
(types 3/4) never runs 801DC22C/801DD534 either **C**.

### Per-frame update 801DB990..801DBD1F (callback 801E6070), 801DBB2C

When 801EA055 == 1 (set when 8005FC03 == 2), 801EA056 != 1, 801EA057 == 1 and g_FeverStarted != 1:
`g = actor[side == 1 ? 1 : 0]`; pos = (g->x14B8, g->x14B8, g->x14B8) (retail reads +0x14B8 three times) and
every 16th frame 801DCFF0(&pos) **C** (an effect at the giant's x **L**). 2/-1 → side 0's actor. Safe.

### Stage event 801E3C78 (event 1), 801E3D1C

Event 1: node0 matrix = identity, `h->x += (side == 1) ? -0x32 : +0x32` per call, h->y/scale animate, yaw
+0x80 **C** (helicopter leaves **L**). 2/-1 → +0x32. Safe. (Event 2 is the Kitty claw hand-off, event 0 resets
scale; neither reads side **C**.) Sibling 801E3C1C(event) only sets heli timers **C**.

### Giant footsteps 801E5570..801E57CB (called from 801DBCE8), 801E559C, 801E55B8; 801E57F0, 801E580C

```c
g = (g_GameType == 3) ? actor[side != 0] : actor[side == 1];          /* 801E55B8 / 801E559C */
for each of g's foot nodes (+0x28 node array +0x4D0, +0x370): when its y (+0x44) drops below 0x1B8 and
    g's bytes +0..+2 are all 1: Actor_SendEvent(g, 0x85D) (stomp, L sound), count 801E6812 (max 3);
    801E57F0(&pos, foot) dust;                                          /* 801E580C: same actor choice */
```
**C**. 2/-1 → side 0 only in 1P/VS (side 1 in type 3). Safe; cosmetic gap for the second giant.

## Executable sites (retail SLUS_011.59)

All are preceded by a stage-kind test `(*g_StageObject)[0] == 11` **C**.

| Site | Function | Retail behaviour | 2 / -1 |
|---|---|---|---|
| 800137DC, 8001382C | Exe_FrameUpdateA 8001361C | attack-owner camera hold 8005E44E: 25 when the attacker is the giant (P1 && side==0, P2 && side!=0), else 30 **C** | P1 30, P2 25. Harmless |
| 80014B0C | shot picker 80014A6C (Camera_PlayPath area) | mirror flag 8004F41A = 1 when side == 0 **C** | no mirror. Harmless |
| 80015640 | Camera_StartResultShot 8001525C | winner side == side → 80014068(actor[giant]) framing with flags \|= 0x7E, else random stage result path **C** | always random path; giant winner not framed (camera **L**) |
| 800157A4, 80015890 | Camera_FeverShots 800156E8 | Fever by the rider → stage path 0x0B + 801EA093 via 80014328 and return; else generic setup, then `fever-1 != side` → return (no shots) **C** | first test never true, second always returns → **no Fever camera at all** on stage 11 **C** (frozen shot **L**) |
| 800164EC, 800165C0 | Camera_UpdateAttackTarget 800163DC | attacker = rider → target = rider's `+0x14D8`; attacker == giant (`+5 == side`) → target pulled back (z +0xBB8, y from node +0x44 −0x1F4/−0x3E8) **C** | generic target, no pull-back → framing tuned for normal stages (**L** too close) |
| 80016CBC | 80016BA8 (camera reset, types 1/2 on kind 11) | side == 0 → negate X of eye/target **C** | unmirrored. Harmless |
| 800174A4 | 80016E14 solo shots | soloist == side → shot 0xA + rand%4, flags 0x24, focus actor, focus x/z zeroed (giant at origin); else rider shots 1..3 / 801EA090 path, flag 0x100 for side 1 **C** | **every solo uses helicopter-rider shots** **C** (aimed at the hidden heli path **L**) |
| 80017B74, 80017C14, 80017C38 | Camera_BuildView 80017A50 | when the rider solos / wins / its Fever (or 1P, result, winner == side+1), build the view in the rider's frame: `actor[side^1]+0x14C4` (80017DE8) **C** | 2: 1P result with a draw (winner 3 == side+1) reaches 80017C38 with index 3 → 80060E48, **OOB pointer** **C**. -1: needs winner 0 during results (not seen) **L** safe |
| 8001A118, 8001A1E8, 8001A2CC | Effect_StartHitB 80019D20 | per-frame hit-effect motion: `+5 == side` → giant speeds, else rider (scaled) **C** | all rider-sized **L** |
| 8001A7BC, 8001AB04, 8001ADC4 | Effect_StartHitA 8001A640 | same pattern **C** (by pattern **L**) | rider-sized |
| 8001B4D8, 8001B5A0, 8001B680, 8001B754, 8001B828 | Effect_StartBurst 8001B320 | `+5 == side` → giant sizes, else 0x50 / table/6 **C** (first), others same pattern **L** | rider-sized |
| 8001D460 | 8001D408 | `+5 == side` → offsets 0x258 / −0x104, else 0 / −0x10 **C** | rider offsets |
| 80027C04 | Actor_RequestClip 80027B10 | ids 10/14 partner offset `/14` when `(slot&1) != side` **C** | /14 for both |
| 800290F8 | Actor_BindData 80029088 | **stage scale `/14` when `(slot&1) != side`** (the shrink) **C** | **both shrink** |
| 80029448 | Actor_BindData | height offset /14 (ids 16/17: /4 + 6) for the rider **C** | both |

Game Flow overlay (row 4; addresses from `notes/frida_port_research/roster/o4refs.txt`, **L**):
- 80098C74 MatchEnd_DecideWinner: Fever win on kind 11, `side == (winner-1)^1` (the giant lost) →
  `g_ResultClip[side] = 0` **C** (C). 2/-1 never equal, index unused. Safe.
- 8009D0A0 Match_UpdateFrame: Fever, loser is id 11 and `side == loser` → loser clip 0 for 4 beats, `+3 = 0`,
  Actor_SendEvent(loser, 0x852) (Robo-Z Gold's giant defeat) **C**. 2/-1: no 0x852 (Gold just loses normally).
  Both-giant mode probably wants `side < 0 || side == loser` here **L**.

Character overlays: the BUST2.BIN scan finds 283 more sites in rows 89..122 and 161..194 (two copies of 34 dancer
overlays, 1..11 sites each) and 2 in row 4 **C** (counts). Documented examples: Kitty claw 801CE068 (`(slot^1) !=
side` → event 2 to the stage), Tsutomu attack camera (`victim+5 != side` → 1/14 framing,
decomp/tsutomu/readable/tsutomu_attack_camera.c) **C**. All use "equal = giant", so 2/-1 makes both dancers
"rider" for attack cameras/effects in every dancer overlay **L**.

## Camera on this stage

The overlay does not write the camera: it only reads eye 8005E538 (801DC604, heli faces the camera) and the view
matrix 8005E4D0 **C** (no stores to the 8005E3C8/E3D8/E4A8/E538 camera globals in the listing). The camera is driven
by the executable's kind-11 branches above, using the stage's path table `*(g_StageObject+0xA4)` (also used by the
heli fly-by 801DC728) **C**. Giant shots assume the giant stands at the origin (800174A4 zeroes focus x/z) **C**;
with two giants at their normal BindData x offsets those shots centre between them **L**.

## Both-giant design

Encoding: use **-1 (0xFF)**, not 2. Both are "never equal" at every equality site, but 2 hits the
Camera_BuildView OOB on a 1P draw (80017BE0 → 80017C38) **C**; -1 does not (needs winner 0) **L**. `lb` sites see
-1, `lbu` sites see 0xFF (`^1` → 0xFE → -2) **C**. The single-giant choice (0 or 1) needs no change outside the
INIT dispatch: every reader handles 0/1 natively.

Stage overlay (all in row 241, NEW CE, guarded by retail bytes like robo1_studio.py):
1. INIT dispatch 801DB2DC..801DB323 (already CE-owned): store 0, 1 or -1 from the new option (e.g. a CE byte next
   to g_CE_DebugRoute). Fits in place (the current 18 words have 3 nops) **L**.
2. INIT hide: also clear node visibility bytes 0, 5, 1 when side < 0 (retail does it for types 3/4 at
   801DB47C..801DB4C4). Does not fit in place as is (needs lb + sign test + or: ~3 extra words). Room: the 16-byte
   clear 801DB3FC..801DB47B uses 32 words (a fresh `lui` before every `sb`); one `lui` + 16 `sb` frees 15 words.
   Keep 801DB400 `lhu a0, g_GameType(s6)` (a0 feeds 801DB47C). **C** layout, edit **L**.
3. Placement 801DB7CC..801DB98F: when side < 0, skip `jal 801DC22C` (801DB7F4) and give both sides the giant
   matrix (identity, ty −0x1B8). This removes the 801DC754 OOB, the heli fly-by and 801DD534 (practice already
   runs without them **C**). Recommended as a whole-function in-place rewrite (0x1C4 bytes; the retail copies
   80052000 twice with 16 loads + 16 stores, plenty of room). Minimal alternative for the type-3/4 tail only
   (shows the in-place pattern, -1 = both):
   ```
   801DB94C 8044a08c lb   a0, side(v0)        (keep)
   801DB950 2403fe48 addiu v1, zero, -0x1B8   (keep)
   801DB954 afa30028 sw   v1, 0x28(sp)        was 14800006 bnez a0, 801DB970
   801DB958 1c800005 bgtz a0, 801DB970        was afa30028 sw v1, 0x28(sp)
   801DB95C 00808021 move s0, a0              was 00002021 move a0, zero    (s0 restored at 801DB984)
   801DB960 27a50010 addiu a1, sp, 0x10       was 0c00ad8f jal 8002B63C
   801DB964 0c00ad8f jal  8002B63C            was 27a50010 addiu a1, sp, 0x10
   801DB968 00002021 move a0, zero            was 08076e5f j 801DB97C
   801DB96C 06010003 bgez s0, 801DB97C        was 00000000 nop   (delay = 801DB970 addiu a0,1: harmless)
   801DB970..978 unchanged (side 1 call)
   ```
   Encodings hand-computed **L**; assemble with the project's `_i/_b` helpers and differential-test. The type 1/2
   path (801DB86C `beqz v1, 801DB948`) and the 801DB7EC heli skip still need the side < 0 test, hence the rewrite.
4. Optional cosmetic: footsteps (801E559C/801E580C) for both giants; light preset choice (801E6154).

Executable (each needs a guarded edit; none fits in place, all are `lb side; [andi]; beq/bne` with the delay slot
and the next words in use → `j cave` + 1..2 words per site, or one shared predicate `S11_IsGiant(slot)`):
- Required for full size: **800290F8, 80029448, 80027C04** (skip when `side < 0`). Example 800290F0..80029104:
  `lui v0,0x801F / lbu v1,5(s1) / lb a0,side(v0) / andi v1,v1,1 / beq v1,a0,80029124 / lui v0,0x9249 (delay;
  the target overwrites v0)`; the fall-through needs v0 = 0x92490000 at 80029108 `ori`.
- Camera, required for usable shots: 80015890 (+800157A4) Fever, 800174A4 solo, 800165C0/800164EC attack,
  80015640 result → treat `side < 0` as "this dancer is the giant".
- Effects: the 12 sites in 8001A118..8001B828 and 8001D460 (giant sizes when side < 0) **L** visual only.
- Game Flow 8009D0A0 (0x852 defeat) optional.
- Dancer overlays: 283 sites in rows 89..122/161..194 would all need the same change for attack cameras and
  effects. **This is the real cost of the side = -1 approach.**

Alternative to evaluate (**L**, not verified): in both-giant mode make the INIT (which receives g_StageObject in
a0, 801E613C) change the stage kind byte `(*g_StageObject)[0]` from 11 to a neutral kind. Every exe and dancer
overlay site above is gated by kind == 11, so all of them would fall back to normal-stage behaviour without edits,
while the overlay (which reads g_Stage11Side but not the kind byte; no `lbu x, 0(g_StageObject)` found) still
needs steps 2 and 3. Risks to check first: tables indexed by kind (Actor_BindData 80052C90[kind] dancer spacing,
8004F2EC[kind*3] camera flags, Clip_RootOffset 800128CC /8 rule, the CE port hooks keyed to kind 11, anything
reading the kind before INIT), and the stage's own camera paths under the generic code.
