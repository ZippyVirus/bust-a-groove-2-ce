/* match_frame.c -- Match_UpdateFrame (Game Flow 0x8009A058), the per-frame match update, as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED. Retail Game Flow (BUST2.BIN entry 4), Match_UpdateFrame 0x8009A058..
 * 0x8009D593 and its phase table MatchPhase_JumpTable 0x8008F7D4[10]. Read instruction by instruction
 * against the retail bytes (2026-11-18); the readable walk-through with the same section letters is
 * decomp/game_flow/readable/game_flow/match_update_frame.c. Its once-per-bar judgement (section D6,
 * 0x8009AD30..0x8009C5FB) has been compiled C since 2026-11-17: match_judge.c, Match_JudgeBar.
 * Checked by tools/test_match_judge_decomp.py (MatchFrameDifferential: this code against the native
 * routine with the CE words it carried, randomised state, all written RAM and the ordered callee list).
 *
 * CE ADAPTATIONS that were already in the native bytes and are kept here:
 *   - D5 human flags (tools/options_menus/cpu_level.py, 2026-10-28, block 8009AB40..8009ABA3): in game
 *     types 0..2 a side whose Options DEBUG CPU LEVEL override (exe 800527FC + side, 0xFF = OFF) is set
 *     is a CPU side;
 *   - the pad and CPU input calls go through CE_TimingRead / CE_TimingCpu (decomp/timing_display), which
 *     record timing feedback around the native PadJudge_ReadBar / Cpu_AdvanceCommandInput;
 *   - the Ready / GO / STAGE banner choice is CE_IntroHud (song title, 2026-11-12), which makes the
 *     retail choice and adds the song name;
 *   - D6 is Match_JudgeBar(human0, human1).
 *
 * Callees in Game Flow are called at their NATIVE entries (names ending in _N, tools/timing_display.py
 * BINDINGS): their bodies may be compiled C elsewhere, but the native address is the contract the
 * differential test stubs and the rest of the game uses.
 *
 * Match BSS globals come from one base pointer (match_bss.h). Others are address-marked externs, each
 * access with its own %hi/%lo pair for the CE relink (tools/relayout.py).
 */
#include "../readable/bag2_game_flow_types.h"
#include "match_bss.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */

/* ---- match BSS (8005E2E8..80060E3F, one base) not yet in match_bss.h ---- */
#define g_BeatIndex         AT(s16, 0x8005F7C0u)
#define g_XaWaitStart       AT(s32, 0x8005F7C4u)
#define g_MatchMusicStarted AT(u8, 0x8005F7C8u)
#define g_BarJudgeOffset    AT(s16, 0x8005F7CAu)
#define g_ChartScoringBeats AT(s16, 0x8005F7D8u)
#define g_BeatTick          AT(u8, 0x8005FB40u)
#define g_ScorePanelPulse   ARR(u8, 0x8005FB42u)
#define g_BonusLatched      AT(u8, 0x8005FB52u)
#define g_ReadyStarted      AT(u8, 0x8005FB53u)
#define g_FramesSinceBar    AT(s16, 0x8005FB54u)
#define g_TurnOwner2        AT(u8, 0x8005FB5Cu)
#define g_FramesSinceBeat   AT(s16, 0x8005FB5Eu)
#define g_StagesCleared     AT(u8, 0x8005FB61u)
#define g_HypeLevel         AT(s8, 0x8005FB70u)
#define g_HypeVoiceDone     AT(s8, 0x8005FB72u)
#define g_SoloSectionCount  AT(u8, 0x8005FBA0u)
#define g_ChartCursor       AT(u16 *, 0x8005FBACu)
#define g_FeverMode         AT(u8, 0x8005FBB0u)
#define g_BeatPosition      AT(s32, 0x8005FBB4u)
#define g_BarTick           AT(u8, 0x8005FBC9u)
#define g_ResultPosesStarted AT(u8, 0x8005FBCAu)
#define g_BeatAheadTick     AT(u8, 0x8005FBF6u)
#define g_MatchFinished     AT(u8, 0x8005FC02u)
#define g_PauseActive       AT(s8, 0x8005FC07u)
#define g_SectionTypeRaw    AT(u8, 0x8005FC09u)
#define g_NextSectionBeats  AT(u8, 0x8005FC0Au)
#define g_BarStartFrame     AT(s16, 0x8005FC0Eu)
#define g_StealCount        AT(u8, 0x8005FC15u)
#define g_FramesSinceAheadBeat AT(s16, 0x8005FC7Eu)
#define g_ReadyGoStep       AT(s8, 0x8005FC80u)
#define g_HypeLevelUpTick   AT(u8, 0x8005FC90u)
#define g_HypeVoiceTick     AT(u8, 0x8005FC91u)
#define g_SideAnimCtrl      ARR(u8, 0x80060CC8u)   /* exe animation controller, 0x98 per side */
#define CTRL(s)             (g_SideAnimCtrl + (s) * 0x98)

/* ---- outside the match BSS ---- */
extern s32 g_XaClock;                 /* @0x8008A354 */
extern s32 g_FrameStep;               /* @0x8006EE8C */
extern u8 *g_StageObject;             /* @0x8008A2C8 byte 0 = stage number */
extern u8 *g_FeverDancer;             /* @0x8008A31C set by FeverTime_Begin; +5 = side */
extern s8  g_Stage11Side;             /* @0x801EA08C stage 11's overlay: the side its character dances on */
/* overlay-window scratch above Game Flow */
extern u8  g_StolenTurn;              /* @0x801CC4DA */
extern u8  g_IntroPose[2];            /* @0x801CC4DC 0/1, then clip 0x67/0x68 */
extern u8  g_ReadyGoSfxIndex;         /* @0x801CC4DE */
extern u32 g_ReadyGoFrames;           /* @0x801CC4E0 */
extern u32 g_FeverWaitFrames;         /* @0x801CC4E4 */
extern s16 g_ResultClip[2];           /* @0x801CC4F8 set by MatchEnd_DecideWinner */
/* main-executable tables */
extern const u8 g_BaseCharacter[];    /* @0x80052684 [char] compared for the two intro poses */
extern const u8 g_FeverClipCount[];   /* @0x80052B70 [char] Fever routine clips 0xA0.. */
extern const u16 **const g_CommandTableShort[]; /* @0x8004EDCC [char*8 + mode*2 + side][id] */
extern const u16 **const g_CommandTableLong[];  /* @0x8004F00C [...][id - 50] */
/* Game Flow data */
extern const s32 Hype_Threshold[2];   /* @0x8009EDB0 {10500, 21000} x scoring beats / 256 */
extern const u16 ReadyGo_SfxTime[2];  /* @0x8009EDF0 {120, 180} frames after READY */
extern const u16 ReadyGo_SfxId[2];    /* @0x8009EDF4 {0x4001, 0x4002} */

/* ---- callees ---- */
extern void Exe_FrameUpdateA(void);                          /* exe 8001361C */
extern void Exe_FrameUpdateB(void);                          /* exe 8002F1EC */
extern int  rand(void);                                      /* exe 8004B5DC */
extern void Sfx_Play(int id, int a, int b, int c);           /* exe 8002D230 */
extern void Actor_SendEvent(void *actor, int event);         /* exe 80030600 */
extern int  Actor_GetAnimStatus(void *ctrl);                 /* exe 80027A80: bit 0 clip ended, bit 1 looping */
extern void Actor_RequestClip(void *ctrl, int mode, int clip, int speed, u32 param);  /* exe 80027B10 */
extern void Pause_UpdateMenu_N(void);                        /* 8009752C */
extern void Match_StartMusic_N(void);                        /* 80098740 */
extern void Match_WaitIntroTime_N(void);                     /* 80098834 */
extern void Match_WaitBeatIndex_N(void);                     /* 80098864 */
extern void Match_WaitBeatPassed_N(void);                    /* 80098894 */
extern void MatchEnd_DecideWinner_N(void);                   /* 800988CC */
extern void MatchEnd_WaitIdleAndBranch_N(void);              /* 80098F04 */
extern void FeverTime_Begin(void);                           /* 8009901C, native */
extern void FeverTime_Update_N(void);                        /* 80099190 */
extern void Match_SetExitPhase(void);                        /* 80099270, native */
extern void TimingGauge_BuildTimes(void);                    /* 80097C40, native */
extern void Hiro_PlayVoice_N(int side);                      /* 80097B14 */
extern void Command_SelectNext_N(void);                      /* 80099280 */
extern void LoopSfx_FadeUp_N(int frames, int level);         /* 800977B4 */
extern void LoopSfx_FadeDown_N(int frames, int level);       /* 800977F4 */
extern void Hud_DrawCommandRow_N(int x, int y, const u16 *seq, int side);   /* 800981D4 */
extern void Hud_AddResetDrawMode_N(void);                    /* 80098610 */
extern void Sfx_PlayQueuedOnBeat_N(void);                    /* 80097AAC */
extern void Hud_DrawMatchOverlay_N(void);                    /* 80093AD4 */
/* CE (timing_display.c, match_judge.c) */
extern void CE_TimingRead(int side, int command, int judge_time);
extern void CE_TimingCpu(MatchSide *side, SideAnim *anim);
extern void CE_IntroHud(int t);
extern void Match_JudgeBar(int human0, int human1);
extern int  Combat_Gravity(int side);                        /* combat.c, NEW CE */
extern void Combat_Row(int side, const u16 *seq, u32 *icons); /* combat.c, NEW CE (P4 groups A and B) */
extern void Groove_Latch(int matched);                  /* combat.c, NEW CE 2026-11-25 (the draw prize) */
extern u32 *g_PrimNextPtr;                                    /* @0x80052E10 */
extern u8   CE_TimingMode;                                   /* timing_display.c: 0 hides the feedback row */
/* retail callees of the sites CE wraps (BAG2CE 0) */
extern void PadJudge_ReadBar(int side, int command, int judge_time);    /* exe 80011C3C */
extern void Cpu_AdvanceCommandInput(MatchSide *side, SideAnim *anim);   /* 80099DC0 (match_setup.c) */
extern void Hud_DrawReady_N(void);                           /* 80092A10 */
extern void Hud_DrawGo_N(void);                              /* 80092B28 */
extern void Hud_DrawStageNumber_N(int stage);                /* 80092C44 */

/* NEW CE (plan 6.4): Pander's Gravity mirrors (level 1) or rotates (level 2) the drawn row. Since the P4 space
 * round (2026-11-22) Pander's effect module does it on the row's packets (combat_fx_module.c, Gravity's row);
 * here only level 2's timing feedback row is hidden for the draw (it would point at the untransformed positions).
 * Until then this unit drew a transformed copy (gravity_row) and zeroed, then restored, steps_entered around the
 * draw: the restore also undid every CPU slip a status module set in Combat_Row (group B's transformations). */

#define CLIP_HOLD 0xF8000000u          /* clip_param: play to the end */

#if BAG2CE
/* CE: Options DEBUG CPU LEVEL override of a side (exe 800527FC + side, 0xFF = OFF), read through an
 * address the relink does not take for a VsNames reader (as cpu_level.c and combat.c do). */
static int cpu_override(int s)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return *(volatile u8 *)(end - 0x44 + s);
}
#endif

/* D0/D5: a launched attack's flight timers run down by the frame step. */
static void decay_timers(void)
{
    MATCH_BSS;
    int s;
    for (s = 0; s < 2; s++) {
        MatchSide *S = &g_MatchSide[s];
        u16 step = g_FrameStep;
        if (S->attack_timer > 0) {
            S->attack_timer -= step;
            if (S->attack_timer <= 0) S->attack_timer = 0;
        }
        if (S->timer_0x24 > 0) {
            S->timer_0x24 -= step;
            if (S->timer_0x24 < 0) S->timer_0x24 = 0;
        }
    }
}

static void set_clip(SideAnim *J, int clip)
{
    J->next_clip = clip;
    J->clip_param = CLIP_HOLD;
}

/* the section word after the cursor: next section type and beats */
static void peek_next(u16 w)
{
    MATCH_BSS;
    if ((s16)w < 0) {
        g_NextSectionType = 0;
        g_NextSectionBeats = 0;
    } else {
        g_NextSectionType = w >> 8;
        g_NextSectionBeats = w;
    }
}

/* D2a..D2f: the section countdown reached 0 -- read the next chart section and choose the turn. */
static void new_section(int old)
{
    MATCH_BSS;
    int s, ty;
    u16 *c = g_ChartCursor;
    if (g_GameType == 3 && c != (u16 *)g_ChartSections) {
        /* Practice after the first section: the rest of the song is one "both" section */
        if (g_NextSectionType != 0) {
            g_SectionTurn = 3;
            g_NextSectionType = 0;
            g_NextSectionBeats = 0;
            g_CommandsStarted = 1;
            g_SectionBeatsLeft = g_ChartSections[-2] - g_ChartSections[-1];
        }
    } else if ((s16)c[0] < 0) {                       /* 0xFFFF ends the chart */
        g_NextSectionType = 0;
        g_SectionTurn = 0;
        g_SectionBeatsLeft = 0;
        g_NextSectionBeats = 0;
    } else {
        g_SectionBeatsLeft = c[0] & 0xFF;
        g_SectionTurn = g_SectionTypeRaw = c[0] >> 8;
        g_ChartCursor = c + 1;
        peek_next(c[1]);
        ty = g_SectionTurn;
        if (ty != 0)
            g_CommandsStarted = 1;
        if ((u8)(ty - 1) < 2) {                       /* a solo turn */
            if (old == 0 || old == 3) {
                /* first solo after a none/both section: a side that was hit hands the turn over */
                int h0 = g_MatchSide[0].hit_flag_b, h1 = g_MatchSide[1].hit_flag_b;
                g_StealCount = 0;
                g_StolenTurn = 0;
                g_SoloSectionCount++;
                if (!h0 != !h1) {
                    int turn = h0 ? 2 : 1;
                    g_StolenTurn = turn;
                    g_SectionTurn = turn;
                    g_TurnOwner2 = turn;
                    g_TurnOwner = turn;
                    Hiro_PlayVoice_N(h0 ? 0 : 1);     /* the side that was hit */
                    /* merge the following section into this turn (at most 16 beats) */
                    if (g_SectionBeatsLeft + g_NextSectionBeats < 0x11 && g_NextSectionBeats != 0) {
                        g_SectionBeatsLeft += g_NextSectionBeats;
                        g_StealCount++;
                        c = g_ChartCursor;
                        g_ChartCursor = c + 1;
                        peek_next(c[1]);
                    }
                }
            } else {
                /* consecutive solos: alternate from the stolen owner */
                u8 n = ++g_StealCount, st = g_StolenTurn;
                if (st != 0) {
                    if (n < 2)
                        g_SectionTurn = st;
                    else {
                        g_SectionTurn = ((st - 1) ^ ((n ^ 1) & 1)) + 1;
                        g_TurnOwner = 0;
                    }
                }
            }
            Hiro_PlayVoice_N(g_SectionTurn - 1);
        } else {
            g_TurnOwner = 0;
            g_TurnOwner2 = 0;
        }
        /* the side that is not dancing sits out for the section's bars */
        ty = g_SectionTurn;
        {
            s16 bars = g_SectionBeatsLeft >> 2;
            if (ty == 1) g_MatchSide[1].sitout_bars = bars;
            else if (ty == 0) { g_MatchSide[0].sitout_bars = bars; g_MatchSide[1].sitout_bars = bars; }
            else if (ty == 2) g_MatchSide[0].sitout_bars = bars;
        }
    }
    /* D2f: forget the last results and choose new commands */
    for (s = 0; s < 2; s++) {
        g_MatchSide[s].last_result = 0;
        g_MatchSide[s].last_perfect = 0;
    }
    Command_SelectNext_N();
    if (g_MatchFinished == 0) {
        for (s = 0; s < 2; s++) {
            u8 *actor = g_Actors[s].actor;
            if (actor[4] != 0x0B) continue;           /* character 11 only */
            ty = g_SectionTurn;
            if (ty == 3) {
                if (old != 3) Actor_SendEvent(actor, 0x848);
            } else if ((u32)(ty - 1) < 2 && (old == 3 || old == 0))
                Actor_SendEvent(actor, 0x849);
        }
    }
    if (g_CommandsStarted != 0) {
        ty = g_SectionTurn;
        if (ty < 3 && ty != 0 && g_Score[(ty - 1) ^ 1] < g_Score[ty - 1])
            LoopSfx_FadeUp_N(0x14, 0x14);              /* the soloist leads */
        else
            LoopSfx_FadeDown_N(0x14, 7);
    }
}

/* D3: hype voice and hype level at bar boundaries of a long "both" section */
static void hype(void)
{
    MATCH_BSS;
    int left = g_SectionBeatsLeft;
    int both = g_FlowStep < 4 && g_SectionTurn == 3 && (left & 3) == 0 && left >= 8;
    u32 sc;
    int tier;
    if (g_GameType == 3 || !both)
        return;
    if (g_LampMatchPlayers > 0 && g_HypeVoiceDone <= 0) {
        g_HypeVoiceDone = 1;
        g_HypeVoiceTick = 1;
        g_QueuedBeatSound = 0x10F;
    }
    if (g_GameType == 1)
        sc = g_Score[g_ActiveSide];
    else
        sc = g_Score[0] < g_Score[1] ? g_Score[1] : g_Score[0];
    tier = sc >= (u32)(Hype_Threshold[0] * g_ChartScoringBeats) >> 8;
    if (sc >= (u32)(Hype_Threshold[1] * g_ChartScoringBeats) >> 8)
        tier = 2;
    if (g_HypeLevel < tier) {
        g_HypeLevel++;
        g_HypeLevelUpTick = 1;
    }
}

/* D1..D6: the beat engine while the song plays (phases 2, 3 and 7) */
static void beat_engine(void)
{
    MATCH_BSS;
    int t, bb, jt, h0, h1, ah;
    s32 xa;

    /* D1: beat advance; every 4th beat starts a bar */
    t = g_BeatIndex;
    if (g_BeatTimes[t] <= g_XaClock && g_XaWaitStart == 0) {
        g_BeatIndex = t + 1;
        g_BeatTick = 1;
        t = (s16)(t + 1);
        if (((t - 1) & 3) == 0) {
            s16 start = g_BeatTimes[t - 1];
            g_BarTick = 1;
            g_BarBeat = t - 1;
            g_BarJudged = 0;
            g_BarStartFrame = start;
            g_BarFrames = g_BeatTimes[t + 3] - start;
            g_BarJudgeOffset = g_BeatTimes[t + 2] - start;
            TimingGauge_BuildTimes();
        }
    }

    /* D2: ahead beat (4 frames early) and the section countdown */
    if (g_BeatTimes[g_BeatAheadIndex] <= g_XaClock + 4) {
        g_BeatAheadIndex++;
        g_BeatAheadTick = 1;
        if (--g_SectionBeatsLeft <= 0)
            new_section(g_SectionTurn);
        hype();
    }

    /* D4: positions inside the beat and bar */
    xa = g_XaClock;
    t = g_BeatIndex;
    if (t > 0) {
        g_FramesSinceBeat = xa - g_BeatTimes[t - 1];
        g_FramesSinceBar = xa - g_BarStartFrame;
        g_FramesSinceAheadBeat = xa - (g_BeatTimes[g_BeatAheadIndex - 1] - 4);
    } else {
        g_FramesSinceBeat = xa;
        g_FramesSinceAheadBeat = xa + 4;
    }
    ah = g_BeatAheadIndex;
    g_BeatPosition = (ah << 8) + ((int)g_FramesSinceAheadBeat << 8) / (g_BeatTimes[ah] - g_BeatTimes[ah - 1]);

    /* D5: input (not in phase 7, Fever playback) */
    if (g_FlowStep == 7)
        return;
    t = g_GameType;
    h0 = (t == 2 || g_ActiveSide == 0) && t != 0;
    h1 = (t == 2 || g_ActiveSide != 0) && t != 0;
#if BAG2CE
    if ((u32)t < 3) {                                  /* CE: DEBUG CPU LEVEL overrides */
        h0 &= cpu_override(0) == 0xFF;
        h1 &= cpu_override(1) == 0xFF;
    }
#endif
    /* judgement frame: the bar's 4th beat minus the good window */
    bb = g_BarBeat;
    jt = g_BeatTimes[bb + 3];
    if (jt < g_SideAnim[0].field_0x00)
        jt = g_BeatTimes[bb + 7];
    jt -= g_JudgeWindowGood;
    if (g_SideAnim[h1].field_0x04 < jt && jt <= g_XaClock) {
        g_SideAnim[0].steps_latched = g_SideAnim[0].steps_entered;
        g_SideAnim[1].steps_latched = g_SideAnim[1].steps_entered;
    }
#if BAG2CE /* CE: the timing feedback records around the retail calls (hooks 8009AC6C/88, 8009ACA4/C0) */
    if (h0) CE_TimingRead(0, g_MatchSide[0].command_id, jt);
    else    CE_TimingCpu(&g_MatchSide[0], &g_SideAnim[0]);
    if (h1) CE_TimingRead(1, g_MatchSide[1].command_id, jt);
    else    CE_TimingCpu(&g_MatchSide[1], &g_SideAnim[1]);
#else
    if (h0) PadJudge_ReadBar(0, g_MatchSide[0].command_id, jt);
    else    Cpu_AdvanceCommandInput(&g_MatchSide[0], &g_SideAnim[0]);
    if (h1) PadJudge_ReadBar(1, g_MatchSide[1].command_id, jt);
    else    Cpu_AdvanceCommandInput(&g_MatchSide[1], &g_SideAnim[1]);
#endif
    decay_timers();
    Match_JudgeBar(h0, h1);                            /* D6 */
}

/* F, step 0: the two intro poses (clips 0x67/0x68), some with a pose of their own */
static void intro_poses(void)
{
    MATCH_BSS;
    int s;
    u8 st;
    for (s = 0; s < 2; s++)
        g_IntroPose[s] = rand() & 1;
    if ((u16)g_GameType < 3 && g_BaseCharacter[g_Actors[0].actor[4]] == g_BaseCharacter[g_Actors[1].actor[4]] &&
        g_IntroPose[0] == g_IntroPose[1])
        g_IntroPose[1] ^= 1;
    for (s = 0; s < 2; s++) {
        u8 ch = g_Actors[s].actor[4];
        u8 pose = g_IntroPose[s] += 0x67;
        SideAnim *J = &g_SideAnim[s];
        if ((ch == 1 && pose == 0x68) || ((ch == 8 || ch == 0x11) && pose == 0x67) ||
            ((ch == 2 || ch == 0x0D) && pose == 0x68)) {
            J->clip_param = -1;
            J->next_clip = pose;
            if (ch == 2) J->pending_event = 0x4B0;
            else if (ch == 0x0D) J->pending_event = 0x8FD;
            g_SideAnimCtrl[0x0D] = 1;
            g_SideAnimCtrl[0xA5] = 1;
        }
    }
    st = *g_StageObject;
    if (st != 9 && st != 5 && st != 0x0A && st != 1)
        LoopSfx_FadeUp_N(6, 0x2D);
}

/* F: the Ready / GO sequence before the first scored beat */
static void ready_go(void)
{
    MATCH_BSS;
    int s, t = g_BeatTimes[g_ChartSections[-1]] - g_XaClock;   /* frames to the intro's end */
    switch (g_ReadyGoStep) {
    case 0:
        intro_poses();
        g_ReadyGoStep = 1;
        /* fall through */
    case 1:
        if (t < 0x1E4) {
            for (s = 0; s < 2; s++) {
                g_SideAnim[s].clip_param = CLIP_HOLD;
                g_SideAnim[s].next_clip = g_IntroPose[s];
            }
            g_ReadyStarted = 1;
            g_ReadyGoSfxIndex = 0;
            g_ReadyGoFrames = 0;
            Sfx_Play(0x4000, -1, -1, -1);
            LoopSfx_FadeDown_N(0x32, 0x0F);
            g_ReadyGoStep = 2;
        }
        break;
    case 2: {
        u8 i;
        g_SideAnimCtrl[0x0D] = 0;
        g_SideAnimCtrl[0xA5] = 0;
        g_ReadyGoFrames += g_FrameStep;
        i = g_ReadyGoSfxIndex;
        if (i < 2 && g_ReadyGoFrames >= ReadyGo_SfxTime[i]) {
            g_ReadyGoSfxIndex = i + 1;
            Sfx_Play(ReadyGo_SfxId[i], -1, -1, -1);
        }
        if (g_CommandsStarted != 0)
            g_ReadyGoStep = -1;
        break;
    }
    }
    if (g_ReadyGoStep >= 0)
        for (s = 0; s < 2; s++)                        /* idle clip 0x6A once a clip ends */
            if ((Actor_GetAnimStatus(CTRL(s)) & 1) && g_SideAnim[s].next_clip < 0)
                set_clip(&g_SideAnim[s], 0x6A);
#if BAG2CE
    CE_IntroHud(t);                                    /* CE: READY / GO / STAGE n and the song title */
#else
    if (t > 0) {                                       /* retail: GO, READY, or the 1P stage number */
        if (g_BeatIndex > 0 && g_SectionBeatsLeft < 2)
            Hud_DrawGo_N();
        else if (g_BeatIndex > 0 && g_SectionBeatsLeft < 5)
            Hud_DrawReady_N();
        else if (g_GameType == 1 && t >= 0x0F && t < 0x258)
            Hud_DrawStageNumber_N(g_StagesCleared + 1);
    }
#endif
}

/* H: phase 7, Fever Time or the shared dance. Returns the next sub-step, or -1 for none. */
static int fever(void)
{
    MATCH_BSS;
    int i, w;
    u8 *a;
    switch (g_FlowSubStep) {
    case 1:
        if (g_FeverMode != 1) {
            /* shared dance: the other side's actors take the dancer's placement */
            int base = 0, r;
            for (i = 0; i < 2; i++) {
                u8 *d = g_FeverDancer;
                u8 *o = ((u8 **)g_Actors)[(d[5] ^ 1) * 2 + i];
                if (o != 0) {
                    *(u32 *)(o + 0x824) = *(u32 *)(d + 0x824);
                    *(u32 *)(o + 0x828) = *(u32 *)(d + 0x828);
                    *(u32 *)(o + 0x82C) = *(u32 *)(d + 0x82C);
                    *(u32 *)(o + 0x820) = *(u32 *)(d + 0x820);
                }
            }
            if ((g_Actors[0].actor[4] == 0x0A || g_Actors[0].actor[4] == 0x0E) &&
                (g_Actors[1].actor[4] == 0x0A || g_Actors[1].actor[4] == 0x0E))
                base = 10;
            r = rand();
            g_FeverWaitFrames = 0;
            g_FlowSubStep = 2;
            g_SideAnim[0].clip_param = g_SideAnim[1].clip_param = g_BeatTimes[32] - g_BeatTimes[0];
            r = base + (r % 3) * 2 + 0xB4;
            g_SideAnim[0].next_clip = r;
            g_SideAnim[1].next_clip = r + 1;
            return -1;
        }
        /* Fever Time: the winner dances a routine clip */
        {
            int r = rand();
            w = g_MatchWinner - 1;
            a = g_Actors[w].actor;
            g_SideAnim[w].next_clip = r % g_FeverClipCount[a[4]] + 0xA0;
            g_SideAnim[w].clip_param = g_BeatTimes[32] - g_BeatTimes[0];
        }
        if (a[4] == 0x0B)
            Actor_SendEvent(a, 0x848);
        if (*g_StageObject == 0x0B) {
            w = (g_MatchWinner - 1) ^ 1;
            a = g_Actors[w].actor;
            if (a[4] == 0x0B && g_Stage11Side == w) {
                g_SideAnim[w].next_clip = 0;
                g_SideAnim[w].clip_param = g_BeatTimes[4] - g_BeatTimes[0];
                a[3] = 0;
                Actor_SendEvent(g_Actors[w].actor, 0x852);
            }
        }
        return 3;
    case 2:
        /* shared dance: 60 frames after P1's clip ends, the loser reacts (0xBA) */
        if (!(Actor_GetAnimStatus(CTRL(0)) & 1))
            return -1;
        if ((g_FeverWaitFrames += g_FrameStep) < 0x3C)
            return -1;
        if (g_MatchWinner == 1) set_clip(&g_SideAnim[1], 0xBA);
        else if (g_MatchWinner == 2) set_clip(&g_SideAnim[0], 0xBA);
        return 3;
    case 3:
        if (g_FeverMode == 1) {
            for (i = 0; i < g_FrameStep; i++)
                if ((rand() & 0x3F) == 0)
                    Hiro_PlayVoice_N(g_MatchWinner - 1);
            w = g_MatchWinner - 1;                     /* not masked: the original's address math */
        } else
            w = (g_MatchWinner - 1) & 1;
        return Actor_GetAnimStatus(CTRL(w)) & 1 ? 4 : -1;
    }
    return -1;
}

void Match_Frame(void)
{
    MATCH_BSS;
    int s;

    /* A. paused */
    if (g_PauseActive != 0) {
        Exe_FrameUpdateA();
        Exe_FrameUpdateB();
        Pause_UpdateMenu_N();
        return;
    }

    /* B. phase step (retail: MatchPhase_JumpTable 0x8008F7D4) */
    switch (g_FlowStep) {
    case 0:
        Match_StartMusic_N();
        if (g_MatchMusicStarted == 0)
            return;                                    /* nothing else runs until the music plays */
        break;
    case 1: Match_WaitIntroTime_N(); break;
    case 2: Match_WaitBeatIndex_N(); break;
    case 3: Match_WaitBeatPassed_N(); break;
    case 4: MatchEnd_DecideWinner_N(); break;
    case 5: MatchEnd_WaitIdleAndBranch_N(); break;
    case 6: FeverTime_Begin(); break;
    case 7: FeverTime_Update_N(); break;
    case 9: Match_SetExitPhase(); break;
    }

    /* C. per-frame one-shot flags; the x2 bonus bars latch once */
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_HypeLevelUpTick = 0;
    g_HypeVoiceTick = 0;
    g_SideAnim[0].cur_clip = -1;
    g_SideAnim[1].cur_clip = -1;
    if (g_BonusLatched == 0 && g_LampMatchPlayers < 0) {
        g_BonusLatched = 1;
#if BAG2CE
        Groove_Latch(g_LampMatchLatched);   /* retail: 8 double bars per matched side; NEW CE 2026-11-25 (REBALANCE,
                                             * user decision): the draw's winner gets CB_GROOVE_PRIZE_BARS and a level */
#else
        if (g_LampMatchLatched & 1)          /* retail: 8 double bars per matched side */
            g_BonusBars[0] = 8;
        if (g_LampMatchLatched & 2)
            g_BonusBars[1] = 8;
#endif
    }

    /* D. the beat engine, only in phases 2, 3 and 7 while the song lasts */
    if (g_ChartTotalBeats < g_BeatIndex || ((u32)(g_FlowStep - 2) > 1 && g_FlowStep != 7)) {
        g_FramesSinceBeat = 0;
        g_FramesSinceAheadBeat = 0;
        g_SectionTurn = 0;
        g_TurnOwner = 0;
        g_TurnOwner2 = 0;
        g_NextSectionType = 0;
        g_NextSectionBeats = 0;
        decay_timers();
    } else
        beat_engine();

    /* E. the command bars (until the match is finished) */
    if (g_MatchFinished == 0) {
        for (s = 0; s < 2; s++) {
            if (g_CommandsStarted == 0 || (g_SectionTurn & (s + 1))) {
                u8 ch = g_Actors[s].actor[4];
                if (ch != 0xFF) {
                    u16 id = g_MatchSide[s].command_id;
                    int row = ch * 8 + g_PlayerCommandMode[s] * 2 + s;
                    const u16 *seq = id < 50 ? g_CommandTableShort[row][id] : g_CommandTableLong[row][id - 50];
#if BAG2CE
                    u8 mode = CE_TimingMode;
                    u32 *icons = g_PrimNextPtr;
                    if (Combat_Gravity(s) > 1)           /* NEW CE: a rotated row hides the timing feedback */
                        CE_TimingMode = 0;
#endif
                    Hud_DrawCommandRow_N(s ? 0x11D : 0x1E, 0x71, seq, s);
#if BAG2CE
                    Combat_Row(s, seq, icons);           /* NEW CE: the status module's row hook (P4) */
                    CE_TimingMode = mode;
#endif
                }
            } else
                g_SideAnim[s].input_gauge_x = -1;
        }
        Hud_AddResetDrawMode_N();
        for (s = 0; s < 2; s++)
            if (g_SideAnim[s].gauge_flash_timer > 0)
                g_SideAnim[s].gauge_flash_timer -= g_FrameStep;
    }

    /* F. Ready / GO */
    if (g_ReadyGoStep >= 0)
        ready_go();

    /* G. phase 4, song end: idle poses, then the result poses */
    if (g_FlowStep == 4) {
        if (g_FlowSubStep < 3) {
            int mask = 0;
            for (s = 0; s < 2; s++) {
                int st = Actor_GetAnimStatus(CTRL(s));
                if (st & 1) {
                    mask |= s + 1;
                    if (!(st & 2)) set_clip(&g_SideAnim[s], 0x6A);
                }
            }
            if (g_GameType == 3 && (mask & (g_ActiveSide + 1)))
                g_FlowStep = 5;
        } else if (g_FlowSubStep >= 6) {
            u8 *stage = g_StageObject;
            for (s = 0; s < 2; s++) {
                u8 st = *stage;
                if (st != 0 && st != 5 && st != 3 && st != 0x0B) {
                    *(s32 *)(CTRL(s) + 0x38) = 0x7FFFFFFF;
                    *(s32 *)(CTRL(s) + 0x84) = 0x7FFFFFFF;
                }
                set_clip(&g_SideAnim[s], g_ResultClip[s]);
            }
            g_FlowStep = 5;
            g_ResultPosesStarted = 1;
        }
    }

    /* H. phase 7, Fever */
    if (g_FlowStep == 7) {
        int next = fever();
        if (next >= 0)
            g_FlowSubStep = next;
    }

    /* J. flush the animation requests, the queued voice and the HUD */
    Exe_FrameUpdateA();
    Exe_FrameUpdateB();                                /* includes the dancers' light update */
    for (s = 0; s < 2; s++) {
        u8 *actor = g_Actors[s].actor;
        MatchSide *S = &g_MatchSide[s];
        SideAnim *J = &g_SideAnim[s];
        if (g_GameType == 3 && s != g_ActiveSide)
            continue;
        if (!(*g_StageObject == 0x0B || g_FeverMode == 2 || g_FlowStep != 7 || g_FlowSubStep < 2 ||
              s == g_MatchWinner - 1))
            continue;                                  /* Fever: only the dancer animates */
        if (S->force_clip >= 0) {
            Actor_RequestClip(CTRL(s), 5, S->force_clip, 0x1000, CLIP_HOLD);
            S->force_clip = -1;
        } else if (J->next_clip >= 0) {
            int ev;
            Actor_RequestClip(CTRL(s), 1, J->next_clip, 0x1000, J->clip_param);
            J->cur_clip = J->next_clip;
            ev = J->pending_event;
            J->next_clip = -1;
            if (ev > 0) {
                Actor_SendEvent(actor, ev);
                J->pending_event = 0;
            }
        } else
            Actor_RequestClip(CTRL(s), 0, 0, 0x1000, 0);
    }
    Sfx_PlayQueuedOnBeat_N();
    g_ScorePanelPulse[0] = g_BonusBars[0] != 0;
    g_ScorePanelPulse[1] = g_BonusBars[1] != 0;
    Hud_DrawMatchOverlay_N();
}
