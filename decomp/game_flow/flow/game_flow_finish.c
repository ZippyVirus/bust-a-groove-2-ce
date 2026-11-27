/* game_flow_finish.c -- Game Flow GameFlow_FinishMatch (80096A94, 880 B) and GameFlow_Init (800972BC, 200 B), USA BAG2,
 * with the CE changes marked (NEW CE 2026-11-27, decompilation proof batch "game_flow_flow").
 *
 * Retail: the C of the retail Game Flow decomp (claude/gameflow-decomp-20261125 src/game_flow_retail/game_flow.c,
 * verified there by the retail harness against DuckStation captures), with the load widths of the USA bytes.
 *
 * CE (prelink, Studio layout; `#if BAG2CE`):
 *   GameFlow_FinishMatch is the enabled C of decomp/game_flow/c_build/debug_match.c (docs/C_SOURCE_WORKFLOW.md "Single
 *     debug stage and VS presentation", 2026-10-22; compiled and imported by the Studio C workflow, so every word of
 *     the routine differs from retail). The retail route logic is kept (the autosave exit triple 33 / 3 / 26 on route
 *     nodes 7, 12, 16; Route_BranchTable; the node-9 secret encounter; continue / retry; the VS challenger). New:
 *       - the Debug Stage Select match: CE_DebugMode (8002ED48) == 3 marks the one running debug match (set by the
 *         select exit, decomp/character_select/readable/character_select/select_flow.c; CE_DebugScene_LoadStep uses
 *         it for VS presentation). Its end clears the marker and its stage byte (g_CE_DebugRoute[1]), the retry and challenger flags, and
 *         leaves through state 33 to overlay mode 4, state 20, without advancing the route or recording a clear;
 *       - Song_StageClear (8004BF60; decomp/main_executable/readable/libapi_pad_patch.c, installed there at the final
 *         link by tools/soundtrack_pick.py, SONG_STAGE_CLEAR) after Match_StopAudio on a one-player win: the arcade
 *         songs of the stage just cleared become eligible in SOUNDTRACK (2026-11-19). In the prelink image the jalr
 *         already targets that address; the callee is a stub here in every mode;
 *       - compiled differences that are behaviour: g_RouteIndex is read unsigned (lbu; retail lb), the branch flags
 *         are re-read from memory and written back (as 0) only when a branch row matched, the autosave path does not
 *         store g_FlowPhase = 0 a second time, the retry path tail-calls Match_ReplayReset.
 *   GameFlow_Init: 13 words in place at 8009732C..8009735F (tools/options_menus/debug_page.py SKIP_LOOP_ASM,
 *     notes/debug_menu_unlock_skip_20261118/HANDOFF.md, 2026-11-18): Options > DEBUG > STAGE SKIP ON (RAM byte
 *     800527FE, addressed as 0x80052840 - 0x42 so the relink leaves the address alone) keeps g_StageSkipEnabled = 1;
 *     otherwise the clear-flag loop stores each flag byte into g_StageSkipEnabled and stops at the first zero (the
 *     same truth value as retail, but the stored value is the last flag byte, not 1).
 *
 * Final link: both routines are relocation only (notes/ce_census_20261126/final_link.json: 21 + 3 and 10 + 2 words,
 * no rewrite); the moved BSS and the relinked save block (route cleared +0x31 -> +0x41, score threshold +0x7C -> +0x8C)
 * come from prove_exe's relink map, so no BAG2CE_LINKED code. The STAGE SKIP byte is a constant address on purpose
 * (no extern): the relink map would move a declared 800527FE.
 *
 * Proven by tools/prove_exe.py, units in tools/proof_units/game_flow_flow.py (USA / prelink / disc).
 */
#include "../match_judge/bag2ce.h"
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;

typedef struct RouteBranch {
    u8 node;                 /* +0 route node that branches (2, 4, 9) */
    u8 next_a;               /* +1 next node when branch flag A == 0 and flag B != 0 */
    u8 next_b;               /* +2 next node otherwise */
    u8 record_index;         /* +3 index into g_RouteBranchTaken */
    u8 record_a;             /* +4 value recorded with next_a */
    u8 record_b;             /* +5 value recorded with next_b */
    u8 pad_6[2];
} RouteBranch;

extern s32 g_GlobalState;              /* 8005E7B4 */
extern s32 g_FlowPhase;                /* 8005E7B8 0 prepare, 1 play, 2 finish */
extern s32 g_FlowStep;                 /* 8005E7BC */
extern s32 g_FlowSubStep;              /* 8005E7C0 */
extern s16 g_GameType;                 /* 8005E6A4 1 = 1P, 2 = VS */
extern s32 g_UnknownE6CC;              /* 8005E6CC */
extern s32 g_XaWaitStart;              /* 8005F7C4 */
extern u8 g_MatchMusicStarted;         /* 8005F7C8 */
extern s8 g_ChallengerFlag;            /* 8005FB71 */
extern u8 g_MatchWinner;               /* 8005FB89 side + 1 */
extern s32 g_TotalScore;               /* 8005FBA4 */
extern s32 g_Score[2];                 /* 8005FBE8 */
extern s8 g_ActiveSide;                /* 8005FBB8 */
extern s8 g_LampMatchPlayers;          /* 8005FBC5 */
extern s8 g_FeverMode;                 /* 8005FBB0 */
extern s8 g_PlayerCommandMode[3];      /* 8005FBBC byte +2: the stage ended without Fever (branch flag B) */
extern s8 g_RouteBranchFlagA;          /* 8005FBD8 */
extern u8 g_RouteNode;                 /* 8005FC7C */
extern u8 g_CpuLevel;                  /* 8005FB51 */
extern u8 g_StagesCleared;             /* 8005FB61 */
extern u8 g_RouteBranchTaken[];        /* 8005FB4E */
extern u8 g_RouteNodeState[];          /* 8005FB78 */
extern u8 g_RouteIndex;                /* 8005FB50 (retail reads it signed) */
extern RouteBranch Route_BranchTable[3];   /* 8009EC80 */
extern u8 Route_SecretCharacterByRoute[];  /* 8009EC70 */
extern u8 g_SaveRouteCleared[];        /* 8004F681 g_Save +0x31 [route] */
extern u8 g_SaveUnlockById[];          /* 8004F65D g_Save +0x0D + id = unlock[id - 10] (+0x17..) */
extern u8 g_SaveCleared[18];           /* 8004F66F g_Save +0x1F [character] */
extern u32 g_SaveScoreThreshold;       /* 8004F6CC */
extern s8 g_RetryRequested;            /* 8005FC92 */
/* where state 32 (the autosave memory-card screen) goes when it finishes (exe exit step) */
extern s32 g_AutosaveExitState;        /* 80060A40 */
extern s32 g_AutosaveExitNextState;    /* 80060A44 */
extern u8 g_AutosaveExitOverlayMode;   /* 80060A48 */
extern s32 g_NextState;                /* 80060CC0 */
extern u8 g_NextOverlayMode;           /* 80060CC4 */
extern u8 g_StageSkipEnabled;          /* 801CC4D4 */

void Frame_EndCleanup(void);           /* 8002C9CC */
void Match_StopAudio(void);            /* 80096A58 */
s32 Campaign_RecordClearUnlocks(void); /* 800968CC */
void Sfx_StopAll(void);                /* 8002CF88 */
void Match_ReplayReset(void);          /* 80031E70 */
void Sound_SetReverb(s32 mode, s32 depth_l, s32 depth_r);   /* 8002D494 */

#if BAG2CE
extern u8 CE_DebugMode[2];             /* 8002ED48 [0] marker (3 = the Debug Stage Select match), [1] its stage byte */
void Song_StageClear(void);            /* 8004BF60 NEW CE: resident, installed by the final link */
#define CE_STAGE_SKIP (*(volatile u8 *)(0x80052840 - 0x42))   /* NEW CE: DEBUG > STAGE SKIP, raw (not relinked) */
#endif

/* 80096A94 GameFlow_FinishMatch (Likely): end of a 1P match. A challenger match goes back to the VS select (state 33 ->
 * mode 2, state 16, game type VS). A win adds the score, notes a negative lamp-match count (branch flag A) and a stage
 * without Fever (flag B); route nodes 7, 12 and 16 are the final stage: record the clear and go to state 32, the
 * autosave (its exit: state 33 -> mode 3, state 26, the ending). Otherwise the CPU level rises by 10, one more stage
 * is cleared and the route advances: a branch row for the node picks next_b when flag A is set or flag B is clear,
 * else next_a (both flags then clear); without a row the node increments. Node 9 with the route cleared but its secret
 * character still locked gets state 2 (the secret encounter), else the new node's state is 1. A loss with the retry
 * flag replays; otherwise the score is added and the game ends (state 33 -> mode 4, then state 30 when the total
 * passes the save's score threshold, unsigned, else state 6). */
void GameFlow_FinishMatch(void)
{
    s32 side;
    Frame_EndCleanup();
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_FlowPhase = 0;
#if BAG2CE
    if (CE_DebugMode[0] == 3) {        /* NEW CE: end of the Debug Stage Select match */
        Match_StopAudio();
        CE_DebugMode[0] = 0;
        CE_DebugMode[1] = 0;
        g_GlobalState = 0x21;
        g_NextOverlayMode = 4;
        g_RetryRequested = 0;
        g_ChallengerFlag = 0;
        g_NextState = 0x14;            /* no route advance, no clear recorded */
        return;
    }
#endif
    if (g_ChallengerFlag != 0) {
        Match_StopAudio();
        g_GlobalState = 0x21;
        g_NextOverlayMode = 2;
        g_NextState = 0x10;
        g_GameType = 2;
        return;
    }
    side = g_ActiveSide;
    if (g_MatchWinner == side + 1) {
        s32 i;
        u32 node;
        RouteBranch *row;
        g_TotalScore += g_Score[side];
        if (g_LampMatchPlayers < 0)
            g_RouteBranchFlagA = 1;
        if (g_FeverMode == 0)
            g_PlayerCommandMode[2] = 1;
        Match_StopAudio();
#if BAG2CE
        Song_StageClear();             /* NEW CE: this stage's arcade songs from now on */
#endif
        if (g_RouteNode == 7 || g_RouteNode == 12 || g_RouteNode == 16) {
            Campaign_RecordClearUnlocks();
            g_GlobalState = 0x20;
            g_AutosaveExitState = 0x21;
            g_AutosaveExitOverlayMode = 3;
#if !BAG2CE
            g_FlowPhase = 0;           /* retail: again (CE drops the repeat) */
#endif
            g_AutosaveExitNextState = 0x1A;
            return;
        }
#if BAG2CE
        /* CE (debug_match.c): the flags are read from memory at the match and cleared only then */
        g_CpuLevel += 10;
        g_StagesCleared += 1;
        for (i = 0, row = Route_BranchTable; i < 3; i++, row++) {
            if (g_RouteNode == row->node) {
                if (g_RouteBranchFlagA == 0 && g_PlayerCommandMode[2] != 0) {
                    g_RouteNode = row->next_a;
                    g_RouteBranchTaken[row->record_index] = row->record_a;
                } else {
                    g_RouteNode = row->next_b;
                    g_RouteBranchTaken[row->record_index] = row->record_b;
                }
                g_RouteBranchFlagA = 0;
                g_PlayerCommandMode[2] = 0;
                break;
            }
        }
        if (i == 3)
            g_RouteNode += 1;
        node = g_RouteNode;
        if (node == 9) {
            u32 route = g_RouteIndex;  /* lbu */
            if (g_SaveRouteCleared[route] != 0 &&
                g_SaveUnlockById[Route_SecretCharacterByRoute[route]] == 0) {
                g_RouteNodeState[9] = 2;
                return;
            }
        }
        g_RouteNodeState[node] = 1;
        return;
#else
        {
            s32 advanced = 0;
            u8 flagA = g_RouteBranchFlagA;
            u8 flagB = g_PlayerCommandMode[2];
            g_CpuLevel += 10;
            g_StagesCleared += 1;
            for (i = 0, row = Route_BranchTable; i < 3; i++, row++) {
                if (g_RouteNode == row->node) {
                    if (flagA != 0 || flagB == 0) {
                        g_RouteNode = row->next_b;
                        g_RouteBranchTaken[row->record_index] = row->record_b;
                    } else {
                        g_RouteNode = row->next_a;
                        g_RouteBranchTaken[row->record_index] = row->record_a;
                    }
                    flagA = 0;
                    flagB = 0;
                    advanced = 1;
                    break;
                }
            }
            g_PlayerCommandMode[2] = flagB;
            g_RouteBranchFlagA = flagA;
            if (!advanced)
                g_RouteNode++;
            if (g_RouteNode == 9) {
                s32 route = (s8)g_RouteIndex;   /* lb */
                if (g_SaveRouteCleared[route] != 0 &&
                    g_SaveUnlockById[Route_SecretCharacterByRoute[route]] == 0) {
                    g_RouteNodeState[9] = 2;
                    return;
                }
            }
            node = g_RouteNode;
            g_RouteNodeState[node] = 1;
            return;
        }
#endif
    }
    if (g_RetryRequested != 0) {
        Sfx_StopAll();
        Match_ReplayReset();
        return;
    }
    Match_StopAudio();
    g_GlobalState = 0x21;
    g_NextOverlayMode = 4;
    g_TotalScore += g_Score[g_ActiveSide];
    g_NextState = (g_SaveScoreThreshold < (u32)g_TotalScore) ? 0x1E : 6;
}

/* 800972BC GameFlow_Init (Confirmed): state 14, 1P story init. Stage skip (Select + Start in a 1P match,
 * GameFlow_Update) stays enabled only when all eighteen per-character clear flags of the save block are set. */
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
#if BAG2CE
    /* NEW CE (2026-11-18, debug_page.py): STAGE SKIP ON keeps it; else the last flag byte read (0 ends the scan) */
    if (CE_STAGE_SKIP == 0) {
        const u8 *flag = g_SaveCleared;
        i = 18;
        do {
            u8 v = *flag;
            i--;
            g_StageSkipEnabled = v;
            if (v == 0)
                break;
            flag++;
        } while (i != 0);
    }
#else
    do {
        if (g_SaveCleared[i] == 0) {
            g_StageSkipEnabled = 0;
            break;
        }
        i++;
    } while (i < 0x12);
#endif
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_FlowSubStep = 0;
    g_GlobalState = 0xF;
}
