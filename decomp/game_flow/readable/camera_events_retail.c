/*
 * camera_events_retail.c -- the Game Flow side of the vanilla match camera (Game Flow overlay, BUST2.BIN entry 4,
 * payload at 0x8008F6C0, sha256 of the 12-byte-stripped payload 31cc1540..0650).
 *
 * RETAIL RECONSTRUCTION, 2026-11-25. Game Flow never picks a shot: it raises the flags and globals that the exe camera
 * director (Exe_FrameUpdateA 8001361C, decomp/main_executable/readable/camera_shots_retail.c) turns into shots, and it
 * waits for the camera once. Every statement below is one retail instruction (or a short run) of entry 4; listing
 * commands in notes/vanilla_camera_20261125/STATIC_MAP.md. Names: decomp/game_flow/annotations.json unless marked
 * "(proposed)". Documentation C, compiled into nothing.
 */
typedef unsigned char u8; typedef short s16; typedef int s32;

extern void Camera_InitMatch(void);                 /* exe 80013E50 */
extern int  FeverPackage_Load(int restart);         /* exe 800313EC (proposed name; annotations: Fever_LoadStep) */
extern s32  g_CamMode;                              /* exe 8005E520 */

/* ---- 1. Match start: the intro shot ------------------------------------------------------------------------- */
/* Match_Prepare 800962F4 calls Camera_InitMatch at 800965AC (VsMatch_LoadScene: 80099CD4; Practice: 8009DA18),
 * after Match_LoadSharedArchive (800964EC -> exe 8001DFAC/8003227C): entry 8 child 0 is 4 bytes in retail, so the
 * shared path list starts with count 0 (retail RAM dumps of the Shorty runs: count 0 during the dance).
 * Camera_InitMatch starts stage path slot 0 (the intro flight). The intro shot ends on its own (150 keys at a quarter
 * key per tick on Heat and Shorty) or when g_BeatAheadIndex (8005FBDA, advanced at 8009A38C) reaches
 * g_ChartIntroBeats (8005FBCC), whichever comes first (exe 80013654..80013694). */

/* ---- 2. Dance: sections, attacks ---------------------------------------------------------------------------- */
/* Match_UpdateFrame 8009A058 writes g_SectionTurn 8005FB4A (8009A3F4, 8009A448, 8009A468, 8009A59C, 8009A658) and
 * g_SectionBeatsLeft 8005FB48 (8009A39C, 8009A418, 8009A44C, 8009A460, 8009A5EC), g_BeatTick 8005FB40 (8009A1A8 clear,
 * 8009A2DC set). The director starts a section shot whenever g_SectionTurn differs from its previous value or a
 * solo's g_SectionBeatsLeft grows. Attacks: MatchSide.attack_state (+0x2C) and attack_timer (+0x1E) are written
 * through the side pointer (readable/game_flow/match_update_frame.c lines 137, 379, 540, 582); the director reads
 * 8005FC44/8005FC76 (state) and 8005FC36/8005FC68 (timer). */

/* ---- 3. Song end: the result shot ---------------------------------------------------------------------------- */
void MatchStep4_StartResultPoses_excerpt(void)      /* inside Match_UpdateFrame, 8009CF04..8009CF18 */
{
    *(s32 *)0x8005E7BC = 5;                         /* 8009CF10: g_FlowStep = WAIT_IDLE */
    *(u8 *)0x8005FBCA = 1;                          /* 8009CF18: g_ResultPosesStarted -> exe 80013CB4..80013CD8 plays
                                                       Camera_StartResultShot on the next Exe_FrameUpdateA */
}
/* MatchEnd_DecideWinner 800988CC sets g_MatchWinner 8005FB89 (80098A18 / 80098A2C) and g_FeverMode 8005FBB0
 * (80098C58, 80098D1C), both read by the result and Fever shot pickers. */

/* ---- 4. The only place Game Flow waits for the camera --------------------------------------------------------- */
void MatchEnd_WaitIdleAndBranch(void)               /* 80098F04 */
{
    if (*(s16 *)0x8008A350 != -1) return;           /* 80098F0C..80098F18: XA still playing */
    *(u8 *)0x8005FC02 = 1;                          /* 80098F28: g_MatchFinished (stops new section shots, 80013C80) */
    /* both dancers idle (80027A80 & 1 at 80098F34 / 80098F48) and three voice slots free (80098F5C..80098F88) */
    if (g_CamMode != 0) return;                     /* 80098F90..80098F98: the result path must have finished */
    if (*(u8 *)0x8005FBB0) { *(s32 *)0x8005E7C0 = 0; *(s32 *)0x8005E7BC = 6; }   /* 80098FA0..80099008: FEVER_LOAD */
    else { /* 800977F4(0x32, 7); g_FlowStep = 8 (1P loss, continue) or 9 (80098FC0..80099008) */ }
}

/* ---- 5. Fever Time: the shared path list is filled, then the Fever shots run ------------------------------------ */
void FeverTime_Begin(void)                          /* 8009901C, sub-step g_FlowSubStep 8005E7C0 */
{
    switch (*(s32 *)0x8005E7C0) {
    case 0:                                          /* 8009906C..800990D4, once the XA has stopped */
        /* 8008A31C = dancer of side (g_MatchWinner - 1) & 1 (the winner); 8008A30C = clip buffer of the other dancer
           (its +0x824 list +8): the Fever package is loaded into the loser's buffer (800990AC..800990CC) */
        FeverPackage_Load(0);                        /* 800990C8: entry 0x80056704[character*2 + g_FeverMode - 1]
                                                        (exe 80031444..80031480): child 0 = clips, child 1 = camera
                                                        paths appended to the shared list (exe 80031674..800316C8),
                                                        i.e. shared slots 0x100.. = the package's paths */
        break;
    case 1:
        if (FeverPackage_Load(1) == 0) {             /* 800990D8..800990E0 */
            /* 80035BE0(0x1C), 80035760(0x1C, 0): Fever XA; sub-step 2 (800990E8..8009911C) */
        }
        break;
    case 2:                                          /* 80099120..80099178 */
        /* when 8005F7D4 < 8008A34C: 8008A354 = 0, g_BeatIndex reset (8005F7C4 = 0, 8005F7C2 = -1),
           Chart_Load(0xC) (8009999C at 80099150) -> new g_ChartIntroBeats / g_BeatTimes for the Fever chart */
        *(u8 *)0x8005FC81 = 1;                       /* 80099168: g_FeverStarted -> exe 80013CE0..80013D34 runs
                                                        Camera_FeverShots (mode 1) or Camera_FeverMode2Shots every frame */
        *(s32 *)0x8005E7BC = 7;                      /* 80099178 (store in the jal delay slot): FEVER_PLAY */
        break;
    }
}
/* Match_ResetState clears g_FeverMode (800997D8), g_ResultPosesStarted (800997F8), g_FeverStarted (80099800),
 * g_MatchFinished (8009980C) and g_MatchWinner (80099890) before the next match. */
