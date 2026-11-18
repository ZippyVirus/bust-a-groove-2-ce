/* hud_popup.c -- HudPopup_JitterGlyph (Game Flow 0x80091C00..0x80091F37) as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18), from decomp/game_flow/readable/game_flow/
 * hud_lamp_meter_and_popups.c and the current Studio bytes (no CE edits; reached only through
 * PopupJitterFns 8009EA9C; its switch table 8008F744 is no longer read). Shakes one letter of a
 * judgement word around its laid-out position and rescales it; the same rand() calls in the same
 * order as the original. Checked by tools/test_match_judge_decomp.py (HudPopupDifferential).
 */
#include "../readable/bag2_game_flow_types.h"

extern int rand(void);

static __attribute__((noinline)) int jitter(int home, int back, int span) { return home - back + rand() % span; }
static __attribute__((noinline)) int scale16(int step, int base) { return (rand() % 16) * step + base; }

void HudPopup_JitterGlyph(PopupGlyph *g, u8 type, u8 index)
{
    int scale;
    switch (type) {
    case 0: case 1: case 2:
        g->y = jitter(g->home_y, 1, 2);
        if (index != 0) goto common;
        scale = type == 2 ? scale16(0x60, 0xE00) : scale16(0x70, 0xE80);   /* first letter larger */
        break;
    case 3:
        g->x = jitter(g->home_x, 1, 3);
        g->y = jitter(g->home_y, 1, 3);
        g->scale = (s16)(scale16(0x40, 0xE00) * 0x73 / 100);
        return;
    case 4: case 5:
        g->x = jitter(g->home_x, 2, 5);
        g->y = jitter(g->home_y, 2, 5);
        if (type == 4 || index != 0) goto common;
        scale = scale16(0x60, 0xF00);
        break;
    default:                                         /* type >= 6: untouched */
        return;
    }
    g->scale = scale;
    return;
common:
    g->scale = scale16(0x40, 0xE00);
}
