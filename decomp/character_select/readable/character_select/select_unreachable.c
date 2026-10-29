/*
 * select_unreachable.c -- code still present in Character Select that no
 * longer runs, kept readable so its bytes are not mistaken for live logic.
 *
 * MANUALLY MAINTAINED. Transcribed directly from the instructions (capstone,
 * current workspace bytes); none of these are functions in Studio because
 * nothing reaches them. Do not edit these bytes expecting a visible effect.
 */
#include "../bag2_select_externals.h"

extern s8 StageRing_StageIds[16];

/* ------------------------------------------------------------------------ */
/* 80091630..80091657  retail RANDOM stage pick (inside StageCursor_Input)   */
/* Bypassed by the Ghidra edit at 80091628 (j 0x800A8064, the picker's
 * version). Entered with v0 = rand(), s5 = &StageRing_StageIds, s1 = the
 * reciprocal 0x2AAAAAAB (divide by 12). Continues at 80091658.              */
static s8 Retail_RandomStageSlot(void)
{
    int r = rand();
    return StageRing_StageIds[r % 12];   /* mult/mfhi/sra 1 = /12; never slot 12 (RANDOM) or 13 */
}

/* ------------------------------------------------------------------------ */
/* 80096DD4..80096DFF  first CE init hook (tools/frida_select_plan.py)       */
/* Was called from 8008F834 with IconGrid_Initialize's arguments; 8008F834
 * now calls CE_IconGrid_InitWrapper (800A20A4) instead.                     */
static void Old_InitHook(SelectIcon *icons /* a0 */)
{
    u32 *w;
    /* clear the 22-icon group of that revision: header (0xC) + 22 * 0x1C */
    for (w = (u32 *)((u8 *)icons - 0xC); w != (u32 *)((u8 *)icons + 0x268); w++)
        *w = 0;
    /* point retail portrait record 18 (the table terminator) at Frida's art */
    RAM(u32, 0x800964D8) = 0x80098814;   /* clut_data  */
    RAM(u32, 0x800964DC) = 0x80098A20;   /* pixel_data */
    /* j IconGrid_Initialize (80092274) with the caller's arguments */
}

/* ------------------------------------------------------------------------ */
/* 80096E00..80096E3B  first CE store fix-up                                 */
/* 80096E00..80096E07 now hold 'j 0x8002DA6C; nop' (Ghidra edit) and are
 * LIVE. The remainder below lost its first two instructions
 * ('lui t0,0x8006; lw t1,-0x470(t0)') to that edit, so it could not run
 * correctly even if reached.                                                */
static void Old_StoreFixup_Remainder(void)
{
    /* t1 = g_PlayerCharacter[0] was loaded by the overwritten instructions */
    if (g_PlayerCharacter[0] == 18) { g_PlayerCharacter[0] = 0; g_PlayerCostume[0] = 2; }
    if (g_PlayerCharacter[1] == 18) { g_PlayerCharacter[1] = 0; g_PlayerCostume[1] = 2; }
    SelectState_BeginExit();             /* j 0x80090B34 */
    /* Unlike the live main-exe version (8002DA6C), this sets costume 2
     * outright instead of (costume & 1) | 2. */
}
