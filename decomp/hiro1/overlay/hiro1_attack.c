/*
 * hiro1_attack.c -- BAG1 Hiro's attack (his portrait card), his blink, face frames, cigarette smoke and ember,
 * ported to his BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Hiro's own effect code (JP disc); no BAG2 Hiro effect code runs.
 *
 * What it does (read from the BAG1 code below and the JP textures it samples):
 *   - Attack (BAG1 clip 63 sends attack event 0 on frame 1 and 2 on frame 60): event 0 puts a card in his left
 *     hand (the node his left-hand codes last chose): a flat white quad 4800 x 6000 model units, 5000 units down
 *     the hand's y axis, following the hand. Any other value throws every card he holds: the card's position is
 *     taken into camera space and it flies at the camera over 30 frames on an arc (up-left by up to 256 units),
 *     then, with his sound 0x1703 (renumbered 0x2A03), it turns into a 2D picture at screen (384, 140): his
 *     portrait framed by red roses (second model TIM, u 0..0x70, v 0x80..0xFE, CLUT row 1), 224 x 128 pixels,
 *     which pops for 5 frames, holds until 40 frames have passed, then falls off the bottom of the screen,
 *     swaying. Three cards can exist at once. BAG1's effect never reads the attack's result: the victim's
 *     reaction (state 201, effect 2 = hearts, BAG1 table 80054E78[8]; BAG2 Hiro's own row is the same) is the
 *     executable's.
 *     Parry (NEW CE code, 2026-11-13, decomp/ports/port_reflect.h, after native Heat_CheckArrival 801CC860):
 *     when the opponent counters, after the native wait a card leaves the parrier's head, flies at the camera
 *     and his picture shows on the other half of the screen (x 0x200 - 0x180, the attacker's side); a
 *     re-counter shows it back at 0x180. The forward card is BAG1's, unchanged.
 *   - Cigarette smoke (JP texture: a 10-frame rising wisp in his second model TIM, u (f-1)*24, 24 x 128):
 *     with chance 1/256 per frame a puff starts 4800 model units in front of his head node (his cigarette's
 *     tip), drawn additive and screen-facing, two cycles of 20 counts of 4 frames, growing upward for 10 counts
 *     and fading/rising for 10. While it runs, CLUT row 11 of his first model TIM replaces row 2 (the ember
 *     glows), else row 10.
 *   - Blink: chance 1/256 per frame step: face frames 1, 2, 1, 0 for 6 counts each at two places of his first
 *     model TIM (hand codes 101..103 and 104..106; costume 0 only, as BAG1).
 *
 * Source: BAG1 JP PLAYER1/P_HIROA1.DFS, DBI_ child 3, body loaded at 801D5888 (7926 bytes, bss 494 from
 * 801D777E; P2 copy P_HIROB1 at 801D9340). USA P_HIROA1 (801DA778, 7502 bytes) is another compile of the same
 * source: same routines, calls, immediates and data bytes (notes/hiro1_port/OVERLAY.md s2). Map (Confirmed,
 * disassembly notes/hiro1_port/overlay/jpn_hiro_p1.lst; USA twin in brackets):
 *   cards_reset          <- 801D58A0 [801DA790]
 *   hiro1_effect_attack  <- 801D58CC [801DA7BC] via the attack entry 801D6B58 (BAG1 table 8005510C[8])
 *   cards_update         <- 801D5970 [801DA840]
 *   card                 <- 801D59F0 [801DA8A4] (five states through the static table 801D588C, here a switch)
 *   hiro1_blink          <- 801D6B78 [801DB978]
 *   ember                <- 801D6CC4 [801DBA9C]
 *   hiro1_effect_frame   <- 801D6D68 [801DBB44] (BAG1 table 80051700[8])
 *   hiro1_effect_reset   <- 801D6E88 [801DBC28], state part (BAG1 table 80053C4C[8])
 *   smoke_place          <- 801D70D0 [801DBE68]
 *   smoke                <- 801D71A4 [801DBF28]
 *   hiro1_face           <- hand handler 801D6544 cases 0, 101..106 (MoveImage of face frames)
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/hiro1_overlay.py; JP / USA / BAG2):
 *   frame step / pause   80075F00 / 80086121 (USA 800774E8 / 800674A4) -> g_frame_step / g_paused (Confirmed)
 *   world->screen        8006F650 (USA 800613B8) -> g_screen_mat composed with his drawing frame +0x14C4, as
 *                        Pinky's cards and Shorty (1G)'s candies (Likely here)
 *   ordering table       80075EFC -> g_ot; packets 80052A74 -> g_prim_next (Confirmed)
 *   sine table           8004E114 (USA 80051B74) -> g_sin 8004F800 (byte-identical; cos at +0x400 entries)
 *   texture records      80053B6C[side][8] (USA 80057E54) -> g_tex_slots[side][id] (0x30-byte records:
 *                        record 0 = first model TIM: CLUT x/y +0x20/+0x22, pixel x/y +0x28/+0x2A; record 1 =
 *                        second: u/v +0x3E/+0x3F, CLUT +0x44, tpage +0x46; record 2 = the face frames: pixel
 *                        x/y +0x88/+0x8A. Layout Confirmed by Strike (1G) / Kelly (1G) / Heat (1G))
 *   nodes                inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0; world matrix +0x2C in both,
 *                        translation +0x40
 *   head node            +0x36F2 -> +0x80A (both node maps write 12)
 *   base scale x / y     +0x43B8 / +0x43BC -> +0x1514 / +0x1518
 *   side / costume       +3 / +4 -> +5 / +6
 *   functions            JP -> BAG2 (USA twin): ApplyMatrixSV 80046E8C -> 80045D7C (8004AE2C), TransMatrix
 *                        80046EEC -> 80045DDC, SetRotMatrix 8004704C -> 80045F4C, SetTransMatrix 800470DC ->
 *                        80045FDC, RotTransPers 800474CC -> 800460AC, RotTrans 8004755C -> 8004613C (8004B50C),
 *                        RotTransPers4 800475BC -> 8004619C, RotMatrix 80047ABC -> 8004633C, SetSemiTrans
 *                        80048C88 -> 8004AD9C, SetPolyF4 80048D28 -> 8004AE4C (8004FAEC), SetPolyFT4 80048D3C
 *                        -> 8004AE6C, SetPolyGT4 80048D64 -> 8004AEAC (8004FB4C), MoveImage 80049ADC ->
 *                        800482F4, Rand 8004C758 -> 8004B5DC, Sfx_Play 8003224C -> 8002D230 (test_hiro1_overlay)
 *   sound                0x1703 -> 0x2A03 (his bank 0x17xx -> 0x2Axx)
 *
 * BAG1 lengths: every model-space constant goes through a node's world matrix, which carries his BAG2 scale
 * already; the smoke's size is read from his base scale as BAG1 does; the card's flight is in camera space and
 * its picture in screen space. Nothing is converted (s4's bag1_len rule has nothing to apply to).
 *
 * Deviations: divisions by 0 give 0 (GCC's R3000 code traps); no texture records: no picture, smoke, ember or
 * face (the white quad needs none); the picture's and the smoke's u/v add record 1's u/v (BAG1 uses raw page
 * coordinates; record 1's u/v are 0 in both games, his second model TIM starting a texture page).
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

typedef struct {                  /* libgpu POLY_F4, 0x18 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} POLY_F4;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

typedef struct {                  /* libgpu POLY_GT4, 0x34 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2; u8 u2, v2; u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3; u8 u3, v3; u16 pad3;
} POLY_GT4;

_Static_assert(sizeof(POLY_F4) == 0x18, "POLY_F4");
_Static_assert(sizeof(POLY_FT4) == 0x28, "POLY_FT4");
_Static_assert(sizeof(POLY_GT4) == 0x34, "POLY_GT4");

#include "hiro1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/hiro1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *out);
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2,
                         s32 *sxy3, s32 *p, s32 *flag);
extern void SetPolyF4(void *p);
extern void SetPolyFT4(void *p);
extern void SetPolyGT4(void *p);
extern void SetSemiTrans(void *p, int abe);
extern int MoveImage(RECT *r, int x, int y);
extern int Rand(void);
extern int Sfx_Play(int id, int a, int b, int c);

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table */
extern u8 *g_prim_next;                  /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], cos at [a + 0x400], a < 0x1000 */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */
extern u8 *g_actor[2][2];                /* NEW CE (reflect): [side][object] */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_COSTUME     6       /* BAG1 +4 */
#define CHAR_NODES       0x28
#define CHAR_HEAD_NODE   0x80A   /* BAG1 +0x36F2 */
#define CHAR_STAGE_MAT   0x14C4  /* his drawing frame */
#define CHAR_SCALE_X     0x1514  /* base scale, BAG1 +0x43B8 */
#define CHAR_SCALE_Y     0x1518  /* BAG1 +0x43BC */
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_MAT         0x2C    /* world matrix (both games) */
#define NODE_POS         0x40    /* its translation */
/* texture records */
#define TEX0_CLUT_X      0x20
#define TEX0_CLUT_Y      0x22
#define TEX0_X           0x28
#define TEX0_Y           0x2A
#define TEX1_U           0x3E
#define TEX1_V           0x3F
#define TEX1_CLUT        0x44
#define TEX1_TPAGE       0x46
#define TEX2_X           0x88
#define TEX2_Y           0x8A

#define SFX_CARD         0x2A03  /* BAG1 0x1703 */
#define CARDS            3
#define CARD_FLIGHT      30      /* frames */
#define CARD_HOLD        40
#define CARD_POP         0x24    /* the pop runs while the hold timer is >= 0x24 */
#define CARD_SCREEN_X    0x180
#define CARD_SCREEN_Y    0x8C
#define CARD_GONE_Y      0x155
#define CARD_ANGLE       (-200)

/* One card, 0x90 bytes as in BAG1 (801D77B8 + card * 0x90). */
typedef struct {
    s16 active;            /* +0x00 */
    s16 state;             /* +0x02: 0 in his hand, 1 launch, 2 flight, 3 picture, 4 falling,
                            * 5 NEW CE: reflected, waiting at the parrier (hidden) */
    s32 timer;             /* +0x04 */
    s32 cam[3];            /* +0x08: launch point in camera space, << 12 */
    s32 pad14;
    s32 pos[3];            /* +0x18: states 0..2 << 12 (drawing frame, then camera space); 3/4 screen x, y */
    s32 screen_x;          /* +0x24 NEW CE (was padding): picture x, 0 = BAG1's CARD_SCREEN_X */
    s32 pad28;
    s32 vel;               /* +0x2C: falling speed, << 8 */
    s32 pad30[6];
    MATRIX hand;           /* +0x48: the hand node's world matrix (quad orientation) */
    MATRIX view;           /* +0x68: world -> screen, identity once launched */
    s16 angle;             /* +0x88 */
    s16 phase;             /* +0x8A: sway */
    s16 scale;             /* +0x8C */
    s16 pad8e;
} Card;
_Static_assert(sizeof(Card) == 0x90, "BAG1 card record");

/* BAG1 bss 801D7780..801D796E. Zero-initialised data in the overlay image (-fno-zero-initialized-in-bss),
 * so every overlay load starts clean. */
static struct {
    Card card[CARDS];      /* 801D77B8 */
    SVECTOR smoke_pos;     /* 801D77A8 */
    s32 smoke_on;          /* 801D7798 */
    s32 smoke_frame;       /* 801D779C: 1..20 */
    s32 smoke_tick;        /* 801D77A0 */
    s32 smoke_cycle;       /* 801D77A4 */
    s16 throw_req;         /* 801D7968 */
    u8 face[2];            /* 801D7780 / 801D7784 */
    u8 blink_on;           /* 801D7788 */
    u8 blink_t;            /* 801D778C */
    u8 blink_f;            /* 801D7790 */
    u8 ember;              /* 801D7794: CLUT row state shown, 0xFF = none */
    u8 hand[2];            /* 801D77B0 / 801D77B4: right / left hand node */
    PortPair R;            /* NEW CE: the attack's source/target (port_reflect.h) */
} S = {{{0}}};

/* BAG1 data 801D773C..801D777D (identical bytes in both regions). */
static const SVECTOR card_quad[4] = {      /* 801D773C */
    {2400, 2000, 0, 0}, {-2400, 2000, 0, 0}, {2400, -4000, 0, 0}, {-2400, -4000, 0, 0},
};
static const SVECTOR card_grip = {0, -5000, 0, 0};          /* 801D775C */
static const s16 card_corner[4][2] = {                      /* 801D7764 */
    {-56, -64}, {56, -64}, {-56, 64}, {56, 64},
};
static const u8 ember_rows[2] = {10, 11};                   /* 801D7774 */
static const SVECTOR smoke_tip = {-120, 80, 4800, 0};       /* 801D7778 */

NOINLINE static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

/* 32-bit wrapping product, as the R3000's mflo. */
static inline s32 mul(s32 a, s32 b)
{
    return (s32)((u32)a * (u32)b);
}

/* x / 4096 rounded towards zero (BAG1's `bgez; addiu 0xfff; sra 12`). */
static inline s32 div4096(s32 x)
{
    return (x < 0 ? x + 0xFFF : x) >> 12;
}

static inline u8 *records(u8 *c)
{
    return g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
}

static inline u8 *node(u8 *c, int n)
{
    return AT(c, CHAR_NODES, u8 *) + n * NODE_SIZE;
}

/* world (his drawing frame) -> screen */
NOINLINE static void view_matrix(u8 *c, MATRIX *m)
{
    CompMatrix(&g_screen_mat, (MATRIX *)(c + CHAR_STAGE_MAT), m);
}

/* 8 words, as BAG1's lw/sw copy (no memcpy in an overlay) */
static void copy_matrix(MATRIX *d, const MATRIX *s)
{
    u32 *dw = (u32 *)d;
    const u32 *sw = (const u32 *)s;
    int i;

    for (i = 0; i < 8; i++)
        dw[i] = sw[i];
}

static void add_prim(u32 *ot, void *pk)
{
    u32 *tag = (u32 *)pk;

    *tag = (*tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* ---- the card ------------------------------------------------------------------------------------------------ */

/* 801D58A0 */
NOINLINE static void cards_reset(void)
{
    int i;

    for (i = 0; i < CARDS; i++)
        S.card[i].active = 0;
    S.throw_req = 0;
    S.R.armed = 0;
}

/* 801D58CC: value 0 takes the first free card into his hand; anything else asks every live card to fly. */
void hiro1_effect_attack(u8 *c, int value)
{
    int i;

    (void)c;
    if (value == 0) {
        for (i = 0; i < CARDS; i++) {
            if (!S.card[i].active) {
                S.card[i].active = 1;
                S.card[i].state = 0;
                S.card[i].screen_x = 0;   /* NEW CE: BAG1's place */
                return;
            }
        }
        return;
    }
    for (i = 0; i < CARDS; i++)
        if (S.card[i].active)
            S.throw_req = 1;
    port_pair_arm(&S.R, c);               /* NEW CE: the throw */
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): a card that waits the native wait, hidden. */
NOINLINE static void cards_reflect(u8 *c)
{
    int i;
    Card *p = &S.card[0];

    for (i = 0; i < CARDS; i++)
        if (!S.card[i].active) {
            p = &S.card[i];
            break;
        }
    p->active = 1;
    p->state = 5;
    p->timer = port_reflect_wait(c);
    p->screen_x = S.R.dst == c[CHAR_SIDE] ? 0x200 - CARD_SCREEN_X : CARD_SCREEN_X;
}

/* NEW CE (state 5): after the wait the card leaves the parrier's head node, as his own leaves his hand. */
static void card_wait(u8 *c, Card *p)
{
    u8 *a = g_actor[S.R.src][0], *n;

    if (g_paused || g_frame_step <= 0)
        return;
    p->timer -= g_frame_step;
    if (p->timer > 0)
        return;
    if (!a)
        a = c;
    n = node(a, a[CHAR_HEAD_NODE]);
    copy_matrix(&p->hand, (MATRIX *)(n + NODE_MAT));
    view_matrix(c, &p->view);
    p->pos[0] = AT(n, NODE_POS, s32) << 12;
    p->pos[1] = AT(n, NODE_POS + 4, s32) << 12;
    p->pos[2] = AT(n, NODE_POS + 8, s32) << 12;
    p->state = 1;
}

/* 801D5A70 (state 0): in his left hand. */
static void card_hold(u8 *c, Card *p)
{
    u8 *n = node(c, S.hand[1]);
    SVECTOR v;

    copy_matrix(&p->hand, (MATRIX *)(n + NODE_MAT));
    view_matrix(c, &p->view);
    ApplyMatrixSV((MATRIX *)(n + NODE_MAT), (SVECTOR *)&card_grip, &v);
    p->pos[0] = (v.vx + AT(n, NODE_POS, s32)) << 12;
    p->pos[1] = (v.vy + AT(n, NODE_POS + 4, s32)) << 12;
    p->pos[2] = (v.vz + AT(n, NODE_POS + 8, s32)) << 12;
    if (S.throw_req) {
        p->state = 1;
        S.throw_req = 0;
    }
}

/* 801D5B8C (state 1): into camera space, identity view from now on. */
static void card_launch(u8 *c, Card *p)
{
    MATRIX m;
    SVECTOR zero = {0, 0, 0, 0}, at;
    VECTOR none = {0, 0, 0, 0}, out;
    s32 flag;

    RotMatrix(&zero, &p->view);
    TransMatrix(&p->view, &none);
    view_matrix(c, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    at.vx = (s16)div4096(p->pos[0]);
    at.vy = (s16)div4096(p->pos[1]);
    at.vz = (s16)div4096(p->pos[2]);
    at.pad = 0;
    RotTrans(&at, &out, &flag);
    p->cam[0] = out.vx << 12;
    p->cam[1] = out.vy << 12;
    p->timer = CARD_FLIGHT;
    p->angle = 0;
    p->state++;
    p->cam[2] = out.vz << 12;
}

/* 801D5C74 (state 2): the flight to the camera. */
static void card_fly(Card *p)
{
    s32 i, e, k, s;

    if (g_paused || g_frame_step <= 0)
        return;
    for (i = 0; i < g_frame_step; i++) {
        p->angle = (s16)((p->angle + 0x40) % 0x1000);
        e = (s16)(CARD_FLIGHT - p->timer);
        if (e < 0)
            e = 0;
        k = (e << 11) / 28;
        if (k > 0x800)
            k = 0x800;
        s = g_sin[k & 0xFFF] << 8;
        p->timer--;
        p->pos[0] = p->cam[0] + mul(-p->cam[0], e) / 30 - s;
        p->pos[1] = p->cam[1] + mul(-p->cam[1], e) / 30 - s;
        p->pos[2] = p->cam[2] + mul(0x60 - p->cam[2], e) / 30;
    }
    if (p->timer > 0)
        return;
    Sfx_Play(SFX_CARD, -1, -1, -1);
    p->pos[0] = p->screen_x ? p->screen_x : CARD_SCREEN_X;
    p->pos[1] = CARD_SCREEN_Y;
    p->angle = CARD_ANGLE;
    p->timer = CARD_HOLD;
    p->scale = 0x1000;
    p->state++;
}

/* 801D5E78 (state 3): the picture pops, then holds. */
static void card_show(Card *p)
{
    s32 t;

    if (g_paused || !g_frame_step)
        return;
    t = p->timer;
    p->scale = 0x1000;
    if (t >= CARD_POP)
        p->scale = (s16)((g_sin[((t - 0x23) * 409) & 0xFFF] >> 3) + 0x1000);
    t -= g_frame_step;
    p->timer = t;
    if (t > 0)
        return;
    p->scale = 0x1000;
    p->vel = 0;
    p->phase = 0;
    p->state++;
}

/* 801D5F34 (state 4): it falls off the screen, swaying. Returns 0 when it is gone. */
static int card_fall(Card *p)
{
    s32 i, s, n = g_frame_step;

    if (g_paused || n <= 0)
        return 1;
    for (i = 0; i < n; i++) {
        p->pos[1] += p->vel >> 8;
        p->vel += 0x40;
        p->phase = (s16)((p->phase + 0x60) % 0x1000);
        s = g_sin[p->phase & 0xFFF];
        p->angle = (s16)(s / 16 + CARD_ANGLE);
        if (p->pos[1] >= CARD_GONE_Y)
            return 0;
    }
    return 1;
}

/* 801D6018: states 0..2, a flat white quad. */
static void card_draw_quad(Card *p)
{
    SVECTOR v[4];
    s32 xy[4], depth, flag, otz, i;
    POLY_F4 *pk;

    for (i = 0; i < 4; i++) {
        ApplyMatrixSV(&p->hand, (SVECTOR *)&card_quad[i], &v[i]);
        v[i].vx = (s16)(v[i].vx + div4096(p->pos[0]));
        v[i].vy = (s16)(v[i].vy + div4096(p->pos[1]));
        v[i].vz = (s16)(v[i].vz + div4096(p->pos[2]));
    }
    SetRotMatrix(&p->view);
    SetTransMatrix(&p->view);
    otz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], &xy[0], &xy[1], &xy[2], &xy[3], &depth, &flag);
    if ((u32)(otz - 0x60) >= 0x1000)
        return;
    pk = (POLY_F4 *)g_prim_next;
    g_prim_next += sizeof(POLY_F4);
    SetPolyF4(pk);
    SetSemiTrans(pk, 0);
    pk->r0 = pk->g0 = pk->b0 = 0xFF;
    pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
    pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
    pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
    pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
    add_prim(g_ot + (otz - 0x60), pk);
}

/* 801D6208: states 3/4, his picture in screen space (x stretched twice, BAG1's 512-pixel aspect). */
static void card_draw_picture(u8 *c, Card *p)
{
    u8 *tex = records(c);
    POLY_FT4 *pk;
    s32 i, co, si, cx, cy, rx, ry, x[4], y[4];
    u8 u = tex[TEX1_U], v = tex[TEX1_V];

    pk = (POLY_FT4 *)g_prim_next;
    g_prim_next += sizeof(POLY_FT4);
    SetPolyFT4(pk);
    pk->code &= 0xFC;
    pk->tpage = AT(tex, TEX1_TPAGE, u16);
    pk->r0 = pk->g0 = pk->b0 = 0x80;
    pk->clut = (u16)(AT(tex, TEX1_CLUT, u16) + 0x40);
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = (u8)(u + 0x70);
    pk->v0 = pk->v1 = (u8)(v + 0x80);
    pk->v2 = pk->v3 = (u8)(v + 0xFE);
    for (i = 0; i < 4; i++) {
        co = g_sin[(p->angle & 0xFFF) + 0x400];
        si = g_sin[p->angle & 0xFFF];
        cx = card_corner[i][0];
        cy = card_corner[i][1];
        rx = div4096(cx * co - cy * si);
        ry = div4096(cx * si + cy * co);
        x[i] = p->pos[0] + div4096(rx * (p->scale << 1));
        y[i] = p->pos[1] + div4096(ry * p->scale);
    }
    pk->x0 = (s16)x[0]; pk->y0 = (s16)y[0];
    pk->x1 = (s16)x[1]; pk->y1 = (s16)y[1];
    pk->x2 = (s16)x[2]; pk->y2 = (s16)y[2];
    pk->x3 = (s16)x[3]; pk->y3 = (s16)y[3];
    add_prim(g_ot + 2, pk);
}

/* 801D59F0 */
NOINLINE static void card(u8 *c, Card *p)
{
    switch (p->state) {
    case 0: card_hold(c, p); break;
    case 1: card_launch(c, p);    /* BAG1 801D5C70 runs on into state 2 in the same call */
        /* fall through */
    case 2: card_fly(p); break;
    case 3: card_show(p); break;
    case 4:
        if (!card_fall(p))
            p->active = 0;
        break;
    case 5:                       /* NEW CE: reflected, hidden until it leaves the parrier */
        card_wait(c, p);
        return;
    default:
        p->active = 0;
        break;
    }
    if (!p->active)
        return;
    if (p->state < 3)
        card_draw_quad(p);
    else if (records(c))
        card_draw_picture(c, p);
}

/* 801D5970 */
NOINLINE static void cards_update(u8 *c)
{
    int i;

    for (i = 0; i < CARDS; i++)
        if (S.card[i].active)
            card(c, &S.card[i]);
}

/* ---- face, blink, smoke ----------------------------------------------------------------------------------- */

void hiro1_set_hand(int left, int n)
{
    S.hand[left ? 1 : 0] = (u8)n;
}

/* Hand handler cases 101..106 / 0: MoveImage the 18 x 32 face frame `frame` from his face-frame TIM (record 2)
 * into his first model TIM, place 0 at (+0x18, +0xD8), place 1 at (+0x02, +0x38). Costume 0 only. */
void hiro1_face(u8 *c, int place, int frame, int force)
{
    u8 *tex = records(c);
    RECT r;

    if (c[CHAR_COSTUME] != 0 || !tex)
        return;
    if (!force && S.face[place] == frame)
        return;
    r.x = AT(tex, TEX2_X, s16);
    r.y = (s16)(AT(tex, TEX2_Y, s16) + frame * 0x20);
    r.w = 0x12;
    r.h = 0x20;
    if (place)
        MoveImage(&r, AT(tex, TEX0_X, s16) + 0x02, AT(tex, TEX0_Y, s16) + 0x38);
    else
        MoveImage(&r, AT(tex, TEX0_X, s16) + 0x18, AT(tex, TEX0_Y, s16) + 0xD8);
    S.face[place] = (u8)frame;
}

/* 801D6B78: -1 resets, 1 starts a blink when none runs; while one runs, frames 1, 2, 1 for 6 counts each, then 0. */
NOINLINE static void hiro1_blink(u8 *c, int request)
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
    hiro1_hand(c, 101 + f);
    hiro1_hand(c, 104 + S.blink_f);
    S.blink_t = (u8)(S.blink_t + g_frame_step);
    if (!S.blink_f)
        S.blink_on = 0;
}

/* 801D6CC4: CLUT row ember_rows[on] of his first model TIM onto its row 2 (the cigarette's ember). */
NOINLINE static void ember(u8 *c, int on)
{
    u8 *tex = records(c);
    RECT r;

    if (S.ember == on || !tex)
        return;
    r.x = AT(tex, TEX0_CLUT_X, s16);
    r.y = (s16)(AT(tex, TEX0_CLUT_Y, u16) + ember_rows[on]);
    r.w = 0x10;
    r.h = 1;
    MoveImage(&r, AT(tex, TEX0_CLUT_X, s16), AT(tex, TEX0_CLUT_Y, s16) + 2);
    S.ember = (u8)on;
}

/* 801D70D0: the puff starts at his cigarette's tip, in front of his head node. */
NOINLINE static void smoke_place(u8 *c)
{
    u8 *n = node(c, c[CHAR_HEAD_NODE]);

    ApplyMatrixSV((MATRIX *)(n + NODE_MAT), (SVECTOR *)&smoke_tip, &S.smoke_pos);
    S.smoke_pos.vx = (s16)(S.smoke_pos.vx + AT(n, NODE_POS, s32));
    S.smoke_pos.vy = (s16)(S.smoke_pos.vy + AT(n, NODE_POS + 4, s32));
    S.smoke_pos.vz = (s16)(S.smoke_pos.vz + AT(n, NODE_POS + 8, s32));
}

/* 801D71A4: one smoke frame, additive, 24 x 128 texels at u (f-1)*24 of his second model TIM. */
NOINLINE static void smoke(u8 *c)
{
    u8 *tex = records(c);
    MATRIX m;
    POLY_GT4 *pk;
    s32 sxy, depth, flag, otz, half, h, f, k, top, sx, sy, sxs, sys;
    u8 shade, u;

    if (S.smoke_tick >= 4 && !g_paused) {
        S.smoke_tick = 0;
        S.smoke_frame++;
    }
    if (S.smoke_frame == 21) {
        S.smoke_frame = 1;
        S.smoke_tick = 0;
        S.smoke_cycle++;
        if (S.smoke_cycle < 2)
            smoke_place(c);
    }
    S.smoke_tick += g_frame_step;
    if (S.smoke_cycle == 2)
        S.smoke_on = 0;
    if (S.smoke_cycle >= 2 || !tex)
        return;
    view_matrix(c, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    otz = RotTransPers(&S.smoke_pos, &sxy, &depth, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    sxs = AT(c, CHAR_SCALE_X, s32);
    sys = AT(c, CHAR_SCALE_Y, s32);
    half = quot(((sxs >> 2) * 1536) / 5, otz);
    f = S.smoke_frame;
    k = (f < 11 ? f : f - 10) * 5;
    h = quot((sys * (k << 1)) << 2, otz);
    if (f == 11)
        h = quot(sys * 400, otz);
    pk = (POLY_GT4 *)g_prim_next;
    g_prim_next += sizeof(POLY_GT4);
    SetPolyGT4(pk);
    SetSemiTrans(pk, 1);
    AT(tex, TEX1_TPAGE, u16) |= 0x20;                  /* BAG1 writes the record: additive from now on */
    shade = f < 11 ? 0xC0 : (u8)(-0x40 - 19 * (f - 10));
    pk->r0 = pk->g0 = pk->b0 = shade;
    pk->r1 = pk->g1 = pk->b1 = shade;
    pk->r2 = pk->g2 = pk->b2 = 0;
    pk->r3 = pk->g3 = pk->b3 = 0;
    u = (u8)(tex[TEX1_U] + (f < 11 ? f - 1 : f - 11) * 24);
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = (u8)(u + 0x17);
    pk->v0 = pk->v1 = tex[TEX1_V];
    pk->v2 = pk->v3 = (u8)(tex[TEX1_V] + 0x7F);
    pk->clut = AT(tex, TEX1_CLUT, u16);
    pk->tpage = AT(tex, TEX1_TPAGE, u16);
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    pk->x0 = pk->x2 = (s16)(sx - half);
    pk->x1 = pk->x3 = (s16)(sx + half);
    top = f < 11 ? h : quot(sys * 400, otz);
    pk->y0 = pk->y1 = (s16)(sy - 2 * top);
    pk->y2 = pk->y3 = (s16)(f < 11 || f == 11 ? sy : sy - h);
    add_prim(g_ot + (otz - 0x60), pk);
}

/* 801D6D68 */
void hiro1_effect_frame(u8 *c)
{
    u32 i;

    for (i = 0; g_frame_step && i < (u32)g_frame_step; i++)
        hiro1_blink(c, (Rand() & 0xFF) == 0 && !g_paused ? 1 : 0);
    if ((Rand() & 0xFF) == 0 && !g_paused) {
        S.smoke_on = 1;
        S.smoke_frame = 1;
        S.smoke_tick = 0;
        S.smoke_cycle = 0;
        smoke_place(c);
    }
    if (S.smoke_on == 1) {
        smoke(c);
        ember(c, 1);
    } else {
        ember(c, 0);
    }
    if (port_result(&S.R, c) == PORT_REFLECT)   /* NEW CE: BAG1 never read the result */
        cards_reflect(c);
    cards_update(c);
}

/* 801D6E88, after the node copies (hiro1_init) */
void hiro1_effect_reset(u8 *c)
{
    hiro1_hand(c, 0);
    hiro1_blink(c, -1);
    S.smoke_frame = 1;
    S.smoke_on = 0;
    S.ember = 0xFF;
    cards_reset();
}
