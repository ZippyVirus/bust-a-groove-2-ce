/* near_clip.c -- NEW CE CODE (2026-11-18), not original game logic.
 *
 * WIDESCREEN only: redraw the stage polygons the PS1 cannot draw, clipped in 3D. First user: BAG2 Heat's stage
 * (stage id 0, BUST2.BIN entry 234), from that stage's post-draw callback (CE_HeatClip_Post, installed after the
 * overlay's own bytes by tools/heat_near_clip.py). Design after the unfinished Shorty tunnel clipper of 2026-11-17
 * (C:/workspace/ws-shorty-20261116 tools/stage_speed/tunnel_clip.c, uncommitted), generalised to flat-textured types
 * and projecting through the GTE instead of a software divide.
 *
 * Why (notes/ws_heat_strike_20261118/HANDOFF.md): retail never clips polygons. Near the camera a stage polygon's corner
 * projects beyond the GTE's +-1024 screen range (the corner is clamped: drawn in the wrong place) or a triangle spans
 * more than 1023 x 511 pixels (the GPU drops it). At 4:3 that was mostly outside the picture; the wider view shows it
 * in the edge bands (Heat's stage: girders, objects 25/26/33, and floor quads, object 0, at the bottom corners).
 *
 * What it does, after Exe_FrameUpdateB has queued every stage object, with WIDESCREEN on:
 *   for every root stage object drawn this frame whose node is a mesh (type 1) made only of the textured types 10/11
 *   (FT3/FT4) and 26/27 (GT3/GT4), without seam copy-in vertices, walk its packets for this display buffer
 *   (node->ot[g_DisplayBuffer]: count[10] FT3, count[11] FT4, count[26] GT3, count[27] GT4 packets, in type order,
 *   record k <-> packet k; every packet's tag length is checked), unless the mesh's bounding box shows that nothing of
 *   it can need this (box_quiet: in front of the camera and small enough for the GPU, or off the picture). A packet is
 *   a candidate when a corner sits at the GTE clamp (x or y exactly -1024 or 1023) or one of its GPU triangles (0,1,2
 *   and, for a quad, 1,2,3) spans >= 1024 x or >= 512 y pixels. Every vertex of such a mesh (at most MAXVERTS) is
 *   transformed once with node->screen (RTPS: MAC1..3 = the view position, SXY = the screen point the renderer's RTPS
 *   stored); a packet whose stored corners differ from these was not written (so not linked) this frame and is left
 *   alone. Redrawing: the polygon is dropped when
 *   every corner is outside one clip
 *   plane (near plane z > H/2, guard band of screen x -240..752, y -120..360), else clipped against the planes it
 *   crosses (Sutherland-Hodgman, texture coordinates and colours interpolated), projected by RTPS with an identity
 *   rotation and zero translation (an unclipped corner lands on exactly the pixel the renderer computed), dropped
 *   when it faces away (the renderers' NCLIP rule) and queued as a fan of FT3/GT3 packets linked right after the
 *   original; the original is made one the GPU drops (its corners 1 and 2 set 2047 lines apart).
 * Frame time: no further object is started once the frame is FRAME_LIMIT ticks old (see there).
 * The guard band is 992 x 480 pixels, so every piece fits the GPU without splitting. A packet the renderer did not
 * link this frame (back face, mesh off the picture) is not in the ordering table: what is linked after it is not drawn
 * either. Nothing is queued when this frame's half of the packet buffer (g_PrimNext, 0x4B80 bytes) is short, or when a
 * view position exceeds what RTPS takes (|x|, |y|, z > 0x7FFF): that polygon stays retail. The GTE rotation and
 * translation are restored on return. Clip buffers use the scratchpad's first 768 bytes, which every mesh draw
 * overwrites anyway. Everything else (other stages, WIDESCREEN off) is unchanged.
 *
 * Addresses are Studio (pre-relink) addresses. Every executable global is reached through its own lui/addiu or lui/load
 * pair so the build's relinker can move it. Only .text is installed: no initialised data, no library calls.
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;

/* address of a global as one lui/addiu pair the relinker can see */
#define G(type, a) ({ type *p_; __asm__("lui %0, %%hi(" #a ")\n\taddiu %0, %0, %%lo(" #a ")" : "=r"(p_)); p_; })
/* a byte global read as one lui/lbu pair (the form the save-block relink recognises); nop for the load delay */
#define LBU(a) ({ u32 v_; __asm__ volatile("lui %0, %%hi(" #a ")\n\tlbu %0, %%lo(" #a ")(%0)\n\tnop" : "=r"(v_)); v_; })

#define GUARD_X     496         /* screen x OFX - 496 .. OFX + 496 = -240..752 */
#define GUARD_Y     240         /* screen y OFY - 240 .. OFY + 240 = -120..360 */
#define MAXV        12          /* 4 corners + 5 planes for a flat quad; clip() stops adding at this many */
#define PRIM_SIZE   0x4B80
#define SCRATCH     0x1F800000  /* two clip buffers of MAXV vertices */
#define MAXVERTS    96          /* vertices cached per mesh (Heat's walked meshes have 16..62); larger: left alone */
/* Frame-time guard. Game_Main stores the frame's start time (root counter 2, sysclk/8, Timer_Get32 800227EC) at
 * 8005E68C; 30 fps allows 141,500 ticks. Measured on Heat's stage (accurate CPU, frame_phases.py): this hook runs
 * 25-37k ticks into the frame and the rest of the frame takes up to 82,000 more. The clipper starts no further object
 * past FRAME_LIMIT, so a frame that is already heavy keeps its 30 fps and shows retail's picture for the objects left.
 * 48,000 (user, 2026-11-18: "Tighten the guard"): on the same 1,000 frames replayed per setting (paired_guard.py),
 * 56,000 added 5 slow frames over no clipper (7 vs 2), 48,000 none (2), at +2.3k ticks a frame on average. */
#define FRAME_LIMIT 48000
#define TIMER_GET32 0x800227EC

typedef struct { s32 x, y, z, u, v, r, g, b; } Vert;    /* view space, texture coordinates, colour */

/* Distance of v from clip plane k (>= 0 inside): 0 near, 1/2 left/right, 3/4 top/bottom. */
static __attribute__((noinline)) s32 plane(const Vert *v, int k, s32 h)
{
    switch (k) {
    case 0: return v->z - (h >> 1) - 1;
    case 1: return h * v->x + GUARD_X * v->z;
    case 2: return GUARD_X * v->z - h * v->x;
    case 3: return h * v->y + GUARD_Y * v->z;
    default: return GUARD_Y * v->z - h * v->y;
    }
}

/* One Sutherland-Hodgman pass: in[n] -> out, returns the new count. */
static __attribute__((noinline)) int clip(const Vert *in, int n, Vert *out, int k, s32 h)
{
    int i, c, m = 0;
    s32 db = plane(&in[0], k, h);
    for (i = 0; i < n && m < MAXV - 1; i++) {          /* a twisted quad can cross a plane more than twice: cap */
        const Vert *a = &in[i], *b = &in[i + 1 == n ? 0 : i + 1];
        s32 da = db;
        db = plane(b, k, h);
        if (da >= 0) {
            for (c = 0; c < 8; c++)
                (&out[m].x)[c] = (&a->x)[c];
            m++;
        }
        if ((da < 0) != (db < 0)) {
            /* t = da / (da - db) in 16-bit fixed point, from operands shifted below 2^16 */
            u32 num = da < 0 ? -da : da, den = num + (u32)(db < 0 ? -db : db), t;
            const s32 *pa = &a->x, *pb = &b->x;
            s32 *po = &out[m].x;
            while (den >= 0x10000) {
                den >>= 1;
                num >>= 1;
            }
            t = den ? (num << 16) / den : 0;
            for (c = 0; c < 8; c++)
                po[c] = pa[c] + (s32)(((s64)(pb[c] - pa[c]) * (s32)t) >> 16);
            m++;
        }
    }
    return m;
}

/* Planes (bits 0..4, as plane()) that v is outside of; plane()'s terms computed once. */
static __attribute__((noinline)) u32 outcode(const Vert *v, s32 h)
{
    s32 hx = h * v->x, hy = h * v->y, gx = GUARD_X * v->z, gy = GUARD_Y * v->z;
    return (v->z - (h >> 1) - 1 < 0) | (hx + gx < 0) << 1 | (gx - hx < 0) << 2 | (hy + gy < 0) << 3 |
           (gy - hy < 0) << 4;
}

/* GTE rotation and translation (control registers 0..7) from m, or into m when save. */
static __attribute__((noinline)) void gte_rt(u32 *m, int save)
{
    if (save)
        __asm__ volatile("cfc2 $8, $0\n\tcfc2 $9, $1\n\tcfc2 $10, $2\n\tcfc2 $11, $3\n\tcfc2 $12, $4\n\t"
                         "cfc2 $13, $5\n\tcfc2 $14, $6\n\tcfc2 $15, $7\n\tnop\n\t"
                         "sw $8, 0(%0)\n\tsw $9, 4(%0)\n\tsw $10, 8(%0)\n\tsw $11, 12(%0)\n\tsw $12, 16(%0)\n\t"
                         "sw $13, 20(%0)\n\tsw $14, 24(%0)\n\tsw $15, 28(%0)"
                         : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    else
        __asm__ volatile("lw $8, 0(%0)\n\tlw $9, 4(%0)\n\tlw $10, 8(%0)\n\tlw $11, 12(%0)\n\tlw $12, 16(%0)\n\t"
                         "lw $13, 20(%0)\n\tlw $14, 24(%0)\n\tlw $15, 28(%0)\n\tnop\n\t"
                         "ctc2 $8, $0\n\tctc2 $9, $1\n\tctc2 $10, $2\n\tctc2 $11, $3\n\tctc2 $12, $4\n\t"
                         "ctc2 $13, $5\n\tctc2 $14, $6\n\tctc2 $15, $7\n\tnop\n\tnop"
                         : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

/* GTE rotation = identity (0x1000 on the diagonal), translation = 0: RTPS then projects a view-space point. */
static __attribute__((noinline)) void gte_identity(void)
{
    __asm__ volatile("li $8, 0x1000\n\tctc2 $8, $0\n\tctc2 $0, $1\n\tctc2 $8, $2\n\tctc2 $0, $3\n\tctc2 $8, $4\n\t"
                     "ctc2 $0, $5\n\tctc2 $0, $6\n\tctc2 $0, $7\n\tnop\n\tnop" : : : "$8");
}

/* RTPS of the point (x, y, z) as loaded: out[0..2] = MAC1..3 (sf = 1), the return value = SXY2. */
static __attribute__((noinline)) u32 rtps(s32 *out, u32 xy, u32 z)
{
    s32 x, y, w;
    u32 sxy;
    __asm__ volatile(
        "mtc2  %4, $0\n\t"
        "mtc2  %5, $1\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4A180001\n\t"            /* RTPS */
        "mfc2  %0, $25\n\t"
        "mfc2  %1, $26\n\t"
        "mfc2  %2, $27\n\t"
        "mfc2  %3, $14\n\t"
        "nop"
        : "=r"(x), "=r"(y), "=r"(w), "=r"(sxy) : "r"(xy), "r"(z) : "memory");
    out[0] = x;
    out[1] = y;
    out[2] = w;
    return sxy;
}

/* Queue the projected polygon poly/xy[n] as a fan of triangles linked right after pkt; returns the next free word.
 * flat: FT3 packets (8 words: tag, colour+code, xy0, uv0+clut, xy1, uv1+tpage, xy2, uv2), else GT3 (10 words). */
static __attribute__((noinline)) u32 *emit(const Vert *poly, const u32 *xy, int n, u32 *pkt, int flat, u32 *p)
{
    u32 code = (pkt[1] >> 24) & ~8u, clut = pkt[3] & 0xFFFF0000, tpage = pkt[flat ? 5 : 6] & 0xFFFF0000, *prev = pkt;
    u32 step = flat ? 8 : 10;
    int i, j;
    for (i = 1; i + 1 < n; i++, p += step) {
        u32 *q = p + 1;
        p[0] = (step - 1) << 24 | (prev[0] & 0xFFFFFF);  /* link after the previous packet */
        prev[0] = (prev[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
        prev = p;
        if (flat)
            *q++ = code << 24 | (pkt[1] & 0xFFFFFF);
        for (j = 0; j < 3; j++) {
            int c = j ? i + j - 1 : 0;
            const Vert *v = &poly[c];
            if (!flat)
                *q++ = (j ? 0 : code << 24) | v->r | v->g << 8 | v->b << 16;
            *q++ = xy[c];
            *q++ = v->u | v->v << 8 | (j == 0 ? clut : j == 1 ? tpage : 0);
        }
    }
    return p;
}

/* Redraw one polygon from its corners (cycle order, in the first scratch buffer) or leave it; returns 1 when the
 * original packet must go. The GTE holds the identity rotation (gte_identity). */
static __attribute__((noinline)) int redraw(int n, u32 *pkt, int flat, s32 h, u32 **next, u32 *limit)
{
    Vert *poly = (Vert *)SCRATCH, *other = poly + MAXV, *t;
    u32 xy[MAXV], all = 0x1F, any = 0;
    s32 area = 0, mac[3];
    int k, i;
    for (i = 0; i < n; i++) {
        u32 o = outcode(&poly[i], h);
        all &= o;
        any |= o;
    }
    if (all)
        return 1;                                       /* wholly outside one plane: nothing of it can show */
    for (k = 0; k < 5 && n; k++)
        if (any >> k & 1) {
            n = clip(poly, n, other, k, h);
            t = poly; poly = other; other = t;
        }
    for (i = 0; i < n; i++) {
        if ((u32)(poly[i].x + 0x7FFF) > 0xFFFE || (u32)(poly[i].y + 0x7FFF) > 0xFFFE || poly[i].z > 0x7FFF)
            return 0;                                   /* beyond what RTPS takes: keep retail */
        xy[i] = rtps(mac, (poly[i].x & 0xFFFF) | poly[i].y << 16, poly[i].z);
    }
    for (i = 0; i < n; i++) {
        u32 a = xy[i], b = xy[i + 1 == n ? 0 : i + 1];
        area += (s16)a * ((s32)b >> 16) - (s16)b * ((s32)a >> 16);
    }
    if (n < 3 || area <= 0)
        return 1;                                       /* nothing in front of the camera, or it faces away */
    if (*next + (flat ? 8 : 10) * (n - 2) > limit)
        return 0;                                       /* no room: keep retail */
    *next = emit(poly, xy, n, pkt, flat, *next);
    return 1;
}

/* 1 when no packet of the mesh can need a redraw, from its bounding box (mesh +0xF0 min, +0xF8 max; node->screen
 * loaded): every corner is in front of the near plane with room (view z > H/2 + 16) and projects without clamping,
 * and the corners' screen rectangle is either small enough for the GPU (under 1000 x 490: a projected box contains
 * the projection of everything inside it when it lies wholly in front of the camera, and retail boxes are at most one
 * unit short of the vertices) or wholly off the picture by more than 16 pixels (CE_MeshBoxCull draws nothing of it). */
static __attribute__((noinline)) int box_quiet(const u8 *mesh, s32 h)
{
    const s16 *lo = (const s16 *)(mesh + 0xF0), *hi = (const s16 *)(mesh + 0xF8);
    s32 x0 = 0x7FFF, x1 = -0x8000, y0 = 0x7FFF, y1 = -0x8000, mac[3];
    int k;
    for (k = 0; k < 8; k++) {
        u32 p = rtps(mac, (u16)(k & 1 ? hi[0] : lo[0]) | (u32)(u16)(k & 2 ? hi[1] : lo[1]) << 16,
                     (u16)(k & 4 ? hi[2] : lo[2]));
        s32 sx = (s16)p, sy = (s32)p >> 16;
        if (mac[2] <= (h >> 1) + 16 || (u32)(sx + 1000) > 2000 || (u32)(sy + 1000) > 2000)
            return 0;
        if (sx < x0) x0 = sx;
        if (sx > x1) x1 = sx;
        if (sy < y0) y0 = sy;
        if (sy > y1) y1 = sy;
    }
    return (x1 - x0 < 1000 && y1 - y0 < 490) || x1 < -16 || x0 >= 528 || y1 < -16 || y0 >= 256;
}

/* 1 when the GPU drops the triangle (spans >= 1024 columns or >= 512 lines). */
static int drops(u32 a, u32 b, u32 c)
{
    s32 xa = (s16)a, xb = (s16)b, xc = (s16)c, ya = (s32)a >> 16, yb = (s32)b >> 16, yc = (s32)c >> 16;
    s32 x0 = xa < xb ? xa : xb, x1 = xa < xb ? xb : xa, y0 = ya < yb ? ya : yb, y1 = ya < yb ? yb : ya;
    if (xc < x0) x0 = xc; else if (xc > x1) x1 = xc;
    if (yc < y0) y0 = yc; else if (yc > y1) y1 = yc;
    return x1 - x0 >= 1024 || y1 - y0 >= 512;
}

/* 1 when a screen point sits at the GTE's clamp. */
static int clamped(u32 p)
{
    return (u32)((s16)p + 1023) > 2045 || (u32)(((s32)p >> 16) + 1023) > 2045;
}

/* One stage object's packets in this buffer's block. */
/* One mesh's walk state. */
typedef struct {
    u32 *pkt, *next, *limit;
    s32 (*cache)[4];                                    /* per mesh vertex: view x, y, z (MAC1..3) and SXY */
    u32 nverts;
    s32 h;
} Walk;

/* Index byte shift of packet corner c: triangles (10, 26) bytes 1, 2, 3; quads (11, 27) bytes 3, 0, 2, 1. */
#define SHIFT(quad, c) ((quad) ? ((c) == 0 ? 24 : (c) == 1 ? 0 : (c) == 2 ? 16 : 8) : 8 * ((c) + 1))
/* Polygon cycle slot of packet corner c: quads 0, 1, 3, 2. */
#define SLOT(quad, c) ((quad) && (c) >= 2 ? 5 - (c) : (c))

/* The packets of one primitive type (count of them from w->pkt), specialised per type by the constant arguments;
 * returns 1 when a tag does not have the expected length (the walk stops). */
static __attribute__((always_inline)) inline int packets(Walk *w, const u8 *mesh, int count, const int quad,
                                                         const int flat, const int stride)
{
    const int nv = 3 + quad, per = flat ? 2 : 3;
    const u32 words = flat ? 1 + 2 * nv : 3 * nv;      /* packet words after the tag: FT3 7, FT4 9, GT3 9, GT4 12 */
    const u8 *rec = *(u8 *const *)(mesh + 0x14 + 4 * (flat ? 10 + quad : 26 + quad));
    s32 (*cache)[4] = w->cache;
    u32 *pkt = w->pkt, n = w->nverts;
    int k, c;
    for (k = 0; k < count; k++, pkt += words + 1, rec += stride) {
        u32 idx = *(const u32 *)rec, *xy = pkt + 2, vi[4];
        s32 x0, x1, y0, y1, x, y;
        if ((*pkt >> 24) != words) {
            w->pkt = pkt;
            return 1;                                   /* not the layout this was written for: stop */
        }
        /* written this frame? (the renderer stores exactly the cached SXY; else not linked: leave it) */
        vi[0] = idx >> SHIFT(quad, 0) & 0xFF;
        vi[1] = idx >> SHIFT(quad, 1) & 0xFF;
        vi[2] = idx >> SHIFT(quad, 2) & 0xFF;
        if (vi[0] >= n || vi[1] >= n || vi[2] >= n || (u32)cache[vi[0]][3] != xy[0] ||
            (u32)cache[vi[1]][3] != xy[per] || (u32)cache[vi[2]][3] != xy[2 * per])
            continue;
        if (quad) {
            vi[3] = idx >> SHIFT(quad, 3) & 0xFF;
            if (vi[3] >= n || (u32)cache[vi[3]][3] != xy[3 * per])
                continue;
        }
        /* quick test: the corners' rectangle */
        x0 = x1 = (s16)xy[0];
        y0 = y1 = (s32)xy[0] >> 16;
        for (c = 1; c < nv; c++) {
            x = (s16)xy[per * c];
            y = (s32)xy[per * c] >> 16;
            if (x < x0) x0 = x; else if (x > x1) x1 = x;
            if (y < y0) y0 = y; else if (y > y1) y1 = y;
        }
        if (x1 - x0 < 1024 && y1 - y0 < 512 && x0 > -1024 && x1 < 1023 && y0 > -1024 && y1 < 1023)
            continue;                                   /* no corner clamped, no triangle too large */
        if (!clamped(xy[0]) && !clamped(xy[per]) && !clamped(xy[2 * per]) && !(quad && clamped(xy[3 * per]))
            && !drops(xy[0], xy[per], xy[2 * per]) && !(quad && drops(xy[per], xy[2 * per], xy[3 * per])))
            continue;                                   /* drawn correctly by the GPU */
        for (c = 0; c < nv; c++) {                      /* the polygon in cycle order: view position, packet attributes */
            Vert *v = (Vert *)SCRATCH + SLOT(quad, c);
            s32 *q = cache[vi[c]];
            u32 col = flat ? pkt[1] : pkt[1 + 3 * c], uv = pkt[3 + per * c];
            v->x = q[0];
            v->y = q[1];
            v->z = q[2];
            v->u = uv & 0xFF;
            v->v = (uv >> 8) & 0xFF;
            v->r = col & 0xFF;
            v->g = (col >> 8) & 0xFF;
            v->b = (col >> 16) & 0xFF;
        }
        if (redraw(nv, pkt, flat, w->h, &w->next, w->limit)) {
            xy[per] = 0xFC000000;                       /* corner 1: y -1024 */
            xy[2 * per] = 0x03FF0000;                   /* corner 2: y 1023: the GPU drops the original */
        }
    }
    w->pkt = pkt;
    return 0;
}

static __attribute__((noinline, optimize("O2"))) u32 *object(u8 *obj, u32 *pkt, s32 h, u32 *next, u32 *limit)
{
    u8 *mesh = *(u8 **)(obj + 0x8C);
    s16 *count = (s16 *)(mesh + 0xAC), *verts = *(s16 **)(mesh + 4);
    s32 nverts = *(s32 *)(mesh + 0x94);
    s32 cache[MAXVERTS][4];
    Walk w;
    int k;
    for (k = 0; k < 32; k++)
        if (count[k] && k != 10 && k != 11 && k != 26 && k != 27)
            return next;                                /* another primitive type: leave the mesh alone */
    if (*(s32 *)(mesh + 0xA8) || (u32)nverts > MAXVERTS)
        return next;                                    /* seam copy-in vertices (not the mesh's own), or too many */
    gte_rt((u32 *)(obj + 0x6C), 0);                     /* node->screen */
    if (box_quiet(mesh, h))
        return next;                                    /* nothing of it near the camera or too large */
    for (k = 0; k < nverts; k++)                        /* each vertex once, as the renderer's RTPS saw it */
        cache[k][3] = rtps(cache[k], (u16)verts[4 * k] | (u32)verts[4 * k + 1] << 16, (u16)verts[4 * k + 2]);
    gte_identity();                                     /* from here RTPS projects view-space points */
    w.pkt = pkt;
    w.next = next;
    w.limit = limit;
    w.cache = cache;
    w.nverts = nverts;
    w.h = h;
    /* the packet blocks follow the type order: FT3 (10), FT4 (11), GT3 (26), GT4 (27) */
    if (packets(&w, mesh, count[10], 0, 1, 16) || packets(&w, mesh, count[11], 1, 1, 20) ||
        packets(&w, mesh, count[26], 0, 0, 24) || packets(&w, mesh, count[27], 1, 0, 32))
        return w.next;
    return w.next;
}

/* Every root stage object drawn this frame (WIDESCREEN on only). */
static __attribute__((noinline)) void CE_NearClip_Stage(void)
{
    u8 *stage = *G(u8 *, 0x8008A2C8);                   /* g_StageObject */
    u8 *obj, *vis;
    s32 h = *G(s32, 0x8006EE84);                        /* g_GeomScreenH: the GTE's H */
    s32 par = *G(s32, 0x8005E7C8);                      /* g_FrameParity */
    s32 buf = *G(s32, 0x8006EE90);                      /* g_DisplayBuffer: the node packet block in use */
    u32 **prim_next = G(u32 *, 0x80052E10);             /* g_PrimNext */
    u32 *next = *prim_next;
    u32 *limit = (u32 *)((u8 *)G(u8, 0x80080BA8) + PRIM_SIZE + (par ? PRIM_SIZE : 0));
    u32 saved[8];
    int i;

    /* WIDESCREEN = bit 7 of the final g_Save + 0x91 (8005495D). Studio holds the old 0x84-byte save layout, where that
     * byte is g_Save + 0x81 = 8004F6D1; the save-block relink (tools/save_block.py) moves fields from +0x31 up by 0x10
     * and retargets the address here, read as a lui/lbu pair. */
    if (!(LBU(0x8004F6D1) & 0x80))
        return;
    gte_rt(saved, 1);
    vis = *(u8 **)(stage + 0xC);
    for (obj = *(u8 **)(stage + 0x20), i = 0; obj && i < 64; obj = *(u8 **)(obj + 0x9C), i++)
        if (vis[i] && *(u32 *)(obj + 0xA0) == 1) {
            if (((u32 (*)(void))TIMER_GET32)() - *G(u32, 0x8005E68C) > FRAME_LIMIT)
                break;                                  /* the frame is late already: leave the rest retail */
            next = object(obj, *(u32 **)(obj + 0xA8 + 4 * buf), h, next, limit);
        }
    *prim_next = next;
    gte_rt(saved, 0);
}

/* Heat's stage post-draw callback 801E51EC: its first call (801E51F4, retail `jal 801DC2D4`, the stage's own effect
 * pass) comes here; that pass runs first, unchanged, then the clipper. */
int CE_HeatClip_Post(void)
{
    int r = ((int (*)(void))0x801DC2D4)();
    CE_NearClip_Stage();
    return r;
}
