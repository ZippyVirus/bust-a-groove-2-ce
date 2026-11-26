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
 * The forbidden-input trap (P4 group A), the command transformations (group B) and the visual and timing
 * interference (group C, all 2026-11-22) are near the end.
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
#define FXE_TRANSFORM 7
#define FXE_INTERFERE 8
_Static_assert(FXE_SIPHON == CB_SIPHON && FXE_CURSE == CB_CURSE && FXE_GRAVITY == CB_GRAVITY &&
               FXE_DRAIN == CB_DRAIN && FXE_COPY == CB_COPY && FXE_TRAP == CB_TRAP &&
               FXE_TRANSFORM == CB_TRANSFORM && FXE_INTERFERE == CB_INTERFERE, "status numbers");

#define XROW(n) CB_FX_##n##_ROW
#define KIND(D) (P->flags >> (2 * (D)->status_level) & 3)   /* per-strength kind: flags bits 2-3 light, 4-5 heavy */
#define ROW(n) XROW(n)

static void hit(int victim, int heavy, int sender);
static int  points(int victim, int pts, int cmd);
static int  gain(int victim, int q8);
static void bar(int victim);
static void row(int victim, const u16 *seq, u32 *icons);
static int  pick(int victim, int id);

/* the module's header: CE_FxMod points here (the Setup stub before it is written by fx_modules.py) */
__attribute__((section(".fxhead"), used))
const CombatFx FxHeader = { CB_FX_TAG | FX_ID, ROW(FX_NAME), hit, points, gain, bar, row, pick };
#define P (&FxHeader.profile)

static __attribute__((unused)) int completed(int cmd) { return (u32)(cmd - 1) < 42 || (u32)(cmd - 50) < 31; }

#if FX_EFFECT == FXE_SIPHON || FX_EFFECT == FXE_CURSE || FX_EFFECT == FXE_COPY
/* ---- NEW CE (2026-11-23, user: "Character-Specific Attack Effect Feedback", ATTACK_FEEDBACK.md): score feedback ----
 * Curse (Pinky): a violet "-N" rises from the victim's score for each award it withholds (the score already shows the
 * reduced total; nothing more is taken). Siphon (Hiro): a gold "-N" leaves the victim's score, flies to the thief's
 * and lands there as "+N". Copy (Columbo): a cyan "+N" (no minus: the victim keeps its award) appears over the victim's
 * score and flies to Columbo's. A wash of the colour over the victim's score panel marks the status starting (bright)
 * and ending (dim; a Curse cleansed by Justs ends bright again). Drawn from the row hook, which runs every frame the
 * victim's row is drawn while this module owns the status; to draw the end cue the module keeps CombatSide.fx until
 * the cue is over (end() below), and every hook checks `status` first, so an ended status applies nothing. The digits
 * are the score panel's own (HUD sheet 0, v - 0x70, 16 x 5; sheet order 1..9, 0) through the next CLUT row of their
 * block (g_HudSprites[4].clut + 0x40: white digits, black outline; the panel's own row is green, which no tint turns
 * gold or violet: runtime/digit_palettes.png), drawn at the panel's own size (1.5x until 2026-11-24) through the
 * exe's scaled-quad routine; the sign is a 1-pixel bar. */
extern const HudSprite g_HudSprites[10];  /* @0x80055FCC */
extern u32 *g_PrimNextPtr;                /* @0x80052E10 */
extern u32 *g_OrderingTableTop;           /* @0x8006EE74 */
extern s32 g_FrameStep;                   /* @0x8006EE8C */
extern void PolyFT4_DrawScaledCentered_Exe(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                           u16 tpage, int scale, int semi, void *ot);   /* exe 8002D68C */
#if FX_EFFECT == FXE_CURSE
static const u8 Hue[3] = {0xB8, 0x48, 0xE8};        /* violet */
#elif FX_EFFECT == FXE_SIPHON
static const u8 Hue[3] = {0xF0, 0xC0, 0x28};        /* gold */
#else
static const u8 Hue[3] = {0x38, 0xE0, 0xF0};        /* cyan */
#endif
#define POP_FRAMES 54
static struct { s16 value; u8 t, from, to, wash, dim, cleansed; } Pop = {0, 0, 0, 0, 0, 0, 0};

static void pop(int from, int to, int value)
{
    Pop.value = value; Pop.t = POP_FRAMES; Pop.from = from; Pop.to = to;
}

/* a top-slot TILE, 50/50 blended with what is under it (the HUD's own blend mode) */
static void tile0(int x, int y, int w, int h, u32 rgb, int semi)
{
    u32 *p = g_PrimNextPtr, *ot = g_OrderingTableTop;
    g_PrimNextPtr = p + 4;
    p[0] = 3u << 24 | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    p[1] = (semi ? 0x62000000u : 0x60000000u) | rgb;
    p[2] = (u16)x | (u32)(u16)y << 16;
    p[3] = w | h << 16;
}

static u32 bgr(int k)        /* the hue at brightness k / 128 as a packet colour */
{
    return (u32)(Hue[2] * k >> 7) << 16 | (Hue[1] * k >> 7) << 8 | (Hue[0] * k >> 7);
}

static void feedback(void)
{
    int e = POP_FRAMES - Pop.t, x, y, v = Pop.value, a, k, gain;
    u32 sign;
    if (Pop.wash) {                               /* the panel wash: P1 x 18..218, P2 294..494, y 202..222 */
        k = Pop.wash * (Pop.dim ? 3 : 8);
        tile0(Pop.from ? 294 : 18, 202, 200, 20, bgr(k), 1);
        Pop.wash = Pop.wash > g_FrameStep ? Pop.wash - g_FrameStep : 0;
    }
    if (!Pop.t)
        return;
    /* where: the score's right edge (P1 0xA2 + 16, P2 0x1A7 + 16), rising; Siphon and Copy fly to the owner's score
     * in the middle third, along an arc (user, 2026-11-24: "should transfer in an arc rather than horizontally
     * straight"): a parabola 28 px high at its middle */
    a = Pop.from ? 0x1A7 + 16 : 0xA2 + 16;
    x = Pop.to ? 0x1A7 + 16 : 0xA2 + 16;
    y = 0xD5 - 20 - e / 4;                        /* above the name label (runtime image t, 2026-11-23) */
    if (Pop.from == Pop.to || e < 18)
        x = a;
    else if (e < 36) {
        x = a + (x - a) * (e - 18) / 18;
        y -= 28 * 4 * (e - 18) * (36 - e) / (18 * 18);
    }
    k = Pop.t < 12 ? Pop.t * 10 : 128;             /* full brightness (the counter's), fading over its last 12
                                                    * frames (120 until 2026-11-24: about 6 % dimmer than the counter) */
    /* user, 2026-11-24: points lost in the Circle icon's red (its fill, 255 82 49, from the white digit row tinted
     * 0x80 0x29 0x19; runtime/icon_colours.py), points gained in the score counter's green. Curse: lost; Copy: gained;
     * Siphon: lost until it reaches the thief's score, then gained. 2026-11-25: gains no longer use the counter's own
     * green row (g_HudSprites[4].clut, VRAM 1008,71): its entry 0 is 0x8000, opaque black, and the digit cells'
     * background is index 0, so every gained digit drew a black 16 x 5 box (user: "Sprite blotches appear behind any
     * subtraction point sprites"); the counter hides it on its dark panel. Both now use the white row (+0x40, entry 0
     * transparent); a pure green tint turns its grey ramp into the counter's green ramp within a step or two. */
    gain = FX_EFFECT == FXE_COPY || (FX_EFFECT == FXE_SIPHON && e >= 36);
    do {                                          /* digits right to left at the score panel's own size (user,
                                                   * 2026-11-24: 1.5x read too big) and spacing, 15 px */
        int d = v % 10;
        x -= 15;
        PolyFT4_DrawScaledCentered_Exe((gain ? 0 : 0x80) * k >> 7, (gain ? 0x80 : 0x29) * k >> 7, (gain ? 0 : 0x19) * k >> 7,
                                       x + 8, y, g_HudSprites[0].u + ((d + 9) % 10) * 16, g_HudSprites[0].v - 0x70,
                                       g_HudSprites[4].clut + 0x40, 16, 5, g_HudSprites[0].tpage, 4096,
                                       0, g_OrderingTableTop);
        v /= 10;
    } while (v);
    /* the sign: "-" for points taken from the victim (Curse; Siphon until it lands), "+" for points arriving (Copy;
     * Siphon once it reaches the thief's score); sized to the 5-pixel digits */
    sign = gain ? (0xE6 * k >> 7) << 8 : (0x31 * k >> 7) << 16 | (0x52 * k >> 7) << 8 | (0xFF * k >> 7);
    tile0(x - 5, y, 5, 1, sign, 0);
    if (gain)
        tile0(x - 3, y - 2, 1, 5, sign, 0);
    Pop.t = Pop.t > g_FrameStep ? Pop.t - g_FrameStep : 0;
}
#endif

#if FX_EFFECT == FXE_SIPHON || FX_EFFECT == FXE_CURSE || FX_EFFECT == FXE_COPY
/* after apply(): when this module's status took hold, the bright activation wash on the victim's score panel; a
 * stale number from an earlier match or status is dropped */
static void lit(int victim)
{
    CombatSide *D = &CE_Combat[victim];
    if (D->status != FX_EFFECT || D->fx != FX_SIDE + 1)
        return;
    Pop.t = 0; Pop.wash = 24; Pop.dim = 0; Pop.cleansed = 0; Pop.from = victim;
}

/* the status ends; the module keeps `fx` until its end cue is drawn (feedback(), row()) */
static void end(CombatSide *D) { D->status = 0; Pop.wash = 24; Pop.dim = !Pop.cleansed; }
#else
static void end(CombatSide *D) { D->status = 0; D->fx = 0; }
#endif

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
    if (!D->status)                               /* ended: only its end cue is left (2026-11-23) */
        return pts;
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
    if (cut) {                                    /* the feedback shows exactly this amount (2026-11-23) */
#if FX_EFFECT == FXE_CURSE
        pop(victim, victim, cut);
#else
        pop(victim, D->status_owner, cut);
#endif
#if FX_EFFECT != FXE_COPY
        g_ScoreShakeRequest[victim] = 2;          /* withheld or stolen: a slight shake; a Copy takes nothing */
#endif
    }
#if FX_EFFECT != FXE_COPY
    pts -= cut;
#endif
#if FX_EFFECT == FXE_CURSE
    if (done && g_MatchSide[victim].perfect && !--D->purify) {
        D->status_bars = 1;                       /* cleansed: ends below */
        Pop.cleansed = 1;
    }
#else
    g_Score[D->status_owner] += cut;
#endif
    if (!--D->status_bars || !D->status_budget)
        end(D);
    return pts;
}
#elif FX_EFFECT == FXE_INTERFERE
/* P4 group C (Bi-O, Blood Veil / Infection): every Just takes one command off the blood's count (spec s51:
 * "consecutive Just commands gradually help remove the effect"); the command on the row keeps its splats */
static int points(int victim, int pts, int cmd)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    if (KIND(D) == 2 && completed(cmd) && g_MatchSide[victim].perfect && D->status_bars > 1)
        D->status_bars--;
    return pts;
}
#elif FX_EFFECT == FXE_TRAP
/* NEW CE (user brief 2026-11-23): a command whose trap was sprung may still complete (the parser forgives a stray
 * button), but it does not restore the combo the press broke: the judge has just counted it (match_judge.c D6e,
 * before the score), so the streak goes back to 0 and the next command starts the chain again */
static int points(int victim, int pts, int cmd)
{
    MATCH_BSS;
    (void)cmd;
    if ((CE_Combat[victim].purify & 3) == 3)
        g_MatchSide[victim].streak = 0;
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

#if FX_EFFECT >= FXE_TRAP || FX_EFFECT == FXE_GRAVITY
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

/* Packets for the row's overlays (P4 groups A to C). packet() links into the row's ordering-table slot
 * (OT_TOP_SLOT(3)), so it is drawn before (under) the row's own packets linked earlier this frame: linked front to
 * back, the last packet linked into a slot is drawn first. words() only allocates, for splice() and over(). */
extern s32 g_XaClock;                     /* @0x8008A354 */
extern s32 g_FrameStep;                   /* @0x8006EE8C */
extern u32 *g_PrimNextPtr;                /* @0x80052E10 */
extern u32 *g_OrderingTableTop;           /* @0x8006EE74 */
extern int rand(void);                    /* exe 8004B5DC (fx_modules.py FUNCTIONS) */

#define XY(x, y) ((u16)(x) | (u32)(u16)(y) << 16)

static __attribute__((unused)) u32 *packet(int n)
{
    u32 *p = g_PrimNextPtr, *ot = g_OrderingTableTop + 3;    /* the row's slot (OT_TOP_SLOT(3)) */
    g_PrimNextPtr = p + n;
    p[0] = (n - 1) << 24 | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return p;
}

static __attribute__((unused)) void tile(int x, int y, int w, int h, u32 rgb)
{
    u32 *p = packet(4);
    p[1] = 0x60000000 | rgb;
    p[2] = XY(x, y);
    p[3] = w | h << 16;
}

static __attribute__((unused)) u32 *words(int n)
{
    u32 *q = g_PrimNextPtr;
    g_PrimNextPtr = q + n;
    return q;
}

/* Put packet q (n words, its tag written here) into the row's list right after the icon's DR_TPAGE p, so it is
 * drawn with the icon (after the row's frame, before the icon's SPRT at p + 2). q goes before whatever p linked to,
 * so several splices on one icon all stay in the list, the last one drawn first (2026-11-22; until then q linked to
 * p + 2 directly, which kept only the last of several). */
static __attribute__((unused)) void splice(u32 *p, u32 *q, int n)
{
    q[0] = (u32)(n - 1) << 24 | (p[0] & 0xFFFFFF);
    p[0] = (p[0] & 0xFF000000) | ((u32)q & 0xFFFFFF);
}

/* A CPU victim cannot read a picture: like Gravity it slips (its command fails) with about pct% per bar, decided
 * per frame (2/13 of the chance in 1000 per frame) */
static __attribute__((unused)) void cpu_slip(int victim, int pct)
{
    MATCH_BSS;
    int k;
    if (!human(victim))
        for (k = 0; k < g_FrameStep; k++)
            if (rand() % 1000 < pct * 2 / 13)
                g_SideAnim[victim].steps_entered = -1;
}
#endif

#if FX_EFFECT == FXE_TRAP || FX_EFFECT == FXE_INTERFERE
/* ---- P4 group C (2026-11-22): the false 4th-beat cue (Kelly / McLoad; Tsutomu's Pop Quiz). NEW CE. ----
 * A hollow red ring around the row's 4th-beat box (the native red box: piece 6 of Hud_DrawCommandFrame, centre
 * x 214 / 469, y 0x71 + 8), growing for 8 ticks from a time halfway between two beats. Its own shape: a 2-pixel
 * outline around the box, never the box's filled red bounce, and never on a beat. The real cue, the judge and the
 * music are unchanged (spec s45: "real timing and finishing commands remain intact"; s52: a false fourth-beat
 * prompt is marked by its shape, not by colour alone). */
static int pulse(int side, int t)
{
    int age = g_XaClock - t, x = 214 + side * 255, y = 0x71 + 8, w = 17 + age, h = 11 + age / 2;
    if ((u32)age >= 8)
        return 0;
    tile(x - w, y - h, 2 * w, 2, 0x1818D0);
    tile(x - w, y + h - 2, 2 * w, 2, 0x1818D0);
    tile(x - w, y - h, 2, 2 * h, 0x1818D0);
    tile(x + w - 2, y - h, 2, 2 * h, 0x1818D0);
    return 1;
}

/* the false pulses of the bar on the row: halfway between beats 3 and 4, and (two) between beats 2 and 3 */
static int false_cues(int side, int two)
{
    MATCH_BSS;
    const s16 *b = &g_BeatTimes[g_BarBeat];
    int on = pulse(side, (b[2] + b[3]) / 2);
    if (two)
        on |= pulse(side, (b[1] + b[2]) / 2);
    return on;
}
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
 *   - It is shown with the command, from the moment the row shows it (draw() below). Since 2026-11-23 (user: "integrate
 *     forbidden inputs directly into the command sequences") as an inline anti-note: the button's own icon just
 *     before the command's first button, a small gap apart, glowing red, crossed by a red slash with dark edges, and a
 *     thin red line under the whole command, which shows that the ban covers the whole command (the parser checks
 *     the command's whole input window, so a timed anti-note on one beat would mislead; the user's Option B). Dark
 *     grey once sprung. 2026-11-22: the icon at the bar's far left, glowing; before that, left of the row's frame on a
 *     red frame crossed by a red slash.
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
extern const HudSprite g_HudSprites[10];  /* @0x80055FCC */

#define g_BeatPosition  AT(s32, 0x8005FBB4u)
#define g_HistoryIndex  AT(s32, 0x800606F8u)
#define g_History       ARR(u8, 0x8005FDB8u)     /* [side * 0x4A0 + index * 8 + 2]: newly pressed buttons */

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

static int length(const u16 *a)
{
    int n = 0;
    while (a[n])
        n++;
    return n;
}

/* Each button icon's silhouette, the first and last opaque column of its 13 rows (255: none), read from VRAM through
 * the icon's own CLUT (notes/combat_rebalance_20261117/runtime/icon_masks.py, icon_masks.json): Triangle, Circle,
 * Cross, Square, Up, Right, Down, Left, the Icon table's order. */
static const u8 Shape[8][13][2] = {
    {{8, 12}, {7, 13}, {6, 14}, {5, 15}, {4, 16}, {3, 17}, {2, 18}, {1, 19}, {0, 20}, {0, 20}, {1, 19}, {2, 18}, {255, 255}},  /* Triangle */
    {{6, 13}, {4, 15}, {2, 17}, {1, 18}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {1, 18}, {2, 17}, {4, 15}, {6, 13}},  /* Circle */
    {{1, 18}, {1, 18}, {1, 18}, {2, 17}, {3, 16}, {5, 14}, {5, 14}, {3, 16}, {2, 17}, {1, 18}, {1, 18}, {1, 18}, {255, 255}},  /* Cross */
    {{1, 18}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {0, 19}, {1, 18}},  /* Square */
    {{8, 12}, {5, 15}, {2, 18}, {0, 20}, {0, 20}, {0, 20}, {0, 20}, {1, 19}, {4, 16}, {4, 16}, {4, 16}, {5, 15}, {6, 14}},  /* Up */
    {{9, 15}, {8, 16}, {8, 17}, {1, 18}, {0, 19}, {0, 20}, {0, 20}, {0, 20}, {0, 19}, {1, 18}, {8, 17}, {8, 16}, {9, 15}},  /* Right */
    {{6, 14}, {5, 15}, {4, 16}, {4, 16}, {4, 16}, {1, 19}, {0, 20}, {0, 20}, {0, 20}, {0, 20}, {2, 18}, {5, 15}, {8, 12}},  /* Down */
    {{5, 11}, {4, 12}, {3, 12}, {2, 19}, {1, 20}, {0, 20}, {0, 20}, {0, 20}, {1, 20}, {2, 19}, {3, 12}, {4, 12}, {5, 11}},  /* Left */
};

/* The marked button (user, 2026-11-22: "inside the command bar, glowing a bright red, like how the attack balls
 * glow"; until then its icon sat left of the bar on a red frame, crossed by a slash). It is the button's own icon,
 * inside the bar left of the command (just left of the bar when the command fills it), modulated bright red, with a
 * red glow that outlines the icon itself (the same day: "it should be outlining the arrow itself", not a square):
 * the icon's silhouette (Shape) grown by a diamond of radius r, drawn as one additive 1-pixel row per line behind the
 * icon, in two layers: a bright inner rim (r 1) and a dimmer outer one. Animated: the glow breathes (a triangle wave
 * of 64 ticks, about a second): the icon and both rims brighten and the outer rim grows from 2 to 5 pixels; a
 * white-hot shine, a 4-pixel slice of the icon drawn bright over it, sweeps across it in 18 of every 32 ticks. Dark
 * grey without glow or shine once sprung. Spliced into the row's own list right after its first icon's page (drawn
 * after the bar's frame, so on top of it): additive page, the rims, the row's page again, the icon, the shine, then
 * the row's icons. */
/* A 1-pixel line (LINE_F2) spliced like the icon's other layers (drawn over the icon) */
static void line(u32 *icons, int x0, int y0, int x1, int y1, u32 rgb)
{
    u32 *q = words(4);
    q[1] = 0x40000000 | rgb;
    q[2] = XY(x0, y0);
    q[3] = XY(x1, y1);
    splice(icons, q, 4);
}

static void draw(int side, int b, int sprung, u32 *icons, int n)
{
    int k = b < 8 ? b - 4 : b - 8;
    const u8 *e = Icon[k], (*sh)[2] = Shape[k];
    int rel = !(e[2] & 0x80), w = (g_XaClock * 2) & 63, bar = side ? 0x11D : 0x1E, s = g_XaClock & 31;
    int left = (s16)icons[7 * (n - 1) + 4], y = (s16)(icons[4] >> 16), x = left - 29, i;
    u32 uv = (u8)(e[0] + (rel ? g_HudSprites[0].u : 0)) | (u8)(e[1] + (rel ? g_HudSprites[0].v : 0)) << 8 |
             (u32)(u16)(g_HudSprites[e[2] & 15].clut + e[3] * 0x40) << 16, *q, red = sprung ? 0x404040 : 0x1818FF;
    w = w < 32 ? w : 63 - w;                      /* 0..31..0 */
    if (x < bar + 2)                              /* a command that fills the bar: the anti-note at its left edge */
        x = bar + 2;
    /* NEW CE 2026-11-23: the slash (dark, red, red, dark: drawn over the icon and its shine) and the scope line
     * under the command, from the anti-note to the end of the last button */
    for (i = -1; i < 3; i++)
        line(icons, x + 1 + i, y, x + 18 + i, y + 12, (unsigned)i < 2 ? red : 0);
    q = words(4);
    q[1] = 0x60000000 | red;
    q[2] = XY(x, y + 15);
    q[3] = ((s16)icons[4] + 20 - x) | 1 << 16;
    splice(icons, q, 4);
    if (!sprung && s < 18) {                      /* the shine: drawn after the icon */
        q = words(5);
        q[1] = 0x64C0C0FF;
        q[2] = XY(x + s, y);
        q[3] = uv + s;
        q[4] = 4 | 0x0D << 16;
        splice(icons, q, 5);
    }
    q = words(5);
    q[1] = 0x64000000 | (sprung ? 0x303030 : (0x30u + w) << 16 | (0x30u + w) << 8 | 0xFF);
    q[2] = XY(x, y);
    q[3] = uv;
    q[4] = 0x15 | 0x0D << 16;
    splice(icons, q, 5);
    q = words(2);
    q[1] = icons[1];                              /* the row's page, for the icon and the row after it */
    splice(icons, q, 2);
    if (sprung)
        return;
    for (b = 0; b < 2; b++) {                     /* the outer (breathing) rim, then the inner one */
        int r = b ? 1 : 2 + (w >> 3), ry, dy;
        for (ry = -r; ry < 13 + r; ry++) {
            int lo = 99, hi = -99;
            for (dy = -r; dy <= r; dy++) {
                int yy = ry + dy, g = r - (dy < 0 ? -dy : dy);
                if ((unsigned)yy < 13 && sh[yy][0] != 255) {
                    if (sh[yy][0] - g < lo)
                        lo = sh[yy][0] - g;
                    if (sh[yy][1] + g > hi)
                        hi = sh[yy][1] + g;
                }
            }
            if (lo > hi)
                continue;
            q = words(4);
            q[1] = 0x62000000 | (b ? 0x30u + 2 * w : 0x18u + w);    /* red only */
            q[2] = XY(x + lo, y + ry);
            q[3] = (hi - lo + 1) | 1 << 16;
            splice(icons, q, 4);
        }
    }
    q = words(2);
    q[1] = (icons[1] & ~0x60u) | 0x20;            /* additive blending (abr 1) for the rims */
    splice(icons, q, 2);
}

static void spring(int victim, CombatSide *D)
{
    MATCH_BSS;
    static const u16 pen[2] = {CB_TRAP_PENALTY_0, CB_TRAP_PENALTY_1};
    int p = pen[D->status_level - 1], m = P->flags >> 4 & 3;
    D->purify |= 1;
    /* NEW CE (user brief 2026-11-23): a forbidden press breaks the combo: the streak starts again, so COOL,
     * CHILLIN' and FREEZE must be rebuilt (lamps already lit stay); points() keeps this command from restoring it */
    g_MatchSide[victim].streak = 0;
    g_Score[victim] = g_Score[victim] > p ? g_Score[victim] - p : 0;
    g_ScoreShakeRequest[victim] = 2;              /* slight (2026-11-23): a penalty, not a hit */
    if (m)
        Combat_AddMeter(victim, -m * CB_BURN_STEP * 256);
}

static void row(int victim, const u16 *seq, u32 *icons)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    SideAnim *A = &g_SideAnim[victim];
    u32 key = (u16)A->field_0x00;
    if (D->kd_bars)
        return;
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
    if (seq[0])
        draw(victim, bit - 1, D->purify & 1, icons, length(seq));
    if ((P->flags & 0x40) && D->status_level == 1 && !(D->purify & 1))
        false_cues(victim, 0);                    /* Pop Quiz (P4 group C): the false 4th-beat pulse as well */
}
#endif

#if FX_EFFECT == FXE_TRANSFORM
/* ---- P4 group B (2026-11-22): command transformations (Frida, Comet / Sushi Boy, Capoeira / Chichi & Sally). ----
 * NEW CE. User spec s42/s46/s49/s53, amendment s8 group B: "changes to actual accepted inputs must be clearly
 * communicated before the command begins"; "visual transformations must have predictable behavior"; never an
 * impossible or invisible requirement; one command transformation at a time (the single-status rule).
 *
 * The kind is per strength (profile flags bits 2-3 light, 4-5 heavy):
 *   0 Transmutation (Comet): the offered command becomes another command of the victim's own list with as many
 *     buttons (any final button);
 *   1 Wet Paint / Wolf Hunt (Frida): the nearest other command of the victim's own list with as many buttons: the
 *     fewest changed steps, a changed final button counting 8 (so the final stays when it can); the heavy takes up to
 *     one step more than the nearest. (Until 2026-11-22 it had to differ in exactly 1 / 1..2 earlier steps with the
 *     same final; that left 0 to 30% of the Mix moves and 29 to 71% of the Normal ones with no change possible,
 *     runtime/xform_coverage.py, so the status could wait for most of a match.)
 *   2 Alien Transmission (Capoeira, light): the row's icons wobble up and down (at most 3 pixels);
 *   3 Shrink Ray (Capoeira, heavy): the row's icons drawn at about half size (3/4 until 2026-11-23; user: "make the
 *     command bar shrinking effect way smaller").
 * Kinds 0 and 1 change what is accepted, so they act where the game chooses the command (Command_SelectNext,
 * Combat_Pick -> pick): the row, the pad judge (its forward step count against command_len) and the CPU all read the
 * new command from its first frame, before its input window opens. Only normal one-bar moves (1..42 but the
 * two-bar 4, 10, 16, 22, 30, 36, 40, 42) are changed, into normal one-bar moves of the same length; specials and
 * two-bar moves are offered unchanged and not counted. Frida's changed steps get a paint-orange frame. Comet's
 * transmuted command (2026-11-23, user: no "purple box behind their command inputs"; "the commands move in a circle
 * with a hazy effect behind the commands also moving in a circle the opposite way. the direction of the inputs should
 * maintain the same direction"): the whole command circles together (4 px, about one turn a second; the icons are
 * moved, never rotated), each over a soft additive haze circling the other way. Until then every icon had a violet
 * frame. Kinds 2 and 3 change only the drawing; the input is the offered command's.
 * Count: commands offered while the victim is up (effect_arg per strength); purify bit 0 = this command is
 * transformed, status_budget = the command it replaced. A CPU victim gets a slip chance on a transformed command,
 * as under Gravity (cpu.transform_slip_pct per strength, per bar). */
extern const u16 **const g_CommandTableShort[];    /* @0x8004EDCC */
extern const s16 g_SinTable[];                      /* @0x8004F800, 4096 a turn, 4.12 (Transmutation's circling) */

#define TWO_BAR(c) (!((c) & 1) && ((1u << 2 | 1u << 5 | 1u << 8 | 1u << 11 | 1u << 15 | 1u << 18 | 1u << 20 | \
                                    1u << 21) >> ((c) >> 1) & 1))

static const u16 *const *table(int side)
{
    MATCH_BSS;
    return g_CommandTableShort[side + g_PlayerCommandMode[side] * 2 + g_Actors[side].actor[4] * 8];
}

static int length(const u16 *a)
{
    int n = 0;
    while (a[n])
        n++;
    return n;
}

/* how far b is from a: 99 for another length; else 8 for another final button plus one per changed earlier step */
static int distance(const u16 *a, const u16 *b)
{
    int n = length(a), i, d;
    if (length(b) != n)
        return 99;
    d = (a[0] != b[0]) * 8;
    for (i = 1; i < n; i++)
        d += a[i] != b[i];
    return d;
}

/* k may replace id: a normal one-bar move, not the same buttons, within `limit` */
static int candidate(const u16 *const *t, int id, int k, int limit)
{
    int d = distance(t[id], t[k]);
    return k != id && !TWO_BAR(k) && d && d <= limit;
}

static int pick(int victim, int id)
{
    CombatSide *D = &CE_Combat[victim];
    int kind = KIND(D), k, n = 0, r, limit = 98;
    const u16 *const *t;
    if (!D->status_bars) {                        /* the count ended with the previous command */
        end(D);
        return id;
    }
    D->purify = 0;
    if (kind >= 2) {                              /* a presentation change: every offered command counts */
        D->purify = 1;
        D->status_bars--;
        return id;
    }
    if ((u32)(id - 1) >= 42 || TWO_BAR(id))
        return id;
    t = table(victim);
    if (kind == 1) {                              /* paint: the nearest distance (+1 for the heavy) */
        for (k = 1; k <= 42; k++)
            if (candidate(t, id, k, limit))
                limit = distance(t[id], t[k]);
        limit += D->status_level - 1;
    }
    for (k = 1; k <= 42; k++)
        n += candidate(t, id, k, limit);
    if (!n)
        return id;                                /* nothing fits: offered unchanged, not counted */
    r = rand() % n;
    for (k = 1; !candidate(t, id, k, limit) || r--; k++)
        ;
    D->status_budget = id;
    D->purify = 1;
    D->status_bars--;
    return k;
}

static void row(int victim, const u16 *seq, u32 *icons)
{
    CombatSide *D = &CE_Combat[victim];
    static const s8 wob[8] = {0, 2, 3, 2, 0, -2, -3, -2};
    static const u8 slip[2] = {CB_CPU_TRANSFORM_SLIP_0, CB_CPU_TRANSFORM_SLIP_1};
    int kind = KIND(D), n = length(seq), i;
    const u16 *was = 0;
    if (!(D->purify & 1) || D->kd_bars)
        return;
    cpu_slip(victim, slip[D->status_level - 1]);  /* a CPU cannot read the change */
    if (kind == 1)
        was = table(victim)[D->status_budget];
    for (i = 0; i < n; i++) {
        u32 *p = icons + 7 * i, *q;
        int x = (s16)p[4], y = (s16)(p[4] >> 16);
        if (kind == 2) {                          /* Alien Transmission */
            y += wob[((g_XaClock >> 2) + 3 * i) & 7];
            p[4] = (u16)x | (u32)(u16)y << 16;
        } else if (kind == 3) {                   /* Shrink Ray: a 10 x 6 quad of the 21 x 13 icon, centred */
            u32 uv = p[5];
            int u = uv & 0xFF, v = uv >> 8 & 0xFF;
            q = words(10);
            q[1] = 0x2C000000 | (p[3] & 0xFFFFFF);
            q[2] = (u16)(x + 5) | (u32)(u16)(y + 4) << 16;   q[3] = uv;
            q[4] = (u16)(x + 15) | (u32)(u16)(y + 4) << 16;  q[5] = (u8)(u + 21) | v << 8 | (p[1] & 0x9FF) << 16;
            q[6] = (u16)(x + 5) | (u32)(u16)(y + 10) << 16;  q[7] = u | (u8)(v + 13) << 8;
            q[8] = (u16)(x + 15) | (u32)(u16)(y + 10) << 16; q[9] = (u8)(u + 21) | (u8)(v + 13) << 8;
            splice(p, q, 10);
            p[2] &= 0x00FFFFFF;                   /* the SPRT becomes an empty packet */
        } else if (kind == 0) {                   /* Transmutation: the command circles over a counter-circling haze */
            static const s8 hx[7] = {14, 7, -7, -14, -7, 7, 14}, hy[7] = {0, 7, 7, 0, -7, -7, 0};
            int a = g_XaClock * 64, c = g_SinTable[(a + 1024) & 0xFFF], s = g_SinTable[a & 0xFFF], j;
            int cx = x + 10 + (c * 6 >> 12), cy = y + 6 - (s * 6 >> 12);    /* the haze: the other way round */
            p[4] = (u16)(x + (c * 4 >> 12)) | (u32)(u16)(y + (s * 4 >> 12)) << 16;
            for (j = 0; j < 6; j++) {             /* a soft fan, lilac at the middle, nothing at the rim */
                q = words(7);
                q[1] = 0x32000000 | 0xA070B0;     /* lilac; 0x583848 read too faint on the bar (image t) */
                q[2] = (u16)cx | (u32)(u16)cy << 16;
                q[3] = 0;
                q[4] = (u16)(cx + hx[j]) | (u32)(u16)(cy + hy[j]) << 16;
                q[5] = 0;
                q[6] = (u16)(cx + hx[j + 1]) | (u32)(u16)(cy + hy[j + 1]) << 16;
                splice(p, q, 7);
            }
            q = words(2);
            q[1] = (p[1] & ~0x60u) | 0x20;        /* additive for the haze (drawn first); the icon SPRT is opaque */
            splice(p, q, 2);
        } else if (seq[i] != was[i]) {            /* Frida's changed steps: a paint-orange frame just behind each */
            q = words(4);
            q[1] = 0x60000000 | 0x1878E8;
            q[2] = (u16)(x - 1) | (u32)(u16)(y - 1) << 16;
            q[3] = 23 | 15 << 16;
            splice(p, q, 4);
        }
    }
}
#endif

#if FX_EFFECT == FXE_INTERFERE
/* ---- P4 group C (2026-11-22): visual and timing interference (Kitty-N / Michael Doi, Kelly / McLoad, Bi-O). ----
 * NEW CE. User spec s41/s45/s51, amendment s8 group C: "do not alter actual musical tempo"; "never obscure all
 * legitimate inputs"; "keep effects readable and visually consistent with the original game". Only the drawing
 * changes: the command, its input, the judge and the music are the game's own.
 * The kind is per strength (profile flags bits 2-3 light, 4-5 heavy):
 *   0 Dazzle (Kitty-N, Michael Doi): a pink afterimage of every icon drifts beside it, 2 to 9 pixels, drawn behind
 *     the real icon (which stays on top, unchanged).
 *   1 False Alarm / Sonic Shock (Kelly, McLoad): the false 4th-beat pulse above (between beats 3 and 4); the heavy
 *     adds one between beats 2 and 3 and shakes the row by 2 pixels during each.
 *   2 Blood Veil / Infection (Bi-O): a translucent blood splat (a band over the lower part, a drop and a drip) over
 *     one earlier icon (the heavy: two, when the command has three buttons or more). Never the final button (the
 *     first icon), never the whole icon: each icon stays visible through it. Every Just takes one command off the
 *     count (points above).
 * Count: commands shown once the victim is up (effect_arg per strength), as the trap counts them: status_budget is
 * the command's window clock (SideAnim.field_0x00), purify bit 1 = counting started. The command on the row when the
 * hit lands has been judged and is skipped. A CPU victim slips with cpu.interfere_slip_pct per bar instead. */

/* Put packet q (n words, its tag written here) right after the icon's SPRT (p + 2): drawn over the icon. */
static void over(u32 *p, u32 *q, int n)
{
    q[0] = (u32)(n - 1) << 24 | (p[2] & 0xFFFFFF);
    p[2] = (p[2] & 0xFF000000) | ((u32)q & 0xFFFFFF);
}

/* a translucent blood quad over the icon (POLY_F4, semi-transparent) */
static void blood(u32 *p, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3)
{
    u32 *q = words(6);
    q[1] = 0x2A000000 | 0x100090;
    q[2] = XY(x0, y0);
    q[3] = XY(x1, y1);
    q[4] = XY(x2, y2);
    q[5] = XY(x3, y3);
    over(p, q, 6);
}

/* a draw-mode packet (DR_TPAGE) over the icon: the icon's own page with blend mode `abr` */
static void mode(u32 *p, u32 e1)
{
    u32 *q = words(2);
    q[1] = e1;
    over(p, q, 2);
}

static int length(const u16 *a)
{
    int n = 0;
    while (a[n])
        n++;
    return n;
}

static void row(int victim, const u16 *seq, u32 *icons)
{
    MATCH_BSS;
    CombatSide *D = &CE_Combat[victim];
    static const u8 slip[2] = {CB_CPU_INTERFERE_SLIP_0, CB_CPU_INTERFERE_SLIP_1};
    u32 key = (u16)g_SideAnim[victim].field_0x00;
    int kind = KIND(D), heavy = D->status_level - 1, n = length(seq), i, shake = 0, a = 0, b = 0;
    if (D->kd_bars)
        return;
    if (key != D->status_budget) {                /* a new command on the row */
        if ((D->purify & 2) && !--D->status_bars) {
            end(D);
            return;
        }
        D->status_budget = key;
        D->purify = 2;
    }
    if (!(D->purify & 2))
        return;
    cpu_slip(victim, slip[heavy]);
    if (kind == 1)
        shake = false_cues(victim, heavy) && heavy;
    if (kind == 2 && n > 1) {                     /* the blood's icons: earlier steps only */
        a = 1 + key % (n - 1);
        if (heavy && n > 2)
            b = 1 + (key + 1) % (n - 1);
    }
    for (i = 0; i < n; i++) {
        u32 *p = icons + 7 * i, *q;
        int x = (s16)p[4], y = (s16)(p[4] >> 16), d;
        if (shake) {
            x += g_XaClock & 2 ? 2 : -2;
            p[4] = XY(x, y);
        }
        if (kind == 0) {                          /* Dazzle: the afterimage, spliced before (under) the icon */
            d = ((g_XaClock >> 1) + 5 * i) & 15;
            d = 2 + (d < 8 ? d : 15 - d);
            q = words(5);
            q[1] = 0x64000000 | 0x704078;         /* the icon modulated pink and dim (opaque: HUD texels are) */
            q[2] = XY(i & 1 ? x - d : x + d, y - 2);
            q[3] = p[5];
            q[4] = p[6];
            splice(p, q, 5);
        } else if (i && (i == a || i == b)) {     /* Blood: linked in reverse, so drawn mode, band, drop, drip, page */
            d = 2 + ((g_XaClock >> 3) + i) % 6;
            mode(p, p[1]);                        /* the icon's own page back for whatever follows */
            blood(p, x + 8, y + 12, x + 11, y + 12, x + 8, y + 13 + d, x + 11, y + 13 + d);
            blood(p, x + 6, y + 1, x + 10, y + 5, x + 2, y + 5, x + 6, y + 9);
            blood(p, x - 1, y + 6, x + 22, y + 5, x - 1, y + 14, x + 22, y + 14);
            mode(p, p[1] & ~0x60u);               /* blend 0: half the icon, half the blood */
        }
    }
}
#endif

#if FX_EFFECT == FXE_GRAVITY
/* Gravity's row (plan 6.4; Pander). Moved here from match_frame.c (gravity_row) and match_setup.c (the CPU slip)
 * in the P4 space round, 2026-11-22. The row is drawn natively from the offered command; this rewrites its packets:
 * level 1 mirrored (the icons' order reversed), level 2 rotated 180 degrees (reversed, each arrow its opposite). The
 * progress shading (0x40 on entered steps) is dropped, as the transformed copy never showed it: it would point at
 * the untransformed positions (match_frame.c still hides level 2's timing feedback). The accepted input never
 * changes. A CPU victim slips (cpu.gravity_slip_pct), as Cpu_AdvanceCommandInput did. */
extern const HudSprite g_HudSprites[10];  /* @0x80055FCC */

static void row(int victim, const u16 *seq, u32 *icons)
{
    CombatSide *D = &CE_Combat[victim];
    static const u8 slip[2] = {CB_CPU_GRAVITY_SLIP_0, CB_CPU_GRAVITY_SLIP_1};
    /* the opposite of Up, Right, Down, Left: its icon's u (v 0x40) and CLUT row of sheet 9 (Hud_DrawCommandRow) */
    static const u8 flip[4][2] = {{0xC2, 1}, {0x96, 2}, {0xAC, 0}, {0x80, 3}};
    u16 x[8];
    int n = 0, i, b = (g_XaClock * 3) & 63, g = D->kd_bars ? 0x78 + 2 * (b < 32 ? b : 63 - b) : 0xB0;
    u32 *q;
    /* the green band over the row (moved from meter_hud.c cues, 2026-11-22): pulsing while the victim is down and
     * waits to get up, steady while the transformed commands show; half-blended, under the row */
    q = packet(4);
    q[1] = 0x62000000 | g << 8 | g >> 2;
    q[2] = XY(victim ? 0x11D : 0x1E, 0x70);
    q[3] = 0xC4 | 0x10 << 16;
    q = packet(2);
    q[1] = 0xE1000200 | (g_HudSprites[0].tpage & 0x1FF);
    if (D->kd_bars)
        return;
    cpu_slip(victim, slip[D->status_level - 1]);
    for (; seq[n] && n < 8; n++)
        x[n] = icons[7 * n + 4];
    for (i = 0; i < n; i++) {
        u32 *p = icons + 7 * i;
        p[4] = (p[4] & 0xFFFF0000) | x[n - 1 - i];
        if ((p[3] & 0xFFFFFF) == 0x404040)
            p[3] += 0x404040;
        if (D->status_level > 1 && (b = seq[i] >> 12)) {
            const u8 *f = flip[b == 1 ? 0 : b == 2 ? 1 : b == 4 ? 2 : 3];
            p[5] = (u8)(f[0] + g_HudSprites[0].u) | (u8)(0x40 + g_HudSprites[0].v) << 8 |
                   (u32)(u16)(g_HudSprites[9].clut + f[1] * 0x40) << 16;
        }
    }
}
#endif

#if FX_EFFECT == FXE_SIPHON || FX_EFFECT == FXE_CURSE || FX_EFFECT == FXE_COPY
/* the score feedback (2026-11-23); the module lets go of the victim once the status has ended and its cue is over */
static void row(int victim, const u16 *seq, u32 *icons)
{
    CombatSide *D = &CE_Combat[victim];
    (void)seq; (void)icons;
    feedback();
    if (!D->status && !Pop.t && !Pop.wash)
        D->fx = 0;
}
#elif FX_EFFECT != FXE_TRAP && FX_EFFECT != FXE_TRANSFORM && FX_EFFECT != FXE_INTERFERE && FX_EFFECT != FXE_GRAVITY
static void row(int victim, const u16 *seq, u32 *icons) { (void)victim; (void)seq; (void)icons; }
#endif
#if FX_EFFECT != FXE_TRANSFORM
static int pick(int victim, int id) { (void)victim; return id; }
#endif

static void hit(int victim, int heavy, int sender)
{
#if FX_EFFECT == FXE_SIPHON
    static const u8 count[2] = {CB_SIPHON_AWARDS_0, CB_SIPHON_AWARDS_1};
    static const u16 cap[2] = {CB_SIPHON_CAP_0, CB_SIPHON_CAP_1};
    apply(victim, heavy, sender, count[heavy], cap[heavy], 0);
    lit(victim);
#elif FX_EFFECT == FXE_CURSE
    static const u8 count[2] = {CB_CURSE_BARS_0, CB_CURSE_BARS_1};
    static const u16 cap[2] = {CB_CURSE_CAP_0, CB_CURSE_CAP_1};
    apply(victim, heavy, sender, count[heavy], cap[heavy], heavy ? CB_CURSE_PURIFY_1 : CB_CURSE_PURIFY_0);
    lit(victim);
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
    lit(victim);
#elif FX_EFFECT == FXE_TRAP
    /* the count of commands per strength; the command on the row now has been judged and is skipped */
    MATCH_BSS;
    apply(victim, heavy, sender, P->effect_arg[heavy], (u16)g_SideAnim[victim].field_0x00, 0);
#elif FX_EFFECT == FXE_TRANSFORM
    /* the count of commands offered while the victim is up (Combat_Pick); none is transformed yet */
    apply(victim, heavy, sender, P->effect_arg[heavy], 0, 0);
#elif FX_EFFECT == FXE_INTERFERE
    /* the count of commands shown once the victim is up; the command on the row now has been judged and is skipped */
    MATCH_BSS;
    apply(victim, heavy, sender, P->effect_arg[heavy], (u16)g_SideAnim[victim].field_0x00, 0);
#else
#error "FX_EFFECT names no effect family"
#endif
}
