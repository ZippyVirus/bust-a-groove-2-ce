/*
 * comet_sky.c -- the background sprites of Comet's stage (stage id 2; BUST2.BIN entry 233 item 0, overlay base
 * 801DB1B8, Studio component Stages/Comet): 801E2360, called once a frame from the effects pass 801DB5D0.
 *
 * DECOMPILED from the retail USA bytes 2026-11-15 (second session of notes/widescreen_perf_20261115). Readable
 * representation; not built into the disc. Retail logic. In CE the item loop 801E246C-801E2827 is replaced by
 * tools/stage_speed/comet_sky_items.S (new code, the same memory effects; tools/test_stage_speed.py); the setup and
 * the tail stay retail.
 *
 * The sprites live on a cylinder of 0x400 units that turns with the camera yaw: a sprite is drawn when it overlaps the
 * 0x200-wide window [w, w + 0x200) at its own position or one turn (0x400) ahead or behind, the last match winning.
 * Each is a grey (0x64) POLY_FT4 linked at the very back of the ordering table (ot[0xFFF]).
 */

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct {                /* one placed sprite, 20 bytes; a list ends with index 999 */
    s32 x;                      /* +0x00 position on the cylinder (low 16 bits also the screen offset) */
    s32 y;                      /* +0x04 height above the anchor */
    s32 w, h;                   /* +0x08, +0x0C on-screen size */
    s16 index;                  /* +0x10 into g_sky_sprites */
    s16 pad;
} SkyItem;

typedef struct {                /* 801E3FE8, 20 bytes */
    s32 u, v, w, h;             /* texture rectangle (low bytes used for UVs; 2 w for the window test) */
    u16 clut_add;               /* +0x10 */
    u16 pad;
} SkySprite;

extern SkyItem *g_sky_lists[2];     /* 801DB2D0 */
extern SkySprite g_sky_sprites[];   /* 801E3FE8 */
extern u8 g_stage_tex[];            /* 80054E54: +0xA4 clut base, +0xA6 tpage */
extern s16 g_stage_anchor[];        /* 8005E500: +0x0C x, +0x10 z of the stage anchor */
extern u16 g_camera_yaw;            /* 8005E532 */
extern u8 *g_PrimNext;                /* 80052E10 */
extern u32 *g_ot;                   /* 8006EE88 */
extern u8 g_stage_view[];           /* 8005E4D0 */

/* 801E2360 */
void CometSky_Draw(void)
{
    SkyItem *lists[2];          /* sp+0x10 (copied from 801DB2D0) */
    s32 v[3];                   /* sp+0x18: anchor x, 0, anchor z (ApplyMatrixLV in place) */
    SVECTOR p;                  /* sp+0x28 */
    s16 sxy[2];                 /* sp+0x30 */
    s32 depth_q, flag;          /* sp+0x40, sp+0x44 (unused) */
    s32 window, window_end, screen_y, pass;

    lists[0] = g_sky_lists[0];
    lists[1] = g_sky_lists[1];
    v[0] = g_stage_anchor[6]; v[1] = 0; v[2] = g_stage_anchor[8];
    ApplyMatrixLV(v, v);                                /* 8004540C */
    p.vx = (s16)(v[0] * 7); p.vy = 0; p.vz = (s16)(v[2] * 7);
    SetRotMatrix(g_stage_view);
    SetTransMatrix(g_stage_view);
    RotTransPers(&p, (s32 *)sxy, &depth_q /* sp+0x40 */, &flag /* sp+0x44 */);   /* 800460AC */
    screen_y = sxy[1];
    window = (s16)(((-g_camera_yaw) & 0x3FF) - 0x100);
    window_end = ((-g_camera_yaw) & 0x3FF) + 0x100;

    for (pass = 0; pass < 2; pass++) {                  /* 801E246C-801E2827: replaced in CE */
        SkyItem *it;
        for (it = lists[pass]; it->index != 999; it++) {
            SkySprite *s = &g_sky_sprites[it->index];
            s32 off = 9999;
            u8 *q;

            if (window < it->x + 2 * s->w && it->x < window_end)
                off = window;
            if (window < it->x + 2 * s->w + 0x400 && it->x + 0x400 < window_end)
                off = (s16)(window - 0x400);
            if (window < it->x + 2 * s->w - 0x400 && it->x - 0x400 < window_end)
                off = (s16)(window + 0x400);
            if (off == 9999)
                continue;

            q = g_PrimNext;
            g_PrimNext += 0x28;
            SetPolyFT4(q);                              /* len 9, code 0x2C */
            q[4] = q[5] = q[6] = 0x64;
            *(u16 *)(q + 0x0E) = *(u16 *)(g_stage_tex + 0xA4) + s->clut_add;
            *(u16 *)(q + 0x16) = *(u16 *)(g_stage_tex + 0xA6);
            q[0x0C] = s->u;              q[0x0D] = s->v;
            q[0x14] = s->u + s->w - 1;   q[0x15] = s->v;
            q[0x1C] = s->u;              q[0x1D] = s->v + s->h - 1;
            q[0x24] = s->u + s->w - 1;   q[0x25] = s->v + s->h - 1;
            *(s16 *)(q + 0x08) = it->x - off;           *(s16 *)(q + 0x0A) = screen_y - it->y;
            *(s16 *)(q + 0x10) = it->x - off + it->w;   *(s16 *)(q + 0x12) = screen_y - it->y;
            *(s16 *)(q + 0x18) = it->x - off;           *(s16 *)(q + 0x1A) = screen_y - it->y + it->h;
            *(s16 *)(q + 0x20) = it->x - off + it->w;   *(s16 *)(q + 0x22) = screen_y - it->y + it->h;
            /* addPrim(&g_ot[0xFFF], q) */
            *(u32 *)q = (*(u32 *)q & 0xFF000000) | (g_ot[0xFFF] & 0x00FFFFFF);
            g_ot[0xFFF] = (g_ot[0xFFF] & 0xFF000000) | ((u32)q & 0x00FFFFFF);
        }
    }

    /* tail (801E2828): a backdrop rectangle from the anchor's screen y down to y 240 (at least 1 line), 512 wide,
     * drawn by 8002E96C with the colour record at 801E4344 at the back of the ordering table */
    {
        s16 rect[4] = { 0, (s16)screen_y, 0x200, (s16)(0xF0 - screen_y) };
        if (rect[3] < 0)
            rect[3] = 1;
        Stage_DrawBackRect(rect /* via sp+0x38 */, (void *)0x801E4344, g_ot + 0xFFF);
    }
}
