/* Readable sprite reconstruction, diagnostic only. The build compiles this
 * file but does not replace these entries yet. Packet order and coordinate
 * truncation follow the current retail instructions, not a new UI design. */
#include "options.h"
#include "../../character_select/readable/bag2_select_externals.h"

void Options_DrawSolidRect(int r, int g, int b, int x, int y, int w, int h, int semi);
void Options_DrawScaled(u8 r, u8 g, u8 b, s16 x, s16 y, u8 u, u8 v,
    u16 clut, int source_w, s16 source_h, u16 w, s16 h,
    u16 tpage, int semi, int centered, u32 *ot);

/* NOTATION: the repeated 28-byte DR_TPAGE + SPRT construction. */
static void sprite(TimSprite *image, int x, int y, int du, int dv,
                   int w, int h, int palette, int r, int g, int b)
{
    DR_TPAGE *mode = (DR_TPAGE *)RAM(u8 *, 0x80052E10);
    SPRT *packet = (SPRT *)(mode + 1);
    u32 *ot = RAM(u32 *, 0x8006EE88);
    RAM(u8 *, 0x80052E10) += 28;
    SetSprt(packet);
    packet->r0 = r; packet->g0 = g; packet->b0 = b;
    packet->x0 = x; packet->y0 = y;
    packet->u0 = image->u + du; packet->v0 = image->v + dv;
    packet->clut = image->clut + palette * 64;
    packet->w = w; packet->h = h;
    SetDrawTPage(mode, 1, 1, image->tpage);
    packet->tag = (packet->tag & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)packet & 0xFFFFFF);
    mode->tag = (mode->tag & 0xFF000000) | ((u32)packet & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)mode & 0xFFFFFF);
}

/* 80095E90. Menu 0 is the main list. The pulse tables contain 18 s16 values.
 * The old tick is tested AFTER drawing, BEFORE incrementing. Do not shorten
 * the table or move the test ahead of drawing without reviewing every index. */
void Options_DrawCursor(int menu)
{
    TimSprite *image = (TimSprite *)0x8009BFE8;
    int row = OPT_S8(0x80191AD5 + menu);
    int offset = row * 8 + menu * 48;
    int x = OPT_S16(0x8009C454 + offset), y = OPT_S16(0x8009C458 + offset);
    int tick = g_OptionsCursorTick, index = tick >> 1;
    int w, h;
    if (!g_OptionsCursorMode) {
        sprite(image, x, y, 0, 0, 16, 16, 0, 128, 128, 128);
        return;
    }
    if (g_OptionsCursorMode != 1 && g_OptionsCursorMode != 2) return;
    w = OPT_S16(0x8009C51C + index * 2);
    h = OPT_S16(0x8009C540 + index * 2);
    if (g_OptionsCursorMode == 2) {
        w = (s16)(tick + w - 32); if (w < 0) w = 0;
        h = (s16)(tick + h - 32); if (h < 0) h = 0;
        y = (s16)(y - 16 + index);
    }
    Options_DrawScaled(128, 128, 128, x, y, image->u, image->v,
        image->clut, 16, 16, w, h, image->tpage, 0, 1, RAM(u32 *, 0x8006EE88));
    g_OptionsCursorTick = tick + (g_OptionsCursorMode == 1 ? 2 : 1);
    if (tick > 32) g_OptionsCursorMode = 0;
}

/* 80096990. Width and height describe the INNER area: the visible frame
 * extends 8 pixels on every side. A caller's 42x10 is 58x26 overall. */
void Readable_Options_DrawPopupFrame(int x, int y, s16 inner_w, int inner_h,
                            u8 r, u8 g, u8 b, u8 palette)
{
    TimSprite *image = (TimSprite *)0x8009C0A8;
    int ix = (s16)(x + 8), iy = (s16)(y + 8);
    int right = (s16)(x + inner_w + 8), bottom = (s16)(y + inner_h + 8);
    u16 clut = image->clut + palette * 64;
    Options_DrawSolidRect(216, 216, 216, ix, iy, inner_w, (s16)inner_h, 0);
    sprite(image, x, y, 0, 0, 8, 8, palette, r, g, b);
    sprite(image, right, y, 24, 0, 8, 8, palette, r, g, b);
    sprite(image, x, bottom, 0, 24, 8, 8, palette, r, g, b);
    sprite(image, right, bottom, 24, 24, 8, 8, palette, r, g, b);
    Options_DrawScaled(r,g,b,ix,y,image->u+8,image->v,clut,8,8,inner_w,8,
        image->tpage,0,0,RAM(u32 *,0x8006EE88));
    Options_DrawScaled(r,g,b,ix,bottom,image->u+8,image->v+24,clut,8,8,inner_w,8,
        image->tpage,0,0,RAM(u32 *,0x8006EE88));
    Options_DrawScaled(r,g,b,x,iy,image->u,image->v+8,clut,8,8,8,inner_h,
        image->tpage,0,0,RAM(u32 *,0x8006EE88));
    Options_DrawScaled(r,g,b,right,iy,image->u+24,image->v+8,clut,8,8,8,inner_h,
        image->tpage,0,0,RAM(u32 *,0x8006EE88));
}
