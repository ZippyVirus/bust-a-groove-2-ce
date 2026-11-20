/* hamm_floor.c -- NEW CE CODE (2026-11-19), not original game logic. Hamm's stage floor (BAG1 ST_HAM, ported).
 *
 * The BAG1 floor (Hamm - Stage 801E1928, readable decomp/hamm/readable/hamm_stage_floor.c) is a 20 x 20 grid of
 * textured POLY_FT4 tiles, 524 units square, on the plane y = 0 from -5240 to +5240. Per row it projects 21 points
 * (RTPT, 801E1828) and, per tile, keeps BAG1's test: the tile is drawn when ONE corner's depth (SZ / 4, the corner
 * whose depth sits in scratch buffer 0, so alternately a near or a far corner) lies in the window 96..4191 and some
 * corner x is on the picture. A tile with a corner nearer than view z 384 is therefore dropped whole, and the tiles
 * nearest the camera vanish one by one as the camera comes down; below the floor the tiles were drawn from beneath
 * (POLY_FT4 has no back-face test). BAG1's own director kept its camera high; BAG2's cameras on this stage (the end
 * of the song, beats ~176-182, and the solo shots) go down to the floor and below it (eye y -80, 2026-11-19 runtime).
 *
 * CE changes (tools/hamm_floor.py installs them as Hamm - Stage edits):
 *  - CE_HammFloorEntry (hamm_floor_glue.S) replaces DRAW's `jal 801E1920` (801E2838): no floor at all while the camera
 *    is at or below the floor plane (CE_HammEyeAboveFloor), so it goes away all together.
 *  - CE_HammFloorDepth (glue) replaces the one-corner depth test (801E1A74..801E1A8C): a tile all four of whose
 *    corners are in BAG1's window goes on to BAG1's x test and packet as before; any other tile is handed to
 *    CE_HammFloorNear.
 *  - CE_HammFloorNear: the tile in view space, clipped against a near plane at z = 4 and a 960 x 464 guard band around the 512 x 240 picture (every piece, clamped to 1000 x 500 after projection, fits the GPU's 1023 x 511
 *    limit), projected (a corner left whole that lies beyond H/2 keeps BAG1's own GTE point; others in software), queued as a fan of POLY_FT3 with the tile's own colour, texture page, CLUT and
 *    interpolated texture coordinates, linked into the tile's own ordering-table entry. Tiles wholly behind the near
 *    plane are skipped. Nothing is queued when this frame's half of the
 *    primitive buffer (g_PrimNext, 0x4B80 bytes) is short.
 *
 * Addresses are Studio (pre-relink) addresses: every executable global is reached through its own lui/addiu pair, which
 * the final link's overlay scan retargets. Code and one 12-byte constant table; no library calls, no 64-bit arithmetic.
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define G(type, a) ({ type *p_; __asm__("lui %0, %%hi(" #a ")\n\taddiu %0, %0, %%lo(" #a ")" : "=r"(p_)); p_; })

#define GRID0      (-0x1478)    /* the floor's first row / column, BAG1 801E1984 */
#define STEP       0x20C        /* tile size, BAG1 801E1994 */
#define NEAR_Z     4            /* near plane: projected in software below H/2, where the GTE's divide saturates */
#define GUARD_X    480          /* clip planes at screen x OFX -+ 480 and y OFY -+ 232; after projection every point is */
#define GUARD_Y    232          /* clamped to OFX -+ 500 / OFY -+ 250 (rounding at the near plane is amplified up to ~40 px), */
#define CLAMP_X    500          /* so every fan triangle stays inside the GPU's 1023 x 511 limit */
#define CLAMP_Y    250
#define MAXV       9            /* a quad + one vertex per clip plane */
#define PRIM_SIZE  0x4B80       /* each frame's half of the primitive buffer at 80080BA8 (g_PrimNext 80052E10) */

typedef struct { s32 x, y, z, u, v, k; } Vert;   /* view position, texture coordinate, tile corner or -1 */

static inline void copy(Vert *d, const Vert *s)     /* field by field: a struct copy would call memcpy */
{
    d->x = s->x; d->y = s->y; d->z = s->z; d->u = s->u; d->v = s->v; d->k = s->k;
}

static inline s32 cfc2(int r)
{
    s32 v;
    switch (r) {
    case 24: __asm__ volatile("cfc2 %0, $24\n\tnop" : "=r"(v)); break;
    case 25: __asm__ volatile("cfc2 %0, $25\n\tnop" : "=r"(v)); break;
    default: __asm__ volatile("cfc2 %0, $26\n\tnop" : "=r"(v)); break;
    }
    return v;
}

/* 1 when the camera eye is above the floor plane y = 0. eye = -R^-1 t; R = D Q with Q orthonormal and only row 0
 * scaled (Camera_BuildView's horizontal aspect, 1.6 at 4:3), so eye_y = -(R01 t0 / s^2 + R11 t1 + R21 t2) with
 * s^2 = |row 0|^2. Multiplied by s^2 (> 0) and scaled down by 4096 to stay in 32 bits. */
__attribute__((section(".text.eye"))) int CE_HammEyeAboveFloor(void)
{
    s16 *m = G(s16, 0x8005E4D0);                        /* g_CameraView: m[3][3], pad, t[3] at +0x14 */
    s32 *t = (s32 *)(m + 10);
    s32 n0 = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
    s32 e = m[1] * t[0] + ((m[4] * t[1] + m[7] * t[2]) >> 12) * (n0 >> 12);
    return e < 0;
}

/* Distance of v from clip plane k (>= 0 inside): 0 near (z >= NEAR_Z), 1/2 left/right (|x| H <= GUARD_X z),
 * 3/4 top/bottom (|y| H <= GUARD_Y z). */
static __attribute__((noinline, section(".text.low"))) s32 dist(const Vert *v, int k, s32 h)
{
    s32 c;
    if (!k)
        return v->z - NEAR_Z;
    c = k > 2 ? v->y : v->x;
    if (!(k & 1))
        c = -c;
    return h * c + (k > 2 ? GUARD_Y : GUARD_X) * v->z;
}

/* Trivial reject: all four corners outside one plane (behind the near plane, or wholly off one side of the guard band,
 * such as the tiles under the camera). Measured 2026-11-19: clipping those away cost ~10k ticks a frame on ordinary
 * shots. */
static __attribute__((noinline, section(".text.far"))) int outside(const Vert *a, s32 h)
{
    int k;
    for (k = 0; k < 5; k++)
        if ((dist(&a[0], k, h) & dist(&a[1], k, h) & dist(&a[2], k, h) & dist(&a[3], k, h)) < 0)   /* all signs set */
            return 1;
    return 0;
}

/* Sutherland-Hodgman against plane k; returns the new count. */
static __attribute__((noinline)) int clip(const Vert *in, int n, Vert *out, int k, s32 h)
{
    int i, m = 0;
    for (i = 0; i < n; i++) {
        const Vert *a = &in[i], *b = &in[i + 1 == n ? 0 : i + 1];
        s32 da = dist(a, k, h), db = dist(b, k, h);
        if (da >= 0)
            copy(&out[m++], a);
        if ((da >= 0) != (db >= 0)) {
            /* t = da / (da - db) in 1/4096 (|da| <= |den|; |d| < 2^24 for this stage's extents) */
            s32 den = da - db, q;
            Vert *o = &out[m++];
            q = den > 0x3FFFF || den < -0x3FFFF ? (da << 6) / (den >> 6) : (da << 12) / den;
            o->x = a->x + (((b->x - a->x) * q) >> 12);
            o->y = a->y + (((b->y - a->y) * q) >> 12);
            o->z = a->z + (((b->z - a->z) * q) >> 12);
            o->u = a->u + (((b->u - a->u) * q) >> 12);
            o->v = a->v + (((b->v - a->v) * q) >> 12);
            o->k = -1;
        }
    }
    return m;
}

/* CE_HammFloorOffPicture: quick skip on BAG1's own GTE results, before any transform: all four corners in front of the camera (SZ > 0; below
 * H/2 the divide saturates but keeps the direction) and all beyond the same picture edge. Called by the glue before
 * CE_HammFloorNear. Most tiles that reached CE_HammFloorNear on ordinary shots are the ones at the camera's feet, below the picture (measured 2026-11-19:
 * 19..27 calls a frame). */
__attribute__((noinline, section(".text.pre"))) int CE_HammFloorOffPicture(const u32 *cur, const u32 *prev)
{
    const u32 *c[4] = { cur, cur + 1, prev, prev + 1 };
    int i, code = 15;
    for (i = 0; i < 4; i++) {
        s32 sx = (s16)*c[i], sy = (s32)*c[i] >> 16;
        if (!c[i][0x2A])                                /* SZ 0: behind the camera, no screen point */
            return 0;
        code &= (sx < 0) | (sx >= 512) << 1 | (sy < 0) << 2 | (sy >= 240) << 3;
    }
    return code;
}

/* Tile corners in polygon order: x step, row (0 current, 1 previous), offset of the corner's texture coordinate in
 * the tile's packet (its screen point is row[x] in BAG1's scratch rows). Kept with the eye test (the other blocks are full). */
static const u8 order[4][3] __attribute__((section(".rodata.eye"))) =
    { { 0, 0, 0x0C }, { 1, 0, 0x14 }, { 1, 1, 0x24 }, { 0, 1, 0x1C } };

/* pkt: the tile's prebuilt POLY_FT4 (uv0 +0x0C cur i, uv1 +0x14 cur i+1, uv2 +0x1C prev i, uv3 +0x24 prev i+1;
 * CLUT +0x0E, texture page +0x16, ordering-table depth +0x1E); zcur: the current row's z (BAG1 fp); col: i;
 * rgb: the column's depth-cued colour (scratch 1F800000 + 4i, as BAG1 801E1B50); cur / prev: corner i's screen point
 * in BAG1's current / previous scratch row (RTPT, 801E1828). A corner that the clip planes leave unchanged and that
 * lies beyond H/2 takes that exact GTE point, so the tile meets its BAG1-drawn neighbours without a crack. */
void CE_HammFloorNear(u8 *pkt, s32 zcur, s32 col, u16 *rgb, u32 *cur, u32 *prev)
{
    s16 *m = G(s16, 0x8005E4D0);                        /* g_CameraView */
    s32 *t = (s32 *)(m + 10);
    Vert va[MAXV], vb[MAXV], *a = va, *b = vb;
    s32 h = cfc2(26) & 0xFFFF, ofx = cfc2(24) >> 16, ofy = cfc2(25) >> 16;
    s32 x0 = GRID0 + STEP * col, zs[2] = { zcur, zcur - STEP }, xs[2] = { x0, x0 + STEP };
    u32 *rows[2] = { cur, prev };
    int i, n = 4, k;
    u32 **prim_next, *p, *limit, *ot;
    u32 head;

    for (i = 0; i < 4; i++) {
        s32 x = xs[order[i][0]], z = zs[order[i][1]];
        Vert *v = &a[i];
        v->x = ((m[0] * x + m[2] * z) >> 12) + t[0];
        v->y = ((m[3] * x + m[5] * z) >> 12) + t[1];
        v->z = ((m[6] * x + m[8] * z) >> 12) + t[2];
        v->u = pkt[order[i][2]];
        v->v = pkt[order[i][2] + 1];
        v->k = i;
    }
    if (outside(a, h))
        return;
    for (k = 0; k < 5 && n >= 3; k++) {
        n = clip(a, n, b, k, h);
        { Vert *s = a; a = b; b = s; }
    }
    if (n < 3)                                          /* also keeps 8 * (n - 2) below non-negative */
        return;
    prim_next = G(u32 *, 0x80052E10);                   /* g_PrimNext */
    limit = (u32 *)((u8 *)G(u8, 0x80080BA8) + PRIM_SIZE + (*G(s32, 0x8005E7C8) ? PRIM_SIZE : 0));
    if (*prim_next + 8 * (n - 2) > limit)
        return;
    ot = (u32 *)(*G(u8 *, 0x8006EE88) + 0x3FFC - *(u16 *)(pkt + 0x1E) * 4);
    for (i = 0; i < n; i++) {                           /* screen point and texture coordinate, packed */
        if (a[i].k >= 0 && a[i].z > h >> 1) {
            a[i].x = rows[order[a[i].k][1]][order[a[i].k][0]];
        } else {
            s32 sx = a[i].x * h / a[i].z, sy = a[i].y * h / a[i].z;
            sx = ofx + (sx > CLAMP_X ? CLAMP_X : sx < -CLAMP_X ? -CLAMP_X : sx);
            sy = ofy + (sy > CLAMP_Y ? CLAMP_Y : sy < -CLAMP_Y ? -CLAMP_Y : sy);
            a[i].x = (sx & 0xFFFF) | sy << 16;
        }
        a[i].u = (a[i].u & 0xFF) | (a[i].v & 0xFF) << 8;
    }
    head = (u32)rgb[0] | (u32)(rgb[1] & 0xFF) << 16 | (u32)(pkt[7] & ~0x08) << 24;   /* FT4 code -> FT3 */
    for (i = 1; i + 1 < n; i++) {
        p = *prim_next;
        *prim_next = p + 8;
        p[1] = head;
        p[2] = a[0].x;     p[3] = a[0].u | (u32)*(u16 *)(pkt + 0x0E) << 16;
        p[4] = a[i].x;     p[5] = a[i].u | (u32)*(u16 *)(pkt + 0x16) << 16;
        p[6] = a[i + 1].x; p[7] = a[i + 1].u;
        p[0] = 7 << 24 | (*ot & 0xFFFFFF);
        *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    }
}
