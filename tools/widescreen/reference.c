/* WIDESCREEN (Options > TWEAKS), resident frame-end support. New CE code, 2026-11-01.
 *
 * Linked at FINAL addresses, after the global-data relink (tools/widescreen.py installs it
 * from tools/relayout.py into vacated character-table slots). Every address below is the
 * relinked one; the Studio (pre-relink) address is given in the comment.
 *
 * With the setting ON the game is meant to be shown on a 16:9 screen (the TV or emulator
 * stretches the normal 4:3 signal):
 *  - 3D frames (the camera builder 80017A50 ran): the camera's horizontal scale is 1.2
 *    instead of 1.6 (g_ViewAspectX), billboards use 4.8 instead of 6.4 (g_BillboardMagic),
 *    and the HUD, which the game queues in the 4-entry top ordering table, is squeezed by
 *    3/4 about the screen centre, so it keeps its 4:3 proportions.
 *  - every other frame (title, menus, select, VS, loading): the 512-dot image is shown
 *    in 640-dot mode over 1920 of the 2560 scanline cycles, i.e. exactly the central 4:3
 *    of a 16:9 screen; the outer 16 pixels per side fall where a 4:3 TV's overscan was.
 * Space is tight (three slots of 272..288 bytes), so the code favours size.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

#define SAVE_FLAGS   (*(volatile u8 *)0x8005495D)    /* g_Save+0x91 (8004F650 moved to 800548CC); bit 7 */
#define CAMERA_MARK  (*(volatile u16 *)0x8005F982)   /* camera MATRIX pad, 8005E4E2 + 0x14A0 */
#define PRIM_NEXT    (*(u32 *volatile *)0x80052E10)  /* g_PrimNext (not moved) */
#define OT_TOP       (*(u32 *volatile *)0x80070314)  /* g_OrderingTableTop, 8006EE74 + 0x14A0 */
#define PACKETS      0x80082048u                     /* packet buffers 80080BA8 + 0x14A0, 2 x 0x4B80 */
#define PACKET_HALF  0x4B80u
#define IMAGE_END    0x8005F780u                     /* end of the executable image */

enum { ASPECT_4_3 = 0x199A, ASPECT_16_9 = 0x1333 };            /* 1.6 and 1.2 in 4.12 */
enum { DIV5_X32 = 0x66666667, DIV5_X24 = 0x4CCCCCCD };          /* (n<<5)*m>>33 = n*6.4 or n*4.8 */

/* libgpu DISPENV: disp {x,y,w,h}, screen {x,y,w,h}, isinter, isrgb24, pad (20 bytes). */
extern void PutDispEnv(const s16 *), DrawOTagEnv(u32 *, void *);

#define DATA __attribute__((section(".ws_data")))
/* Read by the camera builder (80017CDC) and the five billboard routines (8002DC28 ...). */
u32 g_BillboardMagic DATA = DIV5_X32;
u16 g_ViewAspectX DATA = ASPECT_4_3;
static u16 drawn3d DATA;            /* the frame about to be drawn ran the 3D camera */
static u16 shown3d DATA;            /* ... and the frame about to be shown */
/* The pillarbox DISPENV: VRAM 16..495 of the game's 512x240 buffer in 640-dot mode, over
 * 1920 of the 2560 NTSC scanline cycles, centred (PutDispEnv 800487B8: screen.x counts
 * 4 cycles per 640-mode dot from 620, screen.w is a fraction /256 of the full width). */
/* libgpu80048840 reads env+16 with lw: the halfword array needs word alignment. */
static s16 pillar[10] DATA __attribute__((aligned(4))) = { 16, 0, 640, 240, 79, 0, 192, 0, 0, 0 };

#define FRAME __attribute__((section(".ws_frame"), noinline))

/* The HUD walk is hand-scheduled assembly for space (hud.S); hud_reference.c is its C model. */
extern void CE_WsSqueezeHud(void);

/* Game_Main 8001EAC8: jal PutDispEnv -> here (same argument). */
FRAME void CE_WsPutDispEnv(const s16 *env)
{
    u32 on = SAVE_FLAGS >> 7;
    shown3d = drawn3d;              /* this frame shows the image drawn last frame */
    drawn3d = CAMERA_MARK;
    CAMERA_MARK = 0;
    g_ViewAspectX = ASPECT_4_3 - (-on & (ASPECT_4_3 - ASPECT_16_9));
    g_BillboardMagic = DIV5_X32 - (-on & (DIV5_X32 - DIV5_X24));
    /* Only the game's own 512x240 progressive buffers (not a movie's 24-bit display). */
    if (on && !shown3d && *(const u32 *)(env + 2) == (240u << 16 | 512) && !env[8]) {
        pillar[1] = env[1];         /* which of the two buffers */
        env = pillar;
    }
    PutDispEnv(env);
}

/* Game_Main 8001EB0C: jal DrawOTagEnv -> here (same arguments). */
FRAME void CE_WsDrawOTagEnv(u32 *ot, void *env)
{
    if ((SAVE_FLAGS >> 7) && drawn3d) CE_WsSqueezeHud();
    DrawOTagEnv(ot, env);
}
/* C model of tools/widescreen/hud.S (WIDESCREEN HUD squeeze). New CE code, 2026-11-01.
 * Reference only: the installed routine is the assembly, which fits the vacated slots.
 * Kept in step with hud.S; tools/test_widescreen.py compiles this file for the host and
 * runs both on the same ordering-table fixtures (the assembly through a MIPS model). */
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
#ifndef MEM
#define MEM(a) (*(u32 *)(a))
#endif
#define PRIM_NEXT    (*(u32 **)&MEM(0x80052E10))
#define OT_TOP       (*(u32 **)&MEM(0x80070314))
#define PACKETS      0x80082048u
#define PACKET_HALF  0x4B80u
#define IMAGE_END    0x8005F780u
#define FRAME_PARITY MEM(0x8005FC68) /* Game_Main flipped it before the draw hook */
#define HUD
#define RECTS

/* x' = 256 + (x - 256) * 3/4 for the signed 11-bit x in the low bits of a vertex word. */
HUD static int sx(u32 xy)
{
    int x = (int)(xy << 21) >> 21;
    return 256 + (((x - 256) * 3) >> 2);
}

HUD static u32 squeeze(u32 xy) { return (xy & 0xFFFF0000u) | (sx(xy) & 0xFFFF); }

/* Rectangle (GP0 60h..7Fh) at w; returns the next command. A variable-size sprite that ends
 * its packet becomes a squeezed textured quad from the frame's packet buffer, linked in its
 * place; otherwise sprites keep their size and only their left edge moves. */
RECTS static u32 *rect(u32 *tag, u32 *w, u32 *end, u32 tpage)
{
    u32 cmd = *w >> 24, xy = w[1], *q = PRIM_NEXT;
    u32 *size = w + 2 + ((cmd >> 2) & 1), *next = size + !(cmd & 0x18);
    u32 width = *size & 0x3FF, dy = *size & 0xFFFF0000u;
    int left = sx(xy), right = sx(xy + width);
    u32 x0 = left & 0xFFFF, x1 = right & 0xFFFF;
    u32 first = PACKETS + ((FRAME_PARITY ^ 1) & 1) * PACKET_HALF;
    u32 half = first + PACKET_HALF;
    w[1] = (xy & 0xFFFF0000u) | x0;
    if (cmd & 0x18) return next;                    /* 1, 8, 16: move the corner only */
    if (!(cmd & 4)) {                               /* tile: both edges, unless it */
        int x = (int)(xy << 21) >> 21;              /* spans the screen (fade, flash) */
        if (x <= 0 && x + (int)width >= 511) w[1] = xy;
        else *size = dy | (right - left);
        return next;
    }
    if (next != end || (u32)q < first || (u32)(q + 10) > half) {
        return next;                                /* no room in this frame's buffer */
    }
    PRIM_NEXT = q + 10;
    /* Polygon right/bottom edges are exclusive, unlike the last sampled texel.
     * Saturate endpoint 256, which cannot be represented in an 8-bit UV. */
    width -= (((w[2] & 255) + width) >> 8);
    q[0] = (9u << 24) | (*tag & 0xFFFFFF);
    q[1] = (*w & 0x03FFFFFF) | 0x2C000000;          /* sprite 64h..67h -> quad 2Ch..2Fh */
    q[2] = (xy & 0xFFFF0000u) | x0;
    q[3] = w[2];
    q[4] = (xy & 0xFFFF0000u) | x1;
    q[5] = ((w[2] + width) & 0xFFFF) | tpage << 16;
    q[6] = (xy & 0xFFFF0000u) + dy + x0;
    q[7] = (w[2] & 0xFFFF) + (dy >> 8);
    q[7] -= (q[7] >> 16) << 8; /* exclusive bottom edge; endpoint 256 saturates */
    q[8] = (xy & 0xFFFF0000u) + dy + x1;
    q[9] = q[7] + width;
    /* The packet keeps its earlier commands and continues with the quad. */
    *tag = (u32)(w - tag - 1) << 24 | ((u32)q & 0xFFFFFF);
    return end;
}

/* Squeeze every 2D primitive queued in the top ordering table (the HUD), except primitives
 * whose x extent covers the whole screen (x <= 0 and x >= 511), such as fades. Packets outside
 * the heap (libgpu's own terminator) and commands it does not know are left alone. */
HUD static void squeeze_hud(void)
{
    u32 *tag = OT_TOP + 3, tpage = 0;
    while ((u32)tag != 0x80FFFFFF) {
        u32 *w = tag + 1, *end = w + (*tag >> 24);
        if ((u32)tag >= IMAGE_END) while (w < end) {
            u32 cmd = *w >> 24;
            if (cmd - 0x20 < 0x20) {                /* polygons */
                u32 gouraud = (cmd >> 4) & 1, step = 1 + ((cmd >> 2) & 1) + gouraud;
                int k = cmd & 8 ? 4 : 3, i, low = 0, high = 0;
                w++;
                for (i = 0; i < k; i++) {               /* spans the screen: leave it */
                    int x = (int)(w[i * step] << 21) >> 21;
                    low |= x <= 0; high |= x >= 511;
                }
                if (low && high) w += k * step;
                else do { *w = squeeze(*w); w += step; } while (--k);
                w -= gouraud;
            } else if (cmd - 0x60 < 0x20) {
                w = rect(tag, w, end, tpage);
            } else if (cmd == 0xE1) {
                tpage = *w++ & 0x9FF;               /* a sprite's texture page */
            } else if (cmd < 2 || cmd - 0xE2 < 5) {
                w++;
            } else break;                           /* lines, fills, transfers: stop here */
        }
        tag = (u32 *)((*tag & 0xFFFFFF) | 0x80000000);
    }
}

