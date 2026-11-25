"""Frida's BAG1 attack effect (painted wolf head that leaps at the opponent) for her cloned Heat overlay.

Translation of BAG1 P_FRIEA1.DFS overlay (P1 base 0x801DA778):
  attack 0x801DBC1C (exe table 0x80059424[side][id]), per-frame part of 0x801DBED0 -> update 0x801DC158,
  move 0x801DC25C, fade 0x801DC358, draw (POLY_GT4) 0x801DC464.
into BAG2 conventions (notes/FRIDA_PORT_RESEARCH.md section 11). Applied by build_frida_model.patch_overlay().

Patch set for one overlay copy (offsets are DBI_ body offsets, body loads at `base`):
  +0x18C .. +0x2778 (FX_LIMIT 9708 B)  fx code + state, over Heat's fire-projectile code (attack 0x801CC69C,
                                       update/draw 0x801CCB34.., all unreachable once the two jumps below change)
  +0x38D4  attack wrapper (exe table 0x80056674)  -> j fx_attack ; nop
  +0x3B88  per-frame hook T_b (exe table 0x80052D78) -> j fx_frame ; nop   (was j +0x624)
The fx needs ~2.1 KB, more than the already-dead head-flame block +0x2818..+0x2DE0 (1480 B), so it goes over
Heat's projectile code, which nothing reaches after the redirect.

Exe hit / score logic is untouched (it never depends on the overlay: the attack hit with T_b stubbed).

reflect=True (NEW CE, 2026-11-12; installed as guarded Studio edits by tools/frida_reflect.py, so the generated
baseline, built with the default reflect=False, does not change): the result is read on g_JudgeTick as native BAG2
effects read it (decomp/ports/port_reflect.h, after native Heat_CheckArrival 801CC860): a counter swaps the
source/target sides kept in the state, hides the wolf for the native wait (timer_0x24 / 5 * 3, through the auto
countdown) and replays the leap from the parrier to Frida in the native flight time (timer_0x24 / 5).
"""
import struct
from frida_extasm import ExtAssembler

OFF_FX, FX_LIMIT = 0x18C, 0x2778 - 0x18C
OFF_ATTACK, OFF_TB = 0x38D4, 0x3B88
ORIG = {OFF_FX: '27bdffe0', OFF_ATTACK: '27bdffe8', OFF_TB: '3c028007'}   # bytes at function starts in Heat's P1 overlay (BE hex)

# BAG2 exe (USA SLUS_011.59) addresses, each mapped from the BAG1 one used by Frida's code
SET_ROT, SET_TRANS, RTP = 0x80045F4C, 0x80045FDC, 0x800460AC   # BAG1 0x8004AFFC / 0x8004B08C / 0x8004B47C
SET_GT4, SET_SEMI = 0x8004AEAC, 0x8004AD9C                      # BAG1 0x8004FB4C / 0x8004FA0C
PLAY_SFX = 0x8002D230                                           # BAG1 0x800350E4
WS_MATRIX = 0x8005E4D0                                          # BAG1 0x800613B8
PKT_PTR, OT_PTR, DT = 0x80052E10, 0x8006EE88, 0x8006EE8C        # BAG1 0x80056D48 / 0x800774E4 / 0x800774E8
PAUSE = 0x8005E7C4                                              # BAG1 0x800674A4
SIN = 0x8004F800                                                # BAG1 0x80051B74 (identical 4096 x s16)
CHARS = 0x80060E30                                              # BAG1 0x80069390 ([side] stride 8, +0 char)
TEXREC = 0x800548CC                                             # BAG1 0x80057E54 ([side][id], stride 0x4C/0x38)
STAGE_PTR, STAGE11_HOOK = 0x8008A2C8, 0x801E3C1C                # Heat's attack: if *(*STAGE_PTR)==11 call(4)
STAGE11_SIDE = 0x801EA08C                                       # g_Stage11Side (BAG2 stage-11 overlay byte; port_rider.h)
# char struct: BAG1 +2 id, +3 side, +0x36F4/F8/FC position  ->  BAG2 +4 id, +5 side, +0x810/814/818

AUTO_FRAMES = 50     # BAG1 events at frames 45 (value 1) and 95 (value 3); BAG2 build keeps only frame 45 (value 0)
OT_BIAS = 0x64       # retain BAG1's ordering bias after transforming into BAG2's stage frame
SFX = 0x2E06         # Frida's unique bank ID (FRIDA_SFX; 0x1C06 until 2026-11-24, native Columbo's range): the installed
                     # (reflect) build, a Studio edit in patches/ghidra/edits.json
BASELINE_SFX = 0x1C06   # the generated default build is the frozen Studio baseline (its hash is checked); Studio overwrites it
ABR_BITS = 0x60      # BAG1 ORs (abr-1)<<5 into the shared record each call: steady state = 0x60 (B + F/4)
STATE = 0x58
STATE_REFLECT = 0x60   # + 0x58 armed, 0x59 source side, 0x5A target side, 0x5B judgement seen (port_reflect.h)
JUDGE_TICK = 0x8005FBC8                                         # g_JudgeTick (Studio address; the relink moves it)
MATCH_SIDE = 0x8005FC18                                         # MatchSide[2], 0x32 bytes each


def source(stage_hook=False, sfx=None, reflect=False):
    if sfx is None:
        sfx = SFX if reflect else BASELINE_SFX
    s = []
    # NEW CE (2026-11-15, decomp/ports/port_rider.h in asm; with the installed reflect build only, so the generated
    # baselines keep their bytes): a rider's wolf (stage object rider view +3 == 11 and Frida's side != g_Stage11Side)
    # is drawn at BAG2's 1/14 on its own stage 11 (real kind 11) and BAG1's 1/8 on Robo-Z (1G)'s stage. s5 = Frida.
    RIDER = '' if not reflect else f'''
    la t8, {STAGE_PTR}
    lw t8, 0(t8)
    nop
    beq t8, zero, rider_done
    nop
    lbu t7, 3(t8)
    li t6, 11
    bne t7, t6, rider_done
    lbu t7, 5(s5)
    la t6, {STAGE11_SIDE}
    lb t6, 0(t6)
    andi t7, t7, 1
    beq t7, t6, rider_done
    lbu t7, 0(t8)
    li t6, 11
    beq t7, t6, rider_14
    nop
    b rider_done
    sra t0, t0, 3
rider_14:
    li t6, 14
    div t0, t6
    mflo t0
    nop
    nop
rider_done:'''
    s.append(f'''
fx_attack:                      # a0 char, a1 event value, a2 frames left in the request (exe [s3+0x20])
    addiu sp, sp, -32
    sw ra, 24(sp)
    sw s0, 20(sp)
    sw s1, 16(sp)
    la s0, st
    move s1, a1''')
    if reflect:
        s.append('''
    lbu t0, 5(a0)               # NEW CE: arm the pair, Frida -> side ^ 1 (port_pair_arm)
    li t1, 1
    sb t1, 0x58(s0)
    sb t0, 0x59(s0)
    xori t0, t0, 1
    sb t0, 0x5a(s0)
    sb zero, 0x5b(s0)''')
    s.append(f'''
    li t0, 3
    bne a1, t0, att1
    nop
    jal phase3                  # value 3 (BAG1 frame-95 event)
    move a1, a2
    b att_done
    nop
att1:
    sw a2, 0x54(s0)
    jal phase1                  # value 1 (BAG1 frame-45 event) or 0 (current BAG2 build)
    nop
    bne s1, zero, att_done      # value 1: wait for a value-3 event, BAG1 style
    sw zero, 0x50(s0)
    li t0, {AUTO_FRAMES}          # value 0: start phase 3 by itself AUTO_FRAMES later
    sw t0, 0x50(s0)
    lw t1, 0x54(s0)
    nop
    subu t1, t1, t0
    sw t1, 0x54(s0)             # frames left at that point (BAG1 got a2 again at frame 95)
att_done:''')
    if stage_hook:
        s.append(f'''
    la t0, {STAGE_PTR}
    lw t0, 0(t0)
    nop
    lbu t0, 0(t0)
    li t1, 11
    bne t0, t1, att_ret
    nop
    jal {STAGE11_HOOK}
    li a0, 4
att_ret:''')
    s.append(f'''
    lw ra, 24(sp)
    lw s0, 20(sp)
    lw s1, 16(sp)
    jr ra
    addiu sp, sp, 32

phase1:                         # BAG1 0x801DBC3C..0x801DBCA8
    la t9, st
    lw t0, 0x810(a0)
    lw t1, 0x814(a0)
    lw t2, 0x818(a0)
    addiu t1, t1, 600
    addiu t2, t2, 300
    sw t0, 0x10(t9)
    sw t1, 0x14(t9)
    sw t2, 0x18(t9)
    li t3, 0xff
    sw t3, 0(t9)
    sw t3, 4(t9)
    sw t3, 8(t9)
    sw t3, 0xc(t9)
    li t3, 0x80
    sw t3, 0x34(t9)
    sw zero, 0x44(t9)
    sw zero, 0x48(t9)
    li t3, 1
    sb t3, 0x4c(t9)
    jr ra
    sb t3, 0x4d(t9)

phase3:                         # BAG1 0x801DBCC0..0x801DBD98 ; a0 char, a1 frames
    la t9, st
    slti t0, a1, 8              # clamp (BAG1 divides 0x400 by it unchecked)
    beq t0, zero, p3a
    slti t0, a1, 121
    li a1, 8
p3a:
    bne t0, zero, p3b
    nop
    li a1, 120
p3b:''')
    if reflect:
        s.append(f'''
    lbu t3, 0x59(t9)            # NEW CE: from the source side's dancer to the target side's
    lbu t4, 0x5a(t9)
    la t5, {CHARS}
    sll t3, t3, 3
    sll t4, t4, 3
    addu t3, t5, t3
    addu t4, t5, t4
    lw a0, 0(t3)                # source
    lw t4, 0(t4)                # target''')
    s.append(f'''
    li t0, 0x400
    divu t0, a1
    lw t0, 0x810(a0)
    lw t1, 0x814(a0)
    lw t2, 0x818(a0)
    addiu t1, t1, 300
    addiu t2, t2, 300
    sw t0, 0x10(t9)
    sw t1, 0x14(t9)
    sw t2, 0x18(t9)
    sw t0, 0x28(t9)
    sw t1, 0x2c(t9)
    sw t2, 0x30(t9)''')
    if not reflect:
        s.append(f'''
    lbu t3, 5(a0)
    nop
    xori t3, t3, 1
    sll t3, t3, 3
    la t4, {CHARS}
    addu t4, t4, t3
    lw t4, 0(t4)                # opponent
    nop''')
    s.append(f'''
    lw t0, 0x810(t4)
    lw t3, 0x810(a0)
    nop
    subu t0, t0, t3
    sw t0, 0x1c(t9)
    lw t0, 0x814(t4)
    lw t3, 0x814(a0)
    nop
    subu t0, t0, t3
    sw t0, 0x20(t9)
    lw t0, 0x818(t4)
    lw t3, 0x818(a0)
    nop
    subu t0, t0, t3
    sw t0, 0x24(t9)
    mflo t0
    sw t0, 0x40(t9)             # speed = 0x400 / frames
    li t3, 0x80
    sw t3, 0x38(t9)             # grow 0x80 -> 0x100
    sw zero, 0x3c(t9)
    sw zero, 0x44(t9)
    sw zero, 0x50(t9)
    li t3, 0x40                 # quad height counter as BAG1 phase 1 leaves it (needed if phase 1 never ran)
    sw t3, 0x48(t9)
    li t3, 0xff
    sw t3, 0(t9)
    sw t3, 4(t9)
    sw t3, 8(t9)
    sw t3, 0xc(t9)
    sb zero, 0x4e(t9)
    li t3, 3
    sb t3, 0x4d(t9)
    li t3, 1
    jr ra
    sb t3, 0x4c(t9)

fx_frame:                       # T_b (exe 0x80052D78), a0 char ; BAG1 0x801DBF4C.. + update 0x801DC158
    addiu sp, sp, -32
    sw ra, 24(sp)
    sw s0, 20(sp)
    sw s1, 16(sp)
    la s0, st
    move s1, a0''')
    if reflect:
        s.append(f'''
    la t0, {JUDGE_TICK}         # NEW CE: Heat_CheckArrival 801CC860 (port_result), once per judgement
    lbu t0, 0(t0)
    nop
    bne t0, zero, rf_tick
    lbu t1, 0x5b(s0)            # seen
    b rf_done
    sb zero, 0x5b(s0)
rf_tick:
    lbu t2, 0x58(s0)            # armed
    bne t1, zero, rf_done
    nop
    beq t2, zero, rf_done
    li t1, 1
    sb t1, 0x5b(s0)
    lbu t0, 0x5a(s0)            # target side
    la t2, {MATCH_SIDE}
    sll t3, t0, 5               # side * 0x32
    sll t4, t0, 4
    addu t3, t3, t4
    sll t4, t0, 1
    addu t3, t3, t4
    addu t3, t3, t2
    lbu t3, 0x2d(t3)            # hit_flag_a of the target
    li t4, 1
    beq t3, t4, rf_end          # hit
    lbu t0, 5(s1)               # own side
    nop
    sll t3, t0, 5
    sll t4, t0, 4
    addu t3, t3, t4
    sll t4, t0, 1
    addu t3, t3, t4
    addu t3, t3, t2
    lbu t4, 0x2c(t3)            # own attack_state
    lh t5, 0x24(t3)             # timer_0x24: one bar
    li t6, 2
    bne t4, t6, rf_end          # dodged, or a counter cancelled at the section end
    li t6, 5
    div t5, t6                  # reflect (attack_state == 2)
    lbu t0, 0x59(s0)            # swap the sides (Heat_SwapPair)
    lbu t1, 0x5a(s0)
    sb zero, 0x4c(s0)           # the wolf goes for the wait
    sb t1, 0x59(s0)
    sb t0, 0x5a(s0)
    mflo t5                     # flight = bar / 5 (Heat_Relaunch)
    sw t5, 0x54(s0)             # phase 3's frames
    sll t6, t5, 1
    addu t6, t6, t5             # wait = bar / 5 * 3, through the auto countdown
    bgtz t6, rf_wait
    nop
    li t6, 1
rf_wait:
    b rf_done
    sw t6, 0x50(s0)
rf_end:
    sb zero, 0x58(s0)           # resolved
rf_done:''')
    s.append(f'''
    lw t0, 0x50(s0)
    la t1, {PAUSE}
    beq t0, zero, ff_noauto
    lbu t1, 0(t1)
    la t2, {DT}
    bne t1, zero, ff_noauto
    lw t2, 0(t2)
    nop
    subu t0, t0, t2
    bgtz t0, ff_noauto
    sw t0, 0x50(s0)
    move a0, s1
    jal phase3
    lw a1, 0x54(s0)
ff_noauto:
    lbu t0, 0x4c(s0)
    li t1, 1
    bne t0, t1, ff_out
    lb t0, 0x4d(s0)
    nop
    bne t0, t1, ff_m3
    nop
    la t2, {DT}                 # mode 1: height counter += 2*dt, max 0x40
    lw t2, 0(t2)
    lw t3, 0x48(s0)
    sll t2, t2, 1
    addu t3, t3, t2
    slti t4, t3, 0x41
    bne t4, zero, ff_h
    nop
    li t3, 0x40
ff_h:
    sw t3, 0x48(s0)
    move a0, s1
    li a1, 0
    jal draw
    li a2, 1
    b ff_out
    nop
ff_m3:
    li t1, 3
    bne t0, t1, ff_out
    lw t0, 0x3c(s0)
    li t1, 0x400
    beq t0, t1, ff_arrived
    lbu t0, 0x4e(s0)''')
    if sfx:
        s.append(f'''
    nop                         # load delay: the lbu above (branch delay slot) feeds this test
    bne t0, zero, ff_nosnd
    li t0, 1
    sb t0, 0x4e(s0)
    li a0, {sfx}
    li a1, -1
    li a2, -1
    jal {PLAY_SFX}
    li a3, -1
ff_nosnd:''')
    s.append(f'''
    jal move
    nop
    move a0, s1
    li a1, 0
    jal draw
    li a2, 1
    b ff_out
    nop
ff_arrived:
    jal fade
    move a0, s1
    move a0, s1
    li a1, 2
    jal draw
    li a2, 1
    move a0, s1
    li a1, 3
    jal draw
    li a2, 2
ff_out:
    lw ra, 24(sp)
    lw s0, 20(sp)
    lw s1, 16(sp)
    jr ra
    addiu sp, sp, 32

move:                           # BAG1 0x801DC25C
    la t0, {PAUSE}
    lbu t0, 0(t0)
    la t9, st
    bne t0, zero, mv_ret
    lw t0, 0x40(t9)
    la t1, {DT}
    lw t1, 0(t1)
    nop
    mult t0, t1
    lw t1, 0x3c(t9)
    mflo t0
    addu t0, t0, t1
    slti t1, t0, 0x400
    bne t1, zero, mv_a
    nop
    li t0, 0x400
mv_a:
    sw t0, 0x3c(t9)
    andi t0, t0, 0xfff
    sll t0, t0, 1
    la t1, {SIN}
    addu t0, t0, t1
    lh t2, 0(t0)
    li t5, 0
mv_l:
    addu t6, t9, t5
    lw t3, 0x1c(t6)
    nop
    mult t2, t3
    lw t4, 0x28(t6)
    mflo t3
    sra t3, t3, 12
    addu t3, t3, t4
    sw t3, 0x10(t6)
    addiu t5, t5, 4
    li t7, 12
    bne t5, t7, mv_l
    nop
    lw t3, 0x38(t9)
    nop
    mult t2, t3
    mflo t3
    sra t3, t3, 12
    addiu t3, t3, 0x80
    sw t3, 0x34(t9)
mv_ret:
    jr ra
    nop

fade:                           # BAG1 0x801DC358 ; a0 char
    la t9, st
    la t0, {DT}
    lw t0, 0(t0)
    lw t1, 0x44(t9)
    lbu t2, 5(a0)
    addu t1, t1, t0
    sw t1, 0x44(t9)
    sll t0, t0, 4               # fade step 16*dt
    sltu t2, zero, t2
    sll t2, t2, 2               # side 0: columns 0,2 first ; side 1: 1,3 first
    addu t3, t9, t2
    lw t4, 0(t3)
    lw t5, 8(t3)
    subu t4, t4, t0
    subu t5, t5, t0
    sw t4, 0(t3)
    slti t1, t1, 0x11
    bne t1, zero, fd_chk
    sw t5, 8(t3)
    xori t2, t2, 4
    addu t3, t9, t2
    lw t4, 0(t3)
    lw t5, 8(t3)
    subu t4, t4, t0
    subu t5, t5, t0
    sw t4, 0(t3)
    sw t5, 8(t3)
fd_chk:
    lbu t2, 5(a0)               # done when the LATE column goes negative (BAG1: side 0 tests c1, side 1 c0)
    nop
    sltiu t2, t2, 1
    sll t2, t2, 2
    addu t2, t9, t2
    lw t0, 0(t2)
    nop
    bgez t0, fd_cl
    li t3, 0
    sb zero, 0x4c(t9)           # finished
fd_cl:
    addu t4, t9, t3
    lw t0, 0(t4)
    nop
    bgez t0, fd_n
    nop
    sw zero, 0(t4)
fd_n:
    addiu t3, t3, 4
    li t5, 16
    bne t3, t5, fd_cl
    nop
    jr ra
    nop

draw:                           # BAG1 0x801DC464 ; a0 char, a1 blend (0 none, 2/3 semi-transparent), a2 CLUT row
    addiu sp, sp, -112
    sw ra, 76(sp)
    sw s0, 72(sp)
    sw s1, 68(sp)
    sw s2, 64(sp)
    sw s3, 60(sp)
    sw s4, 56(sp)
    sw s5, 52(sp)
    sw s6, 48(sp)
    sw s7, 44(sp)
    move s5, a0
    move s6, a1
    move s7, a2
    lbu t0, 5(a0)               # texture record: TEXREC[side][id] (BAG1 used [side][2] = Frida)
    lbu t1, 4(a0)
    li t3, 0x4c
    mult t0, t3
    andi t1, t1, 0x1f
    sll t1, t1, 2
    la t4, {TEXREC}
    mflo t3
    addu t3, t3, t1
    addu t3, t3, t4
    lw s1, 0(t3)
    la t9, st
    lw t0, 0x10(t9)
    lw t1, 0x14(t9)
    lw t2, 0x18(t9)
    sh t0, 0x18(sp)
    sh t1, 0x1a(sp)
    sh t2, 0x1c(sp)
    # BAG2's dancers have a stage transform at +14C4. Shorty's scrolling
    # stage makes omitting it project the effect far outside the screen.
    # Match Heat's native effect: CompMatrixLV(world-screen, actor-stage).
    la a0, {WS_MATRIX}
    addiu a1, s5, 0x14c4
    jal 0x8004572c
    addiu a2, sp, 80
    addiu a0, sp, 80
    jal {SET_ROT}
    nop
    addiu a0, sp, 80
    jal {SET_TRANS}
    nop
    addiu a0, sp, 0x18
    addiu a1, sp, 0x10
    addiu a2, sp, 0x20
    jal {RTP}
    addiu a3, sp, 0x24
    move s3, v0                 # otz
    addiu t0, s3, -0x60
    sltiu t0, t0, 0x1000
    beq t0, zero, dr_ret
    lw t0, 0x24(sp)
    nop
    bltz t0, dr_ret
    nop
    la t9, st
    lw t0, 0x34(t9)             # size
    lw t1, 0x48(t9)             # height counter{RIDER}
    sll t2, t0, 11
    li t3, 0x66666667
    mult t2, t3
    sra t4, t2, 31
    mfhi t3
    sra t3, t3, 1
    subu t3, t3, t4             # (size<<11)/5
    div t3, s3
    mflo s2                     # half width
    nop
    nop
    mult t1, t0
    mflo t1
    sll t1, t1, 2
    nop
    div t1, s3
    mflo s4                     # half height (mode 3) / height/2 (mode 1)
    la t5, {PKT_PTR}
    lw s0, 0(t5)
    nop
    addiu t6, s0, 0x34
    sw t6, 0(t5)
    jal {SET_GT4}
    move a0, s0
    beq s6, zero, dr_opq
    move a0, s0
    jal {SET_SEMI}
    li a1, 1
dr_opq:
    la t9, st
    lw t0, 0(t9)
    lw t1, 4(t9)
    lw t2, 8(t9)
    lw t3, 0xc(t9)
    sb t0, 4(s0)
    sb t0, 5(s0)
    sb t0, 6(s0)
    sb t1, 0x10(s0)
    sb t1, 0x11(s0)
    sb t1, 0x12(s0)
    sb t2, 0x1c(s0)
    sb t2, 0x1d(s0)
    sb t2, 0x1e(s0)
    sb t3, 0x28(s0)
    sb t3, 0x29(s0)
    sb t3, 0x2a(s0)
    lbu t0, 0x3e(s1)            # U
    lbu t1, 0x3f(s1)            # V
    lb t2, 0x4d(t9)
    li t3, 1
    addiu t6, t1, 0xc0          # v top
    bne t2, t3, dr_uv3
    nop
    addu t4, t0, zero           # mode 1: u 0..0x3F, v 0xC0 .. 0xBF+height counter (the painting grows down)
    addiu t5, t0, 0x3f
    lw t7, 0x48(t9)
    nop
    addu t7, t7, t1
    b dr_uvs
    addiu t7, t7, 0xbf
dr_uv3:
    addiu t4, t0, 0x40          # mode 3: u 0x40..0x7F, v 0xC0..0xFF
    addiu t5, t0, 0x7f
    addiu t7, t1, -1
dr_uvs:
    lbu t2, 5(s5)
    nop
    beq t2, zero, dr_uvw        # side 0 mirrors (u0 = right edge); side 1 swaps
    nop
    move t2, t4
    move t4, t5
    move t5, t2
dr_uvw:
    sb t5, 0xc(s0)
    sb t5, 0x24(s0)
    sb t4, 0x18(s0)
    sb t4, 0x30(s0)
    sb t6, 0xd(s0)
    sb t6, 0x19(s0)
    sb t7, 0x25(s0)
    sb t7, 0x31(s0)
    lhu t0, 0x44(s1)            # CLUT + row
    sll t1, s7, 6
    addu t0, t0, t1
    sh t0, 0xe(s0)
    lhu t0, 0x46(s1)            # tpage (record left untouched, unlike BAG1)
    beq s6, zero, dr_tp
    nop
    ori t0, t0, {ABR_BITS}
dr_tp:
    sh t0, 0x1a(s0)
    lhu t0, 0x10(sp)            # sx
    lhu t1, 0x12(sp)            # sy
    subu t2, t0, s2
    addu t3, t0, s2
    sh t2, 8(s0)
    sh t2, 0x20(s0)
    sh t3, 0x14(s0)
    sh t3, 0x2c(s0)
    lb t2, 0x4d(t9)
    li t3, 1
    bne t2, t3, dr_xy3
    sll t4, s4, 1
    addu t5, t1, zero           # mode 1: top at the point, 2*h down
    b dr_xyw
    addu t6, t1, t4
dr_xy3:
    subu t5, t1, s4
    addu t6, t1, s4
dr_xyw:
    sh t5, 0xa(s0)
    sh t5, 0x16(s0)
    sh t6, 0x22(s0)
    sh t6, 0x2e(s0)
    la t0, {OT_PTR}             # addPrim(OT + max(otz-0x60-OT_BIAS, 0))
    lw t0, 0(t0)
    addiu t1, s3, {-(0x60 + OT_BIAS)}
    bgez t1, dr_ot
    nop
    li t1, 0
dr_ot:
    sll t1, t1, 2
    addu t0, t0, t1
    lw t2, 0(t0)
    li t3, 0x00ffffff
    lui t6, 0xff00
    lw t5, 0(s0)
    and t4, t2, t3
    and t5, t5, t6
    or t5, t5, t4
    sw t5, 0(s0)
    and t4, s0, t3
    and t2, t2, t6
    or t2, t2, t4
    sw t2, 0(t0)
dr_ret:
    lw ra, 76(sp)
    lw s0, 72(sp)
    lw s1, 68(sp)
    lw s2, 64(sp)
    lw s3, 60(sp)
    lw s4, 56(sp)
    lw s5, 52(sp)
    lw s6, 48(sp)
    lw s7, 44(sp)
    jr ra
    addiu sp, sp, 112
st:''')
    return '\n'.join(s)


def build(base, **kw):
    """{overlay offset: bytes} for one overlay copy loaded at `base`, plus the label map."""
    a = ExtAssembler(base + OFF_FX)
    a.add(source(**kw))
    code = a.finish()
    st = a.labels['st']
    assert st == base + OFF_FX + len(code)
    blob = code + bytes(STATE_REFLECT if kw.get('reflect') else STATE)
    assert len(blob) <= FX_LIMIT, f'fx {len(blob)} > {FX_LIMIT}'
    j = lambda target: struct.pack('<II', 0x08000000 | ((target >> 2) & 0x3FFFFFF), 0)
    return {OFF_FX: blob, OFF_ATTACK: j(a.labels['fx_attack']), OFF_TB: j(a.labels['fx_frame'])}, a.labels


if __name__ == '__main__':
    for base in (0x801CC510, 0x801D3B64):
        patch, lab = build(base)
        print(f'base {base:#x}: fx {len(patch[OFF_FX])} B of {FX_LIMIT} (code {lab["st"] - base - OFF_FX}, state {STATE});'
              ' labels ' + ', '.join(f'{k} {v:#x}' for k, v in lab.items() if not k.startswith(('ff_', 'dr_', 'mv_', 'fd_', 'p3', 'att'))))
        for off, b in patch.items():
            print(f'  +{off:#06x}  {len(b):4d} B  {b[:8].hex()}...')
