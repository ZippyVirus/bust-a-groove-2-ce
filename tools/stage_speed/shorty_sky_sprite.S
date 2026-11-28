# CE_ShortySky_AddSprite: BAG2 Shorty's stage (stage id 5, overlay entry 242 item 0), 801E17D8-801E1963, called only
# from ShortySky_Draw 801E1394 (801E1704). NEW CE CODE (2026-11-16, WIDESCREEN). Retail logic:
# decomp/stage_overlays/readable/shorty_sky.c (ShortySky_AddSprite).
#
# One background sprite (the panorama of mountains and trees) as a POLY_FT4 from the packet buffer, linked into *ot:
#   a0 r, a1 g, a2 b, a3 x; caller's stack +16 y, +20 w, +24 h, +28 u, +32 v, +36 clut, +40 du, +44 dv, +48 tpage,
#   +52 semi (0 or abr + 1), +56 ot.
# Retail: SetPolyFT4, SetSemiTrans(p, 1) and tpage |= (semi - 1) << 5 when semi, colour, clut, tpage, the four UVs
# (u, u + du, v, v + dv as bytes), corners x / x + w by y / y + h, addPrim. This code writes the same bytes in line.
#
# WIDESCREEN (Options > TWEAKS, g_Save + 0x91 bit 7, the bit the resident WIDESCREEN code reads every frame) is read at
# its final address 8005495D, built from lui 0x4002 so the relink does not follow it (as in
# decomp/stage_overlays/ce/shorty_tunnel_clip.S). Until 2026-11-26 this code read Studio 8004F6E1, which the relink
# leaves alone (it lies past the old 0x84-byte g_Save) and which is 0 at run time: the squeeze never switched on. A
# plain lui pair to 8005495D is wrong too: in Studio space that is CharTexSlots' old slot, which the relink retargets.
# The panorama scrolls one pixel per yaw unit, matched to the 4:3 view;
# the wide 3D view moves 3/4 as many pixels per turn, so the unchanged panorama ran ahead of the scenery (the trees
# "followed the camera"). Both x edges are mapped x' = 256 + (x - 342) * 3 / 4, i.e. 256 + (panorama x - yaw) * 3/4,
# with the window CE_ShortySky_Window widens to +-342 (342 * 3/4 > 256: the squeezed panorama reaches both edges).
# Neighbouring sprites share an edge value, so they still meet exactly. y, h and the UVs are unchanged.
# WIDESCREEN off: the same memory as retail (tools/test_stage_speed.py ShortySky).
# Leaf, no stack frame; t0-t9 clobbered (retail treats them as clobbered by the call).
# Load delay: no instruction reads the register loaded by the instruction before it (tools/stage_speed.py checks).

        .set noreorder
        .set noat
        .text
        .globl CE_ShortySky_AddSprite

CE_ShortySky_AddSprite:
        lui     $t9, 0x8005
        lw      $t0, 0x2E10($t9)        # q = g_PrimNext (80052E10)
        lw      $t3, 52($sp)            # semi
        lhu     $t4, 48($sp)            # tpage
        addiu   $t2, $t0, 40
        sw      $t2, 0x2E10($t9)        # g_PrimNext += sizeof(POLY_FT4)
        sb      $a0, 4($t0)             # r0
        sb      $a1, 5($t0)             # g0
        sb      $a2, 6($t0)             # b0
        beqz    $t3, 1f
        li      $t5, 0x2C               # SetPolyFT4: code 2C
        addiu   $t3, $t3, -1
        sll     $t3, $t3, 5
        or      $t4, $t4, $t3           # tpage |= (semi - 1) << 5
        li      $t5, 0x2E               # SetSemiTrans(q, 1)
1:      sb      $t5, 7($t0)
        sh      $t4, 0x16($t0)          # tpage
        lhu     $t3, 28($sp)            # u
        lhu     $t4, 40($sp)            # du
        lhu     $t5, 32($sp)            # v
        lhu     $t6, 44($sp)            # dv
        addu    $t4, $t4, $t3           # u + du
        sb      $t3, 0x0C($t0)          # u0
        sb      $t5, 0x0D($t0)          # v0
        addu    $t6, $t6, $t5           # v + dv
        sb      $t4, 0x14($t0)          # u1
        sb      $t5, 0x15($t0)          # v1
        sb      $t3, 0x1C($t0)          # u2
        sb      $t6, 0x1D($t0)          # v2
        sb      $t4, 0x24($t0)          # u3
        sb      $t6, 0x25($t0)          # v3
        lhu     $t3, 36($sp)            # clut
        lw      $t4, 20($sp)            # w
        sh      $t3, 0x0E($t0)
        lw      $t3, 16($sp)            # y
        lw      $t5, 24($sp)            # h
        lui     $t6, 0x4002
        ori     $t6, $t6, 0xA4AE
        sll     $t6, $t6, 1             # 8005495C (WS_HALF * 2, not a lui pair)
        lbu     $t6, 1($t6)             # g_Save + 0x91 at 8005495D
        addu    $t4, $a3, $t4           # right = x + w
        addu    $t5, $t3, $t5           # bottom = y + h
        andi    $t6, $t6, 0x80          # WIDESCREEN
        beqz    $t6, 2f                 # off: retail corners
        addiu   $t7, $a3, -342
        sll     $t8, $t7, 1
        addu    $t7, $t7, $t8
        sra     $t7, $t7, 2
        addiu   $a3, $t7, 256           # left = 256 + (x - 342) * 3 / 4
        addiu   $t7, $t4, -342
        sll     $t8, $t7, 1
        addu    $t7, $t7, $t8
        sra     $t7, $t7, 2
        addiu   $t4, $t7, 256           # right = 256 + (x + w - 342) * 3 / 4
2:      sh      $a3, 0x08($t0)          # x0, y0
        sh      $t3, 0x0A($t0)
        sh      $t4, 0x10($t0)          # x1, y1
        sh      $t3, 0x12($t0)
        sh      $a3, 0x18($t0)          # x2, y2
        sh      $t5, 0x1A($t0)
        sh      $t4, 0x20($t0)          # x3, y3
        sh      $t5, 0x22($t0)
        lw      $t1, 56($sp)            # ot
        lui     $t7, 0x0900             # tag length 9 (SetPolyFT4)
        lw      $t6, 0($t1)             # *ot
        sll     $t2, $t0, 8
        sll     $t8, $t6, 8
        srl     $t8, $t8, 8
        or      $t8, $t8, $t7
        sw      $t8, 0($t0)             # q->tag = 9 << 24 | next of *ot
        srl     $t6, $t6, 24
        sll     $t6, $t6, 24
        srl     $t2, $t2, 8
        or      $t6, $t6, $t2
        jr      $ra
        sw      $t6, 0($t1)             # *ot = its length byte | q

# ---- 801E192C: CE_ShortySky_Window, called from 801E1494 (tools/stage_speed/shorty_sky_window.S) -------------------
# a0 = yaw & 0x3FF. s1 = a0 - D, s3 = a0 + D: D = 256 (retail) or 342 with WIDESCREEN on. Clobbers v0, at.
        .org    0x154
        .globl  CE_ShortySky_Window
CE_ShortySky_Window:
        lui     $at, 0x4002
        ori     $at, $at, 0xA4AE
        sll     $at, $at, 1             # 8005495C (WS_HALF * 2, not a lui pair)
        lbu     $v0, 1($at)             # g_Save + 0x91 at 8005495D
        nop
        srl     $v0, $v0, 7             # 1 = WIDESCREEN on
        negu    $v0, $v0
        andi    $v0, $v0, 86
        addiu   $v0, $v0, 256           # D
        subu    $s1, $a0, $v0
        jr      $ra
        addu    $s3, $a0, $v0
