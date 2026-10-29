/* Readable reconstruction, diagnostic only for now. Evidence: raw/studio
 * 80097538, 800976E0, 80097888, 80097920. No guessed input-repeat abstraction:
 * the native code increments its timer only while the direction is held. */
#include "options.h"

static void cursor_move(int menu, int down, int repeated)
{
    volatile s8 *row = (volatile s8 *)(0x80191AD5 + menu);
    u8 last = OPT_U8(0x8009C3AC + menu);
    if (down)
        *row = *row == last ? 0 : *row + 1;
    else
        *row = *row == 0 ? last : *row - 1;
    OPT_S32(0x80191B28) = repeated;
    OPT_S32(0x80191B30) = 0;
    OPT_S32(0x80191B34) = 0;
    if (!g_OptionsPopupState) {
        g_OptionsCursorMode = 1;
        g_OptionsCursorTick = 0;
    }
    Sound_PlayEffect(0x200, -1, -1, -1);
}

static void wrapped_input(int menu, int down)
{
    unsigned bit = down ? 0x4000 : 0x1000;
    u16 pressed = (u16)((OPT_U16(0x8005FD62) & bit) + (OPT_U16(0x8005FD6A) & bit));
    u16 held = (u16)((OPT_U16(0x8005FD60) & bit) + (OPT_U16(0x8005FD68) & bit));
    if (pressed) {
        cursor_move(menu, down, 0);
    } else if (held) {
        int old_tick = OPT_S32(0x80191B30);
        OPT_S32(0x80191B30) = old_tick + 1;
        if (old_tick >= 20 - OPT_S32(0x80191B28) * 10)
            cursor_move(menu, down, 1);
    }
}
/* 80097538, 800976E0: wrap and repeat, first delay 20 then 10 ticks. */
void Options_InputUp(int menu) { wrapped_input(menu, 0); }
void Options_InputDown(int menu) { wrapped_input(menu, 1); }

/* 80097888, 80097920: clamped popup movement, no repeat-delay counter. */
void Options_PopupInputUp(int menu)
{
    if ((OPT_U16(0x8005FD62) | OPT_U16(0x8005FD6A) |
         OPT_U16(0x8005FD60) | OPT_U16(0x8005FD68)) & 0x1000) {
        volatile s8 *row = (volatile s8 *)(0x80191AD5 + menu);
        if (*row) { --*row; Sound_PlayEffect(0x200, -1, -1, -1); }
    }
}
void Options_PopupInputDown(int menu)
{
    if ((OPT_U16(0x8005FD62) | OPT_U16(0x8005FD6A) |
         OPT_U16(0x8005FD60) | OPT_U16(0x8005FD68)) & 0x4000) {
        volatile s8 *row = (volatile s8 *)(0x80191AD5 + menu);
        if (*row != OPT_U8(0x8009C3AC + menu)) {
            ++*row; Sound_PlayEffect(0x200, -1, -1, -1);
        }
    }
}
