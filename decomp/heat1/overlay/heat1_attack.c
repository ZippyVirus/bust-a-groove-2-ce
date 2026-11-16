/*
 * heat1_attack.c -- BAG1 Heat's attack effect and eye blink, ported to his BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Heat's own effect code; no BAG2 Heat code runs.
 *
 * What the attack looks like (read from the BAG1 code below): a fire column grows at Heat's
 * feet and burns there while he winds up, dies down, then shoots up into the sky as a
 * hanging flame; it comes down on the opponent from high above, and where it lands a ring of
 * fire bursts out of the floor (eight additive quads between a floor ring and a widening top
 * ring that rises and fades) while 24 small flames are thrown up around the opponent, fall
 * back, squash and fade; the column itself spreads into a low, wide flame and fades. Every
 * flame is the 14-frame fire animation of his second model TIM. Sound 0x1005 (BAG1 bank;
 * 0x2505 in his renumbered bank) when it starts. BAG1's effect is timed only by the request
 * length passed with the attack event: it never reads the attack's result, and the victim's
 * reaction (state 202, effect 1 = BAG1 table 80054E78[0]) is the executable's, in both games.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): BAG2 attacks can be countered,
 * and native effects then fly back (native Heat_CheckArrival 801CC860). On the judgement frame
 * after a counter the column now starts again at the parrier's feet and comes down on Heat, so
 * that it lands at the native arrival time; a re-counter sends it back again. Each fire keeps its
 * own source and target side; rings and sparks are drawn at the side the last fire landed on.
 *
 * Source: BAG1 USA PLAYER1E/P_HEATA1.DFS, DBI_ child, body loaded at 801DA778 (8896 bytes,
 * bss 3576 from 801DCA38; P2 copy P_HEATB1 at 801DDF94). Function map (Confirmed, disassembly):
 *   fire_reset    <- 801DA940  clears the 3 fires, 72 sparks, 3 rings (called by init)
 *   fire_launch   <- 801DAA10  attack: first free fire, sound 0x1005 (BAG1 table 80059424[0]
 *                              -> wrapper 801DC6A8 passes a2, the request length)
 *   effect_frame  <- 801DAC24  matrices, then every live fire, ring and spark
 *   fire_update   <- 801DAD98  draw, animate, 6-state machine (jump table 801DA77C)
 *   ring_start    <- 801DB64C
 *   ring_update   <- 801DB6B0/801DB6B8  rise, widen, fade; build and draw the 8 quads
 *   spark_start   <- 801DBC34
 *   spark_update  <- 801DBD28/801DBD30  fly, land, squash, fade; draw
 *   rnd / rnd_mod <- 801DC118 / 801DC160
 *   heat1_blink   <- 801DC6C8  eye blink, through hand codes 101..106
 *   fire_frame    <- 801DC7EC  per-frame hook (BAG1 table 80055924[0])
 *   heat1_eye     <- hand handler 801DC29C cases 0, 101..106 (MoveImage of eye frames)
 * BAG1's state table is an indirect jump; here it is a switch.
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines); Likely =
 * strong evidence, not yet seen in the running game. Full evidence: notes/heat1_port/OVERLAY.md.
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/heat1_overlay.py):
 *   character pointers  80069390 -> g_actor[side][object]        (Confirmed)
 *   frame step / pause  800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   world->screen       800613B8 -> g_screen_mat, composed with a dancer's stage frame +0x14C4:
 *                       the attacker's while the fire is at Heat (states 0-3), the victim's
 *                       once it is over the victim and for the ring and sparks, as BAG2 Heat's
 *                       own effect draw does (801CEB74 composes *(+0x4E60) +0x14C4 for his own
 *                       effects and *(+0x4E68) +0x14C4, the opponent's, for those at the
 *                       opponent) (Confirmed in BAG2 Heat; Likely for this port)
 *   ordering table      800774E4 -> g_ot; packets 80056D48 -> g_prim_next (Confirmed)
 *   texture records     80057E54[side][0] (BAG1 hard-codes Heat's id) -> g_tex_slots[side][id]
 *                       (Confirmed layout: 0x30-byte TimSprite records, +0x0E u, +0x0F v,
 *                       +0x14 clut, +0x16 tpage, +0x28/+0x2A VRAM pixel x/y; fire uses record 1
 *                       (+0x3E/+0x3F/+0x44/+0x46), the blink records 0 (+0x28) and 2 (+0x88))
 *   position x / z      +0x36F4 / +0x36FC -> +0x810 / +0x818 (Confirmed)
 *   base scale y        +0x43BC -> +0x1518 (Confirmed)
 *   spawn y             (BAG1 literal 0, the floor) -> +0x1528 (BAG1 +0x43CC; see deviations)
 *   RotTransPers        8004B47C -> 800460AC (Confirmed: byte-identical)
 *   RotTransPers4       8004B56C -> 8004619C (Confirmed: byte-identical)
 *   SetRot/TransMatrix  8004AFFC / 8004B08C -> 80045F4C / 80045FDC (Confirmed: byte-identical)
 *   SetPolyFT4          8004FB0C -> 8004AE6C (Confirmed: byte-identical)
 *   SetSemiTrans        8004FA0C -> 8004AD9C (Confirmed: identical)
 *   SetShadeTex         8004FA3C (code byte &= 0xFE for 0): BAG2 has no copy; after SetPolyFT4
 *                       the bit is already clear, so it is written inline (Confirmed)
 *   rsin / rcos         80049E1C / 80049EEC -> 80044FCC / 8004509C (Confirmed, gaso test)
 *   rand                800500FC -> Rand 8004B5DC (Confirmed: byte-identical)
 *   MoveImage           8004D044 -> 800482F4 (Confirmed: identical but its internal call and
 *                       string address; BAG2 Heat's own blink calls 800482F4 the same way)
 *   Sfx_Play            800350E4 -> 8002D230 (Confirmed, Frida/Hamm runtime)
 *   sound               0x1005 -> 0x2505 (his bank renumbered 0x10xx -> 0x25xx)
 *
 * BAG1 world lengths are sized for his BAG1 actor scale 800558FC[0] = 128 (Confirmed); every
 * BAG1 constant length (sprite sizes, heights, speeds, gravity, offsets) is converted by
 * base/128 (len()), as Pinky's bag1_len and Gas-O's own_len. Terms BAG1 derives from a dancer's
 * base scale already carry that dancer's BAG2 size.
 *
 * Deviations from BAG1, all forced by BAG2 or defensive (documented in OVERLAY.md):
 *   - BAG1 stage 11 (Robo-Z's, *(800979D4) == 11) raises the start/target heights and quarters
 *     the fire before its fall; BAG2 has no such stage: the ordinary branch is used;
 *   - the floor (BAG1's literal 0 outside stage 11) is each dancer's spawn height +0x1528, which
 *     is 0 wherever BAG1's floor was 0;
 *   - the flames add record 1's u/v, as the ring (and BAG2's native users) do: identical while
 *     the TIM starts at its page origin, as BAG1's 256-wide TIM must;
 *   - the ring's OT index (BAG1 otz - 0x60 - 500, unclamped) is clamped at 0;
 *   - divisions by frames/4, /6, /8, /16 use 1 for 0 (the R3000 code GCC emits traps on 0);
 *   - no opponent object (not seen in a match): the fire targets Heat himself.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#include "heat1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/heat1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = BAG1 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = BAG1 8004B08C */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);   /* 800460AC = BAG1 8004B47C */
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3,
                         s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3,
                         s32 *p, s32 *flag);                        /* 8004619C = BAG1 8004B56C */
extern void SetPolyFT4(POLY_FT4 *p);                                /* 8004AE6C = BAG1 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                     /* 8004AD9C = BAG1 8004FA0C */
extern int Rand(void);                                              /* 8004B5DC = BAG1 800500FC */
extern int rsin(int a);                                             /* 80044FCC = BAG1 80049E1C */
extern int rcos(int a);                                             /* 8004509C = BAG1 80049EEC */
extern int MoveImage(RECT *r, int x, int y);                        /* 800482F4 = BAG1 8004D044 */
extern int Sfx_Play(int id, int a, int b, int c);                   /* 8002D230 = BAG1 800350E4 */

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern u8 *g_actor[2][2];                /* [side][object]: object 0 = the character */
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table */
extern POLY_FT4 *g_prim_next;            /* next free packet */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4
#define CHAR_BASE_Y      0x1518  /* BAG1 +0x43BC */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
/* texture records (0x30-byte TimSprite records, record list of his model TIMs) */
#define TEX_U            0x3E    /* record 1 (fire sheet, BAG1 P_HEATA1 child 5) +0x0E */
#define TEX_V            0x3F
#define TEX_CLUT         0x44
#define TEX_TPAGE        0x46
#define TEX_FACE_X       0x28    /* record 0 (body/face, child 4) VRAM pixel x / y */
#define TEX_FACE_Y       0x2A
#define TEX_EYES_X       0x88    /* record 2 (eye frames, child 6) VRAM pixel x / y */
#define TEX_EYES_Y       0x8A

#define SFX_FIRE         0x2505  /* BAG1 0x1005 */
#define BAG1_HEAT_SCALE  128     /* BAG1 800558FC[0] */
#define FIRES            3
#define RINGS            3
#define SPARKS           72
#define SPARK_BURST      24

/* Fire column (BAG1 801DCA48 + i*0x44: +0 active, +2 state, +4 frames, +8 timer, +0xC frame,
 * +0xE short rows, +0x10 hangs, +0x12/14/16 from, +0x18/1A/1C to, +0x20 bright x4096,
 * +0x24/28 size, +0x2C/30 target size, +0x34 steps, +0x38 position, +0x40 victim base scale). */
typedef struct {
    s16 active, state;
    s32 frames, timer;
    s16 frame, short_rows, hang;
    s16 from[3], to[3];
    u8 src, dst;         /* NEW CE (was padding): the sides it burns at / lands on */
    s32 bright, w, h, w_to, h_to, steps;
    SVECTOR pos;
    s32 victim_scale;
} Fire;
/* Burst ring (BAG1 801DD778 + i*0x3C: +0 active, +2 timer, +4 bright, +8 top radius, +0xC
 * texture rows, +0x14 top height, +0x24 vy, +0x30 centre, +0x38 victim base scale). */
typedef struct {
    s16 active, timer;
    s32 bright, top_r, rows, y, vy, scale;
    s16 x, z, floor;
} Ring;
/* Spark (BAG1 801DCB18 + i*0x2C: +0 active, +1 state, +2 frame, +3 bright, +4 rows, +5 flip,
 * +8 size, +0xC/10/14 position x4096, +0x1C/20/24 velocity x4096). `floor` is BAG2-only. */
typedef struct {
    u8 active, state, frame, bright, rows, flip;
    s16 floor;
    s32 size, pos[3], vel[3];
} Spark;

/* BAG1 bss 801DCA38..801DD830. Placed in the overlay's bss (NOLOAD, zeroed by the DBI loader
 * 8001F7E0 on every load); as in BAG1, init clears the run flags and every field is written
 * before it is read. */
static struct {
    Fire fire[FIRES];
    Ring ring[RINGS];
    Spark spark[SPARKS];
    u8 *tex;             /* 801DD82C: this frame's texture records */
    u8 *frame_of;        /* BAG2 only: whose stage frame the GTE holds now */
    s32 base;            /* BAG2 only: his base scale, for len() */
    u8 eye[2];           /* 801DCA38 / 801DCA39: eye frame shown */
    u8 blink_on;         /* 801DCA3A */
    u8 blink_t;          /* 801DCA3B */
    u8 blink_phase;      /* 801DCA3C */
    u8 impact;           /* NEW CE: side the last fire landed on (rings and sparks are drawn there) */
    PortPair R;          /* NEW CE: the attack's source/target (port_reflect.h) */
} G __attribute__((section(".bss.heat1")));

/* 801DCA18: the 14 frames of the fire animation, {u, v} on his second model TIM, 32 wide. */
static const u8 fire_uv[14][2] = {
    {0x00, 0x00}, {0x20, 0x00}, {0x40, 0x00}, {0x60, 0x00}, {0x80, 0x00}, {0xA0, 0x00}, {0xC0, 0x00},
    {0xE0, 0x00}, {0x00, 0x78}, {0x20, 0x78}, {0x40, 0x78}, {0x60, 0x78}, {0x80, 0x78}, {0xA0, 0x78},
};
/* hand handler 801DC35C..801DC5B0: where each eye is on his face texture (VRAM, from record 0's
 * pixel x/y) */
static const s16 eye_at[2][2] = {{8, 0}, {0x22, 0x25}};

/* A BAG1 world length at his current BAG2 size. */
NOINLINE static s32 len(s32 v)
{
    if (G.base <= 0)
        return v;
    return v * G.base / BAG1_HEAT_SCALE;
}

/* frames/n with BAG1's rounding (towards zero), never 0 as a divisor. */
NOINLINE static s32 part(s32 frames, s32 n)
{
    s32 q = frames / n;
    return q ? q : 1;
}

/* NEW CE: the dancer on a side (BAG1 victim(): always side ^ 1). */
NOINLINE static u8 *dancer(u8 *c, int side)
{
    u8 *o = g_actor[side][0];
    return o ? o : c;
}

/* GTE rotation/translation = world->screen composed with this dancer's stage frame. */
NOINLINE static void gte_frame(u8 *o)
{
    MATRIX w;

    if (G.frame_of == o)
        return;
    G.frame_of = o;
    CompMatrix(&g_screen_mat, (MATRIX *)(o + CHAR_STAGE_MAT), &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
}

NOINLINE static void add_prim(int at, POLY_FT4 *pk)
{
    u32 *ot = g_ot + at;
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* A flame sprite as BAG1 builds it (801DAEA0..801DB0F8 and 801DBF84..801DC104): POLY_FT4
 * written by hand (length 9, code 0x2E = textured, semi-transparent), additive (tpage ABR 1),
 * record 1's tpage and CLUT row 0, frame f of fire_uv. */
NOINLINE static POLY_FT4 *flame(int f, int rows, int grey)
{
    u8 *tex = G.tex;
    POLY_FT4 *pk = g_prim_next;
    u8 u = tex[TEX_U] + fire_uv[f][0], v = tex[TEX_V] + fire_uv[f][1];

    g_prim_next = pk + 1;
    ((u8 *)pk)[3] = 9;
    pk->code = 0x2E;
    pk->tpage = (AT(tex, TEX_TPAGE, u16) & 0xFF9F) | 0x20;
    pk->clut = AT(tex, TEX_CLUT, u16);
    pk->r0 = pk->g0 = pk->b0 = (u8)grey;
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = u + 0x1F;
    pk->v0 = pk->v1 = v;
    pk->v2 = pk->v3 = v + rows;
    return pk;
}

/* 801DC118: rand() % 2n - n (0 when rand() is 0 or n is 0) */
NOINLINE static s32 rnd(s32 n)
{
    s32 r;

    if (!n)
        return 0;
    r = Rand();
    if (!r)
        return 0;
    return r % (n << 1) - n;
}

/* 801DC160: rand() % n (0 when rand() is 0 or n is 0) */
NOINLINE static s32 rnd_mod(s32 n)
{
    s32 r;

    if (!n)
        return 0;
    r = Rand();
    if (!r)
        return 0;
    return r % n;
}

/* 801DA940 */
void fire_reset(void)
{
    int i;

    for (i = 0; i < FIRES; i++)
        G.fire[i].active = 0;
    for (i = 0; i < SPARKS; i++)
        G.spark[i].active = 0;
    for (i = 0; i < RINGS; i++)
        G.ring[i].active = 0;
    G.R.armed = 0;
}

/* 801DAA10: the first free fire starts at his feet aimed at the opponent's; sound 0x1005.
 * NEW CE: from side src to side dst (BAG1: from his side to side ^ 1). */
NOINLINE static void fire_start(u8 *c, int src, int dst, int frames)
{
    u8 *own = dancer(c, src), *opp = dancer(c, dst);
    int i;

    G.base = AT(c, CHAR_BASE_Y, s32);
    for (i = 0; i < FIRES; i++) {
        Fire *p = &G.fire[i];
        if (p->active)
            continue;
        p->active = 1;
        p->state = 0;
        p->frames = frames;
        p->timer = frames / 4;
        p->bright = 0x80000;
        p->w = 1;
        p->h = 1;
        p->w_to = len(500);
        p->h_to = len(600);
        p->steps = 15;
        p->frame = 0;
        p->short_rows = 0;
        p->hang = 0;
        p->from[0] = p->pos.vx = (s16)AT(own, CHAR_POS_X, s32);
        p->from[1] = p->pos.vy = (s16)AT(own, CHAR_SPAWN_Y, s32);
        p->from[2] = p->pos.vz = (s16)AT(own, CHAR_POS_Z, s32);
        p->to[0] = (s16)AT(opp, CHAR_POS_X, s32);
        p->to[1] = (s16)AT(opp, CHAR_SPAWN_Y, s32);
        p->to[2] = (s16)AT(opp, CHAR_POS_Z, s32);
        p->victim_scale = AT(opp, CHAR_BASE_Y, s32);
        p->src = (u8)src;
        p->dst = (u8)dst;
        Sfx_Play(SFX_FIRE, -1, -1, -1);
        return;
    }
}

/* 801DAA10 (attack event) */
void fire_launch(u8 *c, int frames)
{
    port_pair_arm(&G.R, c);              /* NEW CE */
    fire_start(c, G.R.src, G.R.dst, frames);
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): the attack's columns go out and
 * one starts at the parrier's feet; BAG1's column lands frames * 17 / 16 after it starts, so it
 * is sized to land at the native arrival time. */
NOINLINE static void fire_reflect(u8 *c)
{
    int i;

    for (i = 0; i < FIRES; i++)
        G.fire[i].active = 0;
    fire_start(c, G.R.src, G.R.dst, port_reflect_arrive(c) * 16 / 17);
}

/* 801DB64C */
NOINLINE static void ring_start(Fire *p, Ring *r)
{
    r->active = 1;
    r->scale = p->victim_scale;
    r->bright = 0x80;
    r->timer = 0;
    r->y = 0;
    r->vy = r->scale << 1;
    r->rows = 0x1F;
    r->top_r = (r->scale << 2) + len(100);
    r->x = p->to[0];
    r->floor = p->to[1];
    r->z = p->to[2];
}

/* 801DBC34: a spark at pos with velocity vel (x4096), advanced two steps. */
NOINLINE static void spark_start(Spark *s, const s32 *pos, const s32 *vel, s16 floor)
{
    int k;

    s->active = 1;
    s->bright = 0x80;
    s->rows = 0x72;
    s->state = 0;
    s->frame = 0;
    s->size = len(0x78);
    s->flip = Rand() & 1;
    s->floor = floor;
    for (k = 0; k < 3; k++) {
        s->pos[k] = pos[k];
        s->vel[k] = vel[k];
    }
    for (k = 0; k < 2; k++) {
        s->pos[0] += s->vel[0];
        s->pos[2] += s->vel[2];
        s->pos[1] += s->vel[1];
    }
}

/* 801DB43C..801DB5C8: the fire lands. A burst ring (if one of the three is free) and up to 24
 * sparks around the victim. BAG1 starts the sparks' height at the raw target height + 100,
 * without the x4096 the x/z get (so they start at the floor); kept, above this victim's floor. */
NOINLINE static void fire_lands(Fire *p)
{
    s32 pos[3], vel[3];
    int i, n;

    G.impact = p->dst;                     /* NEW CE */
    for (i = 0; i < RINGS; i++)
        if (!G.ring[i].active) {
            ring_start(p, &G.ring[i]);
            break;
        }
    for (i = n = 0; i < SPARKS; i++) {
        if (G.spark[i].active)
            continue;
        n++;
        pos[0] = (p->to[0] + len(rnd(0x200))) << 12;
        pos[1] = 100;
        pos[2] = (p->to[2] + len(rnd(0x200))) << 12;
        vel[0] = len(rnd(0x1000) * 24);
        vel[1] = len(rnd_mod(0x1000) * 48);
        vel[2] = len(rnd(0x1000) * 24);
        spark_start(&G.spark[i], pos, vel, p->to[1]);
        if (n >= SPARK_BURST)
            break;
    }
}

/* 801DAD98..801DB0F8: the column, standing on its point or (hang) hanging below it. Projected
 * size: half width (w << 10) / 5 / otz, height h * 460 / otz (BAG2 Heat's own sprites use the
 * same projection). BAG1 quarters w/h on its stage 11 before the fall (not in BAG2). */
NOINLINE static void fire_draw(u8 *c, Fire *p)
{
    s32 sxy, z, flag, otz, hw, hh, grey;
    s16 sx, sy;
    POLY_FT4 *pk;

    gte_frame(dancer(c, p->state < 4 ? p->src : p->dst));
    otz = RotTransPers(&p->pos, &sxy, &z, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    hw = ((p->w << 10) / 5) / otz;
    hh = p->h * 460 / otz;
    grey = p->bright / 4096;               /* BAG1: no lower clamp (state 5 may end below 0) */
    if (grey >= 0x100)
        grey = 0xFF;
    pk = flame(p->frame, p->short_rows ? 0x3F : 0x72, grey);
    if (p->hang) {                         /* texture flipped too */
        u8 v = pk->v0;
        pk->v0 = pk->v1 = pk->v2;
        pk->v2 = pk->v3 = v;
    }
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    pk->x0 = pk->x2 = sx - hw;
    pk->x1 = pk->x3 = sx + hw;
    if (!p->hang) {
        pk->y0 = pk->y1 = sy - hh;
        pk->y2 = pk->y3 = sy;
    } else {
        pk->y0 = pk->y1 = sy;
        pk->y2 = pk->y3 = sy + hh;
    }
    add_prim(otz - 0x60, pk);
}

/* 801DAD98: draw, then (unpaused) animate and run the state machine (801DA77C[state]). */
NOINLINE static void fire_update(u8 *c, Fire *p)
{
    s32 dt, k;

    fire_draw(c, p);
    if (g_paused)
        return;
    dt = g_frame_step;
    if (!dt)
        return;
    for (k = 0; k < dt; k++) {            /* size eases to its target, the animation runs */
        s32 dw = (p->w_to - p->w) / p->steps, dh = (p->h_to - p->h) / p->steps;
        if (++p->frame >= 14)
            p->frame = 0;
        p->w += dw;
        p->h += dh;
    }
    switch (p->state) {
    case 0:                                /* 801DB1D4: burns at his feet (frames/4) */
        p->bright += 0x80000 / part(p->frames, 4);
        if (p->bright > 0x7FFFF)
            p->bright = 0x80000;
        p->timer -= dt;
        if (p->timer > 0)
            return;
        p->bright = 0x80000;
        p->timer = p->frames / 4 + p->frames / 8;
        p->state++;
        return;
    case 1:                                /* 801DB270: keeps burning (frames/4 + frames/8) */
        p->timer -= dt;
        if (p->timer > 0)
            return;
        p->timer = p->frames / 16;
        p->state++;
        return;
    case 2:                                /* 801DB2B0: dies down (frames/16) */
        p->bright -= 0x80000 / part(p->frames, 16);
        if (p->bright < 0x1000)
            p->bright = 0;
        p->timer -= dt;
        if (p->timer > 0)
            return;
        p->bright = 0x80000;
        p->timer = p->frames / 8;
        p->hang = 1;
        p->w = len(1500);
        p->h = len(100);
        p->w_to = len(300);
        p->h_to = len(700);
        p->steps = 3;
        p->pos.vy += len(1000);
        p->state++;
        return;
    case 3:                                /* 801DB374: shoots up into the sky (frames/8) */
        p->bright += 0x10000;
        if (p->bright > 0xFF000)
            p->bright = 0xFF000;
        p->timer -= dt;
        p->pos.vy += len(dt * 300);
        if (p->timer > 0)
            return;
        p->w = p->w_to = len(300);
        p->h = p->h_to = len(900);
        p->hang = 0;
        p->pos.vx = p->to[0];
        p->pos.vy = p->to[1] + len(400 * (p->frames / 8));
        p->pos.vz = p->to[2];
        p->state++;
        return;
    case 4:                                /* 801DB450: falls onto the victim */
        p->pos.vy -= len(dt * 200);
        if (p->to[1] < p->pos.vy)
            return;
        fire_lands(p);
        p->w = len(1000);
        p->w_to = len(400);
        p->h_to = len(100);
        p->steps = 15;
        p->short_rows = 1;
        p->pos.vy = p->to[1];
        p->state++;
        return;
    case 5:                                /* 801DB5CC: spreads and fades (frames/6) */
        p->bright -= 0x100000 / part(p->frames, 6);
        if (p->bright / 4096 > 0)
            return;
        p->state++;
        return;
    default:                               /* 801DB62C */
        p->active = 0;
        return;
    }
}

/* 801DB6B8..801DB990: the ring points (8 at the floor ring, radius base*4 + 200; 8 at the top
 * ring) and the 8 quads between them; BAG1 801DB994..801DBBF0 draws each. */
NOINLINE static void ring_draw(u8 *c, Ring *r)
{
    u8 *tex = G.tex;
    SVECTOR q[8][4];
    s16 ring[16][2];
    s32 r1 = (r->scale << 2) + len(200), xy[4], z, flag, otz, at;
    int k;

    for (k = 0; k < 16; k++) {
        s32 rr = k < 8 ? r1 : r->top_r;
        int a = 0x200 * ((k & 7) + 1);
        ring[k][0] = (s16)(rcos(a) * rr / 4096) + r->x;
        ring[k][1] = (s16)(rsin(a) * rr / 4096) + r->z;
    }
    for (k = 0; k < 8; k++) {
        int a = k + 8, b = k < 7 ? k + 9 : 8, d = k, e = k < 7 ? k + 1 : 0;
        s16 top = r->floor + (s16)r->y;
        q[k][0].vx = ring[a][0]; q[k][0].vy = top;      q[k][0].vz = ring[a][1];
        q[k][1].vx = ring[b][0]; q[k][1].vy = top;      q[k][1].vz = ring[b][1];
        q[k][2].vx = ring[d][0]; q[k][2].vy = r->floor; q[k][2].vz = ring[d][1];
        q[k][3].vx = ring[e][0]; q[k][3].vy = r->floor; q[k][3].vz = ring[e][1];
    }
    gte_frame(dancer(c, G.impact));
    for (k = 0; k < 8; k++) {
        POLY_FT4 *pk;
        u8 u, v;

        otz = RotTransPers4(&q[k][0], &q[k][1], &q[k][2], &q[k][3], &xy[0], &xy[1], &xy[2], &xy[3],
                            &z, &flag);
        if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
            continue;
        pk = g_prim_next;
        g_prim_next = pk + 1;
        SetPolyFT4(pk);
        pk->code &= 0xFE;                  /* BAG1 SetShadeTex(p, 0) */
        SetSemiTrans(pk, 1);
        pk->r0 = pk->g0 = pk->b0 = (u8)r->bright;
        pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
        pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
        pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
        pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
        u = tex[TEX_U];
        v = tex[TEX_V];
        pk->u0 = pk->u2 = u + 0xC0;
        pk->u1 = pk->u3 = u + 0xD7;
        pk->v0 = pk->v1 = v + 0x78;
        pk->v2 = pk->v3 = v + 0x78 + (u8)r->rows;
        pk->tpage = (AT(tex, TEX_TPAGE, u16) & 0xFF9F) | 0x20;
        pk->clut = AT(tex, TEX_CLUT, u16) + 0x40;   /* CLUT row 1 of the fire TIM */
        at = otz - 0x60 - 500;             /* BAG1 draws the ring 500 slots nearer */
        if (at < 0)
            at = 0;
        add_prim(at, pk);
    }
}

/* 801DB6B0/801DB6B8: the top ring rises (slowing) and widens; from its 6th frame it fades and
 * its texture lengthens. Off once dark. */
NOINLINE static void ring_update(u8 *c, Ring *r)
{
    s32 dt = g_frame_step, dv;

    if (!g_paused && dt) {
        dv = (r->scale >> 3) * dt;
        r->timer += dt;
        r->vy -= dv;
        if (r->vy < 0)
            r->vy = 0;
        r->y += (r->vy + dv / 2) * dt;
        r->top_r += len(100) + r->scale * dt;
        if (r->timer >= 6) {
            r->bright -= dt << 4;
            if (r->bright < 0)
                r->bright = 0;
            r->rows += dt << 2;
            if (r->rows >= 0x40)
                r->rows = 0x3F;
        }
    }
    ring_draw(c, r);
    if (r->bright <= 0)
        r->active = 0;
}

/* 801DBD28/801DBD30: thrown up, falls back to the floor (state 0), squashes (1), fades (2), off
 * (3); then a flame sprite standing on its point, mirrored at random, 3/4 as wide as tall. */
NOINLINE static void spark_update(u8 *c, Spark *s)
{
    s32 dt = g_frame_step, k, sxy, z, flag, otz, hw, hh;
    SVECTOR sv;
    POLY_FT4 *pk;

    if (!g_paused && dt) {
        for (k = 0; k < dt; k++) {
            if (++s->frame >= 14)
                s->frame = 0;
            switch (s->state) {
            case 0:
                s->vel[1] -= len(0x1000);
                s->pos[0] += s->vel[0];
                s->pos[1] += s->vel[1];
                s->pos[2] += s->vel[2];
                if (s->pos[1] < 0) {
                    s->pos[1] = 0;
                    s->vel[1] = 0;
                    s->state++;
                }
                break;
            case 1:
                s->rows -= 4;
                if (s->rows < 0x40) {
                    s->rows = 0x3F;
                    s->state++;
                }
                break;
            case 2:
                s->bright -= 0x10;
                if ((s8)s->bright < 0) {
                    s->bright = 0;
                    s->state++;
                }
                break;
            default:
                s->active = 0;
                break;
            }
        }
    }
    if (!s->active)
        return;
    sv.vx = (s16)(s->pos[0] / 4096);
    sv.vy = (s16)(s->pos[1] / 4096) + s->floor;
    sv.vz = (s16)(s->pos[2] / 4096);
    sv.pad = 0;
    gte_frame(dancer(c, G.impact));
    otz = RotTransPers(&sv, &sxy, &z, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    hw = ((s->size << 10) / 5) / otz;
    hh = (s->rows * s->size << 2) / otz;
    hw = hw * 3 / 4;
    pk = flame(s->frame, s->rows, s->bright);
    if (s->flip)
        hw = -hw;
    pk->x0 = pk->x2 = (s16)sxy - hw;
    pk->x1 = pk->x3 = (s16)sxy + hw;
    pk->y0 = pk->y1 = (s16)(sxy >> 16) - hh;
    pk->y2 = pk->y3 = (s16)(sxy >> 16);
    add_prim(otz - 0x60, pk);
}

/* 801DAC24: this frame's texture records, then every live fire, ring and spark. */
NOINLINE static void effect_frame(u8 *c)
{
    int i;

    G.tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    G.base = AT(c, CHAR_BASE_Y, s32);
    G.frame_of = 0;
    for (i = 0; i < FIRES; i++)
        if (G.fire[i].active)
            fire_update(c, &G.fire[i]);
    for (i = 0; i < RINGS; i++)
        if (G.ring[i].active)
            ring_update(c, &G.ring[i]);
    for (i = 0; i < SPARKS; i++)
        if (G.spark[i].active)
            spark_update(c, &G.spark[i]);
}

/* Hand handler cases 0 and 101..106 (801DC35C..801DC688): copy eye frame `frame` (18x52 VRAM
 * words at record 2's pixel x + frame*18) over eye `eye` of his face (record 0's pixel x/y +
 * eye_at), unless it is already shown. */
void heat1_eye(u8 *c, int eye, int frame, int force)
{
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    RECT r;

    if (!force && G.eye[eye] == frame)
        return;
    r.x = AT(tex, TEX_EYES_X, u16) + frame * 0x12;
    r.y = AT(tex, TEX_EYES_Y, u16);
    r.w = 0x12;
    r.h = 0x34;
    MoveImage(&r, AT(tex, TEX_FACE_X, s16) + eye_at[eye][0], AT(tex, TEX_FACE_Y, s16) + eye_at[eye][1]);
    G.eye[eye] = frame;
}

/* 801DC6C8: a blink runs 18 counts: half shut (6), shut (6), half shut (6), open. */
void heat1_blink(u8 *c, int request)
{
    u8 t;

    if (request == -1) {
        G.blink_on = 0;
        G.blink_t = 0;
        G.blink_phase = 0;
        return;
    }
    if (request == 1 && !G.blink_on) {
        G.blink_on = 1;
        G.blink_t = 0;
    }
    if (G.blink_on != 1)
        return;
    t = G.blink_t;
    G.blink_phase = t < 6 ? 1 : t < 12 ? 2 : t < 18 ? 1 : 0;
    heat1_hand(c, 101 + G.blink_phase);
    heat1_hand(c, 104 + G.blink_phase);
    G.blink_t += (u8)g_frame_step;
    if (!G.blink_phase)
        G.blink_on = 0;
}

/* 801DC7EC: one blink chance per elapsed frame (1 in 256, not while paused), then the fire. */
void fire_frame(u8 *c)
{
    u32 k;

    for (k = 0; k < (u32)g_frame_step; k++)
        heat1_blink(c, !(Rand() & 0xFF) && !g_paused);
    if (port_result(&G.R, c) == PORT_REFLECT)   /* NEW CE: BAG1 never read the result */
        fire_reflect(c);
    effect_frame(c);
}
