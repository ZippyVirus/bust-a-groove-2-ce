/* match_flow.c -- the per-frame flow of a match, its end steps, Fever Time, Practice's update and the
 * looping crowd-sound envelope, as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18), from decomp/game_flow/readable/game_flow/
 * flow_pause_sound_gauge.c, hud_score_and_match_setup.c and match_end_vs_practice.c, checked against
 * every instruction of the current Studio bytes (retail; no CE edits in these ranges):
 *   80096E04 GameFlow_Update (state 15; exe state table 8004F7B4)    800966A4 Match_Update (its only caller)
 *   800988CC MatchEnd_DecideWinner        80098F04 MatchEnd_WaitIdleAndBranch
 *   80099190 FeverTime_Update                                         (match steps 4, 5, 7, Match_UpdateFrame)
 * FeverTime_Begin (8009901C) stays native: tools/bag1_fever.py's design keeps it byte-for-byte retail and
 * the port gate checks its call sites (test_ported_end_shots.FeverTheme.test_feverbegin_stays_retail).
 *   8009E5D0 Practice_Update (state 23)   8009E2F0 PracticeResult_Update (its only caller)
 *   80097834 LoopSfx_UpdateFade (also called by the main executable, 8001E734)
 * Every entry except Match_Update and PracticeResult_Update keeps a j-veneer; DecideWinner's switch
 * table 8008F7A4 is no longer read. Checked by tools/test_match_judge_decomp.py (MatchFlowDifferential).
 * Rebuilt for space.
 */
#include "match_bss.h"

#define g_WaitCondE520      AT(s32, 0x8005E520u)
#define g_XaWaitStart       AT(s32, 0x8005F7C4u)
#define g_MatchMusicStarted AT(s8, 0x8005F7C8u)
#define g_ChartScoringBeats AT(s16, 0x8005F7D8u)
#define g_BeatTick          AT(u8, 0x8005FB40u)
#define g_ChartFirstBeatFrame AT(s16, 0x8005FB5Au)
#define g_LoopSfxFadeMode   AT(s16, 0x8005FB62u)
#define g_ChallengerFlag    AT(s8, 0x8005FB71u)
#define g_PlayerCharacter   ARR(s32, 0x8005FB90u)
#define g_FeverMode         AT(s8, 0x8005FBB0u)
#define g_LoopSfxFadeDuration AT(s16, 0x8005FBB2u)
#define g_LoopSfxFadeElapsed AT(s16, 0x8005FBBAu)
#define g_RouteBranchFlagA  AT(s8, 0x8005FBD8u)
#define g_LoopSfxFadeStart  AT(u8, 0x8005FBF0u)
#define g_MatchFinished     AT(s8, 0x8005FC02u)
#define g_PauseActive       AT(s8, 0x8005FC07u)
#define g_LoopSfxFadeTarget AT(u8, 0x8005FC0Bu)
#define g_ContinueCount     AT(s8, 0x8005FC0Cu)
#define g_LoopSfxVolume     AT(u8, 0x8005FC10u)
#define g_LoopSfxFadeEnd    AT(u8, 0x8005FC83u)
#define g_SideAnimCtrl      ARR(u8, 0x80060CC8u)    /* 0x98 per side */

extern u8 *g_StageObject;                    /* @0x8008A2C8 byte 0 = stage number */
extern s16 g_XaTrackPlaying;                 /* @0x8008A350 -1 none */
extern s32 g_XaClock;                        /* @0x8008A354 */
extern s32 g_ContinueTimer;                  /* @0x801CC4D0 */
extern s8 g_StageSkipEnabled;                /* @0x801CC4D4 */
extern s8 g_MatchEndReady[2];                /* @0x801CC4D8 */
extern s16 g_ResultClip[2];                  /* @0x801CC4F8 */
extern u8 *g_PracticeRecord;                 /* @0x801CC500 entries {u16 time, s16 clip, u32 param}; +0x800 count, +0x804 replay index */
extern s32 g_PracticeResultFade;             /* @0x801CC504 */
extern s8 g_PracticeCommentPlayed;           /* @0x801CC508 */
extern s8 g_Stage11Side;                     /* @0x801EA08C (stage 11 overlay) */
extern const u16 g_WinnerVoiceId[];          /* @0x8005279C per character (moved by tools/native_tables.py) */
extern const u8 g_WinPoseCount[];            /* @0x80052B5C per character (moved by tools/native_tables.py) */
extern char **const g_ChallengerTextSets[];  /* @0x80052B40 */
extern const s16 g_SinTable[];               /* @0x8004F800 */
extern u16 g_SoundSlots[];                   /* @0x8006EEE8 4 halfwords per slot, [0] = id playing */
extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern u32 *g_OrderingTableTop;              /* @0x8006EE74 */
extern u32 *g_PrimNextPtr;                   /* @0x80052E10 */
extern const u8 MatchEnd_WinnerPoseFlags[3][2]; /* @0x8009ED24 */

extern int  rand(void);
extern int  Font_DrawText(int r, int g, int b, int x, int y, int palette, int semi, int font, const char *text);
extern int  Font_TextWidth(const char *text, int font);
extern void Sfx_Play(int id, int a, int b, int c);
extern void SetSemiTrans(void *p, int on);
extern void SetDrawTPage(void *p, int dfe, int dtd, int tpage);  /* exe 8004AF6C */
extern void SetTile(void *p);                                     /* exe 8004AEEC */
extern void Xa_Update(int wait);                                  /* exe 80035AA8 */
extern void Xa_RequestFade(int v);                                /* exe 80035A80 */
extern void Sound_UpdateVoiceSlots(void);                         /* exe 8002CFCC */
extern void Frame_Begin(void);                                    /* exe 8002C7F0 */
extern void Sfx_PlayInSlot(int slot, int id, int a, int b, int c); /* exe 8002D050 */
extern void Sfx_SetSlotVolume(int slot, int l, int r);            /* exe 8002D3C0 */
extern int  Actor_GetAnimStatus(void *ctrl);                      /* exe 80027A80 */
extern void Actor_RequestClip(void *ctrl, int mode, int clip, int speed, u32 param); /* exe 80027B10 */
extern void Exe_FrameUpdateA(void);                               /* exe 8001361C */
extern void Exe_FrameUpdateB(void);                               /* exe 8002F1EC */
extern void Match_Prepare(void);                                  /* Game Flow natives */
extern void GameFlow_FinishMatch(void);
extern void Match_UpdateFrame(void);
extern void Pause_CheckOpen(void);
extern void Continue_DrawCountdown(u8 count);              /* the native passes the digit with lbu */
extern void Continue_DrawGameOver(void);
extern void Hiro_PlayVoice(int side);
extern void LoopSfx_FadeSwell(s16 duration, u8 peak, u8 end);
extern void LoopSfx_FadeDown(s16 duration, u8 target);
extern void Hud_DrawJitterWord(void);
extern void Practice_LoadScene(void);
extern void Practice_ExitToMenu(void);
extern void Practice_DrawHud(void);
extern void PracticeResult_StartReplayMusic(void);
extern void PracticeResult_WaitReplayEnd(void);
extern void PracticeResult_ResetChoice(void);
extern void PracticeResult_DrawAndInput(void);

void LoopSfx_UpdateFade(void)
{
    MATCH_BSS;
    int t, dur, v;
    u32 base;
    if (g_LoopSfxFadeMode == -1) return;
    t = ++g_LoopSfxFadeElapsed;
    dur = g_LoopSfxFadeDuration;
    if (t > dur) goto stop;
    if (g_LoopSfxFadeMode == 1) {                  /* rise to the target */
        if (g_LoopSfxFadeTarget <= g_LoopSfxVolume) goto stop;
        base = g_LoopSfxFadeStart;
        v = (t << 12) / dur * (g_LoopSfxFadeTarget - base);
    } else if (g_LoopSfxFadeMode == 0) {           /* swell: start -> peak -> end */
        int half = dur / 2;
        if (t >= half) {
            v = (0x1000 - ((t - half) << 12) / half) * (g_LoopSfxFadeTarget - g_LoopSfxFadeEnd);
            base = g_LoopSfxFadeEnd;
            goto apply;
        }
        if (g_LoopSfxFadeTarget <= g_LoopSfxVolume) return;
        base = g_LoopSfxFadeStart;
        v = (t << 12) / half * (g_LoopSfxFadeTarget - base);
    } else if (g_LoopSfxFadeMode == 2) {           /* fall to the target */
        if (g_LoopSfxVolume <= g_LoopSfxFadeTarget) goto stop;
        base = g_LoopSfxFadeEnd;
        v = (0x1000 - (t << 12) / dur) * (g_LoopSfxFadeStart - base);
    } else
        return;
apply:                                             /* slot 15 left only, slot 16 right only */
    if (v < 0) v += 0xFFF;
    v = (v >> 12) + base;
    Sfx_SetSlotVolume(0x0F, (s16)v, 0);
    Sfx_SetSlotVolume(0x10, 0, (s16)v);
    g_LoopSfxVolume = v;
    return;
stop:
    g_LoopSfxFadeMode = -1;
}

/* Full-screen subtractive tile of the given level on ordering-table slot `slot` (inline twice in the
 * original: the challenger banner and the Practice result screen). */
static void shade(int level, int slot)
{
    u32 *mode = g_PrimNextPtr, *tile = mode + 2, *ot = g_OrderingTableTop + slot;
    g_PrimNextPtr = mode + 6;
    SetDrawTPage(mode, 1, 1, 0x40);
    SetTile(tile);
    SetSemiTrans(tile, 1);
    ((u8 *)tile)[4] = ((u8 *)tile)[5] = ((u8 *)tile)[6] = level;
    ((s16 *)tile)[4] = 0; ((s16 *)tile)[5] = 0;
    ((s16 *)tile)[6] = 0x200; ((s16 *)tile)[7] = 0xF0;
    *tile = (*tile & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)tile & 0xFFFFFF);
    *mode = (*mode & 0xFF000000) | ((u32)tile & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)mode & 0xFFFFFF);
}

/* The common head of the state-15 and state-23 frames. */
static void frame_head(void)
{
    MATCH_BSS;
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
}

/* Phase 1 of state 15: the match, then the CONTINUE countdown (match step 8). */
static void Match_Update(void)
{
    MATCH_BSS;
    s8 before;
    u16 pressed;
    Match_UpdateFrame();
    if (!g_MatchMusicStarted || g_FlowStep != 8) return;
    if (g_ContinueCount < 0) {                     /* first frame: count from 9 */
        g_ContinueCount = 9;
        g_FlowSubStep = 0;
        g_ContinueTimer = 60;
    }
    before = g_ContinueCount;
    pressed = g_Pad[g_ActiveSide * 4 + 1];
    if (g_FlowSubStep == 0) {
        int k;
        if (pressed & 0x800) {                     /* Start: retry */
            g_RetryRequested = 1;
            g_FlowPhase = 2;
        } else {
            g_ContinueTimer -= g_FrameStep;
            if (g_ContinueTimer < 1 || (pressed & 0xF0)) {
                g_ContinueCount--;
                g_ContinueTimer = 60;
            }
            if (g_ContinueCount < 1) {
                g_FlowSubStep = 1;
                g_ContinueTimer = 120;
            }
            if (before != g_ContinueCount) Sfx_Play(0x0E, -1, -1, -1);
        }
        Continue_DrawCountdown((u8)g_ContinueCount);
        for (k = 0; k < g_FrameStep; k++)
            if ((rand() & 0x3F) == 0) Hiro_PlayVoice(g_ActiveSide);
    } else if (g_FlowSubStep == 1) {
        g_ContinueTimer -= g_FrameStep;
        if (g_ContinueTimer < 1 || (pressed & 0x800)) g_FlowSubStep = 2;
        Continue_DrawGameOver();
    } else
        g_FlowPhase = 2;
}

void GameFlow_Update(void)
{
    MATCH_BSS;
    int s;
    frame_head();
    if (g_FlowPhase != 1) {
        if (g_FlowPhase == 2) GameFlow_FinishMatch();
        else if (g_FlowPhase == 0) Match_Prepare();
        return;
    }
    Match_Update();
    s = g_ActiveSide;
    if (g_ChallengerFlag == 0) {
        if (g_StageSkipEnabled && !g_PauseActive && g_FlowStep < 4 &&
            (g_Pad[s * 4] & 1) && (g_Pad[s * 4 + 1] & 0x800)) {   /* L2 held + Start: skip the stage */
            g_FlowPhase = 2;
            g_MatchWinner = s + 1;
            g_RouteBranchFlagA = 1;
            return;
        }
        if (g_FlowStep > 3) goto end;
        if (!g_PauseActive && g_StageObject[0] != 11 && (g_Pad[(s8)(s ^ 1) * 4 + 1] & 0x800)) {
            g_ChallengerFlag = 1;                  /* a second player pressed Start */
            Xa_RequestFade(0x43);
        }
    } else {                                       /* "SECOND SHAKER" banner over a darkening screen */
        int level = g_ChallengerFlag * 0xFF / 0x5A, w;
        const char *text;
        if (level > 0xFF) level = 0xFF;
        shade(level, 1);
        level = g_SinTable[g_ChallengerFlag * 0x800 / 0x5A & 0xFFF] * 0xC0 / 4096;
        if (level > 0x80) level = 0x80;
        level &= 0xFF;
        text = g_ChallengerTextSets[g_TextSetIndex][1];
        w = Font_TextWidth(text, 1);
        Font_DrawText(level, level, level, (s32)((u32)(0x200 - w) << 15) >> 16, 100, 0x10, 2, 1, text);
        g_ChallengerFlag += g_FrameStep;
        if (g_ChallengerFlag > 0x5F) g_FlowPhase = 2;
    }
    if (g_FlowStep < 4 && g_ChallengerFlag == 0) Pause_CheckOpen();
end:
    if (((g_FlowStep == 6 && g_FlowSubStep > 1) || g_FlowStep == 7) && (g_Pad[g_ActiveSide * 4 + 1] & 0x800))
        g_FlowPhase = 2;                           /* Start skips the result */
}

static int threshold(int beats, int k) { return beats * k / 256; }
static int slot14_busy(void) { return g_SoundSlots[0x0E * 4] != 0xFFFF; }

void MatchEnd_DecideWinner(void)
{
    MATCH_BSS;
    int next = g_FlowSubStep, side, hi, lo;
    u8 w;
    switch (g_FlowSubStep) {
    case 0:
        g_MatchEndReady[0] = 0;
        g_MatchEndReady[1] = 0;
        if (g_GameType == 3) g_MatchEndReady[(s8)(g_ActiveSide ^ 1)] = 1;   /* Practice: no opponent */
        g_FlowSubStep = 1;
        /* fall through */
    case 1:
        if (Actor_GetAnimStatus(g_SideAnimCtrl) & 1) g_MatchEndReady[0] = 1;
        if (Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1) g_MatchEndReady[1] = 1;
        if (!g_MatchEndReady[0] || !g_MatchEndReady[1] || g_GameType == 3 || g_MatchWinner) return;
        w = g_Score[0] == g_Score[1] ? 3 : g_Score[0] > g_Score[1] ? 1 : 2;
        g_MatchWinner = w;
        for (side = 0; side < 2; side++) {         /* end-of-match pose clips */
            if (MatchEnd_WinnerPoseFlags[w - 1][side]) {
                int r = rand();
                g_ResultClip[side] = r % g_WinPoseCount[g_Actors[w - 1].actor[4]] + 0x8C;
            } else if (w == 3 && side) {           /* draw: side 1 differs from side 0 */
                int r = rand() & 1;
                if (r >= g_ResultClip[0] - 0x96) r++;
                g_ResultClip[1] = r + 0x96;
            } else
                g_ResultClip[side] = rand() % 3 + 0x96;
        }
        if (g_GameType == 1) {                     /* 1P: Fever only for the player's win */
            hi = g_Score[g_ActiveSide];
            lo = g_Score[(s8)(g_ActiveSide ^ 1)];
            if (w != g_ActiveSide + 1) hi = lo = 0;
        } else if (g_Score[0] < g_Score[1]) {
            hi = g_Score[1]; lo = g_Score[0];
        } else {
            hi = g_Score[0]; lo = g_Score[1];
        }
        next = 2;
        if (hi >= threshold(g_ChartScoringBeats, 24000) && (g_StageObject[0] != 11 || w != 3)) {
            int d;
            g_FeverMode = 1;
            if (g_StageObject[0] == 11) {
                if (g_Stage11Side == ((w - 1) ^ 1)) g_ResultClip[g_Stage11Side] = 0;
                g_FlowSubStep = 2;
                return;
            }
            if (lo < threshold(g_ChartScoringBeats, 24000)) { g_FlowSubStep = 2; return; }
            d = g_Score[0] - g_Score[1];
            if (d < 0) d = -d;
            if (d < 1000) g_FeverMode = 2;         /* shared Fever */
        }
        break;
    case 2:
        g_FlowSubStep = 3;
        if (g_MatchWinner != 3) return;
        next = 6;
        break;
    case 3:
        w = g_MatchWinner;
        if (g_GameType == 2) {                     /* VS: the winner's name call */
            Sfx_PlayInSlot(0x0E, g_WinnerVoiceId[g_PlayerCharacter[w - 1]], -1, -1, -1);
            LoopSfx_FadeSwell(100, 0x55, 0x14);
            next = 4;
        } else {
            next = 5;
            if (w - 1 == g_ActiveSide) {
                Sfx_PlayInSlot(0x0E, 0x101, -1, -1, -1);
                LoopSfx_FadeSwell(100, 0x55, 0x14);
            } else if (w - 1 == (s8)(g_ActiveSide ^ 1))
                Sfx_PlayInSlot(0x0E, 0x102, -1, -1, -1);
        }
        break;
    case 4:
        if (slot14_busy()) return;
        side = g_PlayerCharacter[g_MatchWinner - 1];
        Sfx_PlayInSlot(0x0E, side == 10 || side == 14 ? 0x1A08 : 0x100, -1, -1, -1);
        next = 5;
        break;
    case 5:
        if (slot14_busy()) return;
        next = 6;
        break;
    }
    g_FlowSubStep = next;
}

void MatchEnd_WaitIdleAndBranch(void)
{
    MATCH_BSS;
    if (g_XaTrackPlaying != -1) return;
    g_MatchFinished = 1;
    if (!(Actor_GetAnimStatus(g_SideAnimCtrl) & 1) || !(Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1) ||
        slot14_busy() || g_SoundSlots[0x11 * 4] != 0xFFFF || g_SoundSlots[0x12 * 4] != 0xFFFF || g_WaitCondE520)
        return;
    if (g_FeverMode) {
        g_FlowSubStep = 0;
        g_FlowStep = 6;                            /* Fever load */
    } else {
        LoopSfx_FadeDown(0x32, 7);
        g_FlowStep = g_GameType == 1 && g_ActiveSide != g_MatchWinner - 1 ? 8 : 9;   /* CONTINUE or exit */
    }
}

void FeverTime_Update(void)
{
    MATCH_BSS;
    if (g_FlowSubStep == 0) {
        if (g_ChartFirstBeatFrame < 0xB5) Hud_DrawJitterWord();
        if (g_XaClock >= g_ChartFirstBeatFrame) g_FlowSubStep = 1;
        return;
    }
    if (g_FlowSubStep == 4) {
        Xa_RequestFade(0x50);
        LoopSfx_FadeSwell(0x50, 0x55, 7);
        g_FlowSubStep = 5;
    } else if (g_FlowSubStep != 5)
        return;
    if (g_XaTrackPlaying == -1) g_FlowStep = 9;
}

/* Phase 2 of Practice: replay the recorded clips under a darkening tile, with the result text. */
static void PracticeResult_Update(void)
{
    MATCH_BSS;
    u8 *ctrl;
    if (g_FlowStep == 0) PracticeResult_StartReplayMusic();
    else if (g_FlowStep == 1) PracticeResult_WaitReplayEnd();
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    PracticeResult_DrawAndInput();
    g_PracticeResultFade += g_FrameStep * 4;
    if (g_PracticeResultFade > 0x40) g_PracticeResultFade = 0x40;
    shade(g_PracticeResultFade, 0);
    ctrl = g_SideAnimCtrl + g_ActiveSide * 0x98;
    if (g_FlowStep == 1) {
        u8 *rec = g_PracticeRecord;
        s32 i = *(s32 *)(rec + 0x804);
        if (i < *(s32 *)(rec + 0x800)) {
            u16 *e = (u16 *)(rec + i * 8);
            if (e[0] <= g_XaClock) {
                *(s32 *)(rec + 0x804) = i + 1;
                if ((s16)e[1] >= 0) {
                    Actor_RequestClip(ctrl, 1, (s16)e[1], 0x1000, *(u32 *)(e + 2));
                    return;
                }
            }
        }
    }
    Actor_RequestClip(ctrl, 0, 0, 0x1000, 0);
}

void Practice_Update(void)
{
    MATCH_BSS;
    frame_head();
    if (g_FlowPhase == 1) {
        int s;
        u8 *rec;
        Match_UpdateFrame();
        if (!g_MatchMusicStarted) return;
        if (!g_PauseActive) Practice_DrawHud();
        Pause_CheckOpen();
        s = g_ActiveSide;
        rec = g_PracticeRecord;
        if (g_XaWaitStart == 0 && AT(s16, 0x8005E302u + s * 0x24) >= 0) {   /* record this frame's clip */
            s32 n = *(s32 *)(rec + 0x800);
            u16 *e = (u16 *)(rec + n * 8);
            e[0] = g_XaClock;
            e[1] = AT(s16, 0x8005E302u + s * 0x24);
            *(u32 *)(e + 2) = AT(u32, 0x8005E304u + s * 0x24);
            *(s32 *)(rec + 0x800) = n + 1;
        }
        if (!g_PracticeCommentPlayed && g_FlowStep > 3) {   /* one announcer comment by score */
            int voice = 0x4C01;
            if (g_Score[s] >= threshold(g_ChartScoringBeats, 15000)) {
                voice = 0x4C00;
                if (g_Score[s] >= threshold(g_ChartScoringBeats, 21000)) voice = 0x4C02;
            }
            Sfx_PlayInSlot(0x0E, voice, -1, -1, -1);
            g_PracticeCommentPlayed = 1;
        }
        if (!g_PauseActive && g_MatchFinished) {   /* song over: the result screen */
            *(s32 *)(rec + 0x804) = 0;
            PracticeResult_ResetChoice();
            g_FlowPhase = 2;
            g_FlowStep = 0;
            g_PracticeResultFade = 0;
        }
    } else if (g_FlowPhase == 0)
        Practice_LoadScene();
    else if (g_FlowPhase == 2)
        PracticeResult_Update();
    else if (g_FlowPhase == 3)
        Practice_ExitToMenu();
}
