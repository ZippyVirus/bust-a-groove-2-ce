/* shorty_tunnel_clip.c -- NEW CE CODE (2026-11-26), not original game logic. WIDESCREEN on Shorty's stage (kind 5).
 *
 * The readable reference of decomp/stage_overlays/ce/shorty_tunnel_clip.S, which is what is installed (GCC's output of
 * this file does not fit the free space in Shorty's stage overlay). tools/test_shorty_tunnel_clip.py compiles this
 * file and runs it beside the assembly in unicorn (GTE model): every packet, ordering-table link and the primitive
 * buffer must come out identical. Change both together.
 *
 * Problem (notes/ws_tunnel_20261126/HANDOFF.md, measured on the 2026-11-25 candidate): the tunnel walls (stage objects
 * 4..7, one type-1 mesh each, primitive types 26 = GT3 and 27 = GT4 with baked colours, boxes about +-10,000 units)
 * reach beside and behind the camera. Retail transforms every vertex with no near plane (verified retail baseline:
 * decomp/main_executable/readable/stage_render_retail.c, commit 3c5e69f3): a vertex beside or behind the camera lands
 * on the GTE clamp (+-1024) or comes out of a saturated divide, so its polygon is drawn distorted, culled by an NCLIP of
 * clamped points, or dropped by the GPU (>= 1024 px across or >= 512 px down). At 4:3 these lie outside the picture;
 * WIDESCREEN shows that world space in the edge bands (buffer x 0..63 and 448..511), where they become wedges.
 *
 * Fix: while the stage's objects are drawn (from its pre-draw callback, 801E2DCC, to its post-draw callback, 801E2DF4;
 * Exe_FrameUpdateB 8002F25C / 8002F500) and WIDESCREEN is on, the renderers of types 26 and 27 in CE's renderer table
 * (800299B4 + 4 * (type - 10): 800299F4, 800299F8) are these. For each primitive:
 *  - every corner beyond H/2 and inside +-511 / +-255 px of the centre (no GTE clamp, no triangle the GPU drops), or
 *    every corner beyond H/2 off the same side of the picture (invisible), or a corner that is a seam point from
 *    another mesh: drawn by the retail renderer itself (runs of such primitives in one call), exactly as retail;
 *  - every corner within H/2 of the camera plane: nothing drawn (all of it is on the camera side of the near plane);
 *  - otherwise its corners are taken to view space with the node matrix the GTE holds (MVMVA RT*V0 + TR; Stage_DrawNode
 *    loaded node->screen before Mesh_Draw) and clipped against the near plane z >= H/2 + 16 and the four guard planes,
 *    interpolating the model position, texture coordinate and colour with the view position. Each remaining vertex is
 *    projected by RTPS of its model position: the GTE projection retail's RTPT gave the corners, so a corner the planes
 *    left whole gets exactly its retail screen point and the pieces meet retail-drawn neighbours without cracks (beyond
 *    H/2 the divide never saturates; inside the guard band SX/SY never clamp). The clipped outline is back-face tested
 *    with retail's sign and queued as a fan of GT3 with the primitive's colours, code, CLUT and texture page, each
 *    linked into the ordering-table slot retail would have used. Guard planes and the buffer check as Hamm's floor
 *    clipper (decomp/hamm/hamm_floor.c).
 * Only the stage's own meshes are drawn in that window, so every type-26/27 primitive of the stage takes this path
 * (the tunnel walls, the ground object 0 and a few others); dancers and everything else keep the retail renderers.
 * The post-draw hook puts the retail renderers back every frame. WIDESCREEN off: nothing is swapped, retail drawing.
 *
 * CE's Mesh_Draw keeps the mesh in s0 while it calls renderers and stores the stack arguments z (0x10) and lit (0x14)
 * once for all calls (tools/mesh_draw_skip.py build_calls); the rare-type loop keeps its count pointer in s7. The code
 * reads s0 (compiled with -ffixed-s0) and never writes its incoming stack arguments. Addresses are Studio (pre-relink)
 * addresses. No library calls, no 64-bit arithmetic, no .data/.bss.
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define G(type, a) ({ type *p_; __asm__("lui %0, %%hi(" #a ")\n\taddiu %0, %0, %%lo(" #a ")" : "=r"(p_)); p_; })

#define GUARD_X    480
#define GUARD_Y    232
#define MAXV       9            /* a quad + one vertex per clip plane */
#define PRIM_SIZE  0x4B80       /* each frame's half of the primitive buffer at 80080BA8 (g_PrimNext 80052E10) */

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
/* A clip vertex: view x y z (0..2), model x y z (3..5), texture u v (6, 7), colour r g b (8..10), all interpolated
 * alike; after projection word 0 holds the screen point. */
typedef struct { s32 f[11]; } Vert;
typedef u32 *(*Renderer)(s32, u32 *, u8 *, u32 *, u32 *, u32 *, u32 *);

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

/* Sutherland-Hodgman against plane k; returns the new count. Distance d = m * f[sel] + g * (z - e), >= 0 inside:
 * plane 0 (near) m = 0, g = 1, e = H/2 + 16; 1/2 (left/right) m = +H / -H, g = 480 on x; 3/4 (top/bottom) the same
 * with 232 on y. */
static int clip(const Vert *in, int n, Vert *out, int k)
{
    s32 h = cfc2(26) & 0xFFFF, m = 0, g = 1, e = (h >> 1) + 16, da, db;
    int sel = 0, i, j, c = 0;
    if (k) {
        e = 0;
        m = k & 1 ? h : -h;
        g = k > 2 ? GUARD_Y : GUARD_X;
        sel = k > 2;
    }
    da = m * in[0].f[sel] + g * (in[0].f[2] - e);
    for (i = 0; i < n; i++) {
        const Vert *a = &in[i], *b = &in[i + 1 == n ? 0 : i + 1];
        db = m * b->f[sel] + g * (b->f[2] - e);
        if (da >= 0) {
            for (j = 0; j < 11; j++)
                out[c].f[j] = a->f[j];
            c++;
        }
        if ((da < 0) != (db < 0)) {
            s32 den = da - db, q;
            Vert *o = &out[c++];
            q = (u32)((den >> 18) + 1) < 2 ? (da << 12) / den : (da << 6) / (den >> 6);
            for (j = 0; j < 11; j++)
                o->f[j] = a->f[j] + (((b->f[j] - a->f[j]) * q) >> 12);
        }
        da = db;
    }
    return c;
}

/* One primitive that needs clipping. */
static void clip_queue(const u8 *pkt, const u8 *corner, int nv, int quad, const SVECTOR *verts, u32 *zs, u32 *ot)
{
    Vert va[MAXV], vb[MAXV], *a = va, *b = vb;
    int i, k, n = nv;
    s32 area = 0;
    u32 **prim_next, *p, *limit, *slot;

    for (k = 0; k < nv; k++) {                           /* corners */
        const SVECTOR *s = &verts[corner[k]];
        const u32 *pv = (const u32 *)pkt + 1 + 3 * (quad ? k ^ (k >> 1) : k);  /* packet vertex: GT4 0 1 3 2 */
        s32 *f = va[k].f;
        u32 vxy = *(const u32 *)s;
        s32 vz = s->vz;
        __asm__ volatile("mtc2 %3, $0\n\tmtc2 %4, $1\n\tnop\n\tnop\n\t.word 0x4A480012\n\t"
                         "mfc2 %0, $25\n\tmfc2 %1, $26\n\tmfc2 %2, $27\n\tnop"
                         : "=r"(f[0]), "=r"(f[1]), "=r"(f[2]) : "r"(vxy), "r"(vz));
        f[3] = s->vx;
        f[4] = s->vy;
        f[5] = vz;
        f[6] = pv[2] & 0xFF;
        f[7] = (pv[2] >> 8) & 0xFF;
        f[8] = pv[0] & 0xFF;
        f[9] = (pv[0] >> 8) & 0xFF;
        f[10] = (pv[0] >> 16) & 0xFF;
    }
    for (k = 0; k < 5; k++) {
        n = clip(a, n, b, k);
        if (n < 3)
            return;
        { Vert *t = a; a = b; b = t; }
    }
    for (i = 0; i < n; i++) {                            /* RTPS of the model position -> word 0 */
        u32 vxy = (a[i].f[3] & 0xFFFF) | a[i].f[4] << 16;
        s32 vz = a[i].f[5], sxy;
        __asm__ volatile("mtc2 %1, $0\n\tmtc2 %2, $1\n\tnop\n\tnop\n\t.word 0x4A180001\n\tmfc2 %0, $14\n\tnop"
                         : "=r"(sxy) : "r"(vxy), "r"(vz));
        a[i].f[0] = sxy;
    }
    for (i = 0; i < n; i++) {                            /* orientation, retail sign (MAC0 > 0 is drawn) */
        u32 p0 = a[i].f[0], p1 = a[i + 1 == n ? 0 : i + 1].f[0];
        area += (s16)p0 * ((s32)p1 >> 16) - (s16)p1 * ((s32)p0 >> 16);
    }
    if (area <= 0)
        return;
    prim_next = G(u32 *, 0x80052E10);                   /* g_PrimNext */
    limit = (u32 *)((u8 *)G(u8, 0x80080BA8) + PRIM_SIZE + (*G(s32, 0x8005E7C8) ? PRIM_SIZE : 0));
    if (*prim_next + 70 > limit)                         /* room for 7 triangles, the most an outline makes */
        return;
    /* slot: GT3 (z[b] + z[c]) = corners 0 1; GT4 (z[b] + z[d]) = corners 2 0 */
    slot = ot + ((zs[corner[quad ? 2 : 0]] + zs[corner[quad ? 0 : 1]]) >> 3);
    for (i = 1; i + 1 < n; i++) {
        p = *prim_next;
        for (k = 0; k < 3; k++) {
            const s32 *f = a[k ? i + k - 1 : 0].f;
            p[1 + 3 * k] = (f[8] & 0xFF) | (f[9] & 0xFF) << 8 | (f[10] & 0xFF) << 16;
            p[2 + 3 * k] = f[0];
            p[3 + 3 * k] = (f[6] & 0xFF) | (f[7] & 0xFF) << 8;
        }
        ((u8 *)p)[7] = pkt[7] & ~0x08;                   /* GT4 code -> GT3 (a GT3 stays GT3) */
        ((u16 *)p)[7] = *(const u16 *)(pkt + 0x0E);      /* CLUT */
        ((u16 *)p)[13] = *(const u16 *)(pkt + 0x1A);     /* texture page */
        p[0] = 9u << 24 | (*slot & 0xFFFFFF);
        *slot = (u32)p & 0xFFFFFF;
        *prim_next = p + 10;
    }
}

/* The renderer body for both types. GT3 (26): record 24 bytes, packet 10 words, outline b c d = packet vertices
 * 0 1 2. GT4 (27): record 32 bytes, packet 13 words, outline d a b c = packet vertices 0 1 3 2. Layouts from the
 * retail table (notes/vanilla_stage_render_20261125/static/renderer_specs.json). mesh = the caller's s0. */
static u32 *render(s32 count, u32 *pkt, u8 *prim, u32 *xy, u32 *zs, u32 *lit, u32 *ot, int quad, const u8 *mesh)
{
    const SVECTOR *verts = *(SVECTOR *const *)(mesh + 4);
    s32 nverts = *(const s32 *)(mesh + 0x94);
    Renderer retail = (Renderer)(quad ? 0x80037D1C : 0x80037C68);
    int nv = quad ? 4 : 3, pw = quad ? 13 : 10, rs = quad ? 32 : 24, k, run = 0;
    u32 *run_pkt = pkt;
    u8 *run_prim = prim;

    for (; count > 0; count--, prim += rs, pkt += pw) {
        s32 h2 = (cfc2(26) & 0xFFFF) >> 1, ofx = cfc2(24) >> 16, ofy = cfc2(25) >> 16;
        u32 w0 = *(u32 *)prim;
        u8 corner[4];
        int any = 0, all = 0x3F, seam = 0, fast;
        for (k = 0; k < nv; k++) {
            u32 p;
            s32 x, y;
            int code;
            corner[k] = w0 >> 8 * ((k + 1 + 2 * quad) & 3);     /* GT3 b c d, GT4 d a b c */
            if (corner[k] >= nverts) {                  /* a seam point from another mesh: no vertex of its own */
                seam = 1;
                continue;
            }
            p = xy[corner[k]];
            x = (s16)p - ofx;
            y = ((s32)p >> 16) - ofy;
            code = ((s32)zs[corner[k]] <= h2)            /* within H/2 of the camera plane */
                 | (x >= 256) << 1 | (x < -256) << 2      /* right / left of the picture */
                 | (y >= 120) << 3 | (y < -120) << 4      /* below / above it */
                 | !(x >= -511 && x <= 511 && y >= -255 && y <= 255) << 5;   /* outside the band retail draws exactly */
            any |= code;
            all &= code;
        }
        /* retail draws it: a seam corner; every corner beyond H/2 inside +-511 / +-255 (no GTE clamp, no triangle
         * the GPU drops); every corner beyond H/2 off the same side of the picture (invisible). Every corner within
         * H/2: nothing to draw. Otherwise: clip. */
        fast = seam || (!(all & 1) && !(any & 1) && (!(any & 0x20) || (all & 0x1E)));
        if (fast) {
            if (!run++) {
                run_pkt = pkt;
                run_prim = prim;
            }
            continue;
        }
        if (run)
            retail(run, run_pkt, run_prim, xy, zs, lit, ot);
        run = 0;
        if (all & 1)
            continue;
        clip_queue((const u8 *)pkt, corner, nv, quad, verts, zs, ot);
    }
    if (run)
        retail(run, run_pkt, run_prim, xy, zs, lit, ot);
    return pkt;
}

static inline const u8 *caller_mesh(void)
{
    const u8 *m;
    __asm__ volatile("move %0, $16" : "=r"(m));
    return m;
}

/* The table entries. Same signature as the retail renderers: (count, packets, records, xy, z, lit, ot) -> packets. */
u32 *CE_ShortyClipGT3(s32 count, u32 *pkt, u8 *prim, u32 *xy, u32 *zs, u32 *lit, u32 *ot)
{
    return render(count, pkt, prim, xy, zs, lit, ot, 0, caller_mesh());
}

u32 *CE_ShortyClipGT4(s32 count, u32 *pkt, u8 *prim, u32 *xy, u32 *zs, u32 *lit, u32 *ot)
{
    return render(count, pkt, prim, xy, zs, lit, ot, 1, caller_mesh());
}

/* The hooks are assembly only (shorty_tunnel_clip.S): CE_ShortyClipBegin = `if (*(u8 *)0x8005495D & 0x80, the
 * WIDESCREEN bit of g_Save + 0x91 at its final address) { table[26] =
 * CE_ShortyClipGT3; table[27] = CE_ShortyClipGT4; } goto 80022D48;`, CE_ShortyClipEnd = `table[26] = 80037C68;
 * table[27] = 80037D1C;`. */
