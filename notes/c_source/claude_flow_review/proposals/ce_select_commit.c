/*
 * PROPOSAL (not a build input). Ordinary-o32 C interfaces for the two CE
 * commit chains. See ../HOOK_ABIS.md sections 1 and 2.
 *
 * Retail StageSelect_TryCommit (800917D0) and CharacterSelect_TryCommit
 * (80091974) both did `jal 0x80090B34` (SelectState_BeginExit); the expected
 * retail word 0x0C0242CD is asserted in tools/frida_select_plan.py. CE
 * replaced those two calls with tail-jump chains that end in BeginExit's
 * `jr ra`, so each chain is, from its caller, one ordinary call that returns
 * v0 = 1 and clobbers only t0..t3, v0, v1:
 *
 *   800917D0 jal CE_Picker_Finalize (800A8090, entry 43)
 *     -> j CE_Select_StoreFixup_Range (800A211C, Select Extension)
 *     -> j 80096E00 (Character Select tail: one `j`)
 *     -> j Frida_Select_PreserveCostume (8002DA6C, Main Executable)
 *     -> j SelectState_BeginExit (80090B34) -> jr ra
 *   80091974 jal CE_Select_StoreFixup_Range -> (same tail)
 *
 * These are needed only when StageSelect_TryCommit / CharacterSelect_TryCommit
 * themselves are replaced (they are not in select_flow.c). Until then the
 * existing jal sites keep working and nothing here should be linked.
 */
#include "../../../../decomp/character_select/readable/bag2_select_externals.h"

int SelectState_BeginExit(void);

/* 800A211C + 80096E00 + 8002DA6C + 80090B34, in that order. */
int CE_Select_CommitAndExit(void)
{
    int side;

    for (side = 0; side < 2; side++)            /* 800A211C: sltiu t2,t1,19 (unsigned) */
        if ((u32)g_PlayerCharacter[side] >= 19) {
            g_PlayerCharacter[side] = 0;
            g_PlayerCostume[side] = 0;
        }
    for (side = 0; side < 2; side++)            /* 8002DA6C: Frida (18) -> Heat costume 2/3 */
        if (g_PlayerCharacter[side] == 18) {
            g_PlayerCharacter[side] = 0;
            g_PlayerCostume[side] = (g_PlayerCostume[side] & 1) | 2;
        }
    return SelectState_BeginExit();             /* state = 5, fade_timer = 0, returns 1 */
}

/* 800A8090: record the picked stage for Debug Practice, then the chain above.
 * lbu 0x6F59 = stage cursor (0x80096F3C) +0x1D stage_id; stored to 8002ED49. */
int CE_Picker_FinalizeAndExit(void)
{
    g_CE_DebugRoute[1] = (u8)g_SelectCursor[2].stage_id | 0x80;
    return CE_Select_CommitAndExit();
}
