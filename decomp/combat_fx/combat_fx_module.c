/* combat_fx_module.c -- NEW CE (combat rebalance Phase D, 2026-11-21): one character's attack effect, hosted in
 * that character's overlay (decomp/game_flow/match_judge/combat_fx.h, tools/combat/fx_modules.py).
 *
 * Compiled once per character and side: -DFX_NAME=HEAT (combat_tuning.h CB_FX_HEAT_ROW), -DFX_ID (the character
 * id, the tag's low byte), -DFX_EFFECT (the row's effect, which selects the code below) and -DFX_SIDE (0 = P1
 * window, 1 = P2). The plan 6 rules of siphon, curse and gravity moved here unchanged from combat.c (2026-11-21);
 * drain, burn and copy are Phase D group 1 (user spec Part X, 2026-11-20). All code here is NEW CE.
 *
 * Status rules shared by every effect (plan 6.3, explicit since 2026-11-21): one status per side, no stacking.
 * Same family: an equal or stronger hit refreshes it (new strength, counters restarted), a weaker one is ignored.
 * Another family: only a strictly stronger hit (a heavy over a light) replaces it. A strength whose count is 0
 * applies nothing. Hits on a downed side whiff (no status). Statuses run on through solos and end at their own
 * count or cap; Combat_Reset clears them (match start, RETRY). Only a Curse can be purified (Justs).
 */
#include "../game_flow/match_judge/match_bss.h"
#include "../game_flow/match_judge/combat_fx.h"

/* the status families as preprocessor values (the enum in combat.h is invisible to #if) */
#define FXE_SIPHON 1
#define FXE_CURSE 2
#define FXE_GRAVITY 3
#define FXE_DRAIN 4
#define FXE_COPY 5
_Static_assert(FXE_SIPHON == CB_SIPHON && FXE_CURSE == CB_CURSE && FXE_GRAVITY == CB_GRAVITY &&
               FXE_DRAIN == CB_DRAIN && FXE_COPY == CB_COPY, "status numbers");

#define XROW(n) CB_FX_##n##_ROW
#define ROW(n) XROW(n)

static void hit(int victim, int heavy, int sender);
static int  points(int victim, int pts, int cmd);
static int  gain(int victim, int q8);
static void bar(int victim);

/* the module's header: CE_FxMod points here (the Setup stub before it is written by fx_modules.py) */
__attribute__((section(".fxhead"), used))
const CombatFx FxHeader = { CB_FX_TAG | FX_ID, ROW(FX_NAME), hit, points, gain, bar };
#define P (&FxHeader.profile)

static __attribute__((unused)) int completed(int cmd) { return (u32)(cmd - 1) < 42 || (u32)(cmd - 50) < 31; }

static void end(CombatSide *D) { D->status = 0; D->fx = 0; }

static void apply(int victim, int heavy, int sender, int count, int budget, int purify)
{
    CombatSide *D = &CE_Combat[victim];
    /* 2026-11-21 (amendment s7): the same family refreshes at equal or higher strength; another family replaces
     * the active status only when strictly stronger, so an unrelated status of equal strength (a reflected light,
     * the only way a side meets two families) never wipes, or cleanses, the one in place */
    if (!count || (D->status && D->status_level > heavy + 1 - (D->status != FX_EFFECT)))
        return;
    D->status = FX_EFFECT;
    D->status_level = heavy + 1;
    D->status_owner = sender;
    D->status_bars = count;
    D->status_budget = budget;
    D->purify = purify;
    D->fx = FX_SIDE + 1;
}

#if FX_EFFECT == FXE_SIPHON || FX_EFFECT == FXE_CURSE || FX_EFFECT == FXE_COPY
/* D6e, after bonus doubling (plan 8.4). Siphon: its share of each successful award goes to its owner. Curse: its
 * share of each judged bar's award (a miss included) is removed; Justs cleanse it (purify). Copy (Phase D): its
 * share (effect_arg, 1/256) of each successful award is given to its owner, the victim keeps it. All stop at their
 * cap (status_budget) or count. */
static int points(int victim, int pts, int cmd)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    int done = completed(cmd), cut;
#if FX_EFFECT == FXE_CURSE
    static const u8 pct[2] = {CB_CURSE_PCT_0, CB_CURSE_PCT_1};
    if (!done && (u32)(cmd - 0x7C) >= 6)
        return pts;                               /* judged bars only; a miss counts for a curse */
    cut = pts * pct[D->status_level - 1] / 100;
#else
    if (!done)
        return pts;
#if FX_EFFECT == FXE_SIPHON
    static const u8 pct[2] = {CB_SIPHON_PCT_0, CB_SIPHON_PCT_1};
    cut = pts * pct[D->status_level - 1] / 100;
#else
    cut = pts * D->purify >> 8;
#endif
#endif
    if (cut > D->status_budget)
        cut = D->status_budget;
    D->status_budget -= cut;
#if FX_EFFECT != FXE_COPY
    pts -= cut;
#endif
#if FX_EFFECT == FXE_CURSE
    if (done && g_MatchSide[victim].perfect && !--D->purify)
        D->status_bars = 1;                       /* cleansed: ends below */
#else
    g_Score[D->status_owner] += cut;
#endif
    if (!--D->status_bars || !D->status_budget)
        end(D);
    return pts;
}
#else
static int points(int victim, int pts, int cmd) { (void)victim; (void)cmd; return pts; }
#endif

#if FX_EFFECT == FXE_DRAIN
/* Phase D (Gas-O, Heat): the victim's meter gain loses effect_arg / 256; a Just award keeps its full value while
 * the strength is Just-exempt (status_budget holds the flag) */
static int gain(int victim, int q8)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    if (!(g_MatchSide[victim].perfect && D->status_budget))
        q8 -= q8 * D->purify >> 8;
    return q8;
}
#else
static int gain(int victim, int q8) { (void)victim; return q8; }
#endif

#if FX_EFFECT == FXE_GRAVITY || FX_EFFECT == FXE_DRAIN
/* Gravity: one affected command per bar shown (plan 6.4). Drain: bars counted once the victim is up again. */
static void bar(int victim)
{
    CombatSide *D = &CE_Combat[victim];
#if FX_EFFECT == FXE_GRAVITY
    if (Combat_Gravity(victim) && !--D->status_bars)
#else
    if (!D->kd_bars && !--D->status_bars)
#endif
        end(D);
}
#else
static void bar(int victim) { (void)victim; }
#endif

static void hit(int victim, int heavy, int sender)
{
#if FX_EFFECT == FXE_SIPHON
    static const u8 count[2] = {CB_SIPHON_AWARDS_0, CB_SIPHON_AWARDS_1};
    static const u16 cap[2] = {CB_SIPHON_CAP_0, CB_SIPHON_CAP_1};
    apply(victim, heavy, sender, count[heavy], cap[heavy], 0);
#elif FX_EFFECT == FXE_CURSE
    static const u8 count[2] = {CB_CURSE_BARS_0, CB_CURSE_BARS_1};
    static const u16 cap[2] = {CB_CURSE_CAP_0, CB_CURSE_CAP_1};
    apply(victim, heavy, sender, count[heavy], cap[heavy], heavy ? CB_CURSE_PURIFY_1 : CB_CURSE_PURIFY_0);
#elif FX_EFFECT == FXE_GRAVITY
    static const u8 count[2] = {CB_GRAVITY_COMMANDS_0, CB_GRAVITY_COMMANDS_1};
    apply(victim, heavy, sender, count[heavy], 0, 0);
#elif FX_EFFECT == FXE_DRAIN
    static const u8 count[2] = {CB_DRAIN_BARS_0, CB_DRAIN_BARS_1};
    int burn = P->flags >> (4 + 2 * heavy) & 3;   /* Heat: a landed hit burns meter, in steps of burn_step */
    apply(victim, heavy, sender, count[heavy], P->flags >> (2 + heavy) & 1, P->effect_arg[heavy]);
    if (burn)
        Combat_AddMeter(victim, -burn * CB_BURN_STEP * 256);
#elif FX_EFFECT == FXE_COPY
    static const u8 count[2] = {CB_COPY_AWARDS_0, CB_COPY_AWARDS_1};
    static const u16 cap[2] = {CB_COPY_CAP_0, CB_COPY_CAP_1};
    apply(victim, heavy, sender, count[heavy], cap[heavy], P->effect_arg[heavy]);
#else
#error "FX_EFFECT names no effect family"
#endif
}
