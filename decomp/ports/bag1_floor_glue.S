/* bag1_floor_glue.S -- NEW CE CODE (2026-11-27): the entries of the shared BAG1-port floor clipper (bag1_floor.c), in
 * the Game Flow Extension. Every port floor routine of BAG1's kind reaches one of them from its tile loop's head,
 * routine + 0x14C, where BAG1's one-corner depth test began (`lw v0, depth(rD); nop` became `jal GFX_ENTRY(n); nop`,
 * written into the loaded overlay by bag1_floor.c Floor_Hook). So ra = routine + 0x154 (ra is saved by the routine's
 * prologue at +0xC and dead in the loop, which itself calls with jal). In every variant BAG1's x test is routine +
 * 0x168 (ra + 0x14), the grid origin `addiu a1, zero, imm` is at +0x5C (ra - 0xF8) and the tile pitch `addiu a1, a1,
 * imm` at +0x6C (ra - 0xE8). The variants (notes/bag1_floor_analysis_20261127/FLOOR_CLIPPER.md):
 *
 *   entry          stages                          packet  row  next tile  depths after the row  ordering table
 *   Floor_Depth    Hamm, Gas-O, Heat/Kelly/Capoeira (1G)  a2  a3   +0x28C     0xA8                  packet +0x1E
 *   Floor_DepthB   Shorty (1G) / Columbo (1G)        a1    a2   +0x274     0xA8                  one entry (+0x3FFC)
 *   Floor_DepthC   Kitty-N (1G)                      a2    a3   +0x29C     0x98                  packet +0x1E; 0 = no tile
 *
 * The row register points at this tile's corner i in the current scratch row, s0 at the same in the previous one;
 * the depths (SZ) lie the stated distance after them. All four corners in BAG1's window (otz = SZ / 4 in 96..4191):
 * BAG1's x test. All behind the camera (SZ 0) or beyond BAG1's far limit: the next tile (as BAG1). Otherwise
 * Floor_OffPicture / Floor_Near(packet, row z fp, column (row - s4) / 4, colour s1, row, s0), then the next tile.
 * The loops keep a1, a2, a3, t0, t1 live (t2..t9 are free at the loop head in all three). */
    .set noreorder
    .set noat
    .text
    .globl Floor_Depth
    .globl Floor_DepthB
    .globl Floor_DepthC
Floor_Depth:
    move  $t7, $a3                     /* row */
    move  $t8, $a2                     /* packet */
    addiu $t9, $zero, 0x138            /* next tile - ra */
    addiu $t6, $zero, 0xA8             /* depth offset */
    b     1f
    move  $t2, $zero                   /* (delay slot) variant 0 */
Floor_DepthB:
    move  $t7, $a2
    move  $t8, $a1
    addiu $t9, $zero, 0x120
    addiu $t6, $zero, 0xA8
    b     1f
    addiu $t2, $zero, 1
Floor_DepthC:
    move  $t7, $a3
    move  $t8, $a2
    addiu $t9, $zero, 0x148
    addiu $t6, $zero, 0x98
    addiu $t2, $zero, 2
1:  addu  $t3, $t7, $t6
    addu  $t4, $s0, $t6
    lw    $v0, 0($t3)
    lw    $v1, 4($t3)
    lw    $t3, 0($t4)
    lw    $t4, 4($t4)
    /* BAG1's window is SZ - 384 < 2^14 (unsigned); four corners at once: the OR of the four differences is below 2^14
     * exactly when each one is */
    addiu $t5, $v0, -0x180
    addiu $at, $v1, -0x180
    or    $t5, $t5, $at
    addiu $at, $t3, -0x180
    or    $t5, $t5, $at
    addiu $at, $t4, -0x180
    or    $t5, $t5, $at
    srl   $t5, $t5, 14
    bnez  $t5, 2f
    or    $at, $v0, $v1                /* (delay slot) */
    addiu $ra, $ra, 0x14               /* all four in BAG1's window: BAG1's x test (routine + 0x168) */
    jr    $ra
    nop
2:  or    $at, $at, $t3
    or    $at, $at, $t4
    beqz  $at, 3f                      /* every SZ 0: the tile is wholly behind the camera */
    sltiu $t5, $v0, 0x4180             /* (delay slot) some corner nearer than BAG1's far limit? */
    sltiu $at, $v1, 0x4180
    or    $t5, $t5, $at
    sltiu $at, $t3, 0x4180
    or    $t5, $t5, $at
    sltiu $at, $t4, 0x4180
    or    $t5, $t5, $at
    bnez  $t5, 4f
    nop
3:  addu  $ra, $ra, $t9                /* skipped, as BAG1: the next tile */
    jr    $ra
    nop
4:  addiu $sp, $sp, -56                /* 16 argument homes + cur / prev (args 5, 6) + eight saved words */
    sw    $a1, 24($sp)
    sw    $a2, 28($sp)
    sw    $a3, 32($sp)
    sw    $t0, 36($sp)
    sw    $t1, 40($sp)
    sw    $ra, 44($sp)
    sw    $t9, 48($sp)
    sw    $t8, 52($sp)
    lh    $t3, -0xF8($ra)              /* routine + 0x5C: the grid origin */
    lh    $t4, -0xE8($ra)              /* routine + 0x6C: the tile pitch */
    lui   $at, %hi(Floor_Grid0)
    sw    $t3, %lo(Floor_Grid0)($at)
    lui   $at, %hi(Floor_Step)
    sw    $t4, %lo(Floor_Step)($at)
    lui   $at, %hi(Floor_Variant)
    sw    $t2, %lo(Floor_Variant)($at)
    sw    $t7, 16($sp)                 /* cur: corner i's screen point in the current scratch row */
    sw    $s0, 20($sp)                 /* prev: the same in the previous row */
    move  $a0, $t7
    jal   Floor_OffPicture             /* all corners in front and beyond one picture edge: skip */
    move  $a1, $s0
    bnez  $v0, 5f
    lw    $a0, 52($sp)                 /* (delay slot) the packet */
    lw    $a2, 16($sp)
    move  $a1, $fp
    subu  $a2, $a2, $s4
    sra   $a2, $a2, 2
    jal   Floor_Near
    move  $a3, $s1
5:  lw    $a1, 24($sp)
    lw    $a2, 28($sp)
    lw    $a3, 32($sp)
    lw    $t0, 36($sp)
    lw    $t1, 40($sp)
    lw    $ra, 44($sp)
    lw    $t9, 48($sp)
    addiu $sp, $sp, 56
    addu  $ra, $ra, $t9                /* the next tile */
    jr    $ra
    nop
