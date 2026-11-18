/* combat.c -- NEW CE (combat rebalance, Phase 1, 2026-11-18): the shared, rechargeable attack meter.
 *
 * Plan sections 5.1, 5.2 and 8.1. One meter per side in Q8 points (one circle = CB_CIRCLE_Q8). A side
 * starts with one circle, earns meter only for completed dance commands, and pays one circle per launch;
 * MatchSide.attack_stock is kept equal to meter / circle so every native reader (CPU gate, HUD, JAMMER
 * hint, overlays) sees the same count. Practice never earns or spends (as vanilla never spends).
 *
 * Classic rules (DEBUG COMBAT RULES = CLASSIC) reproduce vanilla exactly: no gain, and a launch
 * decrements attack_stock itself, the meter only following it. The differential test runs the native
 * D6 against this code under Classic.
 */
#include "match_bss.h"
#include "combat.h"

#define g_ChartScoringBeats AT(s16, 0x8005F7D8u)

typedef struct CombatProfile { u8 rate_q7; u8 category; u8 kd[2]; u16 transfer[2]; u8 effect; u8 effect_arg[2]; u8 flags; } CombatProfile;
_Static_assert(sizeof(CombatProfile) == 12, "CombatProfile is 12 bytes");
static const CombatProfile Profiles[CB_PROFILE_COUNT] = { CB_PROFILE_ROWS };

CombatSide CE_Combat[2] = {{0}};

extern void Command_SelectNext(void);

/* The rule byte sits in the vacated VsNames slot next to the CPU LEVEL bytes (800527FC/FD) and is
 * addressed from 0x80052840 for the same reason (tools/options_menus/cpu_level.c): a lui/lo pair aimed
 * inside 800527F4..8005283F would be retargeted to the relocated VsNames table by the relink. */
int Combat_Classic(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return *(volatile u8 *)(end - 0x42) == 1;
}

/* attack_stock = meter / circle; the capacity is two circles (gen_tuning.py checks it). */
static void sync(MatchSide *S, CombatSide *C) { S->attack_stock = C->meter >= 2 * CB_CIRCLE_Q8 ? 2 : C->meter >= CB_CIRCLE_Q8; }

void Combat_Reset(void)
{
    MATCH_BSS;
    int s, classic = Combat_Classic();
    for (s = 0; s < 2; s++) {
        CombatSide *C = &CE_Combat[s];
        u8 *p = (u8 *)C;
        int k;
        for (k = 0; k < (int)sizeof(*C); k++) p[k] = 0;
        C->meter = classic ? CB_CLASSIC_START_Q8 : CB_START_Q8;
        C->profile = CB_PROFILE_GENERIC;          /* Phase 1: one row for the whole roster */
        sync(&g_MatchSide[s], C);
    }
}

void Combat_ResetThenSelect(void)
{
    Combat_Reset();
    Command_SelectNext();
}

void Combat_Spend(int side)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side];
    CombatSide *C = &CE_Combat[side];
    if (Combat_Classic()) {                       /* vanilla: the stock is the resource */
        S->attack_stock--;
        C->meter = S->attack_stock * CB_CIRCLE_Q8;
        return;
    }
    C->meter = C->meter >= CB_LIGHT_COST_Q8 ? C->meter - CB_LIGHT_COST_Q8 : 0;
    sync(S, C);
}

/* gain = base * rate * comeback * section (plan 8.1). The deficit that gives the full comeback scales
 * with the chart's scoring beats N, like the game's own score thresholds. */
int Combat_GainQ8(int side, int base)
{
    MATCH_BSS;
    int deficit = g_Score[side ^ 1] - g_Score[side];
    int full = CB_COMEBACK_DEFICIT * g_ChartScoringBeats / 256;
    int f = 0, gain;
    if (deficit > 0 && full > 0) {
        f = deficit * 256 / full;
        if (f > 256) f = 256;
    }
    gain = base * 256;
    gain = gain * Profiles[CE_Combat[side].profile].rate_q7 >> 7;
    gain = gain * (256 + (CB_COMEBACK_SLOPE_Q8 * f >> 8)) >> 8;
    if (g_SectionTurn != 3)                       /* a solo bar */
        gain = gain * CB_SOLO_Q8 >> 8;
    return gain;
}

/* The eight two-bar moves 4, 10, 16, 22, 30, 36, 40, 42 (all even): bit cmd/2 of the mask. */
#define TWO_BAR_MASK ((1u << 2) | (1u << 5) | (1u << 8) | (1u << 11) | (1u << 15) | (1u << 18) | (1u << 20) | (1u << 21))
static const u8 StreakBonus[3] = { CB_STREAK_BONUS_6, CB_STREAK_BONUS_7, CB_STREAK_BONUS_8 };

void Combat_OnAward(int side, int cmd)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side];
    CombatSide *C = &CE_Combat[side];
    int base, m;
    if (g_GameType == 3 || Combat_Classic()) return;
    if (!((u32)(cmd - 1) < 42 || (u32)(cmd - 50) < 31)) return;   /* only completed dance commands */
    base = S->perfect ? CB_GAIN_JUST : CB_GAIN_GOOD;
    if (!(cmd & 1) && cmd < 64 && (TWO_BAR_MASK >> (cmd >> 1) & 1)) base *= CB_TWO_BAR_FACTOR;
    if ((u32)(S->streak - 6) < 3) base += StreakBonus[S->streak - 6];   /* the pop-up words 6..8 */
    m = C->meter + Combat_GainQ8(side, base);
    if (m > CB_CAPACITY_Q8) m = CB_CAPACITY_Q8;
    C->meter = m;
    sync(S, C);
}
