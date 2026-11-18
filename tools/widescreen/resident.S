/* WIDESCREEN (Options > TWEAKS), resident frame-end support. New CE code, 2026-11-01.
 *
 * Hand-scheduled MIPS: it must fit the executable's vacated character-table slots
 * (36 + 36 + 272 + 288 + 288 bytes). reference.c is the readable C model of every routine
 * here; tools/test_widescreen.py runs this code (through a small MIPS model) against it.
 *
 * Linked at FINAL addresses, after the global-data relink; tools/widescreen.py installs it
 * from tools/relayout.py. Relinked addresses used (Studio address + 14A0 for moved BSS):
 *   8005495D  g_Save+0x91 (8004F650 -> 800548CC); bit 7 = WIDESCREEN
 *   8005F982  pad halfword of the camera MATRIX 8005E4D0 (8005E4E2 + 14A0): the camera
 *             builder 80017A50 marks "3D this frame" there (see tools/widescreen.py)
 *   80070314  g_OrderingTableTop (8006EE74 + 14A0), the 4-entry top table (HUD)
 *   80052E10  g_PrimNext (not moved); packets 80082048 + 2 x 4B80 (80080BA8 + 14A0)
 *   8005F780  end of the executable image
 *   800487B8  PutDispEnv, 800486AC DrawOTagEnv (libgpu)
 *
 * With WIDESCREEN ON the picture is meant for a 16:9 screen (the TV or emulator stretches
 * the normal 4:3 signal):
 *  - 3D frames: camera x scale 1.2 instead of 1.6 (g_ViewAspectX), billboard widths x4.8
 *    instead of x6.4 (g_BillboardMagic), and the HUD squeezed by 3/4 about x = 256.
 *  - other frames: the 512-dot picture in 640-dot mode over 1920 of the 2560 NTSC
 *    scanline cycles: the exact 4:3 centre of the screen (VRAM x 16..495 shown).
 */
    .set noreorder
    .set noat

/* ---------------------------------------------------------------- 800527D0, 36 bytes */
    .section .ws_data, "aw"
    .globl g_BillboardMagic, g_ViewAspectX
g_BillboardMagic: .word 0x66666667      /* (n << 5) * m >> 33: n * 6.4 (ON: 0x4CCCCCCD, n * 4.8) */
g_ViewAspectX:    .half 0x199A          /* 1.6 in 4.12 (ON: 0x1333, 1.2) */
ws_drawn3d:       .half 0               /* the frame about to be drawn ran the 3D camera */
ws_shown3d:       .half 0               /* the frame about to be shown did */
/* DISPENV {disp 16,y,640,240; screen 79,0,192,0}: PutDispEnv counts screen.x in 4-cycle
 * 640-mode dots from cycle 620 and takes screen.w as a fraction /256 of 2560 cycles.
 * The SDK loads its final flags/pad as a WORD at env+16 (80048840), even though
 * the rectangle fields are halfwords. The old527DA address faulted on CONTINUE. */
    .balign 4
ws_pillar:        .half 16, 0, 640, 240, 79, 0, 192, 0, 0, 0

/* ---------------------------------------------------------------- 8005279C, 36 bytes */
/* v1 = 256 + (x - 256) * 3 / 4 for the signed 11-bit x in v0's low bits. Clobbers t8. */
    .section .ws_sx, "ax"
    .globl CE_WsSx
CE_WsSx:
    sll   $v1, $v0, 21
    sra   $v1, $v1, 21
    addiu $v1, $v1, -256
    sll   $t8, $v1, 1
    addu  $v1, $v1, $t8
    sra   $v1, $v1, 2
    jr    $ra
    addiu $v1, $v1, 256

/* ---------------------------------------------------------------- 8005663C, 272 bytes */
    .section .ws_frame, "ax"

/* Game_Main 8001EAC8: jal PutDispEnv -> here, same argument (a0 = DISPENV). At this call
 * the ordering table about to be drawn (the next call, DrawOTagEnv) is complete, so its
 * HUD is squeezed here too. */
    .globl CE_WsPutDispEnv
CE_WsPutDispEnv:
    lui   $at, 0x8005
    lbu   $t0, 0x495D($at)
    lui   $t1, %hi(ws_drawn3d)
    lhu   $t2, %lo(ws_drawn3d)($t1)
    lui   $t3, 0x8006
    lhu   $t4, -0x067E($t3)             /* camera mark 8005F982 */
    srl   $t0, $t0, 7                   /* WIDESCREEN */
    sh    $t2, %lo(ws_shown3d)($t1)     /* this frame shows the image drawn last frame */
    sh    $t4, %lo(ws_drawn3d)($t1)
    sh    $zero, -0x067E($t3)
    negu  $t5, $t0                      /* ON: each constant minus a quarter of itself */
    andi  $t6, $t5, 0x199A >> 2
    li    $t7, 0x199A
    subu  $t7, $t7, $t6
    sh    $t7, %lo(g_ViewAspectX)($t1)  /* 0x199A or 0x1334 */
    lui   $t7, 0x6666
    ori   $t7, $t7, 0x6667
    srl   $t6, $t7, 2
    and   $t6, $t6, $t5
    subu  $t7, $t7, $t6
    beqz  $t0, put
    sw    $t7, %lo(g_BillboardMagic)($t1)   /* 0x66666667 or 0x4CCCCCCE */
    beqz  $t4, 1f                       /* the frame being drawn has no 3D camera */
    addiu $sp, $sp, -8
    sw    $ra, 0($sp)
    jal   CE_WsSqueezeHud
    sw    $a0, 4($sp)
    lw    $a0, 4($sp)
    lw    $ra, 0($sp)
    lui   $t1, %hi(ws_shown3d)
    lhu   $t2, %lo(ws_shown3d)($t1)
1:  addiu $sp, $sp, 8
    bnez  $t2, put                      /* the image on screen is a 3D frame */
    lw    $t6, 4($a0)
    lui   $t7, 240
    ori   $t7, $t7, 512
    bne   $t6, $t7, put                 /* only the game's own 512x240 buffers */
    lh    $t6, 2($a0)
    addiu $a0, $t1, %lo(ws_pillar)
    sh    $t6, 2($a0)                   /* which of the two buffers */
put:
    j     0x800487B8
    nop

/* Sprite -> quad, second half (from CE_WsRect): t5 = q, v0 = y << 16, t1/t2 = squeezed
 * left/right, t7 = width - 1, t8 = height << 16, a3 = texture page. */
quad_tail:
    lw    $t3, 8($a1)                   /* sprite uv0 + clut */
    or    $v1, $v0, $t1
    sw    $v1, 8($t5)                   /* q[2] top left */
    or    $v1, $v0, $t2
    sw    $v1, 16($t5)                  /* q[4] top right */
    sw    $t3, 12($t5)                  /* q[3] uv0 + clut */
    addu  $v1, $t3, $t7
    andi  $v1, $v1, 0xFFFF
    sll   $at, $a3, 16
    or    $v1, $v1, $at
    sw    $v1, 20($t5)                  /* q[5] uv1 + texture page */
    addu  $v0, $v0, $t8
    or    $v1, $v0, $t1
    sw    $v1, 24($t5)                  /* q[6] bottom left */
    or    $v1, $v0, $t2
    sw    $v1, 32($t5)                  /* q[8] bottom right */
    andi  $v1, $t3, 0xFFFF
    srl   $t8, $t8, 8
    addu  $v1, $v1, $t8
    /* Polygon edges are exclusive: v+h samples the sprite's final row.
     * Only the unrepresentable page-edge endpoint 256 saturates to 255. */
    srl   $at, $v1, 16
    sll   $at, $at, 8
    subu  $v1, $v1, $at
    sw    $v1, 28($t5)                  /* q[7] uv2 */
    addu  $v1, $v1, $t7
    j     CE_WsNextPacket               /* the walk continues after the quad */
    sw    $v1, 36($t5)                  /* q[9] uv3 */

/* ---------------------------------------------------------------- 8003B8BC, 288 bytes */
/* Squeeze every 2D primitive in the frame's top ordering table (the game's HUD):
 *   polygons 20h..3Fh   every vertex
 *   tiles    60h..7Fh   the left edge; variable-size tiles also their width
 *   sprites  64h..67h   variable size and last in their packet: a textured quad from the
 *                       frame's packet buffer replaces them; otherwise (or without room)
 *                       only their left edge moves
 *   E1h                 remembered as the sprites' texture page
 *   00h/01h/E2h..E6h    skipped; anything else ends the packet (lines, fills, transfers)
 * Packets below the image end (libgpu's terminator) are not touched.
 * Uses caller-saved registers only; t9 keeps the return address.
 * Walk registers: a0 tag, a1 command, a2 packet end, a3 sprite texture page. */
    .section .ws_hud, "ax"
    .globl CE_WsSqueezeHud
CE_WsSqueezeHud:
    move  $t9, $ra
    lui   $at, 0x8007
    lw    $a0, 0x0314($at)
    move  $a3, $zero
    addiu $a0, $a0, 12                  /* entry 3 is drawn first */
packet:
    lui   $at, 0x8005
    ori   $at, $at, 0xF780
    sltu  $at, $a0, $at
    bnez  $at, CE_WsNextPacket
    lw    $t0, 0($a0)
    addiu $a1, $a0, 4
    srl   $t0, $t0, 24
    sll   $t0, $t0, 2
    addu  $a2, $a1, $t0
    .globl CE_WsCommand
CE_WsCommand:
    sltu  $at, $a1, $a2
    beqz  $at, CE_WsNextPacket
    nop
    lw    $t2, 0($a1)
    nop
    srl   $t3, $t2, 24                  /* command */
    addiu $at, $t3, -0x20
    sltiu $at, $at, 0x20
    beqz  $at, not_polygon
    andi  $t5, $t3, 0x10
    srl   $t5, $t5, 2                   /* gouraud: a colour word before later vertices */
    andi  $t6, $t3, 4                   /* textured: a uv word after each vertex */
    addiu $t6, $t6, 4
    addu  $t6, $t6, $t5                 /* bytes from one vertex to the next */
    andi  $t7, $t3, 8
    srl   $t7, $t7, 3
    j     CE_WsPolyScan                 /* full-width polygons are left alone */
    addiu $t7, $t7, 3                   /* 3 or 4 vertices */
    .globl CE_WsPolySqueeze
CE_WsPolySqueeze:
    addiu $a1, $a1, 4
vertex:
    lw    $v0, 0($a1)
    jal   CE_WsSx
    addiu $t7, $t7, -1
    andi  $v1, $v1, 0xFFFF
    srl   $v0, $v0, 16
    sll   $v0, $v0, 16
    or    $v0, $v0, $v1
    sw    $v0, 0($a1)
    bnez  $t7, vertex
    addu  $a1, $a1, $t6
    b     CE_WsCommand
    subu  $a1, $a1, $t5                 /* no colour word after the last vertex */
not_polygon:
    addiu $at, $t3, -0x60
    sltiu $at, $at, 0x20
    bnez  $at, CE_WsRect
    addiu $at, $t3, -0xE1
    bnez  $at, not_texpage
    andi  $at, $t2, 0x9FF
    move  $a3, $at
skip:
    b     CE_WsCommand
    addiu $a1, $a1, 4
not_texpage:
    sltiu $at, $t3, 2
    bnez  $at, skip
    addiu $at, $t3, -0xE2
    sltiu $at, $at, 5
    bnez  $at, skip
    .globl CE_WsNextPacket
CE_WsNextPacket:                        /* (the bnez delay slot above only loads t0) */
    lw    $t0, 0($a0)
    lui   $at, 0x00FF
    ori   $at, $at, 0xFFFF
    and   $t0, $t0, $at
    beq   $t0, $at, 1f
    lui   $at, 0x8000
    b     packet
    or    $a0, $t0, $at
1:  jr    $t9
    nop

/* ---------------------------------------------------------------- 800448CC, 288 bytes */
/* Rectangle at a1 (t2 = command word, t3 = command); continues the walk. */
    .section .ws_rect, "ax"
    .globl CE_WsRect
CE_WsRect:
    lw    $t0, 4($a1)                   /* xy */
    andi  $t4, $t3, 4
    addu  $t4, $t4, $a1                 /* size word at 8(t4) (after a sprite's uv word) */
    andi  $t5, $t3, 0x18                /* 1/8/16-pixel forms have no size word */
    sltiu $t6, $t5, 1
    sll   $t6, $t6, 2
    addu  $t6, $t6, $t4
    addiu $t6, $t6, 8                   /* next command */
    lw    $t8, 8($t4)
    move  $v0, $t0
    jal   CE_WsSx
    andi  $t7, $t8, 0x3FF               /* width */
    move  $t1, $v1                      /* left */
    jal   CE_WsSx
    addu  $v0, $t0, $t7
    move  $t2, $v1                      /* right */
    lw    $t8, 8($t4)                   /* the size word again (CE_WsSx uses t8) */
    srl   $v0, $t0, 16
    sll   $v0, $v0, 16                  /* y << 16 */
    andi  $v1, $t1, 0xFFFF
    or    $v1, $v1, $v0
    bnez  $t5, rect_done                /* fixed size: the corner only */
    sw    $v1, 4($a1)
    andi  $t5, $t3, 4
    srl   $t8, $t8, 16
    beqz  $t5, CE_WsTile
    sll   $t8, $t8, 16                  /* height << 16 */
sprite:
    bne   $t6, $a2, rect_done           /* the quad must end its packet */
    lui   $at, 0x8005
    lw    $t5, 0x2E10($at)              /* q = g_PrimNext */
    /* Game_Main has flipped parity: only parity^1's finished buffer belongs
     * to this draw. Accepting either half allowed conversion to spill into
     * the next frame, whose writes then made the old GPU chain cyclic. */
    lui   $at, 0x8006
    lw    $v1, -0x0398($at)            /* g_FrameParity (8005E7C8 + 14A0) */
    lui   $at, 0x8008
    bnez  $v1, 1f                      /* shown parity 1: finished half 0 */
    ori   $at, $at, 0x2048
    addiu $at, $at, 0x4B80             /* shown parity 0: finished half 1 */
1:  subu  $v1, $t5, $at
    sltiu $at, $v1, 0x4B80 - 40 + 1     /* room in this half only */
    beqz  $at, rect_done
    addiu $v1, $t5, 40
    lui   $at, 0x8005
    sw    $v1, 0x2E10($at)
    lw    $v1, 0($a0)                   /* q[0]: 9 words, then the packet's old successor */
    lui   $at, 0x0900
    sll   $v1, $v1, 8
    srl   $v1, $v1, 8
    or    $v1, $v1, $at
    sw    $v1, 0($t5)
    lw    $v1, 0($a1)                   /* q[1]: colour; sprite 64h..67h -> quad 2Ch..2Fh */
    lui   $at, 0x2C00
    sll   $v1, $v1, 6
    srl   $v1, $v1, 6
    or    $v1, $v1, $at
    sw    $v1, 4($t5)
    subu  $v1, $a1, $a0                 /* the packet keeps the words before the sprite */
    addiu $v1, $v1, -4
    sll   $v1, $v1, 22
    sll   $at, $t5, 8
    srl   $at, $at, 8
    or    $v1, $v1, $at
    sw    $v1, 0($a0)
    move  $a0, $t5                      /* the walk resumes from the quad's link */
    lbu   $v1, 8($a1)                  /* exclusive u+w; saturate page-edge 256 to 255 */
    andi  $t1, $t1, 0xFFFF
    addu  $v1, $v1, $t7
    srl   $v1, $v1, 8
    subu  $t7, $t7, $v1
    j     quad_tail
    andi  $t2, $t2, 0xFFFF
rect_done:
    j     CE_WsCommand
    move  $a1, $t6

/* ---------------------------------------------------------------- 8004F4C8, 116 bytes (80 + 36) */
/* Polygon at a1 (t5 gouraud bytes, t6 vertex stride, t7 vertices): a polygon that spans the
 * whole screen (some x <= 0 and some x >= 511: a fade, flash or full-width band) keeps its
 * coordinates; any other continues to CE_WsPolySqueeze. */
    .section .ws_poly, "ax"
    .globl CE_WsPolyScan
CE_WsPolyScan:
    addiu $t0, $a1, 4
    move  $t1, $t7
    move  $t2, $zero                    /* some x <= 0 */
    move  $t4, $zero                    /* some x >= 511 */
1:  lw    $v0, 0($t0)
    addiu $t1, $t1, -1
    sll   $v0, $v0, 21
    sra   $v0, $v0, 21
    slti  $at, $v0, 1
    or    $t2, $t2, $at
    slti  $at, $v0, 511
    xori  $at, $at, 1
    or    $t4, $t4, $at
    bnez  $t1, 1b
    addu  $t0, $t0, $t6
    and   $t2, $t2, $t4
    beqz  $t2, CE_WsPolySqueeze
    nop
    j     CE_WsCommand
    subu  $a1, $t0, $t5                 /* no colour word after the last vertex */

/* CE_WsCullFlag, continued (x saturated, Shorty's or Heat's stage, WIDESCREEN on; not the prison, 2026-11-18):
 * t0 = SZ3, t1 = H, t2 = IR1, s1 = K. Admit iff -X <= IR1*H <= X, X = 256*SZ3 + K. */
    .globl CE_WsCullSaturated
CE_WsCullSaturated:
    sll   $t3, $t0, 8
    addu  $t3, $t3, $s1                 /* X = 256 * SZ3 + K */
    mult  $t2, $t1
    mflo  $t2                           /* IR1 * H */
    addu  $t2, $t2, $t3
    sll   $t3, $t3, 1
    sltu  $t2, $t3, $t2                 /* 1 = outside: reject */
    jr    $ra
    sll   $v0, $t2, 31

/* ---------------------------------------------------------------- 8004BD18, 120 of 120 bytes */
/* Exe_FrameUpdateB 8002F314 (stage object visibility, 8002F1EC). On entry v0 = the GTE FLAG that
 * RotTransPers returned for the object's origin, v1 = its otz, s1 = the stage's cull scale K (loaded
 * from g_StageCullScale 80052E1C before the object loop, 8002F298; the loop only reads it, in the
 * divu of the bltz delay slot, and s1 is reassigned at 8002F42C after the loop), s3 = 80090000 (the
 * caller reads g_StageObject at -0x4898(s3)), and the GTE still holds that projection (IR1 = view x,
 * SZ3 = 4 * otz, H). The caller rejects the object when v0 < 0 and does not read v0 again (8002F33C
 * overwrites it); the range tests that follow read the clamped sx/sy at sp+0x70/0x72.
 *
 * Retail rejects on ANY error bit, including x saturation (|sx| clamped at 1024), which drops a large
 * object whose origin lies far outside the picture while its mesh reaches into it. The wide view
 * shows more of such objects (Shorty's tunnel, stage 5, object 14: sx -1251, otz 260).
 *
 * Only on the stages where that is visible (user, 2026-11-16 and 2026-11-18), WIDESCREEN on
 * (g_ViewAspectX 0x1334): BAG2 Shorty's (stage kind 5), BAG2 Heat's (kind 0, g_AddedStageTrack 0) and
 * Strike (1G)'s prison (stage id 18, the BAG1 port: an added stage on host kind 0, recognised by the song
 * the added-stage loader leaves in g_AddedStageTrack, 17; the other added stages on host 0 have 24..27,
 * which the loader writes on every host-0 load, after clearing it). Everywhere else, and with
 * WIDESCREEN off, v0 keeps retail's sign and s1 is not touched (on Comet's stage 2 the extra objects cost
 * frame time and showed nothing new).
 *  - The prison: s1 = K = 0x240000, three times host stage 0's 0xC0000 and the value retail itself gives
 *    Shorty's stage, and only a divide overflow (bit 17: the origin at the camera) rejects; x/y-saturated
 *    origins go to the caller's range test, which compares the clamped sx/sy (+-1024) with r = K/otz.
 *    Measured (notes/ws_heat_strike_20261118): its cell-block objects reach far from their origins; with
 *    0xC0000 the wide view lost up to 30,000 edge-band pixels, 2 x K still 1,500-3,500, 3 x K equalled
 *    every object admitted at 14 of 14 moments; 3 x K with the saturated bound below missed one near
 *    walkway wall in 60 moments, this rule none in 30. Frame cost +3k ticks a frame, no slow frame.
 *    K is set for every object (the caller reads it after this returns);
 *  - other stages, no error bit: accept (v0 >= 0 is returned shifted, still >= 0: bit 17 is clear).
 *  Shorty's and Heat's stages (K unchanged; the prison's rule cost Heat's stage 1.3-1.9 % slow frames):
 *  - divide overflow (bit 17) or y saturation (bit 13): reject, as retail (v0 < 0 as it is);
 *  - error bits without x saturation: accept (v0 shifted: bit 17 is clear here; the caller's range tests decide);
 *  - x saturated: admit the object only if its TRUE projected x lies within R = K/(4 otz) = K/SZ3 of
 *    the 512-wide picture, a quarter of the allowance the caller grants an unsaturated object.
 *    sx = 256 + IR1*H/SZ3, so |sx - 256| < 256 + R  <=>  -X < IR1*H < X, X = 256*SZ3 + K
 *    <=>  (unsigned)(IR1*H + X) <= 2X  (no division; the bound itself is admitted).
 *    Admitting every saturated object cost frame time: of 104 measured on stage 5, 2 changed the
 *    picture, at 1.8 and 2.5 times less than this distance (notes/widescreen_edges_20261113/HANDOFF.md
 *    section 12).
 * An admitted object has |sx| > 1024, hence R > 1024 and the caller's range test (r = 4R) passes.
 * track & 0xEE is 0 for tracks 0, 1, 16 and 17; host stage 0 only ever holds 0, 17 and 24..27. The caller
 * reads only v0's sign. cull_shorty is also the delay slot of the "neither stage" branch (on that reject
 * path it only writes t1). The x-saturated tail continues in .ws_poly (CE_WsCullSaturated).
 * Clobbers a0, t0..t3, at; s1 as above.
 * Home: the unreferenced PsyQ routine FUN_8004BD18 (an event/handler setup
 * that nothing calls; never reached in cold-boot, menu and match runs, 2026-11-13). */
    .section .ws_cull, "ax"
    .globl CE_WsCullFlag
CE_WsCullFlag:
    lui   $a0, %hi(g_ViewAspectX)       /* 0x8005: also the high half of g_AddedStageTrack */
    lw    $t0, -0x4898($s3)             /* g_StageObject */
    lbu   $t3, 0x2684($a0)              /* g_AddedStageTrack (80052684): 0 Heat's, 17 Strike (1G)'s prison */
    lhu   $a0, %lo(g_ViewAspectX)($a0)
    lbu   $t0, 0($t0)                   /* stage kind */
    andi  $t2, $t3, 0xEE                /* 0 = track 0 or 17 (host stage 0 has only 0, 17, 24..27) */
    addiu $a0, $a0, -0x1334             /* 0 = WIDESCREEN on */
    or    $t2, $t2, $t0
    or    $t2, $t2, $a0                 /* 0 = Heat's stage or Strike (1G)'s prison, WIDESCREEN on */
    bnez  $t2, 1f
    xori  $t0, $t0, 5                   /* 0 = Shorty's stage (delay slot) */
    beqz  $t3, cull_shorty              /* track 0: Heat's stage, Shorty's rules */
    andi  $at, $v0, 0x4000              /* SX2 saturated (delay slot) */
    lui   $s1, 0x0024                   /* the prison: K = 0x240000 */
cull_sign17:
    jr    $ra                           /* the prison; also any value whose bit 17 is known to be clear: */
    sll   $v0, $v0, 14                  /* the sign becomes bit 17, divide overflow */
1:  bgez  $v0, cull_sign17              /* no error bit (so bit 17 is clear): accept */
    andi  $at, $v0, 0x4000              /* SX2 saturated (delay slot) */
    bnez  $t0, cull_return              /* neither stage (or WIDESCREEN off, not Shorty's): reject, v0 < 0 */
cull_shorty:                            /* (also the delay slot above: harmless on the reject path) */
    srl   $t1, $v0, 13
    andi  $t1, $t1, 0x11                /* divide overflow (bit 17), SY2 saturated (bit 13) */
    or    $t1, $t1, $a0                 /* ... or WIDESCREEN off */
    bnez  $t1, cull_return              /* reject: v0 < 0 as it is */
    mfc2  $t0, $19                      /* SZ3 (delay slot) */
    beqz  $at, cull_sign17              /* x not saturated (and bit 17 clear): accept */
    cfc2  $t1, $26                      /* H (delay slot) */
    j     CE_WsCullSaturated
    mfc2  $t2, $9                       /* IR1 (delay slot) */
cull_return:
    jr    $ra
    nop

/* ---------------------------------------------------------------- 80056990, 72 bytes */
/* Variable-size tile (from CE_WsRect; t0 original xy, t1/t2 squeezed left/right, t7 width,
 * t8 height << 16, t4 + 8 size word, t6 next command). A tile spanning the whole screen
 * (fades, flashes) keeps its original position and size. */
    .section .ws_tile, "ax"
    .globl CE_WsTile
CE_WsTile:
    sll   $v0, $t0, 21
    sra   $v0, $v0, 21                  /* original x */
    addu  $at, $v0, $t7
    slti  $at, $at, 511
    bnez  $at, 1f                       /* right edge before 511: squeeze */
    slti  $at, $v0, 1
    beqz  $at, 1f                       /* left edge after 0: squeeze */
    nop
    sw    $t0, 4($a1)                   /* full width: undo the left-edge move */
    j     CE_WsCommand
    move  $a1, $t6
1:  subu  $v1, $t2, $t1                 /* the squeezed width */
    or    $v1, $v1, $t8
    sw    $v1, 8($t4)
    j     CE_WsCommand
    move  $a1, $t6
