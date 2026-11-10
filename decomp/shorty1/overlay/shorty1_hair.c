/*
 * shorty1_hair.c -- BAG1 Shorty's pigtail spring, ported to her BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 801DC6F4 and its helpers (BAG1 USA P_SYOWA1 overlay, listing
 * notes/shorty1_port/research/usa_syow_p1.lst). BAG1's executable calls 801DC6F4 directly, every frame after
 * posing a BAG1 id-5 dancer on side 0 (80031160..80031198; the P2 copy 801DFF10 for side 1); it is in no table.
 * BAG2 does the same for its own Shorty (id 5): 8002C1AC.. poses (80012AE0), then calls her overlay at
 * 801CFE7C (P1) / 801D74D0 (P2), i.e. +0x396C, before the composite 80012E7C. tools/shorty1_overlay.py links
 * shorty1_hair_spring at that offset of BAG2 Shorty's overlay, so it runs wherever the executable takes the
 * id-5 branch for her slot. A roster slot (id 25/26) takes the generic branch today (8002C2C4), so the spring
 * does not run until the executable routes slots bound to template 5 through 8002C1AC (OVERLAY.md s6).
 *
 * What it does (Confirmed: code): her pigtails are nodes 13 and 14, the two children of her head (node 12).
 * Each has a tip, 392 units down its own y axis; the tip lags behind where the pigtail would put it (a spring:
 * velocity += difference / 32, at most 32 a frame, kept above the floor), and the pigtail's y axis is turned
 * to point at the lagging tip. When her head turns fast (the head's heading changes by more than 149/4096 of a
 * turn in a frame) a fling counter grows to 6 (else it shrinks to 0) and the pigtails also swing out along the
 * head's z axis by counter^2 / 64. Each pigtail matrix is then made orthonormal again around the new y axis
 * (from x when y is not nearly parallel to x, 801DC2F8; else from z, exe 8004A0A8).
 *
 *   shorty1_hair_spring <- 801DC6F4  (called by the executable)
 *   tip                 <- 801DC4DC / 801DC5E8 (two identical copies)
 *   ortho_y             <- 801DC2F8  (GTE cross products) + normalize 801DC408 (GTE, the overlay's own
 *                          reciprocal-square-root table at 801DA77C; BAG2 Shorty's overlay starts with the same
 *                          384 bytes at +0x4: the table below is those bytes)
 *
 * BAG1 -> BAG2:
 *   first frame flag     char +1 -> +3 (Confirmed: BAG1 80031060 / BAG2 8002BF94 test it the same way)
 *   node world matrices  +0x14 + n * 0x100 + 0x2C -> *(+0x28) + n * 0xB0 + 0x2C (Confirmed)
 *   VectorNormal         8004A5BC -> 8004540C (Confirmed: masked-identical, 12/12 words)
 *   ratan2               8004C45C -> 8004765C (Confirmed: 88/93 words, the rest its table addresses)
 *   dot product          80019D0C -> 80035C48 (Confirmed: byte-identical; it loads row 3 of the GTE rotation)
 *   TransposeMatrix      8004BA1C -> 800462FC (Confirmed: byte-identical)
 *   ortho from z         8004A0A8 -> 800478BC (Confirmed: identical apart from its internal calls)
 *   pause                800674A4 -> g_paused (Confirmed)
 *   floor                BAG1 literal 0 -> her spawn height +0x1528 (as Kelly (1G)'s sparkles)
 *   lengths              the speed cap 32 (and its square, the cap test) and the fling (added to a length)
 *                        are BAG1 lengths, converted by base / 122 (Likely: her node matrices are at her
 *                        BAG2 size, as for every port's effects)
 * Deviation: BAG1 blows both tips sideways on BAG1 stage 2 while that stage's flag 801E5C78 is set (wind:
 * 800979D4 type 2, sine of the frame counter 800774DC); BAG2 stage numbers and that stage's state differ, so
 * there is no wind. A zero-length vector normalizes to zero (BAG1's table read before its start).
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

#include "shorty1_attack.h"

extern VECTOR *VectorNormal(VECTOR *in, VECTOR *out);      /* 8004540C = BAG1 8004A5BC */
extern s32 ratan2(s32 y, s32 x);                           /* 8004765C = BAG1 8004C45C */
extern s32 Dot3(VECTOR *a, VECTOR *b);                     /* 80035C48 = BAG1 80019D0C */
extern MATRIX *TransposeMatrix(MATRIX *in, MATRIX *out);   /* 800462FC = BAG1 8004BA1C */
extern MATRIX *OrthoFromZ(MATRIX *in, MATRIX *out);        /* 800478BC = BAG1 8004A0A8 */
extern volatile u8 g_paused;

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

#define CHAR_STARTED     3       /* BAG1 +1: 0 on a dancer's first posed frame */
#define CHAR_NODES       0x28
#define CHAR_BASE_SCALE  0x1514
#define CHAR_SPAWN_Y     0x1528
#define NODE_SIZE        0xB0
#define NODE_MATRIX      0x2C
#define HEAD             12
#define TAIL_A           13
#define TAIL_B           14
#define BAG1_SHORTY_SCALE 122
#define SPEED            32      /* BAG1: |v|^2 > 0x400 -> v = normal(v) >> 7 */
#define FLING_MAX        6

/* BAG1 801DD514..801DD5B7. Zero-initialised data in the overlay image. */
static struct {
    MATRIX last_a, last_b;       /* 801DD514 / 801DD534: copies BAG1 keeps and never reads */
    MATRIX last_head;            /* 801DD554: the head last frame */
    VECTOR vel[2];               /* 801DD574 / 801DD584 */
    VECTOR tip[2];               /* 801DD594 / 801DD5A4 */
    s32 fling;                   /* 801DD5B4 */
} H = {0};

/* 801DA77C: 1 / sqrt table of BAG1 Shorty's overlay (= BAG2 Shorty's overlay +0x4..+0x184). */
static const s16 rsqrt_table[192] = {
    0x1000, 0x0FE0, 0x0FC1, 0x0FA3, 0x0F85, 0x0F68, 0x0F4C, 0x0F30, 0x0F15, 0x0EFB, 0x0EE1, 0x0EC7,
    0x0EAE, 0x0E96, 0x0E7E, 0x0E66, 0x0E4F, 0x0E38, 0x0E22, 0x0E0C, 0x0DF7, 0x0DE2, 0x0DCD, 0x0DB9,
    0x0DA5, 0x0D91, 0x0D7E, 0x0D6B, 0x0D58, 0x0D45, 0x0D33, 0x0D21, 0x0D10, 0x0CFF, 0x0CEE, 0x0CDD,
    0x0CCC, 0x0CBC, 0x0CAC, 0x0C9C, 0x0C8D, 0x0C7D, 0x0C6E, 0x0C5F, 0x0C51, 0x0C42, 0x0C34, 0x0C26,
    0x0C18, 0x0C0A, 0x0BFD, 0x0BEF, 0x0BE2, 0x0BD5, 0x0BC8, 0x0BBB, 0x0BAF, 0x0BA2, 0x0B96, 0x0B8A,
    0x0B7E, 0x0B72, 0x0B67, 0x0B5B, 0x0B50, 0x0B45, 0x0B39, 0x0B2E, 0x0B24, 0x0B19, 0x0B0E, 0x0B04,
    0x0AF9, 0x0AEF, 0x0AE5, 0x0ADB, 0x0AD1, 0x0AC7, 0x0ABD, 0x0AB4, 0x0AAA, 0x0AA1, 0x0A97, 0x0A8E,
    0x0A85, 0x0A7C, 0x0A73, 0x0A6A, 0x0A61, 0x0A59, 0x0A50, 0x0A47, 0x0A3F, 0x0A37, 0x0A2E, 0x0A26,
    0x0A1E, 0x0A16, 0x0A0E, 0x0A06, 0x09FE, 0x09F6, 0x09EF, 0x09E7, 0x09E0, 0x09D8, 0x09D1, 0x09C9,
    0x09C2, 0x09BB, 0x09B4, 0x09AD, 0x09A5, 0x099E, 0x0998, 0x0991, 0x098A, 0x0983, 0x097C, 0x0976,
    0x096F, 0x0969, 0x0962, 0x095C, 0x0955, 0x094F, 0x0949, 0x0943, 0x093C, 0x0936, 0x0930, 0x092A,
    0x0924, 0x091E, 0x0918, 0x0912, 0x090D, 0x0907, 0x0901, 0x08FB, 0x08F6, 0x08F0, 0x08EB, 0x08E5,
    0x08E0, 0x08DA, 0x08D5, 0x08CF, 0x08CA, 0x08C5, 0x08BF, 0x08BA, 0x08B5, 0x08B0, 0x08AB, 0x08A6,
    0x08A1, 0x089C, 0x0897, 0x0892, 0x088D, 0x0888, 0x0883, 0x087E, 0x087A, 0x0875, 0x0870, 0x086B,
    0x0867, 0x0862, 0x085E, 0x0859, 0x0855, 0x0850, 0x084C, 0x0847, 0x0843, 0x083E, 0x083A, 0x0836,
    0x0831, 0x082D, 0x0829, 0x0824, 0x0820, 0x081C, 0x0818, 0x0814, 0x0810, 0x080C, 0x0808, 0x0804,
};

NOINLINE static s32 len(u8 *c, s32 v)
{
    s32 base = AT(c, CHAR_BASE_SCALE, s32);
    return base > 0 ? v * base / BAG1_SHORTY_SCALE : v;
}

/* MATRIX copy without a library call (8 words). */
NOINLINE static void copy_matrix(MATRIX *to, const MATRIX *from)
{
    const u32 *s = (const u32 *)from;
    u32 *d = (u32 *)to;
    int i;

    for (i = 0; i < 8; i++)
        d[i] = s[i];
}

NOINLINE static MATRIX *node_matrix(u8 *c, int n)
{
    return (MATRIX *)(AT(c, CHAR_NODES, u8 *) + n * NODE_SIZE + NODE_MATRIX);
}

/* 801DC4DC / 801DC5E8: the pigtail's tip, t + 4 * ((-12563 * y axis) >> 19) (about 392 down its y axis;
 * BAG1's shifts round towards zero). */
NOINLINE static void tip(MATRIX *m, VECTOR *out)
{
    s32 *o = &out->vx;
    int k;

    for (k = 0; k < 3; k++)
        o[k] = m->t[k] + ((m->m[k][1] * -12563) / (1 << 19)) * 4;
}

static int lzc(u32 v)
{
    int n = 0;

    if (!v)
        return 32;
    while (!(v & 0x80000000u)) {
        v <<= 1;
        n++;
    }
    return n;
}

/* 801DC408: (x, y, z) scaled to length 4096 with the table (GTE SQR, LZCS, GPF as BAG1). */
NOINLINE static void normalize(s32 *v)
{
    s32 x = (s16)v[0], y = (s16)v[1], z = (s16)v[2], sum, lz, shift, f;
    u32 t;

    /* BAG1's commands are SQR(0) (0x4AA00428) and GPF0 (0x4B90003D), sf = 0: neither product is shifted by 12.
     * (Corrected 2026-11-10: the first version shifted both and returned vectors 64 times too short.) */
    sum = x * x + y * y + z * z;
    if (sum <= 0) {
        v[0] = v[1] = v[2] = 0;
        return;
    }
    lz = lzc((u32)sum) & ~1;
    shift = (31 - lz) >> 1;
    t = lz >= 24 ? (u32)sum << (lz - 24) : (u32)sum >> (24 - lz);
    f = rsqrt_table[(t - 64) & 0xFF];
    v[0] = (x * f) >> shift;
    v[1] = (y * f) >> shift;
    v[2] = (z * f) >> shift;
}

/* GTE OP (sf = 1): a x b >> 12, a with 16-bit components. */
static void cross(const s32 *a, const s32 *b, s32 *out)
{
    s32 ax = (s16)a[0], ay = (s16)a[1], az = (s16)a[2], bx = (s16)b[0], by = (s16)b[1], bz = (s16)b[2];

    out[0] = (ay * bz - az * by) >> 12;
    out[1] = (az * bx - ax * bz) >> 12;
    out[2] = (ax * by - ay * bx) >> 12;
}

/* 801DC2F8: rows of m (the transposed pigtail matrix: rows = its axes) made orthonormal keeping row 1:
 * row 0 = normal((r1 x r0) x r1), row 1 = normal(r1), row 2 = -normal(r1 x r0). */
NOINLINE static void ortho_y(MATRIX *m)
{
    s32 r0[3], r1[3], n[3], a[3];
    int k;

    for (k = 0; k < 3; k++) {
        r0[k] = m->m[0][k];
        r1[k] = m->m[1][k];
    }
    cross(r1, r0, n);
    cross(n, r1, a);
    n[1] = (s16)n[1];            /* BAG1 parks n in VXY0 / VZ0 / VXY1: only the middle one is 16-bit */
    normalize(a);
    normalize(r1);
    normalize(n);
    for (k = 0; k < 3; k++) {
        m->m[0][k] = (s16)a[k];
        m->m[1][k] = (s16)r1[k];
        m->m[2][k] = (s16)-n[k];
    }
}

/* 801DC864..801DCA28: the tip follows where the pigtail puts it (velocity += difference / 32; at most
 * SPEED a frame), kept above the floor. */
NOINLINE static void follow(u8 *c, int i, VECTOR *now)
{
    VECTOR *v = &H.vel[i], *t = &H.tip[i];
    s32 cap = len(c, SPEED), floor = AT(c, CHAR_SPAWN_Y, s32);

    v->vx += (now->vx - t->vx) >> 5;
    v->vy += (now->vy - t->vy) >> 5;
    v->vz += (now->vz - t->vz) >> 5;
    if (v->vx * v->vx + v->vy * v->vy + v->vz * v->vz > cap * cap) {
        VectorNormal(v, v);
        /* BAG1: >> 7 turns the 4096 of VectorNormal into 32 (the same shift when cap is 32) */
        v->vx = (v->vx * cap) >> 12;
        v->vy = (v->vy * cap) >> 12;
        v->vz = (v->vz * cap) >> 12;
    }
    t->vx += v->vx;
    t->vy += v->vy;
    if (t->vy < floor)
        t->vy = floor;
    t->vz += v->vz;
}

/* 801DCC14..801DCE8C for one pigtail: its y axis points from the lagging tip back to the node (plus the
 * fling along the head's z axis), and the matrix is made orthonormal around it again. */
NOINLINE static void aim(u8 *c, MATRIX *m, MATRIX *head, int i)
{
    VECTOR y, x;
    MATRIX tr;
    s32 f = H.fling * H.fling;

    m->m[0][1] = (s16)(m->t[0] - H.tip[i].vx + len(c, (head->m[0][2] * f) / 64));
    m->m[1][1] = (s16)(m->t[1] - H.tip[i].vy);
    m->m[2][1] = (s16)(m->t[2] - H.tip[i].vz + len(c, (head->m[2][2] * f) / 64));
    y.vx = m->m[0][1]; y.vy = m->m[1][1]; y.vz = m->m[2][1]; y.pad = 0;
    VectorNormal(&y, &y);
    x.vx = m->m[0][0]; x.vy = m->m[1][0]; x.vz = m->m[2][0]; x.pad = 0;
    /* y nearly parallel to x (|dot| > 0xBAEB90, about 0.73): build from z instead */
    if ((u32)(Dot3(&y, &x) + 0xBAEB90) > 0x175D720u) {
        TransposeMatrix(m, &tr);
        OrthoFromZ(&tr, &tr);
    } else {
        TransposeMatrix(m, &tr);
        ortho_y(&tr);
    }
    TransposeMatrix(&tr, m);
}

/* 801DC6F4: one frame of both pigtails (BAG2: from the executable's id-5 pose branch, see above). */
void shorty1_hair_spring(u8 *c)
{
    MATRIX *a = node_matrix(c, TAIL_A), *b = node_matrix(c, TAIL_B), *head = node_matrix(c, HEAD);
    VECTOR now[2];
    s32 turn;

    if (!c[CHAR_STARTED]) {
        copy_matrix(&H.last_a, a);
        copy_matrix(&H.last_b, b);
        copy_matrix(&H.last_head, head);
        tip(a, &H.tip[0]);
        tip(b, &H.tip[1]);
        H.vel[0].vx = H.vel[0].vy = H.vel[0].vz = 0;
        H.vel[1].vx = H.vel[1].vy = H.vel[1].vz = 0;
        H.fling = 0;
    }
    tip(a, &now[0]);
    tip(b, &now[1]);
    if (!g_paused) {
        follow(c, 0, &now[0]);
        follow(c, 1, &now[1]);
        turn = ratan2(head->m[2][2], head->m[0][2]) - ratan2(H.last_head.m[2][2], H.last_head.m[0][2]);
        turn = (s32)((u32)turn << 20) >> 20;
        if ((u32)(turn + 0x95) >= 0x12B) {
            if (H.fling < FLING_MAX)
                H.fling++;
        } else if (H.fling > 0) {
            H.fling--;
        }
    }
    aim(c, a, head, 0);
    aim(c, b, head, 1);
    if (!g_paused) {
        copy_matrix(&H.last_a, a);
        copy_matrix(&H.last_b, b);
        copy_matrix(&H.last_head, head);
    }
}
