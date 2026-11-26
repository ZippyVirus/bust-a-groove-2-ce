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

extern u8 g_RouteTable[];            /* 800526AC: 17 stage bytes per route */
extern s8 g_RouteIndex;              /* 8005FB50 */
extern u8 g_RouteNode;               /* 8005FC7C */
extern s8 g_RouteNodeState[];        /* 8005FB78 */
extern u8 g_PlayerCommandMode[2];    /* 8005FBBC */
extern s8 Retail_SecretOf[];         /* 8009EC74: secret rival of a character */
extern u8 g_SideAnimCtrl[];
extern u8 *g_Actors[];
extern u8 g_SideAnim[] __attribute__((aligned(4)));
extern s32 g_MatchTimer;
extern s32 g_PlayerCharacter[2];
extern u8 g_PlayerCostume[2];
extern u8 g_PackedPlayer, D_8008A319;
extern void *g_SceneParam304, *g_SceneParam310, *g_SceneParam314;
extern u8 D_800DDF88[], D_800DDF98[], D_80155234[], D_8009F3C0[];
extern s16 g_StageId;
extern u8 *g_StageObject;
extern u8 g_StageMixLevel[];
extern s8 g_ContinueCount;
void Hud_ResetMatchState(void);
void Xa_Stop(void);
void Frame_ResetGraphics(void);
void Match_LoadSharedArchive(void *dst, void *work);
s32 Scene_LoadStep(s32 step);
void Camera_InitMatch(void);
void Actor_BindData(void *ctrl, void *actor);
void Chart_Load(s32 chart) __attribute__((noinline));
void Match_ResetState(void) __attribute__((noinline));
void LoopSfx_StartPair(void) __attribute__((noinline));

/* 800962F4 (944 B) Retail: 1P phase 0, prepare the match. Once (sub-step 0): the route node's stage (signed
 * byte) becomes the stage id and the rival's character, the rival takes the player's command mode; a node
 * state of 2+ swaps in the stage character's secret rival. The rival wears the other costume when it is the
 * player's character (12 counts as 5), else costume 0. Steps as VsMatch_LoadScene, except that step 0 stops
 * there (no fall-through to step 1) and step 3 also resets the continue count (-1). */
void Match_Prepare(void)
{
    if (g_FlowSubStep == 0) {
        s32 side = (s8)g_ActiveSide;
        s32 rival = (side + 1) & 1;
        s32 stage = (s8)g_RouteTable[g_RouteIndex * 17 + g_RouteNode];
        s32 c;
        g_StageId = stage;
        g_PlayerCharacter[rival] = stage;
        c = g_RouteNodeState[g_RouteNode];
        g_PlayerCommandMode[rival] = g_PlayerCommandMode[side];
        if (c >= 2)
            g_PlayerCharacter[rival] = Retail_SecretOf[stage];
        side = (s8)g_ActiveSide;
        c = g_PlayerCharacter[side];
        if (c == 12)
            c = 5;
        rival = (side + 1) & 1;
        if (c == g_PlayerCharacter[rival])
            g_PlayerCostume[rival] = (g_PlayerCostume[side] + 1) & 1;
        else
            g_PlayerCostume[rival] = 0;
        g_FlowSubStep = 1;
    }
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        break;
    case 1: {
        s32 ch;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        ch = g_PlayerCharacter[0];
        if (g_PlayerCostume[0] == 1)
            ch += 0x20;
        g_PackedPlayer = ch;
        ch = g_PlayerCharacter[1];
        if (g_PlayerCostume[1] == 1)
            ch += 0x20;
        D_8008A319 = ch;
        g_SceneParam314 = D_80155234;
        g_SceneParam310 = D_800DDF98;
        g_SceneParam304 = D_8009F3C0;
        g_SceneStage = *(u8 *)&g_StageId;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_ContinueCount = -1;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
}

extern s8 g_ContinueCount;           /* 8005FC0C: -1 = countdown not started */
extern s32 g_ContinueTimer;          /* 801CC4D0 */
void Continue_DrawCountdown(u8 count);
void Continue_DrawGameOver(void);
void Hiro_PlayVoice(s32 side);
void Match_UpdateFrame(void);
s32 rand(void);

/* 800966A4 (552 B) Retail: the 1P match every frame; at step 8 (lost) the continue countdown. Sub-step 0:
 * Start retries (phase 2); otherwise each 60 frames, or any of the buttons 0xF0, counts down (sound 14 on a
 * change); at 0 -> sub-step 1 for 120 frames. The countdown draws, and per frame step rand() & 0x3F == 0
 * plays a Hiro voice. Sub-step 1: GAME OVER until the timer runs out or Start -> 2. Other: phase 2. */
void Match_Update(void)
{
    s32 i;
    Match_UpdateFrame();
    if (g_MatchMusicStarted == 0 || g_FlowStep != 8)
        return;
    if (g_ContinueCount < 0) {
        g_ContinueCount = 9;
        g_FlowSubStep = 0;
        g_ContinueTimer = 0x3C;
    }
    switch (g_FlowSubStep) {
    case 0: {
        u16 pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
        if (pressed & 0x800) {
            g_RetryRequested = 1;
            g_FlowPhase = 2;
        } else {
            s8 before;
            s32 t = g_ContinueTimer - g_FrameStep;
            g_ContinueTimer = t;
            before = g_ContinueCount;
            if (t <= 0 || (pressed & 0xF0)) {
                g_ContinueCount = before - 1;
                g_ContinueTimer = 0x3C;
            }
            if (g_ContinueCount <= 0) {
                g_FlowSubStep = 1;
                g_ContinueTimer = 0x78;
            }
            if (before != g_ContinueCount)
                Sfx_Play(0xE, -1, -1, -1);
        }
        Continue_DrawCountdown((u8)g_ContinueCount);
        for (i = 0; i < g_FrameStep; i++)
            if ((rand() & 0x3F) == 0)
                Hiro_PlayVoice((s8)g_ActiveSide);
        break;
    }
    case 1: {
        s32 t = g_ContinueTimer - g_FrameStep;
        g_ContinueTimer = t;
        if (t <= 0 || (g_Pad[(s8)g_ActiveSide * 4 + 1] & 0x800))
            g_FlowSubStep = 2;
        Continue_DrawGameOver();
        break;
    }
    default:
        g_FlowPhase = 2;
        break;
    }
}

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

extern u8 g_MatchEndReady[2];        /* 801CC4D8: per side, its result animation may start */
extern u8 g_WinPoseCount[];          /* 80052B5C: win poses by character kind */
extern s16 g_ResultClip[2];          /* 801CC4F8 */
extern u8 MatchEnd_WinnerPoseFlags[];  /* 8009ED24: [winner - 1][side] */
extern s8 g_Stage11Side;             /* 801EA08C */
extern u16 g_WinnerVoiceId[];        /* 8005279C: by character */
extern u16 D_8006EF58;               /* voice slot 14 id (g_SoundSlots + 0x70), 0xFFFF = free */
extern u8 g_SideAnimCtrl[];
extern u8 g_FeverMode;
s32 Actor_GetAnimStatus(void *ctrl);
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end) __attribute__((noinline));

/* 800988CC (1592 B) Retail: match step 4, decide the winner (sub-steps). 0: ready flags clear (Practice: the
 * idle side is ready) -> 1. 1: once both sides' animations allow it (not Practice, no winner yet): winner by
 * score (signed; equal = 3, draw); per side a result clip: the winner's flagged sides a random win pose
 * (0x8C + rand() % the winner kind's pose count), a draw's second side the first's other pose (0x96..0x98),
 * else 0x96 + rand() % 3. Fever: the high score (1P: the player's, 0 when lost) and the low score must reach
 * 24000/256 x scoring beats, and stage 11 never (a draw there neither sets it; otherwise mode 1 is set and the
 * stage 11 side opposite the winner gets clip 0); mode 2 when the scores are within 1000 -> 2. 2: -> 3, a draw
 * -> 6. 3: VS the winner's voice and the loop sounds swell -> 4; 1P the win (0x101, swell) or lose (0x102)
 * voice -> 5. 4: once slot 14 is free, voice 0x1A08 (characters 10 and 14) or 0x100 -> 5. 5: once slot 14 is
 * free -> 6. */
void MatchEnd_DecideWinner(void)
{
    switch (g_FlowSubStep) {
    case 0:
        g_MatchEndReady[0] = 0;
        g_MatchEndReady[1] = 0;
        if (g_GameType == 3)
            g_MatchEndReady[(s8)(g_ActiveSide ^ 1)] = 1;
        g_FlowSubStep = 1;
        /* fall through */
    case 1: {
        s32 i, hi, lo, thr;
        if (Actor_GetAnimStatus(g_SideAnimCtrl) & 1)
            g_MatchEndReady[0] = 1;
        if (Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1)
            g_MatchEndReady[1] = 1;
        if (g_MatchEndReady[0] == 0 || g_MatchEndReady[1] == 0 || g_GameType == 3 || g_MatchWinner != 0)
            break;
        if (g_Score[0] == g_Score[1])
            g_MatchWinner = 3;
        else
            g_MatchWinner = (s32)g_Score[1] < (s32)g_Score[0] ? 1 : 2;
        for (i = 0; i < 2; i++) {
            u8 w = g_MatchWinner;
            if (MatchEnd_WinnerPoseFlags[(w - 1) * 2 + i] != 0) {
                s32 r = rand();
                g_ResultClip[i] = r % g_WinPoseCount[g_Actors[(g_MatchWinner - 1) * 2][4]] + 0x8C;
            } else if (w == 3 && i != 0) {
                s32 r = rand() & 1;
                if (!(r < g_ResultClip[0] - 0x96))
                    r++;
                g_ResultClip[1] = r + 0x96;
            } else {
                g_ResultClip[i] = rand() % 3 + 0x96;
            }
        }
        if (g_GameType == 1) {
            s32 side = (s8)g_ActiveSide;
            hi = g_Score[side];
            lo = g_Score[(s8)(g_ActiveSide ^ 1)];
            if (g_MatchWinner != side + 1) {
                hi = 0;
                lo = 0;
            }
        } else if ((s32)g_Score[0] < (s32)g_Score[1]) {
            hi = g_Score[1];
            lo = g_Score[0];
        } else {
            hi = g_Score[0];
            lo = g_Score[1];
        }
        thr = (g_ChartScoringBeats * 24000) / 256;
        if (hi < thr) {
            g_FlowSubStep = 2;
            break;
        }
        if (g_StageObject[0] == 11 && g_MatchWinner == 3) {
            g_FlowSubStep = 2;
            break;
        }
        g_FeverMode = 1;
        {
            u8 stage = g_StageObject[0];
            if (stage == 11) {
                s8 s11 = g_Stage11Side;
                if (s11 == ((g_MatchWinner - 1) ^ 1))
                    g_ResultClip[s11] = 0;
                if (g_StageObject[0] == stage) {
                    g_FlowSubStep = 2;
                    break;
                }
            }
        }
        if (!(lo < (g_ChartScoringBeats * 24000) / 256)) {
            u32 d = g_Score[0] - g_Score[1];
            if ((s32)d < 0)
                d = -d;
            if ((s32)d < 1000)
                g_FeverMode = 2;
        }
        g_FlowSubStep = 2;
        break;
    }
    case 2:
        g_FlowSubStep = 3;
        if (g_MatchWinner == 3)
            g_FlowSubStep = 6;
        break;
    case 3:
        if (g_GameType == 2) {
            Sfx_PlayInSlot(0xE, g_WinnerVoiceId[g_PlayerCharacter[g_MatchWinner - 1]], -1, -1, -1);
            LoopSfx_FadeSwell(0x64, 0x55, 0x14);
            g_FlowSubStep = 4;
        } else {
            s32 w1 = g_MatchWinner - 1;
            if (w1 == (s8)g_ActiveSide) {
                Sfx_PlayInSlot(0xE, 0x101, -1, -1, -1);
                LoopSfx_FadeSwell(0x64, 0x55, 0x14);
            } else if (w1 == (s8)(g_ActiveSide ^ 1)) {
                Sfx_PlayInSlot(0xE, 0x102, -1, -1, -1);
            }
            g_FlowSubStep = 5;
        }
        break;
    case 4:
        if (D_8006EF58 == 0xFFFF) {
            s32 c = g_PlayerCharacter[g_MatchWinner - 1];
            Sfx_PlayInSlot(0xE, (c == 10 || c == 14) ? 0x1A08 : 0x100, -1, -1, -1);
            g_FlowSubStep = 5;
        }
        break;
    case 5:
        if (D_8006EF58 == 0xFFFF)
            g_FlowSubStep = 6;
        break;
    }
}

extern u8 g_MatchFinished;           /* 8005FC02 */
extern u8 g_SideAnimCtrl[];          /* 80060CC8: two 0x98-byte animation controllers */
extern u16 g_SoundSlots[];           /* 8006EEE8: 8-byte voice slots, +0 id (0xFFFF = free) */
extern s32 g_WaitCondE520;           /* 8005E520 */
extern u8 g_FeverMode;               /* 8005FBB0 */
s32 Actor_GetAnimStatus(void *ctrl); /* 80027A80 */
/* calls, as in retail (inlining would not fit the retail code area) */
void LoopSfx_FadeDown(s16 duration, u8 target) __attribute__((noinline));
void LoopSfx_FadeSwell(s16 duration, u8 target, u8 end) __attribute__((noinline));

/* 80098F04 (280 B) Retail: match step 5. Once the XA track has ended the match counts as finished; when
 * both dancers' animations are idle (status bit 0), voice slots 14, 17 and 18 are free and the E520 wait
 * flag is clear: Fever mode -> step 6 (sub-step 0); otherwise the loop sounds fade down and a 1P match the
 * active side lost -> step 8, anything else -> step 9. */
void MatchEnd_WaitIdleAndBranch(void)
{
    if (g_XaTrackPlaying != -1)
        return;
    g_MatchFinished = 1;
    if (!(Actor_GetAnimStatus(g_SideAnimCtrl) & 1))
        return;
    if (!(Actor_GetAnimStatus(g_SideAnimCtrl + 0x98) & 1))
        return;
    if (g_SoundSlots[0x70 / 2] != 0xFFFF || g_SoundSlots[0x88 / 2] != 0xFFFF || g_SoundSlots[0x90 / 2] != 0xFFFF)
        return;
    if (g_WaitCondE520 != 0)
        return;
    if (g_FeverMode != 0) {
        g_FlowSubStep = 0;
        g_FlowStep = 6;
        return;
    }
    LoopSfx_FadeDown(0x32, 7);
    if (g_GameType == 1 && (s8)g_ActiveSide != g_MatchWinner - 1)
        g_FlowStep = 8;
    else
        g_FlowStep = 9;
}

extern u8 *g_Actors[];               /* 80060E30: 8-byte records, +0 the actor */
extern u8 *g_FeverDancer;            /* 8008A31C */
extern s32 g_FeverParam;             /* 8008A30C */
extern u8 g_FeverStarted;            /* 8005FC81 */
s32 Fever_LoadStep(s32 step);        /* 800313EC: 0 when the load step has finished */
void Chart_Load(s32 chart) __attribute__((noinline));

/* 8009901C (372 B) Retail: match step 6, Fever Time load (sub-steps). 0: once the XA track has ended,
 * the winner becomes the Fever dancer, the loser's +0x824 record supplies the Fever parameter (+8), load
 * step 0. 1: load step 1 until done, then XA track 0x1C. 2: XA clock reset; once the stream passes the
 * start snapshot (unsigned), chart 12 loads, Fever starts -> step 7, loop sounds fade down. */
void FeverTime_Begin(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (g_XaTrackPlaying == -1) {
            u8 *loser = g_Actors[(g_MatchWinner & 1) * 2];
            u8 *winner = g_Actors[((g_MatchWinner - 1) & 1) * 2];
            u8 *rec = *(u8 **)(loser + 0x824);
            g_FeverDancer = winner;
            g_FeverParam = *(s32 *)(rec + 8);
            Fever_LoadStep(0);
            g_FlowSubStep = 1;
        }
        break;
    case 1:
        if (Fever_LoadStep(1) == 0) {
            Xa_ApplyTrackVolume(0x1C);
            Xa_Play(0x1C, 0);
            g_XaWaitStart = 1;
            g_FlowSubStep = 2;
            g_XaStartSnapshot = g_XaStartPos;
        }
        break;
    case 2:
        g_XaClock = 0;
        if (g_XaStartSnapshot < g_XaCurPos) {
            g_XaWaitStart = 0;
            g_QueuedBeatSound = -1;
            Chart_Load(0xC);
            g_FeverStarted = 1;
            g_FlowSubStep = 0;
            g_FlowStep = 7;
            LoopSfx_FadeDown(0x32, 0x14);
        }
        break;
    }
}

void Hud_DrawJitterWord(void);

/* 80099190 (224 B) Retail: Fever Time sub-steps. 0: the jitter word while the chart's first beat frame is
 * below 181, sub-step 1 once the XA clock reaches it. 4: XA fades over 80 frames, the loop sounds swell
 * (80, 0x55, 7) -> 5. 5: once the XA track has ended -> match step 9. */
void FeverTime_Update(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (g_ChartFirstBeatFrame < 0xB5)
            Hud_DrawJitterWord();
        if (!(g_XaClock < g_ChartFirstBeatFrame))
            g_FlowSubStep = 1;
        break;
    case 4:
        Xa_RequestFade(0x50);
        LoopSfx_FadeSwell(0x50, 0x55, 7);
        g_FlowSubStep = 5;
        /* fall through */
    case 5:
        if (g_XaTrackPlaying == -1)
            g_FlowStep = 9;
        break;
    }
}

/* 80099270 (16 B) Retail. */
void Match_SetExitPhase(void)
{
    g_FlowPhase = 2;
}

extern u8 Cmd_BothTurnPairTable[];   /* both-turn command pairs, 2 per special id */
extern s16 g_SectionBeatsLeft;
extern u8 g_SectionTurn, g_CommandsStarted, g_InputWindowDelay;
extern u8 g_SpecialStartIds[];       /* +0 / +8 / +0x10: start ids for the three section lengths */
extern u8 g_CmdByLevel[];            /* command id by level */
extern u8 D_8009ECF0[];              /* single-turn special ids, indexed by special - 0x32 */
extern u8 g_PlayerCommandMode[2];
extern u8 g_CommandTableShort[], g_CommandTableLong[];   /* u16 *[side][mode][kind] command lists */
void PadJudge_OpenWindow(s32 delay);

/* the start id of a section-length class: the highest k <= start whose history byte hist[base - k] is 0
 * (start itself when none is); k may exceed base (retail reads below the history row) */
static inline u8 Command_PickStart(u8 *hist, s32 base, s32 start, u8 *ids)
{
    s32 k;
    for (k = start; k >= 0; k--)
        if (hist[base - k] == 0)
            break;
    if (k < 0)
        k = start;
    return ids[base - k];
}

/* 80099280 (1224 B) Retail: choose each side's next command (Practice: the active side only), id in side
 * record +2. 0 while the side is locked (+0x20), or once commands started (beats left < 4 or no turn); the
 * both-turn section (turn 3) takes a pair-table entry of the side's special (+0x18, 1..0x2A) or the level's
 * command; the turn owner (turn = side + 1) takes its special's id (1..0x50, table D_8009ECF0 - 0x32) and when
 * that is 0 a start id by the beats left (<6, 10..13, 18+: class 0; 6..9: class 1; 14..17: class 2) from
 * the class's history row; others 0. Then +6 = old +4, +4 = the command's first button, +8 = its length
 * (ids below 0x32 from the short table, others the long table at id - 0x32), +0x31 = 0. Last, the pad judge
 * window opens with the input delay. */
void Command_SelectNext(void)
{
    s32 beats = g_SectionBeatsLeft;
    s32 s;
    for (s = 0; s < 2; s++) {
        u8 *m, *tbl;
        u16 *cmd;
        u16 id;
        s32 n;
        if (g_GameType == 3 && s != (s8)g_ActiveSide)
            continue;
        m = g_MatchSide + s * 0x32;
        if (*(s16 *)(m + 0x20) != 0) {
            *(u16 *)(m + 2) = 0;
        } else if ((beats < 4 || g_SectionTurn == 0) && g_CommandsStarted != 0) {
            *(u16 *)(m + 2) = 0;
        } else if (g_SectionTurn == 3) {
            s32 sp = *(s16 *)(m + 0x18);
            if (sp != 0 && sp < 0x2B)
                *(u16 *)(m + 2) = Cmd_BothTurnPairTable[sp * 2 + (m[0x1A] ^ 1)];
            else
                *(u16 *)(m + 2) = g_CmdByLevel[*(u16 *)(m + 0x1C)];
        } else if (g_SectionTurn != s + 1) {
            *(u16 *)(m + 2) = 0;
        } else {
            s32 sp = *(s16 *)(m + 0x18);
            s32 pick = 1;
            if (sp != 0 && sp < 0x51) {
                *(u16 *)(m + 2) = *(D_8009ECF0 + sp - 0x32);
                pick = *(u16 *)(m + 2) == 0;
            }
            if (pick) {
                s32 lv = *(u16 *)(m + 0x1C);
                s32 cls;
                if (beats < 6)
                    cls = 0;
                else if (beats < 10)
                    cls = 1;
                else if (beats < 14)
                    cls = 0;
                else
                    cls = beats < 0x12 ? 2 : 0;
                if (cls == 0)
                    *(u16 *)(m + 2) = Command_PickStart(m + 9, 2, lv >> 1, g_SpecialStartIds);
                else if (cls == 1)
                    *(u16 *)(m + 2) = Command_PickStart(m + 0xC, 5, lv * 5 / 4, g_SpecialStartIds + 8);
                else
                    *(u16 *)(m + 2) = Command_PickStart(m + 0x12, 3, lv * 3 / 4, g_SpecialStartIds + 0x10);
            }
        }
        id = *(u16 *)(m + 2);
        *(u16 *)(m + 6) = *(u16 *)(m + 4);
        tbl = id < 0x32 ? g_CommandTableShort : g_CommandTableLong;
        tbl += s * 4 + g_PlayerCommandMode[s] * 8 + g_Actors[s * 2][4] * 32;
        cmd = (*(u16 ***)tbl)[id < 0x32 ? id : id - 0x32];
        *(u16 *)(m + 4) = cmd[0];
        for (n = 0; cmd[n] != 0; n++)
            ;
        m[8] = n;
        m[0x31] = 0;
    }
    PadJudge_OpenWindow((s8)g_InputWindowDelay);
}

extern u8 g_ReadyGoStep, g_ReadyStarted, g_ResultPosesStarted, g_BonusLatched;
extern u8 g_BonusBars[2], g_ScorePanelPulse[2], g_ScoreFlashRequest[2], g_ScoreShakeRequest[2];
extern s32 g_BigMoveCount[2], g_GoodCount[2], g_DanceRateTotal[2], g_PerfectCount[2], g_JustCommandTotal[2];
extern u8 g_SideAnim[] __attribute__((aligned(4)));   /* 8005E2E8: two 0x24-byte records */
void PadJudge_ResetSides(void);      /* 80012084 */
void Command_SelectNext(void) __attribute__((noinline));

/* 80099748 (596 B) Retail: reset the match: Ready/GO, Fever, pause, queued beat sound (-1), result flags;
 * per side the score, bonus/flash/shake bytes, counters and the 0x32-byte side record (+0 = -1, +0x1B = 2,
 * +0x2F = 0xFF, the rest of the used fields 0, the three command-history rows +9/+0xC/+0x12 cleared); the
 * winner is cleared inside the side loop as retail does. Then the first commands, the pad judges, and the
 * two side animation ids (+0xA, +0x2E) = -1. */
void Match_ResetState(void)
{
    s32 s;
    u32 k;
    g_ReadyGoStep = 0;
    g_FeverMode = 0;
    g_PauseActive = 0;
    g_QueuedBeatSound = -1;
    g_ReadyStarted = 0;
    g_ResultPosesStarted = 0;
    g_FeverStarted = 0;
    g_MatchFinished = 0;
    g_BonusLatched = 0;
    for (s = 0; s < 2; s++) {
        u8 *m = g_MatchSide + s * 0x32;
        g_Score[s] = 0;
        g_BonusBars[s] = 0;
        g_ScorePanelPulse[s] = 0;
        g_ScoreFlashRequest[s] = 0;
        g_ScoreShakeRequest[s] = 0;
        g_BigMoveCount[s] = 0;
        g_GoodCount[s] = 0;
        g_DanceRateTotal[s] = 0;
        g_PerfectCount[s] = 0;
        g_JustCommandTotal[s] = 0;
        g_MatchWinner = 0;
        *(s16 *)(m + 0x00) = -1;
        *(s16 *)(m + 0x02) = 0;
        *(s16 *)(m + 0x04) = 0;
        *(s16 *)(m + 0x06) = 0;
        *(s16 *)(m + 0x16) = 0;
        *(s16 *)(m + 0x18) = 0;
        m[0x1A] = 0;
        m[0x1B] = 2;
        *(s16 *)(m + 0x1E) = 0;
        *(s16 *)(m + 0x1C) = 0;
        *(s16 *)(m + 0x20) = 0;
        *(s16 *)(m + 0x22) = 0;
        m[0x28] = 0;
        m[0x29] = 0;
        m[0x2A] = 0;
        m[0x2C] = 0;
        m[0x2D] = 0;
        m[0x2E] = 0;
        m[0x2F] = 0xFF;
        m[0x30] = 0;
        *(s16 *)(m + 0x26) = 0;
        m[0x31] = 0;
        for (k = 0; k < 3; k++)
            m[0x09 + k] = 0;
        for (k = 0; k < 6; k++)
            m[0x0C + k] = 0;
        for (k = 0; k < 4; k++)
            m[0x12 + k] = 0;
    }
    Command_SelectNext();
    PadJudge_ResetSides();
    *(s16 *)(g_SideAnim + 0x0A) = -1;
    *(s16 *)(g_SideAnim + 0x2E) = -1;
}

extern u16 *g_ChartTable[];          /* 8004F280: chart headers */
extern u16 g_BeatTimes[0x1B0];       /* 8005F7E0: frame of each beat */
extern u16 *g_ChartCursor, *g_ChartSections;
extern s16 g_ChartDuration;
extern s16 g_BarStartFrame, g_BarBeat, g_FramesSinceBar, g_SectionBeatsLeft;
extern s32 g_BeatPosition;
extern u8 g_SoloSectionCount, g_BarJudged, g_SectionTurn, g_NextSectionType, g_NextSectionBeats;
extern u8 g_TurnOwner, g_TurnOwner2, g_InputWindowDelay, g_CommandsStarted;
void TimingGauge_BuildTimes(void) __attribute__((noinline));
void TimingGauge_ScaleToPixels(s32 width) __attribute__((noinline));

/* 8009999C (448 B) Retail: load chart `chart` (header: first beat frame, duration, beats, intro beats;
 * sections follow). Beat i falls at first + (beats/2 + i * duration) / beats (signed, 432 beats); the
 * beat and section state resets, judge windows 1/5, input delay 5, bar = beat 4 - beat 0, judge offset
 * = beat 3 - beat 0, then the timing gauge is rebuilt (182 px). */
void Chart_Load(s32 chart)
{
    u16 *h = g_ChartTable[chart];
    u16 first = h[0], dur = h[1], beats = h[2], intro = h[3];
    s32 div = (s16)beats, acc = (s16)beats / 2;
    u32 i;
    g_ChartCursor = h + 4;
    g_ChartSections = h + 4;
    g_ChartFirstBeatFrame = first;
    g_ChartTotalBeats = beats;
    g_ChartDuration = dur;
    g_ChartScoringBeats = beats - intro;
    g_ChartIntroBeats = intro;
    for (i = 0; i < 0x1B0; i++) {
        g_BeatTimes[i] = first + acc / div;
        acc += (s16)dur;
    }
    g_BarStartFrame = 0;
    g_BarBeat = 0;
    g_FramesSinceBar = 0;
    g_BeatIndex = 0;
    g_BeatAheadIndex = 0;
    g_BeatPosition = 0;
    g_SoloSectionCount = 0;
    g_BarJudged = 0;
    g_SectionBeatsLeft = 0;
    g_SectionTurn = 0;
    g_NextSectionType = 0;
    g_NextSectionBeats = 0;
    g_TurnOwner = 0;
    g_JudgeWindowPerfect = 1;
    g_TurnOwner2 = 0;
    g_JudgeWindowGood = 5;
    g_InputWindowDelay = 5;
    g_BarFrames = g_BeatTimes[4] - g_BeatTimes[0];
    g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];
    TimingGauge_BuildTimes();
    TimingGauge_ScaleToPixels(0xB6);
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_CommandsStarted = 0;
}

extern s32 g_MatchTimer;             /* 8006EE78 */
extern s32 g_PlayerCharacter[2];     /* 8005FB90 */
extern u8 g_PlayerCostume[2];        /* 8005FB58 */
extern u8 g_PackedPlayer, D_8008A319; /* 8008A318: character + 0x20 for costume 1, per side */
extern void *g_SceneParam304, *g_SceneParam310, *g_SceneParam314;
extern u8 D_800DDF88[], D_800DDF98[], D_80155234[], D_8009F3C0[];
extern s16 g_StageId;                /* 8005FB56: read as lbu and lh */
extern u8 *g_StageObject;            /* 8008A2C8: +0 chart number */
extern u8 g_StageMixLevel[];         /* 800527C0 */
void Hud_ResetMatchState(void);
void Xa_Stop(void);                  /* 800356F8 */
void Frame_ResetGraphics(void);      /* 8002CA20 */
void Match_LoadSharedArchive(void *dst, void *work);   /* 8001DFAC */
s32 Scene_LoadStep(s32 step);        /* 80033324: 0 when the step has finished */
void Camera_InitMatch(void);         /* 80013E50 */
void Actor_BindData(void *ctrl, void *actor);          /* 80029088 */
void Match_ResetState(void) __attribute__((noinline));
void LoopSfx_StartPair(void) __attribute__((noinline));

/* 80099B5C (612 B) Retail: VS phase 0, load the scene (steps). 0: HUD reset, XA stop; a retry skips to step 3,
 * else all SFX stop -> 1. 1: graphics reset, the shared archive, both sides' packed character (+0x20 for
 * costume 1), the scene parameters and stage, scene load step 0 -> 2. 2: scene load step 1 until done -> 3.
 * 3: match timer and music flags clear, camera, the four animation controllers bound to the actors, the
 * stage's chart, both side animations reset (0x6A, 0xF8000000, 0), match reset, the stage's mix level, the
 * loop sounds -> phase 1, step 0. */
void VsMatch_LoadScene(void)
{
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1: {
        s32 c;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        c = g_PlayerCharacter[0];
        if (g_PlayerCostume[0] == 1)
            c += 0x20;
        g_PackedPlayer = c;
        c = g_PlayerCharacter[1];
        if (g_PlayerCostume[1] == 1)
            c += 0x20;
        D_8008A319 = c;
        g_SceneParam314 = D_80155234;
        g_SceneParam310 = D_800DDF98;
        g_SceneParam304 = D_8009F3C0;
        g_SceneStage = *(u8 *)&g_StageId;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
}

extern u8 D_8009ED90[];              /* CPU press-count ranges by command length - 2 */
extern u8 g_CpuLevel;                /* 8005FB51 */
extern u16 CpuTiming_Len2[], CpuTiming_Len3[], CpuTiming_Len4[], CpuTiming_Len5[], CpuTiming_Len6[],
    CpuTiming_Len7[];                /* 8009ED2C..: press beat positions, (len - 1) per count */

/* 80099DC0 (664 B) Retail: CPU input for a side (side record, CPU state). Once per command the CPU picks a
 * count 1..range (rand() % D_8009ED90[len - 2] + 1, side +0x31). Per frame step a rand() % ((level + 50) * 8)
 * of 0 makes it fumble (+0x10 = -1). +0xE clears. While its position +0x10 is below len - 1 it advances once
 * the beat position (& 0x3FF) reaches the timing table entry [(len - 1) * (count - 1) + position].
 * Retail quirk: a length above 7 takes no table entry and compares with the caller's $s2 (kept here). */
void Cpu_AdvanceCommandInput(u8 *side, u8 *cpu)
{
    s32 stale, pos, beat, at, i;
    u32 len;
    __asm__ volatile("move %0, $18" : "=r"(stale));
    if ((s8)side[0x31] == 0 && side[8] >= 2)
        side[0x31] = rand() % D_8009ED90[side[8] - 2] + 1;
    for (i = 0; i < g_FrameStep; i++)
        if (rand() % ((g_CpuLevel + 0x32) * 8) <= 0)
            cpu[0x10] = 0xFF;
    cpu[0xE] = 0;
    pos = (s8)cpu[0x10];
    if (pos < 0)
        return;
    len = side[8];
    if (!(pos < (s32)len - 1) || len < 2)
        return;
    beat = g_BeatPosition & 0x3FF;
    switch (len - 2) {
    case 0: at = CpuTiming_Len2[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 1]; break;
    case 1: at = CpuTiming_Len3[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 2]; break;
    case 2: at = CpuTiming_Len4[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 3]; break;
    case 3: at = CpuTiming_Len5[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 4]; break;
    case 4: at = CpuTiming_Len6[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 5]; break;
    case 5: at = CpuTiming_Len7[(s8)cpu[0x10] + ((s8)side[0x31] - 1) * 6]; break;
    default: at = stale; break;
    }
    if (!(beat < at))
        cpu[0x10] += 1;
}

INCLUDE_ASM(const s32, "game_flow", Match_UpdateFrame);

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

void Xa_Update(s32 wait_start);      /* 80035AA8 */
void Sound_UpdateVoiceSlots(void);   /* 8002CFCC */
void Frame_Begin(void);              /* 8002C7F0 */
void LoopSfx_UpdateFade(void);
void VsMatch_LoadScene(void);
void Match_UpdateFrame(void);
extern u16 D_8005FD62, D_8005FD6A;   /* g_Pad +2 / +0xA: pressed buttons of side 0 / 1 */
void Pause_CheckOpen(void) __attribute__((noinline));
void VsMatch_Exit(void) __attribute__((noinline));

/* 8009D65C (348 B) Retail: state 19, VS every frame. Phase 0 loads the scene, phase 1 runs the match
 * (pause check before step 4); at the result (step 6 sub-step >= 2, or step 7) Start on a winning side's pad
 * (winner bit 0 = side 0, bit 1 = side 1, so both on a draw) -> phase 2, which leaves the match. */
/* one shared epilogue instead of tail calls: the routine is pinned and must fit its retail size */
void VsMatch_Update(void) __attribute__((optimize("no-optimize-sibling-calls")));
void VsMatch_Update(void)
{
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 0:
        VsMatch_LoadScene();
        break;
    case 1:
        Match_UpdateFrame();
        if (g_MatchMusicStarted != 0) {
            if (g_FlowStep < 4)
                Pause_CheckOpen();
            if ((g_FlowStep == 6 && g_FlowSubStep >= 2) || g_FlowStep == 7) {
                u8 w = g_MatchWinner;
                u32 pressed = (w & 1) ? D_8005FD62 : 0;
                if (w & 2)
                    pressed |= D_8005FD6A;
                if (pressed & 0x800)
                    g_FlowPhase = 2;
            }
        }
        break;
    case 2:
        VsMatch_Exit();
        break;
    }
}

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

extern u8 D_80052E14[];              /* Practice scene stage for stage ids 12.. */
extern u8 *g_SideWorkBuffer[2];      /* per side: the practice record */

/* 8009D824 (736 B) Retail: Practice phase 0, load the scene (steps, as VsMatch_LoadScene). Step 1 packs only
 * the active side's character (+0x20 for costume 1; the other side 0xFF); stage ids from 12 map through
 * D_80052E14. Step 3 takes the other side's work buffer as the practice record (count +0x800 = 0). */
void Practice_LoadScene(void)
{
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if ((s8)g_RetryRequested != 0) {
            g_FlowStep = 3;
            break;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1: {
        s32 c;
        Frame_ResetGraphics();
        Match_LoadSharedArchive(D_800DDF88, D_800DDF98);
        if ((s8)g_ActiveSide == 0) {
            c = g_PlayerCharacter[0];
            if (g_PlayerCostume[0] == 1)
                c += 0x20;
            g_PackedPlayer = c;
            D_8008A319 = 0xFF;
        } else {
            c = g_PlayerCharacter[1];
            if (g_PlayerCostume[1] == 1)
                c += 0x20;
            D_8008A319 = c;
            g_PackedPlayer = 0xFF;
        }
        g_SceneStage = *(u8 *)&g_StageId;
        if (g_SceneStage >= 0xC)
            g_SceneStage = D_80052E14[g_SceneStage - 0xC];
        g_SceneParam310 = D_800DDF98;
        g_SceneParam314 = D_80155234;
        g_SceneParam304 = D_8009F3C0;
        Scene_LoadStep(0);
        g_FlowStep = 2;
    }
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        break;
    case 3: {
        u8 *rec;
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        rec = g_SideWorkBuffer[(s8)(g_ActiveSide ^ 1)];
        g_PracticeRecord = rec;
        *(s32 *)(rec + 0x800) = 0;
        Camera_InitMatch();
        Actor_BindData(g_SideAnimCtrl, g_Actors[0]);
        Actor_BindData(g_SideAnimCtrl + 0x98, g_Actors[2]);
        Actor_BindData(g_SideAnimCtrl + 0x4C, g_Actors[1]);
        Actor_BindData(g_SideAnimCtrl + 0xE4, g_Actors[3]);
        Chart_Load(*g_StageObject);
        *(s16 *)(g_SideAnim + 0x18) = 0x6A;
        *(s32 *)(g_SideAnim + 0x1C) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x20) = 0;
        *(s16 *)(g_SideAnim + 0x3C) = 0x6A;
        *(s32 *)(g_SideAnim + 0x40) = 0xF8000000;
        *(s16 *)(g_SideAnim + 0x44) = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_RetryRequested = 0;
        g_FlowPhase = 1;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        break;
    }
    }
}

extern s16 Practice_HudColumnX[2];   /* 8009EDF8: side 1 reads past the image end (retail quirk) */
extern const char Str_POINTS[], Str_REST_TIMES[];
s32 Font_DrawNumber(s32 r, s32 g, s32 b, s32 x, s32 y, s32 font, s32 a6, s32 a7, s32 value);  /* 8001FC48: returns the width */
const char Str_LEVEL[8] = "LEVEL";   /* 8008F7FC */

/* 8009DB04 (516 B) Retail: the Practice side column: LEVEL (score tier + 1), POINTS, and REST TIMES =
 * min(beats - look-ahead beat + 1, beats - the last section's start) in bars, (n + 2) >> 2 (arithmetic). */
void Practice_DrawHud(void)
{
    s32 x = Practice_HudColumnX[(s8)g_ActiveSide];
    s32 beats, rest, last;
    Font_DrawText(0x80, 0x80, 0x80, x, 0x3C, 0x11, 0, 1, Str_LEVEL);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x50, 0x12, 0, 1,
                    *(u16 *)(g_MatchSide + (s8)g_ActiveSide * 0x32 + 0x1C) + 1);
    Font_DrawText(0x80, 0x80, 0x80, x, 0x6E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x82, 0x12, 0, 1, g_Score[(s8)g_ActiveSide]);
    beats = g_ChartTotalBeats;
    rest = beats - g_BeatAheadIndex + 1;
    last = beats - ((s16 *)g_ChartSections)[-1];
    if (last < rest)
        rest = last;
    Font_DrawText(0x80, 0x80, 0x80, x, 0xA0, 0x11, 0, 1, Str_REST_TIMES);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0xB4, 0x12, 0, 1, (rest + 2) >> 2);
}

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

const char Str_RESULT[8] = "RESULT";                       /* 8008F818 */
const char Str_FINISH_COMBO[16] = "FINISH COMBO";           /* 8008F820 */
const char Str_DANCE_RATE[12] = "DANCE RATE";               /* 8008F830 */
const char Str_Percent[4] = "%";                            /* 8008F83C */
const char Str_JUST_COMMAND_RATE[20] = "JUST COMMAND RATE"; /* 8008F840 */
const char Str_RETRY_Result[8] = "RETRY";                   /* 8008F854 */
const char Str_QUIT_Result[8] = "QUIT";                     /* 8008F85C */
extern s32 g_BigMoveCount[2], g_GoodCount[2], g_DanceRateTotal[2], g_PerfectCount[2], g_JustCommandTotal[2];
void Match_ReplayReset(void);        /* 80031E70 */

/* 8009DDE0 (1296 B) Retail: the Practice result screen: RESULT, FINISH COMBO (big moves), DANCE RATE and
 * JUST COMMAND RATE (100 x good / total and 100 x perfect / just-command total, signed; the "%" follows at
 * the number's returned width + 122), POINTS. Left (0x8000) picks RETRY, right (0x2000) QUIT (both: no
 * change; a change sounds 0x18); the choice draws bright. Circle/Start (0x840): phase/step/sub-step 0, frame
 * cleanup, sound 0x17; RETRY replays (retry flag), QUIT leaves for the title menu (state 33 -> mode 4,
 * state 6). */
void PracticeResult_DrawAndInput(void)
{
    s32 rate, w;
    u16 pressed;
    s8 old;
    u8 c;
    Font_DrawText(0x80, 0x80, 0x80, 0xC8, 0x18, 0x13, 0, 1, Str_RESULT);
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x32, 0x11, 0, 1, Str_FINISH_COMBO);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x40, 0x12, 0, 1, g_BigMoveCount[(s8)g_ActiveSide]);
    rate = (g_GoodCount[(s8)g_ActiveSide] * 100) / g_DanceRateTotal[(s8)g_ActiveSide];
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x56, 0x11, 0, 1, Str_DANCE_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x64, 0x12, 0, 1, rate);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 0x64, 0x12, 0, 1, Str_Percent);
    rate = (g_PerfectCount[(s8)g_ActiveSide] * 100) / g_JustCommandTotal[(s8)g_ActiveSide];
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x7A, 0x11, 0, 1, Str_JUST_COMMAND_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x88, 0x12, 0, 1, rate);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 0x88, 0x12, 0, 1, Str_Percent);
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x9E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0xAC, 0x12, 0, 1, g_Score[(s8)g_ActiveSide]);
    pressed = g_Pad[(s8)g_ActiveSide * 4 + 1];
    old = (s8)g_PauseChoice;
    if ((pressed & 0xA000) != 0xA000) {
        if (pressed & 0x8000)
            g_PauseChoice = 0;
        else if (pressed & 0x2000)
            g_PauseChoice = 1;
    }
    if (old != (s8)g_PauseChoice)
        Sfx_Play(0x18, -1, -1, -1);
    c = (s8)g_PauseChoice != 0 ? 0x40 : 0x80;
    Font_DrawText(c, c, c, 0x78, 0xC8, 0x14, 0, 1, Str_RETRY_Result);
    c = (s8)g_PauseChoice != 0 ? 0x80 : 0x40;
    Font_DrawText(c, c, c, 0x12C, 0xC8, 0x14, 0, 1, Str_QUIT_Result);
    if (pressed & 0x840) {
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        Frame_EndCleanup();
        if ((s8)g_PauseChoice == 0) {
            Sfx_StopAll();
            Sfx_Play(0x17, -1, -1, -1);
            g_RetryRequested = 1;
            Match_ReplayReset();
        } else {
            Sound_CloseBanksFrom(2);
            Sfx_Play(0x17, -1, -1, -1);
            g_UnknownE6B4 = 1;
            Sound_SetMixLevel(0, 0);
            g_GlobalState = 0x21;
            g_NextOverlayMode = 4;
            g_NextState = 6;
        }
    }
}

extern s32 g_PracticeResultFade;     /* 801CC504 */
void Exe_FrameUpdateA(void);         /* 8001361C */
void Exe_FrameUpdateB(void);         /* 8002F1EC */
void SetTile(void *p);
void SetSemiTrans(void *p, s32 abe);
void Actor_RequestClip(void *ctrl, s32 mode, s32 clip, s32 speed, s32 data);   /* 80027B10 */
void PracticeResult_StartReplayMusic(void) __attribute__((noinline));
void PracticeResult_WaitReplayEnd(void) __attribute__((noinline));
void PracticeResult_DrawAndInput(void) __attribute__((noinline));

/* 8009E2F0 (632 B) Retail: Practice result every frame. Step 0 restarts the replay music, step 1 waits for
 * its end; the frame updates and the result screen run, the fade (+4 per frame step, max 64) darkens the
 * screen with a semi-transparent 512x240 tile (+ its DR_TPAGE) on ordering-table slot 0. During the replay
 * (step 1) the next recorded clip of the record (+0x800 count, +0x804 index, 8-byte entries: frame, clip,
 * data) plays on the active side once the XA clock reaches its frame; otherwise the side gets clip request
 * mode 0. */
void PracticeResult_Update(void)
{
    s32 clip = -1, data;
    u32 *p, *t, *ot;
    u8 fade;
    switch (g_FlowStep) {
    case 0:
        PracticeResult_StartReplayMusic();
        break;
    case 1:
        PracticeResult_WaitReplayEnd();
        break;
    }
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    PracticeResult_DrawAndInput();
    g_PracticeResultFade += g_FrameStep * 4;
    if (g_PracticeResultFade > 0x40)
        g_PracticeResultFade = 0x40;
    p = (u32 *)g_PrimNext;
    t = p + 2;
    g_PrimNext = (u8 *)(t + 4);
    SetDrawTPage(p, 1, 1, 0x40);
    SetTile(t);
    SetSemiTrans(t, 1);
    fade = (u8)g_PracticeResultFade;
    *(s16 *)((u8 *)t + 0xE) = 0xF0;
    *(s16 *)((u8 *)t + 0xC) = 0x200;
    ((u8 *)t)[6] = fade;
    ((u8 *)t)[5] = fade;
    ((u8 *)t)[4] = fade;
    *(s16 *)((u8 *)t + 8) = 0;
    *(s16 *)((u8 *)t + 0xA) = 0;
    ot = g_OrderingTableTop;
    t[0] = (t[0] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u32)t & 0xFFFFFF);
    p[0] = (p[0] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    if (g_FlowStep == 1) {
        u8 *rec = g_PracticeRecord;
        s32 i = *(s32 *)(rec + 0x804);
        if (i < *(s32 *)(rec + 0x800)) {
            u8 *e = rec + i * 8;
            if (!(g_XaClock < *(u16 *)e)) {
                clip = *(s16 *)(e + 2);
                data = *(s32 *)(e + 4);
                *(s32 *)(rec + 0x804) = i + 1;
            }
        }
    }
    if (clip >= 0)
        Actor_RequestClip(g_SideAnimCtrl + (s8)g_ActiveSide * 0x98, 1, clip, 0x1000, data);
    else
        Actor_RequestClip(g_SideAnimCtrl + (s8)g_ActiveSide * 0x98, 0, 0, 0x1000, 0);
}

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

void Practice_LoadScene(void) __attribute__((noinline));
void Practice_DrawHud(void) __attribute__((noinline));
void PracticeResult_ResetChoice(void) __attribute__((noinline));
void PracticeResult_Update(void) __attribute__((noinline));
void Practice_ExitToMenu(void) __attribute__((noinline));
/* one shared epilogue instead of tail calls: the routine is pinned and must fit its retail size */
void Practice_Update(void) __attribute__((optimize("no-optimize-sibling-calls")));

/* 8009E5D0 (732 B) Retail: state 23, Practice every frame. Phase 0 loads the scene; phase 1 runs the match:
 * the side column (unpaused), the pause check; while the XA stream runs, each new clip of the active side
 * (+0x1A >= 0 of its 0x24-byte animation record) is recorded (XA clock, clip, +0x1C) into the practice
 * record. From step 4 the comment plays once (slot 14: 0x4C01 below 15000/256 x scoring beats, 0x4C00 below
 * 21000/256 x, else 0x4C02; signed). Unpaused at the match end -> phase 2 (replay index 0, fade 0). Phase 2
 * is the result, phase 3 leaves for the menu. */
void Practice_Update(void)
{
    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 0:
        Practice_LoadScene();
        break;
    case 1:
        Match_UpdateFrame();
        if (g_MatchMusicStarted == 0)
            break;
        if (g_PauseActive == 0)
            Practice_DrawHud();
        Pause_CheckOpen();
        if (g_XaWaitStart == 0 && *(s16 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1A) >= 0) {
            u8 *rec = g_PracticeRecord;
            u8 *e = rec + *(s32 *)(rec + 0x800) * 8;
            *(s16 *)e = g_XaClock;
            *(u16 *)(e + 2) = *(u16 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1A);
            *(s32 *)(e + 4) = *(s32 *)(g_SideAnim + (s8)g_ActiveSide * 0x24 + 0x1C);
            *(s32 *)(rec + 0x800) += 1;
        }
        if (g_PracticeCommentPlayed == 0 && g_FlowStep >= 4) {
            s32 beats = g_ChartScoringBeats;
            s32 score = (s32)g_Score[(s8)g_ActiveSide];
            s32 id;
            if (score < (beats * 15000) / 256)
                id = 0x4C01;
            else if (score < (beats * 21000) / 256)
                id = 0x4C00;
            else
                id = 0x4C02;
            Sfx_PlayInSlot(0xE, id, -1, -1, -1);
            g_PracticeCommentPlayed = 1;
        }
        if (g_PauseActive == 0 && g_MatchFinished != 0) {
            *(s32 *)(g_PracticeRecord + 0x804) = 0;
            PracticeResult_ResetChoice();
            g_FlowPhase = 2;
            g_FlowStep = 0;
            g_PracticeResultFade = 0;
        }
        break;
    case 2:
        PracticeResult_Update();
        break;
    case 3:
        Practice_ExitToMenu();
        break;
    }
}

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
