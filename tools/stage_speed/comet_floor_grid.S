# CE_FloorGrid_Draw: Comet's floor grid (stage id 2, overlay entry 233 item 0), rewritten for speed. NEW CE CODE.
#
# Replaces the retail FloorGrid_Draw 801E3508-801E3833 in place (decompiled: decomp/stage_overlays/readable/
# comet_floor_grid.c). Same calls with the same arguments in the same order (SetRotMatrix, SetTransMatrix,
# SetColorMatrix, FloorGrid_ProjectRow x21, FloorGrid_LightRow x20), same stack frame and saved registers, same
# memory writes with the same values: each visible quad's four points, r g b and its ordering-table link.
# Faster because the cell loop
#   - walks the scratchpad rows with one pointer (the previous row, the colours and the depth word the retail test
#     reads are fixed offsets from it, one copy of the loop for each of the two row buffers),
#   - draws at once when the first point's x is inside 0..511 (the retail order of tests reaches the same answer),
#     and only otherwise tests "all four left" / "all four right" with sign tricks instead of a branch per point,
#   - reads the ordering-table base and the frame's quad block once per row (retail: the base once per quad; nothing
#     in the loop writes either).
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).
# Globals are reached with lui + load/addiu pairs next to each other in retail addresses (the relinker moves BSS).

        .set noreorder
        .set noat
        .text
        .globl CE_FloorGrid_Draw

        .equ ProjectRow, 0x801E3410
        .equ LightRow, 0x801E33A8

.macro CELLS prev, colour, depth
1:      lw      $v1, \depth($t0)        # the depth word the retail test reads (1F800150 + 4 i)
        lh      $t3, 0($t0)             # x of this row's point i
        addiu   $v1, $v1, -0x180        # retail: (d >> 2) - 0x60 < 0x1000 unsigned, the same as
        sltiu   $v1, $v1, 0x4000        #   d - 0x180 < 0x4000 unsigned for every 32-bit d
        beqz    $v1, 4f                 # outside the depth range
        sltiu   $v0, $t3, 0x200         # x0 inside 0..511: drawn whatever the others are
        bnez    $v0, 3f
        lw      $a0, 0($t0)
        lh      $t4, 4($t0)
        lh      $t5, \prev($t0)
        lh      $t6, \prev+4($t0)
        and     $t7, $t3, $t4
        and     $t7, $t7, $t5
        and     $t7, $t7, $t6
        bltz    $t7, 4f                 # all four x < 0
        addiu   $t3, $t3, -0x200
        addiu   $t4, $t4, -0x200
        addiu   $t5, $t5, -0x200
        addiu   $t6, $t6, -0x200
        or      $t3, $t3, $t4
        or      $t3, $t3, $t5
        or      $t3, $t3, $t6
        bgez    $t3, 4f                 # all four x >= 512
        nop
3:      lw      $a1, 4($t0)
        lw      $a2, \prev($t0)
        sw      $a0, 8($a3)             # xy0 = this row i
        lw      $a0, \prev+4($t0)
        sw      $a1, 0x10($a3)          # xy1 = this row i + 1
        lhu     $v0, \colour($t0)
        sw      $a2, 0x18($a3)          # xy2 = previous row i
        lhu     $v1, \colour+2($t0)
        sw      $a0, 0x20($a3)          # xy3 = previous row i + 1
        lhu     $a2, 0x1E($a3)          # the quad's ordering-table depth
        sh      $v0, 4($a3)             # r, g
        sll     $a2, $a2, 2
        subu    $a2, $t9, $a2           # &ot[0xFFF - depth]
        lw      $a1, 0($a2)
        lw      $a0, 0($a3)
        sb      $v1, 6($a3)             # b
        and     $v0, $a1, $s3
        and     $a0, $a0, $s7
        or      $a0, $a0, $v0
        and     $a1, $a1, $s7
        and     $v0, $a3, $s3
        or      $a1, $a1, $v0
        sw      $a0, 0($a3)
        sw      $a1, 0($a2)
4:      addiu   $a3, $a3, 0x28
        bne     $a3, $t1, 1b
        addiu   $t0, $t0, 4
.endm

CE_FloorGrid_Draw:
        lui     $v0, 0x8006
        lw      $v1, -0x1AC4($v0)       # 8005E53C < 0: floor hidden
        addiu   $sp, $sp, -0x40
        sw      $ra, 0x3C($sp)
        sw      $fp, 0x38($sp)
        sw      $s7, 0x34($sp)
        sw      $s6, 0x30($sp)
        sw      $s5, 0x2C($sp)
        sw      $s4, 0x28($sp)
        sw      $s3, 0x24($sp)
        sw      $s2, 0x20($sp)
        sw      $s1, 0x1C($sp)
        bltz    $v1, done
        sw      $s0, 0x18($sp)
        lui     $s0, 0x8006
        addiu   $s0, $s0, -0x1B30       # 8005E4D0 stage view matrix
        jal     0x80045F4C              # SetRotMatrix
        move    $a0, $s0
        jal     0x80045FDC              # SetTransMatrix
        move    $a0, $s0
        lui     $v0, 0x8009
        lw      $a0, -0x5D38($v0)       # 8008A2C8
        jal     0x80045F7C              # SetColorMatrix(+0x5C)
        addiu   $a0, $a0, 0x5C
        addiu   $a0, $zero, -0x1900     # xs[21] at 1F8001F8: -6400 .. 6400 step 640
        lui     $v0, 0x1F80
        ori     $v0, $v0, 0x1F8
        addiu   $v1, $zero, 0x14
5:      sh      $a0, 0($v0)
        addiu   $a0, $a0, 0x280
        addiu   $v1, $v1, -1
        bgez    $v1, 5b
        addiu   $v0, $v0, 2
        lui     $s6, 0x1F80
        ori     $s6, $s6, 0x54          # depth-cue values 1F800054
        sw      $s6, 0x10($sp)
        addiu   $fp, $zero, -0x1900
        move    $a0, $fp
        lui     $a1, 0x1F80
        ori     $a1, $a1, 0x1F8
        lui     $a2, 0x1F80
        ori     $a2, $a2, 0xA8          # first row: buffer 0
        lui     $a3, 0x1F80
        jal     ProjectRow
        ori     $a3, $a3, 0x150
        lui     $s2, 0x1F80
        ori     $s2, $s2, 0xA8          # the row just projected
        move    $s1, $zero              # row
        move    $s4, $zero              # row * 800: its quads in the frame's block
        lui     $s3, 0x00FF
        ori     $s3, $s3, 0xFFFF
        lui     $s7, 0xFF00
row:
        andi    $s5, $s1, 1             # odd rows project into buffer 0, even rows into buffer 1
        addiu   $fp, $fp, 0x280
        move    $a0, $fp
        lui     $a1, 0x1F80
        ori     $a1, $a1, 0x1F8
        xori    $s2, $s2, 0x54          # 1F8000A8 <-> 1F8000FC: the buffer the previous row is not in
        move    $a2, $s2
        addiu   $a3, $s2, 0xA8          # its depths: 1F800150 / 1F8001A4
        jal     ProjectRow
        sw      $s6, 0x10($sp)
        move    $a0, $s6
        jal     LightRow
        lui     $a1, 0x1F80             # colours 1F800000
        lui     $v1, 0x8007
        lw      $v0, -0x1170($v1)       # 8006EE90 frame buffer 0/1
        lui     $t2, 0x801E
        lw      $a3, 0x7120($t2)        # 801E7120 the quads
        lui     $v1, 0x8007
        lw      $t9, -0x1178($v1)       # 8006EE88 ordering table
        sll     $v1, $v0, 5
        subu    $v1, $v1, $v0
        sll     $v1, $v1, 2
        addu    $v1, $v1, $v0
        sll     $v1, $v1, 7             # frame * 0x3E80
        addu    $a3, $a3, $v1
        addu    $a3, $a3, $s4
        addiu   $t1, $a3, 0x320         # end of the row's 20 quads
        addiu   $t9, $t9, 0x3FFC        # &ot[0xFFF]
        bnez    $s5, cells0
        move    $t0, $s2
        CELLS   -0x54, -0xFC, 0x54              # this row in buffer 1 (1F8000FC), previous in buffer 0
        b       next
        addiu   $s1, $s1, 1
cells0:
        CELLS   0x54, -0xA8, 0xA8               # this row in buffer 0 (1F8000A8), previous in buffer 1
        addiu   $s1, $s1, 1
next:
        slti    $v0, $s1, 0x14
        bnez    $v0, row
        addiu   $s4, $s4, 0x320
done:
        lw      $ra, 0x3C($sp)
        lw      $fp, 0x38($sp)
        lw      $s7, 0x34($sp)
        lw      $s6, 0x30($sp)
        lw      $s5, 0x2C($sp)
        lw      $s4, 0x28($sp)
        lw      $s3, 0x24($sp)
        lw      $s2, 0x20($sp)
        lw      $s1, 0x1C($sp)
        lw      $s0, 0x18($sp)
        jr      $ra
        addiu   $sp, $sp, 0x40
