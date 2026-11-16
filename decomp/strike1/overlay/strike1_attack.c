/*
 * strike1_attack.c -- BAG1 Strike's attack effect, gun spins and palette swaps, ported to his
 * BAG2 overlay (native id 24, BAG2 Strike template).
 *
 * NEW CE CODE: a C port of BAG1 Strike's own effect code (Japanese disc); no BAG2 Strike code runs.
 *
 * What the attack looks like (read from the BAG1 code below): on every attack event Strike fires
 * both guns at once (the guns are the prop nodes 26 / 27 his clips put in his hands with hand
 * codes 1100 / 1102). Each shot is a muzzle tracer: an additive textured quad from 4000 to 32000
 * model units down the gun barrel, as wide as 0x1200/depth at each end, shown for three frames
 * with CLUT rows 0, 1, 2 of his second model TIM (u 0..0xC0, v 0..0x18). Twenty frames after the
 * shot, sound 0x1208 plays and three sparks burst at the opponent's feet / chest: 16x16 additive
 * billboards (u 0x40 + 0x10 * age, CLUT rows 3, 4, 5, 5 of the same TIM) that fly for four frames.
 * His attack clip (BAG1 63) carries five attack events (frames 26, 31, 36, 41, 46): ten shots.
 * BAG1's effect is timed only by its own counters: it never reads the attack's result, and the
 * victim's reaction (state 202, effect 1 = BAG1 table 800512EC[1] JP / 80054E78[1] USA) is the
 * executable's in both games.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): BAG2 attacks can be countered and
 * native effects then fly back (native Heat_CheckArrival 801CC860). On the judgement frame after a
 * counter a return shot is fired from the parrier at Strike: the same tracer, drawn from the
 * parrier's chest to Strike's, with the impact sparks on Strike at the native arrival time; a
 * re-counter fires it back again. BAG1's shots only ever hit side ^ 1.
 *
 * Source: BAG1 **JP** (SLPS_012.32) PLAYER1/P_STRIA1.DFS child 3, DBI_ body 0x1532 bytes loaded at
 * 801D5888 (P1; P_STRIB1 = the same code relinked at 801D9340), bss 0x752 from 801D6DBC. The USA
 * overlay (PLAYER1E/P_STRIA1.DFS, body 0x1522 at 801DA778) is another compile of the same source:
 * same routines, constants, calls and data (notes/strike1_port/OVERLAY.md 3). Function map
 * (Confirmed, disassembly; JP P1 addresses, USA in brackets):
 *   spark_spawn    <- 801D588C [801DA77C]  round robin over 40 sparks
 *   shot_spawn     <- 801D5930 [801DA81C]  round robin over 20 shots, from gun node 26 or 27
 *   shot_reset     <- 801D5B3C [801DAA18]  (init)
 *   shots_both     <- 801D5B8C [801DAA70]  the attack (wrapper 801D6A2C [801DB920])
 *   shot_one       <- 801D5C10 [801DAAF0]  hand codes 1120 / 1121
 *   effect_frame   <- 801D5C48 [801DAB28]  every shot (draw, timer, impact) and spark
 *   rnd / rnd_mod  <- 801D637C / 801D63C8 [801DB26C / 801DB2B4]
 *   spin_apply     <- 801D64F8 / 801D6540 [801DB3F8 / 801DB43C]  gun point 17 / 21
 *   strike1_palette<- 801D6588 / 801D662C [801DB480 / 801DB528]
 *   strike1_tick   <- 801D6A4C [801DB940]  per-frame hook (JP table 80051700[1], USA 80055924[1])
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines); Likely =
 * strong evidence, not yet seen in the running game. Evidence: notes/strike1_port/OVERLAY.md.
 *
 * BAG1 JP -> BAG2 (each resident address is a linker symbol, tools/strike1_overlay.py; the USA
 * twins are in the tool's FUNCTIONS table):
 *   character pointers  8006F6C8 (USA 80069390) -> g_actor[side][object]       (Confirmed)
 *   frame step / pause  80075F00 / 80086121 (USA 800774E8 / 800674A4) -> g_frame_step / g_paused
 *   world->screen       8006F650 (USA 800613B8) -> g_screen_mat, composed with a dancer's stage
 *                       frame +0x14C4: Strike's for the tracers (built from his gun nodes), the
 *                       victim's for the sparks (built at its position), as BAG2 effects at a
 *                       dancer do (Heat (BAG1), Gas-O) (Likely)
 *   ordering table      80075EFC (USA 800774E4) -> g_ot; packets 80052A74 (USA 80056D48) ->
 *                       g_prim_next (Confirmed)
 *   texture records     80053B6C[side][1] (USA 80057E54[side][1]; BAG1 hard-codes Strike's id)
 *                       -> g_tex_slots[side][id] (Confirmed layout: 0x30-byte TimSprite records;
 *                       record 0 = first model TIM: CLUT rect x/y +0x20/+0x22; record 1 = second
 *                       model TIM: +0x3E u, +0x3F v, +0x44 clut, +0x46 tpage. BAG2 Strike's own
 *                       palette code reads record 0 +0x20/+0x22 the same way, 801CE250)
 *   position x / z      +0x36F4 / +0x36FC -> +0x810 / +0x818 (Confirmed)
 *   base scale y        +0x43BC -> +0x1518 (Confirmed)
 *   spawn y             (BAG1 literal 0, the floor) -> +0x1528
 *   nodes               inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0; world matrix +0x2C
 *                       (translation +0x40), local rotation matrix pointer +0x28 (Confirmed:
 *                       BAG2 Strike's own spin 801CE190 passes node+0x28 the same way)
 *   ApplyMatrixSV       80046E8C (USA 8004AE2C) -> 80045D7C (Confirmed: byte-identical)
 *   VectorNormal        8004662C (USA 8004A5BC) -> 8004540C (Confirmed: same routine, internal
 *                       call and scheduling differ)
 *   SetRot/TransMatrix  8004704C / 800470DC -> 80045F4C / 80045FDC (Confirmed: byte-identical)
 *   RotTransPers        800474CC -> 800460AC (Confirmed: byte-identical)
 *   node rotation       8001B84C (USA 8001DED8) -> NodeRotMatrix 8001EEF8 (Confirmed: BAG2
 *                       Strike's own gun spin calls it the same way)
 *   RotMatrixX          80047FDC (USA 8004BF7C) -> 80046AEC (Confirmed: 99/102 words identical,
 *                       rotates rows 1 and 2; BAG2 Strike's own gun spin calls it)
 *   rand                8004C758 -> Rand 8004B5DC (Confirmed: BIOS A(0x2F) stub)
 *   MoveImage           80049ADC (USA 8004D044) -> 800482F4 (Confirmed, Heat (BAG1))
 *   Sfx_Play            8003224C (USA 800350E4) -> 8002D230 (Confirmed, Frida/Hamm runtime)
 *   billboard           80032BDC (USA 80035A30: SetRot/TransMatrix(world) + a sprite centred on
 *                       the projected point) -> gte_frame + Sprite_Billboard 8002DDE4 (Likely, as
 *                       Gas-O: same 13 arguments, BAG2 sizes by its projection distance)
 *   sound               0x1208 -> 0x2608 (his bank renumbered 0x12xx -> 0x26xx)
 *
 * BAG1 world lengths are sized for his BAG1 actor scale 127 (JP 800516D8[1] = USA 800558FC[1],
 * Confirmed); every BAG1 constant world length (tracer width, impact height, spark offsets,
 * speeds and size) is converted by base/127 (len()), as Pinky's bag1_len, Gas-O's own_len and
 * Heat (BAG1)'s len. The muzzle offsets are model units multiplied by his gun node's world matrix:
 * they already carry his size.
 *
 * Deviations from BAG1, all forced by BAG2 or defensive (documented in OVERLAY.md):
 *   - the floor (BAG1's literal 0) is the victim's spawn height +0x1528 (0 wherever BAG1's was);
 *   - tracer and spark u/v add record 1's u/v (BAG1 uses raw page coordinates): identical while
 *     the TIM starts at its page origin, as a 256-wide 4bpp TIM must (Heat (BAG1) does the same);
 *   - shot_spawn no longer returns the muzzle position / direction through two pointers: both
 *     BAG1 callers pass stack temporaries they never read;
 *   - no texture records (never seen in a match) or no opponent object: nothing is drawn / the
 *     shots target Strike himself;
 *   - BAG1's quirks kept: the far end's lower corner uses the muzzle end's half-width (y3 = sy1 +
 *     t0 in both regions); the first two sparks start at the raw height 100 (no x4096, so at the
 *     floor) as BAG1 does.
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
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#include "strike1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/strike1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = JP 8004704C */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = JP 800470DC */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);   /* 800460AC = JP 800474CC */
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1); /* 80045D7C = JP 80046E8C */
extern void VectorNormal(VECTOR *v0, VECTOR *v1);                   /* 8004540C = JP 8004662C */
extern void NodeRotMatrix(u8 *node, MATRIX *m);                     /* 8001EEF8 = JP 8001B84C */
extern MATRIX *RotMatrixX(s32 r, MATRIX *m);                        /* 80046AEC = JP 80047FDC */
extern int Rand(void);                                              /* 8004B5DC = JP 8004C758 */
extern int MoveImage(RECT *r, int x, int y);                        /* 800482F4 = JP 80049ADC */
extern int Sfx_Play(int id, int a, int b, int c);                   /* 8002D230 = JP 8003224C */
extern void Sprite_Billboard(int r, int g, int b, SVECTOR *pos, int u, int v, int clut,
                             int w, int h, int tpage, int size, int semi,
                             u32 *ot);                              /* 8002DDE4 ~ JP 80032BDC */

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
#define CHAR_NODES       0x28    /* u8 *: node array (BAG1: inline at +0x14) */
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4
#define CHAR_BASE_Y      0x1518  /* BAG1 +0x43BC */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
#define NODE_SIZE        0xB0    /* BAG1 0x100 */
#define NODE_LOCAL_MAT   0x28    /* MATRIX *: local rotation (BAG1 +0x28, the same) */
#define NODE_WORLD       0x2C    /* MATRIX: world matrix, translation at +0x40 (BAG1 the same) */
#define GUN_RIGHT        27      /* BAG1 +0x1B14: gun 0 */
#define GUN_LEFT         26      /* BAG1 +0x1A14: gun 1 */
#define GUN_POINT_LEFT   17      /* BAG1 +0x1114, spun by hand codes 1114/1115; node 21 = +4 */
/* texture records (0x30-byte TimSprite records, his model TIMs in package order) */
#define TEX_CLUT_X       0x20    /* record 0 (body, P_STRIA1 child 4): CLUT VRAM x / y */
#define TEX_CLUT_Y       0x22
#define TEX_U            0x3E    /* record 1 (effects, child 5) +0x0E */
#define TEX_V            0x3F
#define TEX_CLUT         0x44
#define TEX_TPAGE        0x46

#define SFX_IMPACT       0x2608  /* BAG1 0x1208 */
#define BAG1_STRIKE_SCALE 127    /* BAG1 JP 800516D8[1] = USA 800558FC[1] */
#define SHOTS            20
#define SPARKS           40
#define SHOT_FRAMES      20      /* every shot: the impact 20 frames after it is fired */

/* Shot (JP 801D6DDC + i*0x1C: +0 state, +1 0, +2 tracer frame, +4 timer, +8 impact, +0xA..+0xE
 * muzzle, +0x10..+0x14 far end, +0x16..+0x1A target x / impact height / z). `floor` is BAG2-only. */
typedef struct {
    s8 state;            /* 0 free, 1 tracer shown, 2 waiting for the impact, 3 NEW CE: return shot
                          * waiting to be fired */
    s8 side;             /* NEW CE (was padding): the side it hits */
    s16 age;             /* tracer frame 0..2 = CLUT row */
    s32 timer;
    s16 impact;          /* 1: sparks at the target when the timer runs out */
    s16 from[3], to[3], target[3];
    s16 floor;
} Shot;
/* Spark (JP 801D700C + i*0x20: +0 active, +2 frame, +4..+0xC position x4096, +0x10..+0x18
 * velocity x4096, +0x1C size). `floor` is BAG2-only. */
typedef struct {
    s16 active, age;
    s32 pos[3], vel[3];
    s32 size;
    s16 floor;
} Spark;

/* BAG1 bss 801D6DBC..801D750E (JP). Placed in the overlay's bss (NOLOAD, zeroed by the DBI loader
 * 8001F7E0 on every load); as in BAG1, init clears the run flags and every field is written
 * before it is read. */
static struct {
    Shot shot[SHOTS];
    Spark spark[SPARKS];
    u8 *tex;             /* this frame's texture records */
    u8 *frame_of;        /* BAG2 only: whose stage frame the GTE holds now */
    s32 base;            /* BAG2 only: his base scale, for len() */
    u16 angle[2];        /* 801D6DCC / 801D6DD0: gun spin angles */
    u8 spin_on[2];       /* 801D6DC4 / 801D6DC8 */
    u8 shown[2];         /* 801D6DBC / 801D6DC0: palette row shown on CLUT rows 8 / 9 */
    u8 shot_next;        /* 801D6DD4 */
    u8 spark_next;       /* 801D6DD8 */
    u8 impact;           /* NEW CE: side the last impact was at (sparks are drawn there) */
    PortPair R;          /* NEW CE: the attack's source/target (port_reflect.h) */
} G __attribute__((section(".bss.strike1")));

/* JP 801D6DA0..801D6DBA (the last bytes of the overlay body; the USA body ends with the same 26
 * bytes): spark CLUT row per frame, the two points down the barrel (gun node space), and the
 * palette rows copied over CLUT rows 8 and 9. */
static const struct {
    s8 spark_clut[4];
    SVECTOR barrel[2];
    u8 rows8[4];         /* 2 used, BAG1 pads to 4 */
    u8 rows9[2];
} D = {
    {3, 4, 5, 5},
    {{0, -4000, 0, 0}, {0, -32000, 0, 0}},
    {0x0B, 0x0A, 0, 0},
    {0x0C, 0x0A},
};

/* A BAG1 world length at his current BAG2 size. */
NOINLINE static s32 len(s32 v)
{
    if (G.base <= 0)
        return v;
    return v * G.base / BAG1_STRIKE_SCALE;
}

/* NEW CE: the dancer on a side (BAG1 victim(): always side ^ 1). */
NOINLINE static u8 *dancer(u8 *c, int side)
{
    u8 *o = g_actor[side][0];
    return o ? o : c;
}

NOINLINE static u8 *own_tex(u8 *c)
{
    return g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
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

/* JP 801D637C: rand() % 2n - n (0 when rand() is 0 or n is 0) */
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

/* JP 801D63C8: rand() % n (0 when rand() is 0 or n is 0) */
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

/* JP 801D5B3C */
void shot_reset(void)
{
    int i;

    G.shot_next = 0;
    G.spark_next = 0;
    for (i = 0; i < SHOTS; i++)
        G.shot[i].state = 0;
    for (i = 0; i < SPARKS; i++)
        G.spark[i].active = 0;
    G.R.armed = 0;
}

/* JP 801D588C: the next spark slot (round robin, live ones are reused). */
NOINLINE static void spark_spawn(const s32 *pos, const s32 *vel, s32 size, s16 floor)
{
    Spark *p = &G.spark[G.spark_next];
    int k;

    G.spark_next = (u8)((G.spark_next + 1) % SPARKS);
    p->active = 1;
    p->age = 0;
    for (k = 0; k < 3; k++) {
        p->pos[k] = pos[k];
        p->vel[k] = vel[k];
    }
    p->size = size;
    p->floor = floor;
}

/* JP 801D5930: the next shot slot (round robin) from gun `gun` (1: node 26, 0: node 27): muzzle
 * and far end down the barrel in world space (node world matrix x barrel point + translation),
 * the target = the opponent's position at the BAG1 impact height 1000. */
NOINLINE static void shot_spawn(u8 *c, int gun, int impact)
{
    u8 *node = AT(c, CHAR_NODES, u8 *) + (GUN_RIGHT - gun) * NODE_SIZE;
    MATRIX *m = (MATRIX *)(node + NODE_WORLD);
    u8 *o = dancer(c, c[CHAR_SIDE] ^ 1);
    Shot *s = &G.shot[G.shot_next];
    SVECTOR v;

    G.shot_next = (u8)((G.shot_next + 1) % SHOTS);
    G.base = AT(c, CHAR_BASE_Y, s32);
    s->age = 0;
    s->timer = SHOT_FRAMES;
    s->impact = (s16)impact;
    s->state = 1;
    s->side = (s8)(c[CHAR_SIDE] ^ 1);
    ApplyMatrixSV(m, (SVECTOR *)&D.barrel[0], &v);
    s->from[0] = v.vx + (s16)m->t[0];
    s->from[1] = v.vy + (s16)m->t[1];
    s->from[2] = v.vz + (s16)m->t[2];
    ApplyMatrixSV(m, (SVECTOR *)&D.barrel[1], &v);
    s->to[0] = v.vx + (s16)m->t[0];
    s->to[1] = v.vy + (s16)m->t[1];
    s->to[2] = v.vz + (s16)m->t[2];
    s->target[0] = (s16)AT(o, CHAR_POS_X, s32);
    s->target[1] = (s16)len(1000);
    s->target[2] = (s16)AT(o, CHAR_POS_Z, s32);
    s->floor = (s16)AT(o, CHAR_SPAWN_Y, s32);
}

/* JP 801D5B8C: the attack: gun 0 then gun 1, both with an impact. */
void shots_both(u8 *c)
{
    int gun;

    port_pair_arm(&G.R, c);             /* NEW CE */
    for (gun = 0; gun < 2; gun++)
        shot_spawn(c, gun, 1);
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): a return shot from the parrier at the
 * new target, BAG1 impact height 1000 at both ends; fired so that its impact (SHOT_FRAMES after the
 * tracer, as every shot) falls at the native arrival time. */
NOINLINE static void shot_return(u8 *c)
{
    u8 *a = dancer(c, G.R.src), *b = dancer(c, G.R.dst);
    Shot *s = &G.shot[G.shot_next];
    s32 wait = port_reflect_arrive(c) - SHOT_FRAMES;

    G.shot_next = (u8)((G.shot_next + 1) % SHOTS);
    G.base = AT(c, CHAR_BASE_Y, s32);
    s->age = 0;
    s->timer = wait > 0 ? wait : 0;
    s->impact = 1;
    s->state = 3;
    s->side = (s8)G.R.dst;
    s->from[0] = (s16)AT(a, CHAR_POS_X, s32);
    s->from[1] = (s16)(AT(a, CHAR_SPAWN_Y, s32) + len(1000));
    s->from[2] = (s16)AT(a, CHAR_POS_Z, s32);
    s->to[0] = s->target[0] = (s16)AT(b, CHAR_POS_X, s32);
    s->to[1] = (s16)(AT(b, CHAR_SPAWN_Y, s32) + len(1000));
    s->target[1] = (s16)len(1000);
    s->to[2] = s->target[2] = (s16)AT(b, CHAR_POS_Z, s32);
    s->floor = (s16)AT(b, CHAR_SPAWN_Y, s32);
}

/* JP 801D5C10: hand codes 1120 (gun 1) / 1121 (gun 0): a shot without impact. */
void shot_one(u8 *c, int gun)
{
    shot_spawn(c, gun & 1, 0);
}

/* JP 801D6020..801D615C: the impact: sound 0x1208 and three sparks around the target, two at the
 * floor thrown up, one at the impact height thrown sideways. */
NOINLINE static void shot_impact(Shot *s)
{
    s32 pos[3], vel[3];
    int k;

    Sfx_Play(SFX_IMPACT, -1, -1, -1);
    G.impact = (u8)s->side;                 /* NEW CE */
    for (k = 0; k < 3; k++) {
        if (k < 2) {
            pos[0] = (s->target[0] + len(rnd(0x200))) << 12;
            pos[1] = 100;                       /* BAG1: no x4096 (so at the floor) */
            pos[2] = (s->target[2] + len(rnd(0x200))) << 12;
            vel[0] = len(rnd(0x1000) << 5);
            vel[1] = len(rnd_mod(0x1000) << 7);
            vel[2] = len(rnd(0x1000) << 5);
        } else {
            pos[0] = (s->target[0] + len(rnd(0x100))) << 12;
            pos[1] = (s->target[1] + len(rnd(0x100))) << 12;
            pos[2] = (s->target[2] + len(rnd(0x100))) << 12;
            vel[0] = len(rnd(0x1000) << 7);
            vel[1] = len(rnd(0x1000) << 5);
            vel[2] = len(rnd(0x1000) << 7);
        }
        spark_spawn(pos, vel, len(0x140), s->floor);
    }
}

/* JP 801D5CB8..801D5F98: the tracer, a quad from the muzzle to the far end, its half-width
 * 0x1200/depth at each end (x doubled), across the projected direction; CLUT row = frame. */
NOINLINE static void shot_draw(u8 *c, Shot *s)
{
    u8 *tex = G.tex;
    SVECTOR a, b;
    VECTOR d, n;
    s32 sxy0, sxy1, p, flag, z0, z1, otz, w0, w1, t0, t1, x0, x1;
    s16 sx0, sy0, sx1, sy1;
    u8 u, v;
    POLY_FT4 *pk;

    a.vx = s->from[0]; a.vy = s->from[1]; a.vz = s->from[2]; a.pad = 0;
    b.vx = s->to[0]; b.vy = s->to[1]; b.vz = s->to[2]; b.pad = 0;
    gte_frame(c);
    z0 = RotTransPers(&a, &sxy0, &p, &flag);
    z1 = RotTransPers(&b, &sxy1, &p, &flag);
    /* BAG1 makes 0/0 into 1/1 (then out of range) and skips a single 0 */
    if (!z0 || !z1)
        return;
    otz = (z0 + z1) / 2;
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    w0 = len(0x1200) / z0;
    w1 = len(0x1200) / z1;
    sx0 = (s16)sxy0;
    sy0 = (s16)(sxy0 >> 16);
    sx1 = (s16)sxy1;
    sy1 = (s16)(sxy1 >> 16);
    d.vx = sx1 - sx0;
    d.vy = sy1 - sy0;
    d.vz = 0;
    VectorNormal(&d, &n);
    t0 = n.vx * w0 / 4096;
    t1 = n.vx * w1 / 4096;
    x0 = n.vy * w0 / 2048;
    x1 = n.vy * w1 / 2048;
    pk = g_prim_next;
    g_prim_next = pk + 1;
    ((u8 *)pk)[3] = 9;
    pk->code = 0x2E;
    pk->tpage = (AT(tex, TEX_TPAGE, u16) & 0xFF9F) | 0x20;
    pk->clut = AT(tex, TEX_CLUT, u16) + (s->age << 6);
    pk->r0 = pk->g0 = pk->b0 = 0x80;
    u = tex[TEX_U];
    v = tex[TEX_V];
    pk->u0 = pk->u1 = u;
    pk->u2 = pk->u3 = u + 0xC0;
    pk->v0 = pk->v2 = v;
    pk->v1 = pk->v3 = v + 0x18;
    pk->x0 = sx0 + x0;
    pk->y0 = sy0 - t0;
    pk->x1 = sx0 - x0;
    pk->y1 = sy0 + t0;
    pk->x2 = sx1 + x1;
    pk->y2 = sy1 - t1;
    pk->x3 = sx1 - x1;
    pk->y3 = sy1 + t0;                      /* BAG1 (JP and USA): t0, not t1 */
    add_prim(otz - 0x60, pk);
}

/* JP 801D5C9C..801D6160: draw (state 1), then (unpaused) the tracer frame and the timer. */
NOINLINE static void shot_update(u8 *c, Shot *s)
{
    s32 dt;

    if (s->state == 1)
        shot_draw(c, s);
    dt = g_frame_step;
    if (g_paused || dt <= 0)
        return;
    if (s->state == 3) {                    /* NEW CE: a return shot waits, then fires */
        s->timer -= dt;
        if (s->timer <= 0) {
            s->state = 1;
            s->timer = SHOT_FRAMES;
        }
        return;
    }
    if (s->state == 1 && ++s->age >= 3)
        s->state = 2;
    s->timer -= dt;
    if (s->timer > 0)
        return;
    if (s->impact)
        shot_impact(s);
    s->state = 0;
}

/* JP 801D6194..801D6330: a 16x16 additive billboard at the spark, u 0x40 + 0x10 * frame, CLUT row
 * D.spark_clut[frame]; then (unpaused) four frames of flight. */
NOINLINE static void spark_update(u8 *c, Spark *p)
{
    u8 *tex = G.tex;
    SVECTOR sv;
    s32 dt, k;

    sv.vx = (s16)(p->pos[0] / 4096);
    sv.vy = (s16)(p->pos[1] / 4096) + p->floor;
    sv.vz = (s16)(p->pos[2] / 4096);
    sv.pad = 0;
    gte_frame(dancer(c, G.impact));         /* Sprite_Billboard only projects (RotTransPers) */
    Sprite_Billboard(0x80, 0x80, 0x80, &sv, (tex[TEX_U] + (p->age << 4) + 0x40) & 0xFF, tex[TEX_V],
                     (AT(tex, TEX_CLUT, u16) + (D.spark_clut[p->age & 3] << 6)) & 0xFFFF, 0x10, 0x10,
                     AT(tex, TEX_TPAGE, u16), p->size, 2, g_ot);
    dt = g_frame_step;
    if (g_paused || dt <= 0)
        return;
    if (++p->age >= 4) {
        p->active = 0;
        return;
    }
    for (k = 0; k < dt; k++) {
        p->pos[0] += p->vel[0];
        p->pos[2] += p->vel[2];
        p->pos[1] += p->vel[1];
    }
}

/* JP 801D5C48: this frame's texture records, then every live shot and spark. */
NOINLINE static void effect_frame(u8 *c)
{
    int i;

    G.tex = own_tex(c);
    if (!G.tex)
        return;
    G.base = AT(c, CHAR_BASE_Y, s32);
    G.frame_of = 0;
    for (i = 0; i < SHOTS; i++)
        if (G.shot[i].state)
            shot_update(c, &G.shot[i]);
    for (i = 0; i < SPARKS; i++)
        if (G.spark[i].active)
            spark_update(c, &G.spark[i]);
}

/* JP 801D64F8 / 801D6540: gun point 17 (which 0, angle negated) / 21 (which 1) rebuilt from its
 * node transform and turned about X. Nodes 26 / 27 / 28 share these matrices (init copies the
 * +0x28 pointer with the transform), so the gun or prop in that hand turns with it. */
NOINLINE static void spin_apply(u8 *c, int which, s32 angle)
{
    u8 *node = AT(c, CHAR_NODES, u8 *) + (GUN_POINT_LEFT + 4 * which) * NODE_SIZE;
    MATRIX *m = AT(node, NODE_LOCAL_MAT, MATRIX *);

    NodeRotMatrix(node, m);
    RotMatrixX(which ? angle : -angle, m);
}

void strike1_spin(u8 *c, int which, int on)
{
    which &= 1;
    if (on) {                               /* 1114 / 1116 */
        G.spin_on[which] = 1;
        G.angle[which] = 0;
        return;
    }
    G.spin_on[which] = 0;                   /* 1115 / 1117 and code 0 */
    spin_apply(c, which, 0);
}

/* JP 801D6A4C: the gun spins (196 angle units per frame), then the effect. */
void strike1_tick(u8 *c)
{
    int which;

    for (which = 0; which < 2; which++) {
        if (!G.spin_on[which])
            continue;
        spin_apply(c, which, G.angle[which]);
        G.angle[which] += (u16)(g_frame_step * 196);
    }
    if (port_result(&G.R, c) == PORT_REFLECT)  /* NEW CE: BAG1 never read the result */
        shot_return(c);
    effect_frame(c);
}

/* JP 801D6588 / 801D662C: copy palette row D.rows8/9[n] of his first model TIM's CLUT over row
 * 8 / 9 (MoveImage, 16x1), unless that row is already shown. */
void strike1_palette(u8 *c, int which, int n)
{
    u8 *tex = own_tex(c);
    RECT r;
    s16 x, y;

    which &= 1;
    n &= 1;
    if (!tex || G.shown[which] == n)
        return;
    x = AT(tex, TEX_CLUT_X, s16);
    y = AT(tex, TEX_CLUT_Y, s16);
    r.x = x;
    r.y = y + (which ? D.rows9[n] : D.rows8[n]);
    r.w = 0x10;
    r.h = 1;
    MoveImage(&r, x, y + 8 + which);
    G.shown[which] = (u8)n;
}

/* JP 801D6B44..801D6B54: init makes the next palette request redraw. */
void strike1_palette_reset(void)
{
    G.shown[0] = 0xFF;
    G.shown[1] = 0xFF;
}
