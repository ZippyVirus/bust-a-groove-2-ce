/*
 * kelly1_attack.c -- BAG1 Kelly's attack effect, eye blink and face frames, ported to her BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Kelly's own effect code; no BAG2 Kelly effect code runs.
 *
 * What the attack looks like (read from the BAG1 code below): on attack event 0 six sparkles are
 * spawned around her (x and z 256..767 to either side of her left hand, height 0..511, all times 4),
 * the first appearing at once and each further one after a shrinking delay (32 frames, then 16,
 * 11, 8, 7); each orbits her left hand on a circle that tightens from 4096 to 4096/12 while it
 * swoops in. On attack event 2 they all leave the hand and fly straight to the opponent, speeding up
 * so that they arrive when the request ends (`frames`, the request's length), and vanish there. A
 * sparkle is a 48x48 four-point star of the shared common sprite page, drawn additively as a
 * camera-facing billboard (size 0xB3). Her effect plays no sound (sounds come from her clips' events)
 * and never reads the attack's result: the victim's reaction (state 201, effect 2 = pink hearts,
 * BAG1 table 80054E78[4]) is the executable's, in both games.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): BAG2 attacks can be countered and
 * native effects then fly back (native Heat_CheckArrival 801CC860 / Heat_Relaunch 801CC7A4). On the
 * judgement frame after a counter the sparkles go out; after the native wait (three fifths of a
 * bar) six sparkles appear around the parrier and fly to Kelly within the native flight time (a
 * fifth of a bar), the same homing as her own throw; a re-counter sends them back again.
 *
 * Source: BAG1 USA PLAYER1E/P_KERYA1.DFS, DBI_ child, body loaded at 801DA778 (10472 bytes, bss 412
 * from 801DD0A0; P2 copy P_KERYB1 at 801DDF94). Function map (Confirmed, disassembly
 * notes/kelly1_port/overlay/usa_kery_p1.lst):
 *   kelly1_effect_attack <- 801DBD28  attack events 0 and 2 (BAG1 table 80059424[4])
 *   sparkle_spawn        <- 801DC170  (vector setter 801DC4E8 inlined)
 *   sparkle_aim          <- 801DC958  distance to the target
 *   effect_update        <- 801DC040  per-frame driver, state table 801DD050[2]
 *   sparkle_orbit        <- 801DC4F8  state 0 (velocity 801DC64C inlined: orbit_velocity)
 *   sparkle_fly          <- 801DC880  state 1 (homing 801DC9FC, arrival 801DCC08)
 *   effect_draw_paused   <- 801DBF70  draw only, while the game is paused (table 801DD058[1])
 *   kelly1_blink         <- 801DCCE8  eye blink, through hand codes 104..106
 *   kelly1_effect_frame  <- 801DCDEC  per-frame hook (BAG1 table 80055924[4])
 *   kelly1_effect_reset  <- 801DCEC8  init, state part (blink reset, 801DD1F7 = 1)
 *   kelly1_face          <- hand handler 801DB8EC cases 0, 101..106 (MoveImage of face frames)
 *   billboard            <- BAG1 exe 80035A30 (no BAG2 twin; decompiled in notes/bdog_port/bag1_billboard.c)
 * BAG1's state tables are indirect calls; here they are branches. BAG1 801DAAA8..801DB7F4 (six routines)
 * is never entered: no exe table, pointer or call reaches it (OVERLAY.md s2), so it is not ported.
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines); Likely = strong
 * evidence, not yet seen in the running game. Full evidence: notes/kelly1_port/OVERLAY.md.
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/kelly1_overlay.py):
 *   character pointers  80069390 -> g_actor[side][object]        (Confirmed, every port)
 *   frame step / pause  800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   world->screen       800613B8 -> g_screen_mat, composed with her stage frame +0x14C4, as Pinky's
 *                       cards and Burger Dog's hot dog (Confirmed for those at runtime; Likely here)
 *   ordering table      800774E4 -> g_ot; packets 80056D48 -> g_prim_next (Confirmed)
 *   sine table          80051B74 -> g_sin 8004F800 (Confirmed: the 5120 entries are byte-identical)
 *   common sprites      80058FF4 (kyotu00.tim, kyotu10, kyotu20, kyotu12, ...: record 0 page, record 3
 *                       CLUT) -> g_common_sprites 80055FCC (Likely: notes/gaso_port/STAGE.md; BAG2 reads
 *                       the same +0x16/+0xA4 there; BAG1 G_COMM_E children 1/4 = BAG2 row 8 children 1/4
 *                       at the same VRAM places, CLUT row 6 byte-identical, the star retouched in BAG2)
 *   texture records     80057E54[side][4] -> g_tex_slots[side][id] (Confirmed layout: 0x30-byte records,
 *                       +0x28/+0x2A VRAM pixel x/y; record 0 = her first model TIM, record 1 the second)
 *   nodes               inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0; world translation +0x40
 *                       (BAG1 char + node * 0x100 + 0x54 / 0x58 / 0x5C) (Confirmed)
 *   left hand           801DD0A6 (set with node 19's child by hand codes 0..3) -> node 19's child
 *                       pointer +0x98 (Confirmed: BAG1 stores the same node into both)
 *   position x / y / z  +0x36F4 / +0x36F8 / +0x36FC -> +0x810 / +0x814 / +0x818 (Confirmed: x/z every
 *                       port; y = Kitty-N's claw target y, decomp/kitty/readable/kitty_claw.c)
 *   spawn y             (BAG1 literal 0, the floor) -> +0x1528 (as heat1_attack.c; see deviations)
 *   base scale          +0x43B8 -> +0x1514
 *   SquareRoot0         8004A48C -> 800452DC (Confirmed: identical but its table address)
 *   RotTransPers        8004B47C -> 800460AC (Confirmed: byte-identical)
 *   SetRot/TransMatrix  8004AFFC / 8004B08C -> 80045F4C / 80045FDC (Confirmed: byte-identical)
 *   CompMatrix          8004AB6C -> 8004572C (Confirmed: byte-identical)
 *   SetPolyFT4          8004FB0C -> 8004AE6C (Confirmed: byte-identical)
 *   SetSemiTrans        8004FA0C -> 8004AD9C (Confirmed: identical)
 *   rand                800500FC -> Rand 8004B5DC (Confirmed: byte-identical)
 *   MoveImage           8004D044 -> 800482F4 (Confirmed: identical but its internal call and string)
 *
 * BAG1 world lengths are sized for her BAG1 actor scale 800558FC[4] = 131 (Confirmed); every BAG1
 * constant length (spawn offsets and heights, orbit radius, launch speed, sprite size) is converted by
 * base/131 (len()), as Pinky's bag1_len. Positions read from nodes and dancers already carry BAG2's size.
 *
 * Deviations from BAG1, all forced by BAG2 or defensive (OVERLAY.md s5):
 *   - the floor (BAG1's literal 0) is her spawn height +0x1528, 0 wherever BAG1's floor was 0;
 *   - divisions by 0 (frames 0, a zero distance or speed) give 0: GCC's R3000 code traps there,
 *     BAG1's left HI/LO as they were;
 *   - no opponent object (not seen in a match): the sparkles fly back to her own position.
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

#include "kelly1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/kelly1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = BAG1 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = BAG1 8004B08C */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);   /* 800460AC = BAG1 8004B47C */
extern void SetPolyFT4(POLY_FT4 *p);                                /* 8004AE6C = BAG1 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                     /* 8004AD9C = BAG1 8004FA0C */
extern int Rand(void);                                              /* 8004B5DC = BAG1 800500FC */
extern int MoveImage(RECT *r, int x, int y);                        /* 800482F4 = BAG1 8004D044 */
extern s32 SquareRoot0(s32 a);                                      /* 800452DC = BAG1 8004A48C */

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern u8 *g_actor[2][2];                /* [side][object]: object 0 = the character */
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table */
extern POLY_FT4 *g_prim_next;            /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], cos at [a + 0x400], a < 0x1000 */
extern u8 g_common_sprites[];            /* 0x30-byte texture records of the shared sprite pages */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Y       0x814   /* BAG1 +0x36F8 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4
#define CHAR_BASE_SCALE  0x1514  /* BAG1 +0x43B8 */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_POS         0x40    /* x, y, z: the world matrix's translation */
#define NODE_CHILD       0x98
#define HAND_PARENT      19      /* her left forearm; its child is the hand in use (20/24/26) */
/* texture records */
#define TEX0_X           0x28    /* record 0 (first model TIM) VRAM pixel x / y */
#define TEX0_Y           0x2A
#define TEX1_X           0x58    /* record 1 (second model TIM: the face frames) VRAM pixel x / y */
#define TEX1_Y           0x5A
#define REC_U            0x0E
#define REC_V            0x0F
#define REC_TPAGE        0x16
#define REC3_CLUT        0xA4    /* record 3 (kyotu12) +0x14 */

#define BAG1_KELLY_SCALE 131     /* BAG1 800558FC[4] */
#define SPARKLES         6
#define STAR_U           0x58    /* the star on the common page, from record 0's u/v (801DBFCC/801DBFD4) */
#define STAR_V           0x60
#define STAR_SIZE        0x30
#define STAR_CLUT        0x180   /* record 3's CLUT + 6 rows */
#define STAR_SCALE       0xB3    /* billboard size factor at her BAG1 size */
#define STAR_SEMI        2       /* additive (ABR 1) */

/* One sparkle, 0x34 bytes as in BAG1 (801DD0B0 + i * 0x34). */
typedef struct {
    s16 pos[3], pad06;     /* +0x00 */
    s16 vel[3], pad0e;     /* +0x08 */
    s16 from[3], pad16;    /* +0x10: launch point (spawn: a random offset BAG1 never reads) */
    s16 to[3], pad1e;      /* +0x18: the opponent's position */
    s16 angle;             /* +0x20: orbit angle (4096 = a turn) */
    s16 timer;             /* +0x22 */
    s16 spin;              /* +0x24: orbit angle per frame */
    s16 dist;              /* +0x26: launch point -> target */
    s16 speed;             /* +0x28: orbit easing divisor in state 0, flight speed in state 1 */
    s16 pad2a;             /* +0x2A: zeroed at spawn, never read */
    s8 active;             /* +0x2C */
    s8 axis;               /* +0x2D: 0/1, which of x and z takes the cosine */
    s8 shrink;             /* +0x2E: orbit radius = 4096 / shrink, 1..12 */
    s8 sign;               /* +0x2F: 0/1, mirrors the orbit in x/z */
    s8 kind;               /* +0x30: 0..3 */
    u8 pad31[3];
} Sparkle;
_Static_assert(sizeof(Sparkle) == 0x34, "BAG1 sparkle record");

/* BAG1 bss 801DD0A0..801DD1FB. Zero-initialised data in the overlay image (-fno-zero-initialized-in-bss),
 * so every overlay load starts clean, as BAG1's bss does. */
static struct {
    Sparkle s[SPARKLES];   /* 801DD0B0 */
    u8 face[2];            /* 801DD0A0 / 801DD0A1: frame shown at face place A / B */
    u8 blink_on;           /* 801DD0A2 */
    u8 blink_t;            /* 801DD0A3 */
    u8 blink_phase;        /* 801DD0A4 */
    s16 grow;              /* 801DD1E8: delay counter for the next sparkle */
    s16 grow_rate;         /* 801DD1EA */
    s16 shown;             /* 801DD1EC: sparkles taking part, 1..6 */
    s16 clock;             /* 801DD1EE */
    s16 accel;             /* 801DD1F0: flight acceleration (the last sparkle's) */
    s16 arrived;           /* 801DD1F2 */
    s8 state;              /* 801DD1F5: 0 orbit, 1 fly, 2 NEW CE: reflected, waiting at the parrier */
    u8 running;            /* 801DD1F7 */
    s32 frames;            /* 801DD1F8: the flight's length */
    s16 floor;             /* BAG2 only: her spawn height */
    s32 base;              /* BAG2 only: her base scale, for len() */
    s32 wait;              /* NEW CE: frames until a reflected attack leaves the parrier */
    PortPair R;            /* NEW CE: the attack's source/target (port_reflect.h) */
} K = {0};

/* A BAG1 world length at her current BAG2 size. */
NOINLINE static s32 len(s32 v)
{
    if (K.base <= 0)
        return v;
    return v * K.base / BAG1_KELLY_SCALE;
}

NOINLINE static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

/* 1 - 2 * (rand() % 2): 1 or -1 */
NOINLINE static s32 random_sign(void)
{
    return 1 - (Rand() % 2) * 2;
}

NOINLINE static u8 *left_hand(u8 *c)
{
    u8 *parent = AT(c, CHAR_NODES, u8 *) + HAND_PARENT * NODE_SIZE;
    u8 *hand = AT(parent, NODE_CHILD, u8 *);
    return hand ? hand : parent;
}

NOINLINE static s32 distance(const s16 *a, const s16 *b)
{
    s32 x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return SquareRoot0(x * x + y * y + z * z);
}

/* BAG1 80035A30 for one sparkle: the star as an additive camera-facing quad at its position, in her
 * stage frame. Not drawn when otz - 0x60 is outside 0..0xFFF or the GTE flag is negative. */
NOINLINE static void star_draw(u8 *c, Sparkle *s)
{
    u8 *rec = g_common_sprites;
    MATRIX w;
    SVECTOR p;
    POLY_FT4 *pk;
    u32 *ot;
    s32 sxy, z, flag, otz, size, hw, hh, sx, sy;
    u8 u, v;

    p.vx = s->pos[0]; p.vy = s->pos[1]; p.vz = s->pos[2]; p.pad = 0;
    CompMatrix(&g_screen_mat, (MATRIX *)(c + CHAR_STAGE_MAT), &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    otz = RotTransPers(&p, &sxy, &z, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    size = len(STAR_SCALE);
    hw = ((STAR_SIZE * size) << 5) / 5 / otz;
    hh = ((STAR_SIZE * size) << 2) / otz;
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    pk = g_prim_next;
    g_prim_next = pk + 1;
    SetPolyFT4(pk);
    SetSemiTrans(pk, 1);
    pk->r0 = pk->g0 = pk->b0 = 0x80;
    pk->x0 = pk->x2 = (s16)(sx - hw);
    pk->x1 = pk->x3 = (s16)(sx + hw);
    pk->y0 = pk->y1 = (s16)(sy - hh);
    pk->y2 = pk->y3 = (s16)(sy + hh);
    u = rec[REC_U] + STAR_U;
    v = rec[REC_V] + STAR_V;
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = u + STAR_SIZE - 1;
    pk->v0 = pk->v1 = v;
    pk->v2 = pk->v3 = v + STAR_SIZE - 1;
    pk->clut = AT(rec, REC3_CLUT, u16) + STAR_CLUT;
    pk->tpage = AT(rec, REC_TPAGE, u16) | (STAR_SEMI - 1) << 5;
    ot = g_ot + (otz - 0x60);
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* 801DC170: sparkle i around her left hand. Its position is BAG1's (hand + offset) * 4 for x and z
 * and height * 4 (the shifts at 801DC2A4..801DC2C8), so it swoops in from far out. */
NOINLINE static void sparkle_spawn(int i, u8 *c)
{
    Sparkle *s = &K.s[i];
    u8 *h = left_hand(c);
    s32 r, x, y, z;

    r = Rand() % 512 + 0x100;
    x = AT(h, NODE_POS + 0, s32) + len(r) * random_sign();
    r = Rand() % 512 + 0x100;
    z = AT(h, NODE_POS + 8, s32) + len(r) * random_sign();
    y = len(Rand() % 512);
    s->pos[0] = (s16)(x * 4);
    s->pos[1] = (s16)(K.floor + y * 4);
    s->pos[2] = (s16)(z * 4);
    s->vel[0] = s->vel[1] = s->vel[2] = 0;
    r = Rand() % 128;
    s->from[0] = (s16)(r * random_sign() * 4);
    r = Rand() % 64;
    s->from[1] = (s16)(r * random_sign() * 4);
    r = Rand() % 128;
    s->from[2] = (s16)(r * random_sign() * 4);
    s->angle = (s16)(Rand() % 0x1000);
    s->axis = (s8)(Rand() % 2);
    s->kind = (s8)(Rand() % 4);
    s->speed = s->kind + 6;
    s->shrink = 1;
    s->spin = (s16)((4 - s->kind) * 28);
    s->sign = (s8)(Rand() % 2);
    s->timer = 0;
    s->pad2a = 0;
    s->active = 1;
}

/* 801DC958: distance from the launch point to the target; none left: the sparkle is done. */
NOINLINE static void sparkle_aim(int i)
{
    Sparkle *s = &K.s[i];

    s->dist = (s16)distance(s->to, s->from);
    if (s->dist <= 0)
        s->active = 0;
}

static void sparkles_send(u8 *c, int dst, int frames);

/* 801DBD28: attack event 0 spawns the six sparkles, event 2 sends them to the opponent within `frames`. */
void kelly1_effect_attack(u8 *c, int value, int frames)
{
    int i;

    K.base = AT(c, CHAR_BASE_SCALE, s32);
    K.floor = (s16)AT(c, CHAR_SPAWN_Y, s32);
    if (value == 0) {
        for (i = 0; i < SPARKLES; i++)
            sparkle_spawn(i, c);
        K.shown = 1;
        K.grow_rate = 1;
        K.state = 0;
        K.clock = 0;
        K.accel = 0;
        K.arrived = 0;
        K.frames = 0;
        K.running = 1;
    } else if (value == 2) {
        port_pair_arm(&K.R, c);              /* NEW CE */
        sparkles_send(c, K.R.dst, frames);
    }
}

/* 801DBD28, event 2: every sparkle from where it is to side dst's dancer within `frames`
 * (NEW CE: the side was always c[CHAR_SIDE] ^ 1). */
NOINLINE static void sparkles_send(u8 *c, int dst, int frames)
{
    int i;
    u8 *o = g_actor[dst][0];

    if (!o)
        o = c;
    {
        K.frames = frames;
        for (i = 0; i < SPARKLES; i++) {
            Sparkle *s = &K.s[i];
            s->angle = 0;
            s->speed = (s16)len(s->kind * 2 + 0x30);
            s->from[0] = s->pos[0]; s->from[1] = s->pos[1]; s->from[2] = s->pos[2]; s->pad16 = s->pad06;
            s->to[0] = (s16)AT(o, CHAR_POS_X, s32);
            s->to[1] = (s16)AT(o, CHAR_POS_Y, s32);
            s->to[2] = (s16)AT(o, CHAR_POS_Z, s32);
            s->pad1e = 0;
            sparkle_aim(i);
            /* constant acceleration so that speed * t + accel * t^2 / 2 = dist at t = frames */
            K.accel = (s16)quot((s->dist - s->speed * K.frames) * 2, K.frames * K.frames);
        }
        K.state = 1;
    }
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): after the wait the six sparkles
 * appear around the parrier (x/z 256..767 to either side, height 0..511 above its root, as her own
 * spawn spreads them around her hand) and fly to the new target within the native flight time. */
NOINLINE static void sparkles_reflect(u8 *c)
{
    u8 *a = g_actor[K.R.src][0];
    int i;

    if (!a)
        a = c;
    for (i = 0; i < SPARKLES; i++) {
        Sparkle *s = &K.s[i];
        s->pos[0] = (s16)(AT(a, CHAR_POS_X, s32) + len(Rand() % 512 + 0x100) * random_sign());
        s->pos[1] = (s16)(AT(a, CHAR_POS_Y, s32) + len(Rand() % 512));
        s->pos[2] = (s16)(AT(a, CHAR_POS_Z, s32) + len(Rand() % 512 + 0x100) * random_sign());
        s->vel[0] = s->vel[1] = s->vel[2] = 0;
        s->active = 1;
    }
    K.shown = SPARKLES;
    K.running = 1;
    sparkles_send(c, K.R.dst, port_reflect_flight(c));
}

/* 801DC64C: velocity towards a point on the orbit around her left hand (radius 4096 / shrink, which
 * tightens one step a frame until 12), eased by 1/speed. */
NOINLINE static void orbit_velocity(Sparkle *s, u8 *c)
{
    u8 *h = left_hand(c);
    s32 a, b, ca, sa, sb, cb, ax, nx, sg, d;

    if (s->timer <= 0x200 && s->shrink < 12) {
        s->timer = 0;
        s->shrink += (u8)g_frame_step;
    }
    s->timer += (s16)g_frame_step;
    a = (u16)s->angle & 0xFFF;
    d = s->shrink;
    ca = quot(g_sin[a + 0x400], d);
    sa = quot(g_sin[a], d);
    b = (s->angle / 2) & 0xFFF;
    sb = quot(g_sin[b], d);
    cb = quot(g_sin[b + 0x400], d);
    ax = s->axis;
    nx = (s8)(s->axis ^ 1);
    sg = 1 - s->sign * 2;
    s->vel[0] = (s16)quot(AT(h, NODE_POS + 0, s32) + len((ca * ax + sa * nx) * sg) - s->pos[0], s->speed);
    s->vel[1] = (s16)quot(AT(h, NODE_POS + 4, s32) + len(sb * ax + cb * nx) - s->pos[1], s->speed);
    s->vel[2] = (s16)quot(AT(h, NODE_POS + 8, s32) + len((sa * ax + ca * nx) * sg) - s->pos[2], s->speed);
}

/* 801DC4F8: state 0, orbiting her hand (kept above the floor). */
NOINLINE static void sparkle_orbit(int i, u8 *c)
{
    Sparkle *s = &K.s[i];
    s32 step = g_frame_step;

    s->angle += (s16)(s->spin * step);
    orbit_velocity(s, c);
    s->pos[0] += (s16)(s->vel[0] * step);
    s->pos[1] += (s16)(s->vel[1] * step);
    if (s->pos[1] < K.floor)
        s->pos[1] = K.floor;
    s->pos[2] += (s16)(s->vel[2] * step);
    star_draw(c, s);
}

/* 801DC9FC: state 1 homing, straight from the launch point to the target, speed += accel per frame. */
NOINLINE static void sparkle_home(Sparkle *s)
{
    s32 step = g_frame_step, acc = K.accel, dist = s->dist, k, a, v;

    s->speed = (s16)(s->speed + acc * step);
    v = s->speed;
    for (k = 0; k < 3; k++) {
        s32 d = s->to[k] - s->from[k];
        a = quot(d * acc, dist);
        s->pos[k] += (s16)(s->vel[k] * step + (a * step * step) / 2);
        s->vel[k] = (s16)quot(d * v, dist);
    }
}

/* 801DCC08: arrived when it has travelled the whole distance: snap to the target and stop. */
NOINLINE static void sparkle_arrive(Sparkle *s)
{
    if (distance(s->pos, s->from) < s->dist)
        return;
    s->pos[0] = s->to[0]; s->pos[1] = s->to[1]; s->pos[2] = s->to[2]; s->pad06 = s->pad1e;
    s->active = 0;
    K.arrived += (s16)g_frame_step;
}

/* 801DC880: state 1, flying to the opponent; gone below the floor. */
NOINLINE static void sparkle_fly(int i, u8 *c)
{
    Sparkle *s = &K.s[i];

    sparkle_home(s);
    sparkle_arrive(s);
    if (s->pos[1] < K.floor) {
        s->pos[1] = K.floor;
        s->active = 0;
    }
    star_draw(c, s);
}

/* 801DC040: every sparkle taking part moves (and draws); a further one joins whenever the delay counter
 * reaches 32, each delay shorter than the last. The effect stops when none is alive. */
NOINLINE static void effect_update(u8 *c)
{
    int i, any = 0;

    K.clock += (s16)g_frame_step;
    for (i = 0; i < K.shown; i++) {
        if (K.s[i].active > 0) {
            if (K.state)
                sparkle_fly(i, c);
            else
                sparkle_orbit(i, c);
            any = 1;
        }
    }
    K.grow += (s16)(K.grow_rate * g_frame_step);
    if (K.grow >= 0x20 && K.shown < SPARKLES) {
        K.shown++;
        K.grow = 0;
        K.grow_rate++;
    }
    K.running = (u8)any;
}

/* 801DBF70: paused: draw every live sparkle where it is (BAG1 tests all six, not only those shown). */
NOINLINE static void effect_draw_paused(u8 *c)
{
    int i;

    for (i = 0; i < SPARKLES; i++)
        if (K.s[i].active == 1)
            star_draw(c, &K.s[i]);
}

/* Hand codes 101..106 and 0 (BAG1 801DB9A4..801DBD08): copy face frame `frame` (20 x 56 VRAM units,
 * frames stacked 56 lines apart at record 1's pixel origin, her second model TIM) onto her first model
 * TIM at place A (+0x28, +0x58) or B (+0, +0x1A) of record 0's pixel origin. */
void kelly1_face(u8 *c, int place, int frame, int force)
{
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    RECT r;

    if (!force && K.face[place] == frame)
        return;
    r.x = AT(tex, TEX1_X, s16);
    r.y = AT(tex, TEX1_Y, s16) + frame * 0x38;
    r.w = 0x14;
    r.h = 0x38;
    if (place)
        MoveImage(&r, AT(tex, TEX0_X, s16), AT(tex, TEX0_Y, s16) + 0x1A);
    else
        MoveImage(&r, AT(tex, TEX0_X, s16) + 0x28, AT(tex, TEX0_Y, s16) + 0x58);
    K.face[place] = (u8)frame;
}

/* 801DCCE8: a blink runs 18 counts: half shut (6), shut (6), half shut (6), open; request -1 resets,
 * 1 starts one when none is running. */
NOINLINE static void kelly1_blink(u8 *c, int request)
{
    u8 t;

    if (request == -1) {
        K.blink_on = 0;
        K.blink_t = 0;
        K.blink_phase = 0;
        return;
    }
    if (request == 1 && !K.blink_on) {
        K.blink_on = 1;
        K.blink_t = 0;
    }
    if (K.blink_on != 1)
        return;
    t = K.blink_t;
    K.blink_phase = t < 6 ? 1 : t < 12 ? 2 : t < 18 ? 1 : 0;
    kelly1_hand(c, 104 + K.blink_phase);
    K.blink_t += (u8)g_frame_step;
    if (!K.blink_phase)
        K.blink_on = 0;
}

/* 801DCDEC: one blink chance per elapsed frame (1 in 256, not while paused), then the sparkles. */
void kelly1_effect_frame(u8 *c)
{
    u32 k;

    for (k = 0; k < (u32)g_frame_step; k++)
        kelly1_blink(c, !(Rand() & 0xFF) && !g_paused);
    if (port_result(&K.R, c) == PORT_REFLECT) {     /* NEW CE: BAG1 never read the result */
        for (k = 0; k < SPARKLES; k++)
            K.s[k].active = 0;
        K.wait = port_reflect_wait(c);
        K.state = 2;
    }
    if (K.state == 2) {                             /* NEW CE: reflected, not out yet */
        if (!g_paused) {
            K.wait -= g_frame_step;
            if (K.wait <= 0)
                sparkles_reflect(c);
        }
        return;
    }
    if (K.running != 1)
        return;
    K.base = AT(c, CHAR_BASE_SCALE, s32);
    if (g_paused)
        effect_draw_paused(c);
    else
        effect_update(c);
}

/* 801DCEC8 (state part): the blink, and the driver on (it switches itself off on its first frame). */
void kelly1_effect_reset(u8 *c)
{
    kelly1_blink(c, -1);
    K.base = AT(c, CHAR_BASE_SCALE, s32);
    K.floor = (s16)AT(c, CHAR_SPAWN_Y, s32);
    K.running = 1;
    K.state = 0;
    K.R.armed = 0;
}
