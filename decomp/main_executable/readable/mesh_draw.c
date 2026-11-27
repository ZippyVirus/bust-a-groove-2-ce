/*
 * mesh_draw.c -- one mesh through the GTE, and the stage path that calls it (Main Executable).
 *
 * DECOMPILED from the current bytes 2026-11-15 (Comet/Shorty 30 fps with WIDESCREEN on; evidence, traces and
 * measurements: notes/widescreen_perf_20261115/HANDOFF.md). COMPILED AND PROVEN 2026-11-27 (decompilation batch X2,
 * tools/proof_units/exe_x2.py): every routine here runs beside the USA executable (BAG2CE 0), the candidate's prelink
 * executable (BAG2CE 1) and the disc's executable (BAG2CE 1, BAG2CE_LINKED 1) on randomized states with the GTE on
 * tools/gte_model.py. Retail logic, with the CE changes as `#if BAG2CE` (NEW CE / CE comments).
 * The Node layout and the model loader are in model_nodes.c; stage object visibility is in stage_visibility.c.
 */
#ifndef BAG2CE
#define BAG2CE 1
#endif
#ifndef BAG2CE_LINKED
#define BAG2CE_LINKED 0
#endif
#include "gte_asm.h"

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* ------------------------------------------------------------------------------------------------------------
 * 80035F60 Mesh_TransformVertices (retail, hand-written; no stack frame). RTPT three vertices at a time, RTPS for
 * the last one or two. Screen xy (SXY) -> xy[], SZ -> z[]. Never reads FLAG: nothing is clipped or rejected here.
 * Quirks kept: the next two vertices are loaded before the triple's results are stored, so the triple loop reads
 * up to two vertices past the end; the tail reuses those preloaded words (at most two tail vertices).
 * CE 80036004 (2026-11-15, tools/gte_waits.py): the three-pass busy wait after the tail RTPS falls through. */
#if BAG2CE
#define WAIT_TRANSFORM 0
#else
#define WAIT_TRANSFORM 3
#endif
void Mesh_TransformVertices(const u32 *v, u32 *xy, u32 *z, int n)
{
    u32 w0 = v[0], w1 = v[1], w2 = v[2], w3 = v[3];     /* VXY/VZ of the next two vertices */
    u32 i = 0;

    n -= 2;
    if (n > 0) {
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 1);
            gte_mtc2(w2, 2);
            gte_mtc2(w3, 3);
            gte_lwc2(4, &v[4]);
            gte_lwc2(5, &v[5]);
            xy += 3;
            z += 3;
            gte_cmd(GTE_RTPT);
            w0 = v[6];
            w1 = v[7];
            w2 = v[8];
            w3 = v[9];
            i += 3;
            gte_swc2(12, xy - 3);
            gte_swc2(13, xy - 2);
            gte_swc2(14, xy - 1);
            gte_swc2(17, z - 3);
            gte_swc2(18, z - 2);
            gte_swc2(19, z - 1);
            v += 6;
        } while (i < (u32)n);
    }
    n += 2;
    if (i == (u32)n)
        return;
    do {
        gte_mtc2(w0, 0);
        gte_mtc2(w1, 1);
        xy++;
        gte_cmd(GTE_RTPS);
        z++;
        w0 = w2;
        w1 = w3;
        i++;
        GTE_WAIT(WAIT_TRANSFORM);
        gte_swc2(14, xy - 1);
        gte_swc2(19, z - 1);
    } while (i != (u32)n);
}

/* ------------------------------------------------------------------------------------------------------------
 * 8003602C Mesh_LightNormals (retail, hand-written; no stack frame).
 * groups_a: { u32 colour (RGBC), u32 n, SVECTOR normal[n] }: NCDT for three normals, NCDS for the last one or two;
 * RGB0..2 -> lit[]. NCDT/NCDS are the DEPTH-CUE forms: they blend toward the far colour FC (FUN_8004603C sets it per
 * stage) by IR0, and IR0 is whatever the last RTPS/RTPT left, i.e. this mesh's last transformed vertex: a mesh must
 * be transformed before it is lit, and its lit colours change with its distance.
 * groups_b (80036148..): specular groups { u32 colour | repeat << 24, u32 n, SVECTOR normal[n] }: per normal MVMVA
 * (light matrix x normal), SQR repeated `repeat` times, CDP; RGB2 -> lit[].
 * Quirks kept: the triple loop reads up to three normals past a group (preloads); a group of 0 normals, or a
 * specular repeat of 0, would loop about 2^32 times (no data has them); the next normal's VXY0 / VZ0 are loaded
 * around CDP, which does not read V0.
 * CE 80036120 (2026-11-15): the five-pass busy wait after NCDS falls through (timing only). */
#if BAG2CE
#define WAIT_LIGHT 0
#else
#define WAIT_LIGHT 5
#endif
void Mesh_LightNormals(const u32 *p, u32 *lit, int groups_a, int groups_b)
{
    int g;
    u32 i, n, w4, w5, w6, w7, w8, w9;

    if (groups_a != 0) {
        g = 0;
        do {
            gte_lwc2(6, p);                                     /* RGBC = the group's colour */
            n = p[1] - 2;
            p += 2;
            i = 0;
            if ((int)n <= 0) {                                  /* 80036218: one or two normals */
                w4 = p[0];
                w5 = p[1];
                w6 = p[2];
                w7 = p[3];
                n += 2;
                goto tail;
            }
            gte_lwc2(0, &p[0]);
            gte_lwc2(1, &p[1]);
            gte_lwc2(2, &p[2]);
            gte_lwc2(3, &p[3]);
            gte_lwc2(4, &p[4]);
            gte_lwc2(5, &p[5]);
            gte_cmd(GTE_NCDT);
            w4 = p[6]; w5 = p[7]; w6 = p[8]; w7 = p[9]; w8 = p[10]; w9 = p[11];
            p += 6;
            i += 3;
            lit += 3;
            while (i < n) {
                gte_swc2(20, lit - 3);
                gte_swc2(21, lit - 2);
                gte_swc2(22, lit - 1);
                gte_mtc2(w4, 0);
                gte_mtc2(w5, 1);
                gte_mtc2(w6, 2);
                gte_mtc2(w7, 3);
                gte_mtc2(w8, 4);
                gte_mtc2(w9, 5);
                gte_cmd(GTE_NCDT);
                w4 = p[6]; w5 = p[7]; w6 = p[8]; w7 = p[9]; w8 = p[10]; w9 = p[11];
                p += 6;
                i += 3;
                lit += 3;
            }
            n += 2;
            gte_swc2(20, lit - 3);
            gte_swc2(21, lit - 2);
            gte_swc2(22, lit - 1);
            if (i == n)
                goto next;
        tail:
            do {                                                /* 80036100 */
                gte_mtc2(w4, 0);
                gte_mtc2(w5, 1);
                p += 2;
                gte_cmd(GTE_NCDS);
                w4 = w6;
                w5 = w7;
                lit++;
                i++;
                GTE_WAIT(WAIT_LIGHT);
                gte_swc2(22, lit - 1);
            } while (i != n);
        next:
            g++;
        } while (g != groups_a);
    }
    if (groups_b != 0) {                                        /* 80036148: specular groups */
        g = 0;
        do {
            u32 head = p[0], k;

            n = p[1];
            gte_mtc2(head & 0xFFFFFF, 6);
            head >>= 24;
            p += 2;
            i = 0;
            gte_lwc2(0, &p[0]);
            gte_lwc2(1, &p[1]);
            p += 2;
            gte_cmd(GTE_MVMVA_LV0);
            w5 = p[0];
            lit++;
            k = head;
            do {
                k--;
                gte_cmd(GTE_SQR12_LM);
            } while (k != 0);
            gte_mtc2(w5, 0);
            gte_cmd(GTE_CDP);
            gte_lwc2(1, &p[1]);
            i++;
            while (i != n) {
                gte_swc2(22, lit - 1);
                gte_cmd(GTE_MVMVA_LV0);
                w5 = p[2];
                p += 2;
                lit++;
                k = head;
                do {
                    k--;
                    gte_cmd(GTE_SQR12_LM);
                } while (k != 0);
                gte_mtc2(w5, 0);
                gte_cmd(GTE_CDP);
                gte_lwc2(1, &p[1]);
                i++;
            }
            gte_swc2(22, lit - 1);
            g++;
        } while (g != groups_b);
    }
}

/* ------------------------------------------------------------------------------------------------------------
 * The 32 primitive renderers 80036230..8003804C (retail, hand-written; one per primitive type, called by Mesh_Draw
 * with (count, packets, prims, xy, z, lit, ordering table - 0x60 entries)). Each polygon: NCLIP, drop it when
 * MAC0 <= 0 (back face), ordering-table slot (z[a] + z[c]) >> 3, then only screen xy (and colours) and the OT link
 * are written into the prebuilt double-buffered packet; the packet cursor advances for dropped polygons too. No
 * screen or near-plane test. Two of them (types 11 and 27) waited one pass after NCLIP; CE falls through
 * (80036EB0, 80037D88; timing only). Names Likely (packet sizes: POLY_FT4 0x28, POLY_GT4 0x34; neither writes a
 * colour: lit is not read). The prim record's first word packs four vertex indices: bits 8-15 a, 16-23 b,
 * 24-31 c (the NCLIP triangle) and 0-7 d. They keep s0 in the caller's argument slot 0 (sp+0). */
#if BAG2CE
#define WAIT_NCLIP 0
#else
#define WAIT_NCLIP 1
#endif
static inline u8 *MeshPrim_Quad(int count, u8 *pkt, const u8 *prim, const u8 *xy, const u8 *z, u32 *ot,
                                int prim_size, int pkt_size, int o_c, int o_b, int o_a, int o_d)
{
    int k = 0;

    if (count == 0)
        return pkt;
    do {
        u32 w = *(const u32 *)prim, a = w >> 6 & 0x3FC, b = w >> 14 & 0x3FC, c = w >> 22 & 0x3FC;
        u32 d = w << 2 & 0x3FC, sxy_d;
        s32 mac0;

        k++;
        gte_lwc2(12, xy + a);
        gte_lwc2(13, xy + b);
        gte_lwc2(14, xy + c);
        gte_cmd(GTE_NCLIP);
        sxy_d = *(const u32 *)(xy + d);
        GTE_WAIT(WAIT_NCLIP);
        mac0 = gte_mfc2(24);
        prim += prim_size;
        if (mac0 > 0) {
            u32 *slot, link;

            gte_swc2(12, pkt + o_a);
            gte_swc2(13, pkt + o_b);
            gte_swc2(14, pkt + o_c);
            *(u32 *)(pkt + o_d) = sxy_d;
            slot = (u32 *)((u8 *)ot + ((*(const u32 *)(z + a) + *(const u32 *)(z + c)) >> 3 << 2));
            link = *slot;
            pkt[0] = link;                                      /* swl: the tag's low 24 bits, length kept */
            pkt[1] = link >> 8;
            pkt[2] = link >> 16;
            *slot = (u32)pkt & 0xFFFFFF;
        }
        pkt += pkt_size;
    } while (k != count);
    return pkt;
}

/* 80036E44 (type 11; textured quad, POLY_FT4 packets): NCLIP a, b, c -> xy3, xy2, xy0; d -> xy1 */
u8 *MeshPrim_Type11(int count, u8 *pkt, const u8 *prim, const u8 *xy, const u8 *z, const u32 *lit, u32 *ot)
{
    return MeshPrim_Quad(count, pkt, prim, xy, z, ot, 0x14, 0x28, 0x08, 0x18, 0x20, 0x10);
}

/* 80037D1C (type 27; gouraud textured quad, POLY_GT4 packets, prelit): a, b, c -> xy3, xy2, xy0; d -> xy1 */
u8 *MeshPrim_Type27(int count, u8 *pkt, const u8 *prim, const u8 *xy, const u8 *z, const u32 *lit, u32 *ot)
{
    return MeshPrim_Quad(count, pkt, prim, xy, z, ot, 0x20, 0x34, 0x08, 0x20, 0x2C, 0x14);
}

/* GTE busy waits (retail), all of the form  li at,N / bnez at,self / addiu at,at,-1  after a command, N = 1..9:
 * 80012228 (OP, joint blend 80012140), 8001F3DC and 8001F410 (RTPS/RTPT, point list 8001F278), 80035C84 (MVMVA,
 * 80035C48), 80036004, 80036120, 80036EB0, 80037D88, and three each in Comet's and Shorty's stage overlays (floor
 * grid 801E33A8/801E3410 and 801E2778..). The GTE stalls the CPU when a result is read early; the game's own triple
 * loops and 30 of the 32 renderers read without waiting. CE 2026-11-15 sets N = 0 (tools/gte_waits.py). */

/* ------------------------------------------------------------------------------------------------------------
 * Type-1 mesh after Mesh_Fixup 80021E24 (file layout: docs/MODEL_FORMAT.md). */
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;      /* 0x20 bytes */
typedef struct Mesh {
    u32 type;                   /* +0x00 */
    u32 *verts;                 /* +0x04 SVECTOR[nverts] */
    u32 *normal_groups;         /* +0x08 { u32 colour, n; SVECTOR normal[n]; } x (groups_a + groups_b) */
    u32 *copy_out;              /* +0x0C seam table: low byte = local vertex, high 16 = shared slot */
    u32 *copy_in;               /* +0x10 seam table: low 16 = shared slot, high 16 = local vertex */
    void *prims[32];            /* +0x14 one list per primitive type */
    s32 nverts;                 /* +0x94 */
    s32 normal_base;            /* +0x98 this mesh's first entry in the object's lit-colour table */
    s32 groups_a, groups_b;     /* +0x9C, +0xA0 */
    s32 ncopy_out, ncopy_in;    /* +0xA4, +0xA8 */
    s16 count[32];              /* +0xAC primitives per type */
    void *texture;              /* +0xEC */
    SVECTOR box_min, box_max;   /* +0xF0, +0xF8 bounding box of the vertices (retail never reads it; CE does) */
    SVECTOR box_corner[4];      /* +0x100 an oriented box: corner and three neighbours (never read) */
} Mesh;                         /* vertices follow at +0x120 */

extern u32 *g_OrderingTable;                    /* 8006EE88 (+14A0 after the final link) */
extern s32 g_DisplayBuffer;                     /* 8006EE90 */

/* The 32 renderers by primitive type (their order in the code is types 0,6,2,4,8,1,7,3,5,9, then 10..31). */
typedef u8 *Renderer(s32 count, u8 *pkt, void *prims, u32 *xy, u32 *z, u32 *lit, u32 *ot);
extern Renderer MeshPrim_00; /* 80036230 */
extern Renderer MeshPrim_06; /* 80036310 */
extern Renderer MeshPrim_02; /* 80036424 */
extern Renderer MeshPrim_04; /* 80036508 */
extern Renderer MeshPrim_08; /* 80036618 */
extern Renderer MeshPrim_01; /* 80036778 */
extern Renderer MeshPrim_07; /* 80036874 */
extern Renderer MeshPrim_03; /* 800369B0 */
extern Renderer MeshPrim_05; /* 80036AAC */
extern Renderer MeshPrim_09; /* 80036BE8 */
extern Renderer MeshPrim_10; /* 80036D90 */
extern Renderer MeshPrim_11; /* 80036E44 */
extern Renderer MeshPrim_12; /* 80036F20 */
extern Renderer MeshPrim_13; /* 8003703C */
extern Renderer MeshPrim_14; /* 80037188 */
extern Renderer MeshPrim_15; /* 8003728C */
extern Renderer MeshPrim_16; /* 800373B0 */
extern Renderer MeshPrim_17; /* 80037464 */
extern Renderer MeshPrim_18; /* 80037534 */
extern Renderer MeshPrim_19; /* 80037614 */
extern Renderer MeshPrim_20; /* 80037710 */
extern Renderer MeshPrim_21; /* 80037824 */
extern Renderer MeshPrim_22; /* 80037960 */
extern Renderer MeshPrim_23; /* 80037A14 */
extern Renderer MeshPrim_24; /* 80037AE4 */
extern Renderer MeshPrim_25; /* 80037B98 */
extern Renderer MeshPrim_26; /* 80037C68 */
extern Renderer MeshPrim_27; /* 80037D1C */
extern Renderer MeshPrim_28; /* 80037DF8 */
extern Renderer MeshPrim_29; /* 80037EB8 */
extern Renderer MeshPrim_30; /* 80037F98 */
extern Renderer MeshPrim_31; /* 8003804C */
static Renderer *const k_Renderer[32] = {
    MeshPrim_00, MeshPrim_01, MeshPrim_02, MeshPrim_03, MeshPrim_04, MeshPrim_05, MeshPrim_06, MeshPrim_07,
    MeshPrim_08, MeshPrim_09, MeshPrim_10, MeshPrim_11, MeshPrim_12, MeshPrim_13, MeshPrim_14, MeshPrim_15,
    MeshPrim_16, MeshPrim_17, MeshPrim_18, MeshPrim_19, MeshPrim_20, MeshPrim_21, MeshPrim_22, MeshPrim_23,
    MeshPrim_24, MeshPrim_25, MeshPrim_26, MeshPrim_27, MeshPrim_28, MeshPrim_29, MeshPrim_30, MeshPrim_31,
};
static const u8 k_TypeOrder[32] = { 0, 6, 2, 4, 8, 1, 7, 3, 5, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                                    22, 23, 24, 25, 26, 27, 28, 29, 30, 31 };

/* ------------------------------------------------------------------------------------------------------------
 * 80029588 Mesh_Draw (retail C, frame 0x848: z buffer at sp+0x20 when the scratchpad's 128 entries are too few).
 * Transform (vertex xy to the scratchpad 1F800000, depths to 1F800200 or the stack), light (lit + normal_base), copy
 * this mesh's seam vertices out to the object's shared tables, its neighbours' in, then one renderer call per
 * primitive type. Returns the packet cursor after the primitives it queued. `third` was never read in retail: all 23
 * callers (executable and dancer overlays) pass a matrix pointer (notes/widescreen_perf_20261115/callers_candidate.txt).
 * Retail quirks kept: the seam loops re-read the count, the table pointer and each entry after every store (the
 * stores could alias them); a seam depth goes out as the low halfword and comes back sign-extended; every renderer is
 * called, also for a count of 0 (each returns at once).
 *
 * CE (prelink, 390 of 441 words; tools/mesh_draw_skip.py regenerated 80029624..80029C3F on 2026-10-27/2026-11-15):
 * the same transform, light and seam copies (each table read once), then nothing when `third` is -1 (the stage path's
 * CE_MeshBoxCull says no polygon can reach the picture; 800295D8 keeps `third` in the frame's unused word 0x844), and
 * only the renderers whose count is not 0, in the same order (types 0-9 one by one, 10-31 a word = two counts at a
 * time through the address table at 800299B4). CE_MeshBoxCull itself (80029A0C, below) lives in the freed tail.
 * The final link (added_stages.install, 22 words) puts g_AddedStage values and AddedStage_Finish (tools/added_stages.py
 * VALUES 800296E0, FINISH 8002971C) into the dead padding 800296E0..8002973F that CE's `b 80029740` jumps over: not
 * Mesh_Draw code, so no BAG2CE_LINKED change here (the disc run below proves Mesh_Draw unchanged around it). */

u8 *Mesh_Draw(Mesh *mesh, u8 *packets, s32 third, u32 *shared_xy, u16 *shared_z, u32 *lit)
{
    u32 *xy = (u32 *)0x1F800000;
    u32 z_stack[0x200];
    u32 *z = mesh->nverts + mesh->ncopy_in < 0x81 ? (u32 *)0x1F800200 : z_stack;
    int k;

    Mesh_TransformVertices(mesh->verts, xy, z, mesh->nverts);
    Mesh_LightNormals(mesh->normal_groups, lit + mesh->normal_base, mesh->groups_a, mesh->groups_b);
#if BAG2CE
    {
        s32 n = mesh->ncopy_out;
        u32 *e = mesh->copy_out, *end;

        if (n > 0) {
            end = e + n;
            do {
                u32 w = *e++, local = w & 0xFF, slot = w >> 16;

                shared_xy[slot] = xy[local];
                shared_z[slot] = *(u16 *)&z[local];
            } while (e != end);
        }
        n = mesh->ncopy_in;
        e = mesh->copy_in;
        if (n > 0) {
            end = e + n;
            do {
                u32 w = *e++, slot = w & 0xFFFF, local = w >> 16;

                xy[local] = shared_xy[slot];
                z[local] = (s16)shared_z[slot];
            } while (e != end);
        }
    }
    if (third + 1 == 0)                                     /* NEW CE: CE_MeshBoxCull found it off the picture */
        return packets;
    for (k = 0; k < 32; k++) {
        int type = k_TypeOrder[k];

        if (mesh->count[type] != 0)                         /* CE: only the renderers with something to draw */
            packets = k_Renderer[type](mesh->count[type], packets, mesh->prims[type], (u32 *)0x1F800000, z, lit,
                                       g_OrderingTable - 0x60);
    }
#else
    for (k = 0; k < mesh->ncopy_out; k++) {
        u32 w = mesh->copy_out[k];

        shared_xy[w >> 16] = xy[w & 0xFF];
        w = mesh->copy_out[k];
        shared_z[w >> 16] = *(u16 *)&z[w & 0xFF];
    }
    for (k = 0; k < mesh->ncopy_in; k++) {
        u32 w = mesh->copy_in[k];

        xy[w >> 16] = shared_xy[w & 0xFFFF];
        w = mesh->copy_in[k];
        z[w >> 16] = (s16)shared_z[w & 0xFFFF];
    }
    for (k = 0; k < 32; k++) {
        int type = k_TypeOrder[k];

        packets = k_Renderer[type](mesh->count[type], packets, mesh->prims[type], (u32 *)0x1F800000, z, lit,
                                   g_OrderingTable - 0x60);
    }
#endif
    return packets;
}

/* ------------------------------------------------------------------------------------------------------------
 * The stage node walk. A Node is 0xB0 bytes (model_nodes.c); the per-object work area that Stage_DrawNodeList
 * (0x15068-byte frame) puts on the stack:
 *   +0x00000 u32  shared_xy[0x1E00]   seam vertices: screen xy, written by copy-out, read by copy-in
 *   +0x07800 u16  shared_z[0x1E00]    their depths
 *   +0x0B400 u32  lit[...]            lit colour per normal, indexed model-wide (mesh->normal_base + n)
 *   +0x15040 s32  node index; +0x15044 packet cursor; +0x15048 list; +0x1504C saved ordering-table pointer
 * It is NOT cleared between objects or frames: a mesh that reads an entry nobody wrote in this draw gets what an
 * earlier draw left there. One retail stage depends on that: Pander's stage (entries 238-240) mesh 21 uses 44
 * lit colours that belong to mesh 1, a different root object (notes/widescreen_perf_20261115/scan_normals.py).
 * That is why CE_MeshBoxCull never skips a mesh's lighting. */
typedef struct Node {
    u8 transform[0x2C];         /* +0x00 */
    MATRIX world;               /* +0x2C */
    MATRIX light;               /* +0x4C */
    MATRIX screen;              /* +0x6C */
    Mesh *mesh;                 /* +0x8C */
    struct Node *parent;        /* +0x90 */
    struct Node *sibling;       /* +0x94 */
    struct Node *child;         /* +0x98 */
    struct Node *next_root;     /* +0x9C */
    u32 type;                   /* +0xA0 */
    u32 pad;                    /* +0xA4 */
    u8 *ot[2];                  /* +0xA8 this node's packets per display buffer */
} Node;
/* The list handed down is Stage_DrawNodeList's argument home area: +0 the CE seam sides, +4 the per-node
 * ordering-table bias (entries), +8 the per-node visibility bytes (Exe_FrameUpdateB's per-object lists). */
typedef struct { s32 seam_sides; s16 *counts; u8 *visible; } StageList;
#define WORK_INDEX(w)   (*(s32 *)((w) + 0x15040))
#define WORK_PACKETS(w) (*(u8 **)((w) + 0x15044))
#define WORK_LIST(w)    (*(StageList **)((w) + 0x15048))
#define WORK_SAVED_OT(w) (*(u32 **)((w) + 0x1504C))

void SetLightMatrix(const MATRIX *m);           /* 80045F7C */
void SetRotMatrix(const MATRIX *m);             /* 80045F4C */
void SetTransMatrix(const MATRIX *m);           /* 80045FDC */

#if BAG2CE
/* 80029A0C CE_MeshBoxCull -- NEW CE CODE (2026-11-15), hand-written MIPS generated by tools/mesh_draw_skip.py
 * build_box_cull(); it lives in Mesh_Draw's freed tail and uses its caller's registers (s1 the mesh, s2 the work
 * area + 0x10000) and stores its result in its caller's frame word 0x1C. Not original game logic.
 * Returns -1 when no polygon of the mesh can reach the 512 x 240 picture, else 0. The mesh is then still
 * transformed, lit and seam-copied by Mesh_Draw (every table another mesh may read keeps its retail contents), but
 * no renderer runs. Sides: 1 left, 2 right, 4 top, 8 bottom, each "beyond the picture by more than 16 pixels".
 * Eight corners are enough although projection is not linear: the points the GTE projects left of x = -16 are
 * x_view < -t(z), t(z) = 272 * max(z, H/2) / H (below H/2 the divide saturates and sx = 256 + 2 x_view); t is convex,
 * so that set is convex and contains a box whose corners it contains. Same for the other three sides. A corner
 * deeper than 32,767 ends the test with "draw" (beyond it a saturated 16-bit view x could land in the picture).
 * Seams: a mesh with a copy-in table also draws on vertices that earlier meshes of this object copied out, so it is
 * only off the picture on sides that every such mesh was beyond as well (list->seam_sides, 15 at the object's start).
 * tools/test_mesh_draw_skip.py runs the installed code against a GTE model: 300 points of every culled box. */
static s32 CE_MeshBoxCull(const MATRIX *screen, const Mesh *mesh, u8 *work)
{
    StageList *list;
    u32 sides = 15, k, seam, cull;

    gte_ctc2(screen->t[0], 5);                              /* SetTransMatrix */
    gte_ctc2(screen->t[1], 6);
    gte_ctc2(screen->t[2], 7);
    k = 7;
    do {
        const u8 *m = (const u8 *)mesh;
        u32 x = *(const u16 *)(m + 0xF0 + ((k & 1) << 3));
        u32 y = *(const u16 *)(m + 0xF2 + ((k & 2) << 2));
        s32 zz = *(const s16 *)(m + 0xF4 + ((k & 4) << 1));
        u32 sxy, sz;
        s32 sx, sy;

        gte_mtc2(x | y << 16, 0);
        gte_mtc2(zz, 1);
        gte_cmd(GTE_RTPS);
        sxy = gte_mfc2(14);
        sz = gte_mfc2(19);
        sx = (s16)sxy;
        sy = (s32)sxy >> 16;
        if (sz >> 15 != 0) {                                /* deeper than 32,767: draw */
            sides = 0;
            break;
        }
        sides &= (sx < -16) | (sx >= 0x210) << 1 | (sy < -16) << 2 | (sy >= 0x100) << 3;
        if (sides == 0)
            break;
    } while ((s32)--k >= 0);
    list = WORK_LIST(work);
    seam = list->seam_sides;
    cull = sides;
    if (mesh->ncopy_in != 0)
        cull &= seam;
    if (mesh->ncopy_out != 0)
        list->seam_sides = seam & sides;
    return -(cull != 0);
}
#endif

/* 80029DBC Stage_DrawNode (retail C, frame 0x38: 0x10/0x14 outgoing, 0x18 work, 0x1C unused (CE: the cull result),
 * 0x20-0x34 saved). `work` arrives in v0, a compiler-private convention: the entry below moves it to a1.
 * A node draws when its visibility byte is set and it is type 1 (types 2-4 are skipped here: model_nodes.c).
 * CE (prelink, 2 words): 80029E5C calls CE_MeshBoxCull (which also loads the translation) instead of SetTransMatrix,
 * and 80029EBC passes its result as Mesh_Draw's third argument instead of node->world (+0x2C, never read). */
__asm__(".text\n\t.globl Stage_DrawNode\n\t.set push\n\t.set noreorder\nStage_DrawNode:\n\tj Stage_DrawNode_c\n\t"
        "move $5, $2\n\t.set pop");
void Stage_DrawNode_c(Node *node, u8 *work)
{
    StageList *list;
    Mesh *mesh;
    u32 *saved_ot;
    s32 third;

    if (node == 0)
        return;
    WORK_INDEX(work)++;
    WORK_PACKETS(work) = node->ot[g_DisplayBuffer];
    list = WORK_LIST(work);
    if (*list->visible++ != 0 && node->type == 1) {
        mesh = node->mesh;
        SetLightMatrix(&node->light);
        SetRotMatrix(&node->screen);
#if BAG2CE
        third = CE_MeshBoxCull(&node->screen, mesh, work);  /* NEW CE (80029E5C) */
#else
        SetTransMatrix(&node->screen);
        third = (s32)&node->world;
#endif
        saved_ot = g_OrderingTable;
        WORK_SAVED_OT(work) = saved_ot;
        g_OrderingTable += list->counts[WORK_INDEX(work)];  /* this node's ordering-table bias, in entries */
        WORK_PACKETS(work) = Mesh_Draw(mesh, WORK_PACKETS(work), third, (u32 *)work, (u16 *)(work + 0x7800),
                                       (u32 *)(work + 0xB400));
        g_OrderingTable = WORK_SAVED_OT(work);
    }
    Stage_DrawNode_c(node->sibling, work);
    Stage_DrawNode_c(node->child, work);
}

/* 80029F04 Stage_DrawNodeList (retail C, frame 0x15068; CE 2026-11-15 rewrote it compactly with the same stores and
 * result). The list handed to Stage_DrawNode is the caller's argument home area (+4 counts, +8 visible). Retail
 * never wrote +0; CE starts it at 15 for every object (CE_MeshBoxCull's seam sides). Called by Exe_FrameUpdateB
 * 8002F4A0 once per visible stage object; returns the number of nodes walked. */
int Stage_DrawNodeList(Node *node, s16 *counts, u8 *visible)
{
    u8 work[0x15050];
    Node *root = node;                                      /* the register copy: CE reuses node's home word */
    StageList *list = (StageList *)&node;                   /* the three argument homes */

#if BAG2CE
    list->seam_sides = 15;                                  /* NEW CE */
#endif
    list->counts = counts;
    list->visible = visible;
    WORK_LIST(work) = list;
    WORK_INDEX(work) = -1;
    Stage_DrawNode_c(root, work);
    return WORK_INDEX(work) + 1;
}
