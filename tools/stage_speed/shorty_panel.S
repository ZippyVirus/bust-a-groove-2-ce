# CE_ShortyPanel_Draw: two textured quads of a panel on BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0),
# 801DF8D4, rewritten for speed. NEW CE CODE. Retail logic: decomp/stage_overlays/readable/shorty_panel.c.
#
# Same memory effects as retail: the same two POLY_FT4 (SetPolyFT4 + grey 0x80 as one word, the texture fields as two
# words and two halfwords instead of 16 byte stores with reloads), the same packet pointer and ordering-table links in
# the same order, and the same calls with the same arguments in the same 0xD8 stack frame, so every pointer argument
# and the data behind it are the retail ones. Both matrices are filled as retail leaves them before each call (the
# second's y translation is written before the first chain instead of between the chains; no call reads it earlier).
# Entry: a0 = the panel index (16 bits). Callee-saved: s1 the panel record.
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_ShortyPanel_Draw

# one quad per pass (q = 0, 1). Registers: a1 its packet, t5 its rectangle - 0x60, a2 sp + 8q, t8 u, t9 v,
# t6 clut << 16, t7 tpage << 16, s2 9, s3 the colour/code word, at 0xFF000000, fp 0x00FFFFFF, v1 the ordering table
        .macro QUAD
        lbu     $t0, 0x60($t5)  # rectangle u
        lbu     $t1, 0x62($t5)  # v
        lbu     $t2, 0x64($t5)  # w
        lbu     $t3, 0x66($t5)  # h
        addu    $t0, $t0, $t8           # left u
        addu    $t1, $t1, $t9           # top v
        addu    $t2, $t2, $t0
        addiu   $t2, $t2, -1            # right u
        addu    $t3, $t3, $t1
        addiu   $t3, $t3, -1            # bottom v
        andi    $t0, $t0, 0xFF
        andi    $t1, $t1, 0xFF
        andi    $t2, $t2, 0xFF
        andi    $t3, $t3, 0xFF
        sll     $t1, $t1, 8
        sll     $t3, $t3, 8
        or      $v0, $t0, $t1
        or      $v0, $v0, $t6
        sw      $v0, 0x0C($a1)          # u0 v0 clut
        or      $v0, $t2, $t1
        or      $v0, $v0, $t7
        sw      $v0, 0x14($a1)          # u1 v1 tpage
        or      $v0, $t0, $t3
        sh      $v0, 0x1C($a1)          # u2 v2
        or      $v0, $t2, $t3
        sh      $v0, 0x24($a1)          # u3 v3
        sb      $s2, 3($a1)             # SetPolyFT4: len 9
        sw      $s3, 4($a1)             # 0x80 0x80 0x80, code 0x2C
        lw      $t0, 0x30($a2)  # sz of points 2q and 2q + 3
        lw      $t1, 0x3C($a2)
        nop
        addu    $t0, $t0, $t1
        sra     $t0, $t0, 3
        addiu   $t0, $t0, -0x60
        sltiu   $v0, $t0, 0x1000
        beqz    $v0, next_quad
        sll     $t0, $t0, 2
        lw      $t1, 0x10($a2)  # screen points 2q .. 2q + 3
        lw      $t2, 0x14($a2)
        lw      $t3, 0x18($a2)
        lw      $t4, 0x1C($a2)
        sw      $t1, 0x08($a1)
        sw      $t2, 0x10($a1)
        sw      $t3, 0x18($a1)
        sw      $t4, 0x20($a1)
        addu    $t0, $t0, $v1
        lw      $t1, 0x700($t0)
        lw      $t2, 0($a1)
        and     $t3, $t1, $fp
        and     $t2, $t2, $at
        or      $t2, $t2, $t3
        sw      $t2, 0($a1)             # p->tag: the slot's next
        and     $t1, $t1, $at
        and     $t3, $a1, $fp
        or      $t1, $t1, $t3
        sw      $t1, 0x700($t0)         # slot -> p
        .endm

CE_ShortyPanel_Draw:
        addiu   $sp, $sp, -0xD8
        sw      $s1, 0xB4($sp)
        sw      $ra, 0xD4($sp)
        sll     $a0, $a0, 16
        sra     $a0, $a0, 16
        sll     $s1, $a0, 1
        addu    $s1, $s1, $a0
        sll     $s1, $s1, 5             # index * 0x60
        lui     $v0, 0x801E
        addiu   $v0, $v0, 0x4F34
        addu    $s1, $s1, $v0           # the panel record

# matrices: sp+0x70 rotation from 80052000 + translation from the record; sp+0x90 all of 80052000 with the
# record's y at +0x18; sp+0x50 the camera view 8005E4D0
        lui     $t0, 0x8005
        addiu   $t0, $t0, 0x2000        # 80052000
        lw      $t1, 0($t0)
        lw      $t2, 4($t0)
        lw      $t3, 8($t0)
        lw      $t4, 0xC($t0)
        lw      $t6, 0x10($t0)
        sw      $t1, 0x70($sp)
        sw      $t1, 0x90($sp)
        sw      $t2, 0x74($sp)
        sw      $t2, 0x94($sp)
        sw      $t3, 0x78($sp)
        sw      $t3, 0x98($sp)
        sw      $t4, 0x7C($sp)
        sw      $t4, 0x9C($sp)
        sw      $t6, 0x80($sp)
        sw      $t6, 0xA0($sp)
        lw      $t1, 0x14($t0)
        lw      $t2, 0x1C($t0)
        lh      $t3, 0x1A($s1)
        sw      $t1, 0xA4($sp)
        sw      $t2, 0xAC($sp)
        sw      $t3, 0xA8($sp)
        lh      $t1, 0($s1)
        lh      $t2, 2($s1)
        lh      $t3, 4($s1)
        sw      $t1, 0x84($sp)
        sw      $t2, 0x88($sp)
        sw      $t3, 0x8C($sp)
        lui     $t0, 0x8006
        addiu   $t0, $t0, -0x1B30       # 8005E4D0
        lw      $t1, 0($t0)
        lw      $t2, 4($t0)
        lw      $t3, 8($t0)
        lw      $t4, 0xC($t0)
        sw      $t1, 0x50($sp)
        sw      $t2, 0x54($sp)
        sw      $t3, 0x58($sp)
        sw      $t4, 0x5C($sp)
        lw      $t1, 0x10($t0)
        lw      $t2, 0x14($t0)
        lw      $t3, 0x18($t0)
        lw      $t4, 0x1C($t0)
        sw      $t1, 0x60($sp)
        sw      $t2, 0x64($sp)
        sw      $t3, 0x68($sp)
        sw      $t4, 0x6C($sp)

        addiu   $a0, $s1, 0x38
        jal     0x8001EEF8              # RotMatrix(&record->rot0, &m1)
        addiu   $a1, $sp, 0x70
        addiu   $a0, $sp, 0x50
        addiu   $a1, $sp, 0x70
        jal     0x8004572C              # CompMatrix(&view, &m1, &m1)
        addiu   $a2, $sp, 0x70
        jal     0x80045F4C              # SetRotMatrix(&m1)
        addiu   $a0, $sp, 0x70
        jal     0x80045FDC              # SetTransMatrix(&m1)
        addiu   $a0, $sp, 0x70
        addiu   $a0, $s1, 0x18
        addiu   $a1, $sp, 0x18
        addiu   $a2, $sp, 0x38
        jal     0x8001F278              # PointList_Project(&record->pts4, sxy + 2, sz + 2, 4)
        addiu   $a3, $zero, 4
        addiu   $a0, $s1, 0x40
        jal     0x8001EEF8              # RotMatrix(&record->rot1, &m2)
        addiu   $a1, $sp, 0x90
        addiu   $a0, $sp, 0x70
        addiu   $a1, $sp, 0x90
        jal     0x8004572C              # CompMatrix(&m1, &m2, &m2)
        addiu   $a2, $sp, 0x90
        jal     0x80045F4C
        addiu   $a0, $sp, 0x90
        jal     0x80045FDC
        addiu   $a0, $sp, 0x90
        addiu   $a0, $s1, 8
        addiu   $a1, $sp, 0x10
        addiu   $a2, $sp, 0x30
        jal     0x8001F278              # PointList_Project(&record->pts2, sxy, sz, 2)
        addiu   $a3, $zero, 2

# the two quads (no more calls: s-registers other than s1 are saved here and used as constants)
        sw      $s2, 0xB8($sp)
        sw      $s3, 0xBC($sp)
        sw      $fp, 0xD0($sp)
        lui     $t0, 0x8005
        addiu   $t0, $t0, 0x5244        # 80055244: +E u, +F v, +14 clut, +16 tpage
        lbu     $t8, 0xE($t0)
        lbu     $t9, 0xF($t0)
        lhu     $t6, 0x14($t0)
        lhu     $t7, 0x16($t0)
        addiu   $t6, $t6, 0x140
        sll     $t6, $t6, 16
        sll     $t7, $t7, 16
        lui     $t5, 0x801E
        addiu   $t5, $t5, 0x4084        # the texture rectangles (+0x60, +0x68)
        lui     $v1, 0x8007
        lw      $v1, -0x1178($v1)       # 8006EE88 ordering table
        lui     $t0, 0x8005
        lw      $a1, 0x2E10($t0)        # 80052E10 packet pointer
        addiu   $s2, $zero, 9
        lui     $s3, 0x2C80
        addiu   $v0, $a1, 0x50
        sw      $v0, 0x2E10($t0)        # two packets
        ori     $s3, $s3, 0x8080
        lui     $at, 0xFF00
        lui     $fp, 0x00FF
        ori     $fp, $fp, 0xFFFF
        move    $a2, $sp
        addiu   $a3, $sp, 0x10
quad:   QUAD
next_quad:
        addiu   $a2, $a2, 8
        addiu   $t5, $t5, 8
        bne     $a2, $a3, quad
        addiu   $a1, $a1, 0x28
        lw      $ra, 0xD4($sp)
        lw      $fp, 0xD0($sp)
        lw      $s3, 0xBC($sp)
        lw      $s2, 0xB8($sp)
        lw      $s1, 0xB4($sp)
        jr      $ra
        addiu   $sp, $sp, 0xD8
