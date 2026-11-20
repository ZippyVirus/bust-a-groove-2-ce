/* hamm_stage_floor.c -- Hamm's stage floor, BAG1 USA ST_HAM.DFS child 0 as ported (Hamm - Stage 801E1828..801E1C10).
 *
 * DECOMPILED 2026-11-19 from the current Hamm - Stage bytes (identical to BAG1's body at the same addresses; the port
 * only relocated data/call references, tools/hamm_stage.py), checked instruction by instruction against the listing
 * (capstone, BAG2_build/generated/hamm/ST_HAM.bin) and the Ghidra pseudocode in notes/hamm_port/bag1_overlays.c.
 * Readable representation; documentation only (not compiled). Names are ours. CE changes (2026-11-19) are marked; the
 * CE code is decomp/hamm/hamm_floor.c (NEW CE CODE), installed by tools/hamm_floor.py.
 *
 * Scratchpad use (Confirmed from the listing):
 *   1F800000 + 4i   per column: depth-cued colour of row point i (801E17C0: DPCT of the IR0 values at 1F800054)
 *   1F800054 + 4i   IR0 (depth cue) of row point i, from 801E1828
 *   1F8000A8 + 0x54b + 4i   screen point (SXY) of row point i, row buffer b = 0/1 (alternating rows)
 *   1F800150 + 0x54b + 4i   its SZ
 *   1F8001F8 + 2i   x of row point i: -5240 + 524 i, i = 0..20
 */
typedef unsigned int u32; typedef short s16; typedef unsigned short u16;

extern s32 g_CameraCounter;          /* 8005E53C (BAG1 8006141C): < 0 = no floor this frame */
extern MATRIX g_CameraView;          /* 8005E4D0 (BAG1 800613B8) */
extern void *g_LightBlock;           /* 80060CB8 (BAG1 80069368) */
extern u32 *g_OrderingTable;         /* 8006EE88 (BAG1 800774E4) */
extern s32 g_DisplayBuffer;          /* 8006EE90 (BAG1 800774EC) */
extern u8 *g_FloorPackets;           /* 801E467C: 2 x 400 POLY_FT4 built by the stage INIT (801E1C14), 16000 bytes each */

/* 801E1828 Floor_ProjectRow(z, xs, sxy, sz, ir0): RTPT over the 21 row points (x = xs[i], y = 0, z); 7 RTPTs. */
void Floor_ProjectRow(s32 z, s16 *xs, u32 *sxy, u32 *sz, u32 *ir0);
/* 801E17C0 Floor_RowColours(ir0, rgb): DPCT, three colours at a time, from the colour 801E3F0C..801E3F14. */
void Floor_RowColours(u32 *ir0, u32 *rgb);

/* 801E1920 (entry with the camera counter in v0) / 801E1928 */
void Floor_Draw(void)
{
    int row, i, b = 0;
    s32 z;
    u32 *cur, *prev, *pkt;

    if (g_CameraCounter < 0)
        return;
    /* CE 2026-11-19: DRAW's call (801E2838) goes to CE_HammFloorEntry first: no floor while the camera is at or below
     * the plane y = 0 (CE_HammEyeAboveFloor). */
    SetRotMatrix(&g_CameraView);                         /* 8004AFFC -> 80045F4C */
    SetTransMatrix(&g_CameraView);                       /* 8004B08C -> 80045FDC */
    SetColorMatrix(g_LightBlock);                        /* 8004B02C -> 80045F7C */
    for (i = 0; i < 21; i++)
        ((s16 *)0x1F8001F8)[i] = -0x1478 + 0x20C * i;
    z = -0x1478;
    Floor_ProjectRow(z, (s16 *)0x1F8001F8, (u32 *)0x1F8000A8, (u32 *)0x1F800150, (u32 *)0x1F800054);
    prev = (u32 *)0x1F8000A8;
    for (row = 0; row < 20; row++) {
        b ^= 1;
        cur = (u32 *)(0x1F8000A8 + 0x54 * b);
        z += 0x20C;
        Floor_ProjectRow(z, (s16 *)0x1F8001F8, cur, (u32 *)(0x1F800150 + 0x54 * b), (u32 *)0x1F800054);
        Floor_RowColours((u32 *)0x1F800054, (u32 *)0x1F800000);
        pkt = (u32 *)(g_FloorPackets + g_DisplayBuffer * 16000 + row * 800);
        for (i = 0; i < 20; i++, pkt += 10) {
            /* 801E1A74: ONE corner's depth, from buffer 0 whatever the row: alternately this row's or the previous
             * row's corner i. CE 2026-11-19: replaced by CE_HammFloorDepth (all four corners in the window, else
             * CE_HammFloorNear clips the tile). */
            if ((((u32 *)0x1F800150)[i] >> 2) - 0x60 >= 0x1000)
                continue;
            /* 801E1A90: x only (no y test): not all four corners left of the picture, and some corner x < 512 */
            if ((s16)cur[i] < 0 && (s16)cur[i + 1] < 0 && (s16)prev[i] < 0 && (s16)prev[i + 1] < 0)
                continue;
            if (!((s16)cur[i] < 0x200 || (s16)cur[i + 1] < 0x200 || (s16)prev[i] < 0x200 || (s16)prev[i + 1] < 0x200))
                continue;
            pkt[2] = cur[i]; pkt[4] = cur[i + 1]; pkt[6] = prev[i]; pkt[8] = prev[i + 1];
            *(u16 *)((u8 *)pkt + 4) = ((u16 *)0x1F800000)[2 * i];        /* r, g */
            *((u8 *)pkt + 6) = (u8)((u16 *)0x1F800000)[2 * i + 1];      /* b */
            {   /* linked at the depth INIT stored in the packet's spare halfword +0x1E */
                u32 *ot = (u32 *)((u8 *)g_OrderingTable + 0x3FFC - *(u16 *)((u8 *)pkt + 0x1E) * 4);
                pkt[0] = (pkt[0] & 0xFF000000) | (*ot & 0xFFFFFF);
                *ot = (*ot & 0xFF000000) | ((u32)pkt & 0xFFFFFF);
            }
        }
        prev = cur;
    }
}
