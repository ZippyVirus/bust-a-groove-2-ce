/*
 * shorty_sky.c -- the background sprites and backdrop of BAG2 Shorty's stage (stage id 5; BUST2.BIN entry 242 item 0,
 * overlay base 801DB1B8, Studio component Stages/Shorty): 801E1394, called once a frame from 801DB758. Shorty's
 * counterpart of Comet's CometSky_Draw (readable/comet_sky.c).
 *
 * DECOMPILED from the retail USA bytes 2026-11-16 (third session of notes/widescreen_perf_20261115). Readable
 * representation; not built into the disc. Retail logic. The item loop and the sprite routine 801E17D8 are Confirmed
 * against the bytes (2026-11-16: tools/test_stage_speed.py ShortySkyWidescreen runs the retail code against
 * sky_model(), a Python model of this loop, for 40 random worlds).
 *
 * The retail quirk: the backdrop TILE is added at the end of EACH pass, so it is added twice with identical
 * rectangle, colour and slot. Both copies sit next to each other in ot[0xFFF] (the sprites use ot[0xFFB + pass]),
 * the copy added second is drawn first and the first pass's copy repaints the same pixels. CE adds it in the first
 * pass only (tools/stage_speed/shorty_backdrop_once.S, 801E1760-801E1787): the same picture, one full-width GPU fill
 * less a frame.
 *
 * The panorama's rate: one panorama pixel per camera yaw unit (the window is yaw & 0x3FF +-0x100), matched by the
 * developers to the 4:3 view. CE WIDESCREEN (2026-11-16; NEW CE CODE, tools/stage_speed/shorty_sky_window.S and
 * shorty_sky_sprite.S) keeps that match for the wide view, whose 3D scenery moves 3/4 as many pixels per turn:
 *   window = (yaw & 0x3FF) +- 342 instead of +- 256 (CE_ShortySky_Window, called from 801E1494);
 *   ShortySky_AddSprite maps both x edges x' = 256 + (x - 342) * 3 / 4 (y, h, UVs unchanged).
 * Without it the mountains and trees behind the fence ran ahead of the scenery as the camera turned ("the trees
 * follow the camera", user, 2026-11-16). WIDESCREEN off: the same memory as retail (ShortySkyWidescreen).
 */

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s32 x, y, w, h; s16 index; s16 pad; } SkyItem;       /* 20 bytes; a list ends with index 999 */
typedef struct { u16 u, pad0, v, pad1; s32 w, h; u16 clut_add, pad2; } SkySprite;   /* 801E429C, 20 bytes */

extern SkyItem *g_shorty_sky_lists[2];  /* 801DB22C */
extern SkySprite g_shorty_sky_sprites[];/* 801E429C */
extern s16 g_backdrop_rect[4];          /* 801E4384: x, y, w, h */
extern u8 g_backdrop_colour[4];         /* 801E4350: 72 95 2A, mode FF (opaque, no mode packet) */
extern u8 g_strip_tex[];                /* 80055244: +0x44 clut base, +0x46 tpage */
extern s16 g_stage_anchor[];            /* 8005E500: +0x0C x, +0x10 z */
extern s32 g_sky_turning;               /* 8005E4CC: nonzero adds the overlay halfword 801E4A9E to the yaw */
extern u16 g_camera_yaw;                /* 8005E532 */
extern u8 g_CameraView[];               /* 8005E4D0 */
extern u32 *g_ot;                       /* 8006EE88 */
extern u32 g_8005E6B4;                  /* set to 0xCAB85801 after each pass (meaning not established) */

typedef struct {                /* PsyQ POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

extern u8 *g_PrimNext;          /* 80052E10 */
void Tile_AddRect(const s16 rect[4], const u8 rgb[4], u32 *ot);                       /* 8002E96C */
void SetPolyFT4(POLY_FT4 *p);                                                          /* 8004AE6C */
void SetSemiTrans(POLY_FT4 *p, s32 abe);                                               /* 8004AD9C */

/* 801E17D8 (retail; called only from 801E1704). semi: 0 = opaque, else the blend mode + 1. */
void ShortySky_AddSprite(u8 r, u8 g, u8 b, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u16 clut,
                         u8 du, u8 dv, u16 tpage, s32 semi, u32 *ot)
{
    POLY_FT4 *q = (POLY_FT4 *)g_PrimNext;

    g_PrimNext += sizeof(POLY_FT4);
    SetPolyFT4(q);
    if (semi != 0) {
        SetSemiTrans(q, 1);
        tpage |= ((s16)semi - 1) * 0x20;
    }
    q->r0 = r; q->g0 = g; q->b0 = b;
    q->clut = clut; q->tpage = tpage;
    q->u0 = u;      q->v0 = v;
    q->u1 = u + du; q->v1 = v;
    q->u2 = u;      q->v2 = v + dv;
    q->u3 = u + du; q->v3 = v + dv;
    q->x0 = x;     q->y0 = y;
    q->x1 = x + w; q->y1 = y;
    q->x2 = x;     q->y2 = y + h;
    q->x3 = x + w; q->y3 = y + h;
    /* addPrim(ot, q) */
    q->tag = (q->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)q & 0x00FFFFFF);
}

/* 801E1394 */
void ShortySky_Draw(void)
{
    SkyItem *lists[2];          /* sp+0x40 */
    s32 vec[3];                 /* sp+0x48: anchor x, 0, anchor z, ApplyMatrixLV in place */
    s32 screen_y, window, window_end, pass;
    u16 yaw;

    lists[0] = g_shorty_sky_lists[0];
    lists[1] = g_shorty_sky_lists[1];
    /* ApplyMatrixLV, x and z times 7, SetRotMatrix/SetTransMatrix(g_CameraView), RotTransPers: screen_y = sy */
    yaw = g_sky_turning ? -g_camera_yaw - *(u16 *)0x801E4A9E : -g_camera_yaw;
    window = (s16)((yaw & 0x3FF) - 0x100);      /* CE WIDESCREEN: +-342 (CE_ShortySky_Window) */
    window_end = (yaw & 0x3FF) + 0x100;

    for (pass = 0; pass < 2; pass++) {
        SkyItem *it;
        for (it = lists[pass]; it->index != 999; it++) {
            SkySprite *sp = &g_shorty_sky_sprites[it->index];
            s32 off = 9999;                     /* the window that sees the item, here or one turn (0x400) away */
            if (window < it->x + 2 * sp->w && it->x < window_end)
                off = window;
            if (window < it->x + 2 * sp->w + 0x400 && it->x + 0x400 < window_end)
                off = (s16)(window - 0x400);
            if (window < it->x + 2 * sp->w - 0x400 && it->x - 0x400 < window_end)
                off = (s16)(window + 0x400);
            if (off != 9999)
                ShortySky_AddSprite(0x80, 0x80, 0x80, it->x - off, screen_y - it->y, it->w, it->h, sp->u, sp->v,
                                    *(u16 *)&g_strip_tex[0x44] + sp->clut_add, sp->w - 1, sp->h - 1,
                                    *(u16 *)&g_strip_tex[0x46], 0, &g_ot[0xFFB + pass]);
        }
        g_backdrop_rect[0] = 0;
        g_backdrop_rect[1] = screen_y;
        g_backdrop_rect[2] = 0x200;
        g_backdrop_rect[3] = 0xF0 - screen_y;
        if (screen_y <= 0)                      /* (s16)screen_y << 16 at sp+0x74 */
            g_backdrop_rect[1] = 0;
        if (g_backdrop_rect[3] <= 0)
            g_backdrop_rect[3] = 0;
        Tile_AddRect(g_backdrop_rect, g_backdrop_colour, &g_ot[0xFFF]);   /* CE: first pass only */
        g_8005E6B4 = 0xCAB85801;
    }
}
