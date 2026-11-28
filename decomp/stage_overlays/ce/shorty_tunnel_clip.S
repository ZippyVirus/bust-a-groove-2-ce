# shorty_tunnel_clip.S -- NEW CE CODE (2026-11-26), not original game logic. WIDESCREEN on Shorty's stage (kind 5).
#
# The installed form of decomp/stage_overlays/ce/shorty_tunnel_clip.c, the readable reference (design, evidence and
# exact behaviour are documented there). GCC's output of that C is too big for the free space in Shorty's stage overlay
# (the zero tails of three tools/stage_speed.py rewrites), so it is written by hand here, the same arithmetic step for
# step. tools/test_shorty_tunnel_clip.py runs this code and the compiled C side by side in unicorn (GTE model) on random
# and recorded primitives and requires identical packets, ordering-table links and primitive-buffer state; the fast path
# is checked against the retail renderers themselves.
#
# noreorder, hand-scheduled for the R3000: no GPR read in the slot after its load (lw/lh/lbu/lhu/mfc2/cfc2), no
# mult/div in the two slots after mflo, two instructions between mtc2 and a GTE command (tools/shorty_tunnel_clip.py
# checks the load delays as tools/stage_speed.py does).
# Pieces (sections) and where tools/shorty_tunnel_clip.py installs them (PIECES):
#   .text.a  801E37E0..801E3AFB  Shorty: render: entry, classification, retail runs, view/model corners, the clip loop
#   .text.b  801E3158..801E33F7  Shorty: render: projection, orientation, buffer room; clip (one plane)
#   .text.c  801DFBBC..801DFC7B  Shorty: the two hooks, the two table entries, dist
#   .text.d  80029B18..80029C3F  Main Executable: the GT3 fan (the cleared tail of tools/mesh_draw_skip.py's range)
# Executable globals: Studio addresses, each through an adjacent lui pair (the build's overlay scan retargets the
# relinked ones: 8005E7C8 -> 8005FC68, 80080BA8 -> 80082048; 80052E10 stays). 800299F4/F8 and 80037C68/80037D1C are
# code-area addresses, which the relink does not move. The WIDESCREEN byte is the exception (see WS_HALF).

        .set    noat
        .set    noreorder

# render's frame
F       = 0x360         # frame size (0x00..0x1F: outgoing arguments of the retail call)
VA      = 0x20          # Vert va[9], 11 words each (see W_* below), to 0x1AC
VB      = 0x1AC         # Vert vb[9], to 0x338
CORN    = 0x338         # u8 corner[4]
SAVE    = 0x33C         # s1..s7, fp, ra, to 0x360
ZS      = F + 0x10      # caller's stack arguments: z, lit, ot
LIT     = F + 0x14
OT      = F + 0x18
# The WIDESCREEN byte, g_Save + 0x91 bit 7, at its FINAL address 8005495D (tools/save_block.py: g_Save 800548CC). It
# cannot be named by a lui pair: the relink leaves Studio 8004F6E1 alone (past the old 0x84-byte struct; measured
# 2026-11-26: the built image still read 8004F6E1, which is 0 at run time), and in Studio space 8005495D is the old
# CharTexSlots table, which the relink would retarget. So it is built as 2 * WS_HALF + 1 from a lui the relink does
# not follow (gated: tools/test_shorty_tunnel_clip.py checks it against save_block).
WS_HALF = 0x4002A4AE
VSIZE   = 44            # Vert: view x y z, model x y z, u v, r g b (all interpolated alike)
W_MX    = 12
W_U     = 24
W_R     = 32

# ---- .text.c: hooks and table entries -----------------------------------------------------------------------------
        .section .text.c, "ax", @progbits

# Pre-draw (801E2DDC `jal 80022D48` -> `jal CE_ShortyClipBegin`): with WIDESCREEN on, types 26/27 of CE's renderer
# table become the clip renderers; then on to 80022D48 with a0..a3 and ra untouched.
        .globl  CE_ShortyClipBegin
CE_ShortyClipBegin:
        lui     $t0, WS_HALF >> 16
        ori     $t0, $t0, WS_HALF & 0xFFFF
        sll     $t0, $t0, 1
        lbu     $t0, 1($t0)                     # 8005495D: g_Save + 0x91, bit 7 = WIDESCREEN
        lui     $t1, 0x8003
        lui     $t2, %hi(CE_ShortyClipGT3)
        andi    $t0, $t0, 0x80
        beqz    $t0, 1f
        addiu   $t2, $t2, %lo(CE_ShortyClipGT3)
        sw      $t2, -0x660C($t1)               # 800299F4: type 26
        addiu   $t2, $t2, CE_ShortyClipGT4 - CE_ShortyClipGT3
        sw      $t2, -0x6608($t1)               # 800299F8: type 27
1:      j       0x80022D48
        nop

# Post-draw (801E2DFC `jal 801DB8EC`, an empty routine -> `jal CE_ShortyClipEnd`): the retail renderers back.
        .globl  CE_ShortyClipEnd
CE_ShortyClipEnd:
        lui     $t1, 0x8003
        addiu   $t2, $t1, 0x7C68                # 80037C68 Render_GT3rgb
        sw      $t2, -0x660C($t1)
        addiu   $t2, $t1, 0x7D1C                # 80037D1C Render_GT4rgb
        jr      $ra
        sw      $t2, -0x6608($t1)

# The table entries: (count a0, packets a1, records a2, xy a3, z 10(sp), lit 14(sp), ot 18(sp)) -> packets, as retail.
        .globl  CE_ShortyClipGT3
CE_ShortyClipGT3:
        j       render
        move    $v1, $zero
        .globl  CE_ShortyClipGT4
CE_ShortyClipGT4:
        j       render
        li      $v1, 1

epilogue:
        lw      $ra, SAVE+0x20($sp)
        move    $v0, $s2
        lw      $s1, SAVE+0x00($sp)
        lw      $s2, SAVE+0x04($sp)
        lw      $s3, SAVE+0x08($sp)
        lw      $s4, SAVE+0x0C($sp)
        lw      $s5, SAVE+0x10($sp)
        lw      $s6, SAVE+0x14($sp)
        lw      $s7, SAVE+0x18($sp)
        lw      $fp, SAVE+0x1C($sp)
        jr      $ra
        addiu   $sp, $sp, F

# dist: t0 = vertex -> v1 = m * f[sel] + G * (z - E). Uses t1, t2.
dist:
        addu    $t1, $t0, $s7
        lw      $t1, 0($t1)
        lw      $t2, 8($t0)
        mult    $t1, $s5
        subu    $t2, $t2, $s0
        mflo    $v1
        nop
        nop
        mult    $t2, $s6
        mflo    $t2
        jr      $ra
        addu    $v1, $v1, $t2

# ---- .text.a: render, first part ---------------------------------------------------------------------------------
# s0 = the mesh (Mesh_Draw's, read only), s1 = primitives left, s2 = packet, s3 = record, s4 = primitives in the open
# retail run, s5/s6 = its first packet/record, s7 = 1 for GT4, fp = xy.
        .section .text.a, "ax", @progbits
render:
        addiu   $sp, $sp, -F
        sw      $s1, SAVE+0x00($sp)
        sw      $s2, SAVE+0x04($sp)
        sw      $s3, SAVE+0x08($sp)
        sw      $s4, SAVE+0x0C($sp)
        sw      $s5, SAVE+0x10($sp)
        sw      $s6, SAVE+0x14($sp)
        sw      $s7, SAVE+0x18($sp)
        sw      $fp, SAVE+0x1C($sp)
        sw      $ra, SAVE+0x20($sp)
        move    $s7, $v1
        move    $s1, $a0
        move    $s2, $a1
        move    $s3, $a2
        move    $fp, $a3
        move    $s5, $a1
        move    $s6, $a2
        move    $s4, $zero
prim_loop:
        blez    $s1, flush                      # all done: draw the open run, return
        sll     $t1, $s7, 1
        lw      $t0, 0($s3)                     # w0 = a | b << 8 | c << 16 | d << 24
        cfc2    $t2, $26
        cfc2    $t3, $24
        cfc2    $t4, $25
        andi    $t2, $t2, 0xFFFF
        sra     $t2, $t2, 1                     # H / 2
        sra     $t3, $t3, 16                    # OFX
        sra     $t4, $t4, 16                    # OFY
        lw      $t5, ZS($sp)
        lw      $a3, 0x94($s0)                  # mesh->nverts
        addiu   $t1, $t1, 1                     # corner k = byte (k + 1 + 2q) & 3: GT3 b c d, GT4 d a b c
        addiu   $t9, $s7, 3                     # corners
        move    $t6, $zero                      # OR of the corner codes
        li      $at, 0x3F                       # AND of the corner codes
        move    $t8, $zero                      # a seam corner
        move    $t7, $zero
        move    $v0, $t1
corner_loop:
        andi    $v0, $v0, 3
        sll     $v0, $v0, 3
        srlv    $v0, $t0, $v0
        andi    $v0, $v0, 0xFF                  # vertex index
        addu    $v1, $sp, $t7
        sb      $v0, CORN($v1)
        slt     $a0, $v0, $a3
        beqz    $a0, seam
        addiu   $t7, $t7, 1
        sll     $v0, $v0, 2
        addu    $a0, $t5, $v0
        lw      $a0, 0($a0)                     # z
        addu    $a1, $fp, $v0
        lw      $a1, 0($a1)                     # xy
        slt     $a0, $t2, $a0
        xori    $a0, $a0, 1                     # code bit 0: z <= H/2
        sll     $a2, $a1, 16
        sra     $a2, $a2, 16
        subu    $a2, $a2, $t3                   # x - OFX
        sra     $a1, $a1, 16
        subu    $a1, $a1, $t4                   # y - OFY
        slti    $v1, $a2, 256
        xori    $v1, $v1, 1
        sll     $v1, $v1, 1
        or      $a0, $a0, $v1                   # bit 1: right of the picture
        slti    $v1, $a2, -256
        sll     $v1, $v1, 2
        or      $a0, $a0, $v1                   # bit 2: left of it
        slti    $v1, $a1, 120
        xori    $v1, $v1, 1
        sll     $v1, $v1, 3
        or      $a0, $a0, $v1                   # bit 3: below it
        slti    $v1, $a1, -120
        sll     $v1, $v1, 4
        or      $a0, $a0, $v1                   # bit 4: above it
        addiu   $a2, $a2, 511
        sltiu   $a2, $a2, 1023                  # |x - OFX| <= 511
        addiu   $a1, $a1, 255
        sltiu   $a1, $a1, 511                   # |y - OFY| <= 255
        and     $a2, $a2, $a1
        xori    $a2, $a2, 1
        sll     $a2, $a2, 5
        or      $a0, $a0, $a2                   # bit 5: outside the band retail draws exactly
        and     $at, $at, $a0
        b       next_corner
        or      $t6, $t6, $a0
seam:
        li      $t8, 1                          # a seam point from another mesh: no vertex of its own here
next_corner:
        bne     $t7, $t9, corner_loop
        addu    $v0, $t7, $t1
# Seam corner, or every corner beyond H/2 inside +-511 / +-255 (no GTE clamp, no triangle the GPU drops), or every
# corner beyond H/2 off the same side of the picture (invisible): the retail renderer draws it. Every corner within
# H/2: nothing to draw (all in front of the near plane's camera side). Otherwise: clip. VA(sp) = 1 for a skip.
        bnez    $t8, fast
        andi    $v0, $at, 1
        bnez    $v0, flush                      # skip
        sw      $v0, VA($sp)
        andi    $v0, $t6, 1
        bnez    $v0, flush                      # clip
        andi    $v0, $t6, 0x20
        beqz    $v0, fast
        andi    $v0, $at, 0x1E
        beqz    $v0, flush                      # clip
        nop
fast:
        b       advance
        addiu   $s4, $s4, 1                     # one more for the retail run

# Next primitive (packet += 40 / 52 bytes, record += 24 / 32); a run starts here when none is open.
advance:
        sll     $v0, $s7, 3
advance_v0:
        addiu   $v1, $v0, 24
        addu    $s3, $s3, $v1
        srl     $v1, $v0, 1
        addu    $v0, $v0, $v1
        addiu   $v0, $v0, 40
        bnez    $s4, 1f
        addu    $s2, $s2, $v0
        move    $s5, $s2
        move    $s6, $s3
1:      b       prim_loop
        addiu   $s1, $s1, -1

# The retail renderer draws the open run (before this primitive, or the last one when s1 = 0).
flush:
        beqz    $s4, flushed
        lw      $v0, ZS($sp)
        lw      $v1, LIT($sp)
        sw      $v0, 0x10($sp)
        lw      $v0, OT($sp)
        sw      $v1, 0x14($sp)
        lui     $t9, 0x8003
        sw      $v0, 0x18($sp)
        beqz    $s7, 1f
        addiu   $t9, $t9, 0x7C68                # 80037C68 Render_GT3rgb
        lui     $t9, 0x8003
        addiu   $t9, $t9, 0x7D1C                # 80037D1C Render_GT4rgb
1:      move    $a0, $s4
        move    $a1, $s5
        move    $a2, $s6
        jalr    $t9
        move    $a3, $fp
        move    $s4, $zero
flushed:
        blez    $s1, epilogue
        lw      $v0, VA($sp)
        subu    $a0, $zero, $s7                 # -q: the packet-vertex mask
        bnez    $v0, advance                    # skipped: nothing to draw

# Corners: model position, view position (MVMVA RT * V0 + TR, the node matrix the GTE holds), and the colour and
# texture coordinate of the packet vertex (GT4 outline d a b c = packet vertices 0 1 3 2, GT3 b c d = 0 1 2).
        addiu   $a1, $s7, 3
        addiu   $t3, $sp, VA
        move    $t7, $zero
vert_loop:
        addu    $v1, $sp, $t7
        lbu     $v0, CORN($v1)
        lw      $t0, 4($s0)                     # mesh->verts
        sll     $v0, $v0, 3
        addu    $v0, $t0, $v0
        lw      $t1, 0($v0)                     # vx | vy << 16
        lh      $t2, 4($v0)                     # vz
        srl     $t5, $t7, 1
        mtc2    $t1, $0
        mtc2    $t2, $1
        and     $t5, $t5, $a0
        xor     $t5, $t5, $t7                   # packet vertex
        .word   0x4A480012                      # MVMVA sf=1, RT * V0 + TR
        sll     $t6, $t5, 1
        addu    $t6, $t6, $t5
        sll     $t6, $t6, 2
        addu    $t6, $s2, $t6
        sw      $t2, W_MX+8($t3)                # model z
        sll     $t2, $t1, 16
        sra     $t2, $t2, 16
        sw      $t2, W_MX($t3)                  # model x
        sra     $t1, $t1, 16
        sw      $t1, W_MX+4($t3)                # model y
        lw      $t0, 4($t6)                     # colour word (packet word 1 + 3v)
        lw      $t1, 12($t6)                    # texture word (packet word 3 + 3v)
        mfc2    $t4, $25
        andi    $t2, $t1, 0xFF
        sw      $t4, 0($t3)                     # view x
        mfc2    $t4, $26
        sw      $t2, W_U($t3)                   # u
        sw      $t4, 4($t3)                     # view y
        mfc2    $t4, $27
        srl     $t1, $t1, 8
        andi    $t1, $t1, 0xFF
        sw      $t4, 8($t3)                     # view z
        sw      $t1, W_U+4($t3)                 # v
        andi    $t2, $t0, 0xFF
        sw      $t2, W_R($t3)                   # r
        srl     $t0, $t0, 8
        andi    $t2, $t0, 0xFF
        sw      $t2, W_R+4($t3)                 # g
        srl     $t0, $t0, 8
        andi    $t2, $t0, 0xFF
        sw      $t2, W_R+8($t3)                 # b
        addiu   $t7, $t7, 1
        bne     $t7, $a1, vert_loop
        addiu   $t3, $t3, VSIZE

# The near plane, then the four guard planes, ping-ponging va / vb.
        addiu   $a0, $sp, VA
        addiu   $a2, $sp, VB
        move    $a3, $zero
clip_loop:
        jal     clip
        nop
        slti    $t0, $v0, 3
        bnez    $t0, advance                    # nothing left
        move    $a1, $v0
        move    $t0, $a0
        move    $a0, $a2
        addiu   $a3, $a3, 1
        slti    $t1, $a3, 5
        bnez    $t1, clip_loop
        move    $a2, $t0
        j       project
        nop

# ---- .text.b: render, second part, and clip -----------------------------------------------------------------------
        .section .text.b, "ax", @progbits
# a0 = the clipped outline, a1 = its count (>= 3). Each vertex's screen point: RTPS of its model position, the same GTE
# projection retail's RTPT gave the corners (a corner the planes left whole gets exactly its retail point); every
# vertex is beyond the near plane (z > H/2 + 16, no divide overflow) and inside the guard band (no SX/SY clamp).
project:
        move    $t6, $a0
        move    $t5, $zero
proj_loop:
        lw      $t0, W_MX($t6)
        lw      $t1, W_MX+4($t6)
        lw      $t2, W_MX+8($t6)
        andi    $t0, $t0, 0xFFFF
        sll     $t1, $t1, 16
        or      $t0, $t0, $t1
        mtc2    $t0, $0
        mtc2    $t2, $1
        addiu   $t5, $t5, 1
        nop
        .word   0x4A180001                      # RTPS
        mfc2    $t0, $14                        # SXY2
        addiu   $t6, $t6, VSIZE
        bne     $t5, $a1, proj_loop
        sw      $t0, -VSIZE($t6)                # into word 0

# Orientation of the outline (twice its area, the sign NCLIP gives): drawn when > 0, as retail.
        move    $t6, $a0
        move    $t5, $zero
        move    $t4, $zero
area_loop:
        lw      $t0, 0($t6)
        addiu   $t5, $t5, 1
        bne     $t5, $a1, 1f
        addiu   $t1, $t6, VSIZE
        move    $t1, $a0
1:      lw      $t1, 0($t1)
        sll     $t2, $t0, 16
        sra     $t2, $t2, 16                    # x0
        sll     $v0, $t1, 16
        sra     $v0, $v0, 16                    # x1
        sra     $v1, $t1, 16                    # y1
        mult    $t2, $v1
        sra     $t3, $t0, 16                    # y0
        mflo    $t2
        addiu   $t6, $t6, VSIZE
        nop
        mult    $v0, $t3
        mflo    $v0
        subu    $t2, $t2, $v0
        bne     $t5, $a1, area_loop
        addu    $t4, $t4, $t2
        blez    $t4, advance

# Room for seven triangles (an outline has at most nine vertices) in this frame's half of the primitive buffer, as
# decomp/hamm/hamm_floor.c checks; then the fan (.text.d).
        lui     $t0, %hi(0x80052E10)
        lw      $t1, %lo(0x80052E10)($t0)       # g_PrimNext
        lui     $t2, %hi(0x8005E7C8)
        lw      $t2, %lo(0x8005E7C8)($t2)       # which half of the buffer
        lui     $t3, %hi(0x80080BA8)
        addiu   $t3, $t3, %lo(0x80080BA8)       # the primitive buffer
        addiu   $t4, $t1, 280
        beqz    $t2, 1f
        addiu   $t3, $t3, 0x4B80
        addiu   $t3, $t3, 0x4B80
1:      sltu    $t4, $t3, $t4
        bnez    $t4, advance                    # no room
        nop
        j       emit
        lw      $t5, ZS($sp)

# clip: a0 = in, a1 = n (>= 3), a2 = out, a3 = plane. Returns v0 = the new count; a0..a3 kept.
# Distance d = m * f[sel] + G * (z - E) (>= 0 inside): plane 0 (near): m = 0, G = 1, E = H/2 + 16; 1/2 (left/right):
# m = +H / -H, G = 480, sel x, E = 0; 3/4 (top/bottom): the same with 232 and y.
clip:
        addiu   $sp, $sp, -0x28
        sw      $s0, 0x00($sp)
        sw      $s1, 0x04($sp)
        sw      $s2, 0x08($sp)
        sw      $s3, 0x0C($sp)
        sw      $s4, 0x10($sp)
        sw      $s5, 0x14($sp)
        sw      $s6, 0x18($sp)
        sw      $s7, 0x1C($sp)
        sw      $ra, 0x20($sp)
        cfc2    $s5, $26
        li      $s6, 1                          # G
        move    $s7, $zero                      # sel
        andi    $s5, $s5, 0xFFFF                # H
        sra     $s0, $s5, 1
        bnez    $a3, 1f
        addiu   $s0, $s0, 16                    # E = H/2 + 16 (delay)
        b       3f
        move    $s5, $zero                      # m = 0 (delay)
1:      move    $s0, $zero
        andi    $t0, $a3, 1
        bnez    $t0, 2f
        li      $s6, 480
        subu    $s5, $zero, $s5
2:      slti    $t0, $a3, 3
        bnez    $t0, 3f
        nop
        li      $s6, 232
        li      $s7, 4
3:      move    $s1, $a0                        # A
        move    $s3, $a2                        # out
        move    $v0, $zero                      # count
        move    $t3, $zero                      # edge
        bal     dist
        move    $t0, $a0
        move    $t4, $v1                        # d(A)
edge_loop:
        addiu   $t3, $t3, 1
        bne     $t3, $a1, 1f
        addiu   $s2, $s1, VSIZE                 # B = the next vertex
        move    $s2, $a0                        # B = in[0]
1:      bal     dist
        move    $t0, $s2
        bltz    $t4, 3f
        move    $s4, $v1                        # d(B)
        move    $t5, $zero                      # A inside: copy it
2:      addu    $t7, $s1, $t5
        lw      $t7, 0($t7)
        addu    $v1, $s3, $t5
        addiu   $t5, $t5, 4
        sltiu   $t6, $t5, VSIZE
        bnez    $t6, 2b
        sw      $t7, 0($v1)
        addiu   $s3, $s3, VSIZE
        addiu   $v0, $v0, 1
3:      slt     $t6, $t4, $zero
        slt     $t7, $s4, $zero
        beq     $t6, $t7, 6f                    # the edge does not cross
        subu    $t5, $t4, $s4                   # den
        sra     $t6, $t5, 18
        addiu   $t6, $t6, 1
        sltiu   $t6, $t6, 2
        beqz    $t6, 4f
        sll     $t6, $t4, 6
        sll     $t6, $t4, 12                    # den in -0x40000..0x3FFFF: (d(A) << 12) / den
        b       5f
        div     $zero, $t6, $t5
4:      sra     $t7, $t5, 6                     # else (d(A) << 6) / (den >> 6)
        div     $zero, $t6, $t7
5:      move    $t5, $zero
        mflo    $t6                             # q, Q12
7:      addu    $t7, $s1, $t5
        lw      $t7, 0($t7)
        addu    $t9, $s2, $t5
        lw      $t9, 0($t9)
        addu    $v1, $s3, $t5
        subu    $t9, $t9, $t7
        mult    $t9, $t6
        addiu   $t5, $t5, 4
        mflo    $t9
        sra     $t9, $t9, 12
        addu    $t9, $t9, $t7
        sltiu   $t8, $t5, VSIZE
        bnez    $t8, 7b
        sw      $t9, 0($v1)
        addiu   $s3, $s3, VSIZE
        addiu   $v0, $v0, 1
6:      move    $t4, $s4                        # d(A) of the next edge
        bne     $t3, $a1, edge_loop
        move    $s1, $s2
        lw      $ra, 0x20($sp)
        lw      $s0, 0x00($sp)
        lw      $s1, 0x04($sp)
        lw      $s2, 0x08($sp)
        lw      $s3, 0x0C($sp)
        lw      $s4, 0x10($sp)
        lw      $s5, 0x14($sp)
        lw      $s6, 0x18($sp)
        lw      $s7, 0x1C($sp)
        jr      $ra
        addiu   $sp, $sp, 0x28

# ---- .text.d (Main Executable): the GT3 fan ----------------------------------------------------------------------
        .section .text.d, "ax", @progbits
# The fan v0 v(i) v(i+1) with the primitive's code, CLUT and texture page, each triangle linked into the slot retail
# would have used; then back to render's `advance`.
emit:                                           # t1 = g_PrimNext, t5 = z (the room check's delay slot)
        sll     $v0, $s7, 1                     # slot: GT3 z[b] + z[c] (corners 0 1), GT4 z[b] + z[d] (2 0)
        addu    $v0, $sp, $v0
        lbu     $v0, CORN($v0)
        subu    $v1, $sp, $s7
        lbu     $v1, CORN+1($v1)
        sll     $v0, $v0, 2
        sll     $v1, $v1, 2
        addu    $v0, $t5, $v0
        addu    $v1, $t5, $v1
        lw      $v0, 0($v0)
        lw      $v1, 0($v1)
        lw      $t6, OT($sp)
        addu    $v0, $v0, $v1
        srl     $v0, $v0, 3
        sll     $v0, $v0, 2
        addu    $t6, $t6, $v0                   # the ordering-table entry
        lbu     $t7, 7($s2)
        lhu     $t8, 14($s2)                    # CLUT
        lhu     $t9, 26($s2)                    # texture page
        andi    $t7, $t7, 0xF7                  # GT4 code -> GT3 (a GT3 stays GT3)
        li      $t2, 1                          # triangle i: vertices 0, i, i + 1
        addiu   $t0, $a0, VSIZE
fan_loop:
        move    $a2, $a0
        move    $a3, $t0
        move    $v0, $t1                        # p + 12 k
        addiu   $t3, $t1, 36
put_vertex:
        lw      $t4, W_R($a2)
        lw      $t5, W_R+4($a2)
        andi    $t4, $t4, 0xFF
        andi    $t5, $t5, 0xFF
        sll     $t5, $t5, 8
        or      $t4, $t4, $t5
        lw      $t5, W_R+8($a2)
        lw      $v1, 0($a2)
        andi    $t5, $t5, 0xFF
        sll     $t5, $t5, 16
        or      $t4, $t4, $t5
        sw      $t4, 4($v0)                     # colour
        sw      $v1, 8($v0)                     # xy
        lw      $t4, W_U($a2)
        lw      $t5, W_U+4($a2)
        andi    $t4, $t4, 0xFF
        andi    $t5, $t5, 0xFF
        sll     $t5, $t5, 8
        or      $t4, $t4, $t5
        sw      $t4, 12($v0)                    # u, v
        move    $a2, $a3
        addiu   $v0, $v0, 12
        bne     $v0, $t3, put_vertex
        addiu   $a3, $a3, VSIZE
        sb      $t7, 7($t1)                     # code
        sh      $t8, 14($t1)                    # CLUT
        sh      $t9, 26($t1)                    # texture page
        lw      $v0, 0($t6)
        lui     $v1, 0x0900
        sll     $v0, $v0, 8
        srl     $v0, $v0, 8
        or      $v0, $v0, $v1
        sw      $v0, 0($t1)                     # tag: 9 words, then the slot's old chain
        sll     $v0, $t1, 8
        srl     $v0, $v0, 8
        sw      $v0, 0($t6)                     # the slot -> this triangle
        addiu   $t2, $t2, 1
        addiu   $t0, $t0, VSIZE
        addiu   $v0, $a1, -1
        bne     $t2, $v0, fan_loop
        addiu   $t1, $t1, 40
        lui     $t0, %hi(0x80052E10)
        j       advance
        sw      $t1, %lo(0x80052E10)($t0)       # g_PrimNext
