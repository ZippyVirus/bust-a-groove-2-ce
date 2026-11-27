# BAG1 camera deviations: implementation recipes (2026-11-27)

Research only (no repo file changed except this note). Items from `BAG1_CAMERA.md` section 3 (1b, 4, 5, 6, 7, 9).
Sources: retail BAG1 USA (`SCUS_942.63`, capstone listing `C:/workspace/bag1_floor_ghidra/tmp/exe.lst`, headless
Ghidra dumps of 800207BC, 80021650, 80021C6C, 80022130 made with `run_dump.ps1` into the scratchpad), retail BAG2 USA
(`extracted/USA/SLUS_011.59`, capstone), `decomp/`, `tools/`. **Confirmed** = read in bytes / decompile.
**Likely** = inferred, not executed. All addresses are Studio (pre-relink) addresses, as camera.c and the asm use;
the final link relinks the BSS ones (e.g. eye 8005E538 is 8005F9D8 in `BAG2_build/candidate`).

Note: while this was written another session edited this worktree (uncommitted): camera.c now has
`Bag1Camera_SoloSpan` (item 3), BAG1's intro end and no song-end freeze (item 9). Line numbers below are for that
working-tree camera.c (243 lines).

---------------------------------------------------------------------------------------------------------------

## 1b. Dancer shadows hidden while eye y <= 0: NO CHANGE NEEDED (Confirmed)

BAG1: actor draw 80031470..800314DC: stage 1 (Strike's prison) never draws the second pass 8002E268; stage 11 (Robo)
only for the giant (char+2 == 11 and +5 set); other stages `lw v0, 0x141C(8006xxxx)` (eye y 8006141C),
`blez v0, 800314E0` skips it. So: no shadow while eye y <= 0.

BAG2 retail already has the same gate in both shadow call sites, on every stage:
- main dancers (actor update 8002BEB4): 8002C608 `lui v0,0x8006` / 8002C60C `lw v1,-0x1AC4(v0)` (= 8005E53C) /
  8002C614 `blez v1, 8002C6E4` -> skips the whole shadow block; DrawShadow `jal 8002BBB8` at 8002C6DC.
- companions (inside 80027B10): 80028F9C..80028FA4 `lw v1, 4(8005E538)` / 80028FAC `blez v1, 80029058`; DrawShadow
  at 80029050. Decompiled: `decomp/game_flow/raw/external/80027B10_Actor_RequestClip.c` ~line 573 `if (0 < DAT_8005e53c)`.
- CE candidate exe: same words (relinked operand F9DC/F9D8); not patched. Capoeira (1G) companion
  (`decomp/capoeira1/overlay/capoeira1_pair.c`) uses the same `g_shadow_on 8005E53C > 0` rule.

The ported stages write the rendered eye there: `Bag1Camera_CopyPose` (bag1_camera_pose.h) stores eye -> 8005E538..40
from `FridaCamera_Angle`, which runs from the stage callback at 80013E18 (end of Exe_FrameUpdateA), before the actors
are drawn (Likely order; the floor routines read the same word). Native stages are untouched because nothing changes.

Per-stage shadow selection (Confirmed, 8002C618..8002C6E0, jump table 80010D24 on stage kind = byte 0 of
*(8008A2C8), kinds 2..12): kinds 3, 5, 8, 10 and any kind outside 2..12 -> DrawShadow; 2, 4, 7 -> 8002A46C instead
(other draw, Likely reflection); 6 / 9 -> 8002A46C if overlay byte 801E53C7 / 801E4A4C is set, else shadow;
11 -> none; 12 -> none for actor halfword +4 == 0x20C, else shadow.
Remaining BAG1 differences (not asked, not implemented): BAG1 draws no dancer shadow on Strike's prison (stage 1) and
only the giant's on Robo's stage; a port follows whichever case its BAG2 stage-kind byte selects. Changing that
needs an executable site in this switch (no room was checked).

---------------------------------------------------------------------------------------------------------------

## 4. Attack window: per-side record bits instead of the owner byte

### BAG1 semantics (Confirmed)
Record per side: 80068758 + side*0x14 (u16 flags at +6, counter +0xA, stock +0xE, attack type +0x12). The bar tick is
flags 80068704 bit 0x2, set for one frame when the beat index (80068440) is a multiple of 4 and passes the next judge
beat (80021B78..80021BD4: once per 4-beat bar).
- **0x08 (attacker)**: set by 80022130 at 8002221C (`flags |= 0x0C`, +0xA = 3, +0x12 = type) when the judged input is
  an attack (110..119) with enough stock. Cleared at the NEXT bar tick by 80021648..800216CC (runs before the two
  per-side judges 80021C6C(0/1), called from 800215E0..800215F0): attacker `&= ~0x08`, victim `|= 0x10` and gets
  +0xA / +0x12. So 0x08 lasts exactly one bar.
- **0x80 (victim knocked down)**: at the same bar tick the victim's judge (80021C6C / 800207BC) sees 0x10: input 0xAA
  (dodge) clears 0x10 and +0xA (no knock-down); otherwise `flags |= 0x80` (80021F94, 8002098C), +0xA 3 -> 2. Each later
  bar tick with 0x80: +0xA -= 1, clear 0x80 when it reaches 0 (80021E04, 800208FC). So 0x80 lasts two bars.
- Director (exe_camera.c line 1171, BAG1 800173D4 lead framing only): `if ((8006875E & 0x88) || (80068772 & 0x88))`
  target = home (0,752,4000)->(0,752,0), eased 1/8 per frame. Attack: 1 bar; hit: +2 bars; dodged: 1 bar.

### BAG2 fields (Confirmed, g_MatchSide 8005FC18 + side*0x32, `bag2_game_flow_types.h`, `match_judge.c`)
- `attack_state` +0x2C (8005FC44 / 8005FC76): 1 at launch (D6d), 0 when the target's next judged bar resolves it
  (D6c), 2 (+ another two-bar timer) when reflected. = BAG1 0x08: launch bar to the response bar (one bar).
- `last_attacker` +0x2F (8005FC47 / 8005FC79): set to the attacker on every hit (Classic match_judge.c:292,
  Rebalance combat.c:326), reset to 0xFF at match setup and at each judged bar while `recover_bars` (+0x22,
  8005FC3A / 8005FC6C) < 2. Classic hit: recover_bars 3 -> it lasts two bars = BAG1's 0x80 exactly. Rebalance:
  `t` bars (t = profile kd), a stagger (t = 0) one bar. `last_attacker != 0xFF` implies `recover_bars >= 1`.
- Not used: `hit_flag_b` +0x2E (Rebalance sets it only for armed hits; lasts three bars), `attack_timer` +0x1E
  (two bars from launch whatever happens), CE_Combat[].kd_bars (Game Flow data, no fixed address for camera.c).
- The owner byte 8005E525 (Exe_FrameUpdateA 8001372C..: set from attack_state in turn 0/3 sections; cleared by
  Camera_UpdateAttackTarget 80016424..80016428 when both sides' attack_timer are 0) covers launch + two bars for both
  sides regardless of dodge/hit: that is the deviation.

### camera.c change (working-tree lines 199..207)
Replace
```c
    attack = R(u8,0x8005E525) ? 0x08 : 0;
    R(unsigned short,EXTRA+0x46) = attack;
    R(unsigned short,EXTRA+0x5A) = 0;
```
with `Bag1Camera_SideRecords();`, drop `attack` from the locals of FridaCamera_Update, update the comment above it,
and add before FridaCamera_Update:
```c
/* BAG1's per-side record bits (80068758 +6 / +0x1A, here EXTRA+0x46 / +0x5A; BAG1_CAMERA.md item 4, RECIPES.md):
 * 0x08 while this side's attack is launched (BAG1 80022130 sets it, 80021648 clears it at the next bar: one bar),
 * 0x80 while this side is knocked down (BAG1 80021C6C / 800207BC: two bars). BAG2 g_MatchSide (8005FC18 + 0x32 * side):
 * attack_state +0x2C (launch to the target's response bar; reflected: one more), last_attacker +0x2F != 0xFF from the
 * hit until recover_bars +0x22 < 2 (Classic: two bars). The recover_bars test keeps zero-filled harness RAM idle. */
static __attribute__((noinline)) void Bag1Camera_SideRecords(void)
{
    int s;
    for (s = 0; s < 2; ++s) {
        u32 side = 0x8005FC18u + 0x32u * s;
        R(unsigned short, EXTRA + 0x46 + 0x14 * s) =
            (R(u8, side + 0x2C) ? 0x08 : 0) | (R(s16, side + 0x22) > 0 && R(u8, side + 0x2F) != 0xFF ? 0x80 : 0);
    }
}
```
Sizes (psn00bsdk gcc -Os, current working-tree camera.c, scratch compile): FridaCamera_Update 0x4F4 -> 0x4E8, the helper
0xB0 (0x70 without the `recover_bars > 0` term). Placement: `tools/ce_c_functions.py` LOCAL_FUNCTIONS
`'Bag1Camera_SideRecords': 'FridaCamera_Update'` (Update slot ~0x4E8 + StartNeutral 0x1FC + 0xB0 = 0x794 of 0x800;
the Angle slot is ~0x774 used, too full for 0xB0). Confirm with the real ce_c compile; if it overflows use the 0x70
form and seed 8005FC47/8005FC79 = 0xFF in harnesses. Hamm: add `*(.text.Bag1Camera_SideRecords)` to the `.fever`
overflow section in `tools/bag1_stage_presentation.compile_camera` (801E10D0..801E1780 has room) if his block is short.
Director side: nothing (it reads EXTRA+0x46/+0x5A through the 80068758 remap in frida_camera.py; Bag1Camera_Event
still writes 0x200 there for results).

Tests to update (they drive 8005E525): `tools/test_ported_stage_guards.py` `test_attacks_stay_with_the_bag1_director`
(~line 277), `test_heat1_stage.py` (~426), `test_strike1_stage.py` (~437): put attack_state (8005FC44 + 0x32*side)
and, for the knock-down case, last_attacker != 0xFF with recover_bars 1..2; expect EXTRA+0x46+0x14*side = 0x08 / 0x80.

---------------------------------------------------------------------------------------------------------------

## 5a. Fever beat table: NO CHANGE NEEDED (Confirmed)

- BAG1 800519AC: 129 u16 entries, `113 + round(i * 895 / 128)` for i = 0..128 (113..1008; verified against every
  entry), then 0. The handler reads up to index counter+0x1F with counter <= 97 at a path start -> <= 128.
- Ported stages already play BAG1's own Fever music and timing: `tools/bag1_fever.py` stub on Xa_Play turns track 28
  into track 22 (BAG1 DANCEXA2 ch 6) and rewrites chart 12 (8004F274) from retail 98 / 778 to 113 / 895 (32 beats)
  whenever 80013E18 is not `jal Camera_BuildMatrix` (every BAG1-camera stage). The camera's clock EXTRA+0xE0 is
  BAG2's g_XaClock 8008A354 (camera.c Bag1Camera_Event), the clock the judge compares with g_BeatTimes. So the
  static copy is BAG2's Fever beat table on these stages.
- Only if a port ever plays native track 28 with retail chart 12: table = `98 + round(i * 778 / 128)`, i = 0..128, 0.
  Where: static copy at block `base + 0x303C` (state = base + 0x28CC, statics = state + 0x200, 800519AC - 8005143C =
  0x570; Frida 801DE714). Patch point: in `frida_camera.build`, replace
  `exe[STATIC_START - 0x80010000:STATIC_END - 0x80010000]` in `blob` with a bytearray copy where
  `struct.pack_into('<130H', statics, 0x570, *table, 0)`.

## 5b. Fever close-up head / chest targets (Confirmed layout, Likely values)

BAG1 800193..: `r = rand() % 3`: r 0 -> +0x43CC + 0x43DC (standing y + hip); r 1 -> node [+0x36F2] (head);
r 2 -> node [+0x36F3] (chest-type node; overlays: Heat 12/8, Kitty-N 19/15, Kelly 13/9). BAG1 nodes are inline at
char + 0x14 + i*0x100 with the matrix translation at +0x40, so y = char + i*0x100 + 0x58.
BAG2: node array pointer actor+0x28, stride 0xB0, matrix +0x2C, translation +0x40, y **+0x44** (Actor_RequestClip
reads `nodes + actor[0x80A]*0xB0 + 0x44`; meter_hud.c NODE_POS 0x40); +0x80A head, +0x80B chest, +0x80C/D feet (filled
by every BAG2 and port overlay). The node translation is in the dancer's frame (+0x14C4 composes it), in BAG1 too.

`tools/frida_camera.py`, replace the block at lines 46..51 (the `move v1, zero` patch) with (still `if not frozen`, before
`frida_reloc.analyse`; BAG1 field offsets on purpose: the field loop maps 0x43CC->0x1528, 0x43DC->0x1538,
0x36F2->0x80A, 0x36F3->0x80B and the jump loop relocates the `j`):
```python
    # BAG1's Fever close-up targets (80019368..800193B0): rand() % 3 -> standing y + hip, head node, chest node. BAG1
    # nodes are inline (char + 0x14 + i * 0x100, y + 0x44); BAG2's are *(actor + 0x28) + i * 0xB0, y + 0x44.
    FEVER_TARGET = (0x80019368, (
        0x00431823, 0x10600005, 0x24020001, 0x10620007, 0x00000000, 0x080064E8, 0x00000000, 0x8E0343CC, 0x8E0243DC,
        0x080064ED, 0x00629021, 0x920236F2, 0x080064EB, 0x00021200, 0x920236F3, 0x00000000, 0x00021200, 0x02021021,
        0x8C520058), (
        0x00431823,   # subu v1, v0, v1        r = rand() % 3 (BAG1)
        0x14600005,   # bnez v1, 80019384
        0x24020001,   # addiu v0, zero, 1
        0x8E0343CC,   # lw v1, 0x43CC(s0)      r 0: standing y (-> 0x1528)
        0x8E0243DC,   # lw v0, 0x43DC(s0)      + hip height (-> 0x1538)
        0x080064ED,   # j 800193B4
        0x00629021,   # addu s2, v1, v0
        0x10620002,   # 80019384 beq v1, v0, 80019390
        0x920236F2,   # lbu v0, 0x36F2(s0)     head node index (-> 0x80A)
        0x920236F3,   # lbu v0, 0x36F3(s0)     r 2: chest node index (-> 0x80B)
        0x8E030028,   # 80019390 lw v1, 0x28(s0)   BAG2 node array
        0x00024880,   # sll t1, v0, 2
        0x01224821,   # addu t1, t1, v0        5i
        0x00094840,   # sll t1, t1, 1          10i
        0x01224821,   # addu t1, t1, v0        11i
        0x00094900,   # sll t1, t1, 4          i * 0xB0
        0x01234821,   # addu t1, t1, v1
        0x8D320044,   # lw s2, 0x44(t1)        node translation y
        0x00000000))  # nop
    if not frozen:
        at, old, new = FEVER_TARGET
        assert struct.unpack_from('<19I', code, at - START) == old
        struct.pack_into('<19I', code, at - START, *new)
```
(Words assembled with frida_extasm and disassembled back; load/branch delays checked: t1 is dead after 80019358's
mfhi; v0's lbu is never read in its load-delay slot.) Frida and Hamm (frozen Studio blocks): the range is inside the
event handlers, so `python tools/bag1_event_camera.py --apply` (Studio lock, or this branch's offline edits) imports
it for both. Update the comment in `decomp/ports/bag1_fever_centre.h` (close-ups) and `notes/heat1_port/FEVER.md`
("all three targets are the body one"). Runtime check (Likely): on a forced 1-in-4 close-up Fever, r 1/2 target y must
sit above r 0's (head above hip); if inverted, the node y sign differs and needs a negate after the load (reorder: the
`nop` slot cannot read s2 in its load delay).

---------------------------------------------------------------------------------------------------------------

## 6 + 7. Offset source (spawn) and the Capoeira (1G) pair midpoint

### Facts (Confirmed)
- BAG1 80016B80: non-pair `out = char+0x36F4/F8/FC` (+ out[3] = +0x3700); id 10 (char+2): `out = (char.pos +
  pair.pos) >> 1`, pair = *(80069394 + 8*char[3]). BAG1 writes a main dancer's +0x36F4.. only at init (80032178..
  800321C4, together with +0x43C8..) -> constant = spawn. The companion's +0x36F4 is written by the pair code
  (80030610 / 80030684: main + offset).
- BAG2 Actor_GetWorldCenter 80013FC4: raw id actor[4] == 10 or 14 -> midpoint of actor and *(80060E30 + actor[5]*8
  + 4) at +0x810/814/818, else actor +0x810.. (moves with BAG2 travel). BAG2 spawn: 8002B4F0..8002B524 write +0x810,
  +0x1524 and +0x14B8 (x/y/z) from one vector; nothing else in the exe writes +0x1524..; CE moves it consistently
  (bag1_presentation.h framing / scale, robo1_stage.c Robo1_Move).
- A roster slot dances as id 25/26; `BRANCH[id]` (80028A00, 32 bytes, tools/roster_template_branches.py, final link)
  gives its template: Capoeira (1G) has `template_branches: true` -> BRANCH = 10. Native pair: the companion's +0x810
  = main +0x810 + (comp.14B8 - main.14B8), from the two spawns (80027ED0..80027EEC, Actor_RequestClip line ~526).
- Callers of 80013FC4 (Confirmed, whole exe; no jal in BUST2.BIN; none in decomp C): 8001407C in
  Actor_GetCameraTarget 80014068 (native attack / result / event shot targets) and 8001781C / 80017838 in 800177FC (both
  dancers' centre for the native director). So an exe change there alters BAG2's native camera on every stage
  whenever Capoeira (1G) dances (VS, campaign); the BAG1 director is its only other user (frida_camera.py calls map).
- No room for an exe BRANCH site S5 the way S1..S4 are done: 80028A20..80028A88 (after BRANCH) holds
  tools/vs_presentation.py's routine.

### Recommended: one helper in the camera block (no executable change, native stages untouched)
BAG1 80016B80 equivalent, placed in the director block's dead mode-3 range (BAG1 80017EE8..800182AF, 0x3C8 bytes:
only 80018550 starts mode 3 and nothing calls it; Confirmed). Semantics:
- source = spawn +0x1524.. (BAG1's constant +0x36F4), except during Fever (EXTRA & 0x200): the live +0x810..,
  because `bag1_fever_centre.h` (2026-11-16 fix) shifts the path by the winner's +0x810 travel since the path start and
  BAG1's late close-ups aim at the offset directly; with the live source both keep working unchanged.
- pair (BRANCH[actor[4]] is 10 or 14, companion present): `out = (2*src + comp.pos - main.pos) >> 1` per axis.
  = BAG1 exactly for Capoeira (1G) (his overlay keeps comp.+0x810 = main + d); = the two spawns' midpoint for a native
  pair (Likely); = BAG2's current midpoint during Fever.

`tools/frida_camera.py`:
1. line 106: `calls = {**ov.CALLS, 0x80016B80: addr(OFFSET_AT), ...}` with `OFFSET_AT = 0x80017EE8` (module level).
2. right after the field/jump loop (after line 125, before `events_code = b''`; it must come after that loop, which
   would turn `lbu ..., 5(a0)` into `+7`):
```python
    # BAG1 80016B80 (the dancer offset), in the dead mode-3 range (80017EE8..800182AF: only 80018550 starts mode 3 and
    # nothing calls it). Spawn +0x1524 (BAG1 +0x36F4, written once) or, in Fever, the live +0x810 the Fever centre
    # follows; BRANCH[id] 10 / 14 (alien pairs, Capoeira (1G) through his slot) -> BAG1's pair midpoint.
    o = ExtAssembler(addr(OFFSET_AT))
    o.add(f'''
    la    t3, {extras}
    lw    t3, 0(t3)
    addiu t4, a0, 0x1524
    andi  t3, t3, 0x200
    beq   t3, zero, offset_from
    nop
    addiu t4, a0, 0x810
offset_from:
    lw    t0, 0(t4)
    lw    t1, 4(t4)
    lw    t2, 8(t4)
    lbu   t3, 4(a0)
    la    t4, 0x80028a00
    addu  t4, t4, t3
    lbu   t3, 0(t4)
    li    t4, 14
    ori   t3, t3, 4
    bne   t3, t4, offset_store
    lbu   t3, 5(a0)
    la    t4, 0x80060e34
    sll   t3, t3, 3
    addu  t4, t4, t3
    lw    t4, 0(t4)
    nop
    beq   t4, zero, offset_store
    nop
    lw    t5, 0x810(t4)
    lw    t6, 0x810(a0)
    sll   t0, t0, 1
    addu  t0, t0, t5
    subu  t0, t0, t6
    sra   t0, t0, 1
    lw    t5, 0x814(t4)
    lw    t6, 0x814(a0)
    sll   t1, t1, 1
    addu  t1, t1, t5
    subu  t1, t1, t6
    sra   t1, t1, 1
    lw    t5, 0x818(t4)
    lw    t6, 0x818(a0)
    sll   t2, t2, 1
    addu  t2, t2, t5
    subu  t2, t2, t6
    sra   t2, t2, 1
offset_store:
    sw    t0, 0(a1)
    sw    t1, 4(a1)
    jr    ra
    sw    t2, 8(a1)
''')
    helper = o.finish()                                   # 50 words, 0xC8 bytes (test-assembled, delays checked)
    at = OFFSET_AT - START
    assert len(helper) <= 0x800182B0 - OFFSET_AT
    code[at:at + len(helper)] = helper
    code[at + len(helper):0x800182B0 - START] = bytes(0x800182B0 - OFFSET_AT - len(helper))
    # mode 3 is never set, but its dispatch must not reach the helper with a0 = 0: BAG1 80019734 `jal 80017EE8` -> nop
    struct.pack_into('<I', code, 0x80019734 - START, 0)
```
   (check 80019734 holds `jal 80017EE8` relocated, i.e. `0x0C000000 | addr(0x80017EE8) >> 2`, before the nop.)
   Live call sites redirected by the calls map: 800189E0, 80018B20 (solos), 80018D94, 80018E4C (result), 800193C0,
   80019448 (Fever); 80017E94 (dead mode-2 type 2) too; 80018278 is inside the overwritten range.
3. Studio stages: Frida (block 801DB6D8, helper at 801DC718) and Hamm (801DC1B8, helper at 801DD1F8): extend
   `tools/bag1_event_camera.changes()` to also emit the mode-3 range bytes, the two director jal words (at(800189E0),
   at(80018B20)) and at(80019734); the handler jals come with the existing events import (Hamm's at 801E8B58). Check
   first that their Studio mode-3 bytes still equal the frozen build's (nothing else lives there).
4. The relink: `la t4, 0x80060e34` is a BSS address; the relocated director already uses 80060E30 pairs in the same
   block, so the final-link relink handles it (Likely; verify with check_relink / relayout_diff on a port boot).
   BRANCH 80028A00 is code (not relinked) but holds retail code before roster.install: unicorn harnesses on the
   Studio / prelink image must put an identity table there (`bytes(range(32))`, slot 25/26 -> 10 for Capoeira (1G)).
5. Expected visible changes: solos and result shots anchor on the spawn (BAG1) instead of the drifted +0x810;
   Capoeira (1G) solos/results/Fever centre on the pair (BAG1). Tests that assert solo offsets from +0x810 must
   seed +0x1524.. (e.g. -784, y, 0).

### Alternative (not recommended): executable site in Actor_GetWorldCenter
Rewrite 80013FC4..80014064 (41 words; this needs 40 + 1 nop, test-assembled) so the 10/14 test reads BRANCH:
`move a2,a0; lbu v1,4(a2); la v0,80028A00; addu v0,v0,v1; lbu v1,0(v0); li v0,14; ori v1,v1,4; bne v1,v0,single;
lui v1,0x8006 (relinked word from the final exe); ` then the retail pair body with two of its three load-delay nops
replaced by interleaved loads into t0/t1 (21 words), then the retail single body (9 words). Install like
roster_template_branches (after relink, guard retail words, copy the relinked lui/addiu of 80060E30). Side effect:
BAG2's native attack/result/duo framing centres Capoeira (1G) on the pair on every stage (as native Capoeira);
the spawn change of item 7 still needs the camera helper.

---------------------------------------------------------------------------------------------------------------

## 9. Intro end and song-end freeze (already applied in this worktree, uncommitted, by another session)

- Intro (camera.c `Bag1Stage_IntroPose`, working-tree lines ~55..90): now `ticks < 300 && ticks*frames/300 <
  frames-1` interpolates at `pos = ticks*frames` (frame pos/300, fraction pos%300), else decodes the last frame, holds
  it until 300 ticks, then blends k = ticks - 300 over 30. BAG1 (8001705C, started by 80019774 with dur 300): speed =
  (frames<<12)/300, decode at pos>>12 with lerp by pos&0xFFF while pos>>12 < frames-1, mode 0 when pos>>12 >=
  frames, then the director's 30-tick mode-4 blend (800182B0) from the next frame. Equivalent to within one frame step
  (BAG1's speed is floored; its blend counter starts one frame step after the end). Confirmed by reading.
- `started` (camera.c line 167: XA clock 8008A354 >= first chart beat 8005FB5A): CE holds the home shot from the end
  of the blend until the first beat; BAG1 starts lead framing immediately, whose first target is the same home pose
  at score difference 0. Same picture (Confirmed for tier 1 at d = 0: x 0, y 752, z 4000, target (0,752,0)).
- Song end: the freeze `if (8005FBDA > 8005FCA2) { FridaCamera_Angle(); Camera_BuildMatrix(); return; }` was removed
  (comment at lines 184..185). BAG1 has no such freeze: lead framing runs until flag 0x100 (result). Runtime risk to
  check (Likely): after the chart BAG2's section clock runs four ticks ahead; if 8005FB4A still says solo and the
  countdown 8005FB48 rises, the same-side restart at lines 221..222 would start a new solo path in the last bar.
  Check the last two bars of a solo-ending chart in a cold boot (eye path continuous until the result shot).
