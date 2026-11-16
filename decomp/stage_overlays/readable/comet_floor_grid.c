/*
 * comet_floor_grid.c -- the textured floor grid of Comet's stage (stage id 2; BUST2.BIN entry 233 item 0, overlay
 * base 801DB1B8, Studio component Stages/Comet). Shorty's overlay (entry 242 item 0) carries a copy of the two
 * helpers at 801E2778..801E2938 that its frames do not run.
 *
 * DECOMPILED from the retail USA bytes 2026-11-15 (second session of notes/widescreen_perf_20261115), checked against
 * the 2026-11-15 candidate, which differs only in the three GTE wait loops tools/gte_waits.py shortened.
 * Readable representation; not built into the disc. Retail logic unless marked CE.
 *
 * The floor is a 21 x 21 lattice of points on the plane y = 0, x and z from -6400 to +6400 in steps of 640, drawn
 * as 20 x 20 textured quads (POLY_FT4, 40 bytes). The quads are built once by FloorGrid_Init 801E3834 (texture page,
 * UVs, ordering-table depth in the halfword at +0x1E) in two buffers of 400 (one per frame, 0x3E80 bytes apart);
 * every frame FloorGrid_Draw rewrites each visible quad's four screen points and its colour and links it.
 */

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct {                /* PsyQ POLY_FT4 */
    u32 tag;                    /* +0x00 length byte (high) | next primitive (low 24 bits) */
    u8 r0, g0, b0, code;        /* +0x04 */
    s16 x0, y0;                 /* +0x08 */
    u8 u0, v0; u16 clut;        /* +0x0C */
    s16 x1, y1;                 /* +0x10 */
    u8 u1, v1; u16 tpage;       /* +0x14 */
    s16 x2, y2;                 /* +0x18 */
    u8 u2, v2; u16 ot_depth;    /* +0x1C, +0x1E: the pad halfword holds this quad's ordering-table depth (init) */
    s16 x3, y3;                 /* +0x20 */
    u8 u3, v3; u16 pad;         /* +0x24 */
} FloorQuad;

/* Executable globals (retail addresses; the CE relinker moves BSS by +0x14A0 at the final link) */
extern s32 g_floor_hidden;      /* 8005E53C: < 0 hides the floor (stage camera code sets it) */
extern u8 g_stage_view[];       /* 8005E4D0: the stage camera's view MATRIX */
extern u8 *g_stage_light;       /* 8008A2C8: +0x5C is a colour MATRIX */
extern s32 g_frame_buffer;      /* 8006EE90: 0 or 1, the buffer being built */
extern u32 *g_ot;               /* 8006EE88: ordering table base, 0x1000 entries, drawn from the high end */
/* Overlay globals */
extern FloorQuad *g_floor_quads;    /* 801E7120: two frames x 400 quads, from FloorGrid_Init */
extern s16 g_floor_normal[4];       /* 801E4438: the normal the colours are lit with */
extern u32 g_floor_rgb;             /* 801E4440: base colour (code byte included) */

/* Scratchpad 1F800000 work area */
#define PAD ((u8 *)0x1F800000)
#define COLOURS ((u32 *)(PAD + 0x000))      /* 21 colours of the current row (only rgb used) */
#define DEPTHQ  ((s32 *)(PAD + 0x054))      /* 21 IR0 depth-cue values of the current row */
#define SXY(n)  ((u32 *)(PAD + 0x0A8 + 84 * (n)))   /* two rows of 21 screen points, used alternately */
#define SZ(n)   ((u32 *)(PAD + 0x150 + 84 * (n)))   /* their screen depths */
#define XS      ((s16 *)(PAD + 0x1F8))      /* 21 lattice x values */

/* 801E3410: project one lattice row through RTPT (seven triples). Hand-written GTE code.
 * GTE: VXY = (xs[i], 0), VZ = z for each point; stores SXY, SZ and IR0 (the depth-cue factor) per point. */
void FloorGrid_ProjectRow(s32 z, s16 *xs, u32 *sxy, u32 *sz, s32 *depthq /* 0x10(sp) */);

/* 801E33A8: light the row's colours. Hand-written GTE code: seven NCDS with the floor normal and base colour; the n-th
 * NCDS loads IR0 from depthq[n] (not depthq[3n]) and its RGB2 is stored for points 3n, 3n+1 and 3n+2. */
void FloorGrid_LightRow(s32 *depthq, u32 *colours);

/* 801E3508 */
void FloorGrid_Draw(void)
{
    s32 row, i, side, z;
    u32 *cur, *prev;

    if (g_floor_hidden < 0)
        return;
    SetRotMatrix(g_stage_view);                     /* 80045F4C */
    SetTransMatrix(g_stage_view);                   /* 80045FDC */
    SetColorMatrix(g_stage_light + 0x5C);           /* 80045F7C */
    for (i = 0, z = -6400; i <= 20; i++, z += 640)
        XS[i] = z;

    side = 0;
    z = -6400;
    cur = SXY(0);
    FloorGrid_ProjectRow(-6400, XS, SXY(0), SZ(0), DEPTHQ);
    for (row = 0; row < 20; row++) {
        FloorQuad *q, *end;
        u32 *colour = COLOURS;
        u32 *depth = SZ(0);         /* RETAIL: always the first depth buffer, whichever row it now holds */

        side ^= 1;
        prev = cur;
        cur = SXY(side);
        z += 640;
        FloorGrid_ProjectRow(z, XS, cur, SZ(side), DEPTHQ);
        FloorGrid_LightRow(DEPTHQ, COLOURS);

        q = g_floor_quads + g_frame_buffer * 400 + row * 20;
        for (end = q + 20, i = 0; q < end; q++, i++, colour++, depth++) {
            s16 x0 = (s16)cur[i], x1 = (s16)cur[i + 1], x2 = (s16)prev[i], x3 = (s16)prev[i + 1];
            u32 slot;

            if ((*depth >> 2) - 96 >= 0x1000)       /* unsigned: depth 4 * (96 .. 4191) only */
                continue;
            if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0)
                continue;                           /* all left of the picture */
            if (x0 >= 512 && x1 >= 512 && x2 >= 512 && x3 >= 512)
                continue;                           /* all right of it (retail: no top or bottom test) */
            *(u32 *)&q->x0 = cur[i];
            *(u32 *)&q->x1 = cur[i + 1];
            *(u32 *)&q->x2 = prev[i];
            *(u32 *)&q->x3 = prev[i + 1];
            *(u16 *)&q->r0 = *(u16 *)colour;        /* r, g */
            q->b0 = ((u8 *)colour)[2];
            slot = 0xFFF - q->ot_depth;             /* addPrim(&g_ot[0xFFF - depth], q) */
            q->tag = (q->tag & 0xFF000000) | (g_ot[slot] & 0x00FFFFFF);
            g_ot[slot] = (g_ot[slot] & 0xFF000000) | ((u32)q & 0x00FFFFFF);
        }
    }
}
