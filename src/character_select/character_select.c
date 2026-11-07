/* Character Select overlay (BUST2.BIN entry 5, 8008F6C0), whole-program source.
 * Every INCLUDE_ASM line is a retail function still in extracted assembly. To convert one, replace its line
 * with the C function and run: python tools/bag2_decomp.py build character_select
 * Generated once by splat (2026-11-07); from now on this file is edited by hand. Mark new CE code as CE. */
#include "common.h"

INCLUDE_ASM(const s32, "character_select", CharacterSelect_Init);

INCLUDE_ASM(const s32, "character_select", CharacterSelect_Update);

INCLUDE_ASM(const s32, "character_select", ScreenFade_UpdateExit);

INCLUDE_ASM(const s32, "character_select", SelectState_Setup);

INCLUDE_ASM(const s32, "character_select", SelectCursors_Setup);

INCLUDE_ASM(const s32, "character_select", SelectState_Choosing);

INCLUDE_ASM(const s32, "character_select", StageSelect_Open);

INCLUDE_ASM(const s32, "character_select", SelectState_IconsFlyOut);

INCLUDE_ASM(const s32, "character_select", SelectState_EnterStageSelect);

INCLUDE_ASM(const s32, "character_select", SelectState_StageSelect);

INCLUDE_ASM(const s32, "character_select", StageSelect_Cancel);

INCLUDE_ASM(const s32, "character_select", SelectState_IconsReturn);

INCLUDE_ASM(const s32, "character_select", SelectState_BeginExit);

INCLUDE_ASM(const s32, "character_select", SelectState_ExitFade);

INCLUDE_ASM(const s32, "character_select", Challenger_Begin);

INCLUDE_ASM(const s32, "character_select", SelectState_Challenger);

INCLUDE_ASM(const s32, "character_select", StageCursor_Input);

INCLUDE_ASM(const s32, "character_select", StageSelect_TryCommit);

INCLUDE_ASM(const s32, "character_select", CharacterSelect_TryCommit);

INCLUDE_ASM(const s32, "character_select", Selection_ApplyMirrorCostume);

INCLUDE_ASM(const s32, "character_select", CommandMode_Input);

INCLUDE_ASM(const s32, "character_select", CharacterCursor_Input);

INCLUDE_ASM(const s32, "character_select", Cursor_MarkIcon);

INCLUDE_ASM(const s32, "character_select", IconGrid_ClearCursorBits);

INCLUDE_ASM(const s32, "character_select", Portrait_Upload);

INCLUDE_ASM(const s32, "character_select", StagePreview_Upload);

INCLUDE_ASM(const s32, "character_select", IconGroup_SetPosition);

INCLUDE_ASM(const s32, "character_select", CharacterCursor_Init);

INCLUDE_ASM(const s32, "character_select", IconGrid_Initialize);

INCLUDE_ASM(const s32, "character_select", CharacterSelect_LoadUnlocks);

INCLUDE_ASM(const s32, "character_select", SelectAssets_Load);

INCLUDE_ASM(const s32, "character_select", SelectMusic_Start);

INCLUDE_ASM(const s32, "character_select", IconGrid_Draw);

INCLUDE_ASM(const s32, "character_select", IconGrid_DrawCursor);

INCLUDE_ASM(const s32, "character_select", PlayerPanel_Draw);

INCLUDE_ASM(const s32, "character_select", NameLabel_Draw);

INCLUDE_ASM(const s32, "character_select", StagePanel_DrawPreview);

INCLUDE_ASM(const s32, "character_select", StagePanel_DrawName);

INCLUDE_ASM(const s32, "character_select", CenterEmblem_Draw);

INCLUDE_RODATA(const s32, "character_select", D_8008F6C0);

INCLUDE_RODATA(const s32, "character_select", D_8008F6C4);

INCLUDE_RODATA(const s32, "character_select", D_8008F6C8);

INCLUDE_RODATA(const s32, "character_select", CharacterSelect_InitArgs);

INCLUDE_RODATA(const s32, "character_select", D_8008F6D4);

INCLUDE_RODATA(const s32, "character_select", D_8008F6DC);

INCLUDE_RODATA(const s32, "character_select", D_8008F6E8);

INCLUDE_RODATA(const s32, "character_select", D_8008F6F4);

INCLUDE_RODATA(const s32, "character_select", D_8008F6FC);

INCLUDE_RODATA(const s32, "character_select", D_8008F704);

INCLUDE_RODATA(const s32, "character_select", D_8008F70C);

INCLUDE_RODATA(const s32, "character_select", D_8008F714);

INCLUDE_RODATA(const s32, "character_select", D_8008F71C);

INCLUDE_RODATA(const s32, "character_select", D_8008F724);

INCLUDE_RODATA(const s32, "character_select", D_8008F72C);

INCLUDE_RODATA(const s32, "character_select", D_8008F734);

INCLUDE_RODATA(const s32, "character_select", D_8008F73C);

INCLUDE_ASM(const s32, "character_select", Profile_FormatText);

INCLUDE_ASM(const s32, "character_select", Profile_Draw);

INCLUDE_ASM(const s32, "character_select", FormatDecimal);

INCLUDE_ASM(const s32, "character_select", Heading_Draw);

INCLUDE_ASM(const s32, "character_select", PlayerTag_Draw);

INCLUDE_ASM(const s32, "character_select", PanelBackground_Draw);

INCLUDE_ASM(const s32, "character_select", CommandModeLabel_Draw);

INCLUDE_ASM(const s32, "character_select", PlayerPanel_DrawChoosing);

INCLUDE_ASM(const s32, "character_select", PlayerPanel_DrawCommandMode);

INCLUDE_ASM(const s32, "character_select", PlayerPanel_DrawDecided);

INCLUDE_ASM(const s32, "character_select", Sprite_DrawWaveStrips);

INCLUDE_ASM(const s32, "character_select", PolyFT4_DrawScaledCentered);

INCLUDE_ASM(const s32, "character_select", PolyFT4_DrawRect);

INCLUDE_ASM(const s32, "character_select", Tile_Draw);

INCLUDE_ASM(const s32, "character_select", PolyFT4_DrawRotScaled);

INCLUDE_ASM(const s32, "character_select", LineG2_Draw);

INCLUDE_ASM(const s32, "character_select", Motion_AccelToward);

INCLUDE_ASM(const s32, "character_select", Motion_EaseToward);

INCLUDE_ASM(const s32, "character_select", Motion_DecayVelocity);
