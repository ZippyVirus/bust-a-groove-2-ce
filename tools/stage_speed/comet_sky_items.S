# CE_CometSky_Items: the item loop of Comet's background-sprite routine 801E2360 (stage id 2, overlay entry 233
# item 0), rewritten for speed. NEW CE CODE.
#
# Replaces 801E246C-801E2827 in place: the retail routine's two passes over the sprite lists (decompiled with the rest
# of the routine in decomp/stage_overlays/readable/comet_sky.c); its setup before and its tail after are unchanged and
# this code jumps to the tail at 801E2828. Same POLY_FT4 bytes, packet pointer and ordering-table links in the
# same order. Faster because the item's table entry is addressed once (retail: recomputed from the index for every
# field), the texture fields go out as two words and two halfwords, SetPolyFT4 and the 0x64 grey are one word, and the
# ordering-table end is linked with the length byte known (SetPolyFT4: 9).
# Entry state (from the retail setup): s2 = 801E3FE8 sprite table, s3 / s7 = the visible window [s3, s7), s5 = the
# screen y of the anchor, sp+0x10 / sp+0x14 = the two lists. Retail's loop also keeps its pass counter in 0x50(sp);
# the final value 2 is stored on the way out so the frame matches as well.
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_CometSky_Items

CE_CometSky_Items:
        lui     $fp, 0x8005
        addiu   $fp, $fp, 0x4E54        # 80054E54: +A4 clut base, +A6 tpage
        lui     $s6, 0x00FF
        ori     $s6, $s6, 0xFFFF
        lui     $at, 0xFF00
        addiu   $t9, $zero, 0x3E7       # 999 ends a list
        addiu   $t8, $sp, 0x10
list:
        lw      $s1, 0($t8)
        nop
item:
        lh      $v0, 0x10($s1)          # sprite index
        lw      $a0, 0($s1)             # x
        beq     $v0, $t9, endlist
        sll     $v1, $v0, 2
        addu    $v1, $v1, $v0
        sll     $v1, $v1, 2
        addu    $t0, $v1, $s2           # its table entry (20 bytes)
        lw      $v1, 8($t0)             # width
        addiu   $s4, $zero, 0x270F      # 9999: not in the window
        sll     $v1, $v1, 1
        addu    $v1, $a0, $v1           # x + 2 width
        slt     $v0, $s3, $v1
        beqz    $v0, 1f
        slt     $v0, $a0, $s7
        beqz    $v0, 1f
        nop
        move    $s4, $s3                # seen where it is
1:      addiu   $t1, $v1, 0x400
        slt     $v0, $s3, $t1
        beqz    $v0, 2f
        addiu   $v0, $a0, 0x400
        slt     $v0, $v0, $s7
        beqz    $v0, 2f
        addiu   $v0, $s3, -0x400
        sll     $v0, $v0, 16
        sra     $s4, $v0, 16            # seen one turn (0x400) further on
2:      addiu   $t1, $v1, -0x400
        slt     $v0, $s3, $t1
        beqz    $v0, 3f
        addiu   $v0, $a0, -0x400
        slt     $v0, $v0, $s7
        beqz    $v0, 3f
        addiu   $v0, $s3, 0x400
        sll     $v0, $v0, 16
        sra     $s4, $v0, 16            # seen one turn back
3:      addiu   $v0, $zero, 0x270F
        beq     $s4, $v0, next
        lui     $t2, 0x8005
        lw      $s0, 0x2E10($t2)        # 80052E10 packet pointer
        lbu     $t3, 0($t0)             # u
        lbu     $t4, 4($t0)             # v
        addiu   $v0, $s0, 0x28
        sw      $v0, 0x2E10($t2)
        lbu     $t5, 8($t0)             # texture width
        lbu     $t6, 0xC($t0)           # texture height
        lhu     $a2, 0xA4($fp)
        lhu     $a3, 0x10($t0)
        addu    $t5, $t5, $t3
        addiu   $t5, $t5, -1            # u + width - 1
        addu    $t6, $t6, $t4
        addiu   $t6, $t6, -1            # v + height - 1
        addu    $a2, $a2, $a3           # clut
        andi    $t5, $t5, 0xFF
        andi    $t6, $t6, 0xFF
        sll     $t4, $t4, 8
        sll     $t6, $t6, 8
        sll     $a2, $a2, 16
        or      $v0, $t3, $t4
        or      $v0, $v0, $a2
        sw      $v0, 0x0C($s0)          # u0 v0 clut
        lhu     $a2, 0xA6($fp)          # tpage
        or      $v0, $t5, $t4
        sll     $a2, $a2, 16
        or      $v0, $v0, $a2
        sw      $v0, 0x14($s0)          # u1 v1 tpage
        or      $v0, $t3, $t6
        sh      $v0, 0x1C($s0)          # u2 v2
        or      $v0, $t5, $t6
        sh      $v0, 0x24($s0)          # u3 v3
        lui     $v0, 0x2C64
        ori     $v0, $v0, 0x6464
        sw      $v0, 4($s0)             # r g b 0x64, code 0x2C (SetPolyFT4)
        lhu     $v0, 0($s1)
        lhu     $v1, 4($s1)
        lhu     $a2, 8($s1)             # on-screen width
        lhu     $a3, 0xC($s1)           # on-screen height
        subu    $v0, $v0, $s4           # x - window
        subu    $v1, $s5, $v1           # anchor y - y
        sh      $v0, 0x08($s0)
        sh      $v1, 0x0A($s0)
        addu    $a2, $a2, $v0
        sh      $a2, 0x10($s0)
        sh      $v1, 0x12($s0)
        sh      $v0, 0x18($s0)
        addu    $a3, $a3, $v1
        sh      $a3, 0x1A($s0)
        sh      $a2, 0x20($s0)
        sh      $a3, 0x22($s0)
        lui     $v0, 0x8007
        lw      $a2, -0x1178($v0)       # 8006EE88 ordering table
        lui     $v1, 0x0900             # len 9 (SetPolyFT4)
        lw      $a3, 0x3FFC($a2)        # ot[0xFFF]
        and     $t1, $s0, $s6
        and     $v0, $a3, $s6
        or      $v0, $v0, $v1
        sw      $v0, 0($s0)
        and     $a3, $a3, $at
        or      $a3, $a3, $t1
        sw      $a3, 0x3FFC($a2)
next:
        b       item
        addiu   $s1, $s1, 0x14
endlist:
        addiu   $t8, $t8, 4
        addiu   $v0, $sp, 0x18
        bne     $t8, $v0, list
        addiu   $v0, $zero, 2
        j       0x801E2828              # the retail tail (past the cleared rest of the old loop)
        sw      $v0, 0x50($sp)          # retail's pass counter, as it leaves it
