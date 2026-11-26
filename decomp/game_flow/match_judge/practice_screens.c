/* practice_screens.c -- Practice's HUD column and result screen as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18): Practice_DrawHud (Game Flow 0x8009DB04..0x8009DD07) and
 * PracticeResult_DrawAndInput (0x8009DDE0..0x8009E2EF), from
 * decomp/game_flow/readable/game_flow/match_end_vs_practice.c and every instruction of the current
 * Studio bytes (no CE edits; each has one caller, 8009E694 and 8009E360). Checked by
 * tools/test_match_judge_decomp.py (PracticeScreensDifferential). Rebuilt for space: every text and
 * number goes through one helper instead of an inline nine-argument call, and the RETRY / QUIT
 * input and branches are the NEW CE helpers in retry_menu.c, shared with the pause menu.
 */
#include "match_bss.h"
#include "retry_menu.h"

extern int  Font_DrawText(int r, int g, int b, int x, int y, int palette, int semi, int font, const char *text); /* exe 8001F970 */
extern int  Font_DrawNumber(int r, int g, int b, int x, int y, int palette, int semi, int font, int value);      /* exe 8001FC48 */
extern void Sfx_Play(int id, int a, int b, int c);   /* exe 8002D230 */
extern const s16 Practice_HudColumnX[2];              /* @0x8009EDF8 */
extern const char Str_LEVEL[];                        /* @0x8008F7FC */
extern const char Str_POINTS[];                       /* @0x8008F804 */
extern const char Str_REST_TIMES[];                   /* @0x8008F80C */
extern const char Str_RESULT[];                       /* @0x8008F818 */
extern const char Str_FINISH_COMBO[];                 /* @0x8008F820 */
extern const char Str_DANCE_RATE[];                   /* @0x8008F830 */
extern const char Str_Percent[];                      /* @0x8008F83C */
extern const char Str_JUST_COMMAND_RATE[];            /* @0x8008F840 */
extern const char Str_RETRY_P[];                      /* @0x8008F854 */
extern const char Str_QUIT_P[];                       /* @0x8008F85C */

/* White text (font 1, no blend) at x, y in palette 0x11 (labels) or 0x12 (numbers). */
static void label(int x, int y, const char *s) { Font_DrawText(0x80, 0x80, 0x80, x, y, 0x11, 0, 1, s); }
static int number(int x, int y, int v) { return Font_DrawNumber(0x80, 0x80, 0x80, x, y, 0x12, 0, 1, v); }

void Practice_DrawHud(void)
{
    MATCH_BSS;
    int s = g_ActiveSide, x = Practice_HudColumnX[s], rest, rest2;

    label(x, 0x3C, Str_LEVEL);
    number(x, 0x50, (u16)g_MatchSide[s].level + 1);
    label(x, 0x6E, Str_POINTS);
    number(x, 0x82, g_Score[s]);
    rest = g_ChartTotalBeats - g_BeatAheadIndex + 1;               /* beats left */
    rest2 = g_ChartTotalBeats - g_ChartSections[-1];
    if (rest2 < rest) rest = rest2;
    label(x, 0xA0, Str_REST_TIMES);
    number(x, 0xB4, (rest + 2) >> 2);                               /* in measures */
}

/* "n %": a rate (signed division, traps on 0 as the original) with its percent sign. */
static void rate(int y, int num, int den)
{
    int w = number(0x78, y, num * 100 / den);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), y, 0x12, 0, 1, Str_Percent);
}

void PracticeResult_DrawAndInput(void)
{
    MATCH_BSS;
    int s = g_ActiveSide, shade;
    u16 pad;

    Font_DrawText(0x80, 0x80, 0x80, 200, 0x18, 0x13, 0, 1, Str_RESULT);
    label(0x78, 0x32, Str_FINISH_COMBO);
    number(0x78, 0x40, g_BigMoveCount[s]);
    label(0x78, 0x56, Str_DANCE_RATE);
    rate(100, g_GoodCount[s], g_DanceRateTotal[s]);
    label(0x78, 0x7A, Str_JUST_COMMAND_RATE);
    rate(0x88, g_PerfectCount[s], g_JustCommandTotal[s]);
    label(0x78, 0x9E, Str_POINTS);
    number(0x78, 0xAC, g_Score[s]);

    pad = g_Pad[s * 4 + 1];                                         /* newly pressed */
    Menu_Choose(pad, 0x8000, 0x2000);                               /* left: RETRY, right: QUIT */
    shade = g_PauseChoice == 0 ? 0x80 : 0x40;
    Font_DrawText(shade, shade, shade, 0x78, 200, 0x14, 0, 1, Str_RETRY_P);
    shade = g_PauseChoice != 0 ? 0x80 : 0x40;
    Font_DrawText(shade, shade, shade, 300, 200, 0x14, 0, 1, Str_QUIT_P);

    if (pad & 0x840) {                                              /* Start or X */
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        Menu_Confirm();                                             /* RETRY or QUIT (retry_menu.c) */
    }
}
