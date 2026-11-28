/* match_setup.c -- three match setup / CPU routines of Game Flow as compiled C (2026-11-18, for space).
 *
 * ORIGINAL LOGIC, RECONSTRUCTED, read instruction by instruction against the retail bytes:
 *   Match_ResetState        0x80099748..0x8009999B  -> Match_Reset
 *   Chart_Load              0x8009999C..0x80099B5B  -> Chart_Read
 *   Cpu_AdvanceCommandInput 0x80099DC0..0x8009A057  -> Cpu_StepInput (and its switch table 0x8008F7BC[6])
 * The native entries stay (j-veneers to these bodies), so every caller, native or compiled, is unchanged.
 * Readable walk-through: decomp/game_flow/readable/game_flow/match_end_vs_practice.c.
 * Checked by tools/test_match_judge_decomp.py (MatchSetupDifferential).
 *
 * CE ADAPTATIONS that were in the native bytes and are kept:
 *   - Match_ResetState: MatchSide.cpu_level = the side's Options DEBUG CPU LEVEL override (exe 800527FC + side,
 *     0xFF = OFF) or g_CpuLevel (tools/options_menus/cpu_level.py, 2026-10-28, 80099804 and 800998E0..80099947);
 *     its Command_SelectNext call is Combat_ResetThenSelect (combat rebalance, 2026-11-18, hook 80099958);
 *   - Chart_Load: its TimingGauge_ScaleToPixels call is CE_TimingScale (timing HUD, hook 80099B20);
 *   - Cpu_AdvanceCommandInput: the miss chance uses the side's own cpu_level (80099E70) instead of g_CpuLevel.
 */
#include "../readable/bag2_game_flow_types.h"
#include "match_bss.h"
#include "bag2ce.h"                     /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "combat.h"

#define g_ChartDuration      AT(s16, 0x8005FB44u)
#define g_CpuLevel           AT(u8, 0x8005FB51u)
#define g_BonusLatched       AT(u8, 0x8005FB52u)
#define g_ReadyStarted       AT(u8, 0x8005FB53u)
#define g_FramesSinceBar     AT(s16, 0x8005FB54u)
#define g_ChartFirstBeatFrame AT(s16, 0x8005FB5Au)
#define g_TurnOwner2         AT(u8, 0x8005FB5Cu)
#define g_BeatIndex          AT(s16, 0x8005F7C0u)
#define g_BarJudgeOffset     AT(s16, 0x8005F7CAu)
#define g_ChartScoringBeats  AT(s16, 0x8005F7D8u)
#define g_BeatTick           AT(u8, 0x8005FB40u)
#define g_ScorePanelPulse    ARR(u8, 0x8005FB42u)
#define g_SoloSectionCount   AT(u8, 0x8005FBA0u)
#define g_ChartCursor        AT(s16 *, 0x8005FBACu)
#define g_FeverMode          AT(u8, 0x8005FBB0u)
#define g_BeatPosition       AT(s32, 0x8005FBB4u)
#define g_BarTick            AT(u8, 0x8005FBC9u)
#define g_ResultPosesStarted AT(u8, 0x8005FBCAu)
#define g_ChartIntroBeats    AT(s16, 0x8005FBCCu)
#define g_BeatAheadTick      AT(u8, 0x8005FBF6u)
#define g_MatchFinished      AT(u8, 0x8005FC02u)
#define g_PauseActive        AT(u8, 0x8005FC07u)
#define g_NextSectionBeats   AT(u8, 0x8005FC0Au)
#define g_BarStartFrame      AT(s16, 0x8005FC0Eu)
#define g_ReadyGoStep        AT(u8, 0x8005FC80u)
#define g_UnknownFC81        AT(u8, 0x8005FC81u)   /* cleared with the Ready/GO step; no other reader here */

extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern const s16 *const g_ChartTable[];      /* @0x8004F280 [chart] header {first beat frame, duration, beats, intro} */
extern const u8  CpuTiming_VariantCount[];   /* @0x8009ED90 [command length - 2] */
extern const u16 CpuTiming_Thresholds[];     /* @0x8009ED2C rows per command length, in 1/1024 beat */

extern int  rand(void);                      /* exe 8004B5DC */
extern void PadJudge_ResetSides(void);       /* exe 80012084 */
extern void TimingGauge_BuildTimes(void);    /* Game Flow 80097C40, native */
extern void CE_TimingScale(int centre_x);    /* timing_display.c: then TimingGauge_ScaleToPixels */
extern void TimingGauge_ScaleToPixels(int centre_x);   /* Game Flow 80097C98, native (retail Chart_Load's call) */
extern void Command_SelectNext(void);        /* Game Flow 80099280 (command_select.c; retail Match_ResetState's call) */

/* 80099748 */
void Match_Reset(void)
{
    MATCH_BSS;
    int s;
    u8 level;
    g_ReadyGoStep = 0;
    g_FeverMode = 0;
    g_PauseActive = 0;
    g_QueuedBeatSound = -1;
    g_ReadyStarted = 0;
    g_ResultPosesStarted = 0;
    g_UnknownFC81 = 0;
    g_MatchFinished = 0;
    g_BonusLatched = 0;
    level = g_CpuLevel;
    for (s = 0; s < 2; s++) {
        MatchSide *p = &g_MatchSide[s];
        u32 end, o;
        g_Score[s] = 0;
        g_BonusBars[s] = 0;
        g_ScorePanelPulse[s] = 0;
        g_ScoreFlashRequest[s] = 0;
        g_ScoreShakeRequest[s] = 0;
        g_BigMoveCount[s] = 0;
        g_GoodCount[s] = 0;
        g_DanceRateTotal[s] = 0;
        g_PerfectCount[s] = 0;
        g_JustCommandTotal[s] = 0;
        g_MatchWinner = 0;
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
        p->attack_power = 0;
        p->cpu_variant = 0;
        for (o = 0; o < 13; o++)                     /* special_used_a/b/c, +0x09..+0x15 */
            ((u8 *)p)[9 + o] = 0;
#if BAG2CE
        /* CE: the DEBUG CPU LEVEL override (exe 800527FC + side), read through an address the relink
         * does not take for a VsNames reader (as cpu_level.c and combat.c do) */
        __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
        o = *(volatile u8 *)(end - 0x44 + s);
        p->cpu_level = o != 0xFF ? o : level;
#else
        (void)end; (void)level;
        p->cpu_level = 0;                            /* retail: cleared (the CPU judge reads g_CpuLevel) */
#endif
    }
#if BAG2CE
    Combat_ResetThenSelect();                        /* CE: meter reset, then Command_SelectNext */
#else
    Command_SelectNext();                            /* retail 80099958 */
#endif
    PadJudge_ResetSides();
    g_SideAnim[0].input_gauge_x = -1;
    g_SideAnim[1].input_gauge_x = -1;
}

/* CE (candidate merge 2026-11-20, tools/song_charts.py): a song's own chart. ChartFor (exe, the cleared XA-name
 * block C) takes a0 = chart and v0 = g_ChartTable[chart] and returns v0 = the chart to load: the table's, or the
 * arcade song's own chart copied into ChartBuf. On the candidate the final link rewrote retail Chart_Load's table
 * read to call it; here Chart_Load is this C, so the call is made here and the link only checks it. ChartFor
 * reads the CD and calls Song_Pick: every caller-saved register is clobbered. */
#if BAG2CE
extern char ChartFor[];                             /* @0x80048F50 */
static const s16 *chart_for(int chart, const s16 *h)
{
    register int a0 __asm__("$4") = chart;
    register const s16 *v0 __asm__("$2") = h;
    __asm__ volatile ("jal ChartFor" : "+r"(v0), "+r"(a0) :
                      : "$1", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                        "$24", "$25", "$31", "hi", "lo", "memory");
    return v0;
}
#endif

/* 8009999C: the chart's header and its beat-time table */
void Chart_Read(int chart)
{
    MATCH_BSS;
#if BAG2CE
    const s16 *h = chart_for(chart, g_ChartTable[chart]);
#else
    const s16 *h = g_ChartTable[chart];               /* retail: the table's chart */
#endif
    s16 start = h[0], dur = h[1], beats = h[2], intro = h[3];
    int i, acc = beats / 2;
    g_ChartCursor = (s16 *)h + 4;
    g_ChartSections = (s16 *)h + 4;
    g_ChartFirstBeatFrame = start;
    g_ChartTotalBeats = beats;
    g_ChartDuration = dur;
    g_ChartScoringBeats = beats - intro;
    g_ChartIntroBeats = intro;
    for (i = 0; i < 0x1B0; i++) {
        g_BeatTimes[i] = start + acc / beats;        /* traps if the chart has no beats, as the original */
        acc += dur;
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
    g_BarFrames = g_BeatTimes[4] - g_BeatTimes[0];
    g_BarJudgeOffset = g_BeatTimes[3] - g_BeatTimes[0];
    TimingGauge_BuildTimes();
#if BAG2CE
    CE_TimingScale(0xB6);                            /* CE: retail TimingGauge_ScaleToPixels(0xB6) */
#else
    TimingGauge_ScaleToPixels(0xB6);                 /* retail 80099B20 */
#endif
    g_BeatTick = 0;
    g_BeatAheadTick = 0;
    g_JudgeTick = 0;
    g_BarTick = 0;
    g_CommandsStarted = 0;
}

/* first row of each command length's thresholds in CpuTiming_Thresholds (lengths 2..7; variants x
 * (length - 1) entries; retail selected them through the switch table 0x8008F7BC) */
static const u8 cpu_rows[6] = {0, 4, 12, 16, 28, 44};

/* 80099DC0: a CPU side enters the buttons before its command's final one on beat-relative thresholds,
 * and may slip (steps -1) at random. */
void Cpu_StepInput(MatchSide *cmd, SideAnim *ctl)
{
    MATCH_BSS;
    int i, st, len;
    if (cmd->cpu_variant == 0 && cmd->command_len >= 2)
        cmd->cpu_variant = rand() % CpuTiming_VariantCount[cmd->command_len - 2] + 1;
    for (i = 0; i < g_FrameStep; i++) {
#if BAG2CE
        if (rand() % ((cmd->cpu_level + 50) * 8) <= 0)   /* CE: the side's own level */
#else
        if (rand() % ((g_CpuLevel + 50) * 8) <= 0)       /* retail 80099E70: the global CPU level */
#endif
            ctl->steps_entered = -1;
        /* NEW CE (plan 6.4): Gravity's CPU slip moved to Pander's effect module (its row hook) in the P4 space
         * round, 2026-11-22 */
    }
    ctl->gauge_flash_req = 0;
    st = ctl->steps_entered;
    len = cmd->command_len;
    if (st < 0 || st >= len - 1 || len < 2)
        return;
    /* No command is longer than 7 buttons; for longer ones the original compares with an uninitialised
     * register (its caller's s2). This code does not advance there. */
    if (len > 7)
        return;
    if ((g_BeatPosition & 0x3FF) >= CpuTiming_Thresholds[cpu_rows[len - 2] + (cmd->cpu_variant - 1) * (len - 1) + st])
        ctl->steps_entered = st + 1;
}
