/*
 * PROPOSAL (not a build input). Complete, ordinary-o32 replacement for the
 * CE_DebugPractice_Finish detour at 8002D8D8 (ghidra/assembly/frida_runtime.s
 * label debug_finish; Main Executable Ghidra edit), for use by a C
 * SelectState_ExitFade. See ../HOOK_ABIS.md section 3.
 *
 * The detour is entered by `j` from 80090BC8 with v0 = 0x16 and
 * v1 = &g_SelectScreen, and always leaves by `j 80090BFC` with v0 = the exit
 * state. It is not callable. This function performs the same stores in the
 * same order and returns the exit state instead.
 *
 * Placement: it must not live in the ExitFade slot (inlined, ExitFade is 524
 * bytes against a 460-byte slot). Measured size: 104 bytes (26 instructions, GCC 12.3 -Os),
 * leaf, no stack frame. Candidate homes: the tail of the C_StagePreviewCode
 * reservation 800A2200..800A23FF (172 bytes used) or the C_FunctionCode cave
 * 800A2600..800A27FF (388 used, 124 free). Both are Select Extension (entry
 * 40) memory, resident after CharacterSelect_Init's CE_Select_LoadRow40;
 * ExitFade only runs later, so either is safe.
 *
 * Bytes it reads/writes (absolute, via bag2_select_externals.h macros; no
 * linker bindings needed):
 *   8002ED48 g_CE_DebugRoute[0]  (flag, 2 = Debug Practice route pending)
 *   8002ED49 g_CE_DebugRoute[1]  (stage | 0x80, written by CE_Picker_Finalize)
 *   800526AC/BD/CE/DF  node 0 of the four 17-byte route rows
 *   8005FC7C g_RouteNode, 8005FB71 g_ChallengerFlag, 8005E6A4 g_GameType
 */
#include "../../../../decomp/character_select/readable/bag2_select_externals.h"

s16 CE_DebugPractice_ExitState(void)
{
    u8 marker;

    if (g_CE_DebugRoute[0] != 2)              /* 8002D8E4 bne t1,t2 -> j 80090BFC, v0 = 0x16 */
        return 0x16;
    g_CE_DebugRoute[0] = 0;                   /* 8002D8EC */
    marker = g_CE_DebugRoute[1] & 0x7F;       /* 8002D8F4/8002D8FC */
    if (marker == 13)
        marker = 19;                          /* Frida stage -> CPU route marker 19 */
    g_RouteTable[0 * 17] = marker;            /* 8002D918..8002D924 */
    g_RouteTable[1 * 17] = marker;
    g_RouteTable[2 * 17] = marker;
    g_RouteTable[3 * 17] = marker;
    g_RouteNode = 0;                          /* 8002D928 */
    g_ChallengerFlag = 0;                     /* 8002D92C */
    g_GameType = 1;                           /* 8002D934 */
    return 0x0E;                              /* 8002D938 li v0,14 */
}
