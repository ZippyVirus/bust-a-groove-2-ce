#include "common.h"
#include "game_flow.h"

INCLUDE_ASM(const s32, "game_flow", LampMeter_Init);

INCLUDE_RODATA(const s32, "game_flow", D_8008F6C0);

INCLUDE_ASM(const s32, "game_flow", LampMeter_Update);

INCLUDE_ASM(const s32, "game_flow", LampMeter_UpdateMatchFinale);

INCLUDE_ASM(const s32, "game_flow", PolyFT4_DrawRotScaledCentered);

/* 80091128 (196 B) Retail: clear both pop-up slots (0x112 bytes) of a side and their eight glyphs
 * (0x20 bytes); each glyph's 8 bytes at +8 become a copy of its first 8 (+0..+5 just zeroed, +6/+7 kept). */
typedef struct { u8 b[8]; } Bytes8;
void HudPopup_ResetSide(u8 *side)
{
    s32 s, k;
    side[0x224] = 0;
    side[0x225] = 0;
    for (s = 0; s < 2; s++) {
        u8 *p = side + s * 0x112;
        u8 *g = p;
        *(s16 *)(p + 0x100) = 0;
        *(s16 *)(p + 0x102) = 0;
        p[0x104] = 0;
        p[0x105] = 0;
        p[0x106] = 0;
        *(s16 *)(p + 0x108) = 0;
        *(s16 *)(p + 0x10A) = 0;
        *(s16 *)(p + 0x10C) = 0;
        *(s16 *)(p + 0x10E) = 0;
        *(s16 *)(p + 0x110) = 0;
        for (k = 7; k >= 0; k--, g += 0x20) {
            *(s16 *)(g + 0x12) = 0;
            *(s16 *)(g + 0x14) = 0;
            *(s16 *)(g + 0x16) = 0;
            *(s16 *)(g + 0x18) = 0;
            *(s16 *)(g + 0x1A) = 0;
            *(s16 *)(g + 0x1C) = 0;
            g[0x1E] = 0;
            *(s16 *)(g + 0) = 0;
            *(s16 *)(g + 2) = 0;
            *(s16 *)(g + 4) = 0;
            *(Bytes8 *)(g + 8) = *(Bytes8 *)g;
        }
    }
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_UpdateSide);

/* 80091538 (112 B) Retail: take the first free of the side's two pop-up slots (0x112 bytes each). */
void HudPopup_Spawn(u8 *popup, u8 kind, u8 side)
{
    u8 *ms = g_MatchSide + side * 0x32;
    s32 i = 0;
    do {
        i++;
        if (popup[0x104] == 0) {
            popup[0x104] = 1;
            popup[0x105] = kind - 3;
            *(s16 *)(popup + 0x110) = 0;
            popup[0x106] = ms[0x29];
            return;
        }
        popup += 0x112;
    } while (i < 2);
}

/* 800915A8 (52 B) Retail: start a pop-up's miss text at (x, y); its lifetime is 3/4 of a bar
 * (signed division, rounds toward zero as the retail bgez/+3/sra does). */
void HudPopup_StartMissText(u8 *popup, s16 x, s16 y)
{
    s32 bar = g_BarFrames;
    *(s16 *)(popup + 0x10C) = x;
    *(s16 *)(popup + 0x10E) = y;
    *(s16 *)(popup + 0x102) = 0;
    *(s16 *)(popup + 0x108) = 0;
    *(s16 *)(popup + 0x10A) = (bar * 3) / 4;
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_LayoutGlyphs);

/* 800916F8 (184 B) Retail: draw the miss text of the current text set at the pop-up's position, age it
 * by the frame step; at its lifetime the timer resets, and a negative kind frees the slot. */
void HudPopup_DrawMissText(u8 *p)
{
    void **set = g_ChallengerTextSets[g_TextSetIndex];
    s16 t;
    Font_DrawText(0x80, 0x80, 0x80, *(s16 *)(p + 0x10C), *(s16 *)(p + 0x10E), 0xD, 0, 2, (const char *)set[0]);
    t = *(u16 *)(p + 0x108) + (u16)g_FrameStep;
    *(s16 *)(p + 0x108) = t;
    if (!(t < *(s16 *)(p + 0x10A))) {
        s8 kind = (s8)p[0x105];
        *(s16 *)(p + 0x108) = 0;
        *(s16 *)(p + 0x10A) = 0;
        if (kind < 0)
            p[0x104] = 0;
    }
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawGlyph);

INCLUDE_ASM(const s32, "game_flow", PolyFT4_DrawScaledCenteredY85);

INCLUDE_ASM(const s32, "game_flow", HudPopup_JitterGlyph);

void HudPopup_JitterNone(void) {
}

INCLUDE_ASM(const s32, "game_flow", HudPopup_InitGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_UpdateGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawSpinningGlyph);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawJitterWord);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawBanner_80092A10);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawBanner_80092B28);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawStageNumber);

INCLUDE_RODATA(const s32, "game_flow", Str_10);

INCLUDE_ASM(const s32, "game_flow", Continue_DrawCountdown);

INCLUDE_ASM(const s32, "game_flow", Continue_DrawGameOver);

INCLUDE_ASM(const s32, "game_flow", Result_DrawLose1P);

INCLUDE_ASM(const s32, "game_flow", Result_DrawWin1P);

INCLUDE_ASM(const s32, "game_flow", Result_DrawP1Wins);

INCLUDE_ASM(const s32, "game_flow", Result_DrawP2Wins);

INCLUDE_ASM(const s32, "game_flow", Result_DrawDraw);

INCLUDE_ASM(const s32, "game_flow", Hud_ResetMatchState);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawMatchOverlay);

/* 80093CA0 (232 B) Retail: the per-frame match HUD: name labels, scores, score panels, attack stocks,
 * pop-ups, the lamp meter (handler table 8009EB18 by the byte at 8009EF69) and the button pop-ups. */
void Hud_DrawBothSides(void)
{
    Hud_DrawNameLabel(0);
    Hud_DrawNameLabel(1);
    Hud_DrawScore(0xA2, 0xD5, g_Score[0], D_8009EE50, 0);
    Hud_DrawScore(0x1A7, 0xD5, g_Score[1], D_8009EE50 + 0x10, 1);
    Hud_DrawScorePanelP1();
    Hud_DrawScorePanelP2();
    Hud_DrawAttackStockP1();
    Hud_DrawAttackStockP2();
    HudPopup_UpdateSide(0, g_MatchSide[0x16]);
    HudPopup_UpdateSide(1, g_MatchSide[0x48]);
    LampMeter_Handlers[D_8009EF69]();
    Hud_DrawButtonPopup(0);
    Hud_DrawButtonPopup(1);
}

INCLUDE_ASM(const s32, "game_flow", Hud_DrawNameLabel);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScorePanelP1);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScorePanelP2);

INCLUDE_ASM(const s32, "game_flow", Hud_UpdateScorePanelColors);

INCLUDE_ASM(const s32, "game_flow", Hud_ScoreColorForScore);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawScore);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawAttackStockP1);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawAttackStockP2);

INCLUDE_ASM(const s32, "game_flow", Hud_AnimateAttackStock);

INCLUDE_ASM(const s32, "game_flow", PolyGT4_DrawGradientRect);

INCLUDE_ASM(const s32, "game_flow", PolyGT4_DrawGradientRectMirrored);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawButtonPopup);

INCLUDE_ASM(const s32, "game_flow", RetryMenu_Draw);

void func_800962EC(void) {
}

INCLUDE_ASM(const s32, "game_flow", Match_Prepare);

INCLUDE_ASM(const s32, "game_flow", Match_Update);

INCLUDE_ASM(const s32, "game_flow", Campaign_RecordClearUnlocks);

/* 80096A58 (60 B) Retail: stop all SFX, mix level 0, close the sound banks from 2, mark the stop. */
void Match_StopAudio(void)
{
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
}

INCLUDE_ASM(const s32, "game_flow", GameFlow_FinishMatch);

INCLUDE_ASM(const s32, "game_flow", GameFlow_Update);

/* 800972BC (200 B) Retail: state 14, 1P story init. Stage skip stays enabled only when all eighteen
 * unlock bytes of the save block (+0x1F..+0x30) are set. */
void GameFlow_Init(void)
{
    u32 i = 0;
    g_GameType = 1;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_ChallengerFlag = 0;
    g_RetryRequested = 0;
    g_StageSkipEnabled = 1;
    do {
        if (D_8004F650[0x1F + i] == 0) {
            g_StageSkipEnabled = 0;
            break;
        }
        i++;
    } while (i < 0x12);
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_GlobalState = 0xF;
}

/* 80097384 (248 B) Retail: the pressed buttons of the active side (VS: both sides ORed) into *pressed;
 * returns 1 when the pad(s) report status ok (low byte 0) and a digital/analog type (high nibble 4 or 7). */
s32 Pad_ReadPressedCheckConnected(u32 *pressed)
{
    s32 ok = 0;
    if (g_GameType == 2) {
        u32 st0, st1;
        *pressed = g_Pad[1] | g_Pad[5];
        st0 = g_PadStatus[0];
        if ((st0 & 0xFF) == 0) {
            st1 = g_PadStatus[1];
            if ((st1 & 0xFF) == 0 && ((st0 >> 12) == 4 || (st0 >> 12) == 7) &&
                ((st1 >> 12) == 4 || (st1 >> 12) == 7))
                ok = 1;
        }
    } else {
        u32 st;
        *pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
        st = g_PadStatus[(s8)g_ActiveSide];
        if ((st & 0xFF) == 0 && ((st >> 12) == 4 || (st >> 12) == 7))
            ok = 1;
    }
    return ok;
}

/* 8009747C (176 B) Retail: open the pause menu on Start, or when the pad read does not report a
 * connected pad (return value other than 1): XA fades over 60 frames, all SFX stop, the pause sound plays,
 * the beat tick counters reset. */
void Pause_CheckOpen(void)
{
    u32 pressed;
    if (g_PauseActive == 0) {
        s32 r = Pad_ReadPressedCheckConnected(&pressed);
        if ((pressed & 0x800) || r != 1) {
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
    }
}

INCLUDE_ASM(const s32, "game_flow", Pause_UpdateMenu);

/* 800976AC (40 B) Retail: vibrate the pad of the dancer's port (actor byte +5) for 8 frames. */
void Dancer_StartVibration(u8 *actor)
{
    Pad_SetVibration(1, actor[5], 8);
}

void func_800976D4(void) {
}

void func_800976DC(void) {
}

/* 800976E4 (148 B) Retail: reset the loop-sound envelope (mode -1) and start the two loop sounds
 * (slot 15 id 12, slot 16 id 13 at the current volume). */
void LoopSfx_StartPair(void)
{
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeStart = 0;
    g_LoopSfxFadeTarget = 0;
    g_LoopSfxFadeMode = -1;
    g_LoopSfxVolume = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = 0;
    Sfx_PlayInSlot(15, 12, 0, 0, -1);
    Sfx_PlayInSlot(16, 13, 0, g_LoopSfxVolume, -1);
}

/* 80097778 (60 B) Retail: loop-sound envelope mode 0 (swell to target, then to end). */
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end)
{
    g_LoopSfxFadeMode = 0;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = end;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

/* 800977B4 (64 B) Retail: loop-sound envelope mode 1 (fade up to target). */
void LoopSfx_FadeUp(s16 duration, u8 target)
{
    g_LoopSfxFadeMode = 1;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

/* 800977F4 (64 B) Retail: loop-sound envelope mode 2 (fade down to target). */
void LoopSfx_FadeDown(s16 duration, u8 target)
{
    g_LoopSfxFadeMode = 2;
    g_LoopSfxFadeTarget = target;
    g_LoopSfxFadeEnd = 0;
    g_LoopSfxFadeElapsed = 0;
    g_LoopSfxFadeDuration = duration;
    g_LoopSfxFadeStart = g_LoopSfxVolume;
}

INCLUDE_ASM(const s32, "game_flow", LoopSfx_UpdateFade);

/* 80097AAC (104 B) Retail: play the queued sound in slot 14 on a beat with index % 4 == 2. */
void Sfx_PlayQueuedOnBeat(void)
{
    if ((u16)g_QueuedBeatSound != 0xFFFF && ((u16)g_BeatIndex & 3) == 2) {
        Sfx_PlayInSlot(14, (u16)g_QueuedBeatSound, -1, -1, -1);
        g_QueuedBeatSound = -1;
    }
}

INCLUDE_ASM(const s32, "game_flow", Hiro_PlayVoice);

/* 80097C40 (88 B) Retail: the gauge marks in bar ticks around the judged beat. The offset and the bar
 * length are read as bytes (lbu), as retail does. */
void TimingGauge_BuildTimes(void)
{
    u8 at = *(u8 *)&g_BarJudgeOffset;
    u8 good = g_JudgeWindowGood, perfect = g_JudgeWindowPerfect;
    g_GaugeTime[0] = 0;
    g_GaugeTime[1] = at - good;
    g_GaugeTime[2] = at - perfect;
    g_GaugeTime[3] = at;
    g_GaugeTime[4] = at + perfect;
    g_GaugeTime[5] = at + good;
    g_GaugeTime[6] = *(u8 *)&g_BarFrames;
}

/* 80097C98 (112 B) Retail: mark i in pixels = (width * time[i] + time[3]/2) / time[3] (signed div). */
void TimingGauge_ScaleToPixels(s32 width)
{
    s32 span = g_GaugeTime[3];
    u32 half = (u32)span >> 1;
    u32 i;
    for (i = 0; i < 7; i++)
        g_GaugeX[i] = (s32)(width * g_GaugeTime[i] + half) / span;
}

/* 80097D08 (152 B) Retail: interpolate a bar tick to a gauge x between the marks; past the last mark,
 * the last mark's x. */
s32 TimingGauge_TimeToX(s32 t)
{
    s32 i;
    for (i = 1; i < 7; i++) {
        s32 hi = g_GaugeTime[i];
        if (t < hi) {
            s32 lo = g_GaugeTime[i - 1], x0 = g_GaugeX[i - 1];
            s32 span = hi - lo;
            return x0 + ((t - lo) * (g_GaugeX[i] - x0) + (span >> 1)) / span;
        }
    }
    return g_GaugeX[6];
}

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandFrame);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_Draw);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandRow);

/* 80098610 (152 B) Retail: a DR_TPAGE (dither, draw on display, texture page 0) linked into ordering
 * table slot 3 of the top table. */
void Hud_AddResetDrawMode(void)
{
    u32 *p = (u32 *)g_PrimNext;
    u32 *ot;
    g_PrimNext = (u8 *)p + 8;
    SetDrawTPage(p, 1, 1, GetTPage(0, 0, 0, 0));
    ot = g_OrderingTableTop;
    p[0] = (p[0] & 0xFF000000) | (ot[3] & 0xFFFFFF);
    ot[3] = (ot[3] & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* 800986A8 (152 B) Retail: tier = number of thresholds (scaled by the chart's scoring beats / 256,
 * signed) the score reaches, compared unsigned; stored in the side record +0x1C. */
void Score_UpdateTier(s32 side)
{
    u32 score = g_Score[side];
    u32 tier = 0;
    while (tier < 4 && !(score < (u32)((g_ScoreTierThresholds[tier] * g_ChartScoringBeats) / 256)))
        tier++;
    *(s16 *)(g_MatchSide + side * 0x32 + 0x1C) = tier;
}

/* 80098740 (244 B) Retail: after 120 frames (sub-step counter) the match counts as started; start the
 * stage's XA track, then wait for the stream to pass the start snapshot (unsigned) -> match step 1. */
void Match_StartMusic(void)
{
    s16 playing;
    s32 n = g_FlowSubStep + g_FrameStep;
    g_FlowSubStep = n;
    if (!(n < 0x78) && g_MatchMusicStarted == 0) {
        g_MatchMusicStarted = 1;
        g_UnknownE6CC = 2;
    }
    playing = g_XaTrackPlaying;
    g_XaClock = 0;
    if (playing == -1) {
        u8 stage = g_SceneStage;
        Xa_ApplyTrackVolume(stage);
        Xa_Play(stage, 0);
        g_XaStartSnapshot = g_XaStartPos;
    } else if (g_XaStartSnapshot < g_XaCurPos) {
        g_XaWaitStart = 0;
        g_MatchMusicStarted = 1;
        g_FlowStep = 1;
        g_UnknownE6CC = 2;
    }
}

/* 80098834 (48 B) Retail: match step 1 -> 2 once the XA clock reaches the chart's first beat frame. */
void Match_WaitIntroTime(void)
{
    if (!(g_XaClock < g_ChartFirstBeatFrame))
        g_FlowStep = 2;
}

/* 80098864 (48 B) Retail: match step 2 -> 3 once the look-ahead beat index reaches the intro beats. */
void Match_WaitBeatIndex(void)
{
    if (!(g_BeatAheadIndex < g_ChartIntroBeats))
        g_FlowStep = 3;
}

/* 80098894 (56 B) Retail: past the chart's last beat: step 4, sub-step 0. */
void Match_WaitBeatPassed(void)
{
    if (g_ChartTotalBeats < g_BeatIndex) {
        g_FlowSubStep = 0;
        g_FlowStep = 4;
    }
}

INCLUDE_ASM(const s32, "game_flow", MatchEnd_DecideWinner);

INCLUDE_ASM(const s32, "game_flow", MatchEnd_WaitIdleAndBranch);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Begin);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Update);

/* 80099270 (16 B) Retail. */
void Match_SetExitPhase(void)
{
    g_FlowPhase = 2;
}

INCLUDE_ASM(const s32, "game_flow", Command_SelectNext);

INCLUDE_ASM(const s32, "game_flow", Match_ResetState);

INCLUDE_ASM(const s32, "game_flow", Chart_Load);

INCLUDE_ASM(const s32, "game_flow", VsMatch_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Cpu_AdvanceCommandInput);

/* ---- Match_UpdateFrame: records and globals (retail access widths) ---- */
typedef struct {                /* g_MatchSide[2], 0x32 bytes each (8005FC18) */
    s16 force_clip;             /* 00: clip forced by another routine, -1 none */
    u16 command_id;             /* 02: current command */
    u16 first_mask;             /* 04 */
    u8 pad06[2];
    u8 command_len;             /* 08: steps of the command */
    u8 special_used[9];         /* 09..11: specials used (+0x09 = 50..52, +0x0C = 53.. and 65..) */
    u8 pad12[4];
    s16 streak;                 /* 16 */
    s16 last_result;            /* 18 */
    u8 last_perfect;            /* 1A */
    u8 attack_stock;            /* 1B */
    s16 tier;                   /* 1C */
    s16 attack_timer;           /* 1E */
    s16 sitout_bars;            /* 20 */
    s16 recover_bars;           /* 22 */
    s16 attack_bar_timer;       /* 24 */
    u16 attack_power;           /* 26 */
    u8 big_move;                /* 28 */
    u8 miss;                    /* 29 */
    u8 result_kind;             /* 2A: 1 move, 2 attack/dodge */
    u8 perfect;                 /* 2B */
    u8 attack_state;            /* 2C: 0 none, 1 launched, 2 sent back */
    u8 hit_a;                   /* 2D */
    u8 hit_b;                   /* 2E: hit this section (hands the next solo to the other side) */
    s8 last_attacker;           /* 2F: character id of the last attacker, -1 none */
    u8 pad30[2];
} MatchSideRec;

typedef struct {                /* g_SideAnim[2], 0x24 bytes each (8005E2E8) */
    s32 input_start;            /* 00 */
    s32 input_end;              /* 04 */
    s16 input_time;             /* 08: < 0 no input this bar */
    s16 gauge_x;                /* 0A */
    s16 timing_offset;          /* 0C */
    u8 pad0E;
    s8 gauge_flash;             /* 0F */
    s8 steps_entered;           /* 10 */
    s8 steps_latched;           /* 11 */
    u16 first_mask;             /* 12 */
    s16 entered_cmd;            /* 14 */
    s16 judged_cmd;             /* 16 */
    s16 next_clip;              /* 18: clip requested for the next flush, -1 none */
    s16 cur_clip;               /* 1A */
    s32 clip_param;             /* 1C */
    s16 pending_event;          /* 20 */
    u8 pad22[2];
} SideAnimRec;

extern SideAnimRec g_SideAnim[2];
extern s16 g_BeatTimes[];
extern u8 *g_Actors[];               /* two words per side: [side * 2] = dancer actor */
extern u8 g_SideAnimCtrl[] __attribute__((aligned(4)));  /* two 0x98-byte animation controllers */
extern u8 g_MatchSide[] __attribute__((aligned(4)));     /* word aligned: halfword fields are read as halfwords */
extern u8 *g_StageObject;            /* byte 0 = stage kind */
extern u8 *g_FeverDancer;
extern u16 *g_ChartCursor;
extern u16 *g_ChartSections;         /* [-1] intro beats, [-2] total beats */
extern u16 **g_CommandTableShort[];  /* [char * 8 + mode * 2 + side][id] */
extern u16 **g_CommandTableLong[];   /* the same for ids 50.. ([id - 50]) */
extern u8 g_BonusLatched, g_LampMatchLatched, g_BonusBars[2];
extern s8 g_LampMatchPlayers;
extern u8 g_HypeLevelUpTick, g_HypeVoiceTick;
extern s8 g_HypeVoiceDone, g_HypeLevel;
extern u32 Hype_Threshold[2];
extern s16 g_BarBeat, g_FramesSinceBeat, g_FramesSinceAheadBeat, g_FramesSinceBar;
extern u16 g_BarStartFrame;
extern u8 g_BarJudged;
extern s32 g_BeatPosition;
extern s16 g_SectionBeatsLeft;
extern u8 g_SectionTurn, g_SectionTypeRaw, g_NextSectionType, g_NextSectionBeats, g_CommandsStarted;
extern u8 g_TurnOwner, g_TurnOwner2, g_StealCount, g_SoloSectionCount, g_MatchFinished;
extern u8 g_MatchEndReady[];         /* [2]: the side that took the solo turn (stolen turn) */
extern u8 g_CpuLevel;
extern s32 g_DanceRateTotal[2], g_JustCommandTotal[2], g_PerfectCount[2], g_GoodCount[2], g_BigMoveCount[2];
extern u8 g_HitReactionClip[];       /* [char * 2] clip, [char * 2 + 1] effect */
extern u8 g_ScoreFlashRequest[2], g_ScoreShakeRequest[2], g_ScorePanelPulse[2];
extern u8 g_EndPoseCount[], g_VoiceGroup[], g_SpecialStartIds[], g_BaseCharacter[], g_FeverClipCount[];
extern u16 Voice_BigMoveA_Group1[], Voice_BigMoveA_Other[], Voice_BigMoveB[];
extern s16 g_SfxSide;
extern u16 g_CommandPoints[];
extern u8 SpecialClipMap[];          /* {cmd, bars, clip, 0} records, bars 0 ends */
extern u8 g_PlayerCommandMode[2];
extern s8 g_ReadyGoStep;
extern u8 g_IntroPose[2], g_ReadyStarted, g_ReadyGoSfxIndex, g_StagesCleared;
extern u32 g_ReadyGoFrames;
extern u16 ReadyGo_SfxTime[], ReadyGo_SfxId[];
extern u16 g_ResultClip[2];
extern u8 g_ResultPosesStarted, g_FeverMode;
extern u32 g_FeverWaitFrames;
extern s8 g_Stage11Side;

void Exe_FrameUpdateA(void);
void Exe_FrameUpdateB(void);
void Pause_UpdateMenu(void);
void MatchEnd_DecideWinner(void);
void MatchEnd_WaitIdleAndBranch(void);
void FeverTime_Begin(void);
void FeverTime_Update(void);
void Command_SelectNext(void);
void Cpu_AdvanceCommandInput(void *side, void *anim);
void Hiro_PlayVoice(u32 side);
void PadJudge_ReadBar(s32 side, u32 cmd, s32 judge_time);
void PadJudge_FinishBar(s32 side, u32 cmd);
void Actor_SendEvent(u8 *actor, s32 event);
void Actor_StartEffect(u8 *actor, s32 effect);
s32 Actor_GetAnimStatus(void *ctrl);
void Actor_RequestClip(void *ctrl, s32 mode, s32 clip, s32 speed, s32 param);
void Hud_DrawCommandRow(s32 x, s32 y, u16 *buttons, s32 side);
void Hud_DrawBanner_80092A10(void);
void Hud_DrawBanner_80092B28(void);
void Hud_DrawStageNumber(u8 stage);
void Hud_DrawMatchOverlay(void);
s32 rand(void);

/* the Game Flow routines called here stay calls, as in retail (no inlining into this large body) */
void Match_StartMusic(void) __attribute__((noinline));
void Match_WaitIntroTime(void) __attribute__((noinline));
void Match_WaitBeatIndex(void) __attribute__((noinline));
void Match_WaitBeatPassed(void) __attribute__((noinline));
void Match_SetExitPhase(void) __attribute__((noinline));
void TimingGauge_BuildTimes(void) __attribute__((noinline));
void LoopSfx_FadeUp(s16 duration, u8 target) __attribute__((noinline));
void LoopSfx_FadeDown(s16 duration, u8 target) __attribute__((noinline));
void Score_UpdateTier(s32 side) __attribute__((noinline));
void Dancer_StartVibration(u8 *actor) __attribute__((noinline));
void Hud_AddResetDrawMode(void) __attribute__((noinline));
void Sfx_PlayQueuedOnBeat(void) __attribute__((noinline));

#define MF_ACTOR(s) (g_Actors[(s) * 2])
#define MF_CTRL(s) (g_SideAnimCtrl + (s) * 0x98)

static void MatchFrame_DecayTimers(void) __attribute__((noinline));
static inline void MatchFrame_NextSection(void) __attribute__((always_inline));
static void MatchFrame_Hype(void) __attribute__((noinline));
static inline void MatchFrame_Input(void) __attribute__((always_inline));
static void MatchFrame_JudgeBar(s32 human0, s32 human1) __attribute__((noinline));
static inline void MatchFrame_CommandRows(void) __attribute__((always_inline));
static inline void MatchFrame_ReadyGo(void) __attribute__((always_inline));
static inline void MatchFrame_SongEnd(void) __attribute__((always_inline));
static inline void MatchFrame_Fever(void) __attribute__((always_inline));
static void MatchFrame_Flush(void) __attribute__((noinline));

/* 8009A058 (13628 B) Retail: the per-frame match update. Paused: exe frame updates and the pause menu only.
 * Otherwise: the match step (jump table 8008F7D4), the beat clock (beat/bar ticks, look-ahead beat, chart
 * sections and solo turns, hype voice/level), pad or CPU input, and once per bar the judgement (CPU moves,
 * misses, attacks, counters, dodges, hits, big moves, streaks, points), the command rows, the Ready/GO intro,
 * the song-end and Fever steps, then the clip requests per side and the HUD.
 * Retail is one body; the reconstruction splits its sections into the MatchFrame_* helpers that follow it
 * (each called once, in the retail order) so that the code fits the retail slot. */
void Match_UpdateFrame(void)
{
    if (g_PauseActive != 0) {
        Exe_FrameUpdateA();
        Exe_FrameUpdateB();
        Pause_UpdateMenu();
        return;
    }

    switch ((u32)g_FlowStep) {
    case 0:
        Match_StartMusic();
        if (g_MatchMusicStarted == 0)
            return;
        break;
    case 1: Match_WaitIntroTime(); break;
    case 2: Match_WaitBeatIndex(); break;
    case 3: Match_WaitBeatPassed(); break;
    case 4: MatchEnd_DecideWinner(); break;
    case 5: MatchEnd_WaitIdleAndBranch(); break;
    case 6: FeverTime_Begin(); break;
    case 7: FeverTime_Update(); break;
    case 9: Match_SetExitPhase(); break;
    default: break;                       /* 8 (continue screen) and >= 10: nothing */
    }

    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_HypeLevelUpTick = 0;
    g_HypeVoiceTick = 0;
    g_SideAnim[0].cur_clip = -1;
    g_SideAnim[1].cur_clip = -1;
    /* one-time latch of the x2 bonus bars set by the lamp-meter finale */
    if (g_BonusLatched == 0 && g_LampMatchPlayers < 0) {
        g_BonusLatched = 1;
        if (g_LampMatchLatched & 1)
            g_BonusBars[0] = 8;
        if (g_LampMatchLatched & 2)
            g_BonusBars[1] = 8;
    }

    if (g_ChartTotalBeats < g_BeatIndex || ((u32)(g_FlowStep - 2) >= 2 && g_FlowStep != 7)) {
        /* beat engine inactive: clear the beat/section state, run the side timers down */
        g_FramesSinceBeat = 0;
        g_FramesSinceAheadBeat = 0;
        g_SectionTurn = 0;
        g_TurnOwner = 0;
        g_TurnOwner2 = 0;
        g_NextSectionType = 0;
        g_NextSectionBeats = 0;
        MatchFrame_DecayTimers();
    } else {
        s16 bi = g_BeatIndex, ahead;
        /* beat advance; every 4th beat starts a bar */
        if (!(g_XaClock < g_BeatTimes[bi]) && g_XaWaitStart == 0) {
            s16 nb = bi + 1;
            g_BeatIndex = nb;
            g_BeatTick = 1;
            if (((nb - 1) & 3) == 0) {
                u16 start;
                g_BarTick = 1;
                g_BarBeat = bi;
                g_BarJudged = 0;
                start = g_BeatTimes[nb - 1];
                g_BarStartFrame = start;
                g_BarFrames = g_BeatTimes[nb + 3] - start;
                g_BarJudgeOffset = g_BeatTimes[nb + 2] - start;
                TimingGauge_BuildTimes();
            }
        }
        /* look-ahead beat (4 frames early) and the chart section countdown */
        ahead = g_BeatAheadIndex;
        if (!(g_XaClock + 4 < g_BeatTimes[ahead])) {
            s16 left;
            g_BeatAheadIndex = ahead + 1;
            g_BeatAheadTick = 1;
            left = g_SectionBeatsLeft - 1;
            g_SectionBeatsLeft = left;
            if (left <= 0)
                MatchFrame_NextSection();
            MatchFrame_Hype();
        }

        /* positions inside the beat/bar */
        bi = g_BeatIndex;
        if (bi > 0) {
            g_FramesSinceBeat = g_XaClock - (u16)g_BeatTimes[bi - 1];
            g_FramesSinceBar = g_XaClock - g_BarStartFrame;
            g_FramesSinceAheadBeat = g_XaClock - ((u16)g_BeatTimes[g_BeatAheadIndex - 1] - 4);
        } else {
            g_FramesSinceBeat = g_XaClock;
            g_FramesSinceAheadBeat = g_XaClock + 4;
        }
        ahead = g_BeatAheadIndex;
        g_BeatPosition = (ahead << 8) +
            ((s32)g_FramesSinceAheadBeat << 8) / (g_BeatTimes[ahead] - g_BeatTimes[ahead - 1]);

        if (g_FlowStep != 7)
            MatchFrame_Input();
    }

    if (g_MatchFinished == 0)
        MatchFrame_CommandRows();
    if (g_ReadyGoStep >= 0)
        MatchFrame_ReadyGo();
    if (g_FlowStep == 4)
        MatchFrame_SongEnd();
    if (g_FlowStep == 7)
        MatchFrame_Fever();
    MatchFrame_Flush();
}

/* (part of 8009A058) the attack timers of both sides run down by the frame step (+0x1E clamps at <= 0,
 * +0x24 only below 0). */
static void MatchFrame_DecayTimers(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    u16 step = (u16)g_FrameStep;
    s32 s;
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        if (m->attack_timer > 0) {
            m->attack_timer = (u16)m->attack_timer - step;
            if (m->attack_timer <= 0)
                m->attack_timer = 0;
        }
        if (m->attack_bar_timer > 0) {
            m->attack_bar_timer = (u16)m->attack_bar_timer - step;
            if (m->attack_bar_timer < 0)
                m->attack_bar_timer = 0;
        }
    }
}

/* (part of 8009A058) a chart section ended: read the next section word (beats | type << 8), solo turns
 * (a side hit in the last "both" section loses the first solo to the other side), sit-out bars, new
 * commands, character 11's section events and the loop-sound level. */
static inline void MatchFrame_NextSection(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    u8 old = g_SectionTurn;
    s32 s;
    if (g_GameType == 3 && g_ChartCursor != g_ChartSections) {
        /* Practice after the first section: the rest of the song is one "both" section */
        if (g_NextSectionType != 0) {
            u16 *sec = g_ChartSections;
            g_SectionTurn = (u8)g_GameType;
            g_NextSectionType = 0;
            g_NextSectionBeats = 0;
            g_CommandsStarted = 1;
            g_SectionBeatsLeft = sec[-2] - sec[-1];
        }
    } else {
        u16 *cur = g_ChartCursor;
        s16 w = cur[0];
        if (w < 0) {                        /* 0xFFFF terminator */
            g_NextSectionType = 0;
            g_SectionTurn = 0;
            g_SectionBeatsLeft = 0;
            g_NextSectionBeats = 0;
        } else {
            u8 turn;
            g_SectionBeatsLeft = w & 0xFF;
            g_SectionTurn = w >> 8;
            g_ChartCursor = cur + 1;
            g_SectionTypeRaw = w >> 8;
            w = cur[1];                     /* peek the following section */
            if (w < 0) {
                g_NextSectionType = 0;
                g_NextSectionBeats = 0;
            } else {
                g_NextSectionType = w >> 8;
                g_NextSectionBeats = w;
            }
            turn = g_SectionTurn;
            if (turn != 0)
                g_CommandsStarted = 1;
            if ((u8)(turn - 1) < 2) {       /* solo section */
                if (old == 0 || old == 3) {
                    /* first solo after a none/both section: when exactly one side was hit, the other
                     * side takes the turn (P2 hit -> 1, P1 hit -> 2) */
                    g_StealCount = 0;
                    g_MatchEndReady[2] = 0;
                    g_SoloSectionCount++;
                    if ((ms[0].hit_b != 0 && ms[1].hit_b == 0) || (ms[1].hit_b != 0 && ms[0].hit_b == 0)) {
                        u8 t = (ms[0].hit_b == 0) ? 1 : 2;
                        g_MatchEndReady[2] = t;
                        g_SectionTurn = t;
                        g_TurnOwner2 = t;
                        g_TurnOwner = t;
                        Hiro_PlayVoice((t - 1) ^ 1);
                        /* merge the following section into this turn (up to 16 beats) */
                        if (g_SectionBeatsLeft + g_NextSectionBeats < 0x11 && g_NextSectionBeats != 0) {
                            u16 *c;
                            g_SectionBeatsLeft = g_SectionBeatsLeft + g_NextSectionBeats;
                            g_StealCount++;
                            c = g_ChartCursor;
                            g_ChartCursor = c + 1;
                            w = c[1];
                            if (w < 0) {
                                g_NextSectionType = 0;
                                g_NextSectionBeats = 0;
                            } else {
                                g_NextSectionType = w >> 8;
                                g_NextSectionBeats = w;
                            }
                        }
                    }
                } else {
                    /* consecutive solo sections: alternate from the stolen turn */
                    u32 n = g_StealCount + 1;
                    u8 st = g_MatchEndReady[2];
                    g_StealCount = n;
                    if (st != 0) {
                        if ((u8)n < 2) {
                            g_SectionTurn = st;
                        } else {
                            g_SectionTurn = ((st - 1) ^ ((n ^ 1) & 1)) + 1;
                            g_TurnOwner = 0;
                        }
                    }
                }
                Hiro_PlayVoice(g_SectionTurn - 1);
            } else {
                g_TurnOwner = 0;
                g_TurnOwner2 = 0;
            }
            /* the side that is not dancing sits out the section's bars */
            turn = g_SectionTurn;
            if (turn == 1) {
                ms[1].sitout_bars = g_SectionBeatsLeft >> 2;
            } else if (turn == 0) {
                s16 sit = g_SectionBeatsLeft >> 2;
                ms[0].sitout_bars = sit;
                ms[1].sitout_bars = sit;
            } else if (turn == 2) {
                ms[0].sitout_bars = g_SectionBeatsLeft >> 2;
            }
        }
    }
    /* new section: forget the last results, choose new commands */
    ms[0].last_result = 0;
    ms[0].last_perfect = 0;
    ms[1].last_result = 0;
    ms[1].last_perfect = 0;
    Command_SelectNext();
    if (g_MatchFinished == 0) {
        for (s = 0; s < 2; s++) {
            u8 *a = MF_ACTOR(s);
            if (a[4] == 0x0B) {             /* character 11: section-change events */
                if (g_SectionTurn == 3 && old != 3)
                    Actor_SendEvent(a, 0x848);
                else if ((u32)(g_SectionTurn - 1) < 2 && (old == 3 || old == 0))
                    Actor_SendEvent(MF_ACTOR(s), 0x849);
            }
        }
    }
    if (g_CommandsStarted != 0) {
        u8 t = g_SectionTurn;
        if (t < 3 && t != 0) {
            if ((s32)g_Score[(t - 1) ^ 1] < (s32)g_Score[t - 1])
                LoopSfx_FadeUp(0x14, 0x14);
            else
                LoopSfx_FadeDown(0x14, 7);
        } else {
            LoopSfx_FadeDown(0x14, 7);
        }
    }
}

/* (part of 8009A058) on a look-ahead beat outside Practice: the hype voice (once, lamp match running) and
 * the hype level at bar boundaries of a "both" section with 8+ beats left. */
static void MatchFrame_Hype(void)
{
    if (g_GameType == 3)
        return;
    if (g_FlowStep < 4 && g_LampMatchPlayers > 0 && g_SectionTurn == 3 &&
        (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft >= 8 && g_HypeVoiceDone <= 0) {
        g_HypeVoiceDone = 1;
        g_HypeVoiceTick = 1;
        g_QueuedBeatSound = 0x10F;
    }
    if (g_GameType != 3 && g_FlowStep < 4 && g_SectionTurn == 3 &&
        (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft >= 8) {
        u32 sc, level;
        if (g_GameType == 1) {
            sc = g_Score[(s8)g_ActiveSide];
        } else {
            sc = g_Score[0];
            if ((s32)sc < (s32)g_Score[1])
                sc = g_Score[1];
        }
        /* thresholds {10500, 21000} x scoring beats / 256, compared unsigned */
        level = !(sc < (Hype_Threshold[0] * g_ChartScoringBeats) >> 8);
        if (!(sc < (Hype_Threshold[1] * g_ChartScoringBeats) >> 8))
            level = 2;
        if (g_HypeLevel < (s32)level) {
            g_HypeLevel++;
            g_HypeLevelUpTick = 1;
        }
    }
}

/* (part of 8009A058) input for steps 2/3 (not Fever playback): pad reading (human sides) or the CPU's
 * command input, the timer decay, then the bar judgement once per bar. */
static inline void MatchFrame_Input(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    SideAnimRec *sa = g_SideAnim;
    s32 human0 = 0, human1 = 0, judge_time;
    s16 bb;
    /* 1P: the active side is human (the other is the CPU), VS: both, Demo (0): none */
    if (g_GameType != 0) {
        if (g_GameType == 2 || (s8)g_ActiveSide == 0)
            human0 = 1;
        if (g_GameType == 2 || (s8)g_ActiveSide != 0)
            human1 = 1;
    }
    /* judgement frame: the bar's 4th beat (the next bar's when input already started past it) minus the
     * good window */
    bb = g_BarBeat;
    if (g_BeatTimes[bb + 3] < sa[0].input_start)
        judge_time = g_BeatTimes[bb + 7] - (s8)g_JudgeWindowGood;
    else
        judge_time = g_BeatTimes[bb + 3] - (s8)g_JudgeWindowGood;
    /* QUIRK (retail): the side index 1 when P2 is human picks whose +0x04 is tested */
    if (sa[human1].input_end < judge_time && !(g_XaClock < judge_time)) {
        sa[0].steps_latched = sa[0].steps_entered;
        sa[1].steps_latched = sa[1].steps_entered;
    }
    if (human0)
        PadJudge_ReadBar(0, ms[0].command_id, judge_time);
    else
        Cpu_AdvanceCommandInput(&ms[0], &sa[0]);
    if (human1)
        PadJudge_ReadBar(1, ms[1].command_id, judge_time);
    else
        Cpu_AdvanceCommandInput(&ms[1], &sa[1]);
    MatchFrame_DecayTimers();

    /* once per bar, at the 4th beat + the good window: judge the bar */
    if (g_FlowStep < 4 && g_BarJudged == 0 &&
        !(g_XaClock < g_BeatTimes[g_BarBeat + 3] + (s8)g_JudgeWindowGood))
        MatchFrame_JudgeBar(human0, human1);
}

/* the per-bar judgement scratch (retail: stack sp+0x18..0x55 of 8009A058) */
typedef struct {
    s32 result[2];      /* judged command / clip per side */
    s32 bars[2];        /* clip length in bars */
    u8 idle[2];         /* no attack in flight */
    u8 incoming[2];     /* 1 = the opponent's attack comes in, 2 = own attack bounced back */
    u8 launch[2];       /* entered an attack with nothing incoming */
    u8 counter[2];      /* perfect attack against the incoming one */
    u8 dodge[2];        /* 1 = imperfect dodge, 2 = no defence (hit) */
    u8 autohit[2];      /* 2 = the attacker (6/7/15) allows no defence */
} BarJudge;

static void MatchFrame_JudgeSide(s32 s, BarJudge *bj) __attribute__((noinline));
static void MatchFrame_ResolveAttack(s32 s, BarJudge *bj) __attribute__((noinline));
static inline void MatchFrame_ScoreSide(s32 s, BarJudge *bj) __attribute__((always_inline));
static void MatchFrame_AddPoints(s32 s, s32 cmd) __attribute__((noinline));

/* (part of 8009A058) the bar judgement: CPU moves, misses, attack answers (counter, dodge, hit), new
 * attacks, big moves, end poses, voices, streaks, points, the next clip and its length. */
static void MatchFrame_JudgeBar(s32 human0, s32 human1)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    BarJudge bj;
    s32 s, short_section;

    if (human0)
        PadJudge_FinishBar(0, ms[0].command_id);
    if (human1)
        PadJudge_FinishBar(1, ms[1].command_id);

    /* attack situation per side */
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s], *o = &ms[s ^ 1];
        bj.idle[s] = (m->attack_state == 0);
        bj.incoming[s] = 0;
        if (o->attack_state != 0 && (o->attack_power & 1))
            bj.incoming[s] = 1;
        else if (m->attack_state != 0 && !(m->attack_power & 1))
            bj.incoming[s] = 2;
        bj.launch[s] = 0;
        bj.counter[s] = 0;
        bj.dodge[s] = 0;
        bj.autohit[s] = 0;
    }
    g_BarJudged = 1;
    g_JudgeTick = 1;

    /* judge each side's bar (Practice: only the active side; the other side's result/bars stay unset and
     * are never read) */
    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        MatchFrame_JudgeSide(s, &bj);
    }
    for (s = 0; s < 2; s++) {
        if (bj.incoming[s] != 0)
            MatchFrame_ResolveAttack(s, &bj);
    }
    /* scores never go below 0: the excess is taken back from the other side */
    if ((s32)g_Score[0] < 0) {
        u32 v = g_Score[0];
        g_Score[0] = 0;
        g_Score[1] += v;
    }
    if ((s32)g_Score[1] < 0) {
        u32 v = g_Score[1];
        g_Score[1] = 0;
        g_Score[0] += v;
    }
    Score_UpdateTier(0);
    Score_UpdateTier(1);

    /* launch new attacks from the stock, in sections with a bar left */
    short_section = g_SectionBeatsLeft < 4;
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        bj.idle[s] = (m->attack_state == 0);
        if (bj.launch[s] == 0)
            continue;
        if (!short_section && m->attack_stock != 0 && bj.idle[s]) {
            if (g_GameType != 3) {
                s16 bb = g_BarBeat;
                m->attack_stock--;
                m->attack_state = 1;
                m->attack_power = 1;
                m->attack_timer = (u16)g_BeatTimes[bb + 11] - (u16)g_BeatTimes[bb + 3];
            }
            continue;
        }
        bj.result[s] = 0;
        g_SideAnim[s].judged_cmd = 0;
        g_SideAnim[s].next_clip = 0x7B;
    }

    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        MatchFrame_ScoreSide(s, &bj);
    }

    /* an attack in flight runs for one bar */
    for (s = 0; s < 2; s++) {
        if (ms[s].attack_state != 0) {
            s16 bb = g_BarBeat;
            ms[s].attack_bar_timer = (u16)g_BeatTimes[bb + 7] - (u16)g_BeatTimes[bb + 3];
        }
    }
    if (g_BonusBars[0] != 0)
        g_BonusBars[0]--;
    if (g_BonusBars[1] != 0)
        g_BonusBars[1]--;
    Command_SelectNext();
}

/* (part of 8009A058) one side's bar: the CPU's move (Demo: both sides; 1P: the inactive side), the
 * timing (good / perfect / miss chain), the next clip, and the answer to an incoming attack. */
static void MatchFrame_JudgeSide(s32 s, BarJudge *bj)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    SideAnimRec *j = &g_SideAnim[s];
    u8 *a = MF_ACTOR(s);
    if (m->recover_bars == 0)
        m->hit_b = 0;
    if (m->recover_bars < 2)
        m->last_attacker = -1;
    m->hit_a = 0;
    m->result_kind = 0;
    m->perfect = 0;
    j->next_clip = -1;
    if (m->recover_bars == 0)
        j->next_clip = 0;
    if ((g_GameType == 0 || (g_GameType == 1 && s != (s8)g_ActiveSide)) && m->sitout_bars == 0) {
        s32 fail;
        j->input_time = 0;
        fail = j->steps_entered < m->command_len - 1;
        if (a[4] == 6 && a[0] == 0 && g_BeatAheadIndex >= 0x38)
            fail = 1;                   /* character 6, late in the song: no move */
        if (fail) {
            j->entered_cmd = 0;
            if (a[4] == 6 && a[0] == 0 && g_BeatAheadIndex >= 0x38)
                Actor_SendEvent(a, 0x640);
        } else {
            j->entered_cmd = m->command_id;
            m->result_kind = 1;
            j->first_mask = m->first_mask;
            if (rand() % ((g_CpuLevel >> 2) + 0x5A) < 0x47) {
                j->timing_offset = (s8)g_JudgeWindowGood;
            } else {
                j->timing_offset = (s8)g_JudgeWindowPerfect;
                m->perfect = 1;
            }
            if (bj->incoming[s] != 0 && rand() % 200 < g_CpuLevel + 0x3C) {
                /* answer the incoming attack: dodge (0xAA) or attack (0x6E) */
                j->entered_cmd = (g_CpuLevel + 0x32 < rand() % 0x118) ? 0xAA : 0x6E;
                m->result_kind = 2;
            } else if (g_SectionTurn == 3 && m->attack_stock != 0 && (rand() & 0x1F) == 0 &&
                       rand() % 0x5A < g_CpuLevel + 0x1E && !(a[4] == 6 && a[0] == 0)) {
                j->entered_cmd = 0x6E;  /* start an attack in a "both" section */
                m->result_kind = 2;
            }
        }
    }

    bj->bars[s] = 1;
    m->miss = 0;
    j->judged_cmd = 0;
    if (m->sitout_bars == 0) {
        m->big_move = 0;
        g_DanceRateTotal[s]++;
        g_JustCommandTotal[s]++;
        if (j->input_time >= 0) {
            s16 c = j->entered_cmd;
            s32 off;
            if (c == 0) {
                j->judged_cmd = -1;
                m->miss = 1;
            } else {
                off = j->timing_offset;
                if (off < 0)
                    off = -off;
                if ((s8)g_JudgeWindowGood < off) {
                    j->judged_cmd = -1;
                    m->miss = 1;
                } else {
                    j->judged_cmd = c;
                    m->result_kind = 1;
                    if (c == 0x6E || c == 0xAA)
                        m->result_kind = 2;
                    off = j->timing_offset;
                    if (off < 0)
                        off = -off;
                    if (!((s8)g_JudgeWindowPerfect < off)) {
                        m->perfect = 1;
                        g_PerfectCount[s]++;
                    }
                }
            }
            if (j->judged_cmd == -1) {
                /* miss: clip chain 0x7C, 0x7D .. 0x81, then 0x7C again */
                u16 lr = m->last_result;
                j->judged_cmd = ((u32)(lr - 0x7C) < 5) ? lr + 1 : 0x7C;
                if (a[7] == 0 && (rand() & 7) == 0)
                    g_QueuedBeatSound = 0x108;
            } else {
                g_GoodCount[s]++;
            }
        }
    }
    bj->result[s] = j->judged_cmd;
    if (m->sitout_bars <= 0) {
        j->next_clip = bj->result[s];
    } else {
        if (g_CommandsStarted == 0) {
            j->next_clip = (g_SectionBeatsLeft < 4) ? 0 : -1;
        } else if (g_SectionTurn != 3 && m->recover_bars == 0) {
            j->next_clip = 0;
            if (s == ((g_TurnOwner - 1) ^ 1))
                j->next_clip = 0x7B;
        }
        bj->result[s] = 0;
    }
    /* attack/dodge commands only count in a "both" section */
    if (g_SectionTurn != 3 && (bj->result[s] == 0x6E || bj->result[s] == 0xAA)) {
        bj->result[s] = 0;
        j->judged_cmd = 0;
        j->next_clip = 0x7B;
    }
    /* classify the answer to an incoming attack */
    if (m->big_move == 0) {
        if (bj->incoming[s] == 0) {
            if (bj->result[s] == 0x6E)
                bj->launch[s] = 1;
        } else {
            s8 c = m->last_attacker;
            if (c == 7 || c == 0x0F || c == 6)
                bj->autohit[s] = 2;     /* no defence against these attackers */
            else if (bj->result[s] == 0x6E && m->perfect)
                bj->counter[s] = 1;
            else if (bj->result[s] != 0xAA)
                bj->dodge[s] = 2;       /* no defence: hit */
            else if (!m->perfect)
                bj->dodge[s] = 1;       /* imperfect dodge */
        }
    }
}

/* (part of 8009A058) an incoming attack on side s: counter (sent back one power stronger; cancelled in a
 * section's last bar), hit (3 sit-out bars, 1000 + 200 per power moves from s to the other side),
 * imperfect dodge (200 + 40 per power), perfect dodge (nothing). */
static void MatchFrame_ResolveAttack(s32 s, BarJudge *bj)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    MatchSideRec *m = &ms[s], *t;
    SideAnimRec *j = &g_SideAnim[s];
    s32 tgt, pts;
    u8 eff;
    tgt = (bj->incoming[s] == 1) ? (s ^ 1) : s;     /* side holding the attack */
    t = &ms[tgt];
    if (bj->counter[s] != 0) {
        if (g_SectionBeatsLeft < 4) {
            t->attack_state = 0;
            t->attack_power = 0;
            bj->result[s] = 0;
            j->judged_cmd = 0;
            j->next_clip = 0x7B;
        } else {
            s16 bb = g_BarBeat;
            u16 b3 = g_BeatTimes[bb + 3];
            t->attack_state = 2;
            t->attack_power++;
            j->next_clip = 0xAC;
            bj->result[s] = 0xAC;
            t->attack_timer = g_BeatTimes[bb + 11] - b3;
            *(s16 *)(MF_ACTOR(s) + 0x1726) = g_BeatTimes[bb + 7] - b3;
            Actor_StartEffect(MF_ACTOR(s), 0x15);
        }
        return;
    }
    t->attack_state = 0;
    if (bj->dodge[s] >= 2) {                /* no defence: hit */
        u8 *ta = MF_ACTOR(tgt);
        m->hit_a = 1;
        m->hit_b = 1;
        bj->result[s] = 0;
        m->last_attacker = ta[4];
        j->next_clip = g_HitReactionClip[ta[4] * 2];
        eff = g_HitReactionClip[MF_ACTOR(tgt)[4] * 2 + 1];
        if (eff != 0)
            Actor_StartEffect(MF_ACTOR(s), eff);
        bj->bars[s] = 3;
        m->recover_bars = 3;
        goto hit;
    } else if (bj->autohit[s] >= 2) {       /* attacker 6/7/15: hit without a defence test */
        u8 *ta = MF_ACTOR(tgt);
        u8 ch = ta[4];
        if (ch != 7 && ch != 0x0F && ch != 6) {
            m->hit_a = 1;
            m->hit_b = 1;
            eff = g_HitReactionClip[ta[4] * 2 + 1];
            if (eff != 0)
                Actor_StartEffect(MF_ACTOR(s), eff);
        }
        if (MF_ACTOR(s)[7] == 0)
            Dancer_StartVibration(MF_ACTOR(s));
    hit:
        m->sitout_bars = 3;
        g_BonusBars[s] = 0;
        g_ScoreFlashRequest[s ^ 1] = 1;
        pts = ((s16)t->attack_power - 1) * 200 + 1000;
        g_Score[s] -= pts;
        g_ScoreShakeRequest[s] = 1;
        g_Score[s ^ 1] += pts;
        g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;
    } else if (bj->dodge[s] != 0) {         /* imperfect dodge: a smaller loss */
        j->next_clip = 0xAB;
        pts = ((s16)t->attack_power - 1) * 40 + 200;
        g_Score[s] -= pts;
        g_Score[s ^ 1] += pts;
    }
    t->attack_power = 0;
}

/* (part of 8009A058) a side's points for its judged command: the command's table value, + 30 (move) /
 * 60 (special) when perfect, a miss chain's last clip 1, doubled in bonus bars; then the score tier and
 * the last result (kept for moves, specials and the miss chain; an attack/dodge/counter keeps it unless
 * the steps latch is negative). */
static void MatchFrame_AddPoints(s32 s, s32 cmd)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    u32 pts = 0;
    if ((u32)(cmd - 1) < 0x2A || (u32)(cmd - 0x32) < 0x1F) {
        pts = g_CommandPoints[cmd];
        if (m->perfect)
            pts += ((u32)(cmd - 1) < 0x2A) ? 0x1E : 0x3C;
    } else if (cmd == 0x81) {
        pts = 1;
    }
    if (g_BonusBars[s] != 0)
        pts <<= 1;
    g_Score[s] += pts;
    Score_UpdateTier(s);

    if (cmd < 0x2B || (u32)(cmd - 0x32) < 0x1F || (u32)(cmd - 0x7C) < 6) {
        m->last_result = cmd;
        m->last_perfect = m->perfect;
    } else if (g_SideAnim[s].steps_latched < 0 || (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
        m->last_result = 0;
        m->last_perfect = 0;
    }
}

/* (part of 8009A058) one side's result: big moves (2 bars), end poses, voices, streak reactions, special
 * flags, points (x2 bonus), the last result, special clips and the clip length. */
static inline void MatchFrame_ScoreSide(s32 s, BarJudge *bj)
{
    MatchSideRec *m = &((MatchSideRec *)g_MatchSide)[s];
    SideAnimRec *j = &g_SideAnim[s];
    s32 nbars = bj->bars[s];
    u8 *a = MF_ACTOR(s);
    s32 cmd = bj->result[s], k;
    if (cmd == 0x2A || cmd == 0x28 || cmd == 0x24 || cmd == 0x1E || cmd == 0x16 ||
        cmd == 0x10 || cmd == 0x0A || cmd == 0x04 || cmd == 0x81) {
        if (g_SectionBeatsLeft < 4) {
            /* the section ends: an end pose instead */
            j->judged_cmd = 0;
            j->next_clip = rand() % g_EndPoseCount[a[4]] + 0x65;
        } else {
            /* two-bar big move */
            nbars = 2;
            m->big_move = 1;
            m->recover_bars = 2;
            m->sitout_bars = 2;
            g_SfxSide = s;
            Sfx_Play(0x0F, -1, -1, -1);
            g_BigMoveCount[s]++;
            if (cmd == 0x2A)
                g_QueuedBeatSound = 0x110;
            else if (cmd == 0x28 || cmd == 0x24 || cmd == 0x1E)
                g_QueuedBeatSound = (g_VoiceGroup[a[4]] == 1) ? Voice_BigMoveA_Group1[rand() & 3]
                                                               : Voice_BigMoveA_Other[(u32)rand() % 3];
            else if (cmd == 0x16 || cmd == 0x10 || cmd == 0x0A)
                g_QueuedBeatSound = Voice_BigMoveB[(u32)rand() % 3];
        }
    } else if ((u32)(cmd - 1) < 0x2A && g_SectionBeatsLeft < 4 && m->perfect && g_NextSectionType == 0) {
        /* perfect move in the section's last bar before a type-0 section: end pose (judged_cmd is kept
         * here, unlike above) */
        j->next_clip = rand() % g_EndPoseCount[a[4]] + 0x65;
    } else if ((rand() & 7) == 0) {
        /* character voice 0x106 for some moves */
        u8 ch = a[4];
        if ((ch == 4 && (cmd == 0x0C || cmd == 0x1A)) || (ch == 2 && (cmd == 0x14 || cmd == 0x20)) ||
            (ch == 7 && (cmd == 0x0C || cmd == 0x22)))
            g_QueuedBeatSound = 0x106;
    }

    if (m->sitout_bars > 0)
        m->sitout_bars--;
    if (m->recover_bars > 0)
        m->recover_bars--;

    if ((u32)(cmd - 1) < 0x2A) {                 /* normal moves 1..42 */
        s16 st = 1;
        if (cmd == m->command_id && (u32)((u16)m->last_result - 1) < 0x2A)
            st = m->streak + 1;
        m->streak = st;
        if (m->streak >= 4) {
            k = m->streak - 4;
            if (k >= 5)
                k = 4;
            Actor_StartEffect(a, k + 0x0F);     /* streak reaction 0x0F..0x13 */
        }
    } else if ((u32)(cmd - 0x32) < 0x1F) {      /* special moves 50..80 */
        m->streak++;
        for (k = 0; k < 0x18; k++) {
            if (cmd == g_SpecialStartIds[k]) {
                m->streak = 1;
                break;
            }
        }
        if (m->streak >= 3) {
            Actor_StartEffect(a, m->streak + 0x0F);
            if (m->streak >= 4) {
                g_SfxSide = s;
                Sfx_Play(0x0F, -1, -1, -1);
            }
        }
        /* mark the special as used (QUIRK, retail: the 53.. and 65.. ranges both mark +0x0C..) */
        if ((u32)(cmd - 0x32) < 3) {
            m->special_used[cmd - 0x32] = 1;
        } else if ((u32)(cmd - 0x35) < 0x0C) {
            if ((cmd - 0x35) & 1)
                m->special_used[3 + ((cmd - 0x35) >> 1)] = 1;
        } else if (((cmd - 0x41) & 3) == 3) {
            m->special_used[3 + ((cmd - 0x41) >> 2)] = 1;
        }
        if (m->streak == 4)
            g_QueuedBeatSound = (g_VoiceGroup[a[4]] == 1) ? Voice_BigMoveA_Group1[rand() & 3]
                                                           : Voice_BigMoveA_Other[(u32)rand() % 3];
    } else if ((u32)(cmd - 0x7C) < 6) {         /* miss chain 0x7C..0x81 */
        m->streak = cmd - 0x7B;
        if (a[7] == 0) {
            if ((s16)(cmd - 0x7B) == 2)
                g_QueuedBeatSound = 0x109;
            else if ((s16)(cmd - 0x7B) == 6)
                g_QueuedBeatSound = 0x107;
        }
    } else if (j->steps_latched < 0 || (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
        m->streak = 0;
    }

    MatchFrame_AddPoints(s, cmd);

    /* special-move clips: SpecialClipMap {cmd, bars, clip, 0}, unknown -> no clip */
    if ((u32)((u16)j->next_clip - 0x32) < 0x1F) {
        u8 *e = SpecialClipMap;
        s32 found = 0;
        if (e[1] != 0) {
            s16 nc = j->next_clip;
            do {
                if (e[0] == nc) {
                    nbars = e[1];
                    j->next_clip = e[2];
                    found = 1;
                    break;
                }
                e += 4;
            } while (e[1] != 0);
        }
        if (!found)
            j->next_clip = -1;
    }
    /* clip length: nbars bars from the bar's 4th beat */
    {
        s16 bb = g_BarBeat;
        j->clip_param = g_BeatTimes[bb + nbars * 4 + 3] - g_BeatTimes[bb + 3];
    }
}

/* (part of 8009A058) the HUD command rows: a side's row while it dances (before the first section: both),
 * otherwise its gauge x = -1; then the draw-mode reset and the gauge flash timers. */
static inline void MatchFrame_CommandRows(void)
{
    SideAnimRec *sa = g_SideAnim;
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    s32 s;
    for (s = 0; s < 2; s++) {
        if (g_CommandsStarted == 0 || (g_SectionTurn & (s + 1))) {
            u8 *a = MF_ACTOR(s);
            if (a[4] != 0xFF) {
                u16 id = ms[s].command_id;
                u16 *seq;
                if (id < 0x32)
                    seq = g_CommandTableShort[a[4] * 8 + g_PlayerCommandMode[s] * 2 + s][id];
                else
                    seq = g_CommandTableLong[a[4] * 8 + g_PlayerCommandMode[s] * 2 + s][id - 50];
                Hud_DrawCommandRow(s ? 0x11D : 0x1E, 0x71, seq, s);
            }
        } else {
            sa[s].gauge_x = -1;
        }
    }
    Hud_AddResetDrawMode();
    if (sa[0].gauge_flash > 0)
        sa[0].gauge_flash -= (u8)g_FrameStep;
    if (sa[1].gauge_flash > 0)
        sa[1].gauge_flash -= (u8)g_FrameStep;
}

/* (part of 8009A058) the Ready/GO intro until the commands start: intro poses (two dancers of the same
 * base character take different poses), the Ready sounds at 120/180 frames, idle clips, and the
 * STAGE n / Ready / GO banners. */
static inline void MatchFrame_ReadyGo(void)
{
    SideAnimRec *sa = g_SideAnim;
    s32 s;
    s32 t = g_BeatTimes[(s16)g_ChartSections[-1]] - g_XaClock;     /* frames to the intro's end */
    switch (g_ReadyGoStep) {
    case 0:
        for (s = 0; s < 2; s++)
            g_IntroPose[s] = rand() & 1;
        if ((u16)g_GameType < 3 && g_BaseCharacter[MF_ACTOR(0)[4]] == g_BaseCharacter[MF_ACTOR(1)[4]] &&
            g_IntroPose[0] == g_IntroPose[1])
            g_IntroPose[1] ^= 1;
        for (s = 0; s < 2; s++) {
            u8 *a = MF_ACTOR(s);
            u8 pose = g_IntroPose[s] + 0x67;        /* clip 0x67 or 0x68 */
            g_IntroPose[s] = pose;
            if ((a[4] == 1 && pose == 0x68) || ((a[4] == 8 || a[4] == 0x11) && pose == 0x67) ||
                ((a[4] == 2 || a[4] == 0x0D) && g_IntroPose[s] == 0x68)) {
                sa[s].clip_param = -1;
                sa[s].next_clip = g_IntroPose[s];
                if (a[4] == 2)
                    sa[s].pending_event = 0x4B0;
                else if (a[4] == 0x0D)
                    sa[s].pending_event = 0x8FD;
                MF_CTRL(0)[0x0D] = 1;
                MF_CTRL(1)[0x0D] = 1;
            }
        }
        {
            u8 st = g_StageObject[0];
            if (st != 9 && st != 5 && st != 0x0A && st != 1)
                LoopSfx_FadeUp(6, 0x2D);
        }
        g_ReadyGoStep = 1;
        /* fall through */
    case 1:
        if (t < 0x1E4) {
            for (s = 0; s < 2; s++) {
                sa[s].clip_param = 0xF8000000;
                sa[s].next_clip = g_IntroPose[s];
            }
            g_ReadyStarted = 1;
            g_ReadyGoSfxIndex = 0;
            g_ReadyGoFrames = 0;
            Sfx_Play(0x4000, -1, -1, -1);
            LoopSfx_FadeDown(0x32, 0x0F);
            g_ReadyGoStep = 2;
        }
        break;
    case 2: {
        u32 frames;
        MF_CTRL(0)[0x0D] = 0;
        MF_CTRL(1)[0x0D] = 0;
        frames = g_ReadyGoFrames + g_FrameStep;
        g_ReadyGoFrames = frames;
        if (g_ReadyGoSfxIndex < 2) {
            u8 k = g_ReadyGoSfxIndex;
            if (!(frames < ReadyGo_SfxTime[k])) {   /* {120, 180} frames: sounds 0x4001, 0x4002 */
                g_ReadyGoSfxIndex = k + 1;
                Sfx_Play(ReadyGo_SfxId[k], -1, -1, -1);
            }
        }
        if (g_CommandsStarted != 0)
            g_ReadyGoStep = -1;
        break;
    }
    default:
        break;
    }
    if (g_ReadyGoStep >= 0) {
        /* idle clip 0x6A once a side's clip has ended */
        for (s = 0; s < 2; s++) {
            if ((Actor_GetAnimStatus(MF_CTRL(s)) & 1) && sa[s].next_clip < 0) {
                sa[s].next_clip = 0x6A;
                sa[s].clip_param = 0xF8000000;
            }
        }
    }
    if (t > 0) {
        if (g_BeatIndex > 0 && g_SectionBeatsLeft < 2)
            Hud_DrawBanner_80092B28();              /* GO */
        else if (g_BeatIndex > 0 && g_SectionBeatsLeft < 5)
            Hud_DrawBanner_80092A10();              /* Ready */
        else if (g_GameType == 1 && t >= 0x0F && t < 0x258)
            Hud_DrawStageNumber(g_StagesCleared + 1);
    }
}

/* (part of 8009A058) step 4, the song end: idle clips while the result is decided (Practice: the active
 * side's clip end -> step 5), then from sub-step 6 the result poses (g_ResultClip) -> step 5. */
static inline void MatchFrame_SongEnd(void)
{
    SideAnimRec *sa = g_SideAnim;
    s32 s;
    if (g_FlowSubStep < 3) {
        s32 ended = 0;
        for (s = 0; s < 2; s++) {
            s32 st = Actor_GetAnimStatus(MF_CTRL(s));
            if (st & 1) {
                ended |= s + 1;
                if (!(st & 2)) {
                    sa[s].next_clip = 0x6A;
                    sa[s].clip_param = 0xF8000000;
                }
            }
        }
        if (g_GameType == 3 && (ended & ((s8)g_ActiveSide + 1)))
            g_FlowStep = 5;
    } else if (g_FlowSubStep >= 6) {
        u8 *stage = g_StageObject;
        for (s = 0; s < 2; s++) {
            u8 st = stage[0];
            if (st != 0 && st != 5 && st != 3 && st != 0x0B) {
                *(s32 *)(MF_CTRL(s) + 0x38) = 0x7FFFFFFF;
                *(s32 *)(MF_CTRL(s) + 0x84) = 0x7FFFFFFF;
            }
            sa[s].clip_param = 0xF8000000;
            sa[s].next_clip = g_ResultClip[s];
        }
        g_FlowStep = 5;
        g_ResultPosesStarted = 1;
    }
}

/* (part of 8009A058) step 7: Fever Time (mode 1: the winner dances a routine clip 0xA0+, character 11's
 * events) or the shared dance (both dancers at the dancer's placement, then the loser's reaction 0xBA);
 * sub-step 3 waits for the clip end (Fever Time: random winner voices) -> sub-step 4. */
static inline void MatchFrame_Fever(void)
{
    SideAnimRec *sa = g_SideAnim;
    s32 sub = g_FlowSubStep, next = -1;
    if (sub == 1) {
        if (g_FeverMode == 1) {
            s32 r = rand();
            s32 w = g_MatchWinner - 1;
            u8 *wa = MF_ACTOR(w), *la;
            sa[w].next_clip = r % g_FeverClipCount[wa[4]] + 0xA0;
            sa[g_MatchWinner - 1].clip_param = g_BeatTimes[32] - g_BeatTimes[0];
            wa = MF_ACTOR(g_MatchWinner - 1);
            if (wa[4] == 0x0B)
                Actor_SendEvent(wa, 0x848);
            if (g_StageObject[0] == 0x0B) {
                s32 ls = (g_MatchWinner - 1) ^ 1;
                la = MF_ACTOR(ls);
                if (la[4] == 0x0B && g_Stage11Side == ls) {
                    sa[ls].next_clip = 0;
                    sa[ls].clip_param = g_BeatTimes[4] - g_BeatTimes[0];
                    la[3] = 0;
                    Actor_SendEvent(MF_ACTOR(ls), 0x852);
                }
            }
            next = 3;
        } else {
            /* shared dance: both words of the other side's actor entry get the dancer's placement */
            u8 *d = g_FeverDancer;
            s32 i, base, r, len;
            for (i = 0; i < 2; i++) {
                u8 *o = g_Actors[(d[5] ^ 1) * 2 + i];
                if (o != 0) {
                    *(u32 *)(o + 0x824) = *(u32 *)(d + 0x824);
                    *(u32 *)(o + 0x828) = *(u32 *)(d + 0x828);
                    *(u32 *)(o + 0x82C) = *(u32 *)(d + 0x82C);
                    *(u32 *)(o + 0x820) = *(u32 *)(d + 0x820);
                }
            }
            base = 0;
            if ((MF_ACTOR(0)[4] == 0x0A || MF_ACTOR(0)[4] == 0x0E) &&
                (MF_ACTOR(1)[4] == 0x0A || MF_ACTOR(1)[4] == 0x0E))
                base = 10;
            r = rand();
            g_FeverWaitFrames = 0;
            g_FlowSubStep = 2;
            len = g_BeatTimes[32] - g_BeatTimes[0];
            sa[0].clip_param = len;
            sa[1].clip_param = len;
            sa[0].next_clip = base + (r % 3) * 2 + 0xB4;
            sa[1].next_clip = base + (r % 3) * 2 + 0xB5;
        }
    } else if (sub == 2) {
        /* shared dance: P1's clip ended + 60 frames: the loser reacts (0xBA) */
        if (Actor_GetAnimStatus(MF_CTRL(0)) & 1) {
            u32 n = g_FeverWaitFrames + g_FrameStep;
            g_FeverWaitFrames = n;
            if (!(n < 0x3C)) {
                if (g_MatchWinner == 1) {
                    sa[1].next_clip = 0xBA;
                    sa[1].clip_param = 0xF8000000;
                } else if (g_MatchWinner == 2) {
                    sa[0].next_clip = 0xBA;
                    sa[0].clip_param = 0xF8000000;
                }
                next = 3;
            }
        }
    } else if (sub == 3) {
        u8 *ctrl;
        if (g_FeverMode == 1) {
            s32 i;
            for (i = 0; i < g_FrameStep; i++) {
                if ((rand() & 0x3F) == 0)
                    Hiro_PlayVoice(g_MatchWinner - 1);
            }
        }
        if (g_FeverMode == 1)
            ctrl = MF_CTRL(g_MatchWinner - 1);
        else
            ctrl = MF_CTRL((g_MatchWinner - 1) & 1);
        if (Actor_GetAnimStatus(ctrl) & 1)
            next = 4;
    }
    if (next >= 0)
        g_FlowSubStep = next;
}

/* (part of 8009A058) the clip requests per side (forced clip, next clip with its pending event, or none;
 * Fever Time: only the dancer animates), the queued voice, the score panel pulse and the HUD. */
static void MatchFrame_Flush(void)
{
    MatchSideRec *ms = (MatchSideRec *)g_MatchSide;
    SideAnimRec *sa = g_SideAnim;
    s32 s;
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    for (s = 0; s < 2; s++) {
        MatchSideRec *m = &ms[s];
        SideAnimRec *j = &sa[s];
        u8 *a = MF_ACTOR(s);
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        if (!(g_StageObject[0] == 0x0B || g_FeverMode == 2 || g_FlowStep != 7 || g_FlowSubStep < 2 ||
              s == g_MatchWinner - 1))
            continue;
        if (m->force_clip >= 0) {
            Actor_RequestClip(MF_CTRL(s), 5, m->force_clip, 0x1000, 0xF8000000);
            m->force_clip = -1;
        } else if (j->next_clip >= 0) {
            s16 ev;
            Actor_RequestClip(MF_CTRL(s), 1, j->next_clip, 0x1000, j->clip_param);
            ev = j->pending_event;
            j->cur_clip = j->next_clip;
            j->next_clip = -1;
            if (ev > 0) {
                Actor_SendEvent(a, ev);
                j->pending_event = 0;
            }
        } else {
            Actor_RequestClip(MF_CTRL(s), 0, 0, 0x1000, 0);
        }
    }
    Sfx_PlayQueuedOnBeat();
    g_ScorePanelPulse[0] = 0;
    g_ScorePanelPulse[1] = 0;
    if (g_BonusBars[0] != 0)
        g_ScorePanelPulse[0] = 1;
    if (g_BonusBars[1] != 0)
        g_ScorePanelPulse[1] = 1;
    Hud_DrawMatchOverlay();
}

/* 8009D594 (200 B) Retail: leave a VS match. A challenger match the challenger won hands the 1P game
 * to that side (total score reset) and returns to state 14; otherwise back to the VS select (state 33 ->
 * mode 2, state 16). */
void VsMatch_Exit(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
    if (g_ChallengerFlag != 0 && g_MatchWinner != 0) {
        u8 other = g_ActiveSide ^ 1;
        if ((s8)other + 1 == g_MatchWinner) {
            g_ActiveSide = other;
            g_TotalScore = 0;
        }
        g_GlobalState = 0xE;
    } else {
        g_GlobalState = 0x21;
        g_NextOverlayMode = 2;
        g_NextState = 0x10;
    }
}

INCLUDE_ASM(const s32, "game_flow", VsMatch_Update);

/* 8009D7B8 (108 B) Retail: state 18. */
void VsMatch_Init(void)
{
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

INCLUDE_ASM(const s32, "game_flow", Practice_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Practice_DrawHud);

/* 8009DD08 (160 B) Retail: restart the stage's XA track for the replay, then wait until the stream
 * position passes the snapshot taken at the request (unsigned compare) -> result step 1. */
void PracticeResult_StartReplayMusic(void)
{
    s16 playing = g_XaTrackPlaying;
    g_XaClock = 0;
    if (playing == -1) {
        u8 stage = g_SceneStage;
        g_XaWaitStart = 1;
        Xa_ApplyTrackVolume(stage);
        Xa_Play(stage, 0);
        g_XaStartSnapshot = g_XaStartPos;
    } else if (g_XaStartSnapshot < g_XaCurPos) {
        g_XaWaitStart = 0;
        g_FlowStep = 1;
    }
}

/* 8009DDA8 (44 B) Retail: when the replay's XA track has ended, clear the record's playing word (+0x804)
 * and return to result step 0. */
void PracticeResult_WaitReplayEnd(void)
{
    if (g_XaTrackPlaying == -1) {
        *(s32 *)(g_PracticeRecord + 0x804) = 0;
        g_FlowStep = 0;
    }
}

/* 8009DDD4 (12 B) Retail. */
void PracticeResult_ResetChoice(void)
{
    g_PauseChoice = 0;
}

INCLUDE_RODATA(const s32, "game_flow", Str_POINTS);

INCLUDE_RODATA(const s32, "game_flow", Str_REST_TIMES);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_DrawAndInput);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_Update);

/* 8009E568 (104 B) Retail: leave Practice for the title menu (state 33 -> mode 4, state 6). */
void Practice_ExitToMenu(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
    g_GlobalState = 0x21;
    g_NextOverlayMode = 4;
    g_NextState = 6;
}

INCLUDE_ASM(const s32, "game_flow", Practice_Update);

/* 8009E8AC (116 B) Retail: state 22. */
void Practice_Init(void)
{
    g_GameType = 3;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_PracticeCommentPlayed = 0;
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 0x17;
}
