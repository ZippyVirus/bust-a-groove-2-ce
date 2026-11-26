/* match_judge.c -- Match_UpdateFrame section D6 (the once-per-bar judgement) as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED. Retail Game Flow (BUST2.BIN entry 4), Match_UpdateFrame
 * 0x8009A058, instructions 0x8009AD30..0x8009C5FB: the bar-judgement test, PadJudge_FinishBar,
 * attack situation (D6a), per-side judgement and CPU decisions (D6b), attack resolution (D6c),
 * launches (D6d), streaks, voices and score (D6e), flight timers and Command_SelectNext (D6f).
 * Read instruction by instruction against the current Studio bytes (2026-11-17) and checked
 * by tools/test_match_judge_decomp.py (unicorn: these compiled bytes against the native block,
 * randomised state, all written RAM and the ordered callee list must be equal).
 *
 * CE ADAPTATIONS that were already in the native bytes and are kept here:
 *   - the human flags come in as arguments (native: s2/s3, saved at sp+0x94/0x95 by
 *     tools/options_menus/cpu_level.py, 2026-10-28) and the CPU judgement test is
 *     "game type < 3 and this side is not human" (DEBUG CPU LEVEL overrides);
 *   - the CPU reads its own MatchSide.cpu_level instead of retail g_CpuLevel;
 *   - the next-command call goes through CE_TimingNext (decomp/timing_display), which
 *     records timing feedback and then calls the native Command_SelectNext.
 *
 * Entered from a five-instruction stub at 0x8009AD30 (tools/timing_display.py D6_STUB);
 * the native code after the block (section E at 0x8009C69C) reads no register or stack slot
 * that the block wrote (liveness: notes/combat_rebalance_20261117/tools/liveness.py).
 *
 * Globals are PRELINK addresses, bound as address-marked externs so that each access has its
 * own %hi/%lo pair for the CE relink (tools/relayout.py, docs/C_SOURCE_WORKFLOW.md).
 */
#include "../readable/bag2_game_flow_types.h"

#include "match_bss.h"
#include "bag2ce.h"      /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "combat.h"     /* NEW CE: combat rebalance meter (Phase 1) */
/* Outside that span: their own address-marked externs. */
extern s32 g_XaClock;             /* @0x8008A354 */
extern s16 g_SfxSide;             /* @0x80080676 */
/* Character tables (main executable). The relink moves the first two (tools/native_tables.py
 * HitReactionClip, VoiceGroup) and remaps these references by data flow. */
extern const u8  g_HitReactionClip[][2]; /* @0x800527D0 {clip, effect} per attacker id */
extern const u8  g_VoiceGroup[];         /* @0x80052698 */
extern const u8  g_EndPoseCount[];       /* @0x80052B48 */
extern const u16 g_CommandPoints[];      /* @0x800526F0 */
extern const u8  g_SpecialStartIds[24];  /* @0x8004ED94 */
/* Game Flow data */
extern const u16 Voice_BigMoveB[3];        /* @0x8009ED98 */
extern const u16 Voice_BigMoveA_Group1[4]; /* @0x8009EDA0 */
extern const u16 Voice_BigMoveA_Other[3];  /* @0x8009EDA8 */
extern const SpecialClipEntry SpecialClipMap[]; /* @0x8009EDB8 {cmd, bars, clip, 0}, bars 0 ends */

/* ---- callees ----------------------------------------------------------------------------- */
extern void PadJudge_FinishBar(int side, int command);   /* exe 80011F00 */
extern void Actor_SendEvent(void *actor, int event);     /* exe 80030600 */
extern void Actor_StartEffect(void *actor, int id);      /* exe 80019AE0 */
extern int  rand(void);                                  /* exe 8004B5DC */
extern void Sfx_Play(int id, int a, int b, int c);       /* exe 8002D230 */
extern void Score_UpdateTier(int side);                  /* Game Flow 800986A8 */
extern void Dancer_StartVibration(void *actor);          /* Game Flow 800976AC */
extern void CE_TimingNext(void);                         /* timing_display.c, then Command_SelectNext */
extern void Command_SelectNext(void);                    /* Game Flow 80099280 (retail D6's last call, 8009C5EC) */
#if BAG2CE
#define CPU_LEVEL (S->cpu_level)                         /* CE: each side's level (DEBUG CPU LEVEL) */
#else
#define CPU_LEVEL g_CpuLevel                             /* retail: the one global level */
#define g_CpuLevel AT(u8, 0x8005FB51u)
#endif

#define CMD_JAMMER  0x6E
#define CMD_DODGE   0xAA
#define CMD_REFLECT 0xAC
#define CLIP_WASTED 0x7B

static int is_two_bar(int c)
{
    return c == 0x2A || c == 0x28 || c == 0x24 || c == 0x1E || c == 0x16 ||
           c == 0x10 || c == 0x0A || c == 0x04 || c == 0x81;
}

static int big_move_voice(const u8 *actor)
{
    if (g_VoiceGroup[actor[4]] == 1)
        return Voice_BigMoveA_Group1[rand() & 3];
    return Voice_BigMoveA_Other[(u32)rand() % 3];
}

/* NEW CE guard (2026-11-22): a count of 0 (retail ids 18/19 before Frida's entry, tools/frida_hamm_ids.py edit 7)
 * gives the first pose instead of dividing by zero: the pool is built without zero-division traps, so the retail
 * expression gave a garbage clip that stopped the game in the clip routine (Frida as P2). */
static int end_pose(const u8 *actor)
{
#if BAG2CE
    int n = g_EndPoseCount[actor[4]];
    return (n ? rand() % n : 0) + 0x65;
#else
    return rand() % g_EndPoseCount[actor[4]] + 0x65;   /* retail */
#endif
}

/* D6b, the CPU part: decide what a CPU side entered this bar. */
static void cpu_judge(int s, MatchSide *S, SideAnim *J, u8 *actor, int incoming, int classic)
{
    MATCH_BSS;
    int v;
    J->input_time = 0;
    if ((int)J->steps_entered < (int)S->command_len - 1 ||
        (actor[4] == 6 && actor[0] == 0 && g_BeatAheadIndex >= 0x38)) {
        J->entered_cmd = 0;
        /* Pander as the campaign boss (actor[0] == 0) fails on purpose late in the song. */
        if (actor[4] == 6 && actor[0] == 0 && g_BeatAheadIndex >= 0x38)
            Actor_SendEvent(actor, 0x640);
        return;
    }
    J->entered_cmd = S->command_id;
    J->first_mask = S->first_mask;
    S->result_kind = 1;
    /* CE: S->cpu_level per side (retail g_CpuLevel): CPU_LEVEL. */
    if (rand() % ((CPU_LEVEL >> 2) + 0x5A) < 0x47)
        J->timing_offset = g_JudgeWindowGood;
    else {
        J->timing_offset = g_JudgeWindowPerfect;
        S->perfect = 1;
    }
    /* NEW CE (user amendment 2026-11-23): under REVISED rules a CPU answers with chance (level + CB_CPU_ANSWER_ADD)
     * / 200; retail (and CLASSIC) + 0x3C, 80% at level 100, set when a Good answer still lost points. */
    if (incoming && rand() % 200 < CPU_LEVEL + (classic ? 0x3C : CB_CPU_ANSWER_ADD)) {
        /* answer the incoming attack: Dodge or Jammer */
        v = (CPU_LEVEL + 0x32 < rand() % 0x118) ? CMD_DODGE : CMD_JAMMER;
        /* NEW CE (plan 7.3, Rebalance): against a heavy, a CPU that read it answers with R2 (Block or Dodge)
         * instead of R1 with probability level / 128. 2026-11-20 (user spec s65): chosen without looking at its
         * own timing roll above, so a Good answer is a Block and only a Just one is a Dodge (until then the switch
         * was made only after a Good roll, as if the CPU knew its timing before choosing). The incoming attack
         * is the opponent's or its own reflected. */
        if (!classic && v == CMD_JAMMER &&
            CE_Combat[incoming == 1 ? s ^ 1 : s].flight == 2 && (rand() & 127) < CPU_LEVEL)
            v = CMD_DODGE;
    } else {
        /* maybe start an attack in a "both" section */
        /* NEW CE (plan 7.3): Rebalance launches on Combat_CpuLaunch(s) in 32; Classic on 1 in 32 */
        if (g_SectionTurn != 3 || S->attack_stock == 0 || (rand() & 0x1F) >= (classic ? 1 : Combat_CpuLaunch(s)) ||
            rand() % 0x5A >= CPU_LEVEL + 0x1E)
            return;
        if (actor[4] == 6 && actor[0] == 0)
            return;                       /* Pander as the campaign boss never attacks */
        v = CMD_JAMMER;
    }
    J->entered_cmd = v;
    S->result_kind = 2;
}

void Match_JudgeBar(int human0, int human1)
{
    u8 human[2], idle[2], incoming[2], launch[2], counter[2], dodge[2], autohit[2];
    int result[2], bars[2];
    int s, tgt, pts, classic;
    MatchSide *S;
    SideAnim *J;
    u8 *actor;
    MATCH_BSS;

    if (g_FlowStep >= 4 || g_BarJudged != 0 ||
        g_XaClock < g_BeatTimes[g_BarBeat + 3] + g_JudgeWindowGood)
        return;

    human[0] = human0; human[1] = human1;
#if BAG2CE
    classic = Combat_Classic();                   /* NEW CE: DEBUG COMBAT RULES; Classic = vanilla below */
#else
    classic = 1;                                  /* retail: every !classic block below is NEW CE */
#endif
    if (human0) PadJudge_FinishBar(0, g_MatchSide[0].command_id);
    if (human1) PadJudge_FinishBar(1, g_MatchSide[1].command_id);

    /* ---- D6a. attack situation per side ---- */
    for (s = 0; s < 2; s++) {
        MatchSide *o = &g_MatchSide[s ^ 1];
        S = &g_MatchSide[s];
        idle[s] = S->attack_state == 0;
        incoming[s] = 0;
        if (o->attack_state != 0 && (o->attack_power & 1))
            incoming[s] = 1;              /* the opponent's attack is coming at this side */
        else if (S->attack_state != 0 && (S->attack_power & 1) == 0)
            incoming[s] = 2;              /* this side's own attack, reflected back */
        launch[s] = counter[s] = dodge[s] = autohit[s] = 0;
    }
    g_BarJudged = 1;
    g_JudgeTick = 1;

    /* ---- D6b. judge each side's bar ---- */
    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != g_ActiveSide)
            continue;                     /* Practice: result[]/bars[] of the idle side unused */
        S = &g_MatchSide[s]; J = &g_SideAnim[s]; actor = g_Actors[s].actor;

        if (S->recover_bars == 0) S->hit_flag_b = 0;
        if (S->recover_bars < 2)  S->last_attacker = 0xFF;
        S->hit_flag_a = 0; S->result_kind = 0; S->perfect = 0;
        J->next_clip = -1;
        if (S->recover_bars == 0) J->next_clip = 0;

        /* CE: CPU judgement when game type < 3 and the side is not human this frame. */
        if ((u16)g_GameType < 3 && !human[s] && S->sitout_bars == 0)
            cpu_judge(s, S, J, actor, incoming[s], classic);

        bars[s] = 1;
        S->miss = 0;
        J->judged_cmd = 0;
        if (S->sitout_bars == 0) {
            S->big_move = 0;
            g_DanceRateTotal[s]++;
            g_JustCommandTotal[s]++;
            if (J->input_time >= 0) {
                int c = J->entered_cmd, off = J->timing_offset;
                if (off < 0) off = -off;
                if (c == 0 || off > g_JudgeWindowGood) {
                    J->judged_cmd = -1;
                    S->miss = 1;
                } else {
                    J->judged_cmd = c;
                    S->result_kind = (c == CMD_JAMMER || c == CMD_DODGE) ? 2 : 1;
                    if (off <= g_JudgeWindowPerfect) {
                        S->perfect = 1;
                        g_PerfectCount[s]++;
                    }
                }
                if (J->judged_cmd == -1) {
                    /* miss: clip chain 0x7C..0x81, one step per consecutive miss */
                    J->judged_cmd = ((u16)S->last_result - 0x7Cu < 5) ? S->last_result + 1 : 0x7C;
                    if (actor[7] == 0 && (rand() & 7) == 0)
                        g_QueuedBeatSound = 0x108;
                } else {
                    g_GoodCount[s]++;
                }
            }
        }
        result[s] = J->judged_cmd;
        if (S->sitout_bars <= 0) {
            J->next_clip = result[s];
        } else {
            if (g_CommandsStarted == 0)
                J->next_clip = (g_SectionBeatsLeft < 4) ? 0 : -1;
            else if (g_SectionTurn != 3 && S->recover_bars == 0) {
                J->next_clip = 0;
                if (s == ((g_TurnOwner - 1) ^ 1)) J->next_clip = CLIP_WASTED;
            }
            result[s] = 0;
        }
        /* attack and dodge commands only count in a "both" section */
        if (g_SectionTurn != 3 && (result[s] == CMD_JAMMER || result[s] == CMD_DODGE)) {
            result[s] = 0;
            J->judged_cmd = 0;
            J->next_clip = CLIP_WASTED;
        }
        /* classify the response (not in the second bar of a two-bar move) */
        if (S->big_move == 0) {
            if (incoming[s] == 0) {
                if (result[s] == CMD_JAMMER)      /* NEW CE (Rebalance): light 1 or heavy 2 */
                    launch[s] = classic ? 1 : Combat_Intent(s, human[s]);
            } else if (classic) {                 /* Rebalance classifies in Combat_Resolve */
                s8 c = (s8)S->last_attacker;
                if (c == 7 || c == 0x0F || c == 6)            autohit[s] = 2;
                else if (result[s] == CMD_JAMMER && S->perfect) counter[s] = 1;
                else if (result[s] != CMD_DODGE)              dodge[s] = 2;   /* no defence */
                else if (!S->perfect)                         dodge[s] = 1;   /* imperfect dodge */
            }
        }
    }

    /* ---- D6c. resolve incoming attacks ---- */
    for (s = 0; s < 2; s++) {
        MatchSide *T;
        if (incoming[s] == 0) continue;
        tgt = (incoming[s] == 1) ? (s ^ 1) : s;   /* side that owns the attack */
        S = &g_MatchSide[s]; J = &g_SideAnim[s]; T = &g_MatchSide[tgt];
        if (!classic) {                           /* NEW CE: the Phase 2 defence matrix (plan 7.2, 9) */
            if (Combat_Resolve(s, tgt, result, bars))
                continue;
            counter[s] = 1;                       /* a Reflect: the vanilla code below sends it back */
        }
        if (counter[s]) {
            if (g_SectionBeatsLeft < 4) {         /* too late in the section: cancel */
                T->attack_state = 0;
                T->attack_power = 0;
                result[s] = 0;
                J->judged_cmd = 0;
                J->next_clip = CLIP_WASTED;
            } else {                              /* Just Jammer: send it back */
                u16 b3 = g_BeatTimes[g_BarBeat + 3];
                T->attack_state = 2;
                T->attack_power++;
                J->next_clip = CMD_REFLECT;
                result[s] = CMD_REFLECT;
                T->attack_timer = (u16)g_BeatTimes[g_BarBeat + 11] - b3;
                *(s16 *)(g_Actors[s].actor + 0x1726) = (u16)g_BeatTimes[g_BarBeat + 7] - b3;
                Actor_StartEffect(g_Actors[s].actor, 0x15);
            }
            continue;
        }
        T->attack_state = 0;
        if (dodge[s] < 2 && autohit[s] < 2) {
            if (dodge[s] != 0) {                  /* imperfect dodge */
                J->next_clip = 0xAB;
                pts = (T->attack_power - 1) * 40 + 200;
                g_Score[s] -= pts;
                g_Score[s ^ 1] += pts;
            }                                     /* Just Dodge: nothing lost */
        } else {
            if (dodge[s] >= 2) {                  /* no defence: hit */
                u8 ch = g_Actors[tgt].actor[4];
                int effect;
                S->hit_flag_a = 1; S->hit_flag_b = 1;
                result[s] = 0;
                S->last_attacker = ch;
                J->next_clip = g_HitReactionClip[ch][0];
                effect = g_HitReactionClip[g_Actors[tgt].actor[4]][1];
                if (effect) Actor_StartEffect(g_Actors[s].actor, effect);
                bars[s] = 3;
                S->recover_bars = 3;
            } else {                              /* autohit: last attacker 6, 7 or 15 */
                u8 ch = g_Actors[tgt].actor[4];
                if (ch != 7 && ch != 0x0F && ch != 6) {
                    int effect;
                    S->hit_flag_a = 1; S->hit_flag_b = 1;
                    effect = g_HitReactionClip[ch][1];
                    if (effect) Actor_StartEffect(g_Actors[s].actor, effect);
                }
                if (g_Actors[s].actor[7] == 0)
                    Dancer_StartVibration(g_Actors[s].actor);
            }
            S->sitout_bars = 3;
            g_BonusBars[s] = 0;
            g_ScoreFlashRequest[s ^ 1] = 1;
            pts = (T->attack_power - 1) * 200 + 1000;
            g_Score[s] -= pts;
            g_ScoreShakeRequest[s] = 1;
            g_Score[s ^ 1] += pts;
            g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;
        }
        T->attack_power = 0;
    }
    /* scores never go below 0: the shortfall is taken back from the other side */
    if (g_Score[0] < 0) { int v = g_Score[0]; g_Score[0] = 0; g_Score[1] += v; }
    if (g_Score[1] < 0) { int v = g_Score[1]; g_Score[1] = 0; g_Score[0] += v; }
    Score_UpdateTier(0);
    Score_UpdateTier(1);

    /* ---- D6d. launch new attacks ---- */
    {
        int long_section = g_SectionBeatsLeft >= 4;
        u16 b3 = g_BeatTimes[g_BarBeat + 3], b11 = g_BeatTimes[g_BarBeat + 11];
        for (s = 0; s < 2; s++) {
            S = &g_MatchSide[s];
            idle[s] = S->attack_state == 0;
            if (launch[s] == 0) continue;
            /* NEW CE: no launch while the opponent is knocked down (plan 9.1; never under Classic) */
#if BAG2CE
            if (long_section && S->attack_stock != 0 && idle[s] && !CE_Combat[s ^ 1].kd_bars) {
#else
            if (long_section && S->attack_stock != 0 && idle[s]) {
#endif
                if (g_GameType != 3) {            /* Practice never spends stock */
#if BAG2CE
                    Combat_Spend(s, launch[s]);   /* NEW CE: was attack_stock--; the meter pays */
#else
                    S->attack_stock--;
#endif
                    S->attack_state = 1;
                    S->attack_power = 1;
                    S->attack_timer = b11 - b3;
                }
                continue;
            }
            result[s] = 0;                        /* refused: the bar is wasted */
            g_SideAnim[s].judged_cmd = 0;
            g_SideAnim[s].next_clip = CLIP_WASTED;
        }
    }

    /* ---- D6e. per-side result: special clips, voices, streaks, score ---- */
    for (s = 0; s < 2; s++) {
        int cmd, nbars, points = 0, i;
        u32 cmd_m1;
        if (g_GameType == 3 && s != g_ActiveSide) continue;
        S = &g_MatchSide[s]; J = &g_SideAnim[s]; actor = g_Actors[s].actor;
        nbars = bars[s];
        cmd = result[s];
        cmd_m1 = cmd - 1;

        if (is_two_bar(cmd)) {
            if (g_SectionBeatsLeft < 4) {         /* section ends: end pose instead */
                J->judged_cmd = 0;
                J->next_clip = end_pose(actor);
            } else {                              /* two-bar move: busy for two bars */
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
                    g_QueuedBeatSound = big_move_voice(actor);
                else if (cmd == 0x16 || cmd == 0x10 || cmd == 0x0A)
                    g_QueuedBeatSound = Voice_BigMoveB[(u32)rand() % 3];
            }
        } else if (cmd_m1 < 0x2A && g_SectionBeatsLeft < 4 && S->perfect && g_NextSectionType == 0) {
            J->next_clip = end_pose(actor);       /* judged_cmd is kept here */
        } else if ((rand() & 7) == 0) {
            u8 ch = actor[4];
            if ((ch == 4 && (cmd == 0x0C || cmd == 0x1A)) ||
                (ch == 2 && (cmd == 0x14 || cmd == 0x20)) ||
                (ch == 7 && (cmd == 0x0C || cmd == 0x22)))
                g_QueuedBeatSound = 0x106;
        }

        if (S->sitout_bars > 0)  S->sitout_bars--;
        if (S->recover_bars > 0) S->recover_bars--;

        if (cmd_m1 < 0x2A) {                      /* normal moves 1..42 */
            if (cmd == S->command_id && (u16)S->last_result - 1u < 0x2A)
                S->streak = S->streak + 1;
            else
                S->streak = 1;
            if (S->streak > 3) {
                int k = S->streak - 4;
                if (k > 4) k = 4;
                Actor_StartEffect(actor, k + 0x0F);
            }
        } else if ((u32)(cmd - 0x32) < 0x1F) {    /* special moves 50..80 */
            u32 k = cmd - 0x32;
            S->streak = S->streak + 1;
            for (i = 0; i < 24; i++)
                if (cmd == g_SpecialStartIds[i]) { S->streak = 1; break; }
            if (S->streak > 2) {
                Actor_StartEffect(actor, S->streak + 0x0F);
                if (S->streak > 3) {
                    g_SfxSide = s;
                    Sfx_Play(0x0F, -1, -1, -1);
                }
            }
            /* mark the special as used; QUIRK kept: both later groups write special_used_b */
            if (k < 3)
                S->special_used_a[k] = 1;
            else if ((u32)(cmd - 0x35) < 0x0C) {
                if ((cmd - 0x35) & 1) S->special_used_b[(cmd - 0x35) >> 1] = 1;
            } else if (((cmd - 0x41) & 3) == 3)
                S->special_used_b[(cmd - 0x41) >> 2] = 1;
            if (S->streak == 4)
                g_QueuedBeatSound = big_move_voice(actor);
        } else if ((u32)(cmd - 0x7C) < 6) {       /* miss chain */
            S->streak = cmd - 0x7B;
            if (actor[7] == 0) {
                if (S->streak == 2)      g_QueuedBeatSound = 0x109;
                else if (S->streak == 6) g_QueuedBeatSound = 0x107;
            }
        } else if (J->steps_latched < 0 ||
                   (cmd != CMD_DODGE && cmd != CMD_JAMMER && cmd != CMD_REFLECT)) {
            S->streak = 0;                        /* attacks and defences keep the chain */
        }

        /* score */
        if (cmd_m1 < 0x2A || (u32)(cmd - 0x32) < 0x1F) {
            points = g_CommandPoints[cmd];
            if (S->perfect) points += (cmd_m1 < 0x2A) ? 0x1E : 0x3C;
        } else if (cmd == 0x81) {
            points = 1;
        }
        if (g_BonusBars[s] != 0) points <<= 1;
#if BAG2CE
        g_Score[s] += Combat_Points(s, points, cmd);   /* NEW CE: curse and siphon (none under Classic) */
#else
        g_Score[s] += points;
#endif
        Score_UpdateTier(s);
#if BAG2CE
        Combat_OnAward(s, cmd);                   /* NEW CE: meter for a completed command (plan 5.2) */
#endif

        if (cmd < 0x2B || (u32)(cmd - 0x32) < 0x1F || (u32)(cmd - 0x7C) < 6) {
            S->last_result = cmd;
            S->last_perfect = S->perfect;
        } else if (J->steps_latched < 0 ||
                   (cmd != CMD_DODGE && cmd != CMD_JAMMER && cmd != CMD_REFLECT)) {
            S->last_result = 0;
            S->last_perfect = 0;
        }

        /* special-move clips are remapped by SpecialClipMap */
        if ((u16)J->next_clip - 0x32u < 0x1F) {
            const SpecialClipEntry *e;
            int found = 0;
            for (e = SpecialClipMap; e->bars != 0; e++)
                if (e->cmd == J->next_clip) {
                    nbars = e->bars;
                    J->next_clip = e->clip;
                    found = 1;
                    break;
                }
            if (!found) J->next_clip = -1;
        }
        /* clip length = nbars bars from the bar's fourth beat (signed halfwords here) */
        J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 3] - g_BeatTimes[g_BarBeat + 3];
    }

    /* ---- D6f. attack in flight: timer_0x24 = one bar; bonus bars; next commands ---- */
    for (s = 0; s < 2; s++)
        if (g_MatchSide[s].attack_state != 0)
            g_MatchSide[s].timer_0x24 = (u16)g_BeatTimes[g_BarBeat + 7] - (u16)g_BeatTimes[g_BarBeat + 3];
    if (g_BonusBars[0] != 0) g_BonusBars[0]--;
    if (g_BonusBars[1] != 0) g_BonusBars[1]--;
#if BAG2CE
    Combat_EndBar();                              /* NEW CE: knockdown countdown (none under Classic) */
    CE_TimingNext();                              /* CE: the timing feedback, then Command_SelectNext */
#else
    Command_SelectNext();
#endif
}
