/*
 * kelly1_hair.c -- BAG1 Kelly's posing with her hair spring, at BAG2 Kelly's id-4 pose entry.
 *
 * NEW CE CODE (2026-11-10): a C port of BAG1 Kelly's 801DB5A0 / 801DB3BC / 801DAD8C and their helpers (BAG1 USA
 * PLAYER1E/P_KERYA1.DFS overlay, listing notes/kelly1_port/overlay/usa_kery_p1.lst), laid over BAG2's own posing
 * routine shape (exe 80012AE0 / 80012D34) so it can stand where BAG2 Kelly's is.
 *
 * Who calls it (Confirmed: bytes of both executables):
 *   BAG1 80031040 (per-dancer pose): id 4 -> 800310D0: stores the dancer in 8006937C and calls her overlay's
 *   801DB5A0 (P2 copy 801DEDBC, both +0xE28) with the arguments of the generic pose 8001602C, *instead of* it.
 *   BAG2 8002C0EC (pose selector): id 4 -> 8002C128: stores the dancer in 80060E1C and calls BAG2 Kelly's overlay
 *   +0x3AEC (801CFFFC P1 / 801D7650 P2) with the arguments of the pose 80012AE0, instead of it; the composite
 *   80012E7C follows on every path. A roster slot (id 25/26) reaches this branch only with the registry's
 *   `template_branches` (tools/roster_template_branches.py, BRANCH[slot] = 4).
 *
 * What both games' Kelly routines are (Confirmed: instruction diffs, notes/kelly1_port/OVERLAY.md s9):
 *   BAG1 801DB5A0 = BAG1 8001602C except its node counter (801DD0A5 for 800612A8) and its recursion 801DB3BC.
 *   BAG1 801DB3BC = BAG1 80016284 except that it composes straight into the node, and after the 14th..17th node
 *                   visited calls 801DAD8C(dancer 8006937C, 0..3) before the children read the node.
 *   BAG2 +0x3AEC  = BAG2 80012AE0 except its counter (801D2782 for 8005E330) and its recursion +0x38D4 (801CFDE4).
 *   BAG2 +0x38D4  = BAG2 80012D34 with the same change as BAG1's: BAG2 Kelly's spring +0x3154 (801CF664) on the
 *                   visits named by her bytes 801D2790 / 2794..2796.
 * So kelly1_pose is 80012AE0 (BAG2's root posing, which the rest of BAG2's pose path expects) with
 * kelly1_pose_node = 80012D34 plus BAG1 Kelly's hook: after visits 14..17 (her BAG1 model, converted: visit n is
 * node n, and 12 -> 13 -> 14 -> 15 -> 16 -> 17 is her hair: tools/test_kelly1_overlay.py checks both costumes),
 * hair_segment(dancer, k) for k = 0..3.
 *
 * hair_segment (801DAD8C, Confirmed: code): segment k is node 14 + k under node 13 + k. Its tip (about 196 units
 * down the segment's y axis, 801DAC8C) is a lagging point (BAG1 801DD060 + 16k): on her first posed frame it is
 * just put at the tip. Otherwise it is kept above the floor, then held outside her body: a plane through a point a
 * little behind an anchor node (node 9 for segment 0, node 1 for segment 1, node 0 for 2 and 3: 1/48 or 1/32 of
 * the anchor's z axis back), spanned by the anchor's x and y axes; if the tip is behind it, it is moved to where
 * the line along the anchor's z axis through it crosses the plane (80019AC0). The segment's y axis is then aimed
 * from the tip to the node (+32 in y), plus the parent's y axis / (4k + 4); x and z are the parent's, the matrix is
 * made orthonormal around the new y axis (801DAAA8 + 801DABB8, byte-identical to Shorty's 801DC2F8 / 801DC408 and
 * the same reciprocal-square-root table), and the tip is taken again. While her depth scale is below its base
 * (+0x14EC < +0x151C, BAG1 +0x43B0 < +0x43C0: flattened), the segment is pushed back by node[+0x80A]'s z axis / 64.
 *
 * BAG1 -> BAG2:
 *   posing dancer        8006937C -> 80060E1C (Confirmed: each branch stores the dancer there before the call)
 *   first frame flag     char +1 -> +3 (Confirmed: Shorty (1G)'s hair, BAG1 80031060 / BAG2 8002BF94)
 *   node world matrices  +0x40 + n * 0x100 -> *(+0x28) + n * 0xB0 + 0x2C (Confirmed)
 *   depth scale / base   +0x43B0 / +0x43C0 -> +0x14EC / +0x151C (Confirmed: decomp/hamm/hamm_burger.c mapping)
 *   push node            +0x36F2 -> +0x80A (Confirmed: kelly1_node_map writes 13 there)
 *   VectorNormal         8004A5BC -> 8004540C; TransposeMatrix 8004BA1C -> 800462FC; Dot3 80019D0C -> 80035C48
 *                        (tools/shorty1_overlay.py evidence); OuterProduct0 8004B408 -> 80047B4C (Confirmed:
 *                        byte-identical, 22 words)
 *   80019AC0 (line/plane) and 80019E2C (ratio scale) have no BAG2 twin: private copies below (Confirmed: code).
 *   floor                BAG1 literal 0 -> her spawn height +0x1528 (as Shorty (1G)'s hair, Kelly (1G)'s sparkles)
 * Deviation: BAG1 adds wind on BAG1 stage 2 (800979D4 type 2 while 801E5C78 is set); there is none here (as
 * Shorty (1G)). Lengths stay BAG1's (her BAG1 actor scale 131 is within 3% of her BAG2 size, as Shorty's tip).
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
extern s32 Dot3(VECTOR *a, VECTOR *b);                                        /* 80035C48 = BAG1 80019D0C */
extern MATRIX *TransposeMatrix(MATRIX *in, MATRIX *out);                      /* 800462FC = BAG1 8004BA1C */
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *out);                 /* 80047B4C = BAG1 8004B408 */
extern u8 *volatile g_pose_actor;                                            /* 80060E1C = BAG1 8006937C */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

#define CHAR_STARTED     3       /* BAG1 +1: 0 on a dancer's first posed frame */
#define CHAR_NODES       0x28
#define CHAR_PUSH_NODE   0x80A   /* BAG1 +0x36F2 */
#define CHAR_DEPTH       0x14EC  /* BAG1 +0x43B0: current depth scale */
#define CHAR_DEPTH_BASE  0x151C  /* BAG1 +0x43C0 */
#define CHAR_SPAWN_Y     0x1528
#define NODE_SCALE       0x08    /* s32[3] */
#define NODE_OFFSET      0x18    /* s32[3]: offset from the parent, scaled by the parent's scale */
#define NODE_LOCAL       0x28    /* MATRIX *: this frame's local transform */
#define NODE_WORLD       0x2C    /* MATRIX */
#define NODE_SIBLING     0x94
#define NODE_CHILD       0x98
#define NODE_SIZE        0xB0
#define HAIR_FIRST_VISIT 14      /* BAG1 801DB4BC..801DB518: visits 14, 15, 16, 17 */
#define HAIR_SEGMENTS    4

/* BAG1 801DD060.. (lagging tips) and the visit counter 801DD0A5. Zero-initialised data in the overlay image. */
static struct {
    VECTOR tip[HAIR_SEGMENTS];
    u8 visits;
} HK = {{{0}}, 0};

/* 801DA77C: 1 / sqrt table of BAG1 Kelly's overlay (byte-identical to BAG1 Shorty's, shorty1_hair.c). */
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

/* MATRIX copy without a library call (8 words; 8001F0C8's job). */
NOINLINE static void copy_matrix(MATRIX *to, const MATRIX *from)
{
    const u32 *s = (const u32 *)from;
    u32 *d = (u32 *)to;
    int i;

    for (i = 0; i < 8; i++)
        d[i] = s[i];
}

/* VECTOR copy (4 words) without a library call. */
NOINLINE static void copy_vec(VECTOR *to, const VECTOR *from)
{
    to->vx = from->vx;
    to->vy = from->vy;
    to->vz = from->vz;
    to->pad = from->pad;
}

NOINLINE static MATRIX *node_matrix(u8 *c, int n)
{
    return (MATRIX *)(AT(c, CHAR_NODES, u8 *) + n * NODE_SIZE + NODE_WORLD);
}

/* 801DAC8C: the segment's tip, t + 4 * ((-6281 * y axis) >> 19), BAG1's shift rounding towards zero. */
NOINLINE static void tip(MATRIX *m, VECTOR *out)
{
    s32 *o = &out->vx;
    int k;

    for (k = 0; k < 3; k++)
        o[k] = m->t[k] + ((m->m[k][1] * -6281) / (1 << 19)) * 4;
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

/* GTE LZCS / LZCR: leading bits equal to the sign bit. */
static int lzcs(s32 v)
{
    return lzc(v < 0 ? ~(u32)v : (u32)v);
}

/* 801DABB8: (x, y, z) scaled to length 4096 with the table (GTE SQR, LZCS, GPF; = Shorty's 801DC408). */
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

/* GTE OP (sf = 1): a x b >> 12, with 16-bit components. */
static void cross(const s32 *a, const s32 *b, s32 *out)
{
    s32 ax = (s16)a[0], ay = (s16)a[1], az = (s16)a[2], bx = (s16)b[0], by = (s16)b[1], bz = (s16)b[2];

    out[0] = (ay * bz - az * by) >> 12;
    out[1] = (az * bx - ax * bz) >> 12;
    out[2] = (ax * by - ay * bx) >> 12;
}

/* 801DAAA8 (= Shorty's 801DC2F8): rows of m (a transposed matrix: rows = axes) made orthonormal keeping row 1:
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

/* BAG1 exe 80019E2C: both terms of a ratio shifted right by (17 - fewer leading sign bits) & 31 when the second
 * has any (GTE LZCS); out stays the inputs otherwise. */
NOINLINE static void ratio_scale(const s32 *in, s32 *out)
{
    s32 a = in[0], b = in[1];
    int la = lzcs(a), lb = lzcs(b), s;

    out[0] = a;
    out[1] = b;
    s = 17 - (la < lb ? la : lb);
    if (lb > 0) {
        out[0] = a >> (s & 31);
        out[1] = b >> (s & 31);
    }
}

/* BAG1 exe 80019AC0: where the line p0 -> p1 crosses the plane through q0, q1, q2. Returns 0 with out set, or 1
 * when the line is parallel or a coordinate leaves 16 bits. */
NOINLINE static int line_plane(VECTOR *p0, VECTOR *p1, VECTOR *q0, VECTOR *q1, VECTOR *q2, VECTOR *out)
{
    VECTOR e1, e2, n;
    s32 r[2], s[2];

    e1.vx = q1->vx - q0->vx; e1.vy = q1->vy - q0->vy; e1.vz = q1->vz - q0->vz;
    e2.vx = q2->vx - q0->vx; e2.vy = q2->vy - q0->vy; e2.vz = q2->vz - q0->vz;
    OuterProduct0(&e1, &e2, &n);
    r[1] = n.vx * (p1->vx - p0->vx) + n.vy * (p1->vy - p0->vy) + n.vz * (p1->vz - p0->vz);
    r[0] = (q0->vx - p0->vx) * n.vx + (q0->vy - p0->vy) * n.vy + (q0->vz - p0->vz) * n.vz;
    ratio_scale(r, s);
    if (!s[1])
        return 1;
    out->vx = p0->vx + s[0] * (p1->vx - p0->vx) / s[1];
    if ((u32)(out->vx + 0x8000) > 0xFFFF)
        return 1;
    out->vy = p0->vy + s[0] * (p1->vy - p0->vy) / s[1];
    if ((u32)(out->vy + 0x8000) > 0xFFFF)
        return 1;
    out->vz = p0->vz + s[0] * (p1->vz - p0->vz) / s[1];
    return (u32)(out->vz + 0x8000) > 0xFFFF;
}

/* 801DAD8C: one hair segment (k = 0..3), right after node 14 + k was posed. */
NOINLINE static void hair_segment(u8 *c, int k)
{
    MATRIX *w = node_matrix(c, HAIR_FIRST_VISIT + k), *p = node_matrix(c, HAIR_FIRST_VISIT - 1 + k), *an, tr;
    VECTOR *s = &HK.tip[k], t, n, d, seg, q1, q2, hit;
    s32 floor = AT(c, CHAR_SPAWN_Y, s32);
    int i, div;

    if (!c[CHAR_STARTED]) {
        tip(w, s);
        return;
    }
    if (s->vy < floor)
        s->vy = floor;
    an = node_matrix(c, k == 0 ? 9 : k == 1 ? 1 : 0);
    for (i = 0; i < 3; i++)
        (&t.vx)[i] = an->t[i] - (k < 2 ? (s16)(an->m[i][2] / 48) : an->m[i][2] / 32);
    for (i = 0; i < 3; i++) {
        (&n.vx)[i] = an->m[i][2];
        (&d.vx)[i] = (&t.vx)[i] - (&s->vx)[i];
    }
    if (Dot3(&n, &d) < 0) {
        for (i = 0; i < 3; i++) {
            (&seg.vx)[i] = (&s->vx)[i] + an->m[i][2] / 16;
            (&q1.vx)[i] = (&t.vx)[i] + an->m[i][0] / 16;
            (&q2.vx)[i] = (&t.vx)[i] + an->m[i][1] / 16;
        }
        copy_vec(&n, s);
        copy_vec(&hit, s);
        if (!line_plane(&n, &seg, &t, &q1, &q2, &hit))
            copy_vec(s, &hit);
    }
    d.vx = w->t[0] - s->vx;
    d.vy = 32 - (s->vy - w->t[1]);
    d.vz = w->t[2] - s->vz;
    VectorNormal(&d, &d);
    div = 4 * k + 4;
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
    tip(w, s);
    if (AT(c, CHAR_DEPTH, s32) < AT(c, CHAR_DEPTH_BASE, s32)) {
        MATRIX *h = node_matrix(c, c[CHAR_PUSH_NODE]);
        for (i = 0; i < 3; i++)
            w->t[i] -= h->m[i][2] >> 6;
    }
}

/* 80012D34 (BAG1 801DB3BC): one node and its siblings and children, composed straight into the node; after
 * visits 14..17 her hair segment, before the children read the node. */
NOINLINE static void kelly1_pose_node(u8 *n, MATRIX *parent, VECTOR *ps)
{
    VECTOR cs;
    MATRIX w, *local;
    int v;

    if (!n)
        return;
    v = ++HK.visits;
    cs.vx = (ps->vx * AT(n, NODE_SCALE + 0, s32)) >> 12;
    cs.vy = (ps->vy * AT(n, NODE_SCALE + 4, s32)) >> 12;
    cs.vz = (ps->vz * AT(n, NODE_SCALE + 8, s32)) >> 12;
    local = AT(n, NODE_LOCAL, MATRIX *);
    local->t[0] = (AT(n, NODE_OFFSET + 0, s32) * ps->vx) >> 12;
    local->t[1] = (AT(n, NODE_OFFSET + 4, s32) * ps->vy) >> 12;
    local->t[2] = (AT(n, NODE_OFFSET + 8, s32) * ps->vz) >> 12;
    CompMatrix(parent, local, (MATRIX *)(n + NODE_WORLD));
    if (v >= HAIR_FIRST_VISIT && v < HAIR_FIRST_VISIT + HAIR_SEGMENTS)
        hair_segment(g_pose_actor, v - HAIR_FIRST_VISIT);
    copy_matrix(&w, (MATRIX *)(n + NODE_WORLD));
    kelly1_pose_node(AT(n, NODE_SIBLING, u8 *), parent, ps);
    kelly1_pose_node(AT(n, NODE_CHILD, u8 *), &w, &cs);
}

/* BAG2 Kelly's overlay +0x3AEC (= 80012AE0 with her recursion; BAG1 801DB5A0): the root node in `frame`, blended
 * with last frame's `world` while blend < 0x1000; the root position into *root_pos. */
void kelly1_pose(u8 *root, MATRIX *frame, VECTOR *scale, MATRIX *world, s32 blend, VECTOR *root_pos)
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
    kelly1_pose_node(AT(root, NODE_SIBLING, u8 *), frame, scale);
    kelly1_pose_node(AT(root, NODE_CHILD, u8 *), world, &cs);
}
