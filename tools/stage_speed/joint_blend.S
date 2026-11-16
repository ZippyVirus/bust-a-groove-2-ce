# CE_JointBlend: the dancers' per-joint rotation blend 80012140 (main executable), rewritten for speed. NEW CE CODE.
# Retail logic: decomp/main_executable/readable/joint_blend.c (80012140 with its helpers 800120CC lerp and 800122E0
# normalise, all replaced: 800120CC-800123E7; only 80012140 is called from outside).
#
#   void JointBlend(Joint *a, Joint *b, Joint *out, s32 t, s32 count)      t in 4.12, count at 0x10(sp)
#
# For each of `count` 0x20-byte joints (skipped when a->+0x14 == 0x80000000): rows 1 and 2 are lerped between a and b
# on the GTE (GPF with t, GPL with 0x1000 - t; the results also go to the scratchpad at 1F800006 / 1F80000C as in
# retail), row 0 = row1 x row2 and row 2 = row0 x row1 (OP with the rotation diagonal, the caller's R11/R22/R33
# restored afterwards, row 0 kept in V0/V1 as retail does), then each row is normalised (SQR, LZCS, the reciprocal
# square root table at 80010000, GPF) and stored. Every GTE command, operand, register write and their order is
# retail's, so the results and the GTE state left behind are the same; the speed comes from no calls (five a joint),
# no argument moves, no wait padding before results are read (MFC2 waits for the GTE by itself, as the game's
# renderers rely on), a shorter shift choice and table address in the normalisation.
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).
# HI/LO: not used.

        .set noreorder
        .set noat
        .text
        .globl CE_JointBlend_Lerp, CE_JointBlend

# 800120CC (29 words before the entry): lerp one row. v0 = row offset (6 or 0xC). s0 a, s1 b, s4 t, s5 0x1000 - t,
# s7 1F800000. Clobbers t0-t4.
CE_JointBlend_Lerp:
        addu    $t3, $s0, $v0
        addu    $t4, $s1, $v0
        lh      $t0, 0($t3)
        lh      $t1, 2($t3)
        lh      $t2, 4($t3)
        mtc2    $s4, $8                 # IR0 = t
        mtc2    $t0, $9
        mtc2    $t1, $10
        mtc2    $t2, $11
        .word   0x4B98003D              # GPF sf=1
        lh      $t0, 0($t4)
        lh      $t1, 2($t4)
        lh      $t2, 4($t4)
        mtc2    $s5, $8                 # IR0 = 0x1000 - t
        mtc2    $t0, $9
        mtc2    $t1, $10
        mtc2    $t2, $11
        .word   0x4BA8003E              # GPL sf=1
        addu    $t3, $s7, $v0           # scratchpad copy
        mfc2    $t0, $25
        mfc2    $t1, $26
        mfc2    $t2, $27
        sh      $t0, 0($t3)
        sh      $t1, 2($t3)
        jr      $ra
        sh      $t2, 4($t3)

        .org    0x74                    # 80012140, the entry callers use (fails if the lerp outgrows its room)
# 80012140
CE_JointBlend:
        addiu   $sp, $sp, -0x30
        sw      $ra, 0x2C($sp)
        sw      $fp, 0x28($sp)
        sw      $s7, 0x24($sp)
        sw      $s6, 0x20($sp)
        sw      $s5, 0x1C($sp)
        sw      $s4, 0x18($sp)
        sw      $s3, 0x14($sp)
        sw      $s2, 0x10($sp)
        sw      $s1, 0x0C($sp)
        sw      $s0, 0x08($sp)
        lw      $s2, 0x40($sp)          # count
        move    $s0, $a0
        move    $s1, $a1
        move    $s3, $a2
        move    $s4, $a3
        addiu   $s5, $zero, 0x1000
        subu    $s5, $s5, $a3
        lui     $s6, 0x8000             # a skipped joint's marker
        lui     $s7, 0x1F80
        blez    $s2, done
        lui     $fp, 0x8001             # the reciprocal square root table (80010000)
loop:   lw      $v0, 0x14($s0)
        nop
        beq     $v0, $s6, next
        nop
        jal     CE_JointBlend_Lerp
        addiu   $v0, $zero, 6
        jal     CE_JointBlend_Lerp
        addiu   $v0, $zero, 0xC
        lh      $t0, 6($s7)
        lh      $t1, 8($s7)
        lh      $t2, 0xA($s7)
        lh      $t3, 0xC($s7)
        lh      $t4, 0xE($s7)
        lh      $t5, 0x10($s7)
        cfc2    $v0, $0                 # the caller's R11R12, R22R23, R33
        cfc2    $v1, $2
        cfc2    $a2, $4
        ctc2    $t0, $0
        ctc2    $t1, $2
        ctc2    $t2, $4
        mtc2    $t5, $11
        mtc2    $t3, $9
        mtc2    $t4, $10
        nop
        .word   0x4B78000C              # OP sf=1: row0 = row1 x row2
        mfc2    $t7, $25
        mfc2    $t8, $26
        mfc2    $t9, $27
        ctc2    $t7, $0
        ctc2    $t8, $2
        ctc2    $t9, $4
        mtc2    $t2, $11
        mtc2    $t0, $9
        mtc2    $t1, $10
        nop
        .word   0x4B78000C              # OP sf=1: row2 = row0 x row1
        mtc2    $t7, $0                 # row 0 kept in VXY0 / VZ0 / VXY1
        mtc2    $t8, $1
        mtc2    $t9, $2
        mfc2    $t3, $25
        mfc2    $t4, $26
        mfc2    $t5, $27
        ctc2    $v0, $0
        ctc2    $v1, $2
        ctc2    $a2, $4
        jal     norm                    # row 1 (no GTE instruction in delay slots: the test's GTE model skips them)
        nop
        sh      $t0, 6($s3)
        sh      $t1, 8($s3)
        move    $t0, $t3
        sh      $t2, 0xA($s3)
        move    $t1, $t4
        jal     norm                    # row 2
        move    $t2, $t5
        sh      $t0, 0xC($s3)
        sh      $t1, 0xE($s3)
        sh      $t2, 0x10($s3)
        mfc2    $t0, $0
        mfc2    $t1, $1
        mfc2    $t2, $2
        jal     norm                    # row 0
        nop
        sh      $t0, 0($s3)
        sh      $t1, 2($s3)
        sh      $t2, 4($s3)
next:   addiu   $s2, $s2, -1
        addiu   $s0, $s0, 0x20
        addiu   $s1, $s1, 0x20
        bnez    $s2, loop
        addiu   $s3, $s3, 0x20
done:   lw      $ra, 0x2C($sp)
        lw      $fp, 0x28($sp)
        lw      $s7, 0x24($sp)
        lw      $s6, 0x20($sp)
        lw      $s5, 0x1C($sp)
        lw      $s4, 0x18($sp)
        lw      $s3, 0x14($sp)
        lw      $s2, 0x10($sp)
        lw      $s1, 0x0C($sp)
        lw      $s0, 0x08($sp)
        jr      $ra
        addiu   $sp, $sp, 0x30

# normalise (t0, t1, t2) in place: (r * v) >> s with r from the table by the length's leading bits. fp = 80010000.
# Clobbers t6-t9, v0, v1, at.
norm:   mtc2    $t0, $9
        mtc2    $t1, $10
        mtc2    $t2, $11
        .word   0x4AA00428              # SQR sf=0 lm=1
        mfc2    $t7, $25
        mfc2    $t8, $26
        mfc2    $t9, $27
        addu    $t7, $t7, $t8
        addu    $v0, $t7, $t9           # x^2 + y^2 + z^2
        mtc2    $v0, $30                # LZCS
        addiu   $t6, $zero, 0x1F
        nop
        mfc2    $v1, $31                # LZCR
        nop
        andi    $v1, $v1, 0x3E          # even
        subu    $t6, $t6, $v1
        addiu   $t7, $v1, -24
        bgez    $t7, 1f
        sllv    $t8, $v0, $t7           # 24 or more leading bits: shift up
        subu    $t7, $zero, $t7
        srav    $t8, $v0, $t7           # else down
1:      sll     $t8, $t8, 1
        addu    $at, $fp, $t8
        lh      $t9, -0x80($at)         # 80010000 + (n - 64) * 2
        sra     $t6, $t6, 1
        mtc2    $t0, $9
        mtc2    $t9, $8
        mtc2    $t1, $10
        mtc2    $t2, $11
        .word   0x4B90003D              # GPF sf=0
        mfc2    $t0, $25
        mfc2    $t1, $26
        mfc2    $t2, $27
        srav    $t0, $t0, $t6
        srav    $t1, $t1, $t6
        jr      $ra
        srav    $t2, $t2, $t6
