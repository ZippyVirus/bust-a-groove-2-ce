/* bag1_floor.c -- NEW CE CODE (2026-11-27), not original game logic: the floor clipper shared by every BAG1 port.
 *
 * User (2026-11-27): "Fix what's not covered" -- among it, the black wedge at the bottom of the picture on Heat (1G)'s
 * stage when a camera sits just above the floor (eye y 29..263): BAG1's floor routine (BAG1_STAGE_DRAW.md; identical
 * in Hamm's, Gas-O's, Heat (1G)'s, Kelly (1G)'s and Capoeira (1G)'s stages apart from the grid origin and tile pitch)
 * keeps a tile only when ONE corner's depth (SZ / 4) lies in 96..4191, so the tiles nearest a low camera are dropped
 * whole, row by row. This is Hamm's 2026-11-19 clipper (decomp/hamm/hamm_floor.c, retired the same day as a Hamm-only
 * copy) made generic and placed ONCE in the Game Flow Extension: every port's floor routine calls it through the
 * extension's entry table (decomp/ports/bag1_floor_glue.S is the entry; Floor_Hook below installs the calls):
 *  - a tile all four of whose corners are in BAG1's window goes on to BAG1's own x test and packet (unchanged);
 *  - any other tile (not wholly behind the camera or beyond the far limit, not wholly off one picture edge) is put in
 *    view space, clipped against a near plane at z = 4 and a 960 x 464 guard band, projected (corners left whole beyond
 *    H/2 keep BAG1's GTE point, so no cracks against BAG1-drawn tiles), clamped to the GPU's limits and queued as
 *    POLY_FT3 fans with the tile's own colour, texture page, CLUT, texture coordinates and ordering-table entry.
 * With the eye below the floor BAG1's own stub (eye y 8005E53C < 0) still skips the whole floor first.
 * Floor_Grid0 / Floor_Step: the calling routine's grid origin and tile pitch, read by the glue from its own code.
 * Executable globals by name (tools/game_flow_extension.py EXT_GLOBALS). */
#include "../game_flow/extension/gfx_layout.h"

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern s16 Floor_View[];       /* g_CameraView 8005E4D0: m[3][3], pad, t[3] at +0x14 */
extern u32 *Floor_PrimNext;    /* g_PrimNext 80052E10 */
extern u8 Floor_PrimBuffer[];  /* the primitive buffers 80080BA8, two halves of PRIM_SIZE */
extern s32 Floor_Parity;       /* g_FrameParity 8005E7C8 */
extern u8 *Floor_OT;           /* g_OrderingTable 8006EE88 */
extern u32 g_StagePreDraw[];    /* exe 80052F44 per stage kind; [0] = 801DB6B8 while a BAG1 port's stage is loaded */
extern void FlushCache(void);  /* exe 8004B60C */
s32 Floor_Grid0 = 0, Floor_Step = 0, Floor_Variant = 0;     /* set by the glue before each call (variant 0, 1, 2) */

/* The BAG1 floor routines of the ported stages (all at stage base 801DB1B8; tools/port_floor.py proves from the build's
 * prelink BUST2.BIN that these are every such routine on the disc), with BAG1's depth-test instruction at routine +
 * 0x14C and the glue entry it becomes (variants in bag1_floor_glue.S): Hamm, Gas-O, Heat (1G), Kelly (1G), Capoeira
 * (1G) (`lw v0, 0x150(t0)`); Shorty (1G) / Columbo (1G) (`lw v0, 0x150(a3)`); Kitty-N (1G) (`lw v0, 0x130(t0)`).
 * Studio keeps BAG1's bytes; the hook is written into the LOADED overlay by Floor_Hook, because the stage overlays are
 * also drawn in modes that do not load the extension (Dance View), where BAG1's own test must stay. */
#define BAG1_PORT_PREDRAW 0x801DB6B8u
#define FLOOR_SITE        0x14C
#define JAL(n)            (0x0C000000u | ((GFX_ENTRY(n) >> 2) & 0x3FFFFFFu))
static const u32 floor_at[][3] = {
    { 0x801E1928u, 0x8D020150u, JAL(GFX_E_FLOOR) },     /* Hamm (row 49) */
    { 0x801E1A7Cu, 0x8D020150u, JAL(GFX_E_FLOOR) },     /* Gas-O (row 210) */
    { 0x801E2984u, 0x8D020150u, JAL(GFX_E_FLOOR) },     /* Heat (1G) (row 230) */
    { 0x801E1A1Cu, 0x8D020150u, JAL(GFX_E_FLOOR) },     /* Kelly (1G) (row 591) */
    { 0x801E27E8u, 0x8D020150u, JAL(GFX_E_FLOOR) },     /* Capoeira (1G) (row 623) */
    { 0x801E1AE8u, 0x8CE20150u, JAL(GFX_E_FLOOR_B) },   /* Shorty (1G) / Columbo (1G) (row 599) */
    { 0x801E19E8u, 0x8D020130u, JAL(GFX_E_FLOOR_C) },   /* Kitty-N (1G) (row 615) */
};

/* Every displayed match frame (Gfx_Frame): on a ported stage, each listed address that holds BAG1's floor routine
 * untouched (prologue `sw ra, 0x44(sp)`, grid origin `addiu a1, zero, imm`, pitch `addiu a1, a1, imm`, the depth test
 * and its `nop`) gets the call; the instruction cache is flushed once after. A stage load or a Retry brings BAG1's
 * bytes back and the next frame hooks again. */
void Floor_Hook(void)
{
    unsigned i, done = 0;
    if (g_StagePreDraw[0] != BAG1_PORT_PREDRAW)
        return;
    for (i = 0; i < sizeof floor_at / sizeof floor_at[0]; i++) {
        volatile u32 *r = (volatile u32 *)floor_at[i][0];
        if (r[FLOOR_SITE / 4] == floor_at[i][1] && r[FLOOR_SITE / 4 + 1] == 0 && r[3] == 0xAFBF0044u &&
            r[0x5C / 4] >> 16 == 0x2405u && r[0x6C / 4] >> 16 == 0x24A5u) {
            r[FLOOR_SITE / 4] = floor_at[i][2];
            done = 1;
        }
    }
    if (done)
        FlushCache();
}

#define NEAR_Z     4
#define GUARD_X    480
#define GUARD_Y    232
#define CLAMP_X    500
#define CLAMP_Y    250
#define MAXV       9
#define PRIM_SIZE  0x4B80

typedef struct { s32 x, y, z, u, v, k; } Vert;

static inline void copy(Vert *d, const Vert *s)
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

/* Distance of v from clip plane k (>= 0 inside): 0 near (z >= NEAR_Z), 1/2 left/right (|x| H <= GUARD_X z),
 * 3/4 top/bottom (|y| H <= GUARD_Y z). */
static __attribute__((noinline)) s32 dist(const Vert *v, int k, s32 h)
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
static __attribute__((noinline)) int outside(const Vert *a, s32 h)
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

/* Floor_OffPicture: quick skip on BAG1's own GTE results, before any transform: all four corners in front of the camera (SZ > 0; below
 * H/2 the divide saturates but keeps the direction) and all beyond the same picture edge. Called by the glue before
 * Floor_Near. Most tiles that reached Floor_Near on ordinary shots are the ones at the camera's feet, below the picture (measured 2026-11-19:
 * 19..27 calls a frame). */
__attribute__((noinline)) int Floor_OffPicture(const u32 *cur, const u32 *prev)
{
    const u32 *c[4] = { cur, cur + 1, prev, prev + 1 };
    int i, code = 15;
    for (i = 0; i < 4; i++) {
        s32 sx = (s16)*c[i], sy = (s32)*c[i] >> 16;
        if (!c[i][Floor_Variant == 2 ? 0x26 : 0x2A])    /* SZ 0: behind the camera, no screen point */
            return 0;
        code &= (sx < 0) | (sx >= 512) << 1 | (sy < 0) << 2 | (sy >= 240) << 3;
    }
    return code;
}

/* Tile corners in polygon order: x step, row (0 current, 1 previous), offset of the corner's texture coordinate in
 * the tile's packet (its screen point is row[x] in BAG1's scratch rows). */
static const u8 order[4][3] =
    { { 0, 0, 0x0C }, { 1, 0, 0x14 }, { 1, 1, 0x24 }, { 0, 1, 0x1C } };

/* pkt: the tile's prebuilt POLY_FT4 (uv0 +0x0C cur i, uv1 +0x14 cur i+1, uv2 +0x1C prev i, uv3 +0x24 prev i+1;
 * CLUT +0x0E, texture page +0x16, ordering-table depth +0x1E); zcur: the current row's z (BAG1 fp); col: i;
 * rgb: the column's depth-cued colour (scratch 1F800000 + 4i, as BAG1 801E1B50); cur / prev: corner i's screen point
 * in BAG1's current / previous scratch row (RTPT, 801E1828). A corner that the clip planes leave unchanged and that
 * lies beyond H/2 takes that exact GTE point, so the tile meets its BAG1-drawn neighbours without a crack. */
void Floor_Near(u8 *pkt, s32 zcur, s32 col, u16 *rgb, u32 *cur, u32 *prev)
{
    s16 *m = Floor_View;                                /* g_CameraView */
    s32 *t = (s32 *)(m + 10);
    Vert va[MAXV], vb[MAXV], *a = va, *b = vb;
    s32 h = cfc2(26) & 0xFFFF, ofx = cfc2(24) >> 16, ofy = cfc2(25) >> 16;
    s32 step = Floor_Step, x0 = Floor_Grid0 + step * col, zs[2] = { zcur, zcur - step }, xs[2] = { x0, x0 + step };
    u32 *rows[2] = { cur, prev };
    int i, n = 4, k;
    u32 **prim_next, *p, *limit, *ot;
    u32 head;

    if (Floor_Variant == 2 && !*(u16 *)(pkt + 0x1E))   /* Kitty-N (1G): no tile here (BAG1 801E1BE0) */
        return;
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
    if (outside(a, h))          /* sound before clipping: each plane distance is linear in the view-space point */
        return;
    for (k = 0; k < 5 && n >= 3; k++) {
        n = clip(a, n, b, k, h);
        { Vert *s = a; a = b; b = s; }
    }
    if (n < 3)                                          /* also keeps 8 * (n - 2) below non-negative */
        return;
    prim_next = &Floor_PrimNext;                        /* g_PrimNext */
    limit = (u32 *)(Floor_PrimBuffer + PRIM_SIZE + (Floor_Parity ? PRIM_SIZE : 0));
    if (*prim_next + 8 * (n - 2) > limit)
        return;
    /* variant 1 (Shorty (1G)) links every tile at the table's far end; the others at the packet's depth */
    ot = (u32 *)(Floor_OT + 0x3FFC - (Floor_Variant == 1 ? 0 : *(u16 *)(pkt + 0x1E) * 4));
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
