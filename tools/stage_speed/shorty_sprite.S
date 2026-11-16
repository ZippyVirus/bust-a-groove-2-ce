# CE_ShortySprite_Draw: one of the 32 linked sprites of BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0),
# 801E2E64, rewritten for speed. NEW CE CODE. Retail logic: decomp/stage_overlays/readable/shorty_sprite.c.
#
# Same memory effects as retail: the same POLY_FT4 bytes (SetPolyFT4 + SetSemiTrans(1) + grey 64/64/78 as one word,
# the texture fields as two words and two halfwords instead of 16 byte stores with reloads), the same record, packet
# pointer, stitching to the previous sprite and ordering-table link, and the same calls with the same arguments and
# the same stack frame (0xB0) so every pointer argument and the data behind it are the retail ones. The model matrix
# is filled as retail leaves it before RotMatrixY (its rotation from 801DB208, its translation from the record)
# without retail's first copy of the translation, which retail overwrites anyway.
# Entry: a0 = the sprite index 0..31 (the caller 801DC90C counts up). Callee-saved: s2 record, s3 index.
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_ShortySprite_Draw

CE_ShortySprite_Draw:
        addiu   $sp, $sp, -0xB0
        lui     $t5, 0x8005
        lw      $a1, 0x2E10($t5)        # p = g_PrimNext (80052E10)
        sw      $s3, 0x9C($sp)
        sw      $s2, 0x98($sp)
        sw      $ra, 0xA8($sp)
        move    $s3, $a0
        sll     $v0, $a0, 3
        subu    $v0, $v0, $a0
        sll     $v0, $v0, 3             # index * 0x38
        lui     $s2, 0x801E
        addiu   $s2, $s2, 0x4394
        addu    $s2, $s2, $v0           # the sprite record
        addiu   $v1, $a1, 0x28
        sw      $v1, 0x2E10($t5)
        sw      $a1, 0($s2)             # record->prim = p
        addiu   $v0, $zero, 9
        sb      $v0, 3($a1)             # SetPolyFT4: len 9
        lui     $v0, 0x2E78
        ori     $v0, $v0, 0x6464
        sw      $v0, 4($a1)             # 0x64 0x64 0x78, code 0x2C | 2 (SetSemiTrans 1)

# texture: rectangle A (801E4084 + 0x50), or B (+0x58) for sprites 1 and 31, B mirrored left-right for 31
        lui     $t0, 0x8005
        addiu   $t0, $t0, 0x5244        # 80055244: +3E u, +3F v, +44 clut, +46 tpage
        lui     $t1, 0x801E
        addiu   $t1, $t1, 0x40D4
        addiu   $v0, $s3, -1
        sltiu   $v0, $v0, 1
        addiu   $v1, $s3, -31
        sltiu   $v1, $v1, 1
        or      $v0, $v0, $v1
        sll     $v0, $v0, 3
        addu    $t1, $t1, $v0
        lbu     $t2, 0x3E($t0)
        lbu     $t3, 0x3F($t0)
        lbu     $a2, 0($t1)
        lbu     $a3, 2($t1)
        lbu     $t4, 4($t1)
        lbu     $t6, 6($t1)
        addu    $t2, $t2, $a2           # left u
        addu    $t3, $t3, $a3           # top v
        addu    $t4, $t4, $t2
        addiu   $t4, $t4, -1            # right u
        addu    $t6, $t6, $t3
        addiu   $t6, $t6, -1            # bottom v
        andi    $t2, $t2, 0xFF
        andi    $t3, $t3, 0xFF
        andi    $t4, $t4, 0xFF
        bnez    $v1, 1f                 # sprite 31: mirrored
        andi    $t6, $t6, 0xFF
        b       2f
        nop
1:      move    $v0, $t2
        move    $t2, $t4
        move    $t4, $v0
2:      lhu     $a2, 0x44($t0)
        lhu     $a3, 0x46($t0)
        sll     $t3, $t3, 8
        sll     $t6, $t6, 8
        addiu   $a2, $a2, 0x240         # clut
        ori     $a3, $a3, 0x20          # tpage
        sll     $a2, $a2, 16
        sll     $a3, $a3, 16
        or      $v0, $t2, $t3
        or      $v0, $v0, $a2
        sw      $v0, 0x0C($a1)          # u0 v0 clut
        or      $v0, $t4, $t3
        or      $v0, $v0, $a3
        sw      $v0, 0x14($a1)          # u1 v1 tpage
        or      $v0, $t2, $t6
        sh      $v0, 0x1C($a1)          # u2 v2
        or      $v0, $t4, $t6
        sh      $v0, 0x24($a1)          # u3 v3

# the four corners (SVECTOR, pads untouched as in retail)
        addiu   $v1, $zero, -0x32
        addiu   $v0, $zero, 0x32
        sh      $v1, 0x28($sp)
        sh      $v0, 0x2A($sp)
        sh      $zero, 0x2C($sp)
        sh      $v0, 0x30($sp)
        sh      $v0, 0x32($sp)
        sh      $zero, 0x34($sp)
        sh      $v1, 0x38($sp)
        sh      $v1, 0x3A($sp)
        sh      $zero, 0x3C($sp)
        sh      $v0, 0x40($sp)
        sh      $v1, 0x42($sp)
        sh      $zero, 0x44($sp)

# the model matrix (sp+0x68): rotation from 801DB208, translation from the record; the view (sp+0x48) from 8005E4D0
        lui     $t0, 0x801E
        addiu   $t0, $t0, -0x4DF8       # 801DB208
        lw      $t1, 0($t0)
        lw      $t2, 4($t0)
        lw      $t3, 8($t0)
        lw      $t4, 0xC($t0)
        lw      $t6, 0x10($t0)
        sw      $t1, 0x68($sp)
        sw      $t2, 0x6C($sp)
        sw      $t3, 0x70($sp)
        sw      $t4, 0x74($sp)
        sw      $t6, 0x78($sp)
        lh      $t1, 0xC($s2)
        lh      $t2, 0xE($s2)
        lh      $t3, 0x10($s2)
        sw      $t1, 0x7C($sp)
        sw      $t2, 0x80($sp)
        sw      $t3, 0x84($sp)
        lui     $t0, 0x8006
        addiu   $t0, $t0, -0x1B30       # 8005E4D0 the stage view
        lw      $t1, 0($t0)
        lw      $t2, 4($t0)
        lw      $t3, 8($t0)
        lw      $t4, 0xC($t0)
        sw      $t1, 0x48($sp)
        sw      $t2, 0x4C($sp)
        sw      $t3, 0x50($sp)
        sw      $t4, 0x54($sp)
        lw      $t1, 0x10($t0)
        lw      $t2, 0x14($t0)
        lw      $t3, 0x18($t0)
        lw      $t4, 0x1C($t0)
        sw      $t1, 0x58($sp)
        sw      $t2, 0x5C($sp)
        sw      $t3, 0x60($sp)
        sw      $t4, 0x64($sp)

        lh      $a0, 0x2C($s2)
        jal     0x80046E2C              # RotMatrixY(angle, &model)
        addiu   $a1, $sp, 0x68
        addiu   $a0, $sp, 0x68
        jal     0x80045E0C              # ScaleMatrix(&model, &record->scale)
        addiu   $a1, $s2, 0x1C
        addiu   $a0, $sp, 0x48
        addiu   $a1, $sp, 0x68
        jal     0x8004572C              # CompMatrix(&view, &model, &view)
        addiu   $a2, $sp, 0x48
        jal     0x80045F4C              # SetRotMatrix(&view)
        addiu   $a0, $sp, 0x48
        jal     0x80045FDC              # SetTransMatrix(&view)
        addiu   $a0, $sp, 0x48
        lw      $a3, 0($s2)             # p
        addiu   $a0, $sp, 0x28
        addiu   $a1, $sp, 0x30
        addiu   $v0, $a3, 8
        sw      $v0, 0x10($sp)
        addiu   $v0, $a3, 0x10
        sw      $v0, 0x14($sp)
        addiu   $v0, $a3, 0x18
        sw      $v0, 0x18($sp)
        addiu   $v0, $a3, 0x20
        sw      $v0, 0x1C($sp)
        addiu   $v0, $sp, 0x88
        sw      $v0, 0x20($sp)
        addiu   $v0, $sp, 0x8C
        sw      $v0, 0x24($sp)
        addiu   $a2, $sp, 0x38
        jal     0x8004627C              # RotTransPers4(corners, &p->xy0..3, &interp, &flag): depth
        addiu   $a3, $sp, 0x40

        beqz    $s3, done               # sprite 0 is neither stitched nor drawn
        addiu   $a3, $v0, -0x60
        lw      $a0, -0x38($s2)         # the previous sprite's packet
        lw      $a1, 0($s2)
        lw      $v1, 8($a0)
        lw      $t0, 0x18($a0)
        sw      $v1, 0x10($a1)          # xy1 = previous xy0
        sw      $t0, 0x20($a1)          # xy3 = previous xy2
        sltiu   $v0, $a3, 0x1000
        beqz    $v0, done
        lh      $v0, 0x32($s2)          # hidden
        sll     $a3, $a3, 2
        bnez    $v0, done
        lui     $t1, 0x8007
        lw      $v1, -0x1178($t1)       # 8006EE88 ordering table (lui + lw adjacent: the relinker moves it)
        lui     $t0, 0xFF00
        addu    $a3, $a3, $v1
        lw      $v1, 0x700($a3)
        lw      $v0, 0($a1)
        lui     $t1, 0x00FF
        ori     $t1, $t1, 0xFFFF
        and     $v0, $v0, $t0
        and     $t2, $v1, $t1
        or      $v0, $v0, $t2
        sw      $v0, 0($a1)             # p->tag: the slot's next
        and     $v1, $v1, $t0
        and     $t2, $a1, $t1
        or      $v1, $v1, $t2
        sw      $v1, 0x700($a3)         # slot -> p
done:   lw      $ra, 0xA8($sp)
        lw      $s3, 0x9C($sp)
        lw      $s2, 0x98($sp)
        jr      $ra
        addiu   $sp, $sp, 0xB0
