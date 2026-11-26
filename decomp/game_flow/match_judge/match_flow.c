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
 * and, below, a second batch of small flow routines.
 * Every entry except Match_Update and PracticeResult_Update keeps a j-veneer; DecideWinner's switch
 * table 8008F7A4 is no longer read. Checked by tools/test_match_judge_decomp.py (MatchFlowDifferential).
 * Rebuilt for space.
 */
#include "match_bss.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "combat.h"                          /* NEW CE: groove level (Tier_Update) */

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
#define g_UnknownE6CC       AT(s32, 0x8005E6CCu)
#define g_XaStartSnapshot   AT(u32, 0x8005F7D4u)
#define g_BeatIndex         AT(s16, 0x8005F7C0u)
#define g_HypeVoiceDone     AT(s8, 0x8005FB72u)
#define g_TotalScore        AT(u32, 0x8005FBA4u)
#define g_ChartIntroBeats   AT(s16, 0x8005FBCCu)

extern u8 *g_StageObject;                    /* @0x8008A2C8 byte 0 = stage number */
extern s32 g_XaCurPos;                       /* @0x8008A34C */
extern s16 g_XaTrackPlaying;                 /* @0x8008A350 -1 none */
extern s32 g_XaStartPos;                     /* @0x8008A358 */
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
extern u8 g_SceneStage;                      /* @0x8008A308 stage number of the loaded scene = its XA track */
extern s8 g_Stage6Voice;                     /* @0x801E53C7 (stage 6 overlay byte) */
extern const s16 g_ScoreTierThresholds[4];   /* @0x80052794 */
extern const char Str_CONTINUE[];            /* @0x8008F768 */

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
extern void Xa_ApplyTrackVolume(int track);                       /* exe 80035BE0 */
extern int  Xa_Play(int track, int flag);                         /* exe 80035760 */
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
static void Continue_DrawCountdown(u8 count);              /* the native passed the digit with lbu */
extern int  Font_DrawNumber(int r, int g, int b, int x, int y, int palette, int semi, int font, int value);
extern void Sfx_StopAll(void);
extern void Sound_CloseBanksFrom(int handle);
extern void Sound_SetMixLevel(int l, int r);
extern int  Sound_SetReverb(int type, int l, int r);              /* exe 8002D494 */
extern void Frame_EndCleanup(void);
extern void VsMatch_LoadScene(void);                              /* Game Flow 80099B5C, native */
extern void Continue_DrawGameOver(void);
extern void Hiro_PlayVoice(int side);
extern void LoopSfx_FadeSwell(s16 duration, u8 peak, u8 end);
extern void LoopSfx_FadeDown(s16 duration, u8 target);
extern void Hud_DrawJitterWord(void);
extern void Practice_LoadScene(void);
static void Practice_ExitToMenu(void);
extern void Practice_DrawHud(void);
static void PracticeResult_StartReplayMusic(void);
static void PracticeResult_WaitReplayEnd(void);
static void PracticeResult_ResetChoice(void);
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

/* ---- Second batch (2026-11-18): small flow routines, ORIGINAL LOGIC, RECONSTRUCTED, checked against the
 * current Studio bytes (retail; no CE edits): Match_StopAudio 80096A58, LoopSfx_StartPair 800976E4,
 * LoopSfx_FadeSwell/FadeUp/FadeDown 80097778/800977B4/800977F4 (one shared setter), Sfx_PlayQueuedOnBeat
 * 80097AAC, Hiro_PlayVoice 80097B14, Score_UpdateTier 800986A8 (body Tier_Update), Match_StartMusic 80098740,
 * Match_WaitIntroTime/WaitBeatIndex/WaitBeatPassed 80098834/80098864/80098894, VsMatch_Exit 8009D594,
 * VsMatch_Update 8009D65C, VsMatch_Init 8009D7B8, PracticeResult_StartReplayMusic/WaitReplayEnd/ResetChoice
 * 8009DD08/8009DDA8/8009DDD4, Practice_ExitToMenu 8009E568, Continue_DrawCountdown 80092D88. ---- */

/* The three sound calls and the flag every exit to another overlay makes. */
static void stop_sounds(void)
{
    MATCH_BSS;
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
}

void Match_StopAudio(void) { stop_sounds(); }

/* The looping crowd pair's envelope: mode 0 swell, 1 up, 2 down, -1 idle. */
static void fade(int mode, int duration, int target, int end)
{
    MATCH_BSS;
    g_LoopSfxFadeMode = mode;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = end;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

void LoopSfx_FadeSwell(s16 duration, u8 peak, u8 end) { fade(0, duration, peak, end); }
void LoopSfx_FadeUp(s16 duration, u8 target) { fade(1, duration, target, 0); }
void LoopSfx_FadeDown(s16 duration, u8 target) { fade(2, duration, target, 0); }

void LoopSfx_StartPair(void)
{
    MATCH_BSS;
    g_LoopSfxVolume = 0;
    fade(-1, 0, 0, 0);
    Sfx_PlayInSlot(0x0F, 0x0C, 0, 0, -1);
    Sfx_PlayInSlot(0x10, 0x0D, 0, g_LoopSfxVolume, -1);
}

void Sfx_PlayQueuedOnBeat(void)
{
    MATCH_BSS;
    if (g_QueuedBeatSound != -1 && (g_BeatIndex & 3) == 2) {
        Sfx_PlayInSlot(0x0E, g_QueuedBeatSound, -1, -1, -1);
        g_QueuedBeatSound = -1;
    }
}

/* Hiro's voice lines (his dancer only): on his own stage until its hype voice, the stage pair; when the
 * other side holds the turn, the pair 0x180C; otherwise one of six. */
void Hiro_PlayVoice(int side)
{
    MATCH_BSS;
    int id;
    if (g_Actors[side].actor[4] != 8) return;
    if (g_StageObject[0] == 6 && (g_Stage6Voice == 0 || g_HypeVoiceDone != 0)) id = rand() % 2 + 0x180E;
    else if (g_TurnOwner == (side ^ 1) + 1) id = rand() % 2 + 0x180C;
    else id = rand() % 6 + 0x1806;
    Sfx_Play(id & 0xFFFF, -1, -1, -1);
}

/* Score_UpdateTier 800986A8 (152 B). Retail: the command level is the number of thresholds
 * {4500, 9300, 14100, 18900} x N / 256 (g_ScoreTierThresholds 80052794, N = g_ChartScoringBeats; signed product,
 * unsigned compare) the side's score reaches, stored as g_MatchSide[side].level. Vanilla and shipped CE proven by
 * tools/prove_game_flow.py (2026-11-26).
 * NEW CE (plan 10.2, Phase 3): under Rebalance, outside Practice, the same loop reads the side's groove
 * points (combat.c Combat_OnAward) against {16, 32, 48, 64} x N / 256 and the level never falls, so theft
 * and curses no longer cost command access. Classic and Practice keep the score level. */
void Tier_Update(int side)
{
#if !BAG2CE
    /* retail 800986A8 */
    MATCH_BSS;
    u32 score = (u32)g_Score[side];
    int i;
    for (i = 0; i < 4; i++)
        if (score < (u32)(g_ScoreTierThresholds[i] * g_ChartScoringBeats / 256)) break;
    g_MatchSide[side].level = i;
#else /* NEW CE: the groove source and the never-falling level (the retail loop and store stay inside) */
    MATCH_BSS;
    static const s16 Groove[4] = {CB_LEVEL_1, CB_LEVEL_2, CB_LEVEL_3, CB_LEVEL_4};
    MatchSide *S = &g_MatchSide[side];
    int i, groove = g_GameType != 3 && !combat_classic();
    u32 v = groove ? CE_Combat[side].progress : (u32)g_Score[side];
    const s16 *t = groove ? Groove : g_ScoreTierThresholds;
    for (i = 0; i < 4; i++)
        if (v < (u32)(t[i] * g_ChartScoringBeats / 256)) break;
    if (groove && i > S->level)
        CE_LevelUp[side] = 1;                    /* NEW CE 2026-11-25: restart the chain at the new level */
    if (!groove || i > S->level)
        S->level = i;
#endif
}

/* Start the stage's XA song (track = the scene's stage) once nothing plays; 1 when the stream has moved. */
static int xa_start(int wait)
{
    MATCH_BSS;
    u8 track = g_SceneStage;
    g_XaClock = 0;
    if (g_XaTrackPlaying == -1) {
        if (wait) g_XaWaitStart = 1;
        Xa_ApplyTrackVolume(track);
        Xa_Play(track, 0);
        g_XaStartSnapshot = g_XaStartPos;
        return 0;
    }
    return g_XaStartSnapshot < (u32)g_XaCurPos;
}

void Match_StartMusic(void)
{
    MATCH_BSS;
    g_FlowSubStep += g_FrameStep;
    if (g_FlowSubStep > 0x77 && !g_MatchMusicStarted) {   /* two seconds: the match runs regardless */
        g_MatchMusicStarted = 1;
        g_UnknownE6CC = 2;
    }
    if (xa_start(0)) {
        g_XaWaitStart = 0;
        g_MatchMusicStarted = 1;
        g_FlowStep = 1;
        g_UnknownE6CC = 2;
    }
}

void Match_WaitIntroTime(void) { MATCH_BSS; if (g_ChartFirstBeatFrame <= g_XaClock) g_FlowStep = 2; }
void Match_WaitBeatIndex(void) { MATCH_BSS; if (g_ChartIntroBeats <= g_BeatAheadIndex) g_FlowStep = 3; }
void Match_WaitBeatPassed(void)
{
    MATCH_BSS;
    if (g_ChartTotalBeats < g_BeatIndex) { g_FlowSubStep = 0; g_FlowStep = 4; }
}

static void PracticeResult_StartReplayMusic(void) { MATCH_BSS; if (xa_start(1)) { g_XaWaitStart = 0; g_FlowStep = 1; } }
static void PracticeResult_WaitReplayEnd(void)
{
    MATCH_BSS;
    if (g_XaTrackPlaying == -1) { *(s32 *)(g_PracticeRecord + 0x804) = 0; g_FlowStep = 0; }
}
static void PracticeResult_ResetChoice(void) { MATCH_BSS; g_PauseChoice = 0; }

static void leave(int mode, int state)
{
    MATCH_BSS;
    g_GlobalState = 33;
    g_NextOverlayMode = mode;
    g_NextState = state;
}

static void Practice_ExitToMenu(void) { Frame_EndCleanup(); stop_sounds(); leave(4, 6); }

/* After a VS match: back to VS select, or, after a challenger's match in a 1P game, back to the campaign
 * (the challenger's side takes over if it won). */
static void VsMatch_Exit(void)
{
    MATCH_BSS;
    Frame_EndCleanup();
    stop_sounds();
    if (!g_ChallengerFlag || !g_MatchWinner) { leave(2, 0x10); return; }
    if ((s8)(g_ActiveSide ^ 1) + 1 == g_MatchWinner) {
        g_TotalScore = 0;
        g_ActiveSide ^= 1;
    }
    g_GlobalState = 0x0E;
}

void VsMatch_Update(void)
{
    MATCH_BSS;
    frame_head();
    if (g_FlowPhase == 1) {
        Match_UpdateFrame();
        if (!g_MatchMusicStarted) return;
        if (g_FlowStep < 4) Pause_CheckOpen();
        if ((g_FlowStep == 6 && g_FlowSubStep > 1) || g_FlowStep == 7) {   /* a winner's Start skips */
            u16 pr = 0;
            u32 end;
            int w = g_MatchWinner;
            /* NEW CE 2026-11-25 (user: "allow for start to skip player 2 cpus fever time"): a CPU winner (its VERSUS /
             * DEBUG CPU LEVEL override set, exe 800527FC + side; addressed from 80052840 as match_frame.c cpu_override,
             * for the relink) has no player to press Start, so either pad's Start skips its Fever. 1P already takes the
             * player's Start whoever won (OnePlayer_Update). */
            __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
            if ((w & 1 && *(volatile u8 *)(end - 0x44) != 0xFF) || (w & 2 && *(volatile u8 *)(end - 0x43) != 0xFF))
                w = 3;
            if (w & 1) pr = g_Pad[1];
            if (w & 2) pr |= g_Pad[5];
            if (pr & 0x800) g_FlowPhase = 2;
        }
    } else if (g_FlowPhase == 0)
        VsMatch_LoadScene();
    else if (g_FlowPhase == 2)
        VsMatch_Exit();
}

void VsMatch_Init(void)
{
    MATCH_BSS;
    g_GameType = 2;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 0x13;
}

/* "CONTINUE?" and the digit, centred. */
static void Continue_DrawCountdown(u8 count)
{
    char digit[2];
    Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - Font_TextWidth(Str_CONTINUE, 1)) / 2), 0x6C, 9, 0, 1, Str_CONTINUE);
    digit[0] = count + '0';
    digit[1] = 0;
    Font_DrawNumber(0x80, 0x80, 0x80, (s16)((0x200 - Font_TextWidth(digit, 1)) / 2), 0x7A, 9, 0, 1, count);
}
