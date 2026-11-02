/*
 * frame_display.c -- the per-frame display/draw hand-off, the camera view matrix and the
 * billboard sprites: the retail logic that Options > TWEAKS > WIDESCREEN changes
 * (Main Executable).
 *
 * DECOMPILED from the current Studio bytes (Ghidra output reconciled with the disassembly,
 * 2026-11-01, widescreen task). Readable representation; not built into the disc. Studio
 * (pre-relink) addresses; the relink moves every BSS global below by +0x14A0.
 * The CE changes are described at each site and implemented in tools/widescreen.py and
 * tools/widescreen/resident.S (new code; see decomp/widescreen/README.md).
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef struct { s16 m[3][3]; s16 pad; int t[3]; } MATRIX;          /* libgte, 32 bytes */
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;   /* 20 bytes */
typedef struct { u8 opaque[0x5C]; } DRAWENV;                          /* libgpu, 0x5C here */
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

/* ---- globals (Studio addresses) ---- */
extern int      g_FrameParity;          /* 8005E7C8: buffer index 0/1, toggled each frame */
extern u32     *g_DrawOTHead[2];        /* 8005E7D0: OT head handed to DrawOTagEnv (OT + 0x3FFC) */
extern u32     *g_DrawTopHead[2];       /* 8005E698: top table entry 3, linked after OT[-1] */
extern DISPENV  g_DispEnv[2];           /* 8005E788: {0,0,512,240} / {0,256,512,240}, screen 0 */
extern DRAWENV  g_DrawEnv[2];           /* 8005E6D0: draws into the other buffer */
extern u32     *g_OrderingTable;        /* 8006EE88: this frame's main OT, 4096 buckets (+OT[-1]) */
extern u32     *g_OrderingTableTop;     /* 8006EE74: this frame's 4-entry top table */
extern u32     *g_OTBuffers[2];         /* 8006EE68: 80062E48 / 80068E48 */
extern int      g_GeomScreenH;          /* 8006EE84: GTE H, 0x180 = 384 at reset */
extern u32     *g_PrimNext;             /* 80052E10: packet allocator */
extern MATRIX   g_CameraView;           /* 8005E4D0: the camera's world->view matrix */
extern MATRIX   g_CameraRot;            /* 8005E500: rotation built from the camera angles */

void PutDispEnv(const DISPENV *env);                 /* 800487B8: libgpu (debug string) */
void DrawOTagEnv(u32 *ot, DRAWENV *env);             /* 800486AC: libgpu (debug string) */
void PutDrawEnv(DRAWENV *env);                       /* 800485EC: libgpu (debug string) */
void ClearOTagR(u32 *ot, int n);                     /* 80048474 */
void SetGeomScreen(int h);                           /* 8004609C */
int  RotTransPers(SVECTOR *v, s16 *sxy, int *p, int *flag);   /* 800460AC */

/* 8002D650 PrimBuffer_Reset [Confirmed]: two 0x4B80-byte packet buffers from 80080BA8. */
void PrimBuffer_Reset(void)
{
    g_PrimNext = (u32 *)(0x80080BA8 + g_FrameParity * 0x4B80);
}

/* 8002C7F0 Frame_Begin (excerpt, already named): the main OT has 0x1001 entries cleared in
 * reverse; entry -1 (g_OrderingTable - 1) is drawn last and, at the frame end, is linked to
 * the top table, so the 4 top entries are drawn after everything else. The game queues its
 * whole 2D HUD there (runtime OT captures, notes/widescreen_20261101): 3D models, stage
 * geometry and stage backdrops use the depth-sorted main OT. */
void Frame_Begin_excerpt(void)
{
    SetGeomScreen(g_GeomScreenH);
    g_OrderingTable = g_OTBuffers[g_FrameParity];
    ClearOTagR(g_OrderingTable - 1, 0x1001);
    g_OrderingTableTop = (u32 *)(0x8006EE48 + g_FrameParity * 0x10);
    ClearOTagR(g_OrderingTableTop, 4);
    g_DrawOTHead[g_FrameParity] = g_OrderingTable + 0xFFF;
    g_DrawTopHead[g_FrameParity] = g_OrderingTableTop + 3;
    PrimBuffer_Reset();
    /* ... frame-step and display-mask bookkeeping ... */
}

/* 8001E840 Game_Main, frame end (excerpt). After a state's update has built the OT for
 * buffer p, the next iteration shows the image drawn last time and draws this one:
 *
 *   p = g_FrameParity ^ 1 (the OT just finished)
 *   *(g_DrawOTHead[p] - 0x1000) = link(g_DrawTopHead[p])    OT[-1] -> top table
 *   VSync(...)
 *   PutDispEnv(&g_DispEnv[g_FrameParity])                    8001EAC8
 *   if (g_DrawOTHead[p]) DrawOTagEnv(g_DrawOTHead[p], &g_DrawEnv[g_FrameParity])   8001EB0C
 *   else PutDrawEnv(&g_DrawEnv[g_FrameParity])
 *
 * CE WIDESCREEN: 8001EAC8 calls CE_WsPutDispEnv instead (same argument). With the setting
 * on it squeezes the finished OT's top table (if the frame ran the 3D camera) and, for a
 * frame without 3D, shows the buffer in 640-dot mode over the central 4:3 of the scanline.
 */

/* 80017A50 Camera_BuildView [Confirmed]: called once per 3D frame from Exe_FrameUpdateA
 * (80013E18) and by the ported BAG1 stages. Builds g_CameraView from the camera angles,
 * position, roll and an optional look/attack target, then scales it for the 512-dot pixel
 * aspect: the x row and x translation are multiplied by 1.6 (0x199A), so the GTE projects
 * with H = 384 vertically and an effective 614 horizontally. */
void Camera_BuildView(void)
{
    extern int g_CamPos[3];             /* 8005E538: position */
    extern s16 g_CamHeight;             /* 8005E548 (/4 when 8005E4C4 is set) */
    extern SVECTOR g_CamAngles;         /* 8005E530 */
    extern int g_CamRoll, g_CamRollExtra;   /* 8005E560, 8005E4C0 */
    int *scratch = (int *)0x1F800000;
    /* translation = -(position), with the height term folded into z */
    scratch[4] = -g_CamPos[0];
    scratch[5] = -g_CamPos[1];
    scratch[6] = -(/* g_CamHeight, optionally >> 2 */ 0) - g_CamPos[2];
    /* RotMatrix(&g_CamAngles, &g_CameraRot); roll; ApplyMatrixLV(&g_CameraRot, scratch+4,
     * scratch); TransMatrix(&g_CameraRot, scratch); then, unless a cut/attack shot owns the
     * camera, concatenate the target's inverse (80017DE8) */
    /* Copy32Bytes(&g_CameraView, &g_CameraRot); */
    scratch[0] = 0x199A;                /* 80017CDC  CE: g_ViewAspectX (0x1334 widescreen) */
    scratch[1] = 0x1000;
    scratch[2] = 0x1000;
    /* GTE GPF (IR0 = scratch[0..2] per row): row 0 *= 1.6, rows 1 and 2 unchanged */
    {
        int r, c;
        for (r = 0; r < 3; r++)
            for (c = 0; c < 3; c++)
                g_CameraView.m[r][c] = (s16)((g_CameraView.m[r][c] * scratch[r]) >> 12);
    }
    g_CameraView.t[0] = (g_CameraView.t[0] * scratch[0]) / 4096;    /* rounded toward 0 */
    /* CE: the same nine slots also store 0x1000 in g_CameraView.pad (8005E4E2), the
     * widescreen code's "this frame ran the 3D camera" mark. The pad is copied by
     * Copy32Bytes with the matrix and never read by the GTE. */
}

/* 8002DDE4 Sprite3D_DrawFT4 and its siblings 8002DB48 (loads g_CameraView first),
 * 8002E064 (u mirrored), 8002E2E4 (loads g_CameraView; anchored at the bottom) and
 * 8002E580 (loads g_CameraView; rotated by a sin/cos angle): a camera-facing textured quad
 * at a 3D point, depth-sorted into the main OT at otz - 0x60.
 * Half width  = w * scale * 32 / 5 * 256 / d   (= 6.4 / 4 = 1.6 times the half height)
 * Half height = h * scale * 1024 / d,  d = otz * 0x18000 / g_GeomScreenH
 * The /5 is the multiply by 0x66666667 (lui/ori pair around one mflo).
 * CE: that magic comes from g_BillboardMagic (0x4CCCCCCE widescreen: 4.8 instead of 6.4),
 * so billboards keep their shape under the widescreen camera. */
void Sprite3D_DrawFT4(u8 r, u8 g, u8 b, SVECTOR *pos, u8 u, u8 v, u16 clut, s16 w, s16 h,
                      u16 tpage, int scale, int semi, u32 *ot)
{
    s16 sxy[2];
    int p, flag, otz = RotTransPers(pos, sxy, &p, &flag), d, hw, hh;
    u32 *q;
    if ((unsigned)(otz - 0x60) >= 0x1000 || flag < 0) return;
    d = otz * 0x18000 / g_GeomScreenH;
    hw = ((w * scale * 32 / 5) * 256) / d;
    hh = (h * scale * 1024) / d;
    q = g_PrimNext;
    g_PrimNext += 10;
    /* SetPolyFT4(q); semi-transparency into tpage bits 5-6; colour r,g,b; uv u..u+w-1,
     * v..v+h-1; corners (sx -/+ hw, sy -/+ hh); link into ot[otz - 0x60] */
    (void)q; (void)hw; (void)hh; (void)r; (void)g; (void)b; (void)u; (void)v;
    (void)clut; (void)tpage; (void)semi; (void)ot;
}
