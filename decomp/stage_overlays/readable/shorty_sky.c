/*
 * shorty_sky.c -- the background sprites and backdrop of BAG2 Shorty's stage (stage id 5; BUST2.BIN entry 242 item 0,
 * overlay base 801DB1B8, Studio component Stages/Shorty): 801E1394, called once a frame from 801DB758. Shorty's
 * counterpart of Comet's CometSky_Draw (readable/comet_sky.c).
 *
 * DECOMPILED from the retail USA bytes 2026-11-16 (third session of notes/widescreen_perf_20261115). Readable
 * representation; not built into the disc. Retail logic. The item loop is shown in outline (the same window tests as
 * Comet's, Confirmed against the bytes; the sprite routine 801E17D8 is not decompiled in detail).
 *
 * The retail quirk: the backdrop TILE is added at the end of EACH pass, so it is added twice with identical
 * rectangle, colour and slot. Both copies sit next to each other in ot[0xFFF] (the sprites use ot[0xFFB + pass]),
 * the copy added second is drawn first and the first pass's copy repaints the same pixels. CE adds it in the first
 * pass only (tools/stage_speed/shorty_backdrop_once.S, 801E1760-801E1787): the same picture, one full-width GPU fill
 * less a frame.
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

void Tile_AddRect(const s16 rect[4], const u8 rgb[4], u32 *ot);                       /* 8002E96C */
void ShortySky_AddSprite(s32 r, s32 g, s32 b, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clut,
                         s32 tpage, s32 semi, u32 *ot);                                 /* 801E17D8 (outline) */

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
    window = (s16)((yaw & 0x3FF) - 0x100);
    window_end = (yaw & 0x3FF) + 0x100;

    for (pass = 0; pass < 2; pass++) {
        SkyItem *it;
        for (it = lists[pass]; it->index != 999; it++) {
            /* off = the window at its own position or one turn (0x400) either way, as CometSky_Draw; 9999 = not
             * seen. A seen item: ShortySky_AddSprite(0x80, 0x80, 0x80, it->x - off, screen_y - it->y, it->w,
             * it->h, sprite u/v, clut base + clut_add, tpage, 0, &g_ot[0xFFB + pass]) */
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
