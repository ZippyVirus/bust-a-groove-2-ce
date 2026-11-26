/*
 * match_update_frame.c -- Game Flow: the per-frame match update 8009A058.
 * Component: Game Flow (BUST2.BIN entry 4, RAM 0x8008F6C0..0x8009EDFA).
 *
 * 2026-11-18: the routine is now compiled C, differential-tested against these native bytes:
 * decomp/game_flow/match_judge/match_frame.c (all but D6) and match_judge.c (D6). Section letters match.
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: delay slots, register reuse and some integer
 * widths are summarised. Unsigned comparisons that the decompiler printed as
 * signed int arithmetic were checked against the instructions (sltiu) and are
 * written here as (u32)(x - k) < n.
 *
 * Checked against: raw/linked/8009A058_Match_UpdateFrame.c and the instructions
 * 8009A058..8009D590 (disassembly of the current bytes; this function has no CE
 * change: no CE site in gf_ce_sites.txt lies inside 8009A058..8009D593).
 * Reviewed (R4, 2026-10-22): every branch compared with raw/linked; instructions
 * re-read at 8009B3D0-8009B3EC, 8009B8E0-8009B974, 8009C024-8009C1C0.
 *
 * Section headers below ("A." .. "J.") are comments only. The function is one
 * body in the original; nothing here is a separate function.
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"

/* ---- NOTATION (inline in the original): typed views of pointer globals ----
 * game_flow_globals.h gives these as untyped/byte pointers; the code uses them as: */
#define ACTOR(side)          (((u8 **)g_Actors)[(side) * 2])     /* g_Actors[side].actor; +3, +4 char id, +7 checked (0 = vibration/voice allowed) */
#define ACTOR_WORD(side, i)  (((u8 **)g_Actors)[(side) * 2 + (i)])  /* i 0 = actor, 1 = second word */
#define SIDE_ANIM_CTRL(side) ((void *)(g_SideAnimCtrl + (side) * 0x98))  /* exe anim controller per side */
#define STAGE_KIND           (*(u8 *)g_StageObject)              /* byte 0 of the stage object */
#define CHART_CURSOR         (*(u16 **)&g_ChartCursor)            /* next section word (beats | type<<8) */
#define CHART_SECTIONS       RAM(u16 *, 0x8005FBC0)               /* g_ChartSections (the header's macro is the
                                                                     variable's address); [-1] = intro beats,
                                                                     [-2] = total beats */

/* ---- exe data tables read here that have no name in annotations.json -----
 * (descriptive names local to this file; suggestions only) */
/* CE 2026-10-28: Options DEBUG P1/P2 CPU LEVEL overrides, 0xFF = OFF (installed by
 * tools/native_tables.py STRINGS in the vacated VsNames slot; RAM-only). The edited
 * instructions address them as 0x80052840 - 0x44 + side so the relinker does not
 * mistake them for VsNames readers (tools/options_menus/debug_page.c, was cpu_level.c). */
#define g_CpuLevelOverride ((volatile u8 *)0x800527FC)
#define BaseCharacter   ((u8 *)0x80052684)   /* [char] compared for the two intro poses */
#define VoiceGroup      ((u8 *)0x80052698)   /* [char] 1 -> Voice_BigMoveA_Group1 */
#define CommandPoints   ((u16 *)0x800526F0)  /* [cmd] points of a judged command */
#define HitReactionClip(ch)  RAM(u8, 0x800527D0 + (ch) * 2)  /* clip played when hit by char ch */
#define HitReaction(ch)      RAM(u8, 0x800527D1 + (ch) * 2)  /* Actor_StartEffect id, 0 none */
#define EndPoseCount    ((u8 *)0x80052B48)   /* [char] number of end-of-section poses (clips 0x65+) */
/* CE (2026-11-24): retail 18 rows; the relink grows the table in place to capacity 27 (tools/native_tables.py
 * EndPoseCount, over the pad and WinPoseCount's vacated slot). Unmoved, id 19 read a zero pad byte and the rand() % below divided by zero (break, game hung). */
#define FeverClipCount  ((u8 *)0x80052B70)   /* [char] number of Fever routine clips (0xA0+) */
#define SpecialStartIds ((u8 *)0x8004ED94)   /* [24] specials that restart the streak at 1
                                                (inside the region of g_CmdByLevel 0x8004ED8C) */

/* ------------------------------------------------------------------------ */
/* 8009A058  Match_UpdateFrame  Likely */
/* Checked: raw/linked 8009A058; instructions 8009A058-8009A190 (pause path,  */
/*   jump table 8008F7D4 = MatchPhase_JumpTable), 8009AB28-8009AC14 (human/CPU */
/*   split), 8009B3B4-8009B3EC (miss chain), 8009B8E0-8009B974 (auto-hit),     */
/*   8009C024-8009C310 (unsigned command ranges, special flags),               */
/*   8009D398-8009D4D4 (animation flush, event argument).                      */
void Match_UpdateFrame(void)
{
    int  s, o, tgt, i, t, judge_time, pts;
    u32  cmd, cmd_m1, status, mask;
    int  side0_human, side1_human, long_section;
    u8   old_type;
    /* per-bar judgement scratch (stack 0x18..0x50 in the original) */
    u32  result[2];      /* local_a8[0..1]: judged command / clip per side   */
    u32  bars[2];        /* local_a8[2..3]: clip length in bars              */
    u8   idle[2];        /* local_98: side has no attack in flight            */
    u8   incoming[2];    /* local_90: 1 = opponent's attack, 2 = own attack bounced back */
    u8   launch[2];      /* local_88: side entered an attack (0x6E) with nothing incoming */
    u8   counter[2];     /* local_80: perfect 0x6E against an incoming attack */
    u8   dodge[2];       /* local_78: 1 = imperfect 0xAA, 2 = no defence (hit) */
    u8   autohit[2];     /* local_70: 2 = defence skipped (last attacker char 6/7/15) */
    u8   human[2];       /* CE: sp+0x94/0x95, D5's final human flags kept for D6b */
    MatchSide *S;
    SideAnim  *J;
    u8 *actor;

    /* ==== A. Paused (g_PauseActive set by Pause_CheckOpen on Start / pad loss) ==== */
    if (g_PauseActive != 0) {
        Exe_FrameUpdateA();          /* exe per-frame update (also run in J.) */
        Exe_FrameUpdateB();          /* exe per-frame update (also run in J.) */
        Pause_UpdateMenu();          /* pause menu: continue / quit */
        return;
    }

    /* ==== B. Phase dispatch: MatchPhase_JumpTable 0x8008F7D4[10], index g_FlowStep ==== */
    switch (g_FlowStep) {
    case MATCH_STEP_START_MUSIC:
             Match_StartMusic();                 /* start XA song; -> 1 when it plays */
             if (g_MatchMusicStarted == 0)
                 return;                         /* nothing else runs until music starts */
             break;
    case MATCH_STEP_WAIT_FIRST_BEAT: Match_WaitIntroTime(); break;        /* -> 2 when g_XaClock >= first-beat frame */
    case MATCH_STEP_INTRO_BEATS:     Match_WaitBeatIndex(); break;        /* -> 3 when g_BeatAheadIndex >= intro beats */
    case MATCH_STEP_DANCE:           Match_WaitBeatPassed(); break;       /* -> 4 when g_BeatIndex > total beats */
    case MATCH_STEP_SONG_END:        MatchEnd_DecideWinner(); break;      /* song end: winner, Fever decision, voices */
    case MATCH_STEP_WAIT_IDLE:       MatchEnd_WaitIdleAndBranch(); break; /* wait for idle; -> 6 (Fever) / 8 / 9 */
    case MATCH_STEP_FEVER_LOAD:      FeverTime_Begin(); break;            /* Fever: load routine, play XA 0x1C; -> 7 */
    case MATCH_STEP_FEVER_PLAY:      FeverTime_Update(); break;           /* Fever playback end: fade; -> 9 */
    case MATCH_STEP_CONTINUE:        break;                               /* continue screen: handled by caller 800966A4 */
    case MATCH_STEP_EXIT:            Match_SetExitPhase(); break;         /* sets g_FlowPhase = 2 (leave the match) */
    default: break;                                                       /* values >= 10 (unsigned) */
    }

    /* ==== C. Per-frame one-shot flags ==== */
    g_BeatTick        = 0;
    g_BeatAheadTick   = 0;
    g_JudgeTick       = 0;
    g_BarTick         = 0;
    g_HypeLevelUpTick = 0;
    g_HypeVoiceTick   = 0;
    g_SideAnim[0].cur_clip = -1;             /* 0x8005E302 */
    g_SideAnim[1].cur_clip = -1;             /* 0x8005E326 */

    /* one-time latch of the x2 bonus bars (g_LampMatchPlayers / g_LampMatchLatched are
     * set by the lamp-meter finale 800905B8) */
    if (g_BonusLatched == 0 && g_LampMatchPlayers < 0) {
        g_BonusLatched = 1;
        if (g_LampMatchLatched & 1) g_BonusBars[0] = 8;
        if (g_LampMatchLatched & 2) g_BonusBars[1] = 8;
    }

    /* ==== D. Beat engine: only in phases 2, 3, 7 and while the song lasts ==== */
    if (g_ChartTotalBeats < g_BeatIndex ||
        ((u32)(g_FlowStep - 2) > 1 && g_FlowStep != MATCH_STEP_FEVER_PLAY)) {
        /* D0. inactive: clear beat/section state and run the side timers down */
        g_FramesSinceBeat = 0;
        g_FramesSinceAheadBeat = 0;
        g_SectionTurn = 0;
        g_TurnOwner   = 0;
        g_TurnOwner2  = 0;
        g_NextSectionType  = 0;
        g_NextSectionBeats = 0;
        for (s = 0; s < 2; s++) {            /* original loops a counter 1 down to 0, sides 0 then 1 */
            S = &g_MatchSide[s];
            if (S->attack_timer > 0) {       /* +0x1E: clamp at <= 0 */
                S->attack_timer -= (u16)g_FrameStep;
                if (S->attack_timer <= 0) S->attack_timer = 0;
            }
            if (S->timer_0x24 > 0) {         /* +0x24: clamp only when < 0 */
                S->timer_0x24 -= (u16)g_FrameStep;
                if (S->timer_0x24 < 0) S->timer_0x24 = 0;
            }
        }
    } else {
        /* D1. beat advance; every 4th beat starts a bar */
        t = g_BeatIndex;
        if (g_BeatTimes[g_BeatIndex] <= g_XaClock && g_XaWaitStart == 0) {
            t = g_BeatIndex + 1;
            g_BeatTick = 1;
            if (((t - 1) & 3) == 0) {
                g_BarTick = 1;
                g_BarBeat = g_BeatIndex;                       /* = t - 1 */
                g_BarJudged = 0;
                g_BarStartFrame = g_BeatTimes[t - 1];
                g_BarFrames = g_BeatTimes[t + 3] - g_BarStartFrame;
                g_BarJudgeOffset = g_BeatTimes[t + 2] - g_BarStartFrame;
                g_BeatIndex = t;
                TimingGauge_BuildTimes();              /* rebuild g_GaugeTime 0x801CC4F0.. */
                t = g_BeatIndex;
            }
        }
        g_BeatIndex = t;

        /* D2. ahead-beat advance (4 frames early) and section countdown.
         * Confirmed block 8009A344..8009A3A8: XA+4 compared to BeatTimes[ahead],
         * ahead increment at A380/A38C, section countdown at A390..A39C.
         * 2026-11-03 original retail bytes match the current prelink block.
         * This may clear the last solo while BeatIndex still equals total;
         * a port camera that holds only after the actual beat/phase4 is late. */
        old_type = g_SectionTurn;
        if (g_BeatTimes[g_BeatAheadIndex] <= g_XaClock + 4) {
            g_BeatAheadIndex++;
            g_BeatAheadTick = 1;
            g_SectionBeatsLeft--;
            if (g_SectionBeatsLeft <= 0) {
                s16 sit0 = g_MatchSide[0].sitout_bars;           /* 0x8005FC38 */
                s16 sit1 = g_MatchSide[1].sitout_bars;           /* 0x8005FC6A */

                if (g_GameType == 3 && CHART_CURSOR != CHART_SECTIONS) {
                    /* D2a. Practice (type 3) after the first section: the rest of
                     * the song becomes one "both" section if another one follows. */
                    if (g_NextSectionType != 0) {
                        g_SectionTurn = 3;
                        g_NextSectionType = 0;
                        g_NextSectionBeats = 0;
                        g_CommandsStarted = 1;
                        g_SectionBeatsLeft = CHART_SECTIONS[-2] - CHART_SECTIONS[-1];
                    }
                    /* sit-out bars unchanged */
                } else {
                    /* D2b. read the next chart section word */
                    u16 w = *CHART_CURSOR;
                    if ((s16)w < 0) {                         /* 0xFFFF terminator */
                        g_NextSectionType = 0;
                        g_SectionTurn = 0;
                        g_SectionBeatsLeft = 0;
                        g_NextSectionBeats = 0;
                        goto store_sitout;                    /* stores the unchanged values */
                    }
                    g_SectionBeatsLeft = w & 0xFF;
                    g_SectionTypeRaw = w >> 8;
                    w = CHART_CURSOR[1];                      /* peek following section */
                    if ((s16)w < 0) { g_NextSectionType = 0; g_NextSectionBeats = 0; }
                    else { g_NextSectionType = w >> 8; g_NextSectionBeats = w & 0xFF; }
                    if (g_SectionTypeRaw != 0)
                        g_CommandsStarted = 1;
                    CHART_CURSOR++;

                    if ((u8)(g_SectionTypeRaw - 1) < 2) {     /* solo turn (1 or 2) */
                        if (g_SectionTurn == 0 || g_SectionTurn == 3) {
                            /* D2c. first solo after a none/both section: a side hit
                             * by an attack (+0x2E) hands the turn to the other side */
                            g_StealCount = 0;
                            g_StolenTurn = 0;
                            g_SoloSectionCount++;
                            if ((g_MatchSide[0].hit_flag_b != 0 && g_MatchSide[1].hit_flag_b == 0) ||
                                (g_SectionTurn = g_SectionTypeRaw,      /* evaluated only if the first test fails */
                                 g_MatchSide[1].hit_flag_b != 0 && g_MatchSide[0].hit_flag_b == 0)) {
                                int turn, idx;
                                if (g_MatchSide[0].hit_flag_b == 0) { turn = 1; idx = 0; }  /* P2 hit -> P1 */
                                else                                { turn = 2; idx = 1; }  /* P1 hit -> P2 */
                                g_SectionTurn = turn;
                                g_TurnOwner2  = turn;
                                g_TurnOwner   = turn;
                                g_StolenTurn  = turn;
                                Hiro_PlayVoice(idx ^ 1);                /* the hit side (voice only for character 8) */
                                /* merge the following section into this turn (<= 16 beats) */
                                if (g_SectionBeatsLeft + g_NextSectionBeats < 0x11 &&
                                    g_NextSectionBeats != 0) {
                                    g_SectionBeatsLeft += g_NextSectionBeats;
                                    g_StealCount++;
                                    w = CHART_CURSOR[1];
                                    if ((s16)w < 0) { g_NextSectionType = 0; g_NextSectionBeats = 0; }
                                    else { g_NextSectionType = w >> 8; g_NextSectionBeats = w & 0xFF; }
                                    CHART_CURSOR++;
                                }
                            }
                        } else {
                            /* D2d. consecutive solo sections: alternate from the stolen owner */
                            g_StealCount++;
                            g_SectionTurn = g_SectionTypeRaw;
                            if (g_StolenTurn != 0) {
                                if (g_StealCount < 2)
                                    g_SectionTurn = g_StolenTurn;
                                else {
                                    g_SectionTurn = ((g_StolenTurn - 1) ^ ((g_StealCount ^ 1) & 1)) + 1;
                                    g_TurnOwner = 0;
                                }
                            }
                        }
                        Hiro_PlayVoice(g_SectionTurn - 1);
                    } else {
                        g_TurnOwner  = 0;
                        g_TurnOwner2 = 0;
                        g_SectionTurn = g_SectionTypeRaw;
                    }

                    /* D2e. the side that is not dancing sits out for the section's
                     * bars (+0x20; counted down once per judged bar in D6e) */
                    if      (g_SectionTurn == 0) { sit0 = g_SectionBeatsLeft >> 2; sit1 = g_SectionBeatsLeft >> 2; }
                    else if (g_SectionTurn == 1) { sit1 = g_SectionBeatsLeft >> 2; }
                    else if (g_SectionTurn == 2) { sit0 = g_SectionBeatsLeft >> 2; }
                    else goto after_store;   /* type >= 3: the original skips the store
                                                (values would be unchanged anyway) */
                }
            store_sitout:                    /* (the native code stores sit-outs only on the solo/none/both
                                                path; the Practice path D2a and the terminator jump straight
                                                to 8009A72C = after_store, checked 2026-11-18) */
                g_MatchSide[1].sitout_bars = sit1;
                g_MatchSide[0].sitout_bars = sit0;
            after_store:

                /* D2f. new section: forget last results, choose new commands */
                g_MatchSide[0].last_result = 0;  g_MatchSide[0].last_perfect = 0;   /* 0x8005FC30/32 */
                g_MatchSide[1].last_result = 0;  g_MatchSide[1].last_perfect = 0;   /* 0x8005FC62/64 */
                Command_SelectNext();              /* pick next command id per side (+0x02) */

                if (g_MatchFinished == 0) {
                    for (s = 0; s < 2; s++) {                  /* original: counter 1..0, sides 0 then 1 */
                        actor = ACTOR(s);
                        if (actor[4] == 0x0B) {                /* character 11 only */
                            if (g_SectionTurn == 3 && old_type != 3)
                                Actor_SendEvent(actor, 0x848);
                            else if ((u32)(g_SectionTurn - 1) < 2 && (old_type == 3 || old_type == 0))
                                Actor_SendEvent(actor, 0x849);
                        }
                    }
                }
                if (g_CommandsStarted != 0) {
                    u32 ty = (u8)g_SectionTurn;
                    if (ty < 3 && ty != 0) {
                        if (g_Score[(ty - 1) ^ 1] < g_Score[ty - 1])   /* signed */
                            LoopSfx_FadeUp(0x14, 0x14);
                        else
                            LoopSfx_FadeDown(0x14, 7);
                    } else {
                        LoopSfx_FadeDown(0x14, 7);
                    }
                }
            }

            /* D3. hype voice / hype level, at bar boundaries of a long "both" section */
            if (g_GameType != 3) {
                if (g_FlowStep < 4 && g_LampMatchPlayers > 0 && g_SectionTurn == 3 &&
                    (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft > 7 &&
                    g_HypeVoiceDone < 1) {
                    g_HypeVoiceDone = 1;
                    g_HypeVoiceTick = 1;
                    g_QueuedBeatSound = 0x10F;
                }
                if (g_GameType != 3 && g_FlowStep < 4 && g_SectionTurn == 3 &&
                    (g_SectionBeatsLeft & 3) == 0 && g_SectionBeatsLeft > 7) {
                    u32 sc, tier;
                    if (g_GameType == 1) sc = g_Score[g_ActiveSide];
                    else sc = (g_Score[0] < g_Score[1]) ? g_Score[1] : g_Score[0];   /* signed max */
                    /* Hype_Threshold 0x8009EDB0 = {10500, 21000}, x scoring beats / 256; compared unsigned */
                    tier = !(sc < (u32)(Hype_Threshold[0] * g_ChartScoringBeats) >> 8);
                    if ((u32)(Hype_Threshold[1] * g_ChartScoringBeats) >> 8 <= sc) tier = 2;
                    if (g_HypeLevel < (int)tier) {
                        g_HypeLevelUpTick = 1;
                        g_HypeLevel++;
                    }
                }
            }
        }

        /* D4. positions inside beat/bar for animation timing */
        g_FramesSinceBeat = (s16)g_XaClock;
        if (g_BeatIndex < 1) {
            g_FramesSinceAheadBeat = g_FramesSinceBeat + 4;
        } else {
            g_FramesSinceBar = g_FramesSinceBeat - g_BarStartFrame;
            g_FramesSinceAheadBeat = g_FramesSinceBeat - (g_BeatTimes[g_BeatAheadIndex - 1] - 4);
            g_FramesSinceBeat = g_FramesSinceBeat - g_BeatTimes[g_BeatIndex - 1];
        }
        /* (break 7 if the beat length is 0) */
        g_BeatPosition = g_BeatAheadIndex * 0x100 +
            ((int)g_FramesSinceAheadBeat << 8) /
            (g_BeatTimes[g_BeatAheadIndex] - g_BeatTimes[g_BeatAheadIndex - 1]);

        /* D5. input and judgement (not in phase 7 = Fever playback) */
        if (g_FlowStep != MATCH_STEP_FEVER_PLAY) {
            /* CE 2026-10-28 (8009AB40..8009ABA0, in-place mapped instructions):
             * retail flags, then in game types 0..2 a side whose Options DEBUG
             * CPU LEVEL override (g_CpuLevelOverride[side], exe 800527FC/FD,
             * 0xFF = OFF) is set is not human. Both OFF = retail. Practice (3)
             * and other types never use the override. Retail was:
             *   side0_human = side1_human = i = 0;
             *   if (g_GameType != 0) {
             *       if (g_GameType == 2 || g_ActiveSide == 0) side0_human = 1;
             *       if (g_GameType == 2 || g_ActiveSide != 0) { side1_human = 1; i = 1; }
             *   } */
            side0_human = (g_GameType == 2) || g_ActiveSide == 0;
            side1_human = (g_GameType == 2) || g_ActiveSide != 0;
            side0_human &= g_GameType != 0;
            side1_human &= g_GameType != 0;
            if ((u32)g_GameType < 3) {
                side0_human &= g_CpuLevelOverride[0] == 0xFF;
                side1_human &= g_CpuLevelOverride[1] == 0xFF;
            }
            i = side1_human;   /* t0: whose field_0x04 gates the latch below */
            /* judgement frame: 4th beat of the bar minus the good window */
            if (g_BeatTimes[g_BarBeat + 3] < g_SideAnim[0].field_0x00)   /* s32 compare */
                judge_time = g_BeatTimes[g_BarBeat + 7] - g_JudgeWindowGood;
            else
                judge_time = g_BeatTimes[g_BarBeat + 3] - g_JudgeWindowGood;
            /* NOTE: side index i (1 if P2 is human) picks whose field_0x04 is tested. */
            if (g_SideAnim[i].field_0x04 < judge_time && judge_time <= g_XaClock) {
                g_SideAnim[0].steps_latched = g_SideAnim[0].steps_entered;   /* 0x8005E2F9 <- F8 */
                g_SideAnim[1].steps_latched = g_SideAnim[1].steps_entered;   /* 0x8005E31D <- 1C */
            }
            if (side0_human) PadJudge_ReadBar(0, g_MatchSide[0].command_id, judge_time);   /* pad input vs command */
            else             Cpu_AdvanceCommandInput(&g_MatchSide[0], &g_SideAnim[0]);     /* CPU input */
            if (side1_human) PadJudge_ReadBar(1, g_MatchSide[1].command_id, judge_time);
            else             Cpu_AdvanceCommandInput(&g_MatchSide[1], &g_SideAnim[1]);

            for (s = 0; s < 2; s++) {        /* same timer decay as D0 */
                S = &g_MatchSide[s];
                if (S->attack_timer > 0) { S->attack_timer -= (u16)g_FrameStep; if (S->attack_timer <= 0) S->attack_timer = 0; }
                if (S->timer_0x24 > 0)   { S->timer_0x24   -= (u16)g_FrameStep; if (S->timer_0x24 < 0)    S->timer_0x24 = 0; }
            }

            /* ---- D6. once per bar, at beat 4 + good window: judge the bar ---- */
            if (g_FlowStep < 4 && g_BarJudged == 0 &&
                g_BeatTimes[g_BarBeat + 3] + g_JudgeWindowGood <= g_XaClock) {
                /* CE 2026-10-28 (8009AD94..8009ADC0): s2/s3 are reused below, so the
                 * final human flags are kept in the frame's unused bytes sp+0x94/0x95
                 * (no other access in 8009A058..8009D590) for the D6b CPU test. */
                human[0] = side0_human; human[1] = side1_human;
                if (side0_human) PadJudge_FinishBar(0, g_MatchSide[0].command_id);   /* finish input */
                if (side1_human) PadJudge_FinishBar(1, g_MatchSide[1].command_id);

                /* D6a. attack situation per side */
                for (s = 0; s < 2; s++) {
                    o = s ^ 1;
                    idle[s] = (g_MatchSide[s].attack_state == 0);
                    incoming[s] = 0;
                    if (g_MatchSide[o].attack_state != 0 && (g_MatchSide[o].attack_power & 1))
                        incoming[s] = 1;
                    else if (g_MatchSide[s].attack_state != 0 && (g_MatchSide[s].attack_power & 1) == 0)
                        incoming[s] = 2;
                    launch[s] = counter[s] = dodge[s] = autohit[s] = 0;
                }
                g_BarJudged = 1;
                g_JudgeTick = 1;

                /* D6b. judge each side's bar */
                for (s = 0; s < 2; s++) {
                    /* Practice: the inactive side is skipped entirely, so its result[]
                     * and bars[] stack slots are left unwritten this bar. */
                    if (g_GameType == 3 && s != g_ActiveSide) continue;
                    S = &g_MatchSide[s]; J = &g_SideAnim[s];
                    actor = ACTOR(s);

                    if (S->recover_bars == 0) S->hit_flag_b = 0;          /* +0x22 / +0x2E */
                    if (S->recover_bars < 2)  S->last_attacker = 0xFF;    /* +0x2F */
                    S->hit_flag_a = 0;  S->result_kind = 0;  S->perfect = 0;
                    J->next_clip = -1;
                    if (S->recover_bars == 0) J->next_clip = 0;

                    /* CPU side and not sitting out. CE 2026-10-28 (8009AFB4..8009AFDC):
                     * "not human this frame" for game types 0..2, which equals the retail
                     * test (g_GameType == 0 || (g_GameType == 1 && s != g_ActiveSide))
                     * when both CPU LEVEL overrides are OFF, and adds overridden sides. */
                    if ((u32)g_GameType < 3 && !human[s] &&
                        S->sitout_bars == 0) {
                        int fail, special6;
                        u16 v;
                        J->input_time = 0;
                        fail = (int)J->steps_entered < (int)(S->command_len - 1);
                        special6 = (actor[4] == 6 && actor[0] == 0 && g_BeatAheadIndex > 0x37);
                        if (special6) fail = 1;
                        if (fail) {
                            J->entered_cmd = 0;
                            if (special6) Actor_SendEvent(actor, 0x640);
                        } else {
                            J->entered_cmd = S->command_id;
                            S->result_kind = 1;
                            J->first_mask = S->first_mask;
                            /* timing: good or perfect; skill = the side's level (CE: S->cpu_level,
                             * per side since 2026-10-28; retail read g_CpuLevel) */
                            if (rand() % ((S->cpu_level >> 2) + 0x5A) < 0x47)
                                J->timing_offset = g_JudgeWindowGood;
                            else {
                                J->timing_offset = g_JudgeWindowPerfect;
                                S->perfect = 1;
                            }
                            if (incoming[s] == 0 || rand() % 200 >= S->cpu_level + 0x3C) {
                                /* maybe start an attack in a "both" section */
                                if (g_SectionTurn == 3 && S->attack_stock != 0 &&
                                    (rand() & 0x1F) == 0 && rand() % 0x5A < S->cpu_level + 0x1E) {
                                    v = 0x6E;
                                    if (actor[4] != 6 || actor[0] != 0) goto cpu_store;
                                    /* character 6 with actor[0]==0: no attack */
                                }
                            } else {
                                /* respond to an incoming attack: 0xAA (dodge) or 0x6E */
                                v = (S->cpu_level + 0x32 < rand() % 0x118) ? 0xAA : 0x6E;
                            cpu_store:                               /* LAB_8009b2a8 */
                                J->entered_cmd = v;
                                S->result_kind = 2;
                            }
                        }
                    }

                    bars[s] = 1;
                    S->miss = 0;                                  /* +0x29 */
                    J->judged_cmd = 0;
                    if (S->sitout_bars == 0) {
                        S->big_move = 0;                          /* +0x28 */
                        g_DanceRateTotal[s]++;
                        g_JustCommandTotal[s]++;
                        if (J->input_time >= 0) {
                            s16 c = J->entered_cmd;
                            if (c == 0) {
                                J->judged_cmd = -1;
                                S->miss = 1;
                            } else if (abs(J->timing_offset) > g_JudgeWindowGood) {
                                J->judged_cmd = -1;
                                S->miss = 1;
                            } else {
                                J->judged_cmd = c;
                                S->result_kind = (c == 0x6E || c == 0xAA) ? 2 : 1;
                                if (abs(J->timing_offset) <= g_JudgeWindowPerfect) {
                                    S->perfect = 1;
                                    g_PerfectCount[s]++;
                                }
                            }
                            if (J->judged_cmd == -1) {
                                /* miss: clip chain 0x7C, 0x7D .. 0x81, then 0x7C again
                                 * (unsigned test, 8009B3D8) */
                                J->judged_cmd = ((u32)((u16)S->last_result - 0x7C) < 5)
                                                ? S->last_result + 1 : 0x7C;
                                if (actor[7] == 0 && (rand() & 7) == 0)
                                    g_QueuedBeatSound = 0x108;
                            } else {
                                g_GoodCount[s]++;
                            }
                        }
                    }
                    result[s] = J->judged_cmd;                    /* sign-extended */
                    if (S->sitout_bars < 1) {
                        J->next_clip = result[s];
                    } else {
                        if (g_CommandsStarted == 0)
                            J->next_clip = (g_SectionBeatsLeft < 4) ? 0 : -1;
                        else if (g_SectionTurn != 3 && S->recover_bars == 0) {
                            J->next_clip = 0;
                            if (s == ((g_TurnOwner - 1) ^ 1)) J->next_clip = 0x7B;   /* never when g_TurnOwner == 0 */
                        }
                        result[s] = 0;
                    }
                    /* attack/dodge commands only count in a "both" section */
                    if (g_SectionTurn != 3 && (result[s] == 0x6E || result[s] == 0xAA)) {
                        result[s] = 0;
                        J->judged_cmd = 0;
                        J->next_clip = 0x7B;
                    }
                    /* classify the attack response */
                    if (S->big_move == 0) {
                        if (incoming[s] == 0) {
                            if (result[s] == 0x6E) launch[s] = 1;
                        } else {
                            u8 c = S->last_attacker;
                            if (c == 7 || c == 0x0F || c == 6)        autohit[s] = 2;
                            else if (result[s] == 0x6E && S->perfect) counter[s] = 1;
                            else if (result[s] == 0xAA) { if (!S->perfect) dodge[s] = 1; }
                            else                                      dodge[s] = 2;
                        }
                    }
                }

                /* D6c. resolve incoming attacks */
                for (s = 0; s < 2; s++) {
                    if (incoming[s] == 0) continue;
                    tgt = (incoming[s] == 1) ? (s ^ 1) : s;       /* side holding the attack */
                    S = &g_MatchSide[s];
                    if (counter[s] == 0) {
                        u8 d = dodge[s];
                        g_MatchSide[tgt].attack_state = 0;
                        if (d < 2) {
                            if (autohit[s] > 1) {
                                u8 ch = ACTOR(tgt)[4];
                                if (ch != 7 && ch != 0x0F && ch != 6) {
                                    S->hit_flag_a = 1;  S->hit_flag_b = 1;
                                    if (HitReaction(ch) != 0)
                                        Actor_StartEffect(ACTOR(s), HitReaction(ch));
                                }
                                if (ACTOR(s)[7] == 0)
                                    Dancer_StartVibration(ACTOR(s));   /* a0 = g_Actors[s].actor, lw at 8009B950 */
                                goto hit_common;
                            }
                            if (d != 0) {                         /* imperfect dodge */
                                g_SideAnim[s].next_clip = 0xAB;
                                pts = (g_MatchSide[tgt].attack_power - 1) * 40 + 200;
                                g_Score[s]     -= pts;
                                g_Score[s ^ 1] += pts;
                            }
                            /* d == 0: perfect dodge, nothing lost */
                        } else {                                  /* no defence: hit */
                            u8 *atk = ACTOR(tgt);
                            S->hit_flag_a = 1;  S->hit_flag_b = 1;
                            result[s] = 0;
                            S->last_attacker = atk[4];
                            g_SideAnim[s].next_clip = HitReactionClip(atk[4]);
                            if (HitReaction(ACTOR(tgt)[4]) != 0)
                                Actor_StartEffect(ACTOR(s), HitReaction(ACTOR(tgt)[4]));
                            bars[s] = 3;
                            S->recover_bars = 3;
                        hit_common:                               /* LAB_8009b974 */
                            S->sitout_bars = 3;                   /* +0x20 */
                            g_BonusBars[s] = 0;
                            g_ScoreFlashRequest[s ^ 1] = 1;
                            pts = (g_MatchSide[tgt].attack_power - 1) * 200 + 1000;
                            g_Score[s]     -= pts;
                            g_ScoreShakeRequest[s] = 1;
                            g_Score[s ^ 1] += pts;
                            g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;
                        }
                        g_MatchSide[tgt].attack_power = 0;
                    } else if (g_SectionBeatsLeft < 4) {          /* counter too late: cancel */
                        g_MatchSide[tgt].attack_state = 0;
                        g_MatchSide[tgt].attack_power = 0;
                        result[s] = 0;
                        g_SideAnim[s].judged_cmd = 0;
                        g_SideAnim[s].next_clip = 0x7B;
                    } else {                                      /* counter: send it back */
                        g_MatchSide[tgt].attack_state = 2;
                        g_MatchSide[tgt].attack_power++;
                        g_SideAnim[s].next_clip = 0xAC;
                        result[s] = 0xAC;
                        g_MatchSide[tgt].attack_timer = g_BeatTimes[g_BarBeat + 11] - g_BeatTimes[g_BarBeat + 3];
                        *(s16 *)(ACTOR(s) + 0x1726) =
                            g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];
                        Actor_StartEffect(ACTOR(s), 0x15);
                    }
                }
                /* scores never go below 0: the excess is taken back from the other side */
                if (g_Score[0] < 0) { int v = g_Score[0]; g_Score[0] = 0; g_Score[1] += v; }
                if (g_Score[1] < 0) { int v = g_Score[1]; g_Score[1] = 0; g_Score[0] += v; }
                Score_UpdateTier(0);             /* level 0..4 from score -> +0x1C */
                Score_UpdateTier(1);

                /* D6d. launch new attacks (stock at +0x1B, starts at 2) */
                long_section = g_SectionBeatsLeft > 3;
                for (s = 0; s < 2; s++) {
                    S = &g_MatchSide[s];
                    idle[s] = (S->attack_state == 0);
                    if (launch[s] == 0) continue;
                    if (long_section && S->attack_stock != 0) {
                        if (idle[s]) {
                            if (g_GameType != 3) {
                                S->attack_stock--;
                                S->attack_state = 1;
                                S->attack_power = 1;
                                S->attack_timer = g_BeatTimes[g_BarBeat + 11] - g_BeatTimes[g_BarBeat + 3];
                            }
                            continue;
                        }
                    }
                    result[s] = 0;
                    g_SideAnim[s].judged_cmd = 0;
                    g_SideAnim[s].next_clip = 0x7B;
                }

                /* D6e. per-side result: special clips, voices, streaks, score */
                for (s = 0; s < 2; s++) {
                    if (g_GameType == 3 && s != g_ActiveSide) continue;
                    S = &g_MatchSide[s]; J = &g_SideAnim[s];
                    actor = ACTOR(s);
                    {
                    u32 points = 0;
                    u32 nbars = bars[s];
                    cmd = result[s];
                    cmd_m1 = cmd - 1;                     /* register s7 in the original */

                    if (cmd == 0x2A || cmd == 0x28 || cmd == 0x24 || cmd == 0x1E ||
                        cmd == 0x16 || cmd == 0x10 || cmd == 0x0A || cmd == 0x04 || cmd == 0x81) {
                        if (g_SectionBeatsLeft < 4) {
                            /* section ends: end-of-section pose instead */
                            J->judged_cmd = 0;
                            J->next_clip = rand() % EndPoseCount[actor[4]] + 0x65;
                        } else {
                            /* two-bar move: dancer is busy for 2 bars */
                            nbars = 2;
                            S->big_move = 1;
                            S->recover_bars = 2;
                            S->sitout_bars = 2;
                            g_SfxSide = s;
                            Sfx_Play(0x0F, -1, -1, -1);
                            g_BigMoveCount[s]++;
                            if (cmd == 0x2A)
                                g_QueuedBeatSound = 0x110;
                            else if (cmd == 0x28 || cmd == 0x24 || cmd == 0x1E)
                                g_QueuedBeatSound = (VoiceGroup[actor[4]] == 1)
                                    ? Voice_BigMoveA_Group1[rand() & 3] : Voice_BigMoveA_Other[rand() % 3];
                            else if (cmd == 0x16 || cmd == 0x10 || cmd == 0x0A)
                                g_QueuedBeatSound = Voice_BigMoveB[rand() % 3];
                            /* 0x04 and 0x81: no voice */
                        }
                    } else if (cmd_m1 < 0x2A && g_SectionBeatsLeft < 4 && S->perfect &&
                               g_NextSectionType == 0) {
                        /* perfect normal move in the section's last bar, and the next
                         * section word has type 0 (or the chart ends): end pose
                         * (judged_cmd is NOT cleared here, unlike the branch above) */
                        J->next_clip = rand() % EndPoseCount[actor[4]] + 0x65;
                    } else if ((rand() & 7) == 0) {
                        /* character-specific voice 0x106 for some moves */
                        u8 ch = actor[4];
                        if ((ch == 4 && (cmd == 0x0C || cmd == 0x1A)) ||
                            (ch == 2 && (cmd == 0x14 || cmd == 0x20)) ||
                            (ch == 7 && (cmd == 0x0C || cmd == 0x22)))
                            g_QueuedBeatSound = 0x106;
                    }

                    if (S->sitout_bars > 0)  S->sitout_bars--;
                    if (S->recover_bars > 0) S->recover_bars--;

                    if (cmd_m1 < 0x2A) {                          /* normal moves 1..42 */
                        s16 st = 1;
                        if (cmd == S->command_id && (u32)((u16)S->last_result - 1) < 0x2A)
                            st = S->streak + 1;
                        S->streak = st;
                        if (S->streak > 3) {
                            int k = S->streak - 4; if (k > 4) k = 4;
                            Actor_StartEffect(actor, k + 0x0F);        /* streak reaction 0x0F..0x13 */
                        }
                    } else if ((u32)(cmd - 0x32) < 0x1F) {       /* special moves 50..80 */
                        S->streak++;
                        for (i = 0; i < 0x18; i++)               /* SpecialStartIds 0x8004ED94[24] */
                            if (cmd == SpecialStartIds[i]) { S->streak = 1; break; }
                        if (S->streak > 2) {
                            Actor_StartEffect(actor, S->streak + 0x0F);
                            if (S->streak > 3) {
                                g_SfxSide = s;
                                Sfx_Play(0x0F, -1, -1, -1);
                            }
                        }
                        /* mark the special as used (flags read by Command_SelectNext).
                         * QUIRK, as in the original (8009C17C-8009C1BC): both the 0x35..0x40
                         * and the 0x41.. path store at +0x0C + k (special_used_b); nothing
                         * here writes special_used_c (+0x12). */
                        if ((u32)(cmd - 0x32) < 3)
                            S->special_used_a[cmd - 0x32] = 1;                         /* +0x09.. */
                        else if ((u32)(cmd - 0x35) < 0x0C) {
                            if ((cmd - 0x35) & 1) S->special_used_b[(cmd - 0x35) >> 1] = 1;  /* +0x0C.. */
                        } else if (((cmd - 0x41) & 3) == 3)
                            S->special_used_b[(cmd - 0x41) >> 2] = 1;                  /* +0x0C.. too */
                        if (S->streak == 4)
                            g_QueuedBeatSound = (VoiceGroup[actor[4]] == 1)
                                ? Voice_BigMoveA_Group1[rand() & 3] : Voice_BigMoveA_Other[rand() % 3];
                    } else if ((u32)(cmd - 0x7C) < 6) {          /* miss chain 0x7C..0x81 */
                        S->streak = cmd - 0x7B;
                        if (actor[7] == 0) {
                            if (S->streak == 2)      g_QueuedBeatSound = 0x109;
                            else if (S->streak == 6) g_QueuedBeatSound = 0x107;
                        }
                    } else if (J->steps_latched < 0 ||
                               (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
                        S->streak = 0;
                    }

                    /* score: per-command points CommandPoints 0x800526F0[cmd] (u16) */
                    if (cmd_m1 < 0x2A || (u32)(cmd - 0x32) < 0x1F) {
                        points = CommandPoints[cmd];
                        if (S->perfect)
                            points += (cmd_m1 < 0x2A) ? 0x1E : 0x3C;
                    } else if (cmd == 0x81) {
                        points = 1;
                    }
                    if (g_BonusBars[s] != 0) points <<= 1;
                    g_Score[s] += points;
                    Score_UpdateTier(s);

                    if ((int)cmd < 0x2B || (u32)(cmd - 0x32) < 0x1F || (u32)(cmd - 0x7C) < 6) {
                        S->last_result  = cmd;               /* includes cmd 0 (signed test) */
                        S->last_perfect = S->perfect;
                    } else if (J->steps_latched < 0 ||
                               (cmd != 0xAA && cmd != 0x6E && cmd != 0xAC)) {
                        S->last_result = 0;
                        S->last_perfect = 0;
                    }

                    /* special-move clips are remapped by SpecialClipMap 0x8009EDB8 {cmd, bars, clip, 0} */
                    if ((u32)((u16)J->next_clip - 0x32) < 0x1F) {  /* lhu then sltiu */
                        int found = 0;
                        for (i = 0; SpecialClipMap[i].bars != 0; i++) {
                            if (SpecialClipMap[i].cmd == (u16)J->next_clip) {
                                nbars = SpecialClipMap[i].bars;
                                J->next_clip = SpecialClipMap[i].clip;
                                found = 1;
                                break;
                            }
                        }
                        if (!found) J->next_clip = -1;
                    }
                    /* clip length = nbars bars from the bar's 4th beat */
                    J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 3] - g_BeatTimes[g_BarBeat + 3];
                    }
                }

                /* D6f. attack in flight: timer 0x24 = one bar */
                if (g_MatchSide[0].attack_state != 0)
                    g_MatchSide[0].timer_0x24 = g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];
                if (g_MatchSide[1].attack_state != 0)
                    g_MatchSide[1].timer_0x24 = g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];
                if (g_BonusBars[0] != 0) g_BonusBars[0]--;
                if (g_BonusBars[1] != 0) g_BonusBars[1]--;
                Command_SelectNext();              /* pick next commands */
            }
        }
    }

    /* ==== E. HUD command bars (until the match is finished) ==== */
    /* g_CommandTableShort/Long are [char][mode][side] pointers (stride 0x20/8/4);
     * the long table pointer is biased: entry ptr[id] - 200 bytes = ptr[id - 50]. */
    if (g_MatchFinished == 0) {
        if (g_CommandsStarted == 0 || (g_SectionTurn & 1)) {
            u8 ch = ACTOR(0)[4];
            if ((s8)ch != -1) {
                u16 id = g_MatchSide[0].command_id;
                u16 *seq = (id < 0x32)
                    ? ((u16 **)g_CommandTableShort[ch * 8 + g_PlayerCommandMode[0] * 2 + 0])[id]        /* 0x8004EDCC */
                    : ((u16 **)g_CommandTableLong [ch * 8 + g_PlayerCommandMode[0] * 2 + 0])[id - 50];  /* 0x8004F00C */
                Hud_DrawCommandRow(0x1E, 0x71, seq, 0);     /* draw P1 command bar */
            }
        } else {
            g_SideAnim[0].input_gauge_x = -1;         /* 0x8005E2F2 */
        }
        if (g_CommandsStarted == 0 || (g_SectionTurn & 2)) {
            u8 ch = ACTOR(1)[4];
            if ((s8)ch != -1) {
                u16 id = g_MatchSide[1].command_id;
                u16 *seq = (id < 0x32)
                    ? ((u16 **)g_CommandTableShort[ch * 8 + g_PlayerCommandMode[1] * 2 + 1])[id]        /* 0x8004EDD0 */
                    : ((u16 **)g_CommandTableLong [ch * 8 + g_PlayerCommandMode[1] * 2 + 1])[id - 50];  /* 0x8004F010 */
                Hud_DrawCommandRow(0x11D, 0x71, seq, 1);    /* draw P2 command bar */
            }
        } else {
            g_SideAnim[1].input_gauge_x = -1;         /* 0x8005E316 */
        }
        Hud_AddResetDrawMode();                               /* draw-mode reset primitive */
        if (g_SideAnim[0].gauge_flash_timer > 0) g_SideAnim[0].gauge_flash_timer -= g_FrameStep;
        if (g_SideAnim[1].gauge_flash_timer > 0) g_SideAnim[1].gauge_flash_timer -= g_FrameStep;
    }

    /* ==== F. Ready / GO sequence before the first scored beat (g_ReadyGoStep) ==== */
    if (g_ReadyGoStep >= 0) {
        t = g_BeatTimes[(s16)CHART_SECTIONS[-1]] - g_XaClock;   /* frames to intro end */
        switch (g_ReadyGoStep) {
        case 0:
            for (s = 0; s < 2; s++) g_IntroPose[s] = rand() & 1;
            if (g_GameType < 3 &&
                BaseCharacter[ACTOR(0)[4]] == BaseCharacter[ACTOR(1)[4]] &&
                g_IntroPose[0] == g_IntroPose[1])
                g_IntroPose[1] ^= 1;
            for (s = 0; s < 2; s++) {                        /* original: counter 1..0, sides 0 then 1 */
                u8 *a = ACTOR(s);
                u8 ch = a[4];
                g_IntroPose[s] += 0x67;                      /* clip 0x67 or 0x68 */
                if ((ch == 1 && g_IntroPose[s] == 0x68) ||
                    ((ch == 8 || ch == 0x11) && g_IntroPose[s] == 0x67) ||
                    ((ch == 2 || ch == 0x0D) && g_IntroPose[s] == 0x68)) {
                    g_SideAnim[s].next_clip  = g_IntroPose[s];
                    g_SideAnim[s].clip_param = -1;
                    if (ch == 2)         g_SideAnim[s].pending_event = 0x4B0;
                    else if (ch == 0x0D) g_SideAnim[s].pending_event = 0x8FD;
                    g_AnimCtrl0_Flag0D = 1;                  /* g_SideAnimCtrl[0] +0x0D */
                    g_AnimCtrl1_Flag0D = 1;                  /* g_SideAnimCtrl[1] +0x0D */
                }
            }
            if (STAGE_KIND != 9 && STAGE_KIND != 5 && STAGE_KIND != 0x0A && STAGE_KIND != 1)
                LoopSfx_FadeUp(6, 0x2D);
            g_ReadyGoStep = 1;
            /* fall through (goto LAB_8009cb38) */
        case 1:
            if (t < 0x1E4) {
                for (s = 0; s < 2; s++) {
                    g_SideAnim[s].clip_param = 0xF8000000;
                    g_SideAnim[s].next_clip  = g_IntroPose[s];
                }
                g_ReadyStarted = 1;
                g_ReadyGoSfxIndex = 0;
                g_ReadyGoFrames   = 0;
                Sfx_Play(0x4000, -1, -1, -1);
                LoopSfx_FadeDown(0x32, 0x0F);
                g_ReadyGoStep = 2;
            }
            break;
        case 2:
            g_AnimCtrl0_Flag0D = 0;
            g_AnimCtrl1_Flag0D = 0;
            g_ReadyGoFrames += g_FrameStep;
            if (g_ReadyGoSfxIndex < 2 && ReadyGo_SfxTime[g_ReadyGoSfxIndex] /* {120,180} */ <= g_ReadyGoFrames) {
                u32 k = g_ReadyGoSfxIndex++;
                Sfx_Play(ReadyGo_SfxId[k] /* {0x4001,0x4002} */, -1, -1, -1);
            }
            if (g_CommandsStarted != 0) g_ReadyGoStep = -1;
            break;
        }
        if (g_ReadyGoStep >= 0) {
            /* idle clip 0x6A once a side's current clip ends */
            if ((Actor_GetAnimStatus(SIDE_ANIM_CTRL(0)) & 1) && g_SideAnim[0].next_clip < 0) {
                g_SideAnim[0].next_clip = 0x6A;  g_SideAnim[0].clip_param = 0xF8000000;
            }
            if ((Actor_GetAnimStatus(SIDE_ANIM_CTRL(1)) & 1) && g_SideAnim[1].next_clip < 0) {
                g_SideAnim[1].next_clip = 0x6A;  g_SideAnim[1].clip_param = 0xF8000000;
            }
        }
        if (t > 0) {
            if (g_BeatIndex < 1) goto stage_label;
            if (g_SectionBeatsLeft < 2)
                Hud_DrawGo();                                   /* "Go!" (CE: CE_IntroHud replaces this block) */
            else if (g_SectionBeatsLeft > 4) {
            stage_label:                                        /* LAB_8009cd44 */
                if (g_GameType == 1 && 0x0E < t && t < 600)
                    Hud_DrawStageNumber(g_StagesCleared + 1);   /* "STAGE n" */
            } else
                Hud_DrawReady();                                /* "Ready" (CE: CE_IntroHud replaces this block) */
        }
    }

    /* ==== G. Phase 4 (song end): idle poses, then result poses ==== */
    if (g_FlowStep == MATCH_STEP_SONG_END) {
        mask = 0;
        if (g_FlowSubStep < 3) {
            status = Actor_GetAnimStatus(SIDE_ANIM_CTRL(0));
            if ((status & 1) && (mask = 1, (status & 2) == 0)) {
                g_SideAnim[0].next_clip = 0x6A;  g_SideAnim[0].clip_param = 0xF8000000;
            }
            status = Actor_GetAnimStatus(SIDE_ANIM_CTRL(1));
            if ((status & 1) && (mask |= 2, (status & 2) == 0)) {
                g_SideAnim[1].next_clip = 0x6A;  g_SideAnim[1].clip_param = 0xF8000000;
            }
            if (g_GameType == 3 && (mask & (g_ActiveSide + 1)))
                g_FlowStep = MATCH_STEP_WAIT_IDLE;
        } else if (g_FlowSubStep > 5) {
            for (s = 0; s < 2; s++) {
                u8 st = STAGE_KIND;
                if (st != 0 && st != 5 && st != 3 && st != 0x0B) {
                    RAM(s32, 0x80060D00 + s * 0x98) = 0x7FFFFFFF;   /* g_SideAnimCtrl[s] +0x38 */
                    RAM(s32, 0x80060D4C + s * 0x98) = 0x7FFFFFFF;   /* g_SideAnimCtrl[s] +0x84 */
                }
                g_SideAnim[s].clip_param = 0xF8000000;
                g_SideAnim[s].next_clip  = g_ResultClip[s];          /* set by MatchEnd_DecideWinner */
            }
            g_FlowStep = MATCH_STEP_WAIT_IDLE;
            g_ResultPosesStarted = 1;
        }
    }

    /* ==== H. Phase 7 (Fever Time / shared dance) steps ==== */
    if (g_FlowStep == MATCH_STEP_FEVER_PLAY) {
        u8 *dancer = (u8 *)g_FeverDancer;            /* set by FeverTime_Begin; +5 = side */
        int next = -1;
        if (g_FlowSubStep == 1) {
            if (g_FeverMode != 1) {
                /* shared dance: both words of the other side's g_Actors entry get the
                 * dancer's placement (+0x820..+0x82C) */
                for (i = 0; i < 2; i++) {
                    u8 *other = ACTOR_WORD(dancer[5] ^ 1, i);
                    if (other != 0) {
                        *(u32 *)(other + 0x824) = *(u32 *)(dancer + 0x824);
                        *(u32 *)(other + 0x828) = *(u32 *)(dancer + 0x828);
                        *(u32 *)(other + 0x82C) = *(u32 *)(dancer + 0x82C);
                        *(u32 *)(other + 0x820) = *(u32 *)(dancer + 0x820);
                    }
                }
                { s16 base = 0, r;
                  if ((ACTOR(0)[4] == 0x0A || ACTOR(0)[4] == 0x0E) &&
                      (ACTOR(1)[4] == 0x0A || ACTOR(1)[4] == 0x0E))
                      base = 10;
                  r = rand();
                  g_FeverWaitFrames = 0;
                  g_FlowSubStep = 2;
                  g_SideAnim[0].clip_param = g_BeatTimes[32] - g_BeatTimes[0];   /* 0x8005F820 */
                  g_SideAnim[0].next_clip  = base + (r % 3) * 2 + 0xB4;
                  g_SideAnim[1].next_clip  = g_SideAnim[0].next_clip + 1;
                  g_SideAnim[1].clip_param = g_SideAnim[0].clip_param; }
                goto flush;
            }
            /* Fever Time: winner dances a routine clip 0xA0 + rand % count */
            {
                int w = g_MatchWinner - 1;
                u8 *wa = ACTOR(w);
                g_SideAnim[w].next_clip  = rand() % FeverClipCount[wa[4]] + 0xA0;
                g_SideAnim[w].clip_param = g_BeatTimes[32] - g_BeatTimes[0];
                if (wa[4] == 0x0B) Actor_SendEvent(wa, 0x848);
                next = 3;
                if (STAGE_KIND == 0x0B) {
                    int ls = (g_MatchWinner - 1) ^ 1;
                    u8 *la = ACTOR(ls);
                    if (la[4] == 0x0B && g_Stage11Side == ls) {
                        g_SideAnim[ls].next_clip  = 0;
                        g_SideAnim[ls].clip_param = g_BeatTimes[4] - g_BeatTimes[0];   /* 0x8005F7E8 */
                        la[3] = 0;
                        Actor_SendEvent(la, 0x852);
                    }
                }
            }
        } else if (g_FlowSubStep == 2) {
            /* shared dance: after P1's clip ends + 60 frames, the loser reacts (0xBA) */
            if ((Actor_GetAnimStatus(SIDE_ANIM_CTRL(0)) & 1) == 0) goto flush;
            g_FeverWaitFrames += g_FrameStep;
            if (g_FeverWaitFrames < 0x3C) goto flush;
            if (g_MatchWinner == 1)      { g_SideAnim[1].next_clip = 0xBA; g_SideAnim[1].clip_param = 0xF8000000; }
            else if (g_MatchWinner == 2) { g_SideAnim[0].next_clip = 0xBA; g_SideAnim[0].clip_param = 0xF8000000; }
            next = 3;                                /* also for any other winner value */
        } else if (g_FlowSubStep == 3) {
            void *ctrl;
            if (g_FeverMode == 1) {
                for (i = 0; i < g_FrameStep; i++)
                    if ((rand() & 0x3F) == 0) Hiro_PlayVoice(g_MatchWinner - 1);
                /* (the original tests g_FeverMode == 1 again here) */
                ctrl = SIDE_ANIM_CTRL(g_MatchWinner - 1);  /* coded as 0x80060C30 + winner*0x98 */
            } else {
                ctrl = SIDE_ANIM_CTRL((g_MatchWinner - 1) & 1);
            }
            if (Actor_GetAnimStatus(ctrl) & 1) next = 4;   /* -> FeverTime_Update step 4 */
        }
        if (next >= 0) g_FlowSubStep = next;       /* LAB_8009d394 */
    }

    /* ==== J. Flush animation requests, voice, HUD ==== */
flush:                                               /* LAB_8009d398 */
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();
    for (s = 0; s < 2; s++) {
        actor = ACTOR(s);
        S = &g_MatchSide[s]; J = &g_SideAnim[s];
        if (g_GameType == 3 && s != g_ActiveSide) continue;
        if (!(STAGE_KIND == 0x0B || g_FeverMode == 2 || g_FlowStep != MATCH_STEP_FEVER_PLAY ||
              g_FlowSubStep < 2 || s == g_MatchWinner - 1))
            continue;                                /* Fever: only the dancer animates */
        if (S->force_clip < 0) {                     /* +0x00 */
            if (J->next_clip < 0) {
                Actor_RequestClip(SIDE_ANIM_CTRL(s), 0, 0, 0x1000, 0);
            } else {
                Actor_RequestClip(SIDE_ANIM_CTRL(s), 1, J->next_clip, 0x1000, J->clip_param);
                J->cur_clip  = J->next_clip;
                J->next_clip = -1;
                if (J->pending_event > 0) {
                    Actor_SendEvent(actor, J->pending_event);   /* a1 = event (8009D4C0) */
                    J->pending_event = 0;
                }
            }
        } else {
            Actor_RequestClip(SIDE_ANIM_CTRL(s), 5, S->force_clip, 0x1000, 0xF8000000);
            S->force_clip = -1;
        }
    }
    Sfx_PlayQueuedOnBeat();                                  /* play g_QueuedBeatSound on beat phase 2 */
    g_ScorePanelPulse[0] = (g_BonusBars[0] != 0);            /* 0x8005FB42 */
    g_ScorePanelPulse[1] = (g_BonusBars[1] != 0);            /* 0x8005FB43 */
    Hud_DrawMatchOverlay();                                  /* HUD / result drawing */
}
