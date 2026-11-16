/*
 * pinky_tarot.c -- Pinky's BAG1 tarot-card attack effect, ported to her BAG2 overlay.
 *
 * Visual and sound only: in BAG2 the hit, knock-down and score are resolved by the
 * executable (Game Flow MatchSide), as for Frida's wolf and Hamm's burger.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): BAG2 attacks can be countered and
 * native effects then fly back (native Heat_CheckArrival 801CC860 / Heat_Relaunch 801CC7A4). On the
 * judgement frame after a counter a card is dealt at the parrier's head and thrown back: it rises,
 * aims at Pinky and comes down as three cards, the first landing at the native arrival time; a
 * re-counter throws it back again. Each set keeps the side it falls on.
 *
 * Source: BAG1 USA PLAYER1E/P_PINKA1.DFS, DBI_ child, body loaded at 801DA778
 * (read from the disassembly; notes/pinky_port/PINKY_PORT_TECHNICAL_ANALYSIS.md 3b).
 *   tarot_attack  <- 801DAEA0  attack events (BAG1 exe table 80059424[side][6])
 *   card_launch   <- 801DB340  (inlined: three stores)
 *   cards_update  <- 801DB350  per-frame driver, state table 801DC574[5]
 *   card_hold     <- 801DB4AC  state 0
 *   card_rise     <- 801DB5A8  state 1
 *   card_fall     <- 801DB9F8  state 2
 *   card_rest     <- 801DBC24  state 3
 *   card_fade     <- 801DBCC0  state 4
 *   card_draw     <- 801DBDA4
 *   cards_draw    <- 801DB2A0  draw only, while the game is paused
 *   tarot_frame   <- 801DC2B8  per-frame hook, tail part (801DC33C..801DC374)
 *   tarot_reset   <- 801DC394  init, state part (801DC500..801DC54C)
 * BAG1's state table is an indirect call table; here it is a switch.
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines);
 * Likely = strong evidence, not yet seen in the running game.
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/pinky_overlay.py):
 *   character pointers  80069390 -> g_actor       (Confirmed, Frida/Hamm, runtime-tested)
 *   frame step          800774E8 -> g_frame_step  (Confirmed, Frida/Hamm, runtime-tested)
 *   pause flag          800674A4 -> g_paused      (Confirmed, Frida/Hamm, runtime-tested)
 *   world->screen       800613B8 -> g_screen_mat  (Confirmed, Frida, runtime-tested)
 *   ordering table      800774E4 -> g_ot          (Confirmed, Frida; 0x1001 entries)
 *   packet pointer      80056D48 -> g_prim_next   (Confirmed, Frida; annotations g_PrimNext)
 *   SFX voice slots     80077540 -> g_voices      (Likely: same 8-byte slot, +0 0xFFFF free,
 *                                                  +6 sound id; BAG2 has 14 slots, BAG1 20)
 *   texture records     80057E54[side][6]+0x18 -> g_tex_slots[side][id]
 *                                                 (Confirmed layout, Frida's wolf uses
 *                                                  +0x3E/+0x3F/+0x44/+0x46 of the same record)
 *   character id / side +2 / +3 -> +4 / +5      (Confirmed, docs/PORTING_BAG1.md 4)
 *   nodes               inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0 (Confirmed)
 *   node world matrix   +0x2C, translation +0x40 (MATRIX.t) in both (Confirmed)
 *   hand node           801DC5C9 (index set by the hand handler with node 17's child)
 *                       -> node 17's child pointer +0x98 (Confirmed: BAG1 codes 0/4/5/6
 *                       store the same node into both; pinky_hand keeps BAG2's link)
 *   opponent target     opp +0x54 / +0x5C = node[opp+0x36F2] translation x / z
 *                       (+0x14 + idx*0x100 + 0x40 / 0x48). BAG1's node map writes 12 to
 *                       +0x36F2, as BAG2's (pinky_node_map) writes 12 to +0x80A, so
 *                       -> node[opp+0x80A] +0x40 / +0x48 (Confirmed: offsets resolved;
 *                       Likely: the opponent's node is in the same frame as hers, as
 *                       Hamm's opponent position is)
 *   draw frame          BAG2 dancers are drawn in their stage frame +0x14C4: compose
 *                       world->screen with it, as Frida's wolf (Shorty fix) and Hamm's
 *                       burger do (Confirmed at runtime for those; Likely here)
 *   sounds              0x1603 throw -> 0x2303, 0x1609 card lands -> 0x2309
 *                       (her bank is renumbered 0x16xx -> 0x23xx, pinky_assets.SFX)
 * The resident functions are byte-identical to BAG1's (tools/test_pinky_overlay.py checks
 * every one against the BAG1 executable), except Sfx_PlayOnVoice (Likely, same structure).
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#include "pinky_tarot.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/pinky_overlay.py FUNCTIONS / GLOBALS) ---- */
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);     /* 8004588C = BAG1 8004ACCC */
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);                    /* 8004633C = BAG1 8004BA5C */
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *v);                   /* 80045DDC = BAG1 8004AE8C */
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);                   /* 80045E0C = BAG1 8004AEBC */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = BAG1 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = BAG1 8004B08C */
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3,
                         s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3,
                         s32 *p, s32 *flag);                        /* 8004619C = BAG1 8004B56C */
extern s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2);                /* 8004616C = BAG1 8004B53C */
extern void SetPolyFT4(POLY_FT4 *p);                                /* 8004AE6C = BAG1 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                     /* 8004AD9C = BAG1 8004FA0C */
extern int Rand(void);                                              /* 8004B5DC = BAG1 800500FC */
extern int Sfx_Play(int id, int a, int b, int c);                   /* 8002D230 = BAG1 800350E4 */
extern int Sfx_PlayOnVoice(int voice, int id, int a, int b, int c); /* 8002D050 ~ BAG1 80034F40 */

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern u8 *g_actor[2][2];                /* [side][object]: object 0 = the character */
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table */
extern POLY_FT4 *g_prim_next;            /* next free packet */
extern volatile u16 g_voices[14][4];     /* SFX voice slots: [0] 0xFFFF = free, [3] = sound id */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_TARGET_NODE 0x80A   /* BAG1 +0x36F2 */
#define CHAR_STAGE_MAT   0x14C4
#define CHAR_BASE_SCALE  0x1514  /* BAG1 +0x43B8; Actor_BindData's per-id scale (Kelly's 85 for id 21) */
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_MATRIX      0x2C
#define NODE_POS         0x40    /* x, y, z: the world matrix's translation */
#define NODE_CHILD       0x98
#define HAND_PARENT      17      /* her right forearm; its child is the hand in use (18/20/22) */
/* texture record list (second record = her second model TIM: eyes, label, cards) */
#define TEX_U            0x3E
#define TEX_V            0x3F
#define TEX_CLUT         0x44
#define TEX_TPAGE        0x46

#define SFX_THROW        0x2303  /* BAG1 0x1603 */
#define SFX_LAND         0x2309  /* BAG1 0x1609 */
#define VOICES           14
/* BAG1 world lengths are sized for her BAG1 actor scale: table 800558FC[6] = 131, passed
 * to the actor setup 800320C0 (Confirmed, BAG1 80030A10). BAG2 draws her at her base scale
 * (85 on native stages, 132 after the shared BAG1-stage framing), so every BAG1 length
 * (card size, heights, speeds, gravity, offsets around the opponent) is converted by
 * base/131. Without it the cards are about 1.5x BAG1's size next to her on native stages
 * (runtime 2026-10-28: thrown cards as tall as Pinky). Lengths taken from her own node
 * matrices (the hand offset) already carry her scale and are not converted. */
#define BAG1_PINKY_SCALE 131

enum { HOLD, RISE, FALL, REST, FADE };

/* One card, 0x4C bytes as in BAG1 (record 801DC5D4 + set*0xE4 + card*0x4C). */
typedef struct {
    VECTOR pos;        /* +0x00 */
    VECTOR vel;        /* +0x10: only vy (+0x14) is used; launch also zeroes +0x10/+0x18 */
    SVECTOR rot;       /* +0x20 */
    s32 scale;         /* +0x28: 0x1000 = 1 */
    u16 bright;        /* +0x2C: grey level, fades out */
    u16 pad2e;
    s16 semi;          /* +0x30: 0 opaque, else semi-transparency mode + 1 */
    u8 pad32[12];
    s16 clut_row;      /* +0x3E: CLUT row of her card texture */
    s16 timer;         /* +0x40 */
    s8 active;         /* +0x42 */
    u8 pad43[5];
    s8 face;           /* +0x48: 0..3 = which card */
    s8 state;          /* +0x49 */
    u8 pad4a[2];
} Card;
_Static_assert(sizeof(Card) == 0x4C, "BAG1 card record");

/* Effect state (BAG1 bss 801DC5D4..801DC7B4). Zero-initialised data in the overlay
 * image (-fno-zero-initialized-in-bss), so every overlay load starts clean. */
static struct {
    Card card[2][3];   /* 801DC5D4: two sets, so a new deal does not cut a fading set */
    u16 voice[2];      /* 801DC79C: voice of the landing sound */
    u8 running;        /* 801DC7A0 */
    u8 set;            /* 801DC7A1: set being dealt */
    u8 looping[2];     /* 801DC7A2: landing sound started */
    u8 deck[2][4];     /* 801DC7A4: faces not dealt yet */
    s32 frames[2];     /* 801DC7AC: frames left until the cards must land */
    u8 side[2];        /* NEW CE: the side each set falls on (BAG1: always the opponent) */
    PortPair R;        /* NEW CE: the attack's source/target (port_reflect.h) */
} T = {0};

static const VECTOR hand_offset = {0, -0x1000, -0x1000, 0};    /* 801DC564 = 801DC588 */
static const u8 clut_rows[4] = {1, 4, 2, 3};                   /* 801DC560 = 801DC598 */
static const s32 fall_delay[3] = {0, 12, 22};                  /* 801DC59C */
static const s16 face_uv[5][2] = {                             /* 801DC5A8: u, v */
    {0x80, 0}, {0xA0, 0}, {0xC0, 0}, {0xE0, 0},
    {0x80, 0x40},                                              /* back of a card */
};
static const SVECTOR quad[4] = {                               /* built on the stack in BAG1 */
    {-0x40, 0x80, 0, 0}, {0x40, 0x80, 0, 0}, {-0x40, -0x80, 0, 0}, {0x40, -0x80, 0, 0},
};

#define NOINLINE __attribute__((noinline))

/* A BAG1 world length at her current BAG2 size. */
NOINLINE static s32 bag1_len(u8 *c, s32 v)
{
    s32 base = AT(c, CHAR_BASE_SCALE, s32);
    if (base <= 0)
        return v;
    return v * base / BAG1_PINKY_SCALE;
}

/* 0x100 or -0x100 at random (BAG1: 0x100 - (rand() % 2) * 0x200) */
NOINLINE static s16 random_tilt(void)
{
    return 0x100 - (Rand() % 2) * 0x200;
}

/* Take deck[set][k] and close the gap (BAG1 801DB0D0 / 801DB8D8 loops). */
NOINLINE static int take_face(int set, int k, int left)
{
    u8 *deck = T.deck[set];
    int face = deck[k];
    for (; k < left - 1; k++)
        deck[k] = deck[k + 1];
    return face;
}

NOINLINE static u8 *hand_node(u8 *c)
{
    u8 *parent = AT(c, CHAR_NODES, u8 *) + HAND_PARENT * NODE_SIZE;
    u8 *hand = AT(parent, NODE_CHILD, u8 *);
    return hand ? hand : parent;
}

/* pos = hand world matrix * (0, -0x1000, -0x1000) + hand translation (801DAF18, 801DB530) */
NOINLINE static void at_hand(Card *k, u8 *c)
{
    u8 *h = hand_node(c);
    ApplyMatrixLV((MATRIX *)(h + NODE_MATRIX), (VECTOR *)&hand_offset, &k->pos);
    k->pos.vx += AT(h, NODE_POS + 0, s32);
    k->pos.vy += AT(h, NODE_POS + 4, s32);
    k->pos.vz += AT(h, NODE_POS + 8, s32);
}

/* Is the landing sound still playing on this voice? (801DB3B4..801DB3E4, 801DBB4C..) */
NOINLINE static int voice_plays_land(int voice)
{
    /* BAG1 indexes its slot table without a bound; a failed play leaves -1 here. */
    if (voice >= VOICES)
        return 0;
    return g_voices[voice][0] != 0xFFFF && g_voices[voice][3] == SFX_LAND;
}

NOINLINE static void copy_card(Card *to, const Card *from)
{
    const u32 *s = (const u32 *)from;
    u32 *d = (u32 *)to;
    int i;
    for (i = 0; i < (int)(sizeof(Card) / 4); i++)
        d[i] = s[i];
}

/* 801DBDA4: one card as a POLY_FT4 billboard. */
NOINLINE static void card_draw(int set, int i, u8 *c)
{
    Card *k = &T.card[set][i];
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    u16 tpage = AT(tex, TEX_TPAGE, u16);
    MATRIX m, stage, w;
    VECTOR size;
    s32 xy[4], p, flag, otz;
    const s16 *uv;
    u8 u, v;
    POLY_FT4 *pk;
    u32 *ot;

    RotMatrix(&k->rot, &m);
    TransMatrix(&m, &k->pos);
    size.vx = size.vy = size.vz = bag1_len(c, k->scale);
    ScaleMatrix(&m, &size);
    /* BAG1: CompMatrix(world->screen, m). BAG2 adds the dancer's stage frame. */
    CompMatrix(&g_screen_mat, (MATRIX *)(c + CHAR_STAGE_MAT), &stage);
    CompMatrix(&stage, &m, &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    otz = RotTransPers4((SVECTOR *)&quad[0], (SVECTOR *)&quad[1], (SVECTOR *)&quad[2],
                        (SVECTOR *)&quad[3], &xy[0], &xy[1], &xy[2], &xy[3], &p, &flag);
    if ((u32)(otz - 0x60) > 0x1000 || flag < 0)
        return;

    pk = g_prim_next;
    g_prim_next = pk + 1;
    SetPolyFT4(pk);
    uv = NormalClip(xy[0], xy[1], xy[2]) < 0 ? face_uv[4] : face_uv[(int)k->face];
    u = tex[TEX_U] + uv[0];
    v = tex[TEX_V] + uv[1];
    pk->r0 = pk->g0 = pk->b0 = (u8)k->bright;
    pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
    pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
    pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
    pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
    if (k->semi) {
        SetSemiTrans(pk, 1);
        tpage |= (k->semi - 1) << 5;
    }
    pk->tpage = tpage;
    pk->clut = AT(tex, TEX_CLUT, u16) + (k->clut_row << 6);
    pk->u0 = u;        pk->v0 = v;
    pk->u1 = u + 0x1F; pk->v1 = v;
    pk->u2 = u;        pk->v2 = v + 0x3F;
    pk->u3 = u + 0x1F; pk->v3 = v + 0x3F;
    /* addPrim(ot + otz - 0x60, pk) */
    ot = g_ot + (otz - 0x60);
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* 801DB4AC, state 0: held in her hand. */
NOINLINE static void card_hold(int set, int i, u8 *c)
{
    at_hand(&T.card[set][i], c);
    card_draw(set, i, c);
}

/* 801DB5A8, state 1: thrown up; after 4 frames it aims at the opponent and becomes three. */
NOINLINE static void card_rise(int set, int i, u8 *c)
{
    Card *k = &T.card[set][i], *k0 = &T.card[set][0], *k1 = k0 + 1, *k2 = k0 + 2;
    s32 dt = g_frame_step, a = bag1_len(c, dt * 6), vy = k->vel.vy;
    u8 *opp, *node;
    s32 f, tx, tz, off;

    k->vel.vy = vy - a;
    k->pos.vy += vy * dt + ((dt * a) >> 1);
    if (k->vel.vy < 0)
        k->vel.vy = 0;
    card_draw(set, i, c);
    k->timer += (u16)g_frame_step;
    if (k->timer < 4)
        return;

    T.frames[set] -= k->timer;
    k->timer = 0;
    k->scale <<= 3;
    /* target: x / z of the opponent's node +0x80A (BAG1 opp +0x54 / +0x5C). BAG1 assumes an
     * opponent; without one (not seen in a match) the cards come down where they are. */
    off = bag1_len(c, 0x200);
    tx = k->pos.vx;
    tz = k->pos.vz - off;
    opp = g_actor[T.side[set]][0];                /* NEW CE (BAG1: c[CHAR_SIDE] ^ 1) */
    if (opp) {
        node = AT(opp, CHAR_NODES, u8 *) + opp[CHAR_TARGET_NODE] * NODE_SIZE;
        tx = AT(node, NODE_POS + 0, s32);
        tz = AT(node, NODE_POS + 8, s32);
    }
    k->vel.vy = 0;
    f = T.frames[set];
    /* start high enough to land at its resting height when the request ends (state 2
     * falls 32*f*f in f frames) */
    k->pos.vy = bag1_len(c, ((k->scale << 7) >> 12) + ((f * (f << 6)) >> 1));
    k->pos.vx = tx;
    k->pos.vz = tz + off;
    k->rot.vy = 0;
    k->state = FALL;

    copy_card(k1, k0);
    copy_card(k2, k1);
    k1->active = 1;
    k2->active = 1;

    k1->pos.vx = tx - off;
    k1->pos.vz = tz;
    k1->rot.vy = 0xE00;
    k1->rot.vz = random_tilt();
    k1->timer = 0;
    k1->face = take_face(set, Rand() % 3, 3);
    k1->clut_row = clut_rows[(int)k1->face];

    k2->pos.vx = tx + off;
    k2->pos.vz = tz;
    k2->rot.vy = 0x200;
    k2->rot.vz = random_tilt();
    k2->timer = 0;
    k2->face = T.deck[set][Rand() % 2];
    k2->clut_row = clut_rows[(int)k2->face];
}

/* Landing sound: one voice per set, restarted for each card (801DBAEC..801DBBA8). */
NOINLINE static void land_sound(int set)
{
    if (!T.looping[set]) {
        T.voice[set] = (u16)Sfx_Play(SFX_LAND, -1, -1, -1);
        T.looping[set] = 1;
    } else if (voice_plays_land(T.voice[set])) {
        Sfx_PlayOnVoice((s16)T.voice[set], SFX_LAND, -1, -1, -1);
    } else {
        T.voice[set] = (u16)Sfx_Play(SFX_LAND, -1, -1, -1);
    }
}

/* 801DB9F8, state 2: after its delay, falls with gravity onto the opponent. */
NOINLINE static void card_fall(int set, int i, u8 *c)
{
    Card *k = &T.card[set][i];
    s32 dt, a, drop, rest;

    k->timer += (u16)g_frame_step;
    if (k->timer < fall_delay[i])
        return;                                   /* not drawn while it waits */
    dt = g_frame_step;
    a = bag1_len(c, dt << 6);
    drop = k->vel.vy * dt + ((dt * a) >> 1);
    k->vel.vy += a;
    k->timer = (s16)fall_delay[i];
    rest = bag1_len(c, (k->scale << 7) >> 12);
    k->pos.vy -= drop;
    if (rest >= k->pos.vy) {
        land_sound(set);
        k->timer = 0;
        k->state = REST;
        k->pos.vy = rest;
    }
    card_draw(set, i, c);
}

/* 801DBC24, state 3: lies there for 0x20 frames. */
NOINLINE static void card_rest(int set, int i, u8 *c)
{
    Card *k = &T.card[set][i];

    card_draw(set, i, c);
    k->timer += (u16)g_frame_step;
    if (k->timer >= 0x20) {
        k->semi = 2;
        k->state = FADE;
    }
}

/* 801DBCC0, state 4: fades out, drawn twice (semi mode 1, then mode 2 with CLUT row 5). */
NOINLINE static void card_fade(int set, int i, u8 *c)
{
    Card *k = &T.card[set][i];
    s16 semi, row;
    u16 bright;

    k->bright -= (u16)(g_frame_step << 2);
    if ((s16)k->bright <= 0) {
        k->bright = 0;
        k->active = 0;
    }
    card_draw(set, i, c);
    semi = k->semi;
    row = k->clut_row;
    bright = k->bright;
    k->semi = 3;
    k->clut_row = 5;
    card_draw(set, i, c);
    k->bright = bright;
    k->semi = semi;
    k->clut_row = row;
}

/* 801DB350: BAG1 calls the state through the table 801DC574. */
NOINLINE static void cards_update(u8 *c)
{
    int set, i, live = 0;

    for (set = 0; set < 2; set++) {
        if (T.looping[set] == 1 && !voice_plays_land(T.voice[set]))
            T.looping[set] = 0;
        for (i = 0; i < 3; i++) {
            Card *k = &T.card[set][i];
            if (k->active == 1) {
                switch (k->state) {
                case HOLD: card_hold(set, i, c); break;
                case RISE: card_rise(set, i, c); break;
                case FALL: card_fall(set, i, c); break;
                case REST: card_rest(set, i, c); break;
                case FADE: card_fade(set, i, c); break;
                }
            }
            live += k->active;
        }
    }
    if (!live) {
        T.running = 0;
        T.set = 0;
    }
}

/* 801DB2A0: paused, draw only. */
NOINLINE static void cards_draw(u8 *c)
{
    int set, i;

    for (set = 0; set < 2; set++)
        for (i = 0; i < 3; i++)
            if (T.card[set][i].active == 1)
                card_draw(set, i, c);
}

/* 801DAEA0, event 0 (clip frame 18): a card appears in her hand, face down. */
NOINLINE static void deal(u8 *c)
{
    int set = (T.set + T.running) & 1, j;
    Card *k = &T.card[set][0];

    T.set = set;
    at_hand(k, c);
    T.looping[set] = 0;
    T.voice[set] = 0;
    k->active = 1;
    k[2].active = 0;
    k[1].active = 0;
    k->rot.vx = 0;
    k->rot.vy = 0x800;
    k->rot.vz = 0;
    k->bright = 0x80;
    for (j = 0; j < 4; j++)
        T.deck[set][j] = j;
    k->face = take_face(set, Rand() % 4, 4);
    k->clut_row = clut_rows[(int)k->face];
    k->state = HOLD;
    k->semi = 0;
    k->scale = 0x800;
    k->timer = 0;
}

/* 801DB174, event 2 (clip frame 71): throw sound, the card flies up. */
NOINLINE static void throw_card(u8 *c, int frames)
{
    int set = T.set;
    Card *k = &T.card[set][0];

    T.looping[set] = 0;
    T.voice[set] = 0;
    Sfx_Play(SFX_THROW, -1, -1, -1);
    T.frames[set] = frames;
    T.side[set] = T.R.dst;                        /* NEW CE */
    k->vel.vx = 0;                                /* 801DB340 */
    k->vel.vy = bag1_len(c, 0x80);
    k->vel.vz = 0;
    k->state = RISE;
    k->rot.vz = random_tilt();
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): a card dealt at the parrier's head
 * (the node the cards aim at) is thrown at the new target, landing at the native arrival time. */
NOINLINE static void cards_reflect(u8 *c)
{
    u8 *a = g_actor[T.R.src][0], *node;
    Card *k;

    deal(c);
    k = &T.card[T.set][0];
    if (a) {
        node = AT(a, CHAR_NODES, u8 *) + a[CHAR_TARGET_NODE] * NODE_SIZE;
        k->pos.vx = AT(node, NODE_POS + 0, s32);
        k->pos.vy = AT(node, NODE_POS + 4, s32);
        k->pos.vz = AT(node, NODE_POS + 8, s32);
    }
    throw_card(c, port_reflect_arrive(c));
    T.running = 1;
}

void tarot_attack(u8 *c, int value, int frames)
{
    if (value == 0)
        deal(c);
    else if (value == 2) {
        port_pair_arm(&T.R, c);                   /* NEW CE */
        throw_card(c, frames);
    }
    T.running = 1;                                /* BAG1 sets it for every value */
}

void tarot_frame(u8 *c)
{
    if (port_result(&T.R, c) == PORT_REFLECT)     /* NEW CE: BAG1 never read the result */
        cards_reflect(c);
    if (T.running != 1)
        return;
    if (!g_paused)
        cards_update(c);
    else
        cards_draw(c);
}

void tarot_reset(void)
{
    int set, i;

    T.running = 0;
    T.set = 0;
    for (set = 0; set < 2; set++)
        for (i = 0; i < 3; i++)
            T.card[set][i].active = 0;
    T.R.armed = 0;
}
