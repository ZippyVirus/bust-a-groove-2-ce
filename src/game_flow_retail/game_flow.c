#include "common.h"

INCLUDE_ASM(const s32, "game_flow", LampMeter_Init);

INCLUDE_RODATA(const s32, "game_flow", D_8008F6C0);

INCLUDE_ASM(const s32, "game_flow", LampMeter_Update);

INCLUDE_ASM(const s32, "game_flow", LampMeter_UpdateMatchFinale);

INCLUDE_ASM(const s32, "game_flow", PolyFT4_DrawRotScaledCentered);

INCLUDE_ASM(const s32, "game_flow", HudPopup_ResetSide);

INCLUDE_ASM(const s32, "game_flow", HudPopup_UpdateSide);

INCLUDE_ASM(const s32, "game_flow", HudPopup_Spawn);

INCLUDE_ASM(const s32, "game_flow", HudPopup_StartMissText);

INCLUDE_ASM(const s32, "game_flow", HudPopup_LayoutGlyphs);

INCLUDE_ASM(const s32, "game_flow", HudPopup_DrawMissText);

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

INCLUDE_ASM(const s32, "game_flow", Hud_DrawBothSides);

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

INCLUDE_ASM(const s32, "game_flow", Match_StopAudio);

INCLUDE_ASM(const s32, "game_flow", GameFlow_FinishMatch);

INCLUDE_ASM(const s32, "game_flow", GameFlow_Update);

INCLUDE_ASM(const s32, "game_flow", GameFlow_Init);

INCLUDE_ASM(const s32, "game_flow", Pad_ReadPressedCheckConnected);

INCLUDE_ASM(const s32, "game_flow", Pause_CheckOpen);

INCLUDE_ASM(const s32, "game_flow", Pause_UpdateMenu);

INCLUDE_ASM(const s32, "game_flow", Dancer_StartVibration);

void func_800976D4(void) {
}

void func_800976DC(void) {
}

INCLUDE_ASM(const s32, "game_flow", LoopSfx_StartPair);

INCLUDE_ASM(const s32, "game_flow", LoopSfx_FadeSwell);

INCLUDE_ASM(const s32, "game_flow", LoopSfx_FadeUp);

INCLUDE_ASM(const s32, "game_flow", LoopSfx_FadeDown);

INCLUDE_ASM(const s32, "game_flow", LoopSfx_UpdateFade);

INCLUDE_ASM(const s32, "game_flow", Sfx_PlayQueuedOnBeat);

INCLUDE_ASM(const s32, "game_flow", Hiro_PlayVoice);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_BuildTimes);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_ScaleToPixels);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_TimeToX);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandFrame);

INCLUDE_ASM(const s32, "game_flow", TimingGauge_Draw);

INCLUDE_ASM(const s32, "game_flow", Hud_DrawCommandRow);

INCLUDE_ASM(const s32, "game_flow", Hud_AddResetDrawMode);

INCLUDE_ASM(const s32, "game_flow", Score_UpdateTier);

INCLUDE_ASM(const s32, "game_flow", Match_StartMusic);

INCLUDE_ASM(const s32, "game_flow", Match_WaitIntroTime);

INCLUDE_ASM(const s32, "game_flow", Match_WaitBeatIndex);

INCLUDE_ASM(const s32, "game_flow", Match_WaitBeatPassed);

INCLUDE_ASM(const s32, "game_flow", MatchEnd_DecideWinner);

INCLUDE_ASM(const s32, "game_flow", MatchEnd_WaitIdleAndBranch);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Begin);

INCLUDE_ASM(const s32, "game_flow", FeverTime_Update);

INCLUDE_ASM(const s32, "game_flow", Match_SetExitPhase);

INCLUDE_ASM(const s32, "game_flow", Command_SelectNext);

INCLUDE_ASM(const s32, "game_flow", Match_ResetState);

INCLUDE_ASM(const s32, "game_flow", Chart_Load);

INCLUDE_ASM(const s32, "game_flow", VsMatch_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Cpu_AdvanceCommandInput);

INCLUDE_ASM(const s32, "game_flow", Match_UpdateFrame);

INCLUDE_ASM(const s32, "game_flow", VsMatch_Exit);

INCLUDE_ASM(const s32, "game_flow", VsMatch_Update);

INCLUDE_ASM(const s32, "game_flow", VsMatch_Init);

INCLUDE_ASM(const s32, "game_flow", Practice_LoadScene);

INCLUDE_ASM(const s32, "game_flow", Practice_DrawHud);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_StartReplayMusic);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_WaitReplayEnd);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_ResetChoice);

INCLUDE_RODATA(const s32, "game_flow", Str_POINTS);

INCLUDE_RODATA(const s32, "game_flow", Str_REST_TIMES);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_DrawAndInput);

INCLUDE_ASM(const s32, "game_flow", PracticeResult_Update);

INCLUDE_ASM(const s32, "game_flow", Practice_ExitToMenu);

INCLUDE_ASM(const s32, "game_flow", Practice_Update);

INCLUDE_ASM(const s32, "game_flow", Practice_Init);
