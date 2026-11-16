# CE_ShortyStrip_Draw: the 62-quad strip of BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0), rewritten for
# speed. NEW CE CODE.
#
# Replaces the retail routine 801E33F8-801E3AFB in place (decompiled: decomp/stage_overlays/readable/shorty_strip.c).
# Same calls (SetRotMatrix, SetTransMatrix, PointList_Project 8001F278 with the same arguments), same saved registers
# and the same writes to every primitive, the packet allocator and the ordering table. Faster because
#   - the texture rectangle, clut and tpage are the same for all 62 quads: they are packed once into two words and two
#     halfwords (retail: 8 byte loads and sums per quad),
#   - SetPolyGT4 (len 12, code 0x3C) is two byte stores in line; a drawn quad's tag is written as one word,
#   - the column's two midpoints and its two mixed shades serve both of its quads (retail: computed per use),
#   - the camera-yaw test, the ordering-table base and the packet pointer stay in registers (retail: reloaded and
#     re-stored per quad; the pointer is still stored after every quad).
# Not reproduced: retail's scratch spills in its own stack frame (0x210..0x24C), which nothing reads after it returns.
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_ShortyStrip_Draw

# colour of one shade value \s (a halfword): r = g = (s + 0x3C) & 0xFF at \off, b = s + 0x6E at \off + 2
.macro SHADE s, off, t, u
        addiu   \t, \s, 0x3C
        andi    \t, \t, 0xFF
        sll     \u, \t, 8
        or      \t, \t, \u
        sh      \t, \off($v1)
        addiu   \u, \s, 0x6E
        sb      \u, \off+2($v1)
.endm

# a new quad at $ra (into $v1): allocate, the shared texture fields and SetPolyGT4's code byte; $v0 = depth - 0x60
# selects drawn (falls through) or not drawn (\cull, where the length byte is stored too)
.macro QUAD cull
        move    $v1, $ra
        addiu   $ra, $ra, 0x34
        lui     $t1, 0x8005
        sw      $ra, 0x2E10($t1)        # 80052E10 packet pointer
        sw      $s0, 0x0C($v1)          # u0 v0 clut
        sw      $s2, 0x18($v1)          # u1 v1 tpage
        sh      $s3, 0x24($v1)          # u2 v2
        sh      $s4, 0x30($v1)          # u3 v3
        addiu   $t1, $zero, 0x3C
        sb      $t1, 7($v1)             # code (SetPolyGT4)
        sltiu   $t1, $v0, 0x1000
        beqz    $t1, \cull
        addiu   $t1, $zero, 0x0C        # len (SetPolyGT4), stored by \cull; a drawn quad's tag word holds it
.endm

# addPrim(&ot[0x200 + \slot / 4 + depth], quad) with $v0 = depth - 0x60, ordering table + 0x800 in $t8
.macro LINK slot
        sll     $v0, $v0, 2
        addu    $v0, $v0, $t8
        lw      $t1, \slot($v0)
        and     $a3, $v1, $s5           # the quad's address, low 24 bits
        and     $t3, $t1, $s5
        or      $t3, $t3, $fp           # | len 12 << 24
        sw      $t3, 0($v1)
        and     $t1, $t1, $at
        or      $t1, $t1, $a3
        sw      $t1, \slot($v0)
.endm

CE_ShortyStrip_Draw:
        addiu   $sp, $sp, -0x278
        sw      $s0, 0x250($sp)
        sw      $s1, 0x254($sp)
        sw      $s2, 0x258($sp)
        sw      $s3, 0x25C($sp)
        sw      $s4, 0x260($sp)
        sw      $s5, 0x264($sp)
        sw      $s6, 0x268($sp)
        sw      $s7, 0x26C($sp)
        sw      $fp, 0x270($sp)
        sw      $ra, 0x274($sp)
        lui     $s0, 0x8006
        addiu   $s0, $s0, -0x1B30       # 8005E4D0 stage view matrix
        jal     0x80045F4C              # SetRotMatrix
        move    $a0, $s0
        jal     0x80045FDC              # SetTransMatrix
        move    $a0, $s0
        lui     $v0, 0x801E
        addiu   $v0, $v0, 0x4CD4        # shades 801E4CD4; the 64 points are 0x200 bytes before
        addiu   $a0, $v0, -0x200
        addiu   $s6, $sp, 0x10          # screen points
        addiu   $s7, $sp, 0x110         # depths
        move    $a1, $s6
        move    $a2, $s7
        jal     0x8001F278              # PointList_Project(points, sxy, sz, 64)
        addiu   $a3, $zero, 0x40
        # the texture fields every quad gets
        lui     $v0, 0x8005
        addiu   $t0, $v0, 0x5244        # 80055244: +3E u, +3F v, +44 clut, +46 tpage
        lui     $v1, 0x801E
        addiu   $t1, $v1, 0x4084        # 801E4084: +A8 u, +AA v, +AC width, +AE height
        lbu     $a0, 0x3E($t0)
        lbu     $a1, 0xA8($t1)
        lbu     $a2, 0x3F($t0)
        lbu     $a3, 0xAA($t1)
        lbu     $t2, 0xAC($t1)
        lbu     $t3, 0xAE($t1)
        addu    $a0, $a0, $a1           # u
        addu    $a2, $a2, $a3           # v
        addu    $t2, $t2, $a0
        addiu   $t2, $t2, -1            # u + width - 1
        addu    $t3, $t3, $a2
        addiu   $t3, $t3, -1            # v + height - 1
        andi    $a0, $a0, 0xFF
        andi    $a2, $a2, 0xFF
        andi    $t2, $t2, 0xFF
        andi    $t3, $t3, 0xFF
        sll     $t4, $t3, 8
        or      $s0, $a0, $t4           # u0 v0
        or      $s3, $t2, $t4           # u2 v2
        sll     $t4, $a2, 8
        or      $s2, $a0, $t4           # u1 v1
        or      $s4, $t2, $t4           # u3 v3
        lhu     $t5, 0x44($t0)
        lhu     $t6, 0x46($t0)
        addiu   $t5, $t5, 0xC0          # clut + 0xC0
        sll     $t5, $t5, 16
        or      $s0, $s0, $t5
        sll     $t6, $t6, 16
        or      $s2, $s2, $t6           # tpage
        lui     $v0, 0x8006
        lh      $v0, -0x1ACE($v0)       # 8005E532 camera yaw
        lui     $s5, 0x00FF
        addiu   $v0, $v0, -0x800
        andi    $v0, $v0, 0xFFF
        addiu   $v0, $v0, -0x401
        sltiu   $v0, $v0, 0x7FF
        sll     $t9, $v0, 2             # lower quads' depth: columns b and d (4) or a and c (0)
        ori     $s5, $s5, 0xFFFF
        lui     $at, 0xFF00
        lui     $fp, 0x0C00
        lui     $v0, 0x8007
        lw      $t8, -0x1178($v0)       # 8006EE88 ordering table
        lui     $v1, 0x8005
        lw      $ra, 0x2E10($v1)        # 80052E10 packet pointer
        lui     $s1, 0x801E
        addiu   $s1, $s1, 0x4CD4        # shade of point a
        addiu   $t8, $t8, 0x800         # &ot[0x200]
column:
        lh      $a0, 0($s6)             # a.x
        lh      $a1, 0x80($s6)          # c.x
        lh      $a2, 2($s6)             # a.y
        lh      $a3, 0x82($s6)          # c.y
        addu    $a0, $a0, $a1
        sra     $a0, $a0, 1             # midpoint ac
        addu    $a2, $a2, $a3
        sra     $a2, $a2, 1
        lh      $a1, 4($s6)             # b.x
        lh      $a3, 0x84($s6)          # d.x
        lh      $t2, 6($s6)             # b.y
        lh      $t3, 0x86($s6)          # d.y
        addu    $a1, $a1, $a3
        sra     $a1, $a1, 1             # midpoint bd
        addu    $t2, $t2, $t3
        sra     $t2, $t2, 1
        lh      $t3, 0($s1)             # shade a
        lh      $t5, 2($s1)             # shade b
        lh      $t4, 0x40($s1)          # shade c
        lh      $t6, 0x42($s1)          # shade d
        addu    $t4, $t3, $t4
        sra     $t4, $t4, 1             # mixed a c
        addu    $t6, $t5, $t6
        sra     $t6, $t6, 1             # mixed b d
        addiu   $t7, $t4, 0x3C          # their colours: r = g in $t7 / $t0, b in $t4 / $t6
        andi    $t7, $t7, 0xFF
        sll     $v0, $t7, 8
        or      $t7, $t7, $v0
        addiu   $t4, $t4, 0x6E
        addiu   $t0, $t6, 0x3C
        andi    $t0, $t0, 0xFF
        sll     $v0, $t0, 8
        or      $t0, $t0, $v0
        addiu   $t6, $t6, 0x6E
        # upper quad: a, b, midpoint ac, midpoint bd
        lw      $v0, 0($s7)             # depth a
        lw      $v1, 0x80($s7)          # depth c
        lw      $t1, 4($s7)             # depth b
        addu    $v0, $v0, $v1
        sra     $v0, $v0, 1
        addu    $v0, $v0, $t1
        sra     $v0, $v0, 3
        addiu   $v0, $v0, -0x60
        QUAD    cull_upper
        SHADE   $t3, 0x04, $t1, $a3
        SHADE   $t5, 0x10, $t1, $a3
        sh      $t7, 0x1C($v1)
        sb      $t4, 0x1E($v1)
        sh      $t0, 0x28($v1)
        sb      $t6, 0x2A($v1)
        lw      $t1, 0($s6)
        lw      $a3, 4($s6)
        sh      $a0, 0x20($v1)
        sw      $t1, 0x08($v1)          # a
        sw      $a3, 0x14($v1)          # b
        sh      $a2, 0x22($v1)
        sh      $a1, 0x2C($v1)
        sh      $t2, 0x2E($v1)
        LINK    0
lower:  # lower quad: midpoint ac, midpoint bd, c, d
        addu    $t1, $s7, $t9
        lw      $v0, 0($t1)             # near depth (b or a)
        lw      $t1, 0x80($t1)          # far depth (d or c)
        move    $v1, $ra
        addu    $v0, $v0, $t1
        sra     $v0, $v0, 1
        addu    $v0, $v0, $t1
        sra     $v0, $v0, 3
        addiu   $v0, $v0, -0x60
        QUAD    cull_lower
        sh      $t7, 0x04($v1)
        sb      $t4, 0x06($v1)
        sh      $t0, 0x10($v1)
        sb      $t6, 0x12($v1)
        lh      $t3, 0x40($s1)          # shade c
        lh      $t5, 0x42($s1)          # shade d
        sh      $a0, 0x08($v1)
        SHADE   $t3, 0x1C, $t1, $a3
        SHADE   $t5, 0x28, $t1, $a3
        lw      $t1, 0x80($s6)
        lw      $a3, 0x84($s6)
        sh      $a2, 0x0A($v1)
        sw      $t1, 0x20($v1)          # c
        sw      $a3, 0x2C($v1)          # d
        sh      $a1, 0x14($v1)
        sh      $t2, 0x16($v1)
        LINK    0x100
next:
        addiu   $s6, $s6, 4
        addiu   $s7, $s7, 4
        addiu   $t1, $sp, 0x8C          # 31 columns
        bne     $s6, $t1, column
        addiu   $s1, $s1, 2
        lw      $ra, 0x274($sp)
        lw      $s0, 0x250($sp)
        lw      $s1, 0x254($sp)
        lw      $s2, 0x258($sp)
        lw      $s3, 0x25C($sp)
        lw      $s4, 0x260($sp)
        lw      $s5, 0x264($sp)
        lw      $s6, 0x268($sp)
        lw      $s7, 0x26C($sp)
        lw      $fp, 0x270($sp)
        jr      $ra
        addiu   $sp, $sp, 0x278
cull_upper:
        b       lower
        sb      $t1, 3($v1)
cull_lower:
        b       next
        sb      $t1, 3($v1)
