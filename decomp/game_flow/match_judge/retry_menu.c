/* retry_menu.c -- the pause menu and the RETRY / QUIT choice it shares with Practice's result screen,
 * as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18), from decomp/game_flow/readable/game_flow/
 * flow_pause_sound_gauge.c and every instruction of the current Studio bytes (retail, no CE edits):
 *   80097384 Pad_ReadPressedCheckConnected (body Pad_PressedConnected; the HUD unit's
 *            Hud_UpdateScorePanelColors calls the native entry, which keeps a j-veneer, the pause routines
 *            call the body)
 *   8009747C Pause_CheckOpen (GameFlow_Update, Practice_Update, VsMatch_Update 8009D718)
 *   8009752C Pause_UpdateMenu (Match_UpdateFrame 8009A0A0)
 * Menu_Choose and Menu_Confirm are NEW CE helpers: the original repeats this input handling and the
 * RETRY / QUIT branches inline in Pause_UpdateMenu and PracticeResult_DrawAndInput (8009DDE0, now
 * practice_screens.c); one implementation now serves both, each caller keeping its own order of the
 * flow-variable stores. Checked by tools/test_match_judge_decomp.py (RetryMenuDifferential,
 * PracticeScreensDifferential). Rebuilt for space.
 */
#include "match_bss.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "retry_menu.h"

#define g_PadStatus         ARR(u16, 0x800606FCu)
#define g_BeatTick          AT(u8, 0x8005FB40u)
#define g_BarTick           AT(u8, 0x8005FBC9u)
#define g_BeatAheadTick     AT(u8, 0x8005FBF6u)
#define g_PauseActive       AT(s8, 0x8005FC07u)

extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern void Sfx_Play(int id, int a, int b, int c);
extern void Sfx_StopAll(void);
extern void Sound_CloseBanksFrom(int handle);
extern void Sound_SetMixLevel(int l, int r);
extern void Frame_EndCleanup(void);
extern void Match_ReplayReset(void);
extern void Xa_RequestFade(int v);
extern void RetryMenu_Draw(u8 selection);          /* HUD unit; the native passes the choice with lbu */

/* A standard (4) or analog (7) pad with no error byte. */
static int pad_ok(u16 st) { return (st & 0xFF) == 0 && ((st >> 12) == 4 || (st >> 12) == 7); }

int Pad_PressedConnected(u32 *pressed)
{
    MATCH_BSS;
    int s = g_ActiveSide;
    if (g_GameType == 2) {                         /* VS: either pad, both connected */
        /* CE (candidate 2026-11-20, tools/versus_cpu_pad_check.py; in this C since the 2026-11-22 merge): while P2 is
         * the locked VERSUS CPU (VERSUS_CPU[0] = 2, exe 8001F7DE, initialised data the relink does not move), only
         * controller 1 counts, for both its pressed buttons and the connected test */
#if BAG2CE
        if (*(volatile u8 *)0x8001F7DEu == 2) {
            *pressed = g_Pad[1];
            return pad_ok(g_PadStatus[0]);
        }
#endif
        *pressed = g_Pad[1] | g_Pad[5];
        return pad_ok(g_PadStatus[0]) && pad_ok(g_PadStatus[1]);
    }
    *pressed = g_Pad[s * 4 + 1];
    return pad_ok(g_PadStatus[s]);
}

/* NEW CE helper. Select RETRY (first) or QUIT (second) unless both directions are pressed; the cursor
 * sound when the choice changed. Returns nonzero when it changed. */
int Menu_Choose(u32 pressed, u32 first, u32 second)
{
    MATCH_BSS;
    s8 old = g_PauseChoice;
    if ((pressed & (first | second)) != (first | second)) {
        if (pressed & first) g_PauseChoice = 0;
        else if (pressed & second) g_PauseChoice = 1;
    }
    if (old == g_PauseChoice) return 0;
    Sfx_Play(0x18, -1, -1, -1);
    return 1;
}

/* NEW CE helper. RETRY reloads the match without the scene; QUIT leaves for the title (state 6). */
void Menu_Confirm(void)
{
    MATCH_BSS;
    Frame_EndCleanup();
    if (g_PauseChoice == 0) {
        Sfx_StopAll();
        Sfx_Play(0x17, -1, -1, -1);
        g_RetryRequested = 1;
        Match_ReplayReset();
    } else {
        Sound_CloseBanksFrom(2);
        Sfx_Play(0x17, -1, -1, -1);
        g_UnknownE6B4 = 1;
        Sound_SetMixLevel(0, 0);
        g_GlobalState = 33;
        g_NextOverlayMode = 4;
        g_NextState = 6;
    }
}

void Pause_CheckOpen(void)
{
    MATCH_BSS;
    u32 pressed;
    int ok;
    if (g_PauseActive) return;
    ok = Pad_PressedConnected(&pressed);
    if (!(pressed & 0x800) && ok == 1) return;     /* Start, or a pad came loose */
    Xa_RequestFade(0x3C);
    Sfx_StopAll();
    Sfx_Play(0x10B, -1, -1, -1);
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_FlowSubStep = 0;
    g_PauseActive = 1;
    g_PauseChoice = 0;
}

void Pause_UpdateMenu(void)
{
    MATCH_BSS;
    u32 pressed;
    g_FlowSubStep += g_FrameStep;
    Pad_PressedConnected(&pressed);
    if (Menu_Choose(pressed, 0x1000, 0x4000))      /* up: RETRY, down: QUIT */
        g_FlowSubStep = 0;
    RetryMenu_Draw((u8)g_PauseChoice);
    if (pressed & 0x840) {                         /* Start or X */
        Menu_Confirm();
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
    }
}
