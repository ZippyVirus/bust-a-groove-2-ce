/*
 * ce_external_hooks.c -- CE code OUTSIDE both select programs that the
 * select flow passes through. Documented so the hook chains read end to end;
 * this is NOT a decompilation of the main executable or the stage picker.
 *
 * MANUALLY MAINTAINED. Sources of intent:
 *   main executable cave 8002D868..8002DB48: ghidra/assembly/frida_runtime.s,
 *     ghidra/assembly/frida_select_costumes.s (bytes are Ghidra edits of the
 *     Main Executable program, patches/ghidra/edits.json)
 *   stage picker, archive entry 43 at 0x800A8000: tools/build_stage_select.py
 *     (generated package; not imported as a Studio program)
 * Checked against the current bytes (capstone) for every routine below.
 * Most of these routines END WITH A JUMP back into Character Select rather
 * than a return; that target is noted as "continues at".
 */
#include "../bag2_select_externals.h"

extern TimSprite StagePreviewSprites[13];

/* 8002D9B4  CE_LoadStagePickerThenMusic (main exe, frida_runtime.s load_stage_ui)
 * NOT replaced: an external dependency of the compiled select loader, kept as
 * CE machine code (ten words, all Studio edits) because the final relink owns
 * its tail: tools/roster.py rewrites the j 800A8A00 at 8002D9D4 to enter
 * Roster_SelectOpen (decomp/main_executable/c_build/roster.c), which restores
 * roster characters' select cells and then continues at 800A8A00. Entered by a
 * tail call from CE_Select_LoadIconsAndDescriptors (enabled C), which binds
 * its entry (pinned in ce_c_functions.PINNED_BINDING_ENTRIES). The readable
 * body below is diagnostic. It loads the stage-picker package, then the PORT
 * ASSET CHAIN, owned by the port generators (CE Select Assets and Hooks,
 * re-read 2026-11-04):
 *   800A8A00 CE_BurgerDog_SetupNativeLabel: record 22's TIM pointers, its
 *            native name TIM upload -> 800A8260;
 *   800A8260 loads row 212 (Gas-O preview + the variant package, 800C7800),
 *            uploads, copies record 9 -> 21 -> 800A8A68;
 *   800A8A68 loads row 156 (800C4800), uploads -> 800A8100;
 *   800A8100 record 19's TIM pointers (Hamm), label sheet fields, uploads
 *            -> SelectMusic_Start (80092928, enabled C), whose jr ra returns
 *            to CharacterSelect_Init.
 * Every link keeps an o32 frame and tail-calls with ra restored, so the head
 * is an ordinary callable entry. New ports extend that chain, not this C.  */
int CE_BurgerDog_SetupNativeLabel(void);              /* 800A8A00, port-owned */
int CE_LoadStagePickerThenMusic(void)
{
    Archive_LoadEntry(43, (void *)0x800A8000);      /* stage picker package */
    return CE_BurgerDog_SetupNativeLabel();          /* j 0x800A8A00 */
}

/* ---- Select commit identity chain, re-decompiled from the current Studio bytes
 * 2026-11-01 (the 2026-10-21 text below described an older two-step chain).
 * Every step works on both sides with t0 = 0x80060000 (g_PlayerCharacter at
 * -0x470/-0x46C, g_PlayerCostume at -0x4A8/-0x4A7) and ends with a j:
 *
 *   CharacterSelect_TryCommit / CE_Picker_Finalize
 *    -> 800A211C (Select Extension)   j 800A8B00
 *    -> 800A8B00 (CE Select Assets)   object 22 -> 19 (Burger Dog is Hamm),
 *                                     then 21 -> 22 (Gas-O), then 20 -> 21 (Pinky)
 *    -> 8003FA1C (Main)               object 19 -> id 20 (Hamm);
 *                                     j 800A2124 with t1 = P1's id in the delay slot
 *    -> 800A2124 (Select Extension)   ids >= 23 -> 0 with costume 0 (reserved cell 23)
 *    -> 80096E00 (Character Select)   j 8002DA6C
 *    -> 8002DA6C (Main)               object 18 -> id 19 (Frida)
 *    -> 80090B34 SelectState_BeginExit, whose jr ra returns to the committer.
 * The order matters: Gas-O's 21 -> 22 runs before Pinky's 20 -> 21, and Frida's
 * 18 -> 19 runs last, after Hamm's 19 -> 20.
 * NEW CE 2026-11-18 (tools/frida_hamm_ids.py, applied at final link; Studio
 * keeps the old words): until then 8003FA1C made Hamm id 0 with costume
 * (c & 1) | 4 and 8002DA6C made Frida id 0 with costume (c & 1) | 2, i.e.
 * Heat's unused costumes. Now both keep the costume the select stored. */
void Frida_Select_PreserveCostume(void);
void CE_Select_CommitIdentity(void)
{
    int side;
    for (side = 0; side < 2; side++) {
        s32 *id = &g_PlayerCharacter[side];
        u8 *costume = &g_PlayerCostume[side];
        if (*id == 22) *id = 19;                          /* 800A8B00 */
        if (*id == 21) *id = 22;                          /* 800A8B30 */
        if (*id == 20) *id = 21;                          /* 800A8B60 */
    }
    for (side = 0; side < 2; side++)                      /* 8003FA1C */
        if (g_PlayerCharacter[side] == 19)
            g_PlayerCharacter[side] = 20;                 /* Hamm's id (2026-11-18) */
    for (side = 0; side < 2; side++)                      /* 800A2124 */
        if ((u32)g_PlayerCharacter[side] >= 23) {
            g_PlayerCharacter[side] = 0;
            g_PlayerCostume[side] = 0;
        }
    Frida_Select_PreserveCostume();                       /* via 80096E00 */
}

/* 8002DA6C  Frida_Select_PreserveCostume (main exe, frida_select_costumes.s)
 * Entered by j from 80096E00. Object 18 is Frida, id 19 since 2026-11-18
 * (tools/frida_hamm_ids.py); the costume the select stored (0/1) stays. Until
 * then she was Heat (id 0) with costume 2 or 3 (bit 0 kept the Cross/Circle
 * costume choice). Re-checked 2026-11-01; rewritten 2026-11-18. */
void Frida_Select_PreserveCostume(void)
{
    int side;
    for (side = 0; side < 2; side++)
        if (g_PlayerCharacter[side] == 18)
            g_PlayerCharacter[side] = 19;
    SelectState_BeginExit();                         /* continues at 80090B34 (j) */
}

/* 8002D8D8  CE_DebugPractice_Finish (main exe, frida_runtime.s debug_finish)
 * Entered by j from SelectState_ExitFade (80090BC8) with v0 = 0x16 and
 * v1 = &g_SelectScreen; continues at 80090BFC, which stores v0 as
 * exit_state and 0 as exit_mode.                                            */
void CE_DebugPractice_Finish(s16 *exit_state /* v0 */)
{
    u8 marker;
    if (g_CE_DebugRoute[0] == 2) {
        g_CE_DebugRoute[0] = 0;
        marker = g_CE_DebugRoute[1] & 0x7F;           /* chosen stage */
        if (marker == 13)
            marker = 19;                              /* Frida stage -> CPU marker 19 */
        g_RouteTable[0 * 17] = marker;                /* node 0 of all 4 routes */
        g_RouteTable[1 * 17] = marker;
        g_RouteTable[2 * 17] = marker;
        g_RouteTable[3 * 17] = marker;
        g_RouteNode = 0;
        g_ChallengerFlag = 0;
        g_GameType = 1;
        *exit_state = 0x0E;
    }
}

/* 800A8000  CE_Picker_StagePreview (entry 43, build_stage_select.py 'preview')
 * Entered by j from StagePreview_Upload (800921B8), a0 = stage cursor.      */
int CE_Picker_StagePreview(SelectCursor *st)
{
    if (st->stage_id == 13) {
        LoadImage((s16 *)0x80096518, (void *)0x800A9220);   /* picker TIM pixels */
        LoadImage2((s16 *)0x80096510, (void *)0x800A9014);  /* picker TIM CLUT   */
        return 1;
    }
    /* addiu sp,-32; sw s1,20(sp); j 0x800921C0: the retail body continues. */
    return StagePreview_UploadRetailPath(st);
}

/* 800A8064  CE_Picker_RandomStage ('random_stage'), entered by j from
 * StageCursor_Input (80091628); continues at 80091658 with v0 = slot + s5
 * (s5 = &StageRing_StageIds).                                               */
int CE_Picker_RandomStage(void)
{
    int r = rand() % 13;
    if (r == 12)
        r = 13;                                       /* never RANDOM itself; Frida possible */
    return r;
}

/* 800A8090  CE_Picker_Finalize ('finalize'), called (jal) from
 * StageSelect_TryCommit (800917D0). Never returns normally: it jumps into
 * the store fix-up chain that ends in SelectState_BeginExit, whose 'jr ra'
 * returns to StageSelect_TryCommit.                                         */
void CE_Picker_Finalize(void)
{
    g_CE_DebugRoute[1] = (u8)(g_SelectCursor[2].stage_id | 0x80);   /* stage owner byte */
    CE_Select_StoreFixup_Range();                                   /* j 800A211C */
}

/* Data in the picker package used by Character Select:
 *   800A8800  CE_Picker_StageNamePtrs: 13 pointers copied by the generator
 *             from the RETAIL bytes at 0x80096B90 (extracted BUST2.BIN; in the
 *             current workspace the first two were overwritten by the CE Frida
 *             name-label row) + pointer to "FRIDA" at 0x800A8850
 *   800A8840  CE_Picker_StageIdentity: bytes 0..12, 0
 *   800A9000  Frida stage preview TIM (8bpp 186x60; CLUT 0x800A9014, pixels 0x800A9220)
 */
