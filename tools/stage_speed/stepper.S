# CE_Stepper: the integer line stepper of the stage overlays (Shorty 801DEB10, Comet 801E220C), rewritten for speed.
# NEW CE CODE. Retail logic: decomp/stage_overlays/readable/stepper.c.
#
#   s32 Stepper(s16 x, s16 y, s16 tx, s16 ty, s16 *out, s16 n)    out (0x10(sp)) gets x at +0 and y at +4
#
# Retail walks n iterations of a Bresenham loop, one major-axis step per iteration until it has taken D + 1 of them
# (D = the major distance), the minor axis stepping whenever the 16-bit error reaches D. While both distances are
# below 0x4000 the error cannot wrap, and the loop has a closed form: m = min(n, D + 1) major steps and
# floor(m * d / D) minor ones (d = the minor distance; m when D = 0). Larger distances (and the -32768 case) run a
# plain transcription of the retail loop. Same stores, same return value; t/a/v registers are scratch, as in retail.
# Both paths work on (major, minor): when y is the major axis (dx < dy) x and y, their distances and directions are
# swapped first and the two results are stored the other way round at the end. Both return tests are symmetric in
# dx and dy, so they need no swap back.
# The return differs between the overlays: Shorty returns 0 only when k < dy and k < dx (k = the iterations run),
# Comet returns 1 only when k >= dy and k >= dx (assemble with --defsym COMET=1).
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).
# HI/LO: no mult/div within two instructions after an mflo.

        .set noreorder
        .set noat
        .text
        .globl CE_Stepper

CE_Stepper:
        subu    $a2, $a2, $a0
        sll     $a2, $a2, 16
        sra     $a2, $a2, 16            # dx = (s16)(tx - x)
        subu    $a3, $a3, $a1
        sll     $a3, $a3, 16
        sra     $a3, $a3, 16            # dy = (s16)(ty - y)
        lw      $t7, 0x10($sp)          # out
        lh      $t2, 0x14($sp)          # n
        sra     $t8, $a2, 31            # x direction mask (0: +1, -1: -1)
        xor     $a2, $a2, $t8
        subu    $a2, $a2, $t8
        sll     $a2, $a2, 16
        sra     $a2, $a2, 16            # |dx| as retail's (s16)-dx: -32768 stays -32768
        sra     $t9, $a3, 31            # y direction mask
        xor     $a3, $a3, $t9
        subu    $a3, $a3, $t9
        sll     $a3, $a3, 16
        sra     $a3, $a3, 16
        slt     $t5, $a2, $a3           # dx < dy: y is the major axis
        beqz    $t5, 1f
        move    $v1, $zero              # k = 0
        xor     $a0, $a0, $a1           # swap: a0/a2/t8 = the major axis, a1/a3/t9 = the minor one
        xor     $a1, $a0, $a1
        xor     $a0, $a0, $a1
        xor     $a2, $a2, $a3
        xor     $a3, $a2, $a3
        xor     $a2, $a2, $a3
        xor     $t8, $t8, $t9
        xor     $t9, $t8, $t9
        xor     $t8, $t8, $t9
1:      blez    $t2, done               # no iterations: nothing moves
        or      $v0, $a2, $a3
        sltiu   $v0, $v0, 0x4000
        beqz    $v0, slow               # a distance of 0x4000 or more (or -32768): the retail loop
        move    $t0, $zero              # (slow: err = 0)

        addiu   $t0, $a2, 1             # m = min(n, D + 1)
        slt     $v0, $t2, $t0
        beqz    $v0, 3f
        move    $v1, $t2                # k = n
        move    $t0, $t2
3:      sltiu   $v0, $a2, 1             # D = 0 (so d = 0, m = 1): a minor step with each major one, as
        or      $a3, $a3, $v0           # m * 1 / 1; k = n >= 1 here, so the return tests read 1 like 0
        multu   $t0, $a3
        or      $a2, $a2, $v0
        mflo    $t1
        xor     $v0, $t0, $t8           # (two instructions between mflo and divu)
        subu    $v0, $v0, $t8
        divu    $t1, $a2
        mflo    $t1                     # floor(m * d / D)
        addu    $a0, $a0, $v0           # major += s * m
        xor     $v0, $t1, $t9
        subu    $v0, $v0, $t9
        b       done
        addu    $a1, $a1, $v0           # minor += s * minor steps

# the retail loop, for large distances: err is a 16-bit value, k counts the iterations
slow:   ori     $t4, $t8, 1             # major direction
        ori     $t3, $t9, 1             # minor direction
        slt     $v0, $a2, $v1           # D < k ends the steps
loop:   bnez    $v0, next
        addu    $t6, $t0, $a3
        sll     $t0, $t6, 16
        sra     $t0, $t0, 16            # err = (s16)(err + d)
        slt     $v0, $t0, $a2
        bnez    $v0, next
        addu    $a0, $a0, $t4           # major += s (each taken step; delay slot)
        subu    $t0, $t0, $a2
        sll     $t0, $t0, 16
        sra     $t0, $t0, 16            # err = (s16)(err - D)
        addu    $a1, $a1, $t3           # minor += s
next:   addiu   $v1, $v1, 1
        slt     $v0, $v1, $t2
        bnez    $v0, loop
        slt     $v0, $a2, $v1

done:   sll     $t6, $t5, 2             # swapped: the major value is y (out + 4)
        addu    $t1, $t7, $t6
        subu    $t6, $t7, $t6
        sh      $a0, 0($t1)
        sh      $a1, 4($t6)
        slt     $t0, $v1, $a3           # k < dy (or dx)
        slt     $t1, $v1, $a2           # k < dx (or dy)
.ifdef COMET
        or      $t0, $t0, $t1
.else
        and     $t0, $t0, $t1
.endif
        jr      $ra
        xori    $v0, $t0, 1
