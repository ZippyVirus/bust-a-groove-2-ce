"""Guarded Studio edits for Robo-Z (BAG1) ("Robo-Z (1G)", roster id 38) and BAG2 Robo-Z Gold's stage.

NEW CE port tool (2026-11-13), tools/kittyn1_studio.py's recipe: every change carries the current bytes as its guard,
so a second run changes nothing (and stops at its first guard). Decisions: notes/robo1_port/PLAN.md.

1. BAG2 Robo-Z Gold's stage INIT (stage11_edits()). Since 2026-11-14 it applies dispatch2 (section 1b below: a Robo-Z
   side is the giant, user request "Robo-Z giant ... either side"); the 2026-11-13 debug dispatch described here is
   kept as the guard's accepted earlier state.
   Debug Stage Select on BAG2 Robo-Z Gold's stage (user request 2026-11-13: "Ensure that Robo-Z's
   2nd groove stage in stage select maintains its same behavior as in 2 player versus").
   Studio component "Robo-Z Gold" (Stages, archive row 241, body at 801DB1B8). Its INIT 801DB290 (Confirmed:
   notes/robo1_port/research/bag2_stage241.lst) sets g_Stage11Side 801EA08C, the side that stays full size while the
   other side is drawn at 1/14 (Actor_BindData 80029088, Actor_RequestClip 80027B10, Exe_FrameUpdateA 8001361C,
   MatchEnd_DecideWinner 800988CC all key on it):
       side = 1
       g_GameType 2 (VS):          side = 0 when P1's id is 11 and P2's is not (the giant is the Robo-Z Gold side)
       g_GameType 1 (1P campaign): side = 0 when g_ActiveSide != 0 (the CPU, opposite the human, is the giant)
       g_GameType 3, 4:            side = g_ActiveSide
   A Debug Stage Select match runs as game type 1 with g_ActiveSide 0 (select_flow.c SelectState_ExitFade sets
   g_CE_DebugRoute[0] = 3 for that one match), so the CPU P2 was always the giant, even when P1 picked Robo-Z Gold
   against another dancer. The edit rewrites the dispatch 801DB2DC..801DB323 (18 words, in place) so that game type
   1 with g_CE_DebugRoute[0] == 3 takes the VS branch (801DB324); every other case keeps its retail result
   (tools/test_robo1_studio.py runs the original and the edited INIT for every game type and identity pair).
   g_CE_DebugRoute (8002ED48) is in the executable's code area and is not moved by the relink.

2. Clip_RootOffset (root_motion_edits()): tiny dancers' root motion /8 on his stage (section 2 below).

3. Song entries (song_edits()): XA track 198 (BUST2E21.XA channel 6), BAG1 USA "FLY'N TO YOUR SOUL".

    python tools/robo1_studio.py              # plan and print (writes BAG2_build/generated/robo1/studio/plan.json)
    python tools/robo1_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/robo1_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import json
import math
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
WORK = ROOT / 'BAG2_build/generated/robo1/studio'
MAIN = 'Main Executable'
STAGE11 = 'Robo-Z Gold'                 # Studio component of BAG2 Robo-Z Gold's stage (row 241)

# ---------------------------------------------------------------------------------------------------------------
# 1. BAG2 stage 11 in Debug Stage Select


def _r(op, rs, rt, rd, sh, fn):
    return op << 26 | rs << 21 | rt << 16 | rd << 11 | sh << 6 | fn


def _i(op, rs, rt, imm):
    return op << 26 | rs << 21 | rt << 16 | (imm & 0xFFFF)


def _b(op, rs, rt, pc, target):
    return _i(op, rs, rt, (target - pc - 4) >> 2)


def _j(target):
    return 2 << 26 | (target >> 2) & 0x3FFFFFF


ZERO, V0, V1, A0, T0, T1, T2, S5 = 0, 2, 3, 4, 8, 9, 10, 21
DISPATCH = 0x801DB2DC                   # first word replaced (after `beq a0, v0(2), VS` + `sw s0` delay at 2D4/2D8)
VS_BRANCH = 0x801DB324                  # retail VS identity test (P1 id 11 and P2 id != 11 -> side 0)
SIDE_34 = 0x801DB360                    # retail types 3/4: side = g_ActiveSide (reads it through v0 = 0x80060000)
DONE = 0x801DB36C                       # retail continuation
DEBUG_ROUTE = 0x8002ED48                # g_CE_DebugRoute[0]: 3 = an active Debug Stage Select match
ACTIVE_SIDE_LO = -0x448                 # g_ActiveSide 8005FBB8 off v0 = 0x80060000 (retail operand; relinked as retail)
SIDE_LO = -0x5F74                       # g_Stage11Side 801EA08C off s5 = 0x801F0000

RETAIL = bytes.fromhex(
    '030082280500401001000224080082100680023cdb6c070800000000050082281b0040100680023cd86c070800000000'
    'b8fb4380000000001500601000000000db6c07088ca0a0a2')


def dispatch_words():
    """The new 18 words at 801DB2DC (NEW CE code, in place of the retail dispatch; same registers and exits)."""
    pc = DISPATCH
    hi = (DEBUG_ROUTE + 0x8000) >> 16
    lo = DEBUG_ROUTE - (hi << 16)
    w = [
        _i(9, ZERO, V0, 1),                         # 2DC addiu v0, zero, 1
        _b(5, A0, V0, pc + 4, pc + 0x2C),           # 2E0 bne   a0, v0, not_type_1
        _i(15, ZERO, V0, 0x8006),                   # 2E4 lui   v0, 0x8006          (delay; 801DB360 needs it too)
        _i(15, ZERO, T0, hi),                       # 2E8 lui   t0, %hi(g_CE_DebugRoute)
        _i(36, T0, T0, lo),                         # 2EC lbu   t0, %lo(g_CE_DebugRoute)(t0)
        _i(32, V0, V1, ACTIVE_SIDE_LO),             # 2F0 lb    v1, g_ActiveSide
        _i(9, ZERO, T1, 3),                         # 2F4 addiu t1, zero, 3
        _b(4, T0, T1, pc + 0x1C, VS_BRANCH),        # 2F8 beq   t0, t1, VS          debug match: VS rule
        _i(11, V1, T2, 1),                          # 2FC sltiu t2, v1, 1           (delay) side = active side == 0
        _j(DONE),                                   # 300 j     done
        _i(40, S5, T2, SIDE_LO),                    # 304 sb    t2, g_Stage11Side   (delay)
        _i(9, A0, T0, -3),                          # 308 not_type_1: addiu t0, a0, -3
        _i(11, T0, T0, 2),                          # 30C sltiu t0, t0, 2
        _b(5, T0, ZERO, pc + 0x34, SIDE_34),        # 310 bne   t0, zero, types_3_4
        0,                                          # 314 nop
        _j(DONE),                                   # 318 j     done
        0,                                          # 31C nop
        0,                                          # 320 nop
    ]
    assert len(w) == 18
    return b''.join(struct.pack('<I', x) for x in w)


# 1b. Giant Robo-Z on either side (NEW CE, 2026-11-14, user request: "Robo-Z giant ... either side"; supersedes 1).
# A dancer is a Robo-Z when BRANCH[its id] == 11: BRANCH (80028A00, tools/roster_template_branches.py) is the identity
# for native ids (BAG2 Robo-Z Gold is id 11) and holds a bound slot's template when its record takes
# template_branches (Robo-Z (1G): template 11; no BRANCH site has id-11 code). BRANCH is code area at its final
# address (not moved by the relink; Studio keeps retail words there, the table exists in the linked executable,
# where this runs). The INIT dispatch 801DB2D4..801DB35F (35 words; retail or the 2026-11-13 edit above) is
# rewritten in place and keeps the retail types-3/4 tail 801DB360..801DB36B:
#     side = 1 (801DB2B0, retail)
#     game type 1 or 2: P2 a Robo-Z -> side 1 (both Robo-Z: side 1, P1 rides the helicopter); P1 a Robo-Z -> side 0
#     game type 2 otherwise: side 1 (retail: a P1 Robo-Z Gold is a Robo-Z here)
#     game type 1 otherwise: Debug Stage Select (route 3) side 1, else g_ActiveSide == 0 (retail / the 2026-11-13 rule)
#     game types 3, 4: g_ActiveSide (retail tail)
DISPATCH2, DISPATCH2_END = 0x801DB2D4, 0x801DB360
BRANCH = 0x80028A00
ACTOR_LO = 0xE30                        # g_Actors 80060E30 off v0 = 0x80060000 (retail operand, as 801DB328)
TAIL_34 = bytes.fromhex('b8fb4390000000008ca0a3a2')   # 360 lbu v1, g_ActiveSide(v0) / nop / sb v1, g_Stage11Side(s5)
T3, A1 = 11, 5


def retail_dispatch2():
    """Retail 801DB2D4..801DB36B (the Robo-Z Gold stage body in extracted/USA/BUST2.BIN, archive row 241)."""
    import bag2_model_edit as M
    b = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    dbi = M.kids(M.entry(b, 241))[0]
    o = 12 + DISPATCH2 - 0x801DB1B8
    return dbi[o:o + DONE - DISPATCH2]


def dispatch2_words():
    """The current 35 words at 801DB2D4 (NEW CE code, 2026-11-15, section 1d): as dispatch2_v1_words, except that two
    Robo-Zs store -1 (both giants) instead of 1. Same registers in, exits DONE or the retail 3/4 tail 801DB360.
        types 3, 4 -> retail tail (g_ActiveSide); types other than 1..4 -> side 1 (retail)
        P1 a Robo-Z: side = P2 a Robo-Z ? -1 : 0
        P2 alone a Robo-Z: side 1;  VS otherwise: 1;  1P: Debug Stage Select 1, else g_ActiveSide == 0
    t2 == 1 after the type test (a0 is 1 or 2 there), so `bne a0, t2` is the VS test without a constant."""
    hi = lambda a: (a + 0x8000) >> 16
    lo = lambda a: a - (hi(a) << 16)
    assert hi(BRANCH) == hi(DEBUG_ROUTE)
    T4 = 12
    code, labels, fix = [], {}, []
    pc = lambda: DISPATCH2 + 4 * len(code)

    def br(op, rs, rt, label):
        fix.append((len(code), op, rs, rt, label)); code.append(0)

    def jd(label):
        fix.append((len(code), 'j', 0, 0, label)); code.append(0)

    code.append(_i(43, 29, 16, 0x58))                   # 2D4 sw    s0, 0x58(sp)        (retail word)
    code.append(_i(9, A0, T2, -1))                      # 2D8 addiu t2, a0, -1
    code.append(_i(11, T2, T2, 2))                      # 2DC sltiu t2, t2, 2           1P or VS
    code.append(_i(9, A0, T4, -3))                      # 2E0 addiu t4, a0, -3
    code.append(_i(11, T4, T4, 2))                      # 2E4 sltiu t4, t4, 2           practice / dance view
    br(5, T4, ZERO, 'tail34')                           # 2E8 bnez  t4, 801DB360        retail tail
    code.append(_i(15, ZERO, V0, 0x8006))               # 2EC lui   v0, 0x8006          (delay; the tail needs it)
    br(4, T2, ZERO, 'done')                             # 2F0 beqz  t2, done            other types: side 1
    code.append(_i(35, V0, V1, ACTOR_LO))               # 2F4 lw    v1, actor[0]        (delay)
    code.append(_i(35, V0, A1, ACTOR_LO + 8))           # 2F8 lw    a1, actor[1]
    code.append(_i(15, ZERO, T0, hi(BRANCH)))           # 2FC lui   t0, 0x8003
    code.append(_i(36, V1, T1, 4))                      # 300 lbu   t1, 4(v1)           P1's id
    code.append(_i(36, A1, T3, 4))                      # 304 lbu   t3, 4(a1)           P2's id
    code.append(_r(0, T1, T0, T1, 0, 0x21))             # 308 addu  t1, t1, t0
    code.append(_r(0, T3, T0, T3, 0, 0x21))             # 30C addu  t3, t3, t0
    code.append(_i(36, T1, T1, lo(BRANCH)))             # 310 lbu   t1, BRANCH(t1)
    code.append(_i(36, T3, T3, lo(BRANCH)))             # 314 lbu   t3, BRANCH(t3)
    code.append(_i(14, T1, T1, 11))                     # 318 xori  t1, t1, 11          0: P1 is a Robo-Z
    code.append(_i(14, T3, T3, 11))                     # 31C xori  t3, t3, 11          0: P2 is a Robo-Z
    br(5, T1, ZERO, 'p1_not')                           # 320 bnez  t1, p1_not
    code.append(_i(32, V0, V1, ACTIVE_SIDE_LO))         # 324 lb    v1, g_ActiveSide    (delay)
    code.append(_i(11, T3, T4, 1))                      # 328 sltiu t4, t3, 1           P2 a Robo-Z too
    code.append(_r(0, ZERO, T4, T4, 0, 0x23))           # 32C subu  t4, zero, t4        -1 both, 0 P1 alone
    jd('done')                                          # 330 j     done
    code.append(_i(40, S5, T4, SIDE_LO))                # 334 sb    t4, g_Stage11Side   (delay)
    labels['p1_not'] = pc()
    br(4, T3, ZERO, 'done')                             # 338 beqz  t3, done            P2 alone: side 1
    code.append(_i(36, T0, T0, lo(DEBUG_ROUTE)))        # 33C lbu   t0, g_CE_DebugRoute (delay)
    br(5, A0, T2, 'done')                               # 340 bne   a0, t2, done        VS: side 1
    code.append(_i(11, V1, T4, 1))                      # 344 sltiu t4, v1, 1           (delay) the CPU side (retail)
    code.append(_i(9, T0, T1, -3))                      # 348 addiu t1, t0, -3
    br(4, T1, ZERO, 'done')                             # 34C beqz  t1, done            Debug Stage Select: VS rule
    code.append(0)                                      # 350 nop
    jd('done')                                          # 354 j     done
    code.append(_i(40, S5, T4, SIDE_LO))                # 358 sb    t4, g_Stage11Side   (delay)
    code.append(0)                                      # 35C nop
    labels['done'], labels['tail34'] = DONE, DISPATCH2_END
    for k, op, rs, rt, label in fix:
        at = DISPATCH2 + 4 * k
        code[k] = _j(labels[label]) if op == 'j' else _b(op, rs, rt, at, labels[label])
    assert DISPATCH2 + 4 * len(code) == DISPATCH2_END, hex(DISPATCH2 + 4 * len(code))
    return b''.join(struct.pack('<I', x) for x in code)


def dispatch2_v1_words():
    """The 2026-11-14 35 words at 801DB2D4 (both Robo-Z: side 1); the guard's accepted earlier state."""
    hi = lambda a: (a + 0x8000) >> 16
    lo = lambda a: a - (hi(a) << 16)
    assert hi(BRANCH) == hi(DEBUG_ROUTE)
    code, labels, fix = [], {}, []
    pc = lambda: DISPATCH2 + 4 * len(code)

    def br(op, rs, rt, label):
        fix.append((len(code), op, rs, rt, label)); code.append(0)

    def jd(label):
        fix.append((len(code), 'j', 0, 0, label)); code.append(0)

    code.append(_i(43, 29, 16, 0x58))                   # 2D4 sw    s0, 0x58(sp)        (retail word, was a delay slot)
    code.append(_i(9, A0, T2, -1))                      # 2D8 addiu t2, a0, -1
    code.append(_i(11, T2, T2, 2))                      # 2DC sltiu t2, t2, 2           1P or VS
    br(4, T2, ZERO, 'types34')                          # 2E0 beqz  t2, types34
    code.append(_i(9, A0, T2, -3))                      # 2E4 addiu t2, a0, -3          (delay)
    code.append(_i(15, ZERO, V0, 0x8006))               # 2E8 lui   v0, 0x8006
    code.append(_i(35, V0, V1, ACTOR_LO))               # 2EC lw    v1, actor[0]
    code.append(_i(35, V0, A1, ACTOR_LO + 8))           # 2F0 lw    a1, actor[1]
    code.append(_i(15, ZERO, T0, hi(BRANCH)))           # 2F4 lui   t0, 0x8003
    code.append(_i(36, V1, T1, 4))                      # 2F8 lbu   t1, 4(v1)           P1's id
    code.append(_i(36, A1, T3, 4))                      # 2FC lbu   t3, 4(a1)           P2's id
    code.append(_r(0, T1, T0, T1, 0, 0x21))             # 300 addu  t1, t1, t0
    code.append(_r(0, T3, T0, T3, 0, 0x21))             # 304 addu  t3, t3, t0
    code.append(_i(36, T1, T1, lo(BRANCH)))             # 308 lbu   t1, BRANCH(t1)
    code.append(_i(36, T3, T3, lo(BRANCH)))             # 30C lbu   t3, BRANCH(t3)
    code.append(_i(14, T1, T1, 11))                     # 310 xori  t1, t1, 11          0: P1 is a Robo-Z
    code.append(_i(14, T3, T3, 11))                     # 314 xori  t3, t3, 11          0: P2 is a Robo-Z
    br(4, T3, ZERO, 'done')                             # 318 beqz  t3, done            P2 Robo-Z: side 1
    code.append(_i(9, ZERO, V0, 1))                     # 31C addiu v0, zero, 1         (delay)
    br(5, T1, ZERO, 'no_robo')                          # 320 bnez  t1, no_robo
    code.append(_i(9, ZERO, T1, 3))                     # 324 addiu t1, zero, 3         (delay; no_robo's constant)
    jd('done')                                          # 328 j     done
    code.append(_i(40, S5, ZERO, SIDE_LO))              # 32C sb    zero, g_Stage11Side (delay) P1 Robo-Z: side 0
    labels['no_robo'] = pc()
    br(5, A0, V0, 'done')                               # 330 bne   a0, v0, done        VS: side 1
    code.append(_i(36, T0, T0, lo(DEBUG_ROUTE)))        # 334 lbu   t0, g_CE_DebugRoute (delay)
    code.append(_i(15, ZERO, V0, 0x8006))               # 338 lui   v0, 0x8006
    code.append(_i(32, V0, V1, ACTIVE_SIDE_LO))         # 33C lb    v1, g_ActiveSide
    code.append(0)                                      # 340 nop                       (load delay)
    br(4, T0, T1, 'done')                               # 344 beq   t0, t1, done        Debug Stage Select: VS rule
    code.append(_i(11, V1, T2, 1))                      # 348 sltiu t2, v1, 1           (delay) the CPU side (retail)
    jd('done')                                          # 34C j     done
    code.append(_i(40, S5, T2, SIDE_LO))                # 350 sb    t2, g_Stage11Side   (delay)
    labels['types34'] = pc()
    code.append(_i(11, T2, T2, 2))                      # 354 sltiu t2, t2, 2           types 3, 4
    br(4, T2, ZERO, 'done')                             # 358 beqz  t2, done
    code.append(_i(15, ZERO, V0, 0x8006))               # 35C lui   v0, 0x8006          (delay) -> retail tail 360
    labels['done'] = DONE
    for k, op, rs, rt, label in fix:
        at = DISPATCH2 + 4 * k
        code[k] = _j(labels[label]) if op == 'j' else _b(op, rs, rt, at, labels[label])
    assert DISPATCH2 + 4 * len(code) == DISPATCH2_END, hex(DISPATCH2 + 4 * len(code))
    return b''.join(struct.pack('<I', x) for x in code)


def stage11_edits(p):
    """The current dispatch at 801DB2D4: retail, or retail with the 2026-11-13 debug edit, becomes dispatch2."""
    have = p.get(STAGE11, DISPATCH2, DONE - DISPATCH2)
    retail = retail_dispatch2()
    new = dispatch2_words() + TAIL_34
    if have == new:
        return
    o = DISPATCH - DISPATCH2
    debug = retail[:o] + dispatch_words() + retail[o + len(RETAIL):]
    assert retail[o:o + len(RETAIL)] == RETAIL and retail[-12:] == TAIL_34
    assert have in (retail, debug, dispatch2_v1_words() + TAIL_34), \
        f'{STAGE11} {DISPATCH2:08X}: not the retail, 2026-11-13 or 2026-11-14 stage-11 dispatch'
    p.put(STAGE11, DISPATCH2, dispatch2_words(), 'Robo-Z Gold stage INIT: a Robo-Z side (BRANCH[id] == 11: Robo-Z '
          'Gold or a template-11 roster Robo-Z) is the giant in 1P and VS, two Robo-Zs side -1 (both giants); '
          'otherwise retail, Debug Stage Select by the VS rule (NEW CE, robo1_studio.py)', True)


# ---------------------------------------------------------------------------------------------------------------
# 2. Clip_RootOffset 800128CC: tiny dancers' root motion on Robo-Z (1G)'s stage
#
# BAG1 80015EC4 divides a human dancer's animated root offset by 8 on stage 11 (the tiny dancers on the rooftops).
# BAG2's twin (Confirmed: Main Executable 800128CC..800129DB) does the same for its own stage 11 only:
#     stage byte 0 == 11 and actor +7 == 0  ->  offset >> 3 (as (v << 16) >> 0x13)
# Robo-Z (1G)'s stage runs on host stage 0 (byte 0 is 0), so the executable needs his rule: on his stage
# (g_AddedStageTrack 80052684 == 198) the stage code keeps u8 flags indexed by actor +5 at ROBO_TINY
# (robo1_stage.TINY, written every frame by Robo1Stage_Frame) and the offset is divided for a flagged actor.
# The routine is rewritten in place (same entry, same end 800129DB): the frame clamp keeps its arithmetic and its
# two-instruction mflo gap, its unreachable divide-by-zero trap (v1 >= 2 there) and the duplicated tail call are
# dropped, and the three offset stores are computed with lh/sra (== the retail lhu/sll/sra pairs: the stored value
# is the signed halfword >> 1, and (x << 16) >> 0x13 == x >> 3 for that 16-bit x). Retail results are unchanged on
# every other stage and on stage 11 (tools/test_robo1_studio.py runs both versions).
ROOT_FN, ROOT_END = 0x800128CC, 0x800129DC
ROOT_EDIT = 0x800128F8                  # first changed word (the load-delay nop after lw a0, clip)
ADDED_TRACK = 0x80052684                # g_AddedStageTrack (a vacated table slot: native_tables.EXCLUDE)
STAGE_PTR = 0x8008A2C8                  # g_StageObject pointer (retail operand lui 0x8009 / -0x5D38)
ROBO_TRACK = 198


def root_retail():
    """Retail 800128F8..800129DB (extracted/USA/SLUS_011.59), the guard of the rewrite."""
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    o = ROOT_EDIT - 0x80010000 + 0x800
    return exe[o:o + ROOT_END - ROOT_EDIT]


def root_words(tiny):
    """The rewritten 800128F8..800129DB (57 words, nop-padded). tiny: the address of the stage's u8[4] flags."""
    V0, V1, A0, A1, A2, A3, T0, T1, T2, T3, T4, S0, S1, SP, RA = 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 16, 17, 29, 31
    code, labels, fix = [], {}, []
    pc = lambda: ROOT_EDIT + 4 * len(code)

    def emit(w):
        code.append(w)

    def br(op, rs, rt, label):
        fix.append((len(code), op, rs, rt, label)); code.append(0)

    def lo(a):
        return a - (((a + 0x8000) >> 16) << 16)

    def hi(a):
        return (a + 0x8000) >> 16

    emit(_i(35, SP, A3, 0x30))                  # 8F8 lw    a3, 0x30(sp)      (fills the load delay)
    emit(_i(36, A0, V1, 6))                     # 8FC lbu   v1, 6(a0)         clip frame count
    emit(_i(12, A1, A1, 0xFFFF))                # 900 andi  a1, a1, 0xffff
    emit(_i(11, V1, V0, 2))                     # 904 sltiu v0, v1, 2
    br(5, V0, 0, 'call')                        # 908 bnez  v0, call
    emit(_i(9, S0, A0, 0x830))                  # 90C addiu a0, s0, 0x830     (delay; both paths)
    emit(_r(0, A3, V1, A3, 0, 0x21))            # 910 addu  a3, a3, v1
    emit(_i(9, A3, A3, -1))                     # 914 addiu a3, a3, -1
    emit(_r(0, A3, V1, 0, 0, 0x1B))             # 918 divu  a3, v1
    emit(_r(0, 0, 0, A3, 0, 0x12))              # 91C mflo  a3
    emit(0); emit(0)                            # 920 two nops before mult (HI/LO hazard)
    emit(_r(0, A3, V1, 0, 0, 0x18))             # 928 mult  a3, v1
    emit(_r(0, 0, 0, A3, 0, 0x12))              # 92C mflo  a3
    labels['call'] = pc()
    emit(3 << 26 | (0x800126B8 >> 2) & 0x3FFFFFF)   # 930 jal 800126B8
    emit(0)                                     # 934 nop
    emit(_i(33, S0, V0, 0xC1C))                 # lh v0, 0xC1C(s0)
    emit(_i(33, S0, A0, 0xC1E))                 # lh a0, 0xC1E(s0)
    emit(_i(33, S0, V1, 0xC20))                 # lh v1, 0xC20(s0)
    emit(_r(0, 0, V0, V0, 1, 3))                # sra v0, v0, 1
    emit(_r(0, 0, A0, A0, 1, 3))                # sra a0, a0, 1
    emit(_r(0, 0, V1, V1, 1, 3))                # sra v1, v1, 1
    emit(_i(43, S1, V0, 0)); emit(_i(43, S1, A0, 4)); emit(_i(43, S1, V1, 8))
    emit(_i(15, 0, T0, hi(STAGE_PTR)))          # lui t0, 0x8009
    emit(_i(35, T0, T0, lo(STAGE_PTR)))         # lw  t0, -0x5D38(t0)    g_StageObject
    emit(_i(9, 0, T2, 11))                      # addiu t2, zero, 11
    emit(_i(36, T0, T0, 0))                     # lbu t0, 0(t0)          stage id
    emit(_i(15, 0, T1, hi(ADDED_TRACK)))        # lui t1, %hi(g_AddedStageTrack)    (fills the load delay)
    br(5, T0, T2, 'not11')                      # bne t0, t2, not11
    emit(_i(36, T1, T1, lo(ADDED_TRACK)))       # lbu t1, %lo(g_AddedStageTrack)(t1)   (delay)
    emit(_i(36, S0, T3, 7))                     # lbu t3, 7(s0)          stage 11: a human (+7 == 0) is tiny
    br(4, 0, 0, 'test')                         # b test
    emit(_i(11, T3, T3, 1))                     # sltiu t3, t3, 1        (delay)
    labels['not11'] = pc()
    emit(_i(9, 0, T2, ROBO_TRACK))              # addiu t2, zero, 198
    br(5, T1, T2, 'exit')                       # bne t1, t2, exit       not his stage
    emit(_i(36, S0, T3, 5))                     # lbu t3, 5(s0)          (delay) actor +5
    emit(_i(15, 0, T4, hi(tiny)))               # lui  t4, %hi(ROBO_TINY)
    emit(_r(0, T4, T3, T4, 0, 0x21))            # addu t4, t4, t3
    emit(_i(36, T4, T3, lo(tiny)))              # lbu  t3, %lo(ROBO_TINY)(t4)
    emit(0)                                     # nop (load delay)
    labels['test'] = pc()
    br(4, T3, 0, 'exit')                        # beqz t3, exit
    emit(_r(0, 0, V0, V0, 3, 3))                # sra v0, v0, 3          (delay)
    emit(_r(0, 0, A0, A0, 3, 3))                # sra a0, a0, 3
    emit(_r(0, 0, V1, V1, 3, 3))                # sra v1, v1, 3
    emit(_i(43, S1, V0, 0)); emit(_i(43, S1, A0, 4)); emit(_i(43, S1, V1, 8))
    labels['exit'] = pc()
    emit(_i(35, SP, RA, 0x18)); emit(_i(35, SP, S1, 0x14)); emit(_i(35, SP, S0, 0x10))
    emit(_r(0, RA, 0, 0, 0, 8))                 # jr ra
    emit(_i(9, SP, SP, 0x20))                   # addiu sp, sp, 0x20     (delay)
    for k, op, rs, rt, label in fix:
        code[k] = _b(op, rs, rt, ROOT_EDIT + 4 * k, labels[label])
    n = (ROOT_END - ROOT_EDIT) // 4
    assert len(code) <= n, len(code)
    code += [0] * (n - len(code))
    return b''.join(struct.pack('<I', w) for w in code)


def root_motion_edits(p):
    import robo1_stage
    new = root_words(robo1_stage.TINY)
    have = p.get(MAIN, ROOT_EDIT, len(new))
    if have == new:
        return
    assert have == root_retail(), f'{MAIN} {ROOT_EDIT:08X}: not the retail Clip_RootOffset'
    p.put(MAIN, ROOT_EDIT, new, 'Clip_RootOffset: on Robo-Z (1G)\'s stage (track 198) a tiny dancer\'s root offset '
          'is divided by 8, as BAG2 does on its stage 11 (NEW CE, robo1_studio.py)', True)


# ---------------------------------------------------------------------------------------------------------------
# 3. Song entries (XA track 198)
# track: (version, sectors, old duration, new duration, old level, new level, chart end)
SONG_TRACKS = {198: ('USA', 2479, 1, 133, 165, None, 818 + 6768)}
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t


def song_edits(p, level=None):
    for track, (version, sectors, old_d, new_d, old_l, new_l, end) in SONG_TRACKS.items():
        new_l = level if level is not None else new_l
        assert new_d == math.ceil(sectors / 18.75) and new_d * 60 > end, 'XA must outlast his chart'
        have = struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0]
        if have != new_d:
            assert have == old_d, f'track {track} duration is {have}, not {old_d}: in use'
            p.put(MAIN, DURATION(track), struct.pack('<H', new_d),
                  f'XA track {track} (Robo-Z (BAG1), {version}) lasts {new_d} s', False)
        if new_l is None:
            continue
        have = p.get(MAIN, LEVEL(track), 1)[0]
        if have != new_l:
            assert have == old_l, f'track {track} level is {have}, not {old_l}'
            p.put(MAIN, LEVEL(track), bytes([new_l]), f'XA track {track} (Robo-Z (BAG1), {version}) level {new_l}',
                  False)


# 1c. The rider view on BAG2's own stage (NEW CE, 2026-11-15; tools/stage11_view.py). Every attack/effect kind-11 test
# now reads the kind from stage object +3 and its stage scale from +6, which the loader leaves 0; this stage's INIT sets
# +3 = 11 and +6 = +4 so every retail result here is unchanged. Room: the INIT's 15-byte clear 801DB3FC..801DB47B
# (a fresh `lui` before each `sb`, 32 words) needs one `lui` (16 words); the 5 new words and 10 nops follow. v1 keeps
# 0x801F0000 for the retail `sw zero, 0x801EA088` in the delay slot at 801DB488; s2 = 0x80090000 since 801DB370
# (the retail g_StageObject read at 801DB48C uses it too, so the relink treats the new read alike).
CLEAR, CLEAR_END = 0x801DB3FC, 0x801DB47C
CLEAR_RETAIL = bytes.fromhex(
    '1f80023ca4e6c4961f80033c50a040a01f80023c51a060a01f80033c52a040a01f80023c53a060a01f80033c55a040a0'
    '1f80023c56a060a01f80033c57a040a01f80023c58a060a01f80033c54a040a01f80023c5ba060a01f80033c5ca040a0'
    '1f80023c5da060a01f80033c59a040a01f80023c5aa060a01f80033c60a040a0')
CLEAR_OFFSETS = (0xA050, 0xA051, 0xA052, 0xA053, 0xA055, 0xA056, 0xA057, 0xA058, 0xA054, 0xA05B, 0xA05C, 0xA05D,
                 0xA059, 0xA05A, 0xA060)


def view_v1_words():
    """The 2026-11-15 (first) block: rider view only; the guard's accepted earlier state."""
    import stage11_view as V
    T4, T5, T6, S2 = 12, 13, 14, 18
    w = [_i(15, ZERO, V1, 0x801F), struct.unpack('<I', CLEAR_RETAIL[4:8])[0]]   # lui v1 / retail lhu a0, g_GameType
    w += [_i(40, V1, ZERO, off - 0x10000) for off in CLEAR_OFFSETS]             # sb zero, 0x801Exxxx(v1)
    w += [_i(35, S2, T4, -0x5D38),                      # lw    t4, g_StageObject
          _i(9, ZERO, T5, 11),                          # addiu t5, zero, 11
          _i(33, T4, T6, 4),                            # lh    t6, 4(t4)   stage scale
          _i(40, T4, T5, V.KIND_VIEW),                  # sb    t5, 3(t4)   rider view: kind 11
          _i(41, T4, T6, V.SCALE_VIEW)]                 # sh    t6, 6(t4)   rider view: the stage's own scale
    n = (CLEAR_END - CLEAR) // 4
    assert len(w) <= n
    return b''.join(struct.pack('<I', x) for x in w + [0] * (n - len(w)))


# 1d. Two giants on BAG2's stage (NEW CE, 2026-11-15; user: "Perhaps in 2nd groove stage, both can be giant", then "why
# was the giant attempts backed out? they should be pushed to candidate"). Two Robo-Zs store g_Stage11Side = -1
# (dispatch2_words). The stage keeps kind 11 (an attempt with Comet's kind 2 ran into nine kind-indexed engine tables, a
# camera tuned for normal-size dancers and kind-2 shadow / ground constants: notes/robo_giant_20261114/STAGE11_BOTH.md).
# With -1 every "rider" test is false or never matches (rider = side ^ 1 = -2; STAGE11_SIDE.md, per site), the attack
# and effect sites see rider view +3 = 0 (normal sizes), and the stage overlay is handled here:
#   - INIT (view_words): side -1 -> view 0, then the retail types-3/4 helicopter hide (nodes 0, 5, 1);
#   - placement (place_words): no helicopter controller (801DC22C would index actor[-1]), both dancers on the giant
#     matrix (identity, y -0x1B8) at x -BOTH_X (P1) / +BOTH_X (P2);
#   - light presets, the giant effect 801DBB2C and the footsteps pick side 0's actor for -1 (STAGE11_SIDE.md: safe).
# Six executable tests compare a dancer's side with g_Stage11Side to choose the GIANT arm: Actor_BindData's stage-scale
# shrink 800290F8 and height 80029448, the attack camera target 800165C0, the solo shots 800174A4, the result framing
# 80015640 and the Fever shots 80015890. Each `lb rS, g_Stage11Side` becomes `j` to a thunk that loads it and, for -1,
# substitutes the compared side, so both dancers take the giant arm (EXE_SITES; the word after the site, which runs in
# the jump's delay slot, never reads rS). All six sit inside kind-11 branches, where this overlay is loaded, so the
# thunks live here: in the INIT's light-table mirror (801DB58C..801DB79F, side 0 only), rewritten as a three-call swap
# loop (mirror_words), which frees the room.
BOTH_X = 1100
# site: (rS, rB, the register holding the compared side when the thunk runs)
EXE_SITES = {0x800290F8: ('a0', 'v0', 'v1'), 0x80029448: ('a0', 'v0', 'v1'), 0x800165C0: ('v1', 'v0', 'a0'),
             0x800174A4: ('v1', 'v0', 's3'), 0x80015640: ('v1', 'v0', 'a0'), 0x80015890: ('a1', 'a0', 'v0')}
REG = {'zero': 0, 'v0': 2, 'v1': 3, 'a0': 4, 'a1': 5, 'a2': 6, 'a3': 7, 't0': 8, 't1': 9, 's3': 19}
MIRROR, MIRROR_END = 0x801DB58C, 0x801DB7A0   # INIT, side 0 only: swap the light blocks
INIT_EPILOGUE = 0x801DB7A0                    # retail continuation: move v0, s3 / epilogue
MIRROR_SWAPS = ((0x801E6340, 0x801E6344, 1), (0x801E6368, 0x801E6388, 8), (0x801E63C0, 0x801E63D8, 6))
THUNK_WORDS = 7                               # 2026-11-17 (8 before: thunk_words_v1)


def mirror_core():
    """The swap (NEW CE): swap(a, b, n words) three times through a local loop (jal; the INIT saved ra at entry)."""
    T9, A0, A1, A2, T0, T1, RA = 25, 4, 5, 6, 8, 9, 31
    sub = MIRROR + 4 * (1 + 4 * len(MIRROR_SWAPS) + 2)
    code = [_i(15, ZERO, T9, 0x801E)]
    for a, b, n in MIRROR_SWAPS:
        code += [_i(9, T9, A0, a & 0xFFFF), _i(9, T9, A1, b & 0xFFFF), 3 << 26 | (sub >> 2) & 0x3FFFFFF,
                 _i(9, ZERO, A2, n)]                    # (delay) a2 = n
    code += [_j(INIT_EPILOGUE), 0]
    assert MIRROR + 4 * len(code) == sub
    code += [_i(35, A0, T0, 0), _i(35, A1, T1, 0), _i(9, A2, A2, -1), _i(43, A0, T1, 0), _i(43, A1, T0, 0),
             _i(9, A0, A0, 4), _b(5, A2, ZERO, sub + 24, sub), _i(9, A1, A1, 4),
             _r(0, RA, 0, 0, 0, 8), 0]                  # jr ra / nop
    return code


def thunk_address(site, words=None):
    return MIRROR + 4 * (len(mirror_core()) + (words or THUNK_WORDS) * sorted(EXE_SITES).index(site))


def mirror_end():
    """First free word after the thunks (stage11_two_giants.REGION_B starts here)."""
    return MIRROR + 4 * (len(mirror_core()) + THUNK_WORDS * len(EXE_SITES))


def mirror_words_v1():
    """The 2026-11-15 light mirror + 8-word thunks (canonical Studio before this plan)."""
    code = list(mirror_core())
    for site in sorted(EXE_SITES):
        code += thunk_words_v1(site)
    n = (MIRROR_END - MIRROR) // 4
    return b''.join(struct.pack('<I', x) for x in code + [0] * (n - len(code)))


def thunk_words(site):
    """7 words (2026-11-17, was 8 with two jumps back; the words freed go to stage11_two_giants)."""
    rs, rb, slot = (REG[x] for x in EXE_SITES[site])
    back = site + 8
    return [_i(32, rb, rs, SIDE_LO), 0,                 # lb   rS, g_Stage11Side(rB) / load delay
            _i(1, rs, 1, 2), 0,                         # bgez rS, +2 (one giant: keep it) / nop
            _r(0, slot, ZERO, rs, 0, 0x25),             # or   rS, slot, zero   (two giants: this dancer's side)
            _j(back), 0]                                # j    back / nop


def thunk_words_v1(site):
    """The 2026-11-15 8-word thunk (in canonical Studio until this plan is applied)."""
    rs, rb, slot = (REG[x] for x in EXE_SITES[site])
    back = site + 8
    return [_i(32, rb, rs, SIDE_LO), 0, _i(1, rs, 0, 3), 0, _j(back), 0, _j(back), _r(0, slot, ZERO, rs, 0, 0x25)]


def mirror_words():
    code = list(mirror_core())
    for site in sorted(EXE_SITES):
        assert MIRROR + 4 * len(code) == thunk_address(site)
        code += thunk_words(site)
    n = (MIRROR_END - MIRROR) // 4
    assert len(code) <= n, len(code)
    return b''.join(struct.pack('<I', x) for x in code + [0] * (n - len(code)))


def view_words():
    """801DB3FC..801DB4C7 rewritten as one block (NEW CE): the clear as word stores, the rider view (as view_v1_words),
    for two giants (side -1) rider view 0, then the retail types-3/4 test and helicopter hide (two giants take the
    hide). v1 stays 0x801F0000 up to the retail delay-slot store of 801EA088."""
    import stage11_view as V
    T4, T5, T6, T7, S2 = 12, 13, 14, 15, 18
    code, labels, fix = [], {}, []
    pc = lambda: INIT_BLOCK + 4 * len(code)

    def br(op, rs, rt, label):
        fix.append((len(code), op, rs, rt, label)); code.append(0)

    code += [_i(15, ZERO, V1, 0x801F), struct.unpack('<I', CLEAR_RETAIL[4:8])[0],   # lui v1 / retail lhu a0, GameType
             _i(43, V1, ZERO, -0x5FB0), _i(43, V1, ZERO, -0x5FAC), _i(43, V1, ZERO, -0x5FA8),   # 801EA050..5B = 0
             _i(41, V1, ZERO, -0x5FA4), _i(40, V1, ZERO, -0x5FA0)]                              # 5C..5D, 60 = 0
    code += [_i(35, S2, T4, -0x5D38),                   # lw    t4, g_StageObject
             _i(32, V1, T7, SIDE_LO),                   # lb    t7, g_Stage11Side(v1)
             _i(33, T4, T6, 4),                         # lh    t6, 4(t4)   stage scale
             _i(9, ZERO, T5, 11),                       # addiu t5, zero, 11
             _i(41, T4, T6, V.SCALE_VIEW)]              # sh    t6, 6(t4)   rider view: the stage's own scale
    fix.append((len(code), 'bgez', T7, 0, 'single')); code.append(0)
    code.append(_i(40, T4, T5, V.KIND_VIEW))            # sb    t5, 3(t4)   (delay) rider view: kind 11
    code.append(_i(40, T4, ZERO, V.KIND_VIEW))          # two giants: sb zero, 3(t4)   no rider
    br(4, ZERO, ZERO, 'hide')                           # b     hide
    code.append(_i(43, V1, ZERO, -0x5F78))              # (delay) sw zero, 801EA088 (retail)
    labels['single'] = pc()
    code += [_i(9, A0, A0, -3), _i(11, A0, A0, 2)]      # retail types-3/4 test
    br(4, A0, ZERO, 'after')
    code.append(_i(43, V1, ZERO, -0x5F78))              # (delay) sw zero, 801EA088 (retail)
    labels['hide'] = pc()
    code += [_i(35, S2, V0, -0x5D38), 0, _i(35, V0, V1, 0x14), 0,      # the retail hide, one stage-object read
             _i(40, V1, ZERO, 0), _i(40, V1, ZERO, 5), _i(40, V1, ZERO, 1)]
    labels['after'] = INIT_BLOCK_END
    for k, op, rs, rt, label in fix:
        at = INIT_BLOCK + 4 * k
        if op == 'bgez':
            code[k] = _i(1, rs, 1, (labels[label] - at - 4) >> 2)
        else:
            code[k] = _b(op, rs, rt, at, labels[label])
    n = (INIT_BLOCK_END - INIT_BLOCK) // 4
    assert len(code) <= n, len(code)
    return b''.join(struct.pack('<I', x) for x in code + [0] * (n - len(code)))


INIT_BLOCK, INIT_BLOCK_END = CLEAR, 0x801DB4C8   # the clear, the types-3/4 test and the helicopter hide
INIT_TAIL = 0x801DB47C                          # retail types-3/4 test + helicopter hide, 801DB47C..801DB4C7


def stage11_view_edits(p):
    import stage11_two_giants as two
    have = p.get(STAGE11, INIT_BLOCK, INIT_BLOCK_END - INIT_BLOCK)
    new = view_words()
    used = two.VIEW_TAIL - INIT_BLOCK                 # 2026-11-17: the zero tail belongs to stage11_two_giants
    if have[:used] == new[:used] and not any(new[used:]):
        return
    tail = stage11_body()[INIT_TAIL - 0x801DB1B8:INIT_BLOCK_END - 0x801DB1B8]
    assert have in (CLEAR_RETAIL + tail, view_v1_words() + tail), \
        f'{STAGE11} {INIT_BLOCK:08X}: not the retail INIT clear / hide or the 2026-11-15 view'
    p.put(STAGE11, INIT_BLOCK, new, 'Robo-Z Gold stage INIT: the clear, the stage object rider view +3 = 11, +6 = +4; '
          'two giants: view 0, helicopter hidden (NEW CE, robo1_studio.py 1c/1d)', True)


def both_giant_edits(p):
    """The light mirror with the thunks (Robo-Z Gold) and the six executable jumps (Main Executable)."""
    have = p.get(STAGE11, MIRROR, MIRROR_END - MIRROR)
    new = mirror_words()
    used = mirror_end() - MIRROR                      # 2026-11-17: the zero tail belongs to stage11_two_giants
    if have[:used] != new[:used]:
        o = MIRROR - 0x801DB1B8
        assert have in (stage11_body()[o:o + MIRROR_END - MIRROR], mirror_words_v1()), \
            f'{STAGE11} {MIRROR:08X}: not the retail mirror or the 2026-11-15 thunks'
        p.put(STAGE11, MIRROR, new, 'Robo-Z Gold stage INIT: the light mirror as a swap loop; thunks for two giants '
              '(NEW CE, robo1_studio.py 1d)', True)
    exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    for site, (rs, rb, _) in EXE_SITES.items():
        retail = struct.unpack_from('<I', exe, site - 0x8000F800)[0]
        assert retail == _i(32, REG[rb], REG[rs], SIDE_LO), hex(site)
        jump = _j(thunk_address(site))
        have = struct.unpack('<I', p.get(MAIN, site, 4))[0]
        if have == jump:
            continue
        assert have in (retail, _j(thunk_address(site, 8))), f'{MAIN} {site:08X}: not the retail g_Stage11Side read'
        p.put(MAIN, site, struct.pack('<I', jump), 'stage 11, two giants: g_Stage11Side -1 takes the giant arm '
              '(thunk in the Robo-Z Gold stage overlay, NEW CE robo1_studio.py 1d)', True)


PLACE, PLACE_END = 0x801DB7CC, 0x801DB990
HELI_UPDATE, SET_BASE = 0x801DC22C, 0x8002B63C


def stage11_body():
    import bag2_model_edit as M
    b = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    return M.kids(M.entry(b, 241))[0][12:]


def place_retail():
    o = PLACE - 0x801DB1B8
    return stage11_body()[o:o + PLACE_END - PLACE]


def place_words():
    """Stage11_Place 801DB7CC rewritten in place (NEW CE; retail in STAGE11_SIDE.md). Retail behaviour for side 0 / 1;
    side -1: no helicopter controller and both dancers on the giant matrix, at x -BOTH_X (P1) and +BOTH_X (P2).
    Room: the identity copies are written as constants (80052000 is identity) and the types-3/4 tail is shortened."""
    S0, S1, A2, T9, SP, RA = 16, 17, 6, 25, 29, 31
    retail = place_retail()
    rw = lambda a: struct.unpack_from('<I', retail, a - PLACE)[0]
    code, labels, fix = [], {}, []
    pc = lambda: PLACE + 4 * len(code)

    def br(op, rs, rt, label):
        fix.append((len(code), op, rs, rt, label)); code.append(0)

    def jl(label):
        fix.append((len(code), 'j', 0, 0, label)); code.append(0)

    jal = lambda a: 3 << 26 | (a >> 2) & 0x3FFFFFF
    code += [_i(9, SP, SP, -0x60), _i(43, SP, S0, 0x50), _i(15, ZERO, S0, 0x8006),
             _i(37, S0, V0, -0x195C),                   # lhu   v0, g_GameType(s0)
             _i(43, SP, S1, 0x54), _r(0, A0, ZERO, S1, 0, 0x21),
             _i(15, ZERO, T9, 0x801F), _i(32, T9, T9, SIDE_LO),   # t9 = g_Stage11Side
             _i(9, V0, V0, -3), _i(11, V0, V0, 2)]
    br(5, V0, ZERO, 'noheli')                           # practice / dance view: no helicopter (retail)
    code.append(_i(43, SP, RA, 0x58))
    fix.append((len(code), 'bltz', T9, 0, 'noheli')); code.append(0)   # two giants: no helicopter (NEW)
    code += [0, jal(HELI_UPDATE), 0]
    labels['noheli'] = pc()
    code.append(_i(9, ZERO, T0, 0x1000))                # the identity matrix at sp+0x30 (the helicopter arm fills all
    for off, reg in ((0, T0), (4, ZERO), (8, T0), (0xC, ZERO), (0x10, T0), (0x14, ZERO), (0x1C, ZERO)):  # of sp+0x10)
        code.append(_i(43, SP, reg, 0x30 + off))        # (+0x18, ty, is written by every path that uses it)
    code += [_i(37, S0, V1, -0x195C), _i(15, ZERO, A2, 0x801F), _i(9, V1, V1, -1), _i(11, V1, V1, 2)]
    br(4, V1, ZERO, 'types34')
    code.append(_i(32, A2, A2, SIDE_LO))                # (delay) a2 = g_Stage11Side
    code.append(_i(9, ZERO, V0, -0x1B8))
    fix.append((len(code), 'bltz', A2, 0, 'both')); code.append(0)
    code.append(_i(43, SP, V0, 0x48))                   # (delay) the giant matrix y (retail 801DB8D4)
    remap = {}
    for a in list(range(0x801DB874, 0x801DB8D0, 4)) + list(range(0x801DB8D8, 0x801DB948, 4)):
        remap[a] = pc()
        code.append(rw(a))
    labels['both'] = pc()
    # 2026-11-17 (stage11_two_giants): base matrix x 0 for both giants, each seated in its own position fields
    # (was: base matrix x -/+BOTH_X). The arm ends with `j epi`, fixed below like the other jumps.
    import stage11_two_giants as two
    seat = two.seat_words(pc(), SET_BASE, PLACE)
    code += list(struct.unpack(f'<{len(seat) // 4}I', seat))
    fix.append((len(code) - 2, 'j', 0, 0, 'epi'))
    labels['types34'] = pc()
    code += [_i(9, ZERO, V1, -0x1B8), _i(43, SP, V1, 0x48),   # retail: the same identity at sp+0x10
             _r(0, ZERO, A2, A0, 0, 0x2B),               # sltu  a0, zero, a2   (side != 0)
             jal(SET_BASE), _i(9, SP, A1, 0x30)]
    labels['epi'] = pc()
    remap[0x801DB97C] = pc()
    for a in range(0x801DB97C, PLACE_END, 4):
        code.append(rw(a))
    for k, op, rs, rt, label in fix:
        at = PLACE + 4 * k
        if op == 'j':
            code[k] = _j(labels[label])
        elif op == 'bltz':
            code[k] = _i(1, rs, 0, (labels[label] - at - 4) >> 2)
        else:
            code[k] = _b(op, rs, rt, at, labels[label])
    for a, new in list(remap.items()):                  # relocate the moved helicopter arm's internal branches / jumps
        k = (new - PLACE) // 4
        w = code[k]
        op = w >> 26
        if op == 2:
            t = (w & 0x3FFFFFF) << 2 | 0x80000000
            if PLACE <= t < PLACE_END:
                code[k] = _j(remap[t])
        elif op in (4, 5):
            off = w & 0xFFFF
            t = a + 4 + 4 * (off - 0x10000 if off & 0x8000 else off)
            if PLACE <= t < PLACE_END:
                code[k] = _b(op, (w >> 21) & 31, (w >> 16) & 31, new, remap[t])
    assert len(code) * 4 <= PLACE_END - PLACE, len(code)
    code += [0] * ((PLACE_END - PLACE) // 4 - len(code))
    return b''.join(struct.pack('<I', x) for x in code)


PLACE_V1_SHA256 = '54173bb3853c772a77bc0b974047343b0675a1755c97078d11683f3722eae22f'   # 2026-11-15 (x -/+1100)


def place_edits(p):
    have = p.get(STAGE11, PLACE, PLACE_END - PLACE)
    new = place_words()
    if have == new:
        return
    import hashlib
    assert have == place_retail() or hashlib.sha256(have).hexdigest() == PLACE_V1_SHA256, \
        f'{STAGE11} {PLACE:08X}: not the retail Stage11_Place or its 2026-11-15 rewrite'
    p.put(STAGE11, PLACE, new, 'Robo-Z Gold stage placement: two giants (side -1) stand side by side, no helicopter '
          '(NEW CE, robo1_studio.py 1d)', True)


def hamm_burger_edits(p):
    """Hamm's burger (decomp/hamm/hamm_burger.c) recompiled with decomp/ports/port_rider.h (NEW CE 2026-11-15: a rider /
    tiny Hamm's burger at BAG1 stage 11's size): tools/hamm_burger.py's code and hooks, through this plan so --offline
    stages them like every edit here (hamm_burger.py --apply remains the canonical installer)."""
    import hamm_burger as hb
    for name, base in hb.PROGRAMS.items():
        comp = next((c for c in p.m['components'] if c['name'] == name), None)
        if comp is None:
            continue
        original_init = Path(comp['baseline']).read_bytes()[hb.INIT:hb.INIT + 8]
        writes, _ = hb.build(base, original_init)
        for address, new in writes.items():
            p.put(name, address, new, "Hamm's burger with the BAG1 stage-11 rider size (port_rider.h, "
                  'NEW CE 2026-11-15; hamm_burger.py)', True)


def frida_fx_edits(p):
    """Frida's installed wolf (tools/frida_fx.py reflect=True, as tools/frida_reflect.py installs it) with the rider
    size (NEW CE 2026-11-15, port_rider.h in asm), through this plan."""
    import frida_reflect as fr
    for name, base in fr.PROGRAMS.items():
        if not any(c['name'] == name for c in p.m['components']):
            continue
        patch, _ = fr.writes(base)
        for off, new in sorted(patch.items()):
            p.put(name, base + off, new, "Frida's wolf with the stage-11 rider size (port_rider.h; frida_fx.py "
                  'reflect build, NEW CE 2026-11-15)', True)


def make(level=None):
    import hamm_studio as hs
    import stage11_view
    p = hs.Plan()
    stage11_edits(p)
    stage11_view_edits(p)
    place_edits(p)
    both_giant_edits(p)
    import stage11_two_giants
    stage11_two_giants.edits(p)            # 2026-11-17: seats, travel box, footsteps and puff for both giants
    stage11_view.edits(p)
    hamm_burger_edits(p)
    frida_fx_edits(p)
    root_motion_edits(p)
    song_edits(p, level)
    return p


def merged(changes):
    """Non-overlapping runs of a component's planned changes: each byte's first old and last new value (2026-11-17)."""
    old, new = {}, {}
    for c in changes:
        a = int(c['address'], 16)
        for i, (o, n) in enumerate(zip(bytes.fromhex(c['old']), bytes.fromhex(c['new']))):
            old.setdefault(a + i, o)
            new[a + i] = n
    runs, keys = [], sorted(new)
    for a in keys:
        if runs and runs[-1][0] + len(runs[-1][1]) == a:
            runs[-1][1].append(new[a]); runs[-1][2].append(old[a])
        else:
            runs.append((a, bytearray([new[a]]), bytearray([old[a]])))
    return [dict(address=f'{a:08X}', old=bytes(o).hex(), new=bytes(n).hex(), disassemble=True)
            for a, n, o in runs if bytes(n) != bytes(o)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true', help="write into this checkout's patches/ghidra/edits.json")
    ap.add_argument('--apply', action='store_true', help='canonical Studio (integration, Studio lock)')
    ap.add_argument('--level', type=int, help='XA level byte of track 198 (from build_robo1.song_report())')
    a = ap.parse_args()
    import hamm_studio as hs
    p = make(a.level)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    print(json.dumps(p.changes, indent=1))
    if a.offline:
        import ce_ghidra as g
        import widescreen
        doc = json.loads(g.EDITS.read_text())
        for name in p.changes:                  # a component without edits yet (Robo-Z Gold) gets its entry
            if not any(x['name'] == name for x in doc['components']):
                c = next(x for x in p.m['components'] if x['name'] == name)
                doc['components'].append({k: c[k] for k in ('name', 'file', 'locator', 'size', 'baseline_sha256')}
                                         | {'changes': []})
        g.EDITS.write_text(json.dumps(doc, indent=2) + '\n', encoding='utf-8', newline='\n')
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply:
        import time
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps(merged(changes))))
            for attempt in range(40):
                try:
                    print(hs.request('save_program', project='BAG2CE_Studio', path=path))
                    break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                        raise
                    time.sleep(0.5)


if __name__ == '__main__':
    main()
