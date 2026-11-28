/*
 * match_lifecycle_retail.c -- how a match is set up, retried and left (Game Flow overlay, BUST2.BIN entry 4,
 * plus the Character Select hand-off in entry 5).
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only:
 *   entry 4 DBI_ sha256 2eef43bbc8144db2db8afac7280aeedf777f872d1e7544eb9ad5d10cbe2f13da, body 0xF73B at 8008F6C0
 *   entry 5 DBI_ sha256 64961db29f4b10bf6f17bc8089816b68557a4590cadbbfda3aa0c4a18a922f91, body 0x75FC at 8008F6C0
 *   (BUST2.BIN sha256 e2d32cf5..0cf5, SLUS_011.59 sha256 9b30dfd0..22ab)
 * Listings: notes/vanilla_lifecycle_20261125/static/listings/e4_*.lst, e5_*.lst. Map:
 * notes/vanilla_lifecycle_20261125/MEMORY_MAP.md. Documentation only; no CE code. CE patches several words in
 * Match_Prepare (80096374..80096564, decomp/game_flow annotations) -- what follows is the retail form.
 * Resident routines it calls are written out in decomp/main_executable/readable/mode_lifecycle_retail.c.
 */

typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern s32 g_GlobalState, g_FlowPhase, g_FlowStep, g_FlowSubStep, g_NextState;   /* 8005E7B4/B8/BC/C0, 80060CC0 */
extern u8  g_NextOverlayMode;                       /* 80060CC4 */
extern s16 g_GameType;                              /* 8005E6A4 */
extern s8  g_RetryRequested;                             /* 8005FC92: skip the scene load in the next prepare */
extern s8  g_PauseActive;                           /* 8005FC07 */
extern s8  g_PauseChoice;                           /* 8005FC08: 0 RETRY, 1 QUIT */
extern u32 g_SelChar[2];                            /* 8005FB90/94 character ids */
extern u8  g_SelCostume[2];                         /* 8005FB58/59: 1 = second costume (+0x20 = costume << 5) */
extern u8  g_StageId;                               /* 8005FB56 */
extern s8  g_ChallengerFlag;                        /* 8005FB71 */
extern u8  g_MatchWinner;                           /* 8005FB89: 1 P1, 2 P2, 3 draw */
extern s8  g_ActiveSide;                            /* 8005FBB8 */

/* Fixed buffers inside Game Flow's zero-filled working area (MEMORY_MAP.md table 1). */
#define SHARED_INDEX   ((u8 *)0x800DDF88)           /* entry 8 child 0 + index (8005E668 points here) */
#define P1_PACKAGE_BUF ((u8 *)0x800DDF98)           /* scratch for every package read, then the P1 model package */
#define P2_PACKAGE_BUF ((u8 *)0x80155234)           /* P2 model package */
#define STAGE_HEAP     ((u8 *)0x8009F3C0)           /* stage record + stage model (Stage_Build) */

/* ------------------------------------------------------------------------------------------------------------
 * Character Select (entry 5) hand-off, 8008FBA8 Select_FadeAndRequest(state, mode, next) (name Likely).
 * Called once from 8008FB54 with (33, record 80096CBC +0x22, +0x20). After a 0x13-frame white fade
 * (8008FBE0..8008FC40): */
void Select_FadeAndRequest(s32 state, s32 mode, s32 next)
{
    g_GlobalState = state;                          /* 8008FC54: 33 */
    g_NextOverlayMode = mode;                       /* 8008FC5C */
    g_NextState = next;                             /* 8008FC64 */
    /* The record's (+0x20 next, +0x22 mode) pairs are written at 80090BAC..80090C00: (14, 0) 80090BD4,
     * (18, 0) 80090BD8, (22, 0) 80090BB8/80090BCC, and (24, 1) 80090BE8..80090BF8 = mode 1 (entry 6) with exe
     * state 24 800354EC (Dance View). Which menu choice selects which pair is not traced (RUNTIME_CHECKS.md). */
    /* 8008FC60 8002D574(0,0); 8008FC6C 8002CE88(record +0x24): close sound banks; 8008FC74 Frame_ResetGraphics */
}

/* ------------------------------------------------------------------------------------------------------------
 * State 14, 800972BC GameFlow_Init (retail entry of g_StateTable[14]; CE routes it through 80018920). */
void GameFlow_Init(void)
{
    g_GameType = 1;                                 /* 800972E0 */
    /* 800972E4 8002D494(3, 0x7F, 0x7F); 8005E6CC = 0; 8005F7C4 = 0; 8005F7C8 = 0 */
    g_ChallengerFlag = 0;                           /* 8009731C */
    g_RetryRequested = 0;                                /* 80097324 */
    /* 80097328..8009735C: 801CC4D4 = 1 unless every entry of 8004F650+0x1F.. is set (first-run flag) */
    g_FlowPhase = g_FlowStep = g_FlowSubStep = 0;   /* 8009736C..80097374 */
    g_GlobalState = 15;                             /* 80097378 */
}

/* State 15, 80096E04 GameFlow_Update: 80035AA8, 8002CFCC, Frame_Begin 8002C7F0, 80097834, then
 *   phase 0 Match_Prepare 800962F4 (80096E94) | 1 Match_Update 800966A4 (80096EA4) | 2 GameFlow_FinishMatch
 *   80096A94 (8009728C). */

/* ------------------------------------------------------------------------------------------------------------
 * 800962F4 Match_Prepare, g_FlowPhase 0. 800962F4..80096440 pick the opponent and stage from the route
 * (annotations: route[row*17+node] -> g_StageId, opponent -> g_SelChar[other]); then a step machine on g_FlowStep: */
void Match_Prepare_Steps(void)
{
    switch (g_FlowStep) {                           /* 8009644C..80096484 */
    case 0:
        Hud_ResetMatchState();                      /* 80096494 (80093954) */
        Xa_Stop();                                  /* 8009649C (800356F8) */
        /* 8005F7C4 = 1 (800964B4) */
        if (g_RetryRequested) { g_FlowStep = 3; break; } /* 800964A8..800964C0: Retry/Continue keep everything loaded */
        Sfx_StopAll();                              /* 800964C4 (8002CF88) */
        g_FlowStep = 1;
        break;
    case 1:
        Frame_ResetGraphics();                      /* 800964D4 (8002CA20) */
        Match_LoadSharedArchive(SHARED_INDEX, P1_PACKAGE_BUF);   /* 800964EC (8001DFAC): entry 8, TIMs to VRAM */
        g_SceneCharP1 = g_SelChar[0] + (g_SelCostume[0] == 1 ? 0x20 : 0);   /* 80096500..8009651C */
        g_SceneCharP2 = g_SelChar[1] + (g_SelCostume[1] == 1 ? 0x20 : 0);   /* 80096520..80096540 */
        g_SceneBufP2 = P2_PACKAGE_BUF;              /* 80096554 */
        g_SceneBufP1 = P1_PACKAGE_BUF;              /* 8009655C */
        g_StageHeapBase = STAGE_HEAP;               /* 8009656C */
        g_SceneStageId = g_StageId;                 /* 80096578 */
        Scene_LoadStep(0);                          /* 80096574 */
        g_FlowStep = 2;                             /* 80096580 */
        /* fall through: 80096584 runs the first step in the same frame */
    case 2:
        if (Scene_LoadStep(1) == 0) g_FlowStep = 3; /* 80096584..80096598 */
        break;
    case 3:
        /* 800965A0 8008EE78 = 0; 8005F7C8 = 0; 8005E6CC = 0 */
        Camera_InitMatch();                         /* 800965AC (80013E50) */
        /* 800965C8..800965EC 80029088(&80060CC8 + k*0x4C, actor k) for the 4 actor records */
        Stage_MatchStart(g_StageObject[0]);         /* 80096604 (8009999C, name Likely) */
        /* 80096610..80096630: pad records 8005E2E8 +0x18/+0x3C = 0x6A, 80099748 */
        /* 80096650 8002D574(800527C0[g_StageId], same): the stage's sound bank; 80096658 LoopSfx_StartPair */
        g_RetryRequested = 0;                            /* 80096668 */
        /* 8005FC0C = -1 */
        g_FlowPhase = 1; g_FlowStep = 0; g_FlowSubStep = 0;   /* 80096678..80096680 */
        break;
    }
}

/* Match_Update 800966A4 (phase 1): Match_UpdateFrame 8009A058 every frame (800966B4); CONTINUE countdown after a
 * 1P loss; START there sets g_RetryRequested = 1 (80096768). Match_UpdateFrame runs Exe_FrameUpdateA 8001361C,
 * Exe_FrameUpdateB 8002F1EC and Pause_UpdateMenu only while g_PauseActive (8009A088..8009A0A0), otherwise the
 * full match frame (which also calls them, and draws the dancers through 80027B10 from 8009D47C/8009D4B4/8009D4F0). */

/* ------------------------------------------------------------------------------------------------------------
 * 8009752C Pause_UpdateMenu: up/down moves g_PauseChoice (80097570..80097598), RetryMenu_Draw (800975C4);
 * Cross or Start (mask 0x840, 800975D4) confirms: */
void Pause_Confirm(void)
{
    Frame_EndCleanup();                             /* 800975E0 (8002C9CC) */
    if (g_PauseChoice == 0) {                       /* RETRY */
        Sfx_StopAll();                              /* 800975F8 */
        Sfx_Play(0x17, -1, -1, -1);                 /* 8009760C (8002D230) */
        g_RetryRequested = 1;                            /* 80097620 */
        Match_ReplayReset();                        /* 8009761C (80031E70): dancers + stage init callback again */
    } else {                                        /* QUIT */
        SoundBank_Close(2);                         /* 8009762C (8002CE88) */
        Sfx_Play(0x17, -1, -1, -1);
        /* 8005E6B4 = 1; 80097658 8002D574(0, 0) */
        g_GlobalState = 33; g_NextOverlayMode = 4; g_NextState = 6;   /* 80097664..80097680: Title/Options */
    }
    g_FlowPhase = 0; g_FlowStep = 0; g_FlowSubStep = 0;   /* 8009768C..80097694 */
}
/* So RETRY = g_FlowPhase 0 with g_RetryRequested set: Match_Prepare step 0 -> step 3. No archive entry is read, no
 * overlay is installed, the stage heap and both model packages stay; Match_ReplayReset re-ran g_CharInit and
 * g_StageInit[kind](g_StageInitHeap); step 3 re-inits camera, actor records, stage match start and sound. */

/* ------------------------------------------------------------------------------------------------------------
 * 80096A94 GameFlow_FinishMatch (phase 2). Frame_EndCleanup; step/substep = 0; then: */
void GameFlow_FinishMatch(void)
{
    g_FlowPhase = 0;                                                   /* 80096ACC (every path) */
    if (g_ChallengerFlag) {                                            /* 80096AC0 */
        Match_StopAudio();                                             /* 80096AD0 (80096A58) */
        g_GlobalState = 33; g_NextOverlayMode = 2; g_NextState = 16;   /* 80096ADC..80096AFC: VS character select */
        g_GameType = 2;                                                /* 80096B08 */
        return;
    }
    if (g_MatchWinner == g_ActiveSide + 1) {                           /* 80096B14..80096B20: player won */
        /* score += 8005FBE8[side]; flags 8005FBD8/8005FBBE */
        Match_StopAudio();                                             /* 80096B80 */
        if (node == 7 || node == 12 || node == 16) {                   /* 8005FC7C, 80096B88..80096BA8 */
            Campaign_RecordClearUnlocks();                             /* 80096BB0 */
            g_GlobalState = 32;                                        /* 80096BC0: exe state 32 (80024EA0) first */
            /* queued for state 32: 80060A40 = 33, 80060A48 = mode 3, 80060A44 = 26 (ending) 80096BCC..80096BEC */
            return;
        }
        /* else advance the route node (80096BF0..80096D54); g_FlowPhase 0 -> Match_Prepare loads the next
         * opponent and stage through Scene_LoadStep (every overlay slot re-installed) */
        return;
    }
    if (g_RetryRequested) {                                                 /* 80096D58: CONTINUE accepted */
        Sfx_StopAll();                                                 /* 80096D68 */
        Match_ReplayReset();                                           /* 80096D70 */
        return;                                                        /* phase 0 -> prepare step 3 */
    }
    Match_StopAudio();                                                 /* 80096D80: game over */
    g_GlobalState = 33; g_NextOverlayMode = 4;                         /* 80096D8C..80096DA0 */
    g_NextState = (score > 8004F6CC) ? 30 : 6;                         /* 80096DA4..80096DEC: name entry or title */
}

/* ------------------------------------------------------------------------------------------------------------
 * VS and Practice use the same Game Flow overlay (mode 0) and the same Scene_LoadStep path.
 * 8009D7B8 VsMatch_Init: g_GameType = 2, g_GlobalState = 19. 8009D65C VsMatch_Update: phase 0 VsMatch_LoadScene
 * 80099B5C (8009D6D8), 1 Match_UpdateFrame (8009D6E8), 2 VsMatch_Exit 8009D594.
 * VsMatch_LoadScene step 1 (80099BFC..80099CA8) is the Match_Prepare step 1 above word for word (same buffers
 * 800DDF88/800DDF98/80155234/8009F3C0); its step 0 also skips to 3 on g_RetryRequested (80099BD4).
 * 8009D594 VsMatch_Exit: cleanup, sounds off; with g_ChallengerFlag and a winner, g_ActiveSide may swap and
 * g_GlobalState = 14 (8009D61C..8009D624): back into Game Flow WITHOUT state 33 (no overlay reload); otherwise
 * 33 / mode 2 / next 16 (8009D628..8009D648).
 * 8009E8AC Practice_Init: g_GameType = 3, g_GlobalState = 23. Practice_LoadScene 8009D824: one side is 0xFF
 * (8009D8E0..8009D94C by g_ActiveSide), stage >= 12 remapped through 80052E14 - 0xC (8009D960..8009D980), same
 * buffers; Scene_LoadStep therefore starts at sub-step 13 and reads entry 12 (SEDT, Practice only) before the
 * character/stage steps. PracticeResult RETRY sets g_RetryRequested and calls Match_ReplayReset (8009E264/8009E268).
 * Practice_ExitToMenu 8009E568 and QUIT: 33 / mode 4 / next 6 (8009E5A4..8009E5C4). */
