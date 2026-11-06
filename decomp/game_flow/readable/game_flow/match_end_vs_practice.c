/*
 * match_end_vs_practice.c -- Game Flow: match-end / Fever Time phases,
 * command choice, chart load, VS mode (states 18/19) and Practice mode
 * (states 22/23).
 * Component: Game Flow (BUST2.BIN entry 4, RAM 0x8008F6C0..0x8009EDFA).
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: delay slots, register reuse and exact
 * integer widths are summarised. Each function names the raw file it was
 * checked against (decomp/game_flow/raw/linked/<ADDR>_<Name>.c) and the
 * instruction ranges read with gfdis.py.
 *
 * Phase variables shared by every state of this overlay (game_flow_globals.h):
 *   g_FlowPhase    0x8005E7B8  mode-loop phase: 0 load, 1 play, 2 exit/results,
 *                              (3 Practice quit, no store of 3 found)
 *   g_FlowStep     0x8005E7BC  step inside the phase; in phase 1 the match step
 *                              (MatchStep, Match_UpdateFrame switch)
 *   g_FlowSubStep  0x8005E7C0  step inside a match step
 *
 * CE: the costume packing in VsMatch_LoadScene (80099C34..80099C58) and
 * Practice_LoadScene (8009D904..8009D93C) is CE code from
 * patches/experimental/frida/frida_slot_bin.patch: retail packed
 * character + 0x20 only when costume == 1; CE packs character + (costume << 5)
 * so the Frida costume values 2/3 survive into the scene loader.
 *
 * NOTATION used below (inline in the original, nothing is a helper):
 *   ((u8 **)g_Actors)[side * 2]      actor of a side   (0x80060E30 + side*8)
 *   ((u8 **)g_Actors)[side * 2 + 1]  object of a side  (0x80060E34 + side*8)
 *   &g_SideAnimCtrl[side * 0x98]     anim controller of a side (0x80060CC8/0x80060D60)
 *   g_Pad[side * 4 + 1]              newly pressed buttons (0x8005FD62 / 0x8005FD6A)
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"

/* Overlay data labels (annotations.json labels) used in this file. */
extern u8    MatchEnd_WinnerPoseFlags[3][2];   /* 8009ED24 {1,0},{0,1},{0,0} */
extern u8    Cmd_BothTurnPairTable[43][2];     /* 8009EC98 */
extern u8    Cmd_OwnTurnForcedTable[81];       /* 8009ECBE */
extern u16   CpuTiming_Len2[3][1];             /* 8009ED2C */
extern u16   CpuTiming_Len3[4][2];             /* 8009ED34 */
extern u16   CpuTiming_Len4[1][3];             /* 8009ED44 */
extern u16   CpuTiming_Len5[3][4];             /* 8009ED4C */
extern u16   CpuTiming_Len6[3][5];             /* 8009ED64 */
extern u16   CpuTiming_Len7[1][6];             /* 8009ED84 */
extern u8    CpuTiming_VariantCount[8];        /* 8009ED8E (indexes 0/1 overlap Len7) */
extern s16   Practice_HudColumnX[];            /* 8009EDF8 (only [0] lies inside the image) */
extern char  Str_LEVEL[];                      /* 8008F7FC "LEVEL" */
extern char  Str_POINTS[];                     /* 8008F804 "POINTS" */
extern char  Str_REST_TIMES[];                 /* 8008F80C "REST TIMES" */
extern char  Str_RESULT[];                     /* 8008F818 "RESULT" */
extern char  Str_FINISH_COMBO[];               /* 8008F820 "FINISH COMBO" */
extern char  Str_DANCE_RATE[];                 /* 8008F830 "DANCE RATE" */
extern char  Str_Percent[];                    /* 8008F83C "%" */
extern char  Str_JUST_COMMAND_RATE[];          /* 8008F840 "JUST COMMAND RATE" */
extern char  Str_RETRY[];                      /* here: the copy at 8008F854 (also a label at 8008F774) */
extern char  Str_QUIT[];                       /* here: the copy at 8008F85C (also a label at 8008F77C) */

/* Unnamed RAM used below:
 *   RAM(s32, 0x8008A350)  XA track playing, -1 = none (read as "music stopped")
 *   RAM(u32, 0x8008A30C)  Fever loader parameter (FeverTime_Begin)
 *   RAM(u8,  0x8005FC81)  set when Fever Time starts, cleared by Match_ResetState
 *   g_InputWindowDelay 0x8005FBF5  argument of PadJudge_OpenWindow; 5 after Chart_Load
 *   RAM(s32, 0x8005E520)  must be 0 before MatchEnd_WaitIdleAndBranch branches */

/* ------------------------------------------------------------------------ */
/* 800988CC  MatchEnd_DecideWinner  Likely */
/* Checked: raw/linked 800988CC; instructions 800988CC-80098F00 (jump table */
/* 0x8008F7A4 via sltiu 6, fall-through 0->1, case-2 draw test at 80098EC8). */
/* Match step 4 (Match_UpdateFrame case 4).                                 */
void MatchEnd_DecideWinner(void)
{
    int next, side, hi, lo, threshold, d;

    next = g_FlowSubStep;
    switch (g_FlowSubStep) {    /* MatchEnd_DecideWinner_JumpTable; >= 6 (unsigned):
                                   the unchanged value is stored back */
    case 0:
        g_MatchEndReady[0] = 0;
        g_MatchEndReady[1] = 0;
        if (g_GameType == 3)                 /* Practice: no opponent to wait for */
            g_MatchEndReady[(s8)(g_ActiveSide ^ 1)] = 1;
        g_FlowSubStep = 1;
        /* fall through */
    case 1:
        if (Actor_GetAnimStatus(&g_SideAnimCtrl[0 * 0x98]) & 1) g_MatchEndReady[0] = 1;
        if (Actor_GetAnimStatus(&g_SideAnimCtrl[1 * 0x98]) & 1) g_MatchEndReady[1] = 1;
        if (!g_MatchEndReady[0] || !g_MatchEndReady[1]) return;
        if (g_GameType == 3) return;         /* Practice never leaves this step here */
        if (g_MatchWinner != 0) return;

        if (g_Score[0] == g_Score[1])
            g_MatchWinner = 3;
        else
            g_MatchWinner = (g_Score[1] < g_Score[0]) ? 1 : 2;

        /* End-of-match pose clip per side (g_ResultClip 0x801CC4F8).
         * MatchEnd_WinnerPoseFlags[winner-1][side]: 1 = winner pose. */
        for (side = 0; side < 2; side++) {
            if (MatchEnd_WinnerPoseFlags[g_MatchWinner - 1][side] != 0) {
                /* winner: 140 + rand() % g_WinPoseCount[character of the winner] */
                u8 ch = ((u8 **)g_Actors)[(g_MatchWinner - 1) * 2][4];
                g_ResultClip[side] = rand() % g_WinPoseCount[ch] + 0x8C;   /* div-by-zero trap if 0 */
            } else if (g_MatchWinner == 3 && side != 0) {
                /* draw, side 1: 150 + (rand() & 1), bumped so it differs from side 0 */
                int r = rand() & 1;
                if (r >= g_ResultClip[0] - 0x96) r++;
                g_ResultClip[1] = r + 0x96;
            } else {
                g_ResultClip[side] = rand() % 3 + 0x96;                     /* 150..152 */
            }
        }

        if (g_GameType == 1) {               /* 1P: only counts if the active side won */
            hi = g_Score[g_ActiveSide];
            lo = g_Score[(s8)(g_ActiveSide ^ 1)];
            if (g_MatchWinner != g_ActiveSide + 1) { hi = 0; lo = 0; }
        } else {
            hi = g_Score[0]; lo = g_Score[1];
            if (g_Score[0] < g_Score[1]) { hi = g_Score[1]; lo = g_Score[0]; }
        }

        threshold = (g_ChartScoringBeats * 24000) / 256;   /* x 93.75, rounded toward 0 */
        next = 2;
        if (hi >= threshold) {
            if (((u8 *)g_StageObject)[0] != 11 || g_MatchWinner != 3) {
                g_FeverMode = 1;             /* Fever Time */
                if (((u8 *)g_StageObject)[0] == 11) {
                    /* stage/chart 11 only: g_Stage11Side 0x801EA08C is a byte in the stage overlay */
                    if (g_Stage11Side == ((g_MatchWinner - 1) ^ 1))
                        g_ResultClip[g_Stage11Side] = 0;
                    if (((u8 *)g_StageObject)[0] == 11) { g_FlowSubStep = 2; return; }
                }
                if (lo < (g_ChartScoringBeats * 24000) / 256) { g_FlowSubStep = 2; return; }
                d = g_Score[0] - g_Score[1];
                if (d < 0) d = -d;
                if (d < 1000)
                    g_FeverMode = 2;         /* both above threshold and within 1000 */
            }
            next = 2;
        }
        break;

    case 2:
        g_FlowSubStep = 3;
        if (g_MatchWinner != 3) return;      /* a draw skips the announcement steps */
        next = 6;
        break;

    case 3:
        if (g_GameType == 2) {               /* VS: per-character winner call */
            Sfx_PlayInSlot(0xE, g_WinnerVoiceId[g_PlayerCharacter[g_MatchWinner - 1]], -1, -1, -1);
            LoopSfx_FadeSwell(100, 0x55, 0x14);
            next = 4;
        } else if (g_MatchWinner - 1 == g_ActiveSide) {
            Sfx_PlayInSlot(0xE, 0x101, -1, -1, -1);
            LoopSfx_FadeSwell(100, 0x55, 0x14);
            next = 5;
        } else {
            if (g_MatchWinner - 1 == (s8)(g_ActiveSide ^ 1))
                Sfx_PlayInSlot(0xE, 0x102, -1, -1, -1);
            next = 5;
        }
        break;

    case 4:                                  /* VS only: after the name call */
        if (*(u16 *)&g_SoundSlots[0xE * 8] != 0xFFFF) return;   /* 0x8006EF58 */
        if (g_PlayerCharacter[g_MatchWinner - 1] == 10 || g_PlayerCharacter[g_MatchWinner - 1] == 14)
            Sfx_PlayInSlot(0xE, 0x1A08, -1, -1, -1);
        else
            Sfx_PlayInSlot(0xE, 0x100, -1, -1, -1);
        next = 5;
        break;

    case 5:
        if (*(u16 *)&g_SoundSlots[0xE * 8] != 0xFFFF) return;
        next = 6;
        break;

    default:
        return;
    }
    g_FlowSubStep = next;
}

/* ------------------------------------------------------------------------ */
/* 80098F04  MatchEnd_WaitIdleAndBranch  Likely */
/* Checked: raw/linked 80098F04; instructions 80098F04-80099018.            */
/* Match step 5. Waits until music, both dancers and voice slots are idle.  */
void MatchEnd_WaitIdleAndBranch(void)
{
    if (RAM(s32, 0x8008A350) != -1)          /* XA track still playing */
        return;
    g_MatchFinished = 1;
    if (!(Actor_GetAnimStatus(&g_SideAnimCtrl[0 * 0x98]) & 1)) return;
    if (!(Actor_GetAnimStatus(&g_SideAnimCtrl[1 * 0x98]) & 1)) return;
    if (*(u16 *)&g_SoundSlots[0x0E * 8] != 0xFFFF) return;   /* 0x8006EF58 */
    if (*(u16 *)&g_SoundSlots[0x11 * 8] != 0xFFFF) return;   /* 0x8006EF70 */
    if (*(u16 *)&g_SoundSlots[0x12 * 8] != 0xFFFF) return;   /* 0x8006EF78 */
    if (RAM(s32, 0x8005E520) != 0) return;

    if (g_FeverMode != 0) {
        g_FlowSubStep = 0;
        g_FlowStep = MATCH_STEP_FEVER_LOAD;  /* 6 */
    } else {
        LoopSfx_FadeDown(0x32, 7);
        if (g_GameType == 1 && g_ActiveSide != g_MatchWinner - 1)
            g_FlowStep = MATCH_STEP_CONTINUE;    /* 8: 1P lost */
        else
            g_FlowStep = MATCH_STEP_EXIT;        /* 9: -> Match_SetExitPhase */
    }
}

/* ------------------------------------------------------------------------ */
/* 8009901C  FeverTime_Begin  Likely */
/* Checked: raw/linked 8009901C; instructions 8009901C-8009918C.            */
/* Match step 6. Loads the Fever dance entry, starts XA track 28, waits     */
/* for the stream to move, then loads chart 12.                             */
/* CE 2026-11-02: retail bytes; a stub on Xa_Play (tools/bag1_fever.py)     */
/* turns this into BAG1's Fever Time on a ported stage.                     */
void FeverTime_Begin(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (RAM(s32, 0x8008A350) != -1) return;          /* music still playing */
        g_FeverDancer = ((u8 **)g_Actors)[((g_MatchWinner - 1) & 1) * 2];
        RAM(u32, 0x8008A30C) = *(u32 *)(*(u8 **)(((u8 **)g_Actors)[(g_MatchWinner & 1) * 2] + 0x824) + 8);
        Fever_LoadStep(0);                   /* start Fever entry load (FRIDA_PORT_RESEARCH s.12) */
        g_FlowSubStep = 1;
        break;
    case 1:
        if (Fever_LoadStep(1) != 0) return;  /* poll: 0 = done */
        Xa_ApplyTrackVolume(0x1C);
        Xa_Play(0x1C, 0);
        g_XaWaitStart = 1;
        g_FlowSubStep = 2;
        g_XaStartSnapshot = g_XaStartPos;
        break;
    case 2:
        g_XaClock = 0;                       /* held at 0 until the stream moves */
        if (g_XaStartSnapshot < (u32)g_XaCurPos) {   /* unsigned compare */
            g_XaWaitStart = 0;
            g_QueuedBeatSound = -1;          /* 0xFFFF */
            Chart_Load(12);                  /* Fever chart */
            RAM(u8, 0x8005FC81) = 1;
            g_FlowSubStep = 0;
            g_FlowStep = MATCH_STEP_FEVER_PLAY;  /* 7 */
            LoopSfx_FadeDown(0x32, 0x14);
        }
        break;
    }
}

/* ------------------------------------------------------------------------ */
/* 80099190  FeverTime_Update  Likely */
/* Checked: raw/linked 80099190; instructions 80099190-8009926C.            */
/* Match step 7. Sub-steps 1..3 are advanced inside Match_UpdateFrame.      */
void FeverTime_Update(void)
{
    switch (g_FlowSubStep) {
    case 0:
        if (g_ChartFirstBeatFrame < 0xB5)
            Hud_DrawJitterWord();
        if (g_XaClock >= g_ChartFirstBeatFrame)
            g_FlowSubStep = 1;
        return;
    case 4:
        Xa_RequestFade(0x50);
        LoopSfx_FadeSwell(0x50, 0x55, 7);
        g_FlowSubStep = 5;
        /* fall through */
    case 5:
        if (RAM(s32, 0x8008A350) == -1)      /* music stopped */
            g_FlowStep = MATCH_STEP_EXIT;    /* 9 */
        return;
    default:
        return;
    }
}

/* ------------------------------------------------------------------------ */
/* 80099270  Match_SetExitPhase  Confirmed */
/* Checked: raw/linked 80099270; instructions 80099270-8009927C.            */
/* Match step 9: tells the mode loop (VsMatch_Update, ...) to exit.         */
void Match_SetExitPhase(void)
{
    g_FlowPhase = 2;
}

/* ------------------------------------------------------------------------ */
/* 80099280  Command_SelectNext  Likely */
/* Checked: raw/linked 80099280; instructions 80099280-80099740 (all three  */
/* level bands; "unreachable" blocks 80099514/800995A4 are the /4 rounding  */
/* for negative values, which cannot occur because level is u16).           */
/* Chooses the next command for each side that dances this measure.        */
void Command_SelectNext(void)
{
    s16 measure = g_SectionBeatsLeft;        /* read once before the loop */
    int side, band, k, j;
    MatchSide *p;
    u8 *cand;
    s16 *masks;
    u32 *table;

    for (side = 0; side < 2; side++) {
        if (g_GameType == 3 && side != g_ActiveSide)
            continue;                        /* Practice: only the active side */
        p = &g_MatchSide[side];              /* 0x8005FC18 + side * 0x32 */

        if (p->sitout_bars != 0) {
            p->command_id = 0;
        } else if ((measure < 4 || g_SectionTurn == 0) && g_CommandsStarted != 0) {
            p->command_id = 0;
        } else if (g_SectionTurn == 3) {     /* both sides dance */
            if (p->last_result == 0 || p->last_result > 42)
                cand = &g_CmdByLevel[p->level];
            else
                cand = &Cmd_BothTurnPairTable[p->last_result][p->last_perfect ^ 1];
            p->command_id = *cand;
        } else if (side + 1 == g_SectionTurn) {   /* this side's turn */
            if (p->last_result != 0 && p->last_result <= 80 &&
                (p->command_id = Cmd_OwnTurnForcedTable[p->last_result]) != 0) {
                /* forced command found (signed test: a negative last_result
                 * would index before the table; not clamped) */
            } else {
                /* level band by measure: <6:0, <10:1, <14:0, <18:2, else 0 */
                if (measure < 6)       band = 0;
                else if (measure < 10) band = 1;
                else if (measure < 14) band = 0;
                else if (measure < 18) band = 2;
                else                   band = 0;

                /* For each band: start at k = f(level) and scan the "used"
                 * flags forward for the first free slot; if none, keep k. */
                if (band == 0) {
                    k = p->level >> 1;
                    j = k;
                    while (j >= 0 && p->special_used_a[2 - j] != 0) j--;
                    if (j < 0) j = k;
                    p->command_id = ((u8 *)0x8004ED94)[2 - j];
                } else if (band == 1) {
                    k = (p->level * 5) >> 2;
                    j = k;
                    while (j >= 0 && p->special_used_b[5 - j] != 0) j--;
                    if (j < 0) j = k;
                    p->command_id = ((u8 *)0x8004ED9C)[5 - j];
                } else {
                    k = (p->level * 3) >> 2;
                    j = k;
                    while (j >= 0 && p->special_used_c[3 - j] != 0) j--;
                    if (j < 0) j = k;
                    p->command_id = ((u8 *)0x8004EDA4)[3 - j];
                }
            }
        } else {
            p->command_id = 0;
        }

        /* NOTE: in the band scans above, if k exceeds the band size (e.g.
         * level >= 6 for band 0) the used[] and candidate indexes go negative
         * and read the bytes before each array; the original has no clamp.
         * 0x8004ED94/9C/A4 are windows of g_CmdByLevel (0x8004ED8C). */
        /* Look the command up: table per (character, command mode, side);
         * byte offsets side*4 + mode*8 + character*0x20, mode read unsigned. */
        p->prev_first_mask = p->first_mask;
        if (p->command_id < 50) {
            table = *(u32 **)((u8 *)g_CommandTableShort + side * 4 + (u8)g_PlayerCommandMode[side] * 8 +
                              ((u8 **)g_Actors)[side * 2][4] * 0x20);
            masks = (s16 *)table[p->command_id];
        } else {
            table = *(u32 **)((u8 *)g_CommandTableLong + side * 4 + (u8)g_PlayerCommandMode[side] * 8 +
                              ((u8 **)g_Actors)[side * 2][4] * 0x20);
            masks = (s16 *)table[p->command_id - 50];
        }
        p->first_mask = masks[0];
        for (k = 0; masks[k] != 0; k++) ;
        p->command_len = k;
        p->cpu_variant = 0;
    }
    PadJudge_OpenWindow(g_InputWindowDelay);     /* next input window opens g_InputWindowDelay (5) ticks from now */
}

/* ------------------------------------------------------------------------ */
/* 80099748  Match_ResetState  Likely */
/* Checked: raw/linked 80099748; instructions not re-read (straight-line    */
/* stores; raw is unambiguous).                                             */
void Match_ResetState(void)
{
    int side, i;
    MatchSide *p;

    g_ReadyGoStep = 0;
    g_FeverMode = 0;
    g_PauseActive = 0;
    g_QueuedBeatSound = -1;                  /* 0xFFFF */
    g_ReadyStarted = 0;
    g_ResultPosesStarted = 0;
    RAM(u8, 0x8005FC81) = 0;
    g_MatchFinished = 0;
    g_BonusLatched = 0;

    for (side = 0; side < 2; side++) {
        g_Score[side] = 0;
        g_BonusBars[side] = 0;
        g_ScorePanelPulse[side] = 0;
        g_ScoreFlashRequest[side] = 0;
        g_ScoreShakeRequest[side] = 0;
        g_BigMoveCount[side] = 0;            /* shown as FINISH COMBO in Practice */
        g_GoodCount[side] = 0;               /* DANCE RATE numerator */
        g_DanceRateTotal[side] = 0;          /* DANCE RATE denominator */
        g_PerfectCount[side] = 0;            /* JUST COMMAND RATE numerator */
        g_JustCommandTotal[side] = 0;        /* JUST COMMAND RATE denominator */
        g_MatchWinner = 0;                   /* (inside the loop) */

        p = &g_MatchSide[side];
        p->force_clip = -1;
        p->command_id = 0;
        p->first_mask = 0;
        p->prev_first_mask = 0;
        p->streak = 0;
        p->last_result = 0;
        p->last_perfect = 0;
        p->attack_stock = 2;
        p->attack_timer = 0;
        p->level = 0;
        p->sitout_bars = 0;
        p->recover_bars = 0;
        p->big_move = 0;
        p->miss = 0;
        p->result_kind = 0;
        p->attack_state = 0;
        p->hit_flag_a = 0;
        p->hit_flag_b = 0;
        p->last_attacker = 0xFF;
        /* CE: was field_0x30 = 0. 2026-10-28 (800998E0..80099944): the Options DEBUG
         * P1/P2 CPU LEVEL override for this side (exe 800527FC + side, 0xFF = OFF,
         * addressed as 0x80052840 - 0x44 + side) replaces g_CpuLevel (held in $at
         * since 80099804); the special_used loops below are unrolled in place to
         * make room. Applies in every game type; only CPU sides read it. */
        p->cpu_level = ((volatile u8 *)0x800527FC)[side] != 0xFF ?
                       ((volatile u8 *)0x800527FC)[side] : g_CpuLevel;
        p->attack_power = 0;
        p->cpu_variant = 0;
        /* not cleared here: +0x08 command_len, +0x24 timer_0x24, +0x2B perfect */
        for (i = 0; i < 3; i++) p->special_used_a[i] = 0;
        for (i = 0; i < 6; i++) p->special_used_b[i] = 0;
        for (i = 0; i < 4; i++) p->special_used_c[i] = 0;
    }
    Command_SelectNext();
    PadJudge_ResetSides();
    g_SideAnim[0].input_gauge_x = -1;        /* 0x8005E2F2 */
    g_SideAnim[1].input_gauge_x = -1;        /* 0x8005E316 */
}

/* ------------------------------------------------------------------------ */
/* 8009999C  Chart_Load  Likely */
/* Checked: raw/linked 8009999C; instructions 8009999C-80099A88 (header     */
/* halfwords, loop bound 0x1B0, rounding).                                  */
void Chart_Load(int chart)
{
    s16 *hdr = (s16 *)g_ChartTable[chart];
    s16 start = hdr[0];
    s32 acc, i;

    g_ChartDuration = hdr[1];                /* ticks over all beats */
    g_ChartTotalBeats = hdr[2];
    g_ChartIntroBeats = hdr[3];
    g_ChartCursor = hdr + 4;
    g_ChartScoringBeats = hdr[2] - hdr[3];
    g_ChartFirstBeatFrame = start;
    g_ChartSections = (u8 *)(hdr + 4);       /* chart body start */

    /* Beat time table: time[i] = start + (beats/2 + i*duration) / beats */
    acc = hdr[2] / 2;
    for (i = 0; i < 0x1B0; i++) {
        g_BeatTimes[i] = start + acc / hdr[2];   /* div-by-zero trap if beats == 0 */
        acc += hdr[1];
    }

    g_BarStartFrame = 0;
    g_BarBeat = 0;
    g_FramesSinceBar = 0;
    g_BeatIndex = 0;
    g_BeatAheadIndex = 0;
    g_BeatPosition = 0;
    g_SoloSectionCount = 0;
    g_BarJudged = 0;
    g_SectionBeatsLeft = 0;
    g_SectionTurn = 0;
    g_NextSectionType = 0;
    g_NextSectionBeats = 0;
    g_TurnOwner = 0;
    g_JudgeWindowPerfect = 1;
    g_TurnOwner2 = 0;
    g_JudgeWindowGood = 5;
    g_InputWindowDelay = 5;
    g_BarFrames = g_BeatTimes[4] - g_BeatTimes[0];        /* frames per 4 beats */
    g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];
    TimingGauge_BuildTimes();
    TimingGauge_ScaleToPixels(0xB6);
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_CommandsStarted = 0;
}

/* ------------------------------------------------------------------------ */
/* 80099B5C  VsMatch_LoadScene  Likely */
/* Checked: raw/linked 80099B5C; instructions 80099B5C-80099DBC, retail     */
/* 80099C14-80099C88 for the CE costume packing.                            */
/* g_FlowPhase 0 handler of VsMatch_Update (state 19); stepped by g_FlowStep. */
void VsMatch_LoadScene(void)
{
    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if (g_RetryRequested != 0) {         /* scene already loaded */
            g_FlowStep = 3;
            g_XaWaitStart = 1;               /* stored again on this path */
            return;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1:
        Frame_ResetGraphics();
        Match_LoadSharedArchive((void *)0x800DDF88, (void *)0x800DDF98);
        /* CE (frida_slot_bin.patch 80099C34/3C/50/58): character + (costume << 5).
         * Retail: character + (costume == 1 ? 0x20 : 0). */
        g_PackedPlayer[0] = g_PlayerCharacter[0] + (g_PlayerCostume[0] << 5);
        g_PackedPlayer[1] = g_PlayerCharacter[1] + (g_PlayerCostume[1] << 5);
        g_SceneParam314 = (void *)0x80155234;
        g_SceneParam310 = (void *)0x800DDF98;   /* stage DFS_ buffer */
        g_SceneParam304 = (void *)0x8009F3C0;   /* stage model / camera destination */
        g_SceneStage = (u8)g_StageId;        /* no >= 12 remap here (compare Practice_LoadScene) */
        Scene_LoadStep(0);                   /* start */
        g_FlowStep = 2;
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)          /* poll, 0 = done */
            g_FlowStep = 3;
        return;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(&g_SideAnimCtrl[0x00], ((u8 **)g_Actors)[0]);   /* 0x80060CC8, side 0 actor  */
        Actor_BindData(&g_SideAnimCtrl[0x98], ((u8 **)g_Actors)[2]);   /* 0x80060D60, side 1 actor  */
        Actor_BindData(&g_SideAnimCtrl[0x4C], ((u8 **)g_Actors)[1]);   /* 0x80060D14, side 0 object */
        Actor_BindData(&g_SideAnimCtrl[0xE4], ((u8 **)g_Actors)[3]);   /* 0x80060DAC, side 1 object */
        Chart_Load(((u8 *)g_StageObject)[0]);
        g_SideAnim[0].next_clip = 0x6A; g_SideAnim[0].clip_param = 0xF8000000; g_SideAnim[0].pending_event = 0;
        g_SideAnim[1].next_clip = 0x6A; g_SideAnim[1].clip_param = 0xF8000000; g_SideAnim[1].pending_event = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_FlowPhase = 1;                     /* play */
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        g_RetryRequested = 0;
        return;
    default:
        return;
    }
}

/* ------------------------------------------------------------------------ */
/* 80099DC0  Cpu_AdvanceCommandInput  Likely */
/* Checked: raw/linked 80099DC0; tables read from Game_Flow.bin.            */
/* Called from Match_UpdateFrame for a side that is not read from the pad:  */
/* (&g_MatchSide[0], &g_SideAnim[0]) and (&g_MatchSide[1], &g_SideAnim[1]). */
void Cpu_AdvanceCommandInput(MatchSide *cmd, SideAnim *ctl)
{
    int i, len, step, v;
    u16 threshold;          /* default case reads an uninitialised register (s2) */

    if (cmd->cpu_variant == 0 && cmd->command_len > 1)
        cmd->cpu_variant = rand() % CpuTiming_VariantCount[cmd->command_len] + 1;

    /* Miss chance per elapsed frame: 1 in (level + 50) * 8. CE: the side's own level
     * (cmd->cpu_level, 80099E70), copied from g_CpuLevel at match reset. */
    for (i = 0; i < g_FrameStep; i++)
        if (rand() % ((cmd->cpu_level + 50) * 8) < 1)
            ctl->steps_entered = -1;

    ctl->gauge_flash_req = 0;
    if (ctl->steps_entered < 0) return;
    len = cmd->command_len;
    if (ctl->steps_entered >= len - 1) return;   /* only the buttons before the final one */
    if (len < 2) return;

    step = ctl->steps_entered;
    v = cmd->cpu_variant - 1;
    switch (len) {                           /* thresholds in 1/1024 beat */
    case 2: threshold = CpuTiming_Len2[v][step]; break;   /* 3 variants x 1 */
    case 3: threshold = CpuTiming_Len3[v][step]; break;   /* 4 x 2 */
    case 4: threshold = CpuTiming_Len4[v][step]; break;   /* 1 x 3 */
    case 5: threshold = CpuTiming_Len5[v][step]; break;   /* 3 x 4 */
    case 6: threshold = CpuTiming_Len6[v][step]; break;   /* 3 x 5 */
    case 7: threshold = CpuTiming_Len7[v][step]; break;   /* 1 x 6 */
    default: /* threshold left as garbage */     break;
    }
    if ((g_BeatPosition & 0x3FF) >= threshold)
        ctl->steps_entered++;
}

/* ------------------------------------------------------------------------ */
/* 8009D594  VsMatch_Exit  Likely */
/* Checked: raw/linked 8009D594; instructions 8009D594-8009D5DC.            */
/* g_FlowPhase 2 handler of VsMatch_Update.                                 */
void VsMatch_Exit(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;                       /* word store (sw at 8009D5D4) */
    if (g_ChallengerFlag == 0 || g_MatchWinner == 0) {
        g_GlobalState = 33;                  /* overlay transition */
        g_NextOverlayMode = 2;               /* character select */
        g_NextState = 16;
    } else {
        /* Challenger match inside a 1P run: the winner continues the route. */
        if ((s8)(g_ActiveSide ^ 1) + 1 == g_MatchWinner) {
            g_TotalScore = 0;
            g_ActiveSide ^= 1;
        }
        g_GlobalState = 14;                  /* Game Flow init (via the CE stub at exe 80018920) */
    }
}

/* ------------------------------------------------------------------------ */
/* 8009D65C  VsMatch_Update  Likely */
/* Checked: raw/linked 8009D65C. State 19 (table 0x8004F778).               */
void VsMatch_Update(void)
{
    u16 pressed;

    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 1:
        Match_UpdateFrame();                 /* per-frame match state machine */
        if (!g_MatchMusicStarted) return;
        if (g_FlowStep < 4)
            Pause_CheckOpen();               /* START / pad loss -> pause menu */
        if ((g_FlowStep == 6 && g_FlowSubStep > 1) || g_FlowStep == 7) {
            /* The winner (or either side on a draw) may skip Fever Time with START. */
            pressed = 0;
            if (g_MatchWinner & 1) pressed = g_Pad[0 * 4 + 1];    /* 0x8005FD62 */
            if (g_MatchWinner & 2) pressed |= g_Pad[1 * 4 + 1];   /* 0x8005FD6A */
            if (pressed & 0x800)
                g_FlowPhase = 2;
        }
        break;
    case 0:
        VsMatch_LoadScene();
        break;
    case 2:
        VsMatch_Exit();
        break;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009D7B8  VsMatch_Init  Likely */
/* Checked: raw/linked 8009D7B8; instructions 8009D7B8-8009D820.            */
/* State 18 (table 0x8004F778).                                             */
void VsMatch_Init(void)
{
    g_GameType = 2;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 19;
}

/* ------------------------------------------------------------------------ */
/* 8009D824  Practice_LoadScene  Likely */
/* Checked: raw/linked 8009D824; instructions 8009D8E4-8009D9A4 (CE         */
/* costume packing, stage remap through g_StageAliasTable 0x80052E08).      */
/* g_FlowPhase 0 handler of Practice_Update (state 23). Same as             */
/* VsMatch_LoadScene except: only the active side's dancer is loaded, the   */
/* stage id >= 12 is remapped, and the record buffer is set up.             */
void Practice_LoadScene(void)
{
    PracticeRecord *rec;

    switch (g_FlowStep) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;
        if (g_RetryRequested != 0) { g_FlowStep = 3; g_XaWaitStart = 1; return; }
        Sfx_StopAll();
        g_FlowStep = 1;
        /* fall through */
    case 1:
        Frame_ResetGraphics();
        Match_LoadSharedArchive((void *)0x800DDF88, (void *)0x800DDF98);
        /* CE (frida_slot_bin.patch 8009D904/0C/34/3C): costume << 5. */
        if (g_ActiveSide == 0) {
            g_PackedPlayer[0] = g_PlayerCharacter[0] + (g_PlayerCostume[0] << 5);
            g_PackedPlayer[1] = 0xFF;        /* no opponent */
        } else {
            g_PackedPlayer[1] = g_PlayerCharacter[1] + (g_PlayerCostume[1] << 5);
            g_PackedPlayer[0] = 0xFF;
        }
        /* lbu of the low byte of g_StageId, sltiu 12, table indexed by the
         * stored byte (8009D954-8009D980); Ghidra prints a signed s16 test. */
        g_SceneStage = (u8)g_StageId;
        if (g_SceneStage >= 12)
            g_SceneStage = g_StageAliasTable[g_SceneStage];
        g_SceneParam310 = (void *)0x800DDF98;
        g_SceneParam314 = (void *)0x80155234;
        g_SceneParam304 = (void *)0x8009F3C0;
        Scene_LoadStep(0);
        g_FlowStep = 2;
        /* fall through */
    case 2:
        if (Scene_LoadStep(1) == 0)
            g_FlowStep = 3;
        return;
    case 3:
        g_MatchTimer = 0;
        g_MatchMusicStarted = 0;
        g_UnknownE6CC = 0;
        g_PracticeRecord = g_SideWorkBuffer[(s8)(g_ActiveSide ^ 1)];   /* inactive side's area */
        rec = (PracticeRecord *)g_PracticeRecord;
        rec->count = 0;
        Camera_InitMatch();
        Actor_BindData(&g_SideAnimCtrl[0x00], ((u8 **)g_Actors)[0]);
        Actor_BindData(&g_SideAnimCtrl[0x98], ((u8 **)g_Actors)[2]);
        Actor_BindData(&g_SideAnimCtrl[0x4C], ((u8 **)g_Actors)[1]);
        Actor_BindData(&g_SideAnimCtrl[0xE4], ((u8 **)g_Actors)[3]);
        Chart_Load(((u8 *)g_StageObject)[0]);
        g_SideAnim[0].next_clip = 0x6A; g_SideAnim[0].clip_param = 0xF8000000; g_SideAnim[0].pending_event = 0;
        g_SideAnim[1].next_clip = 0x6A; g_SideAnim[1].clip_param = 0xF8000000; g_SideAnim[1].pending_event = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);
        LoopSfx_StartPair();
        g_FlowPhase = 1;                     /* play */
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        g_RetryRequested = 0;
        return;
    default:
        return;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009DB04  Practice_DrawHud  Likely */
/* Checked: raw/linked 8009DB04; instructions 8009DB04-8009DD04.            */
/* Column x from Practice_HudColumnX[side] (side 0: 328; side 1: 0x??2A,    */
/* the high byte lies past the end of the loaded image).                    */
void Practice_DrawHud(void)
{
    int x = Practice_HudColumnX[g_ActiveSide];
    int rest, rest2;

    Font_DrawText(0x80, 0x80, 0x80, x, 0x3C, 0x11, 0, 1, Str_LEVEL);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x50, 0x12, 0, 1, g_MatchSide[g_ActiveSide].level + 1);
    Font_DrawText(0x80, 0x80, 0x80, x, 0x6E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0x82, 0x12, 0, 1, g_Score[g_ActiveSide]);
    rest  = g_ChartTotalBeats - g_BeatAheadIndex + 1;                 /* beats left */
    rest2 = g_ChartTotalBeats - ((s16 *)g_ChartSections)[-1];          /* [-1] = chart header[3] as set by Chart_Load */
    if (rest2 < rest) rest = rest2;
    Font_DrawText(0x80, 0x80, 0x80, x, 0xA0, 0x11, 0, 1, Str_REST_TIMES);
    Font_DrawNumber(0x80, 0x80, 0x80, x, 0xB4, 0x12, 0, 1, (rest + 2) >> 2);   /* in measures */
}

/* ------------------------------------------------------------------------ */
/* 8009DD08  PracticeResult_StartReplayMusic  Likely */
/* Checked: raw/linked 8009DD08; instructions 8009DD08-8009DDA4.            */
void PracticeResult_StartReplayMusic(void)
{
    u8 track = g_SceneStage;                 /* stage number doubles as XA track */

    g_XaClock = 0;
    if (RAM(s32, 0x8008A350) == -1) {        /* no XA track playing */
        g_XaWaitStart = 1;
        Xa_ApplyTrackVolume(track);
        Xa_Play(track, 0);
        g_XaStartSnapshot = g_XaStartPos;
    } else if (g_XaStartSnapshot < (u32)g_XaCurPos) {   /* unsigned: stream has moved */
        g_XaWaitStart = 0;
        g_FlowStep = 1;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009DDA8  PracticeResult_WaitReplayEnd  Likely */
/* Checked: raw/linked 8009DDA8; instructions 8009DDA8-8009DDD0.            */
void PracticeResult_WaitReplayEnd(void)
{
    if (RAM(s32, 0x8008A350) == -1) {        /* song ended: replay again from the start */
        ((PracticeRecord *)g_PracticeRecord)->play_index = 0;
        g_FlowStep = 0;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009DDD4  PracticeResult_ResetChoice  Likely */
/* Checked: raw/linked 8009DDD4.                                            */
void PracticeResult_ResetChoice(void)
{
    g_PauseChoice = 0;                       /* cursor on RETRY */
}

/* ------------------------------------------------------------------------ */
/* 8009DDE0  PracticeResult_DrawAndInput  Likely */
/* Checked: raw/linked 8009DDE0; instructions 8009E0F8-8009E1E4 (pad masks, */
/* text shades).                                                            */
void PracticeResult_DrawAndInput(void)
{
    s8  old;
    u16 pad;
    int w, num, den;
    int shade;
    int s = g_ActiveSide;

    Font_DrawText(0x80, 0x80, 0x80, 200, 0x18, 0x13, 0, 1, Str_RESULT);
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x32, 0x11, 0, 1, Str_FINISH_COMBO);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x40, 0x12, 0, 1, g_BigMoveCount[s]);

    num = g_GoodCount[s];
    den = g_DanceRateTotal[s];                                          /* trap if 0 */
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x56, 0x11, 0, 1, Str_DANCE_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 100, 0x12, 0, 1, num * 100 / den);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 100, 0x12, 0, 1, Str_Percent);

    num = g_PerfectCount[s];
    den = g_JustCommandTotal[s];                                        /* trap if 0 */
    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x7A, 0x11, 0, 1, Str_JUST_COMMAND_RATE);
    w = Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0x88, 0x12, 0, 1, num * 100 / den);
    Font_DrawText(0x80, 0x80, 0x80, (s16)(w + 0x7A), 0x88, 0x12, 0, 1, Str_Percent);

    Font_DrawText(0x80, 0x80, 0x80, 0x78, 0x9E, 0x11, 0, 1, Str_POINTS);
    Font_DrawNumber(0x80, 0x80, 0x80, 0x78, 0xAC, 0x12, 0, 1, g_Score[s]);

    old = g_PauseChoice;
    pad = g_Pad[s * 4 + 1];                  /* newly pressed, 0x8005FD62 + side * 8 */
    if ((pad & 0xA000) != 0xA000) {          /* not left+right together */
        if (pad & 0x8000)      g_PauseChoice = 0;   /* left  -> RETRY */
        else if (pad & 0x2000) g_PauseChoice = 1;   /* right -> QUIT  */
    }
    if (old != g_PauseChoice)
        Sfx_Play(0x18, -1, -1, -1);

    shade = (g_PauseChoice == 0) ? 0x80 : 0x40;
    Font_DrawText(shade, shade, shade, 0x78, 200, 0x14, 0, 1, Str_RETRY);
    shade = (g_PauseChoice != 0) ? 0x80 : 0x40;
    Font_DrawText(shade, shade, shade, 300, 200, 0x14, 0, 1, Str_QUIT);

    if (pad & 0x840) {                       /* START or X */
        g_FlowPhase = 0;
        g_FlowStep = 0;
        g_FlowSubStep = 0;
        Frame_EndCleanup();
        if (g_PauseChoice == 0) {            /* RETRY: reload without the scene */
            Sfx_StopAll();
            Sfx_Play(0x17, -1, -1, -1);
            g_RetryRequested = 1;
            Match_ReplayReset();
        } else {                             /* QUIT: overlay mode 4 (title/options), state 6 */
            Sound_CloseBanksFrom(2);
            Sfx_Play(0x17, -1, -1, -1);
            g_UnknownE6B4 = 1;
            Sound_SetMixLevel(0, 0);
            g_GlobalState = 33;
            g_NextOverlayMode = 4;
            g_NextState = 6;
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 8009E2F0  PracticeResult_Update  Likely */
/* Checked: raw/linked 8009E2F0 (packet offsets checked against the raw     */
/* store offsets); instructions 8009E2F0-8009E3C4 (SetDrawTPage args).      */
/* g_FlowPhase 2 handler of Practice_Update: replays the recorded moves on  */
/* the active dancer under a darkening tile, with the result text on top.   */
void PracticeResult_Update(void)
{
    PracticeRecord *rec;
    u32 *mode, *tile, *ot;
    int clip = -1, idx;
    u32 param;                               /* uninitialised when clip < 0 (unused then) */
    PracticeRecordEntry *e;

    if (g_FlowStep == 0)      PracticeResult_StartReplayMusic();
    else if (g_FlowStep == 1) PracticeResult_WaitReplayEnd();

    Exe_FrameUpdateA();                      /* same pair Match_UpdateFrame runs */
    Exe_FrameUpdateB();
    PracticeResult_DrawAndInput();

    /* Fade level 0..0x40, +4 per elapsed frame. */
    g_PracticeResultFade += g_FrameStep * 4;
    if (g_PracticeResultFade > 0x40) g_PracticeResultFade = 0x40;

    mode = (u32 *)g_PrimNext;                /* 2-word draw-mode packet */
    tile = mode + 2;                         /* 4-word TILE */
    g_PrimNext = mode + 6;
    SetDrawTPage(mode, 1, 1, 0x40 /* tpage: semi-trans mode 2 (subtract) */);
    SetTile(tile);
    SetSemiTrans(tile, 1);
    /* TILE: r = g = b = fade level, x0 = 0, y0 = 0, w = 0x200, h = 0xF0 */
    ((u8 *)tile)[4] = ((u8 *)tile)[5] = ((u8 *)tile)[6] = (u8)g_PracticeResultFade;
    ((s16 *)tile)[4] = 0;     ((s16 *)tile)[5] = 0;
    ((s16 *)tile)[6] = 0x200; ((s16 *)tile)[7] = 0xF0;
    ot = (u32 *)g_OrderingTableTop;          /* add tile, then mode (mode drawn first) */
    *tile = (*tile & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot   = (*ot & 0xFF000000) | ((u32)tile & 0xFFFFFF);
    *mode = (*mode & 0xFF000000) | ((u32)tile & 0xFFFFFF);
    *ot   = (*ot & 0xFF000000) | ((u32)mode & 0xFFFFFF);

    if (g_FlowStep == 1) {                   /* replaying */
        rec = (PracticeRecord *)g_PracticeRecord;
        idx = rec->play_index;
        if (idx < rec->count) {
            e = &rec->entry[idx];
            if (e->time <= g_XaClock) {      /* u16 time, zero-extended */
                clip  = e->clip_id;
                param = e->clip_param;
                rec->play_index = idx + 1;
            }
        }
    }
    if (clip < 0)
        Actor_RequestClip(&g_SideAnimCtrl[g_ActiveSide * 0x98], 0, 0, 0x1000, 0);
    else
        Actor_RequestClip(&g_SideAnimCtrl[g_ActiveSide * 0x98], 1, clip, 0x1000, param);
}

/* ------------------------------------------------------------------------ */
/* 8009E568  Practice_ExitToMenu  Likely */
/* Checked: raw/linked 8009E568. g_FlowPhase 3 handler; no store of 3 to    */
/* g_FlowPhase (0x8005E7B8) was found in the Game Flow pseudocode.          */
void Practice_ExitToMenu(void)
{
    Frame_EndCleanup();
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;
    g_GlobalState = 33;
    g_NextOverlayMode = 4;
    g_NextState = 6;
}

/* ------------------------------------------------------------------------ */
/* 8009E5D0  Practice_Update  Likely */
/* Checked: raw/linked 8009E5D0; instructions 8009E5D0-8009E8A8 (recording, */
/* announcer thresholds 15000/21000 >> 8).                                  */
/* State 23 (table 0x8004F778).                                             */
void Practice_Update(void)
{
    int s, n;
    PracticeRecord *rec;
    PracticeRecordEntry *e;
    u16 voice;

    Xa_Update(g_XaWaitStart);
    Sound_UpdateVoiceSlots();
    Frame_Begin();
    LoopSfx_UpdateFade();
    switch (g_FlowPhase) {
    case 1:
        Match_UpdateFrame();
        if (!g_MatchMusicStarted) return;
        if (!g_PauseActive)
            Practice_DrawHud();
        Pause_CheckOpen();

        /* Record the clip the active dancer started this frame while the song plays. */
        s = g_ActiveSide;
        rec = (PracticeRecord *)g_PracticeRecord;
        if (g_XaWaitStart == 0 && g_SideAnim[s].cur_clip >= 0) {
            n = rec->count;                  /* no bound check (256 entries fit before +0x800) */
            e = &rec->entry[n];
            e->time       = (u16)g_XaClock;
            e->clip_id    = g_SideAnim[s].cur_clip;
            e->clip_param = g_SideAnim[s].clip_param;
            rec->count = n + 1;
        }

        /* One announcer comment from match step 4 on, by score. */
        if (g_PracticeCommentPlayed == 0 && g_FlowStep > 3) {
            voice = 0x4C01;                                  /* below 58.6 x beats */
            if (g_Score[s] >= g_ChartScoringBeats * 15000 / 256) {
                voice = 0x4C00;                              /* below 82.0 x beats */
                if (g_Score[s] >= g_ChartScoringBeats * 21000 / 256)
                    voice = 0x4C02;
            }
            Sfx_PlayInSlot(0xE, voice, -1, -1, -1);
            g_PracticeCommentPlayed = 1;
        }

        if (!g_PauseActive && g_MatchFinished) {   /* song over -> results */
            rec->play_index = 0;
            PracticeResult_ResetChoice();
            g_FlowPhase = 2;
            g_FlowStep = 0;
            g_PracticeResultFade = 0;
        }
        break;
    case 0:
        Practice_LoadScene();
        break;
    case 2:
        PracticeResult_Update();
        break;
    case 3:
        Practice_ExitToMenu();
        break;
    }
}

/* ------------------------------------------------------------------------ */
/* 8009E8AC  Practice_Init  Likely */
/* Checked: raw/linked 8009E8AC; instructions 8009E8AC-8009E91C.            */
/* State 22 (table 0x8004F778).                                             */
void Practice_Init(void)
{
    g_GameType = 3;
    g_UnknownE6CC = 0;
    Sound_SetReverb(3, 0x7F, 0x7F);
    g_XaWaitStart = 0;
    g_MatchMusicStarted = 0;
    g_RetryRequested = 0;
    g_PracticeCommentPlayed = 0;             /* announcer comment not yet played */
    g_FlowPhase = 0;
    g_FlowStep = 0;
    g_GlobalState = 23;
}
