/* BAG1 Hiro's stage (USA ST_HIRO.DFS DBI_, loads at 801E17B0): the frame-buffer TV.
 *
 * Readable C, decompiled 2026-11-25 from notes/hiro1_port/stage/usa_hiro_stage.lst (BAG1 USA addresses; the
 * port keeps the body at its BAG1 address, tools/hiro1_stage.py). Not compiled: the stage runs as relocated BAG1
 * code. Every statement is checked against the listing; addresses in the comments.
 *
 * The TV is part of the floor machine FloorMachine (801E23EC, called by INIT 801E4364 with (-1, 0) and by DRAW
 * 801E3F40 every frame). In floor mode 0 it draws one POLY_FT4 over the monitor's four corners, textured from the
 * buffer drawn in the previous frame (16-bit tpage, y = 0 or 256 by the frame parity). Modes 1..3 draw the letter
 * grids instead (801E2A7C..801E2F5C, not reproduced here).
 *
 * NEW CE (2026-11-25, tools/hiro1_stage.py TV_RECT_PRESET): g_TvRect starts as {0, 0, 0x100, 0xF0} instead of bss
 * zero. BAG1 leaves it zero until case 0 below runs, so the first TV samples u 0..255, v 0..255: the whole page,
 * including rows 240..255 under the 240-line buffer, where CE keeps the song-title text (tools/song_title.py).
 */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

/* bss, 801E4688.. (zero at load) */
static u_char  g_FloorMode;       /* 801E4690: 0 = TV, 1..3 = letter grids */
typedef struct { u_short u, v, w, h; } TvRect;   /* u doubles as the tpage x: 0 or 256 */
static TvRect  g_TvRect;           /* 801E4692 / 4694 / 4696 / 4698 */
static u_char  g_Letters[3][5];    /* 801E46A8 */

/* data */
static SVECTOR g_TvCorners[4];     /* 801E4758: (-3981, 6335, -11227) (3981, 6335, ..) (3981, 1497, ..) (-3981, 1497, ..) */

/* BAG1 globals (relocated by the port: see hiro1_stage.FRAME_COUNTER / FRAME_PARITY, frida_stage_ovl.REMAP) */
extern u_long *g_PacketNext;       /* BAG1 80056D48 -> BAG2 80052E10 */
extern u_long  g_FrameCounter;     /* BAG1 800673A0 -> BAG2 8005E6C4 */
extern u_long  g_FrameParity;      /* BAG1 800674A8 -> BAG2 8005E7C8 */
extern u_long *g_OrderingTable;    /* BAG1 800774E4 */
extern MATRIX  g_StageMatrix;      /* BAG1 800613B8, passed to 8004AFFC / 8004B08C (GTE matrix setters) before drawing */

static void FloorMachine(int request, int mode)
{
    long p, flag, z;
    POLY_FT4 *tv;
    int i, j;

    if (request == -1) {                                  /* 801E2418: INIT */
        g_FloorMode = 0;                                  /* 801E2438 */
        for (i = 0; i < 3; i++)
            for (j = 0; j < 5; j++)
                g_Letters[i][j] = 0;                      /* 801E2458 */
        return;                                           /* g_TvRect is not touched */
    }
    if (request == 1 && mode != g_FloorMode) {            /* 801E2484: a new floor mode at a 512-frame boundary */
        g_FloorMode = mode;                               /* 801E2488 (delay slot) */
        if (mode == 0) {                                  /* 801E24AC */
            g_TvRect.u = (rand() & 1) << 8;               /* 801E24C0: left or right half of the buffer */
            g_TvRect.v = 0x47;                            /* 801E24CC */
            g_TvRect.w = 0x100;                           /* 801E24D8 */
            g_TvRect.h = 0x61;                            /* 801E24E8: rows 71..167 */
        }
        /* modes 2 and 3: 801E254C / 801E25C0 (letter patterns, the random dancer's emblem for 3) */
    }
    /* 801E268C..801E2858: per-mode updates of g_Letters, then the view matrix (801E2860 / 801E2868) */
    if (g_FloorMode != 0)                                 /* 801E287C */
        return;                                           /* letter grids: 801E2A7C.. */

    tv = (POLY_FT4 *)g_PacketNext;                        /* 801E2898 */
    z = RotTransPers4(&g_TvCorners[0], &g_TvCorners[1], &g_TvCorners[2], &g_TvCorners[3],
                      (long *)&tv->x0, (long *)&tv->x1, (long *)&tv->x2, (long *)&tv->x3, &p, &flag);  /* 801E2930 */
    if ((u_long)(z - 0x60) >= 0x1000)                     /* 801E2940: behind or too far */
        return;
    SetPolyFT4(tv);                                       /* 801E294C */
    tv->r0 = tv->g0 = tv->b0 = (g_FrameCounter & 1) ? 0x50 : 0x40;   /* 801E2960: scanline flicker */
    tv->clut = 0;                                         /* 801E298C */
    tv->tpage = GetTPage(2, 0, g_TvRect.u, g_FrameParity ? 0 : 256);  /* 801E2988..801E29C4: last frame's buffer */
    tv->u0 = tv->u2 = (u_char)g_TvRect.u;                 /* 801E29E0 / 801E29E4 */
    tv->v0 = tv->v1 = (u_char)g_TvRect.v;                 /* 801E29F0 / 801E29F4 */
    tv->u1 = tv->u3 = (u_char)(g_TvRect.u + g_TvRect.w - 1);   /* 801E2A10 / 801E2A14: zero rect -> 0xFF */
    tv->v2 = tv->v3 = (u_char)(g_TvRect.v + g_TvRect.h - 1);   /* 801E2A2C / 801E2A30: zero rect -> 0xFF */
    addPrim(&g_OrderingTable[z - 0x60], tv);              /* 801E2A3C..801E2A78 (OT base - 0x180 = index z - 0x60) */
    g_PacketNext = (u_long *)(tv + 1);                    /* 801E2A70: +0x28 */
}
