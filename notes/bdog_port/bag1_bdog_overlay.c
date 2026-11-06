/*
 * bag1_bdog_overlay.c -- DECOMPILED BAG1 CODE: Burger Dog's character overlay (BAG1 id 13, "SHOP").
 *
 * This is NOT CE code and is not meant to be compiled into the game as it is. It is hand-written C
 * read from the disassembly of the original BAG1 USA overlay, instruction by instruction, with every
 * BAG1 address kept. It is the reference a BAG2 C port (like decomp/hamm/hamm_burger.c) is written
 * from. Behavioural comparison with Hamm's overlay: notes/bdog_port/OVERLAY_DIFF.md.
 *
 * Labels: Confirmed = read in the code (listing line cited by address); Likely = strong evidence,
 * not seen at runtime; Unknown = open.
 *
 * ---------------------------------------------------------------------------------------------
 * Source and layout (Confirmed)
 * ---------------------------------------------------------------------------------------------
 *   file       extracted/BAG1_USA/PLAYER1E/P_SHOPA1.DFS, child 3 ("DBI_", 5508 bytes)
 *   DBI_ head  +0 "DBI_", +4 body size 0x1578 (5496), +8 bss size 0x65 (101), body from +12
 *   P1 base    801DA778 (body 801DA778..801DBCF0, bss 801DBCF0..801DBD55)
 *   P2 file    P_SHOPB1.DFS child 3: the same code linked at 801DDF94. Every differing word is a
 *              relocated address except three (notes/bdog_port/extract.py + the word compare in
 *              OVERLAY_DIFF.md s1): body word 0 (0x17 P1 / 0x25 P2) and the two loads of the prop
 *              model pointer in burger_draw (80069380 P1 / 80069388 P2).
 *   Listings   notes/bdog_port/shop_usa_p1.lst (this overlay), ham_usa_p1.lst (Hamm's), made by
 *              ovl_listing.py from bin/ (extract.py). JP: shop_jpn_p1.lst (base 801D5888).
 *
 * Executable tables (SCUS_942.63, 14 entries per side: index = side*14 + BAG1 id). Index 13 = this
 * overlay's P1 entries, index 27 = P2 (Confirmed: values read from the exe; P2 = P1 + 0x381C).
 *
 *   table      role                          [13] P1    [27] P2    routine below
 *   80057EC4   node/track map                801DA7C8   801DDFE4   bdog_node_map
 *   800593B4   hand handler (clip type 1)    801DA84C   801DE068   bdog_hand
 *   80059424   attack (clip type 0x10)       801DAAE4   801DE300   bdog_attack
 *   80055924   per-frame hook                801DAD48   801DE564   bdog_frame
 *   80057F34   init                          801DB064   801DE880   bdog_init
 *   (Hamm, index 3 / 17: 801DA7C8 / 801DA8C0 / 801DAC14 / 801DAE78 / 801DB164, P2 +0x381C.)
 *   Internal routines (jal targets, Confirmed): bdog_blink 801DAC44, hit_update 801DB0B0,
 *   burger_dispatch 801DB4CC, burger_hold 801DB588, burger_rise 801DB664, burger_fall 801DB86C,
 *   burger_wobble 801DB9C8, burger_end 801DBB28, burger_draw 801DBBD4. 14 routines in all; there is
 *   no other code in the body (code 801DA7C8..801DBCD4, data before and after).
 *
 * BAG1 executable symbols used (Confirmed by reading the call sites; names as in
 * decomp/hamm/hamm_burger.c and decomp/heat1/overlay/heat1_attack.c):
 *   800774E8 u32 frame step          800674A4 u8 pause flag          800774E4 ordering table
 *   80069390 actor[side][2] (8 B/side; object 0 = the character, object 1 = Shorty's companion)
 *   80069380 prop model (P1; P2 overlay reads 80069388)
 *   80057E54 texture record pointer [side][14] (0x38 B/side; this overlay reads +0x34 = [side][13])
 *   80068758 per-side result record, 0x14 B: +6 u16 (& 0x80 = landed hit), +0xA s16 knock-down timer
 *   80068704 u32 (& 2: tested while the throw waits for its result; Likely "attack resolved")
 *   800979D4 stage object pointer; byte 0 = stage number (Likely; stage 11 = Robo-Z's per
 *            decomp/heat1/overlay/heat1_attack.c)
 *   80051B74 s16 sin table [4096]
 *   8004AE2C ApplyMatrixSV   8004BCEC RotMatrix   8004D044 MoveImage   800500FC rand
 *   800350E4 Sfx_Play        80035A30 billboard sprite (+ world matrix; 13 args, gaso_attack.c)
 *   80016988 prop matrices   8002DC18 prop draw
 *
 * Character work area fields (BAG1 offsets; BAG2 equivalents in decomp/hamm/hamm_burger.c):
 *   +2 u8 BAG1 id   +3 u8 side   +0x14 node array, 0x100 B per node: node+0x2C world matrix
 *   (rotation), node+0x40/+0x44/+0x48 its translation (read as s16), node+0xE8 child pointer
 *   +0x36B4 u8[] roots-1/2 track->node map   +0x36D2 u8[] root-3 map   +0x36F2/+0x36F3 two nodes
 *   +0x36F4 / +0x36FC s32 position x / z    +0x43B0 s32 current depth (Z) scale
 *   +0x43B8 s32 base X scale    +0x43C0 s32 base Z scale    +0x43E8 s16 Y squash (0x1000 = 1)
 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 x, y, z, pad; } SVECTOR;
typedef struct { s32 x, y, z, pad; } VECTOR;
typedef struct { s16 x, y, w, h; } RECT;

/* Texture record (0x30 B, as heat1_attack.c): +0x14 clut, +0x16 tpage, +0x28/+0x2A VRAM x/y. */
typedef struct { u8 pad0[0x14]; u16 clut, tpage; u8 pad1[0x10]; s16 vram_x, vram_y; u8 pad2[4]; } TexRec;

#define CHR_ID(c)      (((u8 *)(c))[2])
#define CHR_SIDE(c)    (((u8 *)(c))[3])
#define NODE(c, i)     ((u8 *)(c) + 0x14 + (i) * 0x100)
#define AT(p, o, t)    (*(t *)((u8 *)(p) + (o)))

extern u32 g_frame_step;                 /* 800774E8 */
extern u8 g_paused;                      /* 800674A4 */
extern u32 *g_ot;                        /* 800774E4 */
extern u8 *g_actor[2][2];                /* 80069390 */
extern u8 *g_prop_p1;                    /* 80069380 (P2 build: 80069388) */
extern TexRec *g_tex[2][14];             /* 80057E54 */
extern u8 g_result[2][0x14];             /* 80068758 */
extern u32 g_80068704;                   /* 80068704 */
extern u8 *g_stage;                      /* 800979D4 */
extern const s16 g_sin[4096];            /* 80051B74 */
extern void ApplyMatrixSV(void *m, const SVECTOR *v, SVECTOR *out);   /* 8004AE2C */
extern void RotMatrix(SVECTOR *r, MATRIX *m);                        /* 8004BCEC */
extern void MoveImage(RECT *r, int x, int y);                        /* 8004D044 */
extern int  rand(void);                                              /* 800500FC */
extern void Sfx_Play(int id, int a, int b, int c);                   /* 800350E4 */
extern void Billboard(int r, int g, int b, SVECTOR *pos, int u, int v, int clut, int w, int h,
                      int tpage, int size, int semi, u32 *ot);       /* 80035A30 */
extern void PropMatrices(u8 *prop, MATRIX *m, s32 *scale);           /* 80016988 */
extern void PropDraw(u8 *prop);                                      /* 8002DC18 */

#define SIN(a)          (g_sin[(a) & 0xFFF])
#define OPP(c)          (g_actor[CHR_SIDE(c) ^ 1][0])
#define OPP2(c)         (g_actor[CHR_SIDE(c) ^ 1][1])

/* =============================================================================================
 * Data inside the body (Confirmed: bytes of P_SHOPA1 child 3)
 * ============================================================================================= */

/* 801DA778: word 0x17 (P2: 0x25; Hamm 0x0D / 0x1B). No instruction reads it. Unknown meaning. */

/* 801DA77C: hit_update's switch table, cases 0..4 (P1 values; P2 + 0x381C). */
static void *const hit_cases[5] = {
    (void *)0x801DB0F0, (void *)0x801DB108, (void *)0x801DB1D4, (void *)0x801DB2B0, (void *)0x801DB298,
};
/* 801DA790: 0 */
/* 801DA794: burger_dispatch's switch table, motion 1..5. */
static void *const motion_cases[5] = {
    (void *)0x801DB510, (void *)0x801DB528, (void *)0x801DB540, (void *)0x801DB558, (void *)0x801DB570,
};
/* 801DA7A8: identity MATRIX (8 words: 0x1000,0,0x1000,0,0x1000,0,0,0), copied by burger_draw. */
static const MATRIX identity = { {{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, 0, {0, 0, 0} };

/* 801DBCD4..801DBCF3: four SVECTORs after the last instruction. The last one's z/pad lie in the
 * bss (801DBCF0..801DBCF3), which the DBI loader zeroes and nothing writes (Confirmed: no access
 * to 801DBCF0..801DBCF3 in the listing). */
static const SVECTOR attack_offset = { 0, -8800, 0, 0 };       /* 801DBCD4 (Hamm 801DBEA8: 0,-7200,0) */
static const SVECTOR fx_left_offset = { -2000, -10000, 3200, 0 };  /* 801DBCDC (Hamm 801DBEB0: 0,-4000,0) */
static const SVECTOR fx_right_offset = { -2000, -10000, 3200, 0 }; /* 801DBCE4 (Hamm 801DBEB8: 0,-4000,0) */
static const SVECTOR hold_offset = { 0, -8800, 0, 0 };         /* 801DBCEC (Hamm 801DBEC0: 0,-7200,0) */

/* =============================================================================================
 * State (bss 801DBCF0..801DBD55, zeroed by the loader on every overlay load). Every field below is
 * accessed in the listing at the address given; 801DBCF0..801DBD03 hold nothing but the z/pad of
 * hold_offset (Confirmed). Hamm's identical block is at +0x1D4 (801DBEC8..801DBF29).
 * ============================================================================================= */
static u8 eye_shown;         /* 801DBCF4  eye frame currently copied into the face (0/1/2) */
static u8 blink_on;          /* 801DBCF5  blink running */
static u8 blink_timer;       /* 801DBCF6  frames since the blink started */
static u8 blink_frame;       /* 801DBCF7  frame the blink asks for */
static struct {              /* 801DBD04 */
    VECTOR pos;              /* +0x00 burger position (world); burger_draw's matrix translation */
    VECTOR start;            /* +0x10 position when taken out / top of the rise */
    VECTOR scale;            /* +0x20 burger scale (x4 at draw) */
    s32 spin;                /* +0x30 Y spin angle while held/rising; wobble phase later */
    s32 phase;               /* +0x34 rise phase 0..0x400, then fall phase 0x400..0x800 */
    s32 spin_speed;          /* +0x38 */
    s32 phase_speed;         /* +0x3C */
} B;
static u8 motion;            /* 801DBD44  0 none, 1 hold, 2 rise, 3 fall, 4 wobble, 5 end, 6 done */
static s8 active;            /* 801DBD45  attack effect running (read with lb) */
static s8 flip;              /* 801DBD46  wobble half-cycle parity (read with lb) */
static s32 hit;              /* 801DBD48  hit state: -2 taken out, -1 thrown, 0..4 below */
static s32 wobbles;          /* 801DBD4C */
static s8 hits;              /* 801DBD50  landed hits this match (read with lb) */
static u8 left_node;         /* 801DBD51  = 9 after hand code 0; never changed (no hand swaps) */
static u8 right_node;        /* 801DBD52  = 10 after hand code 0; the burger hand */
static u8 fx_left;           /* 801DBD53  hot-dog sprite in the left hand (codes 0x514/0x515) */
static u8 fx_right;          /* 801DBD54  the same for the right hand (codes 0x516/0x517) */

static void bdog_hand(u8 *c, u32 code);
static void bdog_blink(u8 *c, int request);
static void hit_update(u8 *c);
static void burger_dispatch(u8 *c);

/* =============================================================================================
 * 801DA7C8  node/track map (exe 80057EC4[13]). Leaf routine, 33 instructions. Confirmed.
 * Writes only the entries below; the loader's defaults stay in the others (BAG2 port: 255).
 * ============================================================================================= */
void bdog_node_map(u8 *c)
{
    static const u8 roots12[11] = { 0, 1, 2, 3, 8, 9, 10, 11, 12, 13, 16 };  /* +0x36B4.. */
    static const u8 root3[6] = { 0, 2, 3, 10, 9, 8 };                        /* +0x36D2.. */
    int i;
    for (i = 0; i < 11; i++) c[0x36B4 + i] = roots12[i];
    for (i = 0; i < 6; i++) c[0x36D2 + i] = root3[i];
    c[0x36F2] = 8;          /* Hamm 12 (heat1_overlay.c: the node effects aim at, the head) */
    c[0x36F3] = 4;          /* Hamm 8 */
    /* Model (PLAYER2/P_SHOPA2.DFS child 0, 18 nodes, Confirmed from its link table): node 0 root
     * with children 1, 2, 3; 1 -> 4 -> {5, 6, 7}; 5 -> 10, 6 -> 9, 7 -> 8; nodes 11 and 12..17 are
     * two further roots. Nodes 8/9/10 are the three leaves under 4 (head / left hand / right hand,
     * Likely: 9 carries the hot dog, 10 the burger, 8 is +0x36F2 like Hamm's head 12). */
}

/* =============================================================================================
 * 801DA84C  hand handler (exe 800593B4[13]); a1 = code (clip type-1 events, the blink, init).
 * Confirmed. Codes: 0, 0x65..0x67, 0x514..0x517; any other code returns (no 1..6: no hand swaps).
 * The eye: one 10x80 VRAM-unit rectangle (40x80 texels, 4 bpp) of texture record [side][13]
 * (record 0 = the model TIM, child 4, at VRAM (704,256) P1 / (960,256) P2: Confirmed in
 * notes/bdog_port/bag1_billboard.c; the frames: notes/bdog_port/effect_bdog_page.png).
 * ============================================================================================= */
static void eye(u8 *c, int sx, int sy)          /* inlined three times in BAG1 + once in code 0 */
{
    TexRec *t = g_tex[CHR_SIDE(c)][13];         /* lw 0x34(80057E54 + side*0x38) */
    RECT r;
    r.x = t->vram_x + sx;
    r.y = t->vram_y + sy;
    r.w = 0xA;
    r.h = 0x50;
    MoveImage(&r, t->vram_x + 0x14, t->vram_y);  /* destination: the live eye */
}

static void bdog_hand(u8 *c, u32 code)
{
    switch (code) {
    case 0x65:                                   /* 801DA8D0: frame 0, open */
        if (eye_shown == 0) return;
        eye(c, 0x1E, 0xA0);
        eye_shown = 0;
        return;
    case 0x66:                                   /* 801DA948: frame 1, half closed */
        if (eye_shown == 1) return;
        eye(c, 0x14, 0x50);
        eye_shown = 1;
        return;
    case 0x67:                                   /* 801DA9A4: frame 2, closed */
        if (eye_shown == 2) return;
        eye(c, 0x14, 0xA0);
        eye_shown = 2;
        return;
    case 0x514: fx_left = 0; return;             /* 801DAA1C */
    case 0x515: fx_left = 1; return;             /* 801DAA24 */
    case 0x516: fx_right = 0; return;            /* 801DAA34 */
    case 0x517: fx_right = 1; return;            /* 801DAA40 */
    case 0:                                      /* 801DAA4C: reset */
        eye(c, 0x1E, 0xA0);                      /* unconditional, frame 0 */
        eye_shown = 0;
        fx_left = 0;
        fx_right = 0;
        left_node = 9;                           /* no node child pointer or root-3 entry written */
        right_node = 10;
        return;
    default:
        return;
    }
}

/* =============================================================================================
 * 801DAC44  blink (called by bdog_frame once per elapsed frame and by bdog_init with -1).
 * Byte-identical logic to Hamm's 801DAD74 (normalised diff ratio 1.000). Confirmed.
 * ============================================================================================= */
static void bdog_blink(u8 *c, int request)
{
    if (request == -1) {
        blink_on = 0;
        blink_timer = 0;
        blink_frame = 0;
    } else if (request == 1 && blink_on == 0) {
        blink_on = 1;
        blink_timer = 0;
    }
    if (blink_on != 1) return;
    if (blink_timer < 6)       blink_frame = 1;
    else if (blink_timer < 12) blink_frame = 2;
    else if (blink_timer < 18) blink_frame = 1;
    else                       blink_frame = 0;
    bdog_hand(c, blink_frame + 0x65);
    blink_timer += (u8)g_frame_step;             /* lbu of 800774E8: the low byte */
    if (blink_frame == 0) blink_on = 0;
}

/* =============================================================================================
 * 801DAAE4  attack (exe 80059424[13]): a1 = type-0x10 event value, a2 = frames left in the clip
 * request. Byte-for-byte the same instructions as Hamm's 801DAC14 (only the data it reads differ:
 * right_node is 10 instead of Hamm's current right hand, attack_offset y -8800 instead of -7200).
 * Confirmed. His clip 63 sends value 1 at frame 15 and value 2 at frame 34 (as Hamm's).
 * ============================================================================================= */
void bdog_attack(u8 *c, int value, int frames)
{
    u8 *n = NODE(c, right_node);
    SVECTOR v;

    active = 1;
    ApplyMatrixSV(n + 0x2C, &attack_offset, &v);
    B.pos.x = B.start.x = (s16)(v.x + AT(n, 0x40, s16));
    B.pos.y = B.start.y = (s16)(v.y + AT(n, 0x44, s16));
    B.pos.z = B.start.z = (s16)(v.z + AT(n, 0x48, s16));
    if (value == 1) {                    /* take the burger out */
        B.scale.x = 0x60;
        B.scale.y = 0x40;
        B.scale.z = 0x60;
        B.spin_speed = 0xA0;
        motion = 1;
        flip = 0;
        B.spin = 0;
        B.phase = 0;
        hit = -2;
    }
    if (value == 2) {                    /* throw it */
        /* div without a zero check (no break/teq emitted): frames == 16 is undefined on R3000 */
        B.phase_speed = 0x400 / (s16)(frames - 16);
        motion = 2;
        hit = -1;
        wobbles = 0;
    }
    /* any other value: only active and the positions are set */
}

/* =============================================================================================
 * 801DAD48  per-frame hook (exe 80055924[13]). Confirmed. Same structure as Hamm's 801DAE78;
 * only the two billboard calls differ (texture record, u/v/size/CLUT and the size formula).
 * ============================================================================================= */
static void hot_dog(u8 *c, int node, const SVECTOR *offset)
{
    u8 *n = NODE(c, node);
    TexRec *t = g_tex[CHR_SIDE(c)][13];
    SVECTOR p;
    ApplyMatrixSV(n + 0x2C, offset, &p);
    p.x += AT(n, 0x40, s16);
    p.y += AT(n, 0x44, s16);
    p.z += AT(n, 0x48, s16);
    /* (r, g, b, pos, u, v, clut, w, h, tpage, size, semi, ot). The sprite is the hot dog at u 0,
     * v 0x6D (64x47) with CLUT row +5 of the model TIM (render: notes/bdog_port/effect_bdog.png).
     * size = base X scale * 64 / 88 (mult by 0x2E8BA2E9, >>4 of HI, minus the sign: truncating
     * division by 88), i.e. 64 at his own BAG1 scale 800558FC[13] = 88. */
    Billboard(0x80, 0x80, 0x80, &p, 0, 0x6D, (u16)(t->clut + 0x140), 0x40, 0x2F, t->tpage,
              (AT(c, 0x43B8, s32) << 6) / 88, 0, g_ot);
}

void bdog_frame(u8 *c)
{
    u32 i;
    for (i = 0; i < g_frame_step; i++)          /* start a blink with chance 1/256 per frame */
        bdog_blink(c, ((rand() & 0xFF) == 0 && !g_paused) ? 1 : 0);

    if (fx_left)  hot_dog(c, left_node, &fx_left_offset);    /* 801DADCC */
    if (fx_right) hot_dog(c, right_node, &fx_right_offset);  /* 801DAEE0 */

    if (active == 1) {                                       /* 801DAFF8 */
        if (hit == -1 && (g_80068704 & 2)) hit = 0;
        hit_update(c);
        burger_dispatch(c);
    }
}

/* =============================================================================================
 * 801DB064  init (exe 80057F34[13]). Confirmed. No node copies (Hamm copies 15->19, 18->20,
 * 15->21, 18->22 here, for his hand swaps).
 * ============================================================================================= */
void bdog_init(u8 *c)
{
    bdog_hand(c, 0);
    bdog_blink(c, -1);
    active = 0;
    motion = 0;
    hits = 0;
    /* hit is not reset here (as Hamm); value 1 of the next attack sets it to -2. */
}

/* =============================================================================================
 * 801DB0B0  hit_update: the victim's flattening. Called every frame while active (paused too).
 * Same instructions as Hamm's 801DB2F8 except the sound id (0x1D04 vs 0x1306, the same sample:
 * OVERLAY_DIFF.md s6). Confirmed. switch through 801DA77C on (u32)hit < 5; -2/-1 do nothing.
 * ============================================================================================= */
static void hit_update(u8 *c)
{
    int os = CHR_SIDE(c) ^ 1;
    u8 *o = g_actor[os][0];
    u8 *o2;
    s32 z;

    switch ((u32)hit) {
    case 0:                                          /* 801DB0F0: one frame's delay */
        hit++;
        break;
    case 1:                                          /* 801DB108 */
        Sfx_Play(0x1D04, -1, -1, -1);                /* his bank, sound 4 */
        if (*(u16 *)(g_result[os] + 6) & 0x80) {     /* landed */
            hit = 2;
            hits++;
            AT(o, 0x43E8, s16) = 0;                  /* pancake */
            if (CHR_ID(o) == 5) AT(OPP2(c), 0x43E8, s16) = 0;   /* Shorty's companion too */
        } else {
            hit = 3;                                 /* dodged / countered */
        }
        break;
    case 2:                                          /* 801DB1D4: wait for the knock-down timer */
        if (*(s16 *)(g_result[os] + 0xA) > 0) return;
        hit = 4;
        if (AT(o, 0x43E8, s16) != 0) return;
        AT(o, 0x43E8, s16) = 0x1000;                 /* pops up ... */
        AT(o, 0x43B0, s32) = 0x18;                   /* ... thin (depth 24) */
        if (CHR_ID(o) == 5) {
            o2 = OPP2(c);
            AT(o2, 0x43E8, s16) = 0x1000;
            AT(o2, 0x43B0, s32) = 6;
        }
        break;
    case 4:                                          /* 801DB298 */
        if (hits >= 2) {                             /* repeat hit: keep the thin depth */
            if (CHR_ID(o) == 12) {                   /* Columbo: depth 8 */
                z = AT(o, 0x43B0, s32) += g_frame_step;
                if (z < 8) return;
                active = 0;
                AT(o, 0x43B0, s32) = 8;
                return;
            }
            z = AT(o, 0x43B0, s32) += g_frame_step;
            if (z >= 0x18) { active = 0; AT(o, 0x43B0, s32) = 0x18; }
            if (CHR_ID(o) != 5) return;
            o2 = OPP2(c);
            z = AT(o2, 0x43B0, s32) += g_frame_step;
            if (z >= 6) AT(o2, 0x43B0, s32) = 6;
            return;
        }
        /* first hit: fall through to the regrowth */
    case 3:                                          /* 801DB2B0: regrow to the base depth */
        z = AT(o, 0x43B0, s32) += g_frame_step;
        if (z >= AT(o, 0x43C0, s32)) {
            AT(o, 0x43B0, s32) = AT(o, 0x43C0, s32);
            active = 0;
        }
        if (CHR_ID(o) == 5) {
            o2 = OPP2(c);
            z = AT(o2, 0x43B0, s32) += g_frame_step;
            if (z >= AT(o2, 0x43C0, s32)) AT(o2, 0x43B0, s32) = AT(o2, 0x43C0, s32);
        }
        break;
    }
}

/* =============================================================================================
 * Burger motion (801DB4CC dispatch through 801DA794). All identical to Hamm's 801DB714..801DBDA8
 * except burger_rise (height) and the hand offset vector burger_hold reads. Confirmed.
 * ============================================================================================= */
static void burger_hold(u8 *c);
static void burger_rise(u8 *c);
static void burger_fall(u8 *c);
static void burger_wobble(void);
static void burger_end(u8 *c);
static void burger_draw(void);

static void burger_dispatch(u8 *c)                  /* 801DB4CC */
{
    switch ((s8)(motion - 1)) {                     /* (u32) < 5, else nothing (motion 0 / 6) */
    case 0: burger_hold(c);  burger_draw(); break;
    case 1: burger_rise(c);  burger_draw(); break;
    case 2: burger_fall(c);  burger_draw(); break;
    case 3: burger_wobble(); burger_draw(); break;
    case 4: burger_end(c); break;
    }
}

static void aim_at_opponent(u8 *c)                  /* inlined in burger_rise / burger_fall */
{
    u8 *o = OPP(c);
    B.pos.x = AT(o, 0x36F4, s32);
    B.pos.z = AT(o, 0x36FC, s32);
    if (CHR_ID(o) == 10)                            /* Capoeira (two dancers): between them */
        B.pos.x = AT(o, 0x36F4, s32) + (CHR_SIDE(o) == 0 ? -0x100 : 0x100);
}

/* 801DB588: in the right hand (node 10), spinning. */
static void burger_hold(u8 *c)
{
    u8 *n = NODE(c, right_node);
    SVECTOR v;
    if (g_paused) return;
    ApplyMatrixSV(n + 0x2C, &hold_offset, &v);
    B.pos.x = (s16)(v.x + AT(n, 0x40, s16));
    B.pos.z = (s16)(v.z + AT(n, 0x48, s16));
    B.pos.y = (s16)(v.y + AT(n, 0x44, s16));
    B.spin += B.spin_speed * g_frame_step;
    if (B.spin >= 0x1000) B.spin -= 0x1000;
}

/* 801DB664: thrown up. THE behavioural difference from Hamm's 801DB8AC: the rise height, with a
 * stage-11 branch Hamm does not have. Peak above the start: 4096*25/64 = 1600 (Hamm 4096*5/32 =
 * 640); on stage 11 4096*5/16 = 1280. */
static void burger_rise(u8 *c)
{
    s32 s;
    if (g_paused) return;
    B.phase += B.phase_speed * g_frame_step;
    if (B.phase >= 0x400) B.phase = 0x400;
    s = SIN(B.phase);
    if (g_stage[0] == 11)
        B.pos.y = B.start.y + ((s * 5) >> 4);       /* 801DB6D4 */
    else
        B.pos.y = B.start.y + ((s * 25) >> 6);      /* 801DB704 (Hamm: (s * 5) >> 5, no branch) */
    B.spin += B.spin_speed * g_frame_step;
    if (B.spin >= 0x1000) B.spin -= 0x1000;
    B.spin_speed -= 10;
    if (B.spin_speed < 0) B.spin_speed = 0;
    if (B.phase == 0x400) {
        motion = 3;
        B.spin = 0;
        B.start.y = B.pos.y;
        aim_at_opponent(c);
    }
}

/* 801DB86C: drops onto the opponent from the top of the rise to height 0, at 0x40/frame. */
static void burger_fall(u8 *c)
{
    if (g_paused) return;
    B.phase += g_frame_step << 6;
    if (B.phase >= 0x800) B.phase = 0x800;
    B.pos.y = (SIN(B.phase) * B.start.y) >> 12;
    aim_at_opponent(c);
    if (B.phase == 0x800) motion = 4;
    B.scale.x = B.scale.y = B.scale.z = 0x180;
}

/* 801DB9C8: squash-and-stretch on the opponent, 5 half cycles of 0x800/0x40 = 32 frames. */
static void burger_wobble(void)
{
    s32 s, up, down, n;
    if (g_paused) return;
    B.spin += g_frame_step << 6;
    if (B.spin >= 0x800) {
        B.spin = 0;
        n = wobbles;
        wobbles = n + 1;
        flip ^= 1;
        if (n >= 4) motion = 5;
    }
    s = SIN(B.spin);
    up = (s * 0x60 + 0x182000) >> 12;
    down = (0x182000 - s * 0x60) >> 12;
    if (flip == 0) { B.scale.x = B.scale.z = up;   B.scale.y = down; }
    else           { B.scale.x = B.scale.z = down; B.scale.y = up; }
}

/* 801DBB28: the burger is gone; the victim is unsquashed and set thin, unconditionally (also
 * after a dodge, if the effect is still active then). Not gated by the pause flag. */
static void burger_end(u8 *c)
{
    u8 *o = OPP(c);
    AT(o, 0x43E8, s16) = 0x1000;
    AT(o, 0x43B0, s32) = 0x18;
    if (CHR_ID(o) == 5) {
        AT(OPP2(c), 0x43E8, s16) = 0x1000;
        AT(OPP2(c), 0x43B0, s32) = 6;
    }
    motion = 6;
}

/* 801DBBD4: the burger prop (P_SHOPA2.DFS child 2, byte-identical to Hamm's P_HAM_A2 child 2). */
static void burger_draw(void)
{
    MATRIX m = identity;                            /* 8 words from 801DA7A8 */
    s32 scale[3];
    SVECTOR r;
    scale[0] = B.scale.x << 2;
    scale[1] = B.scale.y << 2;
    scale[2] = B.scale.z << 2;
    m.t[0] = B.pos.x;
    m.t[1] = B.pos.y;
    m.t[2] = B.pos.z;
    if ((u32)(motion - 1) < 2) {                    /* held or rising: spin about Y */
        r.x = 0x100;
        r.y = (s16)B.spin;
        r.z = 0;
        RotMatrix(&r, &m);
    }
    PropMatrices(g_prop_p1, &m, scale);             /* P2 build: 80069388 */
    PropDraw(g_prop_p1);
}
