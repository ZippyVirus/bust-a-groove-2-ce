/*
 * jammer_retail.c -- Game Flow side of a JAMMER (attack, command/clip 0x6E) in the UNTOUCHED USA retail game.
 * Component: Game Flow, BUST2.BIN entry 4 (sha256 2eef43bb...13da), payload at 0x8008F6C0
 * (payload sha256 31cc154083a65698beea50d2ac790dcb9aecf9a3f75d3052aa9ea26efdc70650).
 *
 * RETAIL ONLY. Written 2026-11-25 from notes/vanilla_jammer_20261125/static/e4_Match_UpdateFrame_8009A058.lst
 * (retail bytes). This is the jammer-relevant subset of Match_UpdateFrame 8009A058 (sections D6a..D6f and J);
 * readable/game_flow/match_update_frame.c is the whole routine but was checked against CE bytes and carries CE
 * changes (human[] flags at 8009AD94.., per-side cpu_level). Here the retail forms are used: the human flags
 * stay in s2/s3 and the CPU reads g_CpuLevel 8005FB51.
 * Not compilable, not an installed replacement. Every statement cites retail instruction addresses.
 * Names: Confirmed = read from these instructions; Likely = role inferred; Unknown = role not established.
 * Map and lifetimes: notes/vanilla_jammer_20261125/STATIC_MAP.md.
 */
#include "bag2_game_flow_types.h"   /* MatchSide (0x32), SideAnim (0x24) layouts; offsets re-checked below */

/* ---- globals (retail addresses; names from game_flow_globals.h unless marked) ---- */
#define g_MatchSide        ((MatchSide *)0x8005FC18)  /* Confirmed: + side*0x32 */
#define g_SideAnim         ((SideAnim  *)0x8005E2E8)  /* Confirmed: + side*0x24 */
#define g_Actors           ((u8 **)0x80060E30)        /* Confirmed: [side*2] actor, [side*2+1] companion */
#define ACTOR(s)           (g_Actors[(s) * 2])
#define ANIM_CTRL(s)       ((void *)(0x80060CC8 + (s) * 0x98))   /* Confirmed: 8009D3AC, +0x98 at 8009D4F8 */
#define g_GameType         (*(s16 *)0x8005E6A4)  /* Confirmed */
#define g_FlowStep         (*(s32 *)0x8005E7BC)  /* Confirmed */
#define g_XaClock          (*(s32 *)0x8008A354)  /* Confirmed (lw -0x5CAC(0x80090000), 8009AD80) */
#define g_BeatTimes        ((s16 *)0x8005F7E0)   /* Confirmed */
#define g_BarBeat          (*(s16 *)0x8005FB74)  /* Confirmed: first beat of the judged bar */
#define g_JudgeWindowGood  (*(s8 *)0x8005FBF1)   /* Confirmed */
#define g_JudgeWindowPerfect (*(s8 *)0x8005FB4B) /* Confirmed */
#define g_BarJudged        (*(u8 *)0x8005FC01)   /* Confirmed: once-per-bar latch */
#define g_JudgeTick        (*(u8 *)0x8005FBC8)   /* Confirmed: 1 only on the judgment frame (cleared in section C) */
#define g_SectionTurn      (*(u8 *)0x8005FB4A)   /* Confirmed: 3 = both dance (attacks allowed) */
#define g_SectionBeatsLeft (*(s16 *)0x8005FB48)  /* Confirmed */
#define g_CpuLevel         (*(u8 *)0x8005FB51)   /* Confirmed (retail; CE reads MatchSide+0x30) */
#define g_ActiveSide       (*(s8 *)0x8005FBB8)   /* Confirmed */
#define g_Score            ((s32 *)0x8005FBE8)   /* Confirmed */
#define g_BonusBars        ((u8 *)0x8005FBDC)    /* Confirmed (store) */
#define g_ScoreFlashRequest ((u8 *)0x8005FBC6)   /* Likely */
#define g_ScoreShakeRequest ((u8 *)0x8005FC12)   /* Likely */
#define g_QueuedBeatSound  (*(s16 *)0x8005F7C2)  /* Likely */
#define HitReactionClip(ch) (*(u8 *)(0x800527D0 + (ch) * 2))  /* Confirmed: Heat 0xCA, Kitty-N 0xCB */
#define HitReactionFx(ch)   (*(u8 *)(0x800527D1 + (ch) * 2))  /* Confirmed: Heat 1, Kitty-N 0 */

/* exe */
void PadJudge_FinishBar(int side, u16 command);          /* 80011F00 Confirmed */
void Actor_RequestClip(void *ctrl, int mode, int clip, int speed, s32 param); /* 80027B10 Likely */
void Actor_SendEvent(u8 *actor, int event);              /* 80030600 Confirmed */
void Actor_StartEffect(u8 *actor, u16 id);               /* 80019AE0 Confirmed */
void Exe_FrameUpdateA(void);                             /* 8001361C Likely (camera director) */
void Exe_FrameUpdateB(void);                             /* 8002F1EC Confirmed (stage update/draw) */
int  rand(void);                                         /* 8004B5DC */
/* Game Flow */
void Dancer_StartVibration(u8 *actor);                   /* 800976AC Likely */
void Score_UpdateTier(int side);                         /* 800986A8 Likely */

/* Stack scratch of the judgment block (retail frame offsets). */
static u8  idle[2];      /* sp+0x28 (8009AE1C..8009AE24) */
static u8  incoming[2];  /* sp+0x30: 1 opponent's attack, 2 own attack bounced back */
static u8  launch[2];    /* sp+0x38 */
static u8  counter_[2];  /* sp+0x40 */
static u8  dodge[2];     /* sp+0x48: 1 imperfect dodge, 2 no defence */
static u8  autohit[2];   /* sp+0x50 */
static s32 result[2];    /* sp+0x18 + 4*s */
static s32 bars[2];      /* sp+0x20 + 4*s (8009B2B0..8009B2B8: v0 = sp+s2, sw a2, 0x20(v0)); D6e copies the
                            side's value to sp+0x58 (read at 8009C4B4) */

/* ======================================================================================================
 * Judgment block of Match_UpdateFrame (8009AD30..8009C5F4), run on the frame the bar is judged.
 * side0_human / side1_human: retail registers s2 / s3 computed in D5 (8009AB28..8009AC14, not repeated).
 * ====================================================================================================== */
void MatchJudge_Jammer(int side0_human, int side1_human)
{
    int s, o, tgt, pts;
    MatchSide *S; SideAnim *J; u8 *actor;

    /* gate: 8009AD30..8009AD8C */
    if (!(g_FlowStep < 4)) return;                                               /* 8009AD34..8009AD40 */
    if (g_BarJudged != 0) return;                                                /* 8009AD48..8009AD50 */
    if (g_XaClock < g_BeatTimes[g_BarBeat + 3] + g_JudgeWindowGood) return;      /* 8009AD58..8009AD8C */

    if (side0_human) PadJudge_FinishBar(0, g_MatchSide[0].command_id);          /* 8009AD94..8009ADA8 */
    if (side1_human) PadJudge_FinishBar(1, g_MatchSide[1].command_id);          /* 8009ADAC..8009ADC0 */

    /* ---- D6a: attack situation (8009ADC4..8009AEE0) ---- */
    for (s = 0; s < 2; s++) {
        o = s ^ 1;
        idle[s] = 1;                                                             /* 8009AE20 (delay slot) */
        if (g_MatchSide[s].attack_state != 0) idle[s] = 0;                       /* 8009AE14..8009AE24 */
        incoming[s] = 0;                                                         /* 8009AE50 */
        if (g_MatchSide[o].attack_state != 0 && (g_MatchSide[o].attack_power & 1))
            incoming[s] = 1;                                                     /* 8009AE44..8009AE70 */
        else if (g_MatchSide[s].attack_state != 0 && !(g_MatchSide[s].attack_power & 1))
            incoming[s] = 2;                                                     /* 8009AE74..8009AE98 */
        launch[s] = counter_[s] = dodge[s] = autohit[s] = 0;                     /* 8009AEC4..8009AEE0 */
    }
    g_BarJudged = 1;                                                             /* 8009AF04 */
    g_JudgeTick = 1;                                                             /* 8009AF08: the overlays act on this */

    /* ---- D6b: judge each side (8009AF0C..8009B644) ---- */
    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != g_ActiveSide) continue;                      /* 8009AF10..8009AF2C */
        S = &g_MatchSide[s]; J = &g_SideAnim[s]; actor = ACTOR(s);               /* 8009AF34..8009AF64 */
        if (S->recover_bars == 0) S->hit_flag_b = 0;                             /* 8009AF60..8009AF70 */
        if (S->recover_bars < 2) S->last_attacker = 0xFF;                        /* 8009AF74..8009AF88 */
        S->hit_flag_a = 0; S->result_kind = 0; S->perfect = 0;                   /* 8009AF90..8009AF98 */
        J->next_clip = -1;                                                       /* 8009AF9C */
        if (S->recover_bars == 0) J->next_clip = 0;                              /* 8009AFA0..8009AFB0 */

        /* CPU input (retail test, 8009AFB4..8009AFE8) */
        if ((g_GameType == 0 || (g_GameType == 1 && s != g_ActiveSide)) && S->sitout_bars == 0) {
            int fail; u16 v;
            J->input_time = 0;                                                   /* 8009AFF4 */
            fail = J->steps_entered < S->command_len - 1;                        /* 8009AFF8..8009B00C */
            if (actor[4] == 6 && actor[0] == 0 && *(s16 *)0x8005FBDA > 0x37) fail = 1;  /* 8009B000..8009B034 */
            if (fail) {
                J->entered_cmd = 0;                                              /* 8009B040 */
                if (actor[4] == 6 && actor[0] == 0 && *(s16 *)0x8005FBDA > 0x37)
                    Actor_SendEvent(actor, 0x640);                               /* 8009B044..8009B084 */
            } else {
                J->entered_cmd = S->command_id;                                  /* 8009B098..8009B0A0 */
                S->result_kind = 1;                                              /* 8009B0AC */
                J->first_mask = S->first_mask;                                   /* 8009B0A4/8009B0B4 */
                if (rand() % ((g_CpuLevel >> 2) + 0x5A) < 0x47)                  /* 8009B0B0..8009B0E4 */
                    J->timing_offset = g_JudgeWindowGood;                        /* 8009B10C..8009B120 */
                else { J->timing_offset = g_JudgeWindowPerfect; S->perfect = 1; }/* 8009B0EC..8009B108 */
                if (incoming[s] != 0 && rand() % 200 < g_CpuLevel + 0x3C) {      /* 8009B124..8009B188 */
                    v = (g_CpuLevel + 0x32 < rand() % 0x118) ? 0xAA : 0x6E;      /* 8009B190..8009B1EC, 8009B2A4 */
                    goto cpu_store;
                }
                if (g_SectionTurn == 3 && S->attack_stock != 0 &&                /* 8009B1F0..8009B20C */
                    (rand() & 0x1F) == 0 && rand() % 0x5A < g_CpuLevel + 0x1E) { /* 8009B214..8009B27C */
                    if (actor[4] == 6 && actor[0] == 0) goto cpu_done;           /* 8009B284..8009B29C */
                    v = 0x6E;                                                    /* 8009B2A4 */
                cpu_store:
                    J->entered_cmd = v;                                          /* 8009B2A8 */
                    S->result_kind = 2;                                          /* 8009B2AC */
                }
            }
        }
    cpu_done:
        bars[s] = 1;                                                             /* 8009B2B4..8009B2B8 */
        S->miss = 0;                                                             /* 8009B2BC */
        J->judged_cmd = 0;                                                       /* 8009B2C0 */
        if (S->sitout_bars == 0) {                                               /* 8009B2C4..8009B2CC */
            S->big_move = 0;                                                     /* 8009B2EC */
            /* dance-rate counters 8005FB98[s]++, 8005FBF8[s]++ (8009B2D4..8009B304) */
            if (J->input_time >= 0) {                                            /* 8009B308..8009B310 */
                s16 c = J->entered_cmd;                                          /* 8009B318 */
                if (c == 0 || abs(J->timing_offset) > g_JudgeWindowGood) {       /* 8009B320..8009B340 */
                    J->judged_cmd = -1; S->miss = 1;                             /* 8009B3AC..8009B3BC */
                } else {
                    J->judged_cmd = c;                                           /* 8009B34C: the jammer is 0x6E here */
                    S->result_kind = (c == 0x6E || c == 0xAA) ? 2 : 1;           /* 8009B350..8009B364 */
                    if (abs(J->timing_offset) <= g_JudgeWindowPerfect) {         /* 8009B36C..8009B384 */
                        S->perfect = 1;                                          /* 8009B394 */
                        /* 8005FC88[s]++ (8009B38C..8009B3A8) */
                    }
                }
                /* miss chain 0x7C.. and good counter: 8009B3C0..8009B43C (not jammer-specific) */
            }
        }
        result[s] = J->judged_cmd;                                               /* 8009B444..8009B44C */
        if (S->sitout_bars < 1) {
            J->next_clip = (s16)result[s];                                       /* 8009B4EC..8009B4F4: 0x6E queued */
        } else {
            /* sitting out: next_clip 0 / -1 / 0x7B, result 0 (8009B460..8009B4E8) */
            result[s] = 0;
        }
        /* attacks and dodges only count in a both section */
        if (g_SectionTurn != 3 && (result[s] == 0x6E || result[s] == 0xAA)) {    /* 8009B4F8..8009B518 */
            result[s] = 0; J->judged_cmd = 0; J->next_clip = 0x7B;               /* 8009B520..8009B52C */
        }
        /* classify (8009B530..8009B61C) */
        if (S->big_move == 0) {                                                  /* 8009B530..8009B538 */
            if (incoming[s] == 0) {                                              /* 8009B540..8009B554 */
                if (result[s] == 0x6E) launch[s] = 1;                            /* 8009B5FC..8009B61C */
            } else {
                u8 c = S->last_attacker;                                         /* 8009B55C */
                if (c == 7 || c == 0x0F || c == 6)          autohit[s] = 2;      /* 8009B564..8009B58C */
                else if (result[s] == 0x6E && S->perfect)   counter_[s] = 1;     /* 8009B590..8009B5B8, 8009B61C */
                else if (result[s] != 0xAA)                 dodge[s] = 2;        /* 8009B5BC..8009B5DC */
                else if (!S->perfect)                       dodge[s] = 1;        /* 8009B5E0..8009B5F8, 8009B61C */
            }
        }
    }

    /* ---- D6c: resolve incoming attacks (8009B648..8009BAE0) ---- */
    for (s = 0; s < 2; s++) {
        if (incoming[s] == 0) continue;                                          /* 8009B670..8009B684 */
        S = &g_MatchSide[s]; J = &g_SideAnim[s];
        tgt = (incoming[s] == 1) ? (s ^ 1) : s;                                  /* 8009B68C..8009B698 */
        if (counter_[s] != 0) {                                                  /* 8009B69C..8009B6B0 */
            if (g_SectionBeatsLeft < 4) {                                        /* 8009B6B8..8009B6C4 */
                g_MatchSide[tgt].attack_state = 0;                               /* 8009B6F4 */
                g_MatchSide[tgt].attack_power = 0;                               /* 8009B6FC */
                result[s] = 0; J->judged_cmd = 0; J->next_clip = 0x7B;           /* 8009B700..8009B710 */
            } else {
                g_MatchSide[tgt].attack_state = 2;                               /* 8009B734..8009B738 */
                g_MatchSide[tgt].attack_power++;                                 /* 8009B758..8009B764 */
                J->next_clip = 0xAC;                                             /* 8009B76C */
                result[s] = 0xAC;                                                /* 8009B77C */
                g_MatchSide[tgt].attack_timer =
                    g_BeatTimes[g_BarBeat + 11] - g_BeatTimes[g_BarBeat + 3];    /* 8009B770..8009B7C0 */
                *(s16 *)(ACTOR(s) + 0x1726) =
                    g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];     /* 8009B7A0..8009B7D0 */
                Actor_StartEffect(ACTOR(s), 0x15);                               /* 8009B7D4..8009B7DC: counter ring */
            }
            continue;
        }
        g_MatchSide[tgt].attack_state = 0;                                       /* 8009B820 (delay slot) */
        if (dodge[s] >= 2) {                                                     /* 8009B818..8009B81C: hit */
            u8 *atk = ACTOR(tgt);                                                /* 8009B84C..8009B85C */
            S->hit_flag_a = 1; S->hit_flag_b = 1;                                /* 8009B860..8009B864 */
            result[s] = 0;                                                       /* 8009B870 */
            S->last_attacker = atk[4];                                           /* 8009B868..8009B874 */
            J->next_clip = HitReactionClip(atk[4]);                              /* 8009B878..8009B894 */
            if (HitReactionFx(ACTOR(tgt)[4]) != 0)                               /* 8009B898..8009B8B8 */
                Actor_StartEffect(ACTOR(s), HitReactionFx(ACTOR(tgt)[4]));       /* 8009B8C0..8009B8C8 */
            bars[s] = 3;                                                         /* 8009B8CC..8009B8D4 */
            S->recover_bars = 3;                                                 /* 8009B8DC */
            goto hit_common;
        }
        if (autohit[s] >= 2) {                                                   /* 8009B824..8009B844 */
            u8 ch = ACTOR(tgt)[4];                                               /* 8009B8E0..8009B8F0 */
            if (ch != 7 && ch != 0x0F && ch != 6) {                              /* 8009B8F4..8009B908 */
                S->hit_flag_a = 1; S->hit_flag_b = 1;                            /* 8009B910..8009B914 */
                if (HitReactionFx(ch) != 0) Actor_StartEffect(ACTOR(s), HitReactionFx(ch)); /* 8009B918..8009B940 */
            }
            if (ACTOR(s)[7] == 0) Dancer_StartVibration(ACTOR(s));               /* 8009B944..8009B968 */
            goto hit_common;
        }
        if (dodge[s] != 0) {                                                     /* 8009BA3C: imperfect dodge */
            J->next_clip = 0xAB;                                                 /* 8009BA40/8009BA54 */
            pts = (g_MatchSide[tgt].attack_power - 1) * 40 + 200;                /* 8009BA58..8009BA70 */
            g_Score[s] -= pts; g_Score[s ^ 1] += pts;                            /* 8009BA74..8009BA98 */
        }
        goto power_zero;                                                         /* perfect dodge / big_move: nothing */
    hit_common:
        S->sitout_bars = 3;                                                      /* 8009B974 */
        g_BonusBars[s] = 0;                                                      /* 8009B9A4 */
        g_ScoreFlashRequest[s ^ 1] = 1;                                          /* 8009B9C0 */
        pts = (g_MatchSide[tgt].attack_power - 1) * 200 + 1000;                  /* 8009B9B8..8009B9E0 */
        g_Score[s] -= pts;                                                       /* 8009B9C4..8009B9FC */
        g_ScoreShakeRequest[s] = 1;                                              /* 8009BA08 */
        g_Score[s ^ 1] += pts;                                                   /* 8009BA00..8009BA14 */
        g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;                        /* 8009BA10..8009BA38 */
    power_zero:
        g_MatchSide[tgt].attack_power = 0;                                       /* 8009BA9C..8009BAB8 */
    }
    /* negative scores rebalanced (8009BAE4..8009BB28); Score_UpdateTier(0), (1) (8009BB2C..8009BB38) */
    Score_UpdateTier(0); Score_UpdateTier(1);

    /* ---- D6d: launch (8009BB3C..8009BC40) ---- */
    for (s = 0; s < 2; s++) {
        S = &g_MatchSide[s]; J = &g_SideAnim[s];
        idle[s] = (S->attack_state == 0);                                        /* 8009BB8C..8009BB9C */
        if (launch[s] == 0) continue;                                            /* 8009BBA0..8009BBB4 */
        if (g_SectionBeatsLeft < 4 || S->attack_stock == 0 || !idle[s]) {        /* 8009BBBC..8009BBDC */
            result[s] = 0; J->judged_cmd = 0; J->next_clip = 0x7B;               /* 8009BBE4..8009BBFC: cancelled */
            continue;
        }
        if (g_GameType == 3) continue;                                           /* 8009BC00..8009BC08: Practice, clip only */
        S->attack_stock--;                                                       /* 8009BC0C..8009BC10 */
        S->attack_state = 1;                                                     /* 8009BC14 */
        S->attack_power = 1;                                                     /* 8009BC20..8009BC24 */
        S->attack_timer = g_BeatTimes[g_BarBeat + 11] - g_BeatTimes[g_BarBeat + 3]; /* 8009BC18..8009BC2C */
    }

    /* ---- D6e (8009BC44..8009C4F4): only the jammer-relevant statements ---- */
    for (s = 0; s < 2; s++) {
        if (g_GameType == 3 && s != g_ActiveSide) continue;                      /* 8009BC54..8009BC74 */
        J = &g_SideAnim[s];
        /* 0x6E: 0 points; streak and last_result kept unless steps_latched < 0 (same tests as the readable
         * match_update_frame.c D6e; not re-listed here) */
        J->clip_param = g_BeatTimes[g_BarBeat + bars[s] * 4 + 3]
                      - g_BeatTimes[g_BarBeat + 3];                              /* 8009C4B0..8009C4F0: 1 bar for 0x6E,
                                                                                    3 bars for a hit victim */
    }

    /* ---- D6f (8009C524..8009C5B8) ---- */
    if (g_MatchSide[0].attack_state != 0)
        g_MatchSide[0].timer_0x24 = g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];  /* 8009C52C..8009C570 */
    if (g_MatchSide[1].attack_state != 0)
        g_MatchSide[1].timer_0x24 = g_BeatTimes[g_BarBeat + 7] - g_BeatTimes[g_BarBeat + 3];  /* 8009C574..8009C5B8 */
    /* bonus bars decay, Command_SelectNext 80099280 (8009C5BC..8009C5F0) */
}

/* Per-frame timer decay, every frame of steps 2/3 (8009ACD4..8009AD2C; same loop in D0). Confirmed. */
void MatchJudge_DecayTimers(int frame_step /* g_FrameStep 8006EE8C */)
{
    int s;
    for (s = 0; s < 2; s++) {                                                    /* counter s5 1..0, base +0x32 */
        MatchSide *S = &g_MatchSide[s];
        if (S->attack_timer > 0) { S->attack_timer -= frame_step; if (S->attack_timer <= 0) S->attack_timer = 0; } /* 8009ACDC..8009ACFC */
        if (S->timer_0x24 > 0)   { S->timer_0x24 -= frame_step;   if (S->timer_0x24 < 0)    S->timer_0x24 = 0; }   /* 8009AD00..8009AD20 */
    }
}

/* ======================================================================================================
 * Section J (8009D398..8009D514): the only place Game Flow hands the jammer to the actors.
 * The Fever-only skip (8009D400..8009D458) is summarised as fever_skip().
 * ====================================================================================================== */
void MatchFlush_Jammer(int (*fever_skip)(int side))
{
    int s;
    Exe_FrameUpdateA();                                                          /* 8009D398 */
    Exe_FrameUpdateB();                                                          /* 8009D3A0 */
    for (s = 0; s < 2; s++) {                                                    /* s5 0..1, ctrl +0x98, SideAnim +0x24 */
        MatchSide *S = &g_MatchSide[s]; SideAnim *J = &g_SideAnim[s];
        u8 *actor = ACTOR(s);                                                    /* 8009D3C4..8009D3D4 */
        if (g_GameType == 3 && s != g_ActiveSide) continue;                      /* 8009D3D8..8009D3F8 */
        if (fever_skip(s)) continue;                                             /* 8009D400..8009D45C */
        if (S->force_clip >= 0) {                                                /* 8009D460..8009D468 */
            Actor_RequestClip(ANIM_CTRL(s), 5, S->force_clip, 0x1000, 0xF8000000); /* 8009D46C..8009D480 */
            S->force_clip = -1;                                                  /* 8009D488 */
        } else if (J->next_clip >= 0) {                                          /* 8009D48C..8009D4A0 */
            /* jammer frame: next_clip 0x6E, clip_param one bar -> exe maps to physical clip 74 */
            Actor_RequestClip(ANIM_CTRL(s), 1, J->next_clip, 0x1000, J->clip_param); /* 8009D4A4..8009D4B8 */
            J->cur_clip = J->next_clip;                                          /* 8009D4BC/8009D4CC */
            J->next_clip = -1;                                                   /* 8009D4C4 */
            if (J->pending_event > 0) {                                          /* 8009D4C0..8009D4C8 */
                Actor_SendEvent(actor, J->pending_event);                        /* 8009D4D0..8009D4D4 */
                J->pending_event = 0;                                            /* 8009D4DC */
            }
        } else {
            Actor_RequestClip(ANIM_CTRL(s), 0, 0, 0x1000, 0);                    /* 8009D4E0..8009D4F4: step only;
                                                                                    the attack event fires in here */
        }
    }
}
