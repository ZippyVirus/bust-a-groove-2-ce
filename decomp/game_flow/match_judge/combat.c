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
#include "combat_fx.h"

#define g_ChartScoringBeats AT(s16, 0x8005F7D8u)
#define g_PlayerCostume     ARR(u8, 0x8005FB58u)    /* [side] */
extern s32 g_FrameStep;                                  /* @0x8006EE8C */

/* Effect-less profiles only (generic, Hamm, both Robo-Z); a character with an effect brings its row in its effect
 * module (combat_fx.h, Phase D 2026-11-21) */
static const CombatProfile Profiles[CB_PROFILE_COUNT] = { CB_PROFILE_ROWS };

CombatSide CE_Combat[2] = {{0}};
CombatFx *CE_FxMod[2] = {0};

extern void Command_SelectNext(void);
extern int  rand(void);                                  /* exe 8004B5DC */
extern void Sfx_Play(int id, int a, int b, int c);       /* exe 8002D230 */
extern void Actor_StartEffect(void *actor, int id);      /* exe 80019AE0 */
extern void Dancer_StartVibration(void *actor);          /* Game Flow 800976AC */
extern s16 g_SfxSide;                                    /* @0x80080676 */
extern const u8 g_HitReactionClip[][2];                  /* @0x800527D0 {clip, effect} per attacker id */

int Combat_Classic(void) { return combat_classic(); }

/* attack_stock = meter / circle; the capacity is two circles (gen_tuning.py checks it). */
static void sync(MatchSide *S, CombatSide *C) { S->attack_stock = C->meter >= 2 * CB_CIRCLE_Q8 ? 2 : C->meter >= CB_CIRCLE_Q8; }

/* NEW CE (P4 group A, 2026-11-22): the character a side's actor id stands for. Ids 25 and 26 are the loaded roster
 * slots of P1 and P2 (tools/roster.py, decomp/main_executable/c_build/roster.c): the bound roster character (Burger
 * Dog 32, ...) is g_Roster[id - 25], at ROSTER_STATE, a final-link address in the freed RAM that the pool build
 * passes in (tools/timing_display.py roster_state). The pool is linked in prelink layout and that address lies in
 * the span the relink shifts, so it is built at run time from the unmoved 80052840 (as combat_classic) plus an
 * offset the relink cannot see. */
static int identity(int ch)
{
    u32 base, off = ROSTER_STATE - 0x80052840u;
    if ((u32)(ch - 25) >= 2)
        return ch;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(base));
    __asm__("" : "+r"(off));
    return *(volatile u8 *)(base + off + ch - 25);
}

/* Plan 4.4 identity. Since Phase D (2026-11-21) a character with an effect (Hiro 8, Pander 6, Pinky 21, Gas-O 22,
 * Heat 0, Columbo 12) brings its row in its effect module, accepted here only when the module's tag names the
 * side's character (combat_fx.h). The pool keeps Hamm 20 and (user, 2026-11-19: "Robo-Z and Pander's commands can
 * still be the most difficult, their attack powers can just be stronger") Robo-Z Gold 11 and Robo-Z (1G) 38, whose
 * Mix lists are the reference pace and whose overlays are full. Everyone else, roster slots 25/26 and the other
 * alternate versions included, uses the generic row (decision 4). */
void Combat_Reset(void)
{
    MATCH_BSS;
    int s, classic = Combat_Classic();
    for (s = 0; s < 2; s++) {
        CombatSide *C = &CE_Combat[s];
        u8 *p = (u8 *)C, ch = g_Actors[s].actor[4];
        int k;
        for (k = 0; k < (int)sizeof(*C); k++) p[k] = 0;
        C->meter = classic ? CB_CLASSIC_START_Q8 : CB_START_Q8;
        C->profile = CB_POOL_PROFILE(ch);
        if (CE_FxMod[s] && CE_FxMod[s]->tag != (CB_FX_TAG | identity(ch)))
            CE_FxMod[s] = 0;                      /* left by another character's overlay (a roster slot: its bound
                                                     character's, since 2026-11-22) */
        sync(&g_MatchSide[s], C);
    }
}

/* the side's profile row: its effect module's, else the pool's */
static const CombatProfile *profile(int side)
{
    CombatFx *m = CE_FxMod[side];
    return m ? &m->profile : &Profiles[CE_Combat[side].profile];
}

void Combat_ResetThenSelect(void)
{
    Combat_Reset();
    Command_SelectNext();
}

/* meter change by q8 (either sign), clamped to 0..capacity; the stock follows. Public since Phase D: the effect
 * modules burn meter with it */
void Combat_AddMeter(int side, int q8)
{
    MATCH_BSS;
    CombatSide *C = &CE_Combat[side];
    int m = C->meter + q8;
    C->meter = m < 0 ? 0 : m > CB_CAPACITY_Q8 ? CB_CAPACITY_Q8 : m;
    sync(&g_MatchSide[side], C);
}

/* D6b: a Jammer asks for a heavy attack (plan 7.1 B) when the side holds two circles and entered every
 * preliminary step of the offered command before R1 (commands of 3+ buttons). A CPU side chooses heavy
 * with probability level / 128 (plan 7.3), twice that while the opponent owns more of the groove bar: a heavy
 * knocks one of its lamps (NEW CE 2026-11-19, "ensure that cpu players utilize these new changes"). */
int Combat_Intent(int side, int human)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side];
    if (CE_Combat[side].meter < CB_HEAVY_COST_Q8)
        return 1;
    if (human)
        return S->command_len >= 3 && g_SideAnim[side].steps_entered >= S->command_len - 1 ? 2 : 1;
    return (rand() & 127) < Groove_HeavyLevel(side, S->cpu_level) ? 2 : 1;
}

/* D6d: pay for a launch. Classic: vanilla, the stock is the resource. Rebalance: a light costs one
 * circle, a heavy two (telegraphed by the finisher flash, plan 7.1); a Just launch refunds 15. */
void Combat_Spend(int side, int intent)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side];
    CombatSide *C = &CE_Combat[side];
    int heavy;
    if (Combat_Classic()) {
        S->attack_stock--;
        C->meter = S->attack_stock * CB_CIRCLE_Q8;
        return;
    }
    heavy = intent == 2 && C->meter >= CB_HEAVY_COST_Q8;
    C->flight = 1 + heavy;
    Combat_AddMeter(side, -(heavy ? CB_HEAVY_COST_Q8 : CB_LIGHT_COST_Q8) + (S->perfect ? CB_JUST_LAUNCH_REFUND * 256 : 0));
    if (heavy) {
        g_SfxSide = side;
        Sfx_Play(0x0F, -1, -1, -1);
    }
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
    gain = gain * profile(side)->rate_q7 >> 7;
    gain = gain * (256 + (CB_COMEBACK_SLOPE_Q8 * f >> 8)) >> 8;
    if (g_SectionTurn != 3)                       /* a solo bar */
        gain = gain * CB_SOLO_Q8 >> 8;
    return gain;
}

/* D6e, after bonus doubling (plan 8.4): the award of a side under a status goes through the status's effect module
 * (siphon, curse, copy: decomp/combat_fx/combat_fx_module.c, which holds the plan 6 rules that were here until
 * 2026-11-21). The module side is valid for the whole match: CE_Combat is cleared by Combat_Reset. */
static CombatFx *status_fx(CombatSide *D) { return D->fx ? CE_FxMod[D->fx - 1] : 0; }

int Combat_Points(int side, int points, int cmd)
{
    CombatFx *m = status_fx(&CE_Combat[side]);
    return m ? m->points(side, points, cmd) : points;
}

/* Gravity shows on the victim's command row once the victim is back up, from the next command on (6.4). */
int Combat_Gravity(int side)
{
    CombatSide *D = &CE_Combat[side];
    return D->status == CB_GRAVITY && !D->kd_bars ? D->status_level : 0;
}

/* P4 group A (2026-11-22): the side's command row has just been drawn (match_frame.c E, every frame; `seq` the
 * offered command, `icons` the row's first packet). A status module's row hook (the trap, group B's presentation
 * changes) reads, rewrites and adds to it there, once the side is up again. */
void Combat_Row(int side, const u16 *seq, u32 *icons)
{
    CombatSide *D = &CE_Combat[side];
    CombatFx *m = status_fx(D);
    if (m)                                        /* a downed victim too (2026-11-22): the hooks check kd_bars */
        m->row(side, seq, icons);
}

/* P4 group B (2026-11-22): Command_SelectNext offers `id`; a transformation may offer another real command of the
 * victim's own list instead (combat_fx_module.c pick), so the row, the pad judge and the CPU all see that one. */
int Combat_Pick(int side, int id)
{
    CombatSide *D = &CE_Combat[side];
    CombatFx *m = status_fx(D);
    return m && id && !D->kd_bars ? m->pick(side, id) : id;
}

/* A heavy is on its way to `side`: the opponent's (odd power) or its own reflected one (even power). */
int Combat_HeavyIncoming(int side)
{
    MATCH_BSS;
    MatchSide *o = &g_MatchSide[side ^ 1], *m = &g_MatchSide[side];
    if (o->attack_state && (o->attack_power & 1))
        return CE_Combat[side ^ 1].flight == 2;
    return m->attack_state && !(m->attack_power & 1) && CE_Combat[side].flight == 2;
}

/* Plan 7.3: a CPU side launches on (1 + full circles) in 32, doubled while it trails by more than half the
 * comeback deficit; never at a knocked-down opponent (the launch would be refused). */
int Combat_CpuLaunch(int side)
{
    MATCH_BSS;
    int chance = CB_CPU_LAUNCH_BASE + g_MatchSide[side].attack_stock;
    if (CE_Combat[side ^ 1].kd_bars)
        return 0;
    if (CB_CPU_LAUNCH_DOUBLE &&
        (g_Score[side ^ 1] - g_Score[side]) * 512 > CB_COMEBACK_DEFICIT * g_ChartScoringBeats)
        chance <<= 1;
    return chance;
}

/* the side's lead as a Q8 fraction of the comeback deficit (0..256) */
static int lead_q8(int side)
{
    MATCH_BSS;
    int lead = g_Score[side] - g_Score[side ^ 1], full = CB_COMEBACK_DEFICIT * g_ChartScoringBeats / 256;
    if (lead <= 0 || full <= 0) return 0;
    lead = lead * 256 / full;
    return lead > 256 ? 256 : lead;
}

/* Dodge and Counter meter rewards; the leader earns up to 1.5x (plan 7.2) */
static void defence_reward(int side, int points)
{
    Combat_AddMeter(side, points * (256 + (CB_LEADER_BONUS_Q8 * lead_q8(side) >> 8)));
}

static void lose(int side, int points)
{
    MATCH_BSS;
    g_Score[side] = g_Score[side] > points ? g_Score[side] - points : 0;
}

/* D6c under Rebalance (plan 7.2, 9.1, 9.2, 9.5): resolve the attack owned by `owner` arriving at `side`.
 * A reflected attack keeps its owner's strength and profile; any transfer goes to the side that sent it
 * (side ^ 1). Native state patterns only: hit (hit_flag_a, state 0), not hit (state 0), reflect (state 2,
 * power + 1), so every overlay keeps working. Returns 0 for a Reflect, which the caller performs with the
 * vanilla code (it keeps the attack's strength and owner), 1 when resolved here. */
int Combat_Resolve(int side, int owner, int *result, int *bars)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side], *T = &g_MatchSide[owner];
    SideAnim *J = &g_SideAnim[side];
    CombatSide *D = &CE_Combat[side], *A = &CE_Combat[owner];
    const CombatProfile *P = profile(owner);
    u8 *victim = g_Actors[side].actor;
    int heavy = A->flight == 2, res = result[side], out, x;

    if (D->kd_bars)               out = CB_WHIFF;      /* wake-up: a downed side cannot be hit (9.1) */
    else if (S->big_move)         out = heavy && CB_POSE_GUARD_HEAVY ? CB_GUARD_BREAK : CB_WHIFF;   /* 9.5 */
    else if (res == 0xAA)         out = S->perfect ? CB_DODGE : CB_BLOCK;
    else if (res == 0x6E)         out = S->perfect ? CB_REFLECT : heavy ? CB_HIT : CB_COUNTER;
    else                          out = CB_HIT;

    if (out == CB_REFLECT)                    /* Just Jammer: the caller sends it back (vanilla path) */
        return 0;
    x = P->transfer[heavy] + (T->attack_power - 1) * CB_REFLECT_TRANSFER_STEP;
    T->attack_state = 0;
    T->attack_power = 0;
    A->flight = 0;
    switch (out) {
    case CB_BLOCK:                                /* safe: refund to the sender; a heavy still moves 200 */
        J->next_clip = 0xAB;
        D->tint = g_BarFrames > 255 ? 255 : g_BarFrames;   /* the blue guard lasts the block clip (5.8) */
        Combat_AddMeter(side ^ 1, CB_BLOCK_REFUND * 256);
        x = heavy ? CB_BLOCK_HEAVY_TRANSFER : 0;
        goto move;
    case CB_DODGE:
        defence_reward(side, CB_DODGE_REWARD);
        return 1;
    case CB_COUNTER:                              /* points removed from both, not moved; clash effect */
        defence_reward(side, CB_COUNTER_REWARD);  /* the leader's edge from the score before the Counter */
        lose(side, CB_COUNTER_DEFENDER_LOSS);
        lose(side ^ 1, CB_COUNTER_ATTACKER_LOSS);
        J->next_clip = 0xAC;
        result[side] = 0;
        /* effect 0x15 times itself from char+0x1726 (it divides by half of it, exe 80019064): set one bar
         * first, as the vanilla Reflect does. Left unset it was 0 on a dancer that never reflected, and the
         * effect trapped (divide by zero), live run 2026-11-18. */
        *(s16 *)(victim + 0x1726) = (u16)g_BeatTimes[g_BarBeat + 7] - (u16)g_BeatTimes[g_BarBeat + 3];
        Actor_StartEffect(victim, 0x15);
        return 1;
    case CB_GUARD_BREAK:                          /* no knockdown, no status, half the transfer */
        x >>= 1;
        goto shake;
    case CB_HIT: {
        int t = P->kd[heavy];
        u8 ch = g_Actors[owner].actor[4];
        S->hit_flag_a = 1;
        if (P->flags >> heavy & 1)                /* only an armed hit hands over the next solo (9.4) */
            S->hit_flag_b = 1;
        result[side] = 0;
        S->last_attacker = ch;
        bars[side] = t + 1;
        S->recover_bars = S->sitout_bars = D->kd_bars = t + 1;
        if (t == 0) {
            J->next_clip = CB_STAGGER_CLIP;       /* the miss chain does not advance: result stays 0 */
            if (victim[7] == 0)
                Dancer_StartVibration(victim);
        } else {
            J->next_clip = g_HitReactionClip[ch][0];
            if (g_HitReactionClip[ch][1])
                Actor_StartEffect(victim, g_HitReactionClip[ch][1]);
        }
        if (CE_FxMod[owner])                      /* the attack's effect (a reflected one keeps its owner's) */
            CE_FxMod[owner]->hit(side, heavy, side ^ 1);
        if (heavy)                                /* user, 2026-11-19: a heavy knocks a groove lamp off */
            Groove_Knock(side);
        g_BonusBars[side] = 0;
        g_QueuedBeatSound = (rand() & 1) ? 0x10A : 0x107;
    }
    shake:
        g_ScoreFlashRequest[side ^ 1] = 1;
        g_ScoreShakeRequest[side] = 1;
    move:
        g_Score[side] -= x;                       /* the floor after D6c settles a shortfall (vanilla) */
        g_Score[side ^ 1] += x;
    }
    return 1;
}

/* NEW CE (plan 5.8): the Block guard, a blue tint on the blocking dancer for its block clip, after
 * Rebel's Guard. The game rebuilds each dancer's colour matrix (char+0x157C, 3x3 s16 in 4.12, rows R, G, B)
 * and back colour (+0x159C, 3 bytes) every frame in its light update (exe 80022D48, inside
 * Exe_FrameUpdateB) and draws the dancers afterwards from the flush loop (Actor_RequestClip 80027B10,
 * SetColorMatrix at 8002C454): runtime order logged 2026-11-18 (runtime/tint_order.py). So the tint is
 * applied in between, every frame, and needs no restore. Red dims to 1/4, green to 1/2 (equal dimming read
 * violet on screen, 2026-11-18), blue gains 1/4 and a shimmering ambient lift. */
void Combat_Tint(void)
{
    MATCH_BSS;
    int s, k;
    for (s = 0; s < 2; s++) {
        CombatSide *C = &CE_Combat[s];
        s16 *m;
        u8 *b;
        int glow;
        if (!C->tint) continue;
        C->tint = C->tint > g_FrameStep ? C->tint - g_FrameStep : 0;
        m = (s16 *)(g_Actors[s].actor + 0x157C);
        b = g_Actors[s].actor + 0x159C;
        for (k = 0; k < 3; k++) {
            m[k] >>= 2;                           /* red row 1/4 */
            m[k + 3] >>= 1;                       /* green row 1/2: blue, not violet */
            m[k + 6] += m[k + 6] >> 2;            /* blue row 5/4 */
        }
        glow = b[2] + 0x20 + (C->tint & 0x0C) * 4;
        b[0] >>= 2;
        b[1] >>= 1;
        b[2] = glow > 255 ? 255 : glow;
    }
}

/* D6f: a knockdown runs down once per bar (plan 9.1) */
void Combat_EndBar(void)
{
    int s;
    for (s = 0; s < 2; s++) {
        CombatSide *C = &CE_Combat[s];
        CombatFx *m = status_fx(C);
        if (m)                                    /* the status counts its bars (Gravity: commands shown) */
            m->bar(s);
        if (C->kd_bars)
            C->kd_bars--;
    }
}

/* The eight two-bar moves 4, 10, 16, 22, 30, 36, 40, 42 (all even): bit cmd/2 of the mask. */
#define TWO_BAR_MASK ((1u << 2) | (1u << 5) | (1u << 8) | (1u << 11) | (1u << 15) | (1u << 18) | (1u << 20) | (1u << 21))
static const u8 StreakBonus[3] = { CB_STREAK_BONUS_6, CB_STREAK_BONUS_7, CB_STREAK_BONUS_8 };

void Combat_OnAward(int side, int cmd)
{
    MATCH_BSS;
    MatchSide *S = &g_MatchSide[side];
    CombatSide *C = &CE_Combat[side];
    CombatFx *fx;
    int base, m, two;
    if (g_GameType == 3 || Combat_Classic()) return;
    if ((u32)(cmd - 0x7C) < 6) {                  /* Phase 3 (plan 10.2): a miss costs groove points, not below 0 */
        m = C->progress + CB_PROGRESS_MISS;
        C->progress = m > 0 ? m : 0;
        return;
    }
    if (!((u32)(cmd - 1) < 42 || (u32)(cmd - 50) < 31)) return;   /* only completed dance commands */
    two = !(cmd & 1) && cmd < 64 && (TWO_BAR_MASK >> (cmd >> 1) & 1);
    /* Phase 3 (plan 10.2): groove points, which set the command level (match_flow.c Tier_Update) */
    C->progress += (S->perfect ? CB_PROGRESS_JUST : CB_PROGRESS_GOOD) + (two ? CB_PROGRESS_FINISHER : 0);
    base = S->perfect ? CB_GAIN_JUST : CB_GAIN_GOOD;
    if (two) base *= CB_TWO_BAR_FACTOR;
    if ((u32)(S->streak - 6) < 3) base += StreakBonus[S->streak - 6];   /* the pop-up words 6..8 */
    m = Combat_GainQ8(side, base);
    if ((fx = status_fx(C)))                      /* Phase D: a drain cuts the gain */
        m = fx->gain(side, m);
    m += C->meter;
    if (m > CB_CAPACITY_Q8) m = CB_CAPACITY_Q8;
    C->meter = m;
    sync(S, C);
}
