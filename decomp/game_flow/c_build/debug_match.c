/* Enabled C: complete GameFlow_FinishMatch reconstructed in readable/
 * game_flow/flow_pause_sound_gauge.c and checked against its raw listing.
 * Only the debug-match early exit and the SOUNDTRACK stage-clear mark (2026-11-19) are new; retail route logic is
 * retained.
 * CE_DebugScene_LoadStep is an ordinary o32 wrapper around the complete native
 * scene loader. It selects VS presentation only during synchronous loader
 * calls, then restores the 1P mode used for CPU input and match judgement.
 */
#include "../readable/bag2_game_flow_types.h"
#include "../readable/game_flow_globals.h"
#include "../readable/bag2_game_flow_externals.h"
#define Route_BranchTable ((RouteBranch *)0x8009EC80)
#define Route_SecretCharacterByRoute ((s8 *)0x8009EC70)
extern u8 CE_DebugMode; /* resident request/active-match byte at 8002ED48 */
void Match_StopAudio(void);
void Campaign_RecordClearUnlocks(void);

/* NEW CE (2026-11-19, user): a SOUNDTRACK entry marked after_stage_clear (the arcade songs, tools/soundtrack_songs.json)
 * weighs 0 until its stage is completed in the one-player game; from then on its registry default (25) applies. On a
 * one-player win this calls the resident Song_StageClear (decomp/main_executable/c_build/soundtrack_pick.c, at the
 * fixed SONG_STAGE_CLEAR of tools/soundtrack_pick.py; this function has 24 bytes to spare, the marking loop needs
 * more): it writes the Song_Table default byte into each unset save-tail byte of the group rolled for this match. */
#define Song_StageClear ((void (*)(void))0x8004BF60)

void GameFlow_FinishMatch(void)
{
    u32 i;
    int found;
    RouteBranch *b;

    Frame_EndCleanup();                 /* blank display */
    g_FlowStep = 0;                 /* 0x8005E7BC */
    g_FlowSubStep    = 0;                 /* 0x8005E7C0 */
    g_FlowPhase    = 0;                 /* 0x8005E7B8 */

    if (RAM(u8,0x8002ED48) == 3) {
        Match_StopAudio();
        RAM(u8,0x8002ED48) = 0;
        RAM(u8,0x8002ED49) = 0;
        g_RetryRequested = 0;
        g_ChallengerFlag = 0;
        g_GlobalState = 33;
        g_NextOverlayMode = 4;
        g_NextState = 20; /* Options init; do not advance route or record clear */
        return;
    }

    if (g_ChallengerFlag != 0) {        /* 0x8005FB71: player 2 joined */
        Match_StopAudio();
        g_GlobalState     = 33;         /* overlay transition */
        g_NextOverlayMode = 2;
        g_NextState       = 16;
        g_GameType        = 2;          /* VS */
        return;
    }

    if (g_MatchWinner == (u32)(g_ActiveSide + 1)) {   /* 0x8005FB89: active side won */
        g_TotalScore += g_Score[g_ActiveSide];   /* 0x8005FBA4 += 0x8005FBE8[side] */
        if (g_LampMatchPlayers < 0)                    /* 0x8005FBC5 */
            g_RouteBranchFlagA = 1;                   /* 0x8005FBD8 */
        if (g_FeverMode == 0)                          /* 0x8005FBB0: no Fever Time */
            g_RouteBranchFlagB = 1;                   /* 0x8005FBBE */
        Match_StopAudio();
        Song_StageClear();                             /* NEW CE: this stage's arcade songs from now on */

        if (g_RouteNode == 7 || g_RouteNode == 12 || g_RouteNode == 16) {
            /* Final boss beaten: ending. */
            Campaign_RecordClearUnlocks();
            g_GlobalState = 32;                       /* queued transition */
            RAM(s32, 0x80060A40) = 33;
            RAM(u8,  0x80060A48) = 3;                 /* overlay 3 (stage/ending) */
            RAM(s32, 0x80060A44) = 26;                /* ending init */
            return;
        }

        found = 0;
        g_CpuLevel += 10;                               /* 0x8005FB51 */
        g_StagesCleared += 1;                           /* 0x8005FB61 */
        for (i = 0, b = Route_BranchTable; i < 3; i++, b++) {   /* 0x8009EC80 */
            if (g_RouteNode == b->node) {
                if (g_RouteBranchFlagA == 0 && g_RouteBranchFlagB != 0) {
                    g_RouteNode = b->next_a;
                    g_RouteBranchTaken[b->record_index] = b->record_a;  /* 0x8005FB4E */
                } else {
                    g_RouteNode = b->next_b;
                    g_RouteBranchTaken[b->record_index] = b->record_b;
                }
                g_RouteBranchFlagA = 0;
                g_RouteBranchFlagB = 0;
                found = 1;
                break;
            }
        }
        if (!found)
            g_RouteNode += 1;

        if (g_RouteNode == 9
            && g_SaveRouteCleared[g_RouteIndex] != 0                                   /* 0x8004F681 + route */
            /* save byte 0x8004F65D + id = g_SaveUnlockFlags[id - 10]: secret not yet unlocked */
            && RAM(u8, 0x8004F650 + 0x0D + (u8)Route_SecretCharacterByRoute[g_RouteIndex]) == 0) {
            g_RouteNodeState[9] = 2;      /* 0x8005FB81: secret encounter (unlock byte still 0) */
        } else {
            g_RouteNodeState[g_RouteNode] = 1;   /* 0x8005FB78 */
        }
        return;
    }

    /* Lost (or no winner). */
    if (g_RetryRequested == 0) {      /* 0x8005FC92 */
        Match_StopAudio();
        g_GlobalState     = 33;
        g_NextOverlayMode = 4;
        g_TotalScore += g_Score[g_ActiveSide];
        if (g_SaveScoreThreshold < g_TotalScore)  /* 0x8004F6CC, unsigned compare */
            g_NextState = 30;
        else
            g_NextState = 6;                      /* title */
    } else {
        /* Continue / retry chosen: phase is already 0, so the setup phase replays the match. */
        Sfx_StopAll();
        Match_ReplayReset();
    }
}


int CE_DebugScene_LoadStep(int step)
{
    int result;
    s16 saved_type = g_GameType;
    if (RAM(u8,0x8002ED48)==3) g_GameType = 2;
    result = Scene_LoadStep(step);
    g_GameType = saved_type;
    return result;
}

/* Main-executable state-14 dispatcher, previously an assembly-only hook.
 * Only marker 1 requests an ending. Marker 3 must retain the debug match. */
void GameFlow_Init(void);
void CE_DebugGameFlowInit(void)
{
    GameFlow_Init();
    /* VS selection already supplied both identities, costumes, command modes
     * and stage. Skip campaign opponent assignment for this debug match. */
    if (CE_DebugMode == 3) g_FlowSubStep = 1;
}
void CE_EndingViewerDispatch(void)
{
    if (CE_DebugMode!=1) {
        CE_DebugGameFlowInit();
        return;
    }
    CE_DebugMode=0;
    g_GlobalState=33;
    g_NextOverlayMode=3;
    g_NextState=26;
}
