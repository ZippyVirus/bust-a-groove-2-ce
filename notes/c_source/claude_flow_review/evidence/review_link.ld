OUTPUT_ARCH(mips)
PROVIDE(CE_IconGrid_InitWrapper = 0x800A20A4);
PROVIDE(CE_Select_LoadRow40 = 0x80096E3C);
PROVIDE(CenterEmblem_Draw = 0x80093D04);
PROVIDE(CharacterCursor_Init = 0x80092228);
PROVIDE(CharacterCursor_Input = 0x80091C4C);
PROVIDE(CharacterSelect_InitArgs = 0x8008F6CC);
PROVIDE(CharacterSelect_LoadUnlocks = 0x800926B4);
PROVIDE(CharacterSelect_TryCommit = 0x800917EC);
PROVIDE(CommandMode_Input = 0x80091A2C);
PROVIDE(Cursor_MarkIcon = 0x80092084);
PROVIDE(Frame_Begin = 0x8002C7F0);
PROVIDE(Frame_ResetGraphics = 0x8002CA20);
PROVIDE(Heading_Draw = 0x800948B8);
PROVIDE(IconGrid_ClearCursorBits = 0x800920E0);
PROVIDE(IconGrid_Draw = 0x80092988);
PROVIDE(IconGroup_OriginX_1P = 0x800960BC);
PROVIDE(IconGroup_OriginX_VS = 0x800960C4);
PROVIDE(IconGroup_SetPosition = 0x80092218);
PROVIDE(Motion_AccelToward = 0x80095FC0);
PROVIDE(Motion_DecayVelocity = 0x8009606C);
PROVIDE(Motion_EaseToward = 0x8009602C);
PROVIDE(PanelBackground_Draw = 0x80094B20);
PROVIDE(PanelSlot_X_BySide = 0x800960C8);
PROVIDE(PlayerPanel_Draw = 0x80092EB0);
PROVIDE(Portrait_Upload = 0x80092100);
PROVIDE(Profile_Draw = 0x80093FB0);
PROVIDE(Profile_FormatText = 0x80093D90);
PROVIDE(SelectAssets_Load = 0x8009281C);
PROVIDE(SelectStateHandlers = 0x80096A78);
PROVIDE(SelectUiSprites = 0x80096820);
PROVIDE(Select_Icon_UV = 0x800A2840);
PROVIDE(Sfx_Play = 0x8002D230);
PROVIDE(Sound_CloseBanksFrom = 0x8002CE88);
PROVIDE(Sound_SetMixLevel = 0x8002D574);
PROVIDE(Sound_UpdateVoiceSlots = 0x8002CFCC);
PROVIDE(StageCursor_Input = 0x8009105C);
PROVIDE(StagePanel_DrawName = 0x80093AD0);
PROVIDE(StagePanel_DrawPreview = 0x80093610);
PROVIDE(StagePreview_Upload = 0x800921B8);
PROVIDE(StageSelect_Cancel = 0x80090874);
PROVIDE(StageSelect_TryCommit = 0x80091700);
PROVIDE(Stage_RingSlotById = 0x80096108);
PROVIDE(Tile_Draw = 0x800959B8);
PROVIDE(Xa_RequestFade = 0x80035A80);
PROVIDE(Xa_Update = 0x80035AA8);
PROVIDE(memset = 0x8004B5CC);
PROVIDE(rand = 0x8004B5DC);
SECTIONS {
 .fn.CharacterSelect_Init 0x8008F76C : { KEEP(*(.text.CharacterSelect_Init)) }
 ASSERT(SIZEOF(.fn.CharacterSelect_Init) <= 0x244, "CharacterSelect_Init over")
 .fn.CharacterSelect_Update 0x8008F9B0 : { KEEP(*(.text.CharacterSelect_Update)) }
 ASSERT(SIZEOF(.fn.CharacterSelect_Update) <= 0x1F8, "CharacterSelect_Update over")
 .fn.ScreenFade_UpdateExit 0x8008FBA8 : { KEEP(*(.text.ScreenFade_UpdateExit)) }
 ASSERT(SIZEOF(.fn.ScreenFade_UpdateExit) <= 0x13C, "ScreenFade_UpdateExit over")
 .fn.SelectState_Setup 0x8008FCE4 : { KEEP(*(.text.SelectState_Setup)) }
 ASSERT(SIZEOF(.fn.SelectState_Setup) <= 0x20, "SelectState_Setup over")
 .fn.SelectCursors_Setup 0x8008FD04 : { KEEP(*(.text.SelectCursors_Setup)) }
 ASSERT(SIZEOF(.fn.SelectCursors_Setup) <= 0x3D0, "SelectCursors_Setup over")
 .fn.SelectState_Choosing 0x800900D4 : { KEEP(*(.text.SelectState_Choosing)) }
 ASSERT(SIZEOF(.fn.SelectState_Choosing) <= 0x284, "SelectState_Choosing over")
 .fn.SelectState_IconsFlyOut 0x80090500 : { KEEP(*(.text.SelectState_IconsFlyOut)) }
 ASSERT(SIZEOF(.fn.SelectState_IconsFlyOut) <= 0x170, "SelectState_IconsFlyOut over")
 .fn.SelectState_EnterStageSelect 0x80090670 : { KEEP(*(.text.SelectState_EnterStageSelect)) }
 ASSERT(SIZEOF(.fn.SelectState_EnterStageSelect) <= 0x30, "SelectState_EnterStageSelect over")
 .fn.SelectState_StageSelect 0x800906A0 : { KEEP(*(.text.SelectState_StageSelect)) }
 ASSERT(SIZEOF(.fn.SelectState_StageSelect) <= 0x1D4, "SelectState_StageSelect over")
 .fn.SelectState_IconsReturn 0x800908D0 : { KEEP(*(.text.SelectState_IconsReturn)) }
 ASSERT(SIZEOF(.fn.SelectState_IconsReturn) <= 0x264, "SelectState_IconsReturn over")
 .fn.SelectState_BeginExit 0x80090B34 : { KEEP(*(.text.SelectState_BeginExit)) }
 ASSERT(SIZEOF(.fn.SelectState_BeginExit) <= 0x1C, "SelectState_BeginExit over")
 .fn.SelectState_ExitFade 0x80090B50 : { KEEP(*(.text.SelectState_ExitFade)) }
 ASSERT(SIZEOF(.fn.SelectState_ExitFade) <= 0x1CC, "SelectState_ExitFade over")
 .fn.Challenger_Begin 0x80090D1C : { KEEP(*(.text.Challenger_Begin)) }
 ASSERT(SIZEOF(.fn.Challenger_Begin) <= 0x150, "Challenger_Begin over")
 .fn.SelectState_Challenger 0x80090E6C : { KEEP(*(.text.SelectState_Challenger)) }
 ASSERT(SIZEOF(.fn.SelectState_Challenger) <= 0x1F0, "SelectState_Challenger over")
 .fn.helper 0x800A22AC : { KEEP(*(.text.CE_DebugPractice_ExitState)) }
 .unexpected : { *(.text .text.*) }
 /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .data .bss) }
 ASSERT(SIZEOF(.unexpected) == 0, "unexpected code pulled in")
}
