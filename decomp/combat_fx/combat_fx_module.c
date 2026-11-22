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
 * The forbidden-input trap (P4 group A, 2026-11-22) is near the end of this file.
 */
#include "../game_flow/match_judge/match_bss.h"
#include "../game_flow/match_judge/combat_fx.h"

/* the status families as preprocessor values (the enum in combat.h is invisible to #if) */
#define FXE_SIPHON 1
#define FXE_CURSE 2
#define FXE_GRAVITY 3
#define FXE_DRAIN 4
#define FXE_COPY 5
#define FXE_TRAP 6
_Static_assert(FXE_SIPHON == CB_SIPHON && FXE_CURSE == CB_CURSE && FXE_GRAVITY == CB_GRAVITY &&
               FXE_DRAIN == CB_DRAIN && FXE_COPY == CB_COPY && FXE_TRAP == CB_TRAP, "status numbers");

#define XROW(n) CB_FX_##n##_ROW
#define ROW(n) XROW(n)

static void hit(int victim, int heavy, int sender);
static int  points(int victim, int pts, int cmd);
static int  gain(int victim, int q8);
static void bar(int victim);
static void row(int victim, const u16 *seq);

/* the module's header: CE_FxMod points here (the Setup stub before it is written by fx_modules.py) */
__attribute__((section(".fxhead"), used))
const CombatFx FxHeader = { CB_FX_TAG | FX_ID, ROW(FX_NAME), hit, points, gain, bar, row };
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

#if FX_EFFECT == FXE_TRAP
/* ---- P4 group A (2026-11-22): forbidden-input traps (Shorty, Strike, Burger Dog, Tsutomu). NEW CE. ----
 *
 * User spec Part XI s52 and the November 21 amendment s8: a trap marks one button that must NOT be pressed during
 * the victim's next commands. It is built on the game's own parser (decomp/main_executable/readable/pad_input.c):
 *   - The marked button is never one of the command's own buttons, nor R1/R2 (Jammer, Dodge), and only a button the
 *     victim's command mode reads (Normal 0xF06A, Mix 0xF0FA, Easy 0xF060: the ENTRY masks at exe 8004EDB4). So
 *     there is no ambiguous duplicate and no impossible command. A command with no such button is neither trapped
 *     nor counted.
 *   - The native step counter already forgives up to two wrong buttons between two correct steps
 *     (PadJudge_CountCommandSteps), so one trap press does not by itself break the command. The trap adds its own
 *     small penalty: points (status.trap.penalty per strength, not below 0) and, for a profile with meter_penalty,
 *     meter. At most once per command, so a trap's whole cost is bounded by its command count.
 *   - It is shown with the command, from the moment the row shows it: the button's own icon on a red frame,
 *     crossed by a red slash (a thin quad), left of the row's frame (a symbol and a border, not colour alone). It greys out
 *     when sprung.
 *   - Kinds (profile flags bits 2-3):
 *       0 an arrow the command does not use (Strike, Foot Trap);
 *       1 a face button (Shorty, Candy Trap);
 *       2 the mirror of an arrow the command uses, else any unused arrow (Burger Dog, Grease Trap: deceptive,
 *         still marked);
 *       3 any button the mode reads (Tsutomu, Pop Quiz).
 *   - It counts commands shown (effect_arg per strength), from the first command shown after the victim is up
 *     again. The command on the row when the hit lands has already been judged and is skipped. status_budget holds
 *     the current command's window clock; purify holds the flags 1 sprung, 2 armed, 4 a CPU slip due, 8 a CPU side.
 *   - A CPU victim's pad is not read (2026-11-22: one-pad VERSUS makes P2 a CPU; a press on its pad must not count).
 *     It springs an armed trap with a chance in 256 of
 *     trap_cpu_slip - level (at least 8), decided when the command appears and sprung at the middle of the bar
 *     (beat 2.5).
 */
extern s32 g_XaClock;                     /* @0x8008A354 */
extern s32 g_FrameStep;                   /* @0x8006EE8C */
extern u32 *g_PrimNextPtr;                /* @0x80052E10 */
extern u32 *g_OrderingTableTop;           /* @0x8006EE74 */
extern const HudSprite g_HudSprites[10];  /* @0x80055FCC */
extern int rand(void);                    /* exe 8004B5DC (fx_modules.py FUNCTIONS) */

#define g_BeatPosition  AT(s32, 0x8005FBB4u)
#define g_HistoryIndex  AT(s32, 0x800606F8u)
#define g_History       ARR(u8, 0x8005FDB8u)     /* [side * 0x4A0 + index * 8 + 2]: newly pressed buttons */

/* the D5 human test of match_frame.c, with the CE DEBUG CPU LEVEL override (exe 800527FC + side). It is reached
 * from 80052840 as there: a lui/lo pair inside 800527F4..8005283F would follow the relocated VsNames table. */
static int human(int side)
{
    MATCH_BSS;
    int t = g_GameType;
    u32 end;
    if (t == 0 || (t != 2 && (g_ActiveSide != 0) != side))
        return 0;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return t >= 3 || *(volatile u8 *)(end - 0x44 + side) == 0xFF;
}

/* the marked button's bit number + 1 for this command, 0 for none; stable while the command is on the row */
static int trap_button(int side, const u16 *seq, u32 key)
{
    MATCH_BSS;
    static const u16 entry[3] = {0xF06A, 0xF0FA, 0xF060};
    static const u16 kinds[4] = {0xF000, 0x00F0, 0xF000, 0xF0F0};
    u32 used = 0, cand;
    int kind = P->flags >> 2 & 3, k;
    for (k = 0; seq[k]; k++)
        used |= seq[k];
    cand = entry[g_PlayerCommandMode[side] % 3] & kinds[kind] & ~used;
    if (kind == 2 && (used & 0xF000)) {           /* Grease Trap: the mirror of a used arrow, when one is free */
        u32 m = ((used & 0x3000) << 2 | (used & 0xC000) >> 2) & cand;
        if (m)
            cand = m;
    }
    for (k = key & 15; cand; k = (k + 1) & 15)
        if (cand >> k & 1)
            return k + 1;
    return 0;
}

/* u, v (relative to HUD sheet 0 unless bit 7 of the third byte), CLUT sheet, and CLUT row of the row icons
 * (Hud_DrawCommandRow, Game Flow 800981D4): Tri, O, X, Sq (bits 4-7), Up, Right, Down, Left (bits 12-15) */
static const u8 Icon[8][4] = {
    {0xB6, 0x4D, 0x80 | 4, 0x0E}, {0xD8, 0x40, 3, 0}, {0x80, 0x4D, 3, 0}, {0xCC, 0x4D, 0x80 | 4, 0x0E},
    {0xAC, 0x40, 9, 0}, {0x80, 0x40, 9, 3}, {0xC2, 0x40, 9, 1}, {0x96, 0x40, 9, 2}};

static u32 *packet(int n)
{
    u32 *p = g_PrimNextPtr, *ot = g_OrderingTableTop + 3;    /* the row's slot (OT_TOP_SLOT(3)) */
    g_PrimNextPtr = p + n;
    p[0] = (n - 1) << 24 | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return p;
}

static void tile(int x, int y, int w, int h, u32 rgb)
{
    u32 *p = packet(4);
    p[1] = 0x60000000 | rgb;
    p[2] = (u16)x | y << 16;
    p[3] = w | h << 16;
}

/* linked front to back: the last packet linked into the slot is drawn first */
static void draw(int side, int b, int sprung)
{
    const u8 *e = Icon[b < 8 ? b - 4 : b - 8];
    /* left of the row's frame, on the row's line: above the final button it covered the native JAMMER / DODGE hint
     * (runtime 2026-11-22) */
    int x = (side ? 0x11D : 0x1E) - 24, y = 0x71 + 2;
    int rel = !(e[2] & 0x80);
    u32 red = sprung ? 0x404040 : 0x1818D0, *p;
    p = packet(6);                                /* the slash: a 3-pixel flat quad (POLY_F4) corner to corner; GPU */
    p[1] = 0x28000000 | red;                      /* lines (LINE_F2) did not show in DuckStation, 2026-11-22 */
    p[2] = (u16)x | y << 16;
    p[3] = (u16)(x + 3) | y << 16;
    p[4] = (u16)(x + 18) | (y + 13) << 16;
    p[5] = (u16)(x + 21) | (y + 13) << 16;
    p = packet(5);                                /* the icon */
    p[1] = 0x64000000 | (sprung ? 0x303030 : 0x808080);
    p[2] = (u16)x | y << 16;
    p[3] = (u8)(e[0] + (rel ? g_HudSprites[0].u : 0)) | (u8)(e[1] + (rel ? g_HudSprites[0].v : 0)) << 8 |
           (u32)(u16)(g_HudSprites[e[2] & 15].clut + e[3] * 0x40) << 16;
    p[4] = 0x15 | 0x0D << 16;
    p = packet(2);                                /* its texture page, as the row sets it (SetDrawTPage 1, 1) */
    p[1] = 0xE1000600 | (g_HudSprites[0].tpage & 0x9FF);
    tile(x, y, 0x15, 0x0D, 0x101010);             /* dark inside */
    tile(x - 2, y - 2, 0x19, 0x11, red);          /* the frame */
}

static void spring(int victim, CombatSide *D)
{
    MATCH_BSS;
    static const u16 pen[2] = {CB_TRAP_PENALTY_0, CB_TRAP_PENALTY_1};
    int p = pen[D->status_level - 1], m = P->flags >> 4 & 3;
    D->purify |= 1;
    g_Score[victim] = g_Score[victim] > p ? g_Score[victim] - p : 0;
    g_ScoreShakeRequest[victim] = 1;
    if (m)
        Combat_AddMeter(victim, -m * CB_BURN_STEP * 256);
}

static void row(int victim, const u16 *seq)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    SideAnim *A = &g_SideAnim[victim];
    u32 key = (u16)A->field_0x00;
    int bit = trap_button(victim, seq, key >> 2);
    if (key != D->status_budget) {                /* a new command on the row */
        if ((D->purify & 2) && !--D->status_bars) {
            end(D);
            return;
        }
        D->status_budget = key;
        D->purify = 0;
        if (bit) {
            int c = CB_TRAP_CPU_SLIP - g_MatchSide[victim].cpu_level;
            D->purify = human(victim) ? 2 : 2 | 8 | ((rand() & 255) < (c < 8 ? 8 : c)) << 2;
        }
    }
    if (!(D->purify & 2))
        return;
    if (!(D->purify & 1)) {
        if (D->purify & 4) {
            if ((g_BeatPosition & 0x3FF) >= 0x280)
                spring(victim, D);
        } else if (!(D->purify & 8)) {
            /* this frame's new samples, as PadJudge_ReadBar replays them, from the window's opening to the
             * bar's judgement (beat 4 + the Good window, match_frame.c D5) */
            int step = g_FrameStep, clock = g_XaClock - step + 1, idx = g_HistoryIndex - step + 1, i;
            int jt = g_BeatTimes[g_BarBeat + 3];
            if (jt < A->field_0x00)
                jt = g_BeatTimes[g_BarBeat + 7];
            jt += g_JudgeWindowGood;
            while (idx < 0)
                idx += 148;
            for (i = 0; i < step; i++, clock++) {
                if (clock >= A->field_0x00 && clock <= jt &&
                    (*(u16 *)(g_History + victim * 0x4A0 + idx * 8 + 2) >> (bit - 1) & 1)) {
                    spring(victim, D);
                    break;
                }
                if (++idx > 147)
                    idx = 0;
            }
        }
    }
    draw(victim, bit - 1, D->purify & 1);
}
#else
static void row(int victim, const u16 *seq) { (void)victim; (void)seq; }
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
#elif FX_EFFECT == FXE_TRAP
    /* the count of commands per strength; the command on the row now has been judged and is skipped */
    MATCH_BSS;
    apply(victim, heavy, sender, P->effect_arg[heavy], (u16)g_SideAnim[victim].field_0x00, 0);
#else
#error "FX_EFFECT names no effect family"
#endif
}
