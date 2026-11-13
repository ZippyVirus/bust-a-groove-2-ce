/*
 * kittyn1_attack.c -- BAG1 Kitty-N's attack (her boomerang and its glow), her blink and face frames, ported to her
 * BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Kitty-N's own effect code (USA disc); no BAG2 Kitty-N effect code (the claw,
 * decomp/kitty) runs.
 *
 * What it does (read from the BAG1 code below; not yet seen in either game):
 *   - Attack (BAG1 clip 63 sends attack event 0 on frame 76; the value is ignored, the remaining frames of the clip
 *     request (a2) time the flight): her prop (BAG1 P_KITYA2 child 2, a one-node model: the boomerang) leaves the
 *     node her hand codes 4..6 last chose (BAG1 801DC8E8: 25 / 27 / 29; 0, her hips, until one arrives) and flies on
 *     a horizontal half circle around the midpoint between that node and the opponent's +0x80B node (BAG1
 *     +0x36F3, every dancer's chest-type node), rising or falling on a half sine to the target's height, and
 *     arrives after `frames` frames. Then it comes back on the other half circle, which is re-aimed at her hand node
 *     every frame (it homes in on her hand as she moves), and is gone after 2 x `frames` frames. It spins about its
 *     axis 256 per frame, tilted 0xE80 about x and turned along its direction of flight, drawn at scale 0x600
 *     (BAG2: x base scale / 121) with the BAG2 prop draw. While it flies (not while paused) a glow is drawn with it:
 *     a 16-sided additive fan, centre (FF, A0, A0) fading to black at the rim, radius 30000 / depth (BAG2: x base
 *     scale / 121), x stretched by 512/320, at the boomerang offset by (0x400, 0x200, 0) along her hand node's axes.
 *     BAG1's effect never reads the attack's result: the victim's reaction (state 201, effect 2 = hearts, BAG1
 *     table 80054E78[7]) is the executable's.
 *     Parry (NEW CE code, 2026-11-13, decomp/ports/port_reflect.h, after native Heat_CheckArrival 801CC860): when
 *     the opponent counters, on the judgement frame the boomerang turns from wherever it is and flies, on the same
 *     kind of half circle, at the attacker's +0x80B node, arriving port_reflect_arrive() frames later (the native
 *     wait + flight; a boomerang does not wait hidden, it flies slower), where it is gone. A re-counter sends it
 *     back the same way. The forward flight is BAG1's, unchanged.
 *   - Blink: chance 1/256 per frame step: face frames 1, 2, 1, 0 for 6 counts each at both face places (hand codes
 *     101..103 and 104..106): 24 x 88 VRAM units from her second model TIM (record 1: frame 0 at (0, 0), 1 at
 *     (+0x18, 0), 2 at (0, +0x58)) onto her first (record 0) at (0, 0) and (0, +0x58). No costume test (BAG1 has
 *     none).
 *
 * Source: BAG1 USA PLAYER1E/P_KITYA1.DFS, DBI_ child 3, body loaded at 801DA778 (8156 bytes, bss 524 from 801DC754;
 * P2 copy P_KITYB1 at 801DDF94, which differs only in the prop pointer it reads, 80069388; costume 2 P_KITYA3 /
 * P_KITYB3 identical). Map (Confirmed, disassembly notes/kittyn1_port/overlay/usa_kitty_p1.lst):
 *   kittyn1_effect_attack <- 801DBA84 (BAG1 table 80059424[7])
 *   boomerang_update     <- 801DBCB0 (static table 801DC74C[0], g_paused == 0)
 *   boomerang_draw       <- 801DBF90 (static table 801DC74C[1], g_paused == 1; also called by the update)
 *   glow                 <- 801DC098 (called by the update)
 *   kittyn1_blink        <- 801DC3C0
 *   kittyn1_effect_frame <- 801DC4E4 (BAG1 table 80055924[7])
 *   kittyn1_effect_reset <- 801DC5C0, state part (BAG1 table 80057F34[7])
 *   kittyn1_face         <- hand handler 801DB65C cases 0, 101..106 (MoveImage of face frames)
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/kittyn1_overlay.py; BAG1 USA -> BAG2):
 *   frame step / pause   800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   actors               80069390 -> g_actor (Confirmed)
 *   prop object          80069380 (P1) / 80069388 (P2) -> g_prop[side][0] = 80060E20 / 80060E28 (Confirmed: both
 *                        loaders store side 0 / 1 there, BAG1 80039924 / 8003992C, BAG2 80031324 / 80031330)
 *   prop draw            8001E0A8-free: 80016988 -> PropMatrices 80013430, 8002DC18 -> PropDraw 80029D84, with
 *                        BAG2's prop draw set-up (screen x her +0x14C4, light +0x155C, colour +0x157C, back colour
 *                        +0x159C), as Hamm's / Burger Dog's burger and BAG2 Kitty-N's own claw (801D5A88..) (Likely)
 *   ordering table       800774E4 -> g_ot; packets 80056D48 -> g_prim_next (Confirmed)
 *   sine table           80051B74 -> g_sin 8004F800 (byte-identical; cos at +0x400 entries)
 *   texture records      80057E54[side][7] -> g_tex_slots[side][id] (0x30-byte records: record 0 pixel x/y
 *                        +0x28/+0x2A, record 1 pixel x/y +0x58/+0x5A)
 *   nodes                inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0; world matrix +0x2C in both,
 *                        translation +0x40
 *   target node          +0x36F3 -> +0x80B
 *   base scale x         +0x43B8 -> +0x1514
 *   side                 +3 -> +5
 *   functions            BAG1 USA -> BAG2: ratan2 8004C45C -> 8004765C, SquareRoot0 8004A48C -> 800452DC,
 *                        RotMatrix 8004BCEC -> 800465CC, ApplyMatrixSV 8004AE2C -> 80045D7C, RotTransPers 8004B47C
 *                        -> 800460AC, rcos 80049EEC -> 8004509C, rsin 80049E1C -> 80044FCC, SetPolyG3 8004FAAC ->
 *                        8004AE0C, SetSemiTrans 8004FA0C -> 8004AD9C, GetTPage 8004F96C -> 8004ACFC, SetDrawTPage
 *                        8004FBEC -> 8004AF6C, MoveImage 8004D044 -> 800482F4, Rand 800500FC -> 8004B5DC
 *                        (tools/test_kittyn1_overlay.py)
 *
 * BAG2 frames (NEW CE, Likely): BAG1 has one world; BAG2 keeps each dancer's nodes in that dancer's frame (+0x14C4,
 * rotation and translation; BAG2 Kitty-N's claw draws at the victim with the victim's frame, BAG2 Heat splits his
 * effects the same way). Everything here is drawn in her frame, so the opponent's node position is carried from
 * the opponent's frame into hers (own_point); with equal frames that is the position itself.
 *
 * BAG1 lengths (docs/PORTING_BAG1.md s4, Pinky's rule): the arc is made of node positions (no conversion); the
 * boomerang's draw scale 0x600 and the glow size 30000 are BAG1 world sizes for her BAG1 actor scale 121
 * (800558FC[7]) and are converted by her base scale +0x1514 / 121 (bag1_len). The glow offset goes through her hand
 * node's matrix, which carries her BAG2 scale already.
 *
 * Deviations: divisions by 0 give 0 (GCC's R3000 code traps; BAG1's divu did not); no prop object: no boomerang
 * drawn (the flight still runs); no texture records: no face frames; the glow's ordering-table slot otz + 4 is
 * capped at the last of BAG2's 0x1001 entries (8006EE88).
 *
 * Kept as BAG1 has it (Confirmed by the code, look at it in the emulator): the glow is projected with the GTE
 * matrices the prop draw leaves (the boomerang node's screen matrix, BAG1 8002DB98 / BAG2 80029CD8 SetRotMatrix /
 * SetTransMatrix of prop +0x6C), not with a plain world -> screen matrix.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                  /* libgpu POLY_G3, 0x1C bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
} POLY_G3;

typedef struct {                  /* libgpu DR_TPAGE, 8 bytes */
    u32 tag;
    u32 code[1];
} DR_TPAGE;

_Static_assert(sizeof(POLY_G3) == 0x1C, "POLY_G3");
_Static_assert(sizeof(DR_TPAGE) == 8, "DR_TPAGE");

#include "kittyn1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/kittyn1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 a);
extern s32 rcos(s32 a);
extern s32 rsin(s32 a);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern void Copy32Bytes(void *d, const void *s);
extern void SetColorMat(void *m);
extern void SetBackColor(int r, int g, int b);
extern void PropMatrices(void *prop, MATRIX *m, VECTOR *scale);
extern void PropDraw(void *prop);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *out);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void SetPolyG3(void *p);
extern void SetSemiTrans(void *p, int abe);
extern u16 GetTPage(int tp, int abr, int x, int y);
extern void SetDrawTPage(void *p, int dfe, int dtd, int tpage);
extern int MoveImage(RECT *r, int x, int y);
extern int Rand(void);

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table (0x1001 entries) */
extern u8 *g_prim_next;                  /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], cos at [a + 0x400], a < 0x1000 */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */
extern u8 *g_actor[2][2];                /* [side][object] */
extern u8 *g_prop[2][2];                 /* 80060E20: [side][0] = the side's prop object */
extern u8 *volatile g_light;             /* 80060CB8: light matrix the prop draw uses */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_TARGET_NODE 0x80B   /* BAG1 +0x36F3 */
#define CHAR_STAGE_MAT   0x14C4  /* drawing frame */
#define CHAR_SCALE_X     0x1514  /* base scale, BAG1 +0x43B8 */
#define CHAR_LIGHT       0x155C
#define CHAR_COLOR       0x157C
#define CHAR_BACK        0x159C
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_MAT         0x2C    /* world matrix (both games) */
/* texture records */
#define TEX0_X           0x28
#define TEX0_Y           0x2A
#define TEX1_X           0x58
#define TEX1_Y           0x5A

#define BAG1_SCALE       121     /* BAG1 800558FC[7]: her BAG1 lengths are sized for it */
#define OT_LAST          0x1000
#define FACE_W           0x18
#define FACE_H           0x58

/* BAG1 801DC8F4..801DC95E (the boomerang) and the rest of her bss. Zero-initialised data in the overlay image
 * (-fno-zero-initialized-in-bss), so every overlay load starts clean. */
typedef struct {
    s32 pos[3];            /* 801DC8F4: where it is */
    s32 pad0c;
    s32 mid[3];            /* 801DC904: centre of the half circle */
    s32 pad1c;
    SVECTOR rot;           /* 801DC914: 0xE80 (tilt), heading, spin */
    s16 pad28;             /* 801DC91C: set to 0 at the throw, never read */
    s16 progress;          /* 801DC91E: 0..0x800 out, 0x800..0x1000 back */
    s16 base;              /* 801DC920: angle of the start seen from the centre */
    s16 vphase;            /* 801DC922: the height's sine phase */
    s16 vphase0;           /* 801DC924: reset value of vphase (0) */
    s16 radius;            /* 801DC926 */
    s16 half_height;       /* 801DC928 */
    s16 speed;             /* 801DC92A: 0x800 / frames */
    s32 pad38[2];          /* 801DC92C: unused */
    s32 start[3];          /* 801DC934 */
    s32 pad4c;
    s32 target[3];         /* 801DC944 */
    s32 pad5c;
} Boomerang;
_Static_assert(sizeof(Boomerang) == 0x60, "BAG1 boomerang record 801DC8F4..801DC954");

static struct {
    Boomerang b;
    s32 glow_size;         /* 801DC958: 30000 */
    u8 glow_rgb[3];        /* 801DC95C: FF A0 A0 */
    u8 active;             /* 801DC954 */
    u8 face[2];            /* 801DC7D8 / 801DC7D9 */
    u8 blink_on;           /* 801DC8E4 */
    u8 blink_t;            /* 801DC8E5 */
    u8 blink_f;            /* 801DC8E6 */
    u8 hand;               /* 801DC8E8: the boomerang's hand node */
    u8 reflected;          /* NEW CE: 1 while the boomerang flies a reflect (one way, no return) */
    PortPair R;            /* NEW CE: the attack's source/target (port_reflect.h) */
} S = {{{0}}};

/* BAG1 data 801DAAA8..801DAAD7 and 801DC744..801DC753 */
static const VECTOR prop_scale = {0x600, 0x600, 0x600, 0};          /* 801DAAA8 */
static const MATRIX prop_identity = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, 0, {0, 0, 0}}; /* 801DAAB8 */
static const SVECTOR glow_offset = {0x400, 0x200, 0, 0};            /* 801DC744 */

NOINLINE static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

/* 32-bit wrapping product, as the R3000's mflo. */
static inline s32 mul(s32 a, s32 b)
{
    return (s32)((u32)a * (u32)b);
}

/* x % 0x1000 the way BAG1 computes it (C remainder: `bgez; addiu 0xFFF; sra 12; sll 12; subu`). */
static inline s16 wrap4096(s32 x)
{
    return (s16)(x - (((x < 0 ? x + 0xFFF : x) >> 12) << 12));
}

static inline s32 iabs(s32 x)
{
    return x < 0 ? -x : x;
}

/* ((centre << 12) + sine * length) >> 12, BAG1's wrapping `sll 12; addu; sra 12` (801DBEE8..801DBF60). */
static inline s32 arc(s32 centre, s32 sine, s32 length)
{
    return (s32)(((u32)centre << 12) + (u32)mul(sine, length)) >> 12;
}

/* A BAG1 world length at her current BAG2 size (decomp/pinky/overlay/pinky_tarot.c bag1_len). */
NOINLINE static s32 bag1_len(u8 *c, s32 v)
{
    s32 base = AT(c, CHAR_SCALE_X, s32);

    return base > 0 ? quot(v * base, BAG1_SCALE) : v;
}

static inline u8 *records(u8 *c)
{
    return g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
}

static inline u8 *node(u8 *a, int n)
{
    return AT(a, CHAR_NODES, u8 *) + n * NODE_SIZE;
}

static inline MATRIX *node_mat(u8 *a, int n)
{
    return (MATRIX *)(node(a, n) + NODE_MAT);
}

/* NEW CE: the translation of node n of dancer a, carried into dancer c's frame (+0x14C4: world = R p + t, R
 * orthonormal, so p' = R_c^T (R_a p + t_a - t_c)). */
NOINLINE static void own_point(u8 *c, u8 *a, int n, s32 *out)
{
    MATRIX *p = node_mat(a, n), *fa = (MATRIX *)(a + CHAR_STAGE_MAT), *fc = (MATRIX *)(c + CHAR_STAGE_MAT);
    s32 w[3];
    int i;

    if (a == c) {
        for (i = 0; i < 3; i++)
            out[i] = p->t[i];
        return;
    }
    for (i = 0; i < 3; i++)
        w[i] = ((fa->m[i][0] * p->t[0] + fa->m[i][1] * p->t[1] + fa->m[i][2] * p->t[2]) >> 12) + fa->t[i] - fc->t[i];
    for (i = 0; i < 3; i++)
        out[i] = (fc->m[0][i] * w[0] + fc->m[1][i] * w[1] + fc->m[2][i] * w[2]) >> 12;
}

static void add_prim(u32 *ot, void *pk)
{
    u32 *tag = (u32 *)pk;

    *tag = (*tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* ---- the boomerang ------------------------------------------------------------------------------------------- */

/* Centre of the half circle between start and target, and the start's angle seen from it (BAG1 801DBAEC..801DBC20,
 * repeated at 801DBD48..801DBDF0). */
static void aim(Boomerang *b)
{
    s32 a;
    int i;

    for (i = 0; i < 3; i++)
        b->mid[i] = b->start[i] + (b->target[i] - b->start[i]) / 2;
    a = (s16)ratan2(b->start[2] - b->mid[2], b->start[0] - b->mid[0]);
    b->base = wrap4096(a + 0x1000);
}

/* 801DBA84: CharOverlay_HandlerC (chr, value, frames left in the clip request); the value is not read. */
void kittyn1_effect_attack(u8 *c, int value, int frames)
{
    Boomerang *b = &S.b;
    u8 *opp;
    s32 dx, dz;
    int i;

    (void)value;
    port_pair_arm(&S.R, c);                       /* NEW CE: the throw; R.dst = her side ^ 1, BAG1's opponent */
    S.reflected = 0;
    own_point(c, c, S.hand, b->start);
    for (i = 0; i < 3; i++)
        b->pos[i] = b->start[i];
    opp = g_actor[S.R.dst][0];
    if (!opp)                                     /* deviation: no opponent object, it flies back to her */
        opp = c;
    own_point(c, opp, opp[CHAR_TARGET_NODE], b->target);
    aim(b);
    b->rot.vx = 0xE80;
    b->rot.vy = (s16)(0x400 - ratan2(b->mid[2] - b->start[2], b->mid[0] - b->start[0]));   /* 801DBB88: centre - start */
    b->rot.vz = 0;
    b->progress = 0;
    b->vphase = 0;
    b->vphase0 = 0;
    dx = b->start[0] - b->mid[0];
    dz = b->start[2] - b->mid[2];
    b->radius = (s16)SquareRoot0(mul(dx, dx) + mul(dz, dz));
    S.glow_size = 30000;
    S.glow_rgb[0] = 0xFF;
    S.glow_rgb[1] = 0xA0;
    S.glow_rgb[2] = 0xA0;
    b->pad28 = 0;
    b->half_height = (s16)iabs(b->start[1] - b->mid[1]);
    b->speed = (s16)(frames ? (u32)0x800 / (u32)frames : 0);
    S.active = 1;
}

/* NEW CE (port_reflect.h): the parrier sends it back from where it is, on a half circle at the new target's
 * +0x80B node, arriving port_reflect_arrive() frames later, where it is gone. */
NOINLINE static void boomerang_reflect(u8 *c)
{
    Boomerang *b = &S.b;
    u8 *src = g_actor[S.R.src][0], *dst = g_actor[S.R.dst][0];
    s32 frames = port_reflect_arrive(c);
    int i;

    if (!src)
        src = c;
    if (!dst)
        dst = c;
    if (S.active) {
        for (i = 0; i < 3; i++)
            b->start[i] = b->pos[i];
    } else {
        own_point(c, src, src[CHAR_TARGET_NODE], b->start);
    }
    own_point(c, dst, dst[CHAR_TARGET_NODE], b->target);
    aim(b);
    b->progress = 0;
    b->vphase = 0;
    b->speed = (s16)(frames > 0 ? 0x800 / frames : 0x800);
    S.reflected = 1;
    S.active = 1;
}

/* 801DBF90 (static table 801DC74C[1]: the paused draw). Her prop at the boomerang's place, BAG2's prop draw. */
NOINLINE static void boomerang_draw(u8 *c)
{
    Boomerang *b = &S.b;
    u8 *prop = g_prop[c[CHAR_SIDE]][0];
    VECTOR scale;
    MATRIX m, saved;
    int i;

    for (i = 0; i < 4; i++)
        (&scale.vx)[i] = (&prop_scale.vx)[i];
    Copy32Bytes(&m, &prop_identity);
    m.t[0] = b->pos[0];
    m.t[1] = b->pos[1];
    m.t[2] = b->pos[2];
    b->rot.vy = (s16)(0x400 - ratan2(b->mid[2] - b->pos[2], b->mid[0] - b->pos[0]));
    RotMatrix(&b->rot, &m);
    if (!prop)
        return;
    scale.vx = bag1_len(c, scale.vx);
    scale.vy = bag1_len(c, scale.vy);
    scale.vz = bag1_len(c, scale.vz);
    /* BAG2's prop draw environment (Hamm's / Burger Dog's burger, BAG2 Kitty-N's claw): her frame, lights. */
    Copy32Bytes(&saved, &g_screen_mat);
    CompMatrix(&g_screen_mat, (MATRIX *)(c + CHAR_STAGE_MAT), &g_screen_mat);
    g_light = c + CHAR_LIGHT;
    SetColorMat(c + CHAR_COLOR);
    SetBackColor(c[CHAR_BACK], c[CHAR_BACK + 1], c[CHAR_BACK + 2]);
    PropMatrices(prop, &m, &scale);
    PropDraw(prop);
    Copy32Bytes(&g_screen_mat, &saved);
}

/* 801DC098: the glow, a 16-sided additive fan around the boomerang (GTE matrices as the prop draw left them). */
NOINLINE static void glow(u8 *c)
{
    Boomerang *b = &S.b;
    SVECTOR v;
    s32 sxy, depth, flag, otz, k, sx, sy, at, i, x[16], y[16];
    POLY_G3 *pk;
    DR_TPAGE *tp;

    ApplyMatrixSV(node_mat(c, S.hand), (SVECTOR *)&glow_offset, &v);
    v.vx = (s16)(v.vx + b->pos[0]);
    v.vy = (s16)(v.vy + b->pos[1]);
    v.vz = (s16)(v.vz + b->pos[2]);
    otz = RotTransPers(&v, &sxy, &depth, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    k = quot(bag1_len(c, S.glow_size), otz);
    for (i = 0; i < 16; i++) {
        x[i] = ((mul(rcos(i << 8), k) >> 12) << 9) / 320 + sx;
        y[i] = (mul(rsin(i << 8), k) >> 12) + sy;
    }
    at = otz + 4 > OT_LAST ? OT_LAST : otz + 4;
    for (i = 0; i < 16; i++) {
        pk = (POLY_G3 *)g_prim_next;
        g_prim_next += sizeof(POLY_G3);
        SetPolyG3(pk);
        SetSemiTrans(pk, 1);
        pk->r0 = S.glow_rgb[0];
        pk->g0 = S.glow_rgb[1];
        pk->b0 = S.glow_rgb[2];
        pk->r1 = pk->g1 = pk->b1 = 0;
        pk->r2 = pk->g2 = pk->b2 = 0;
        pk->x0 = (s16)sx;
        pk->y0 = (s16)sy;
        pk->x1 = (s16)x[i];
        pk->y1 = (s16)y[i];
        pk->x2 = (s16)x[(i + 1) & 15];
        pk->y2 = (s16)y[(i + 1) & 15];
        add_prim(g_ot + at, pk);
    }
    tp = (DR_TPAGE *)g_prim_next;
    g_prim_next += sizeof(DR_TPAGE);
    SetDrawTPage(tp, 1, 1, GetTPage(0, 1, 0, 0) & 0xFFFF);
    add_prim(g_ot + at, tp);
}

/* 801DBCB0 (static table 801DC74C[0]): one frame of flight, then the draws. */
NOINLINE static void boomerang_update(u8 *c)
{
    Boomerang *b = &S.b;
    s32 d, dx, dz, h, k, hh, r;
    int i;

    d = mul(b->speed, g_frame_step);
    b->vphase = wrap4096(b->vphase + d);
    b->progress = (s16)((u16)b->progress + d);
    if (b->progress >= 0x800) {
        if (S.reflected) {                        /* NEW CE: a reflect ends at its target */
            S.reflected = 0;
            S.active = 0;
            return;
        }
        own_point(c, c, S.hand, b->start);        /* BAG1: back towards her hand, re-aimed every frame */
        for (i = 0; i < 3; i++)
            b->mid[i] = b->start[i] + (b->target[i] - b->start[i]) / 2;
        b->base = wrap4096((s16)ratan2(b->start[2] - b->mid[2], b->start[0] - b->mid[0]) + 0x1000);
    }
    if (b->progress >= 0x1000) {
        b->progress = 0;
        S.active = 0;
        b->vphase = b->vphase0;
    }
    dx = b->start[0] - b->mid[0];
    dz = b->start[2] - b->mid[2];
    b->radius = (s16)SquareRoot0(mul(dx, dx) + mul(dz, dz));
    hh = iabs(b->start[1] - b->mid[1]);
    b->half_height = (s16)hh;
    k = b->start[1] < b->target[1] ? 0xC00 : 0x400;
    h = (b->progress + b->base) & 0xFFF;
    r = b->radius;
    b->pos[0] = arc(b->mid[0], g_sin[h + 0x400], r);
    b->pos[1] = arc(b->mid[1], g_sin[(b->vphase + k) & 0xFFF], (s16)hh);
    b->pos[2] = arc(b->mid[2], g_sin[h], r);
    b->rot.vz = (s16)(b->rot.vz - (g_frame_step << 8));
    boomerang_draw(c);
    glow(c);
}

/* ---- hand node, face, blink ------------------------------------------------------------------------------- */

void kittyn1_set_hand(int n)
{
    S.hand = (u8)n;
}

/* Hand handler cases 0, 101..106 (801DB714..801DB990, 801DB994): MoveImage the 24 x 88 face frame `frame` from her
 * second model TIM (record 1: frame 0 at (0, 0), 1 at (+0x18, 0), 2 at (0, +0x58)) onto her first (record 0),
 * place 0 at (0, 0), place 1 at (0, +0x58), unless it is shown already. */
void kittyn1_face(u8 *c, int place, int frame, int force)
{
    u8 *tex = records(c);
    RECT r;

    if (!tex)
        return;
    if (!force && S.face[place] == frame)
        return;
    r.x = (s16)(AT(tex, TEX1_X, s16) + (frame == 1 ? FACE_W : 0));
    r.y = (s16)(AT(tex, TEX1_Y, s16) + (frame == 2 ? FACE_H : 0));
    r.w = FACE_W;
    r.h = FACE_H;
    MoveImage(&r, AT(tex, TEX0_X, s16), AT(tex, TEX0_Y, s16) + (place ? FACE_H : 0));
    S.face[place] = (u8)frame;
}

/* 801DC3C0: -1 resets, 1 starts a blink when none runs; while one runs, frames 1, 2, 1 for 6 counts each, then 0. */
NOINLINE static void kittyn1_blink(u8 *c, int request)
{
    u8 t, f;

    if (request == -1) {
        S.blink_on = 0;
        S.blink_t = 0;
        S.blink_f = 0;
    } else if (request == 1 && !S.blink_on) {
        S.blink_on = 1;
        S.blink_t = 0;
    }
    if (S.blink_on != 1)
        return;
    t = S.blink_t;
    f = t < 6 ? 1 : t < 12 ? 2 : t < 18 ? 1 : 0;
    S.blink_f = f;
    kittyn1_hand(c, 101 + f);
    kittyn1_hand(c, 104 + S.blink_f);
    S.blink_t = (u8)(S.blink_t + g_frame_step);
    if (!S.blink_f)
        S.blink_on = 0;
}

/* 801DC4E4 */
void kittyn1_effect_frame(u8 *c)
{
    u32 i;

    for (i = 0; g_frame_step && i < (u32)g_frame_step; i++)
        kittyn1_blink(c, (Rand() & 0xFF) == 0 && !g_paused ? 1 : 0);
    if (port_result(&S.R, c) == PORT_REFLECT)    /* NEW CE: BAG1 never read the result */
        boomerang_reflect(c);
    if (S.active == 1) {
        if (g_paused)                             /* 801DC74C[g_paused] */
            boomerang_draw(c);
        else
            boomerang_update(c);
    }
}

/* 801DC5C0, after the node copies (kittyn1_init) */
void kittyn1_effect_reset(u8 *c)
{
    kittyn1_hand(c, 0);
    kittyn1_blink(c, -1);
    S.active = 0;
    S.reflected = 0;
    S.R.armed = 0;
}
