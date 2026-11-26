/*
 * beat_engine_retail.c -- how Game Flow starts the song, turns g_XaClock into beats and bars, opens and closes
 * judgement, and what pause, Retry, CONTINUE, song end, Fever and the Practice replay do to all of it.
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only (static; nothing observed at run time):
 *   BUST2.BIN sha256 e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5
 *   entry 4 (Game Flow) DBI_ sha256 2eef43bbc8144db2db8afac7280aeedf777f872d1e7544eb9ad5d10cbe2f13da,
 *     installed body (12-byte header stripped, 0xF73B bytes at 8008F6C0) sha256
 *     31cc154083a65698beea50d2ac790dcb9aecf9a3f75d3052aa9ea26efdc70650
 *   SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab
 * Listings: notes/vanilla_beatclock_20261125/static/e4_*.lst. Exe side (clock source, XA player):
 * decomp/main_executable/readable/xa_beatclock_retail.c. Lifecycle around it (scene loads, Retry reload rules):
 * decomp/game_flow/readable/match_lifecycle_retail.c. The whole Match_UpdateFrame body (CE bytes, no CE site in
 * it) is in readable/game_flow/match_update_frame.c; this file only writes out the clock/beat/judge spine, from
 * the retail listing. Documentation only, not built.
 *
 * Names: existing annotation names are reused; new ones are proposed in
 * notes/vanilla_beatclock_20261125/annotations_proposed.json with Confirmed/Likely/Unknown.
 */

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* ---- exe globals (see xa_beatclock_retail.c) ---- */
extern s32 g_XaClock;            /* 8008A354 vertical blanks since the last zeroing (VSync interrupt 8001ED48) */
extern s16 g_XaTrackPlaying;     /* 8008A350 */
extern u32 g_XaStartPos;         /* 8008A358 */
extern u32 g_XaCurPos;           /* 8008A34C */
extern u8  g_SceneStageId;       /* 8008A308: = g_StageId (1P 80096578, VS 80099CA0); Practice remaps >= 12 */
extern s32 g_VSyncInterval;      /* 8005E6CC Likely: VSync(n) argument in Game_Main 8001EA30 */
extern s32 g_FrameStep;          /* 8006EE8C vertical blanks the last game frame took */

/* ---- Game Flow / match globals (exe BSS) ---- */
extern s32 g_FlowPhase, g_FlowStep, g_FlowSubStep;   /* 8005E7B8 / 8005E7BC / 8005E7C0 */
extern s16 g_GameType;           /* 8005E6A4: 0 attract demo, 1 1P, 2 VS, 3 Practice (Likely) */
extern s8  g_ActiveSide;         /* 8005FBB8 */
extern s32 g_XaWaitStart;        /* 8005F7C4 Confirmed role: 1 = song requested, CD movement not yet seen.
                                  * Passed to Xa_Update (poll position) and blocks g_BeatIndex (8009A2A8) */
extern u8  g_MatchMusicStarted;  /* 8005F7C8 */
extern u32 g_XaStartSnapshot;    /* 8005F7D4: g_XaStartPos copied right after Xa_Play */
extern s16 g_BeatIndex;          /* 8005F7C0: beats whose time has passed (0..total+1) */
extern s16 g_QueuedBeatSound;    /* 8005F7C2 */
extern s16 g_BarJudgeOffset;     /* 8005F7CA */
extern s16 g_ChartScoringBeats;  /* 8005F7D8 */
extern s16 g_BeatTimes[0x1B0];   /* 8005F7E0: tick of each beat */
extern u8  g_BeatTick, g_BeatAheadTick, g_JudgeTick, g_BarTick;   /* 8005FB40 / 8005FBF6 / 8005FBC8 / 8005FBC9 */
extern s16 g_ChartDuration;      /* 8005FB44 */
extern s16 g_SectionBeatsLeft;   /* 8005FB48 */
extern u8  g_SectionTurn;        /* 8005FB4A */
extern s8  g_JudgeWindowPerfect; /* 8005FB4B */
extern s16 g_FramesSinceBar;     /* 8005FB54 */
extern s16 g_ChartFirstBeatFrame;/* 8005FB5A */
extern s16 g_FramesSinceBeat;    /* 8005FB5E */
extern s16 g_BarBeat;            /* 8005FB74 */
extern u16 *g_ChartCursor;       /* 8005FBAC */
extern s32 g_BeatPosition;       /* 8005FBB4: 8.8 fixed beat counter of the early beat (8009AB30) */
extern u16 *g_ChartSections;     /* 8005FBC0: [-1] intro beats, [-2] total beats (header words h3/h2) */
extern s16 g_ChartIntroBeats;    /* 8005FBCC */
extern s16 g_BeatAheadIndex;     /* 8005FBDA: beats whose time - 4 ticks has passed */
extern s8  g_JudgeWindowGood;    /* 8005FBF1 */
extern u8  g_BarJudged;          /* 8005FC01 */
extern u8  g_MatchFinished;      /* 8005FC02: set when the song has stopped (80098F28) */
extern s16 g_BarFrames;          /* 8005FC04 */
extern u8  g_PauseActive;        /* 8005FC07 */
extern s8  g_PauseChoice;        /* 8005FC08 */
extern u16 g_BarStartFrame;      /* 8005FC0E */
extern s16 g_FramesSinceAheadBeat;/* 8005FC7E */
extern s8  g_RetryRequested;     /* 8005FC92 */
extern s16 g_ChartTotalBeats;    /* 8005FCA2 */
extern s8  g_ChallengerFlag;     /* 8005FB71 */
extern u8  g_FeverMode;          /* 8005FBB0 */
extern u8  g_FeverStarted;       /* 8005FC81 */
extern void *g_ChartTable[13];   /* 8004F280: [kind] -> header {h0 first-beat tick, h1 duration, h2 beats,
                                  * h3 intro beats} + section words; 0..11 point into the stage overlay,
                                  * [12] = 8004F274 (exe) is the Fever chart */
extern u8 *g_StageObject;        /* 8008A2C8: byte 0 = stage kind */
extern u8  g_SideAnim[2][0x24];  /* 8005E2E8: per side, +0 window start tick, +4 last read tick, +0x1A move
                                  * request this frame (-1 none), +0x1C its argument (Likely) */
extern u8 *g_PracticeRecord;     /* 801CC500: 8-byte entries {u16 tick, s16 move, u32 arg}, count +0x800,
                                  * replay cursor +0x804 */

/* ============================================================================================================
 * 1. SONG START -- step 0 of the match step machine (Match_UpdateFrame 8009A0E4 -> 80098740).
 * Preconditions set by every prepare path (1P Match_Prepare step 0, VS VsMatch_LoadScene step 0, Practice
 * Practice_LoadScene step 0): Xa_Stop() (8009649C / 80099BC8 / 8009D890) and g_XaWaitStart = 1
 * (800964B4 / 80099BE0 / 8009D8A8). Step 3 of each prepare path sets g_MatchMusicStarted = 0 and
 * g_VSyncInterval = 0 (800965A8/800965B0, 80099CD0/80099CD8, 8009D9E8/8009D9F0) and runs Chart_Load.
 *
 * 80098740 Match_StartMusic, Confirmed. */
void Match_StartMusic(void)
{
    g_FlowSubStep += g_FrameStep;                         /* 80098748..80098760 */
    if (g_FlowSubStep >= 0x78 && !g_MatchMusicStarted) {  /* 80098764..8009877C: 2 s fallback */
        g_MatchMusicStarted = 1;                          /* 80098784: lets the match frame draw ...        */
        g_VSyncInterval = 2;                              /* 80098790: ... but step and clock stay held      */
    }
    g_XaClock = 0;                                        /* 800987A0: EVERY call while in step 0             */
    if (g_XaTrackPlaying == -1) {                         /* 80098798..800987A8 */
        int track = g_SceneStageId;                       /* 800987B4: song = scene stage id */
        Xa_ApplyTrackVolume(track);                       /* 800987B8 */
        Xa_Play(track, 0);                                /* 800987C4: no loop -> Xa_Update stops it at length */
        g_XaStartSnapshot = g_XaStartPos;                 /* 800987D0..800987DC */
    } else if (g_XaStartSnapshot < g_XaCurPos) {          /* 800987E4..800987F4: unsigned BCD compare; g_XaCurPos
                                                           * is refreshed by Xa_Update(1) -> CdlGetlocL      */
        g_XaWaitStart = 0;                                /* 80098800: stop polling, unblock g_BeatIndex      */
        g_MatchMusicStarted = 1;                          /* 8009880C */
        g_FlowStep = 1;                                   /* 80098818 */
        g_VSyncInterval = 2;                              /* 80098820 */
    }
}
/* So tick 0 of the beat clock = the game frame in which Match_StartMusic first sees the CD position past the
 * file start (the clock was zeroed earlier in that same call). From then on the clock is open-loop: nothing
 * compares it with the CD again until the song is stopped by length (Xa_Update 80035AF8). (Confirmed) */

/* Match_UpdateFrame 8009A058 head, Confirmed (8009A058..8009A188):
 *   if (g_PauseActive) { Exe_FrameUpdateA(); Exe_FrameUpdateB(); Pause_UpdateMenu(); return; }  8009A088..8009A0A8
 *   switch (g_FlowStep) via table 8008F7D4:                                                    8009A0B4..8009A0DC
 *     0 Match_StartMusic 80098740, then `if (!g_MatchMusicStarted) return;` (8009A0F8: nothing drawn)
 *     1 Match_WaitIntroTime 80098834   2 Match_WaitBeatIndex 80098864   3 Match_WaitBeatPassed 80098894
 *     4 MatchEnd_DecideWinner 800988CC 5 MatchEnd_WaitIdleAndBranch 80098F04
 *     6 FeverTime_Begin 8009901C       7 FeverTime_Update 80099190     8 (nothing; CONTINUE runs in Match_Update)
 *     9 Match_SetExitPhase 80099270 (g_FlowPhase = 2)
 *   The step handler runs BEFORE the beat code below, in the same frame. */

/* 80098834 Match_WaitIntroTime (step 1), Confirmed */
void Match_WaitIntroTime(void)  { if (g_XaClock >= g_ChartFirstBeatFrame) g_FlowStep = 2; }   /* 8009883C..80098858 */
/* 80098864 Match_WaitBeatIndex (step 2), Confirmed */
void Match_WaitBeatIndex(void)  { if (g_BeatAheadIndex >= g_ChartIntroBeats) g_FlowStep = 3; } /* 8009886C..80098888 */
/* 80098894 Match_WaitBeatPassed (step 3), Confirmed */
void Match_WaitBeatPassed(void)
{
    if (g_ChartTotalBeats < g_BeatIndex) { g_FlowSubStep = 0; g_FlowStep = 4; }   /* 8009889C..800988C0 */
}

/* ============================================================================================================
 * 2. CHART -> BEAT TIMES. 8009999C Chart_Load(kind), Confirmed. Callers: Match_Prepare step 3 (80096604, kind =
 * stage object byte 0), VS step 3 (80099D2C), Practice step 3 (8009DA70), FeverTime_Begin (80099150, kind 12),
 * attract demo exe 8001E360. */
void Chart_Load(int kind)
{
    s16 *h = g_ChartTable[kind];                          /* 800999B0..800999C0 */
    int i, acc;
    g_ChartCursor = g_ChartSections = (u16 *)(h + 4);     /* 800999DC..800999E8 */
    g_ChartFirstBeatFrame = h[0];                         /* 80099A10 */
    g_ChartTotalBeats = h[2];                             /* 80099A1C */
    g_ChartDuration = h[1];                               /* 80099A24 */
    g_ChartScoringBeats = h[2] - h[3];                    /* 80099A20/80099A2C */
    g_ChartIntroBeats = h[3];                             /* 80099A30 */
    acc = h[2] / 2;                                       /* 800999F8..80099A08: signed halving */
    for (i = 0; i < 0x1B0; i++, acc += h[1])              /* 80099A34..80099A60 */
        g_BeatTimes[i] = h[0] + acc / h[2];               /* = h0 + round(i * duration / beats), in ticks */
    g_BarStartFrame = 0; g_BarBeat = 0; g_FramesSinceBar = 0;          /* 80099A6C..80099A7C */
    g_BeatIndex = 0; g_BeatAheadIndex = 0; g_BeatPosition = 0;         /* 80099A84..80099A94 */
    *(u8 *)0x8005FBA0 = 0; g_BarJudged = 0;                            /* 80099A9C/80099AA4 */
    g_SectionBeatsLeft = 0; g_SectionTurn = 0;                         /* 80099AAC/80099AB4 */
    *(u8 *)0x8005FC0D = 0; *(u8 *)0x8005FC0A = 0; *(u8 *)0x8005FBDE = 0; *(u8 *)0x8005FB5C = 0;
    g_JudgeWindowPerfect = 1;                                          /* 80099ADC */
    g_JudgeWindowGood = 5;                                             /* 80099AEC */
    *(u8 *)0x8005FBF5 = 5;                                             /* 80099AF4 (Unknown) */
    g_BarFrames = g_BeatTimes[4] - g_BeatTimes[0];                     /* 80099AF8..80099B10 */
    g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];                /* 80099B0C/80099B1C */
    TimingGauge_BuildTimes();                                          /* 80099B18 (80097C40) */
    TimingGauge_ScaleToPixels(0xB6);                                   /* 80099B20 (80097C98) */
    g_BeatTick = g_BeatAheadTick = g_JudgeTick = g_BarTick = 0;        /* 80099B34..80099B4C */
    *(u8 *)0x8005FC06 = 0;                                             /* 80099B50 */
}
/* Example (xa_chart_facts.log): Shorty, kind 5, chart 801E3EF0: h = {482, 9093, 304, 16}; 29.91 ticks/beat
 * (120.4 BPM at 60 ticks/s); BeatTimes[0..3] = 482, 512, 542, 572; BeatTimes[304] = 9575. Fever chart
 * (8004F274): {98, 778, 32, 0}, 24.31 ticks/beat. */

/* ============================================================================================================
 * 3. BEAT ADVANCE AND JUDGEMENT -- Match_UpdateFrame after the step handler (retail 8009A188..8009AF08).
 * Written as one excerpt; labels are comments. Confirmed unless marked. */
void Match_UpdateFrame_BeatSpine(void)
{
    int old, s1, humanP1, humanP2;

    /* 8009A1A8..8009A1C4: per-frame pulses cleared */
    g_BeatTick = g_BeatAheadTick = g_JudgeTick = g_BarTick = 0;
    *(u8 *)0x8005FC90 = *(u8 *)0x8005FC91 = 0;
    *(s16 *)&g_SideAnim[0][0x1A] = *(s16 *)&g_SideAnim[1][0x1A] = -1;
    /* 8009A1C8..8009A230: bonus-bar latch (8005FB52/8005FBC5/8005FBF4 -> 8005FBDC/DD = 8), not clock related */

    if (g_ChartTotalBeats < g_BeatIndex) goto no_beats;                         /* 8009A238..8009A248 */
    if (!((u32)(g_FlowStep - 2) < 2 || g_FlowStep == 7)) goto no_beats;          /* 8009A254..8009A270 */

    /* -- on-time beat (8009A27C..8009A340) -- */
    if (g_XaClock >= g_BeatTimes[g_BeatIndex] && g_XaWaitStart == 0) {          /* 8009A28C..8009A2B0 */
        old = g_BeatIndex++;                                                     /* 8009A2B8..8009A2C0 */
        g_BeatTick = 1;                                                          /* 8009A2DC */
        if ((old & 3) == 0) {                                                    /* 8009A2D0..8009A2D8: bar start */
            g_BarTick = 1;                                                       /* 8009A2E8 */
            g_BarBeat = old;                                                     /* 8009A2F8 */
            g_BarJudged = 0;                                                     /* 8009A308: JUDGEMENT RE-ARMED */
            g_BarStartFrame = g_BeatTimes[old];                                  /* 8009A314..8009A324 */
            g_BarFrames = g_BeatTimes[old + 4] - g_BeatTimes[old];               /* 8009A2EC..8009A330 */
            g_BarJudgeOffset = g_BeatTimes[old + 3] - g_BeatTimes[old];          /* 8009A318..8009A340 */
            TimingGauge_BuildTimes();                                            /* 8009A33C */
        }
    }
    /* -- early beat, 4 ticks ahead (8009A344..8009AA40): NOT gated by g_XaWaitStart -- */
    if (g_XaClock + 4 >= g_BeatTimes[g_BeatAheadIndex]) {                       /* 8009A354..8009A378 */
        g_BeatAheadIndex++; g_BeatAheadTick = 1;                                 /* 8009A380..8009A394 */
        if (--g_SectionBeatsLeft <= 0) {                                         /* 8009A390..8009A3A4 */
            /* 8009A3AC..8009A72C: read the next section word at g_ChartCursor (low byte beats, high byte
             * type -> g_SectionTurn; next word -> 8005FC0A/8005FC0D); a negative word ends the chart (type 0).
             * 8009A72C..8009AA40: per-section side effects (Command_SelectNext 80099280, Hiro voices 80097B14,
             * loop SFX fades 800977B4/800977F4, solo counters). Not expanded here. */
        }
    }
    /* -- derived counters (8009AA44..8009AB30) -- */
    if (g_BeatIndex > 0) {
        g_FramesSinceBeat = g_XaClock - g_BeatTimes[g_BeatIndex - 1];            /* 8009AA6C..8009AA98 */
        g_FramesSinceBar = g_XaClock - g_BarStartFrame;                          /* 8009AA8C..8009AAAC */
        g_FramesSinceAheadBeat = g_XaClock - (g_BeatTimes[g_BeatAheadIndex - 1] - 4);   /* 8009AA74..8009AAB4 */
    } else {
        g_FramesSinceBeat = g_XaClock; g_FramesSinceAheadBeat = g_XaClock + 4;   /* 8009AAB8..8009AACC */
    }
    g_BeatPosition = (g_BeatAheadIndex << 8) + (g_FramesSinceAheadBeat << 8)
                   / (g_BeatTimes[g_BeatAheadIndex] - g_BeatTimes[g_BeatAheadIndex - 1]);   /* 8009AAD0..8009AB30
                     (with g_BeatAheadIndex == 0 it reads the halfword below the table, 8005F7DE: Unknown effect) */

    if (g_FlowStep == 7) goto after_judge;                                       /* 8009AB28..8009AB38: Fever:
                                                                                  * beats advance, no pad judge */
    /* -- pad reading (8009AB40..8009AD2C) -- */
    humanP1 = humanP2 = 0;                                                       /* Likely meaning of s2/s3 */
    if (g_GameType != 0) {                                                       /* 8009AB48..8009AB50 */
        humanP1 = (g_GameType == 2) || (g_ActiveSide == 0);                      /* 8009AB58..8009AB74 */
        humanP2 = (g_GameType == 2) || (g_ActiveSide != 0);                      /* 8009AB7C..8009ABA0 */
    }
    /* window end for this bar: side 0's window-start tick decides whether the current or the next bar is read */
    s1 = (g_BeatTimes[g_BarBeat + 3] < *(s32 *)&g_SideAnim[0][0])               /* 8009ABB4..8009ABD4 (side 0) */
       ? g_BeatTimes[g_BarBeat + 7] - g_JudgeWindowGood                           /* 8009ABD8..8009ABF4 */
       : g_BeatTimes[g_BarBeat + 3] - g_JudgeWindowGood;                          /* 8009ABF8..8009AC04 */
    if (*(s32 *)&g_SideAnim[humanP2][4] < s1 && g_XaClock >= s1) {               /* 8009AC08..8009AC40 (index
                                                                                  * t0 = humanP2) */
        g_SideAnim[0][0x11] = g_SideAnim[0][0x10];                               /* 8009AC48/8009AC50 */
        g_SideAnim[1][0x11] = g_SideAnim[1][0x10];                               /* 8009AC4C/8009AC54 (Unknown role) */
    }
    if (humanP1) PadJudge_ReadBar(0, *(u16 *)0x8005FC1A, s1);                    /* 8009AC6C */
    else         Cpu_AdvanceCommandInput((void *)0x8005FC18, &g_SideAnim[0]);    /* 8009AC88 */
    if (humanP2) PadJudge_ReadBar(1, *(u16 *)0x8005FC4C, s1);                    /* 8009ACA4 */
    else         Cpu_AdvanceCommandInput((void *)0x8005FC4A, &g_SideAnim[1]);    /* 8009ACC0 */
    /* 8009ACCC..8009AD2C: per side, timers 8005FC18+0x1E/+0x24 (+0x32*side) -= g_FrameStep, floored at 0 */

    /* -- bar judgement (8009AD30..8009AF08) -- */
    if (g_FlowStep < 4 && !g_BarJudged                                           /* 8009AD34..8009AD50 */
        && g_XaClock >= g_BeatTimes[g_BarBeat + 3] + g_JudgeWindowGood) {        /* 8009AD5C..8009AD8C */
        if (humanP1) PadJudge_FinishBar(0, *(u16 *)0x8005FC1A);                  /* 8009ADA4 */
        if (humanP2) PadJudge_FinishBar(1, *(u16 *)0x8005FC4C);                  /* 8009ADBC */
        /* 8009ADC4..8009AEE0: per side, latch +0x2C/+0x26 results into stack flags */
        g_BarJudged = 1;                                                         /* 8009AF04 */
        g_JudgeTick = 1;                                                         /* 8009AF08 */
        /* 8009AF0C..8009C5F4: per-side result processing, scoring and CPU outcomes (Practice skips the
         * inactive side, 8009AF10..8009AF2C); depends on g_SectionTurn (8009B1F0, 8009B498, 8009B4F8). */
    }
    goto after_judge;

no_beats:                                                                        /* 8009C5FC..8009C694 */
    g_FramesSinceBeat = 0; g_FramesSinceAheadBeat = 0;                           /* 8009C614/8009C61C */
    g_SectionTurn = 0; *(u8 *)0x8005FBDE = 0; *(u8 *)0x8005FB5C = 0;             /* 8009C624..8009C634 */
    *(u8 *)0x8005FC0D = 0; *(u8 *)0x8005FC0A = 0;                                /* 8009C63C/8009C640 */
    /* side timers decremented as above (8009C644..8009C694) */
after_judge:
    ;   /* 8009C698..: HUD command rows, READY/GO (8009C91C: frames to BeatTimes[g_ChartSections[-1]]),
         * step-4 inline (8009CD7C), step-7 inline (8009CF20), dancers, Sfx_PlayQueuedOnBeat 8009D518. */
}
/* Where judgement is active (Confirmed): only on the beat path, so g_FlowStep in {2, 3} (step 7 skips the pad
 * section at 8009AB38) and g_BeatIndex <= g_ChartTotalBeats; and the bar test itself needs g_FlowStep < 4. The
 * first bar opens on the frame step 2 begins (the step handler moves 1 -> 2 when g_XaClock >= h0 = BeatTimes[0],
 * then the beat code in the same frame takes beat 0 and sets g_BarJudged = 0 at 8009A308). The first
 * PadJudge_FinishBar call is at 8009ADA4 on the first frame with g_XaClock >= BeatTimes[3] + 5.
 * The bar that opens at BeatTimes[total] (old index = total, a multiple of 4 for 4/4 charts) is never judged:
 * the next frame Match_WaitBeatPassed moves to step 4 and the beat path is skipped from then on (Likely, from
 * ordering; RUNTIME_CHECKS B6). */

/* ============================================================================================================
 * 4. PAUSE (there is no resume). */
/* 8009747C Pause_CheckOpen, Confirmed. Callers: GameFlow_Update 80097220 (only g_FlowStep < 4 and
 * !g_ChallengerFlag, 800971FC..80097218), VsMatch_Update 8009D718 (music started and g_FlowStep < 4),
 * Practice_Update 8009E69C (music started; NO step limit). */
void Pause_CheckOpen(void)
{
    u32 pressed; int ok;
    if (g_PauseActive) return;                                                   /* 80097488..80097490 */
    ok = Pad_ReadPressedCheckConnected(&pressed);                                /* 80097498: 1 = pad(s) fine */
    if (!(pressed & 0x800) && ok == 1) return;                                   /* 800974A8..800974B8: START or
                                                                                  * a lost/invalid pad opens it */
    Xa_RequestFade(0x3C);                                                        /* 800974C0: 60 Xa_Update calls */
    Sfx_StopAll();                                                               /* 800974C8 */
    Sfx_Play(0x10B, -1, -1, -1);                                                 /* 800974DC */
    g_BeatTick = g_BeatAheadTick = g_JudgeTick = g_BarTick = 0;                  /* 800974EC..80097504 */
    g_FlowSubStep = 0;                                                           /* 8009750C: menu timer */
    g_PauseActive = 1;                                                           /* 80097514 */
    g_PauseChoice = 0;                                                           /* 80097518 */
}
/* While g_PauseActive: Match_UpdateFrame returns right after Pause_UpdateMenu (8009A0A8), so the step handler,
 * g_BeatIndex/g_BeatAheadIndex, bar and judge state are frozen. g_XaClock is NOT frozen: the VSync interrupt keeps
 * adding 1; after 60 game frames the fade ends in Xa_StopNow (CdlPause, g_XaTrackPlaying = -1, g_XaClock = 0) and
 * the clock then counts up again from 0. Nothing reads it until the next song start zeroes it again.
 *
 * 8009752C Pause_UpdateMenu, Confirmed: Up (0x1000) -> choice 0, Down (0x4000) -> 1 (80097570..80097598); Cross
 * or Start (0x840, 800975D4) confirms; no other button is read, so the menu has only RETRY and QUIT.
 *   RETRY (choice 0): Frame_EndCleanup 800975E0; Sfx_StopAll; Sfx_Play(0x17); g_RetryRequested = 1 (80097620);
 *         Match_ReplayReset 8009761C (exe 80031E70: dancers + stage init again; 8005E6CC = 0 at 8003226C,
 *         g_MatchMusicStarted = 0 at 80032270).
 *   QUIT  (choice 1): sound bank close, Sfx 0x17, 8005E6B4 = 1, state 33 / mode 4 / next 6 (Xa_Stop in 8002A7A0).
 *   both: g_FlowPhase = g_FlowStep = g_FlowSubStep = 0 (8009768C..80097694). g_PauseActive stays 1 until
 *         Match_ResetState (800997E0) in prepare step 3. */

/* ============================================================================================================
 * 5. RETRY / CONTINUE = prepare step 0 -> 3 with everything loaded (match_lifecycle_retail.c). Beat-clock part:
 *   head    (80096318: g_FlowSubStep == 0) the route head 80096320..80096444 runs again, then g_FlowSubStep = 1;
 *           it never writes g_SceneStageId 8008A308, which only step 1 (skipped on Retry) sets -> same song.
 *   step 0  (1P 80096494..800964C0): Hud_ResetMatchState; Xa_Stop (clock 0, track -1, flags 0 = any pending fade
 *           cancelled, start/cur pos -1, CD muted+paused); g_XaWaitStart = 1; g_RetryRequested -> g_FlowStep = 3.
 *   step 3  (8009659C..80096680): 8008EE78 = 0; g_MatchMusicStarted = 0; g_VSyncInterval = 0; Camera_InitMatch;
 *           actor records; Chart_Load(kind) (section 2: every beat/bar/judge variable reset, windows 1/5);
 *           g_SideAnim +0x18/+0x3C = 0x6A, +0x1C/+0x40 = 0xF8000000, +0x20/+0x44 = 0; Match_ResetState (below);
 *           stage sound bank; LoopSfx_StartPair; g_RetryRequested = 0; 8005FC0C = -1; g_FlowPhase = 1,
 *           g_FlowStep = 0, g_FlowSubStep = 0.
 *   then section 1 again: same track (g_SceneStageId unchanged) restarted from the file start.
 * 80099748 Match_ResetState, Confirmed writes: 8005FC80 = 0, g_FeverMode = 0, g_PauseActive = 0 (800997E0),
 *   g_QueuedBeatSound = -1 (800997E8), 8005FB53 = 0, 8005FBCA = 0, g_FeverStarted = 0, g_MatchFinished = 0
 *   (8009980C), 8005FB52 = 0; per side: g_Score 8005FBE8[k] = 0, 8005FBDC[k], 8005FB42[k], 8005FBC6[k],
 *   8005FC12[k], 8005FBD0[k], 8005FC98[k], 8005FB98[k], 8005FC88[k], 8005FBF8[k] = 0, side record 8005FC18 +
 *   0x32*k reset (+0 = -1, +0x1B = 2, +0x2F = -1, rest 0); g_MatchWinner 8005FB89 = 0; Command_SelectNext
 *   (80099958); PadJudge_ResetSides (80099960); g_SideAnim[k] +0x0A = -1 (8009998C/80099990).
 * CONTINUE after a 1P loss (Match_Update step 8): START -> g_RetryRequested = 1, g_FlowPhase = 2 (80096768,
 *   80096774) -> GameFlow_FinishMatch: Sfx_StopAll, Match_ReplayReset (80096D68/80096D70) -> same as above. */

/* ============================================================================================================
 * 6. SONG END. Trigger: g_XaClock >= BeatTimes[total] -> g_BeatIndex = total + 1; next frame step 3 -> 4
 * (800988B8/800988C0) and the beat path is skipped (8009A248). The XA keeps playing the outro until Xa_Update's
 * length test (g_XaClock / 60 >= g_XaTrackSeconds[track]) calls Xa_StopNow.
 *   step 4 MatchEnd_DecideWinner 800988CC: sub-steps 0..5 (table 8008F7A4); g_MatchWinner from g_Score
 *          (80098A00..80098A2C: equal 3, P1 higher 1, else 2) once both dancers report idle (80027A80).
 *          Match_UpdateFrame moves to step 5 at 8009CF10 (sub-step >= 6) or 8009CE58 (Practice).
 *   step 5 MatchEnd_WaitIdleAndBranch 80098F04: waits g_XaTrackPlaying == -1 (80098F18), then
 *          g_MatchFinished = 1 (80098F28); then dancers idle, SFX slots 14/17/18 free, 8005E520 == 0; then
 *          g_FeverMode -> step 6 (80098FB4..80098FBC) else LoopSfx_FadeDown(0x32, 7) and 1P loss -> step 8,
 *          otherwise step 9 (80099000/80099004).
 * 8009901C FeverTime_Begin (step 6), XA part Confirmed:
 *   sub 0 (no track playing): winner setup 800313EC(0); sub 1: when 800313EC(1) == 0 -> Xa_ApplyTrackVolume(28),
 *   Xa_Play(28, 0) (BUST2_04.XA channel 4, 43 s), g_XaWaitStart = 1, snapshot (800990E8..8009911C);
 *   sub 2: g_XaClock = 0 every frame (80099130) until snapshot < g_XaCurPos, then g_XaWaitStart = 0,
 *   g_QueuedBeatSound = -1, Chart_Load(12), g_FeverStarted = 1, sub 0, step 7, LoopSfx_FadeDown(0x32, 0x14).
 * 80099190 FeverTime_Update (step 7): sub 0 waits g_XaClock >= g_ChartFirstBeatFrame (80099204..80099218);
 *   sub 4: Xa_RequestFade(0x50), LoopSfx_FadeSwell; sub 5: when g_XaTrackPlaying == -1 -> step 9. */

/* ============================================================================================================
 * 7. PRACTICE: record during the dance, replay on the result screen (no beat engine, no judgement). */
/* Practice_Update 8009E5D0 phase 1, recording part, Confirmed (8009E6A4..8009E754): */
void Practice_RecordFrame(void)
{
    int side = g_ActiveSide;
    if (g_XaWaitStart != 0) return;                                              /* 8009E6A4..8009E6AC */
    if (*(s16 *)&g_SideAnim[side][0x1A] < 0) return;                             /* 8009E6D4..8009E6DC */
    {
        u8 *e = g_PracticeRecord + 8 * *(s32 *)(g_PracticeRecord + 0x800);
        *(u16 *)(e + 0) = (u16)g_XaClock;                                        /* 8009E6F0..8009E6FC */
        *(s16 *)(e + 2) = *(s16 *)&g_SideAnim[side][0x1A];                       /* 8009E718..8009E720 */
        *(u32 *)(e + 4) = *(u32 *)&g_SideAnim[side][0x1C];                       /* 8009E73C..8009E744 */
        (*(s32 *)(g_PracticeRecord + 0x800))++;                                  /* 8009E748..8009E754 */
    }
}
/* Practice_Update then: g_FlowStep >= 4 -> one comment voice (8009E76C..8009E830); if !g_PauseActive and
 * g_MatchFinished: replay cursor +0x804 = 0, PracticeResult_ResetChoice, g_FlowPhase = 2, g_FlowStep = 0,
 * 801CC504 = 0 (8009E844..8009E878). The record count +0x800 is cleared only in Practice_LoadScene step 3
 * (8009DA1C) -- i.e. on entry and on every Practice RETRY. */

/* 8009DD08 PracticeResult_StartReplayMusic (phase 2 step 0), Confirmed */
void PracticeResult_StartReplayMusic(void)
{
    g_XaClock = 0;                                                               /* 8009DD18: every call */
    if (g_XaTrackPlaying == -1) {                                                /* 8009DD10..8009DD24 */
        int track = g_SceneStageId;                                              /* 8009DD34 */
        g_XaWaitStart = 1;                                                       /* 8009DD3C */
        Xa_ApplyTrackVolume(track);                                              /* 8009DD40 */
        Xa_Play(track, 0);                                                       /* 8009DD4C */
        g_XaStartSnapshot = g_XaStartPos;                                        /* 8009DD58..8009DD64 */
    } else if (g_XaStartSnapshot < g_XaCurPos) {                                 /* 8009DD70..8009DD80 */
        g_XaWaitStart = 0;                                                       /* 8009DD8C */
        g_FlowStep = 1;                                                          /* 8009DD94 */
    }
}
/* 8009DDA8 PracticeResult_WaitReplayEnd (step 1), Confirmed: when g_XaTrackPlaying == -1 (song length reached):
 * cursor +0x804 = 0, g_FlowStep = 0 (8009DDC4/8009DDC8) -> the replay loops with a fresh song start. */
/* 8009E2F0 PracticeResult_Update, replay part, Confirmed (8009E464..8009E4BC): only in step 1, at most one entry
 * per frame: if cursor < count and record[cursor].tick <= g_XaClock -> play record[cursor].move on the active
 * dancer (80027B10 at 8009E4F8), cursor++. Exe_FrameUpdateA/B are called directly (8009E350/8009E358);
 * Match_UpdateFrame is not, so g_BeatIndex and judgement stay where the dance left them.
 * PracticeResult RETRY (8009E210..8009E26C): g_FlowPhase = g_FlowStep = g_FlowSubStep = 0, Frame_EndCleanup,
 * Sfx_StopAll, Sfx 0x17, g_RetryRequested = 1 (8009E268), Match_ReplayReset -> Practice_LoadScene step 0
 * (Xa_Stop 8009D890 cuts the replay song, g_XaWaitStart = 1) -> step 3 (record count 0, Chart_Load,
 * Match_ResetState) -> phase 1 step 0 song start as in section 1. QUIT: state 33 / mode 4 / next 6. */
