/* hamm_floor_glue.S -- NEW CE CODE (2026-11-19): the two entries of decomp/hamm/hamm_floor.c in Hamm's BAG1 floor
 * (Hamm - Stage 801E1928), in the low block (801DBFD0) by tools/hamm_floor.py. */
    .set noreorder
    .set noat
    .section .text.eye, "ax"
    .globl CE_HammFloorEntry
/* DRAW 801E2838 `jal 801E1920` (stub: v0 = camera counter 8005E53C, then the floor routine 801E1928) now calls this:
 * no floor while the camera is at or below the floor plane. */
CE_HammFloorEntry:
    addiu $sp, $sp, -24
    sw    $ra, 16($sp)
    jal   CE_HammEyeAboveFloor
    nop
    lw    $ra, 16($sp)
    beqz  $v0, 1f
    addiu $sp, $sp, 24
    j     0x801E1920
    nop
1:  jr    $ra
    nop

    .section .text.low, "ax"
    .globl CE_HammFloorDepth
/* The tile loop's head 801E1A74 jumps here instead of BAG1's one-corner depth test. a3 / s0 = this tile's corner i in
 * the current / previous row's screen points (scratch 1F8000A8 + 0x54 * buffer); their depths are 0xA8 bytes on.
 * All four corners in BAG1's window 96..4191: BAG1's x test (801E1A90). All four behind the camera (SZ 0) or beyond
 * BAG1's far limit: skipped (no call; measured 2026-11-19, calling the clipper for them cost ~13k ticks a frame).
 * Otherwise CE_HammFloorNear(packet a2,
 * row z fp, column (a3 - s4) / 4, colour s1, a3, s0), then the loop's next tile (801E1BB4). The loop keeps a2, a3,
 * t0, t1. */
CE_HammFloorDepth:
    lw    $v0, 0xA8($a3)
    lw    $v1, 0xAC($a3)
    lw    $t3, 0xA8($s0)
    lw    $t4, 0xAC($s0)
    srl   $t5, $v0, 2
    addiu $t5, $t5, -0x60
    sltiu $t5, $t5, 0x1000
    srl   $t6, $v1, 2
    addiu $t6, $t6, -0x60
    sltiu $t6, $t6, 0x1000
    and   $t5, $t5, $t6
    srl   $t6, $t3, 2
    addiu $t6, $t6, -0x60
    sltiu $t6, $t6, 0x1000
    and   $t5, $t5, $t6
    srl   $t6, $t4, 2
    addiu $t6, $t6, -0x60
    sltiu $t6, $t6, 0x1000
    and   $t5, $t5, $t6
    beqz  $t5, 1f
    or    $t6, $v0, $v1                /* (delay slot) */
    j     0x801E1A90                   /* all four in BAG1's window: BAG1's x test and packet */
    nop
1:  or    $t6, $t6, $t3
    or    $t6, $t6, $t4
    beqz  $t6, 3f                      /* every SZ 0: the tile is wholly behind the camera */
    sltiu $t7, $v0, 0x4180             /* (delay slot) some corner nearer than BAG1's far limit? */
    sltiu $t8, $v1, 0x4180
    or    $t7, $t7, $t8
    sltiu $t8, $t3, 0x4180
    or    $t7, $t7, $t8
    sltiu $t8, $t4, 0x4180
    or    $t7, $t7, $t8
    bnez  $t7, 2f
    nop
3:  j     0x801E1BB4                   /* skipped, as BAG1 */
    nop
2:  addiu $sp, $sp, -40              /* 16 argument homes + cur / prev (args 5, 6) + four saved words */
    sw    $a2, 24($sp)
    sw    $a3, 28($sp)
    sw    $t0, 32($sp)
    sw    $t1, 36($sp)
    sw    $a3, 16($sp)                 /* cur: corner i's screen point in the current scratch row */
    sw    $s0, 20($sp)                 /* prev: the same in the previous row */
    move  $a0, $a3
    jal   CE_HammFloorOffPicture       /* all corners in front and beyond one picture edge: skip */
    move  $a1, $s0
    bnez  $v0, 4f
    lw    $a2, 24($sp)                 /* (delay slot) the packet again */
    lw    $a3, 28($sp)
    move  $a0, $a2
    move  $a1, $fp
    subu  $a2, $a3, $s4
    sra   $a2, $a2, 2
    jal   CE_HammFloorNear
    move  $a3, $s1
4:  lw    $a2, 24($sp)
    lw    $a3, 28($sp)
    lw    $t0, 32($sp)
    lw    $t1, 36($sp)
    j     0x801E1BB4
    addiu $sp, $sp, 40
