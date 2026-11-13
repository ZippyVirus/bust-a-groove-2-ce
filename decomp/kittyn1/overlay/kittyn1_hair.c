/*
 * kittyn1_hair.c -- BAG1 Kitty-N's posing with her ponytail spring, at BAG2 Kitty-N's id-7 pose entry.
 *
 * NEW CE CODE (2026-11-13): a C port of BAG1 Kitty-N's 801DB2FC / 801DB0E8 / 801DADCC and their helpers (BAG1 USA
 * PLAYER1E/P_KITYA1.DFS overlay, listing notes/kittyn1_port/overlay/usa_kitty_p1.lst), laid over BAG2's own posing
 * routine shape (exe 80012AE0 / 80012D34), as Kelly (1G)'s kelly1_hair.c.
 *
 * Who calls it (Confirmed: bytes of both executables):
 *   BAG1 80031040 (per-dancer pose): id 7 -> 800311DC: stores the dancer in 80069384 and calls her overlay's
 *   801DB2FC (P2 copy 801DEB18, both +0xB84) with the arguments of the generic pose 8001602C, *instead of* it.
 *   BAG2 8002C0EC (pose selector): id 7 -> 8002C20C: stores the dancer in 80060E24 and calls BAG2 Kitty-N's
 *   overlay 801CD734 (P1 +0x1224) / 801D4550 (P2 +0x9EC) with the arguments of the pose 80012AE0, instead of it.
 *   A roster slot (id 25/26) reaches this branch only with the registry's `template_branches`
 *   (tools/roster_template_branches.py, BRANCH[slot] = 7).
 *
 * What both games' Kitty-N routines are (Confirmed: instruction diffs):
 *   BAG1 801DB2FC = BAG1 8001602C except its node counter 801DC8E7 and its recursion 801DB0E8 (masked-identical to
 *                   BAG1 Kelly's 801DB5A0, 150 of 150 words).
 *   BAG1 801DB0E8 = BAG1 80016284 except that it composes straight into the node, and after the 5th..10th node
 *                   visited calls 801DADCC(dancer 80069384, 0..5) before the children read the node.
 *   BAG2 +0x9EC / +0x7D0 / +0x4BC (P2 801D4550 / 801D4334 / 801D4020, BAG2 Kitty-N herself) = the same three
 *                   routines at BAG2's node layout (counter 801D7BC2, dancer 80060E24, visits 5..10): BAG2 Kitty-N
 *                   kept BAG1's ponytail spring.
 * So kittyn1_pose is 80012AE0 (BAG2's root posing, which the rest of BAG2's pose path expects) with
 * kittyn1_pose_node = 80012D34 plus BAG1 Kitty-N's hook: after visits 5..10 (her BAG1 model, converted: visit n is
 * node n, and 4 -> 5 -> .. -> 10 is her ponytail: tools/test_kittyn1_overlay.py checks both costumes),
 * hair_segment(dancer, k) for k = 0..5.
 *
 * hair_segment (801DADCC, Confirmed: code): segment k is node 5 + k under node 4 + k. Its tip (about 196 units down
 * the segment's y axis, kept at or above the floor, 801DACBC) is a lagging point (BAG1 801DC754 + 16k): on her
 * first posed frame it is just put at the tip, and node 0's world matrix is kept (801DC7B4). Otherwise, while the
 * game runs, `turn` (801DC7D4) = |heading of the segment's z axis - heading of node 0's kept z axis| (ratan2 of the
 * matrices' z columns, x and z rows). The segment's y axis is aimed from the tip to the node (+32 in y), halved,
 * plus a drift along node 0's current z axis of turn / 2^17 per unit (the ponytail swings out as she turns); when
 * the aim points down it is laid flat (x doubled, y 0, z times 6); normalised, plus the parent's y axis / (3k + 4);
 * x and z are the parent's, the matrix is made orthonormal around the new y axis (801DAAD8 + 801DABE8, masked-
 * identical to Kelly's 801DAAA8 / 801DABB8 and Shorty's 801DC2F8 / 801DC408, with the same reciprocal-square-root
 * table), and the tip is taken again. Unlike Kelly's, no body plane and no depth push.
 *
 * BAG1 -> BAG2:
 *   posing dancer        80069384 -> 80060E24 (Confirmed: each branch stores the dancer there before the call)
 *   first frame flag     char +1 -> +3 (Confirmed: BAG2 Kitty-N's own segment 801D4080 reads +3)
 *   node world matrices  +0x40 + n * 0x100 -> *(+0x28) + n * 0xB0 + 0x2C (Confirmed: BAG2 Kitty-N's segment)
 *   pause                800674A4 -> 8005E7C4 (Confirmed: BAG2 Kitty-N's segment 801D40C8)
 *   VectorNormal         8004A5BC -> 8004540C; TransposeMatrix 8004BA1C -> 800462FC; ratan2 8004C45C -> 8004765C
 *                        (BAG2 Kitty-N's segment calls exactly these); CompMatrix 8004AB6C -> 8004572C;
 *                        Pose_BlendMatrix 80015718 -> 80012140; LoadAverage12 8004A7CC -> 800479DC (kelly1_hair.c)
 *   floor                BAG1 literal 0 -> her spawn height +0x1528 (the shared rule of Kelly's / Shorty's hair;
 *                        BAG2 Kitty-N's own tip 801D3F10 keeps the literal 0, the same value while the spawn is 0)
 * Lengths stay BAG1's (the tip offset and the +32 go through or against node positions that carry her BAG2 scale;
 * BAG2 Kitty-N's own copy keeps the same constants at her BAG2 size).
 * Deviation: divisions by 0 cannot happen (3k + 4 >= 4); none.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);                 /* 8004572C = BAG1 8004AB6C */
extern void Pose_BlendMatrix(MATRIX *a, MATRIX *b, MATRIX *out, s32 w, s32 one); /* 80012140 = BAG1 80015718 */
extern void LoadAverage12(VECTOR *v0, VECTOR *v1, s32 p0, s32 p1, VECTOR *out); /* 800479DC = BAG1 8004A7CC */
extern VECTOR *VectorNormal(VECTOR *in, VECTOR *out);                         /* 8004540C = BAG1 8004A5BC */
extern MATRIX *TransposeMatrix(MATRIX *in, MATRIX *out);                      /* 800462FC = BAG1 8004BA1C */
extern s32 ratan2(s32 y, s32 x);                                              /* 8004765C = BAG1 8004C45C */
extern u8 *volatile g_pose_actor;                                            /* 80060E24 = BAG1 80069384 */
extern volatile u8 g_paused;                                                  /* 8005E7C4 = BAG1 800674A4 */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

#define CHAR_STARTED     3       /* BAG1 +1: 0 on a dancer's first posed frame */
#define CHAR_NODES       0x28
#define CHAR_SPAWN_Y     0x1528
#define NODE_SCALE       0x08    /* s32[3] */
#define NODE_OFFSET      0x18    /* s32[3]: offset from the parent, scaled by the parent's scale */
#define NODE_LOCAL       0x28    /* MATRIX *: this frame's local transform */
#define NODE_WORLD       0x2C    /* MATRIX */
#define NODE_SIBLING     0x94
#define NODE_CHILD       0x98
#define NODE_SIZE        0xB0
#define HAIR_FIRST_VISIT 5       /* BAG1 801DB1E4..801DB278: visits 5..10 */
#define HAIR_SEGMENTS    6

/* BAG1 801DC754.. (lagging tips), 801DC7B4 (node 0 kept), 801DC7D4 (turn) and the visit counter 801DC8E7.
 * Zero-initialised data in the overlay image. */
static struct {
    VECTOR tip[HAIR_SEGMENTS];
    MATRIX root0;
    s32 turn;
    u8 visits;
} HK = {{{0}}, {{{0}}}, 0, 0};

/* 801DA77C: 1 / sqrt table of BAG1 Kitty-N's overlay (byte-identical to BAG1 Kelly's and Shorty's, kelly1_hair.c,
 * shorty1_hair.c; BAG2 Kitty-N's 801D3B68 too). */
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

/* MATRIX copy without a library call (8 words; BAG1 8001E0A8's job). */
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
    return (MATRIX *)(AT(c, CHAR_NODES, u8 *) + n * NODE_SIZE + NODE_WORLD);
}

/* 801DACBC: the segment's tip, t + 4 * ((-6281 * y axis) >> 19), BAG1's shift rounding towards zero, its height
 * kept at or above the floor. */
NOINLINE static void tip(MATRIX *m, VECTOR *out, s32 floor)
{
    s32 *o = &out->vx;
    int k;

    for (k = 0; k < 3; k++)
        o[k] = m->t[k] + ((m->m[k][1] * -6281) / (1 << 19)) * 4;
    if (out->vy < floor)
        out->vy = floor;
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

/* 801DABE8: (x, y, z) scaled to length 4096 with the table (GTE SQR(0) 0x4AA00428 and GPF0 0x4B90003D, sf = 0:
 * neither product is shifted by 12; Kelly (1G)'s 2026-11-10 pitfall (a)). */
NOINLINE static void normalize(s32 *v)
{
    s32 x = (s16)v[0], y = (s16)v[1], z = (s16)v[2], sum, lz, shift, f;
    u32 t;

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

/* GTE OP (sf = 1): a x b >> 12, with 16-bit components. */
static void cross(const s32 *a, const s32 *b, s32 *out)
{
    s32 ax = (s16)a[0], ay = (s16)a[1], az = (s16)a[2], bx = (s16)b[0], by = (s16)b[1], bz = (s16)b[2];

    out[0] = (ay * bz - az * by) >> 12;
    out[1] = (az * bx - ax * bz) >> 12;
    out[2] = (ax * by - ay * bx) >> 12;
}

/* 801DAAD8: rows of m (a transposed matrix: rows = axes) made orthonormal keeping row 1:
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

/* 801DADCC: one ponytail segment (k = 0..5), right after node 5 + k was posed. */
NOINLINE static void hair_segment(u8 *c, int k)
{
    MATRIX *w = node_matrix(c, HAIR_FIRST_VISIT + k), *p = node_matrix(c, HAIR_FIRST_VISIT - 1 + k);
    MATRIX *root = node_matrix(c, 0), tr;
    VECTOR *s = &HK.tip[k], d;
    s32 floor = AT(c, CHAR_SPAWN_Y, s32), a, div;
    int i;

    if (!c[CHAR_STARTED]) {                       /* 801DAE28..801DAE90 */
        tip(w, s, floor);
        copy_matrix(&HK.root0, root);
        HK.turn = 0;
        return;
    }
    if (!g_paused) {                              /* 801DAEA8..801DAEE4 */
        a = ratan2(HK.root0.m[2][2], HK.root0.m[0][2]);
        a = ratan2(w->m[2][2], w->m[0][2]) - a;
        HK.turn = a < 0 ? -a : a;
    }
    d.vx = (w->t[0] - s->vx) / 2 + (s32)((u32)root->m[0][2] * (u32)HK.turn) / (1 << 17);
    d.vy = (32 - (s->vy - w->t[1])) / 2;
    d.vz = (w->t[2] - s->vz) / 2 + (s32)((u32)root->m[2][2] * (u32)HK.turn) / (1 << 17);
    if (d.vy < 0) {                               /* 801DAFBC: laid flat */
        d.vx *= 2;
        d.vy = 0;
        d.vz *= 6;
    }
    VectorNormal(&d, &d);
    div = 3 * k + 4;
    w->m[0][1] = (s16)(d.vx + p->m[0][1] / div);
    w->m[1][1] = (s16)(d.vy + p->m[1][1] / div);
    w->m[2][1] = (s16)(d.vz + p->m[2][1] / div);
    for (i = 0; i < 3; i++) {
        w->m[i][0] = p->m[i][0];
        w->m[i][2] = p->m[i][2];
    }
    TransposeMatrix(w, &tr);
    ortho_y(&tr);
    TransposeMatrix(&tr, w);
    tip(w, s, floor);
}

/* 80012D34 (BAG1 801DB0E8): one node and its siblings and children, composed straight into the node; after
 * visits 5..10 her ponytail segment, before the children read the node. */
NOINLINE static void kittyn1_pose_node(u8 *n, MATRIX *parent, VECTOR *ps)
{
    VECTOR cs;
    MATRIX w, *local;
    int v;

    if (!n)
        return;
    cs.vx = (ps->vx * AT(n, NODE_SCALE + 0, s32)) >> 12;
    cs.vy = (ps->vy * AT(n, NODE_SCALE + 4, s32)) >> 12;
    cs.vz = (ps->vz * AT(n, NODE_SCALE + 8, s32)) >> 12;
    local = AT(n, NODE_LOCAL, MATRIX *);
    local->t[0] = (AT(n, NODE_OFFSET + 0, s32) * ps->vx) >> 12;
    local->t[1] = (AT(n, NODE_OFFSET + 4, s32) * ps->vy) >> 12;
    local->t[2] = (AT(n, NODE_OFFSET + 8, s32) * ps->vz) >> 12;
    v = ++HK.visits;
    CompMatrix(parent, local, (MATRIX *)(n + NODE_WORLD));
    if (v >= HAIR_FIRST_VISIT && v < HAIR_FIRST_VISIT + HAIR_SEGMENTS)
        hair_segment(g_pose_actor, v - HAIR_FIRST_VISIT);
    copy_matrix(&w, (MATRIX *)(n + NODE_WORLD));
    kittyn1_pose_node(AT(n, NODE_SIBLING, u8 *), parent, ps);
    kittyn1_pose_node(AT(n, NODE_CHILD, u8 *), &w, &cs);
}

/* BAG2 Kitty-N's overlay +0x1224 / +0x9EC (= 80012AE0 with her recursion; BAG1 801DB2FC): the root node in `frame`,
 * blended with last frame's `world` while blend < 0x1000; the root position into *root_pos. */
void kittyn1_pose(u8 *root, MATRIX *frame, VECTOR *scale, MATRIX *world, s32 blend, VECTOR *root_pos)
{
    VECTOR cs, v;
    MATRIX m, *local = AT(root, NODE_LOCAL, MATRIX *);

    HK.visits = 0;
    cs.vx = (scale->vx * AT(root, NODE_SCALE + 0, s32)) >> 12;
    cs.vy = (scale->vy * AT(root, NODE_SCALE + 4, s32)) >> 12;
    cs.vz = (scale->vz * AT(root, NODE_SCALE + 8, s32)) >> 12;
    local->t[0] = (local->t[0] * scale->vx) >> 7;
    local->t[1] = (local->t[1] * scale->vy) >> 7;
    local->t[2] = (local->t[2] * scale->vz) >> 7;
    if (blend < 0x1000) {
        v.vx = frame->t[0] + local->t[0];
        v.vy = frame->t[1] + local->t[1];
        v.vz = frame->t[2] + local->t[2];
        LoadAverage12(&v, root_pos, blend, 0x1000 - blend, root_pos);
    } else {
        root_pos->vx = frame->t[0] + local->t[0];
        root_pos->vy = frame->t[1] + local->t[1];
        root_pos->vz = frame->t[2] + local->t[2];
    }
    CompMatrix(frame, local, &m);
    if (blend < 0x1000) {
        Pose_BlendMatrix(&m, world, world, blend, 1);
        LoadAverage12((VECTOR *)m.t, (VECTOR *)world->t, blend, 0x1000 - blend, (VECTOR *)world->t);
    } else {
        copy_matrix(world, &m);
    }
    copy_matrix((MATRIX *)(root + NODE_WORLD), world);
    kittyn1_pose_node(AT(root, NODE_SIBLING, u8 *), frame, scale);
    kittyn1_pose_node(AT(root, NODE_CHILD, u8 *), world, &cs);
}
