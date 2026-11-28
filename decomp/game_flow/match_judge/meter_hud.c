/* meter_hud.c -- NEW CE (combat rebalance Phase 1, plan 5.7, user decisions 11, 12, 14, 15): the attack
 * meter's display around the native stock circles.
 *
 * - The circles show a DISPLAYED level that follows the real meter (combat.c) with delay: gains arrive
 *   as orbs, spends drop at once. The native stock sprite and its animation are fed the displayed
 *   number of full circles, so a circle glows (native idle cycle) only once it is full.
 * - The circle being filled is a liquid: the current frame again, in 2-texel columns clipped to the
 *   empty oval below a wavy surface, with a fixed palette row and a darker modulation (no glow).
 * - Orbs: one per 6 points of a gain (1..4) pop out of the dancer's projected chest, drift away for six
 *   frames, then home on the circles (motion taken from the user's reference clip). Each is the stock
 *   sheet's small oval with the stock's own glowing palette rows, skipped every third frame (flicker).
 *   An arrival shakes the circles by 1 px for 6 frames; reaching two full circles plays the combo
 *   finisher's flash sound (Sfx 0x0F).
 * - Aura: while a side's orbs fly in, its dancer is wrapped in an additive blue glow with flame wisps
 *   (Rebel's Guard as inspiration only; polygons, no texture), fitted to the projected head and feet,
 *   fading out over 8 frames after the last orb.
 * Classic rules and Practice: nothing here runs and the native stock count passes through unchanged.
 */
#include "match_bss.h"
#include "combat.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla stock routines (tools/prove_game_flow.py) */

#define g_ScreenMat    ARR(u8, 0x8005E4D0u)          /* world -> screen matrix (tools/hamm_burger.py) */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

extern const HudSprite g_HudSprites[7];      /* @0x80055FCC */
extern const s16 g_SinTable[];               /* @0x8004F800 */
extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern s32 g_XaClock;                        /* @0x8008A354 */
extern s16 g_SfxSide;                        /* @0x80080676 side Sfx_Play pans to (match_judge.c) */
extern void *g_OrderingTableTop;             /* @0x8006EE74 */
extern u32 *g_PrimNextPtr;                   /* @0x80052E10 */
extern void Sfx_Play(int id, int a, int b, int c);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);         /* exe 8004572C */
extern void SetRotMatrix(void *m);                                    /* exe 80045F4C */
extern void SetTransMatrix(void *m);                                  /* exe 80045FDC */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);     /* exe 800460AC */

/* Ordering-table slot of the orbs, the aura and the cues (user, 2026-11-20: "orbs and other visual effects remain
 * BEHIND the command bar"). The top table has exactly four entries (Frame_Begin 8002C7F0: ClearOTagR(top, 4), 16
 * bytes per frame buffer) and is played in reverse: slot 3 draws first, slot 0 last, and inside a slot the packet
 * linked last draws first. The command row is linked into slot 3 earlier in the frame (match_frame.c, before
 * Hud_DrawMatchOverlay calls Meter_StockP2), so these effects, linked into slot 3 afterwards, draw before it:
 * behind the row, as timing_display.c's JUST burst. (A first try on 2026-11-20 used slot 4: past the table, it
 * linked into the other frame buffer's slot 0 and hung the GPU as soon as a dancer earned meter.) The meter liquid
 * stays on slot 0, over its circle sprite. */
#define FX_SLOT        3
_Static_assert(FX_SLOT >= 0 && FX_SLOT < 4, "the top ordering table has four entries (ClearOTagR(top, 4))");
#define g_MatchFinished AT(u8, 0x8005FC02u)
#define CHAR_NODES     0x28
#define CHAR_HEAD      0x80A
#define CHAR_CHEST     0x80B
#define CHAR_FOOT      0x80C
#define CHAR_STAGE_MAT 0x14C4
#define NODE_SIZE      0xB0
#define NODE_POS       0x40

/* An orb flies a quadratic curve from the dancer (s) through a control point away from the circles and
 * above (c) to the circles; its time is eased in (t*t), so it drifts out slowly, then accelerates in. */
typedef struct Orb { s16 sx, sy; s8 fan; u8 side, pts; s8 phase; } Orb;   /* side = 1 + side, 0 free */
typedef struct MeterView {
    u16 shown;            /* Q8 level that has arrived; <= the real meter */
    u16 disp;             /* Q8 level drawn, easing toward shown */
    u16 seen;             /* real meter last frame */
    u8  shake, wave, slosh, aura, flashed, pad;
} MeterView;
#define ORBS 8
#define FLIGHT 32                 /* frames from the dancer to the circles (a power of two: shifts) */
static Orb Orbs[ORBS] = {{0}};          /* initialised: zero data packs anywhere (no NOBITS) */
static MeterView View[2] = {{0}};
static int active(void) { MATCH_BSS; return g_GameType != 3 && !Combat_Classic(); }

/* Screen position of one of the dancer's nodes (chest, head, feet): the dancer's stage matrix composed
 * with the world -> screen matrix, as the port overlays do (decomp/gaso/overlay/gaso_attack.c). */
static void project(int side, int which, s16 *sxy)
{
    MATCH_BSS;
    u8 *chr = g_Actors[side].actor, *nodes;
    MATRIX w;
    SVECTOR v;
    s32 xy, p, flag;
    s32 *pos;
    sxy[0] = side ? 352 : 160;                    /* fallback: where the dancers usually stand */
    sxy[1] = 120;
    if (!chr || !(nodes = *(u8 **)(chr + CHAR_NODES))) return;
    pos = (s32 *)(nodes + chr[which] * NODE_SIZE + NODE_POS);
    CompMatrix((MATRIX *)g_ScreenMat, (MATRIX *)(chr + CHAR_STAGE_MAT), &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    v.vx = pos[0]; v.vy = pos[1]; v.vz = pos[2];
    RotTransPers(&v, &xy, &p, &flag);
    sxy[0] = xy; sxy[1] = xy >> 16;
    /* NEW CE (2026-11-22, user: the orb aura and the guard swirl sat on the dancer's starting pad, not the dancer):
     * with TWEAKS > WIDESCREEN the 3D is already drawn with the narrower camera, and then every top-table primitive,
     * these included, is squeezed by 3/4 about x = 256 (tools/widescreen/resident.S CE_WsSqueezeHud). Spread the
     * projected x by 4/3 first so the squeeze lands it back on the dancer. WIDESCREEN is on when g_ViewAspectX
     * (exe 800527D4, rewritten every frame) is not the retail 0x199A; addressed from the unmoved 80052840 as
     * combat_classic, since the relink retargets lui/lo pairs aimed inside 800527D0..8005283F. */
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(pos));
    if (*(volatile u16 *)((u8 *)pos - 0x6C) != 0x199A)
        sxy[0] = 256 + (sxy[0] - 256) * 4 / 3;
}

/* Link a packet of n words (tag included) at the head of top ordering-table slot `slot`. */
static u32 *packet(int n, int slot)
{
    u32 *p = g_PrimNextPtr, *ot = (u32 *)g_OrderingTableTop + slot;
    g_PrimNextPtr = p + n;
    p[0] = (n - 1) << 24 | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return p;
}

/* A textured quad (POLY_FT4) on `slot`; u0 > u1 mirrors. */
static void ft4(int x0, int y0, int x1, int y1, int u0, int v0, int u1, int v1, int clut, int rgb, int slot)
{
    u32 *p = packet(10, slot);
    p[1] = 0x2C000000 | rgb;
    p[2] = (u16)x0 | y0 << 16;  p[3] = (u8)u0 | (u8)v0 << 8 | clut << 16;
    p[4] = (u16)x1 | y0 << 16;  p[5] = (u8)u1 | (u8)v0 << 8 | g_HudSprites[0].tpage << 16;
    p[6] = (u16)x0 | y1 << 16;  p[7] = (u8)u0 | (u8)v1 << 8;
    p[8] = (u16)x1 | y1 << 16;  p[9] = (u8)u1 | (u8)v1 << 8;
}

/* A semi-transparent gouraud triangle (POLY_G3) on FX_SLOT: v = {x0, y0, x1, y1, x2, y2}; colour c0 at the
 * first vertex, c1 at the other two. The blend mode comes from the DR_TPAGE linked after it. */
static void tri(const int *v, u32 c0, u32 c1)
{
    u32 *p = packet(7, FX_SLOT);
    p[1] = 0x32000000 | c0; p[2] = (u16)v[0] | v[1] << 16;
    p[3] = c1;              p[4] = (u16)v[2] | v[3] << 16;
    p[5] = c1;              p[6] = (u16)v[4] | v[5] << 16;
}

static int sn(int a) { return g_SinTable[a & 0xFFF]; }

#ifdef CE_GFX_EXTENSION
/* the score-loss feedback's state (2026-11-23; losses() below) */
#define LOSS_FRAMES 54
typedef struct Loss { s16 v; u8 t, side, plus, pad; } Loss;
static Loss Losses[4] = {{0}};
static s32 Seen[2] = {0};
/* SHOW STEALER!'s state (2026-11-26; stealer() below) */
#include "show_stealer_data.h"
extern u8 g_StolenTurn;                       /* @0x801CC4DA */
extern HudPopupSide g_HudPopups[2];          /* @0x8009EF70 */
#define g_SoloSectionCount AT(u8, 0x8005FBA0u)
typedef struct Stealer {
    u8 side, seen, tick, pad;                 /* side: 1 + the stealer while shown, 0 idle */
    s16 time, fall;                           /* fall: frames since the word broke up (0 = still whole) */
    s8 jx[STEALER_LETTERS], jy[STEALER_LETTERS];
    s16 scale[STEALER_LETTERS];
    u32 seed;
} Stealer;
static Stealer St = {0};
#endif

void Meter_Reset(void)
{
    int s, start = Combat_Classic() ? CB_CLASSIC_START_Q8 : CB_START_Q8;
    u8 *p = (u8 *)Orbs;
    for (s = 0; s < (int)sizeof(Orbs); s++) p[s] = 0;
    for (s = 0; s < 2; s++) {
        MeterView *V = &View[s];
        V->shown = V->disp = V->seen = start;
        V->shake = V->slosh = V->aura = V->flashed = 0;
    }
#ifdef CE_GFX_EXTENSION
    {
        MATCH_BSS;
        Seen[0] = g_Score[0]; Seen[1] = g_Score[1];
        for (s = 0; s < 4; s++)
            Losses[s].t = 0;
        St.side = 0;                              /* SHOW STEALER! (below): nothing shown, count as now */
        St.seen = g_SoloSectionCount;
    }
#endif
}

/* A gain: one orb per 6 points (1..4), each carrying whole points; what no orb carries (the rounding
 * remainder, or a full pool) shows at once. */
static void spawn(int side, int gain)
{
    s16 xy[2];
    Orb *o = Orbs;
    int n = (gain >> 8) / 6, k, pts;
    if (n < 1) n = 1;
    if (n > 4) n = 4;
    pts = gain / n >> 8;
    View[side].shown += gain;
    project(side, CHAR_CHEST, xy);
    for (k = 0; k < n && pts; k++) {
        while (o < Orbs + ORBS && o->side) o++;
        if (o == Orbs + ORBS) break;
        o->sx = xy[0]; o->sy = xy[1];
        o->fan = k & 1 ? 40 : -40;               /* the pop fans out to both sides */
        o->side = side + 1; o->pts = pts; o->phase = -3 * k;   /* staggered */
        View[side].shown -= pts << 8;
    }
}

/* Point of an orb's curve at eased time t (0..FLIGHT) along one axis. */
static __attribute__((noinline)) int curve(int s0, int c, int e, int t)
{
    int a = t * t >> 5, b = FLIGHT - a;          /* eased: a = 0..FLIGHT */
    return (s0 * b * b + 2 * c * a * b + e * a * a) >> 10;
}

/* Per frame and side: follow the meter, age this side's orbs, and return the number of full circles to
 * show. *dx gets the arrival shake. */
int Meter_Frame(int side, s16 *dx)
{
    MATCH_BSS;
    MeterView *V = &View[side];
    Orb *o;
    int m = CE_Combat[side].meter, full;
    if (!active()) return g_MatchSide[side].attack_stock;
    if (m > V->seen) spawn(side, m - V->seen);
    V->seen = m;
    for (o = Orbs; o < Orbs + ORBS; o++) {
        if (o->side != side + 1) continue;
        V->aura = 8;
        if (++o->phase < FLIGHT) continue;
        V->shown += o->pts << 8;                  /* arrival */
        V->shake = 6; V->slosh = 12;
        o->side = 0;
    }
    if (V->shown > m) V->shown = m;               /* a spend: no orbs, drop at once */
    V->disp += (int)(V->shown - V->disp + 3) >> 2;
    if (V->disp > V->shown) V->disp = V->shown;
    full = V->disp >= 2 * CB_CIRCLE_Q8 ? 2 : V->disp >= CB_CIRCLE_Q8;
    if (full == 2 && !V->flashed)                 /* two full circles: a soft chime (the finisher's flash sound */
        Sfx_Play(CB_METER_FULL_SFX, CB_METER_FULL_VOLUME, CB_METER_FULL_VOLUME, -1);   /* until 2026-11-20) */
    V->flashed = full == 2;
    V->wave += 9;
    if (V->slosh) V->slosh--;
    if (V->shake) *dx += (--V->shake & 1) * 2 - 1;
    return full;
}

#if BAG2CE
/* The liquid in the circle being filled, linked before the stock sprite so it draws over it. u, v: the
 * frame's texel origin (P1 draws from u + 2); shown: full circles drawn. */
static void liquid(int side, int u, int v, int dx, int dy, int shown)
{
    MeterView *V = &View[side];
    int part = V->disp - shown * CB_CIRCLE_Q8, c, x0, top, bot, level;
    if (shown >= 2 || part <= 0) return;
    if (shown == 0) { x0 = 9; top = 8; bot = 13; }       /* the first circle: the lower oval */
    else            { x0 = 0; top = 1; bot = 7; }        /* the second: the upper oval */
    level = (bot - top) * part / (CB_CIRCLE_Q8 >> 4);    /* liquid height in 1/16 rows */
    if (side) dy = -dy; else dx = -dx;
    for (c = x0; c < x0 + 12; c += 2) {
        int y = (bot * 16 - level - ((16 + V->slosh * 2) * sn((V->wave << 4) + c * 0x2C0) >> 12)) >> 4;
        int sx = side ? 486 - c : 24 + c;
        if (y < top) y = top;
        if (y >= bot) continue;
        ft4(sx + dx, 205 - dy + y, sx + dx + 2, 205 - dy + bot, u + 2 + c + side * 2, v + y,
            u + 2 + c + (side ? 0 : 2), v + bot, g_HudSprites[6].clut, 0x606060, 0);
    }
}
#endif

/* Orbs of both sides and the auras, once per frame (after P2's circles). */
/* NEW CE (Phase 2) cues, half-blended (the HUD's own mode is restored after them):
 *  - a pulsing status diamond beside the side's circles: gold Siphon, violet Curse, green Gravity (drain ember,
 *    copy cyan, trap red, transform magenta);
 *  - (a red-orange band behind the DODGE hint while a heavy was on its way, plan 7.1, was removed on 2026-11-23,
 *    user: "remove that colored rectangular background entirely"; the DODGE word itself now glows, Meter_HintLabel);
 *  - a green band over a Gravity victim's command row: pulsing while it waits for the victim to get up,
 *    steady while the transformed commands show (plan 6.4); only on frames that draw that row (match_frame.c
 *    section E's test), so it no longer stays on screen while the rows are hidden (user, 2026-11-20). */
static __attribute__((noinline)) void cues(int s, int wave)
{
    /* + drain ember, copy cyan (Phase D); trap red, transform magenta (P4, 2026-11-22: a trap read past hue[4]);
     * interference gold (P4 group C) */
    static const u32 hue[8] = {0x20B0E0, 0xD020A0, 0x60E030, 0x2060E0, 0xE0C020, 0x2020E0, 0xE040C0, 0x30D0F0};
    CombatSide *C = &CE_Combat[s];
    int x = s ? 456 : 56, y = 212, d = (sn(wave * 64) >> 10) + 5;
    u32 *mode;
    if (!C->status)
        return;
    mode = packet(2, FX_SLOT);
    mode[1] = 0xE1000200 | (g_HudSprites[0].tpage & 0x1FF);
    {
        int t[6] = {x, y - d - 2, x - 5, y, x + 5, y};
        tri(t, hue[C->status - 1], hue[C->status - 1]);
        t[1] = y + d + 2;
        tri(t, hue[C->status - 1], hue[C->status - 1]);
        /* Gravity's green band over the victim's row moved to Pander's effect module (its row hook), 2026-11-22 */
    }
    mode = packet(2, FX_SLOT);
    mode[1] = 0xE1000200;                        /* 50/50 blend (abr 0): added light saturated on bright stages */
}

#ifdef CE_GFX_EXTENSION
/* ---- NEW CE (2026-11-23), Game Flow Extension builds only (tools/game_flow_extension.py compiles this file with
 * -DCE_GFX_EXTENSION; the default pool build leaves it out): score-loss feedback, ATTACK_FEEDBACK.md ----
 * Every score loss (a hit's transfer, a guard's chip, a Counter's cost, a trap penalty, a score floor) shows its exact
 * amount as a red "-N" rising from the loser's score, read as the drop between two frames of g_Score. (A "+N" for the
 * other side's gain on that frame was dropped the same day: on image u a Siphon theft and a hit fell on one frame and
 * the guessed "+75" was a net change, not a transfer.) Dance awards never lower a score and a Copy never touches the
 * victim's, so neither shows here (Curse, Siphon and Copy
 * show their own amounts from their effect modules). Drawn at the score panel's own size (1.5x, and 1.75x for
 * 500+, until 2026-11-24). The digits are the score
 * panel's own (HUD sheet 0, v - 0x70, 16 x 5; order 1..9, 0) through the block's white row (g_HudSprites[4].clut +
 * 0x40; runtime/digit_palettes.png), scaled by the exe's routine. */
extern void PolyFT4_DrawScaledCentered_Exe(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                           u16 tpage, int scale, int semi, void *ot);   /* exe 8002D68C */

static void loss_new(int side, int v, int plus)
{
    Loss *l = Losses, *k;
    for (k = Losses; k < Losses + 4; k++)         /* a free slot, else the oldest */
        if (k->t < l->t)
            l = k;
    l->v = v > 9999 ? 9999 : v; l->t = LOSS_FRAMES; l->side = side; l->plus = plus;
}

static void losses(void)
{
    MATCH_BSS;
    int s, d[2];
    Loss *l;
    /* 2026-11-25 (user: in 1P mode "both players scores show the animation that their score was subtracted by -9999.
     * this animation should not display"): the match start zeroes both scores after Meter_Reset took its copy; play
     * never zeroes both at once, so that is a restart, not a loss */
    if (!(g_Score[0] | g_Score[1]))
        Seen[0] = Seen[1] = 0;
    for (s = 0; s < 2; s++) {
        d[s] = g_Score[s] - Seen[s];
        Seen[s] = g_Score[s];
    }
    for (s = 0; s < 2; s++)                       /* losses only: they are exact (see above) */
        if (d[s] < 0)
            loss_new(s, -d[s], 0);
    for (l = Losses; l < Losses + 4; l++) {
        int e = LOSS_FRAMES - l->t, x = l->side ? 0x1A7 + 16 : 0xA2 + 16, y = 0xD5 - 20 - e / 4, v = l->v;
        int k = l->t < 12 ? l->t * 10 : 128, sc = 4096, w = 15;   /* the score panel's own size (user, 2026-11-24);
                                                                   * full brightness, as the module popups */
        u8 r = 0x80, g = 0x29, b = 0x19;          /* the Circle icon's red (user, 2026-11-24), white digit row tinted */
        u32 *p;
        if (!l->t)
            continue;
        do {
            int dg = v % 10;
            x -= w;
            PolyFT4_DrawScaledCentered_Exe(r * k >> 7, g * k >> 7, b * k >> 7, x + w / 2, y,
                                           g_HudSprites[0].u + ((dg + 9) % 10) * 16, g_HudSprites[0].v - 0x70,
                                           g_HudSprites[4].clut + 0x40, 16, 5, g_HudSprites[0].tpage, sc, 0,
                                           g_OrderingTableTop);
            v /= 10;
        } while (v);
        p = packet(4, 0);                         /* the minus sign's bar */
        p[1] = 0x60000000 | (0x31 * k >> 7) << 16 | (0x52 * k >> 7) << 8 | (0xFF * k >> 7);   /* 255 82 49 */
        p[2] = (u16)(x - 5) | (u32)(u16)y << 16;
        p[3] = 5 | 1 << 16;
        l->t = l->t > g_FrameStep ? l->t - g_FrameStep : 0;
    }
}

/* ---- NEW CE (2026-11-26), Game Flow Extension builds only: SHOW STEALER! (user request 2026-11-25) ----
 * When a hit hands the next solo to the attacker, the attacker's half shows "SHOW STEALER!" as the combo words show:
 * same place (centred on the half, y 0xA6), same 85 % height (PolyFT4_DrawScaledCenteredY85), every letter shaking
 * on its own every third frame with CHILLIN''s ranges (HudPopup_JitterGlyph type 4: x and y -2..+2, scale
 * 0xE00 + 0..15 x 0x40) and still while paused, held for one bar (a word's step_time = g_BarFrames). It does not fly
 * to the groove bars.
 * Trigger, read from the retail turn logic (match_frame.c, the first solo after a both / rest section): that code
 * increments g_SoloSectionCount and, when exactly one side was hit (hit_flag_b, which an armed hit sets for its
 * knockdown of 1..3 bars), sets g_StolenTurn to the side that now dances (1 = P1, 2 = P2). A count one higher than
 * last frame's with g_StolenTurn set is that hand-over.
 * Art: tools/show_stealer.py (user-approved lettering, cut into horizontal letter slices placed in unused texels of
 * the combo-word sheet, with its own CLUT row there). The slices of a letter share their cut lines (both edges come
 * from the same letter-relative row), so a shaking, scaled letter shows no seam. A private generator drives the shake
 * so the game's rand() sequence (CPU play) is unchanged. */

static int st_rand(int n)
{
    St.seed = St.seed * 1103515245u + 12345u;
    return (St.seed >> 16) % n;
}

/* user, 2026-11-26: the stealer's combo words do not show behind SHOW STEALER! (their sound, timing, flight to the lamps
 * and lamp events go on). Done from here, with no timing-pool code (the pool had 108 bytes; a check in DrawGlyph did not
 * fit its slots): this runs before both sides' HudPopup_UpdateSide each frame (Hud_DrawMatchOverlay -> DrawBothSides:
 * the stock routines, then UpdateSide), so a held word's letters (state 2 with step_time: HudPopup_DrawGlyphs) get scale
 * 0, a zero-size quad, and its jitter counter is held below HudPopup_JitterGlyph's every-third-frame threshold so the
 * retail jitter cannot give the scale back. Restored to the layout's scale and counter when SHOW STEALER! ends. A word
 * spawned on a frame is laid out and drawn once at full size before this sees it (behind SHOW STEALER!'s letters). */
static void words(int side, int hide)
{
    HudPopup *w;
    PopupGlyph *g;
    for (w = g_HudPopups[side].popup; w < g_HudPopups[side].popup + 2; w++) {
        if (w->state != 2 || w->step_time <= 0)
            continue;
        w->jitter_tick = hide ? -0x4000 : 0;
        for (g = w->glyph; g < w->glyph + 8; g++)
            g->scale = hide ? 0 : 0x1000;
    }
}

/* ---- SHOW STEALER!'s exit (NEW CE 2026-11-26) ----
 * User: "have the show stealer text disappear by breaking into a bunch of pieces, and spinning around until it falls
 * down offscreen"; then "the individual letters should shatter, not everything should shatter into a million pieces",
 * and of two mock-ups "A: whole letters". When the bar is over the letters leave one after another in reading order
 * (LETTER_GAP frames apart), each whole: it starts where it was on the last shaking frame (jitter and scale stay
 * frozen), gets a sideways kick (away from the word centre, plus a random part) and an upward one, a spin, and falls
 * under gravity. A letter is drawn as its slices rotated about the letter centre, so the shared cut lines stay
 * shared (no seams). The motion is a closed form of the frames since the letter left (no per-letter state):
 * velocity and spin come from a hash of the letter index and the frozen shake seed. Units: half pixels, velocities
 * Q8 per frame, gravity GRAV_Q8 = 0.2 px per frame^2; angles 128 per turn. By FALL_END every letter is more than a
 * screen below where it started. Paused: the letters hold still. */
#define LETTER_GAP 3
#define FALL_END (LETTER_GAP * (STEALER_LETTERS - 1) + 77)
#define GRAV_Q8 102
static const s16 SinQ12[33] = {               /* sin(k x 90 / 32 degrees) x 4096 */
    0, 201, 401, 601, 799, 995, 1189, 1380, 1567, 1751, 1931, 2106, 2276, 2440, 2598, 2751,
    2896, 3035, 3166, 3290, 3406, 3513, 3612, 3703, 3784, 3857, 3920, 3973, 4017, 4052, 4076, 4091, 4096};

static int sin128(int a)
{
    a &= 127;
    if (a > 64) return -sin128(a - 64);
    return SinQ12[a > 32 ? 64 - a : a];
}

/* The letter centre in half pixels (the shake included), as the whole word draws it. */
static void letter_centre(int k, int x2, int y2, int *cx, int *cy)
{
    const StealerLetter *L = &StealerLetters[k];
    *cx = x2 + 2 * L->x + L->w - STEALER_ART_W + 2 * St.jx[k];
    *cy = y2 + (2 * L->y + L->h - STEALER_ART_H) * 85 / 100 + 2 * St.jy[k];
}

/* A corner offset (half pixels, from the letter centre) rotated by (c, s), packed as a vertex. */
static u32 vtx(int cx, int cy, int dx, int dy, int c, int s)
{
    return (u16)((cx + ((dx * c - dy * s) >> 12)) >> 1) | (u32)(u16)((cy + ((dx * s + dy * c) >> 12)) >> 1) << 16;
}

static void fly(int x2, int y2)
{
    const HudSprite *t = &g_HudSprites[2];
    const StealerPiece *p;
    int k;
    for (k = 0; k < STEALER_LETTERS; k++) {
        const StealerLetter *L = &StealerLetters[k];
        int sx = St.scale[k], sy = sx * 85 / 100, tt = St.fall - LETTER_GAP * k, cx, cy, a, c, s;
        u32 h = (u32)(k + 1) * 0x9E3779B1u ^ St.seed;
        if (tt < 0) tt = 0;
        h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12;
        letter_centre(k, x2, y2, &cx, &cy);
        /* x = x0 + vx t, y = y0 + vy t + g t^2 / 2: vx 0.02 x the offset from the word centre + -0.9..0.9 px,
         * vy -2..-3.5 px (Q8 half pixels per frame) */
        cx += ((cx - x2) * 5 + (int)(h & 0x3FF) * 923 / 1024 - 461) * tt >> 8;
        cy += ((-1024 - (int)(h >> 10 & 0x3FF) * 3 / 4) * tt + GRAV_Q8 / 2 * tt * tt) >> 8;
        a = (23 + (int)(h >> 20 & 0x3F) * 34 / 64) * tt >> 4;          /* 1.4..3.6 units (4..10 degrees) per frame */
        if (h >> 31) a = -a;
        c = sin128(a + 32); s = sin128(a);
        for (p = StealerPieces; p < StealerPieces + STEALER_PIECES; p++) {
            int x0, x1, y0, y1, u0, v0;
            u32 *q;
            if (p->letter != k) continue;
            x0 = (2 * p->ox - L->w) * sx >> 12;  x1 = (2 * (p->ox + p->w) - L->w) * sx >> 12;
            y0 = (2 * p->oy - L->h) * sy >> 12;  y1 = (2 * (p->oy + p->h) - L->h) * sy >> 12;
            u0 = t->u + p->u; v0 = t->v + p->v;
            q = packet(10, FX_SLOT);           /* behind the HUD (the note in stealer()) */
            q[1] = 0x2C808080;
            q[2] = vtx(cx, cy, x0, y0, c, s);  q[3] = (u8)u0 | (u8)v0 << 8 | STEALER_CLUT << 16;
            q[4] = vtx(cx, cy, x1, y0, c, s);  q[5] = (u8)(u0 + p->w) | (u8)v0 << 8 | (u32)t->tpage << 16;
            q[6] = vtx(cx, cy, x0, y1, c, s);  q[7] = (u8)u0 | (u8)(v0 + p->h) << 8;
            q[8] = vtx(cx, cy, x1, y1, c, s);  q[9] = (u8)(u0 + p->w) | (u8)(v0 + p->h) << 8;
        }
    }
}

static void stealer(void)
{
    MATCH_BSS;
    const HudSprite *t = &g_HudSprites[2];
    const StealerPiece *p;
    u8 n = g_SoloSectionCount;
    int i, x2, y2;
    if ((u8)(n - St.seen) == 1 && g_StolenTurn) {
        St.side = g_StolenTurn;
        St.time = g_BarFrames;
        St.fall = 0;
        St.tick = 3;                              /* shake on the first frame */
        /* user, 2026-11-26: a short crowd cheer from the ending (not the combo finisher's 0x0F): SFX 0x19, added to the
         * boot-resident common bank by tools/show_stealer_cheer.py; panned to the stealer as the judge pans sounds */
        g_SfxSide = St.side - 1;
        Sfx_Play(0x19, -1, -1, -1);
    }
    St.seen = n;
    if (!St.side)
        return;
    words(St.side - 1, 1);
    x2 = ((St.side - 1) * 0x100 + 0x80) * 2;      /* the word centre, in half pixels */
    y2 = 0xA6 * 2;
    if (St.fall) {                                /* the letters fly off, then the words come back */
        fly(x2, y2);
        if (!g_PauseFlag && (St.fall += g_FrameStep) > FALL_END) {
            words(St.side - 1, 0);
            St.side = 0;
        }
        return;
    }
    if (!g_PauseFlag) {
        St.tick += g_FrameStep;
        if (St.tick > 2) {
            St.tick = 0;
            for (i = 0; i < STEALER_LETTERS; i++) {
                St.jx[i] = st_rand(5) - 2;
                St.jy[i] = st_rand(5) - 2;
                St.scale[i] = st_rand(16) * 0x40 + 0xE00;
            }
        }
    }
    for (p = StealerPieces; p < StealerPieces + STEALER_PIECES; p++) {
        const StealerLetter *L = &StealerLetters[p->letter];
        int k = p->letter, sx = St.scale[k], sy = sx * 85 / 100;
        /* the letter centre (half pixels): its art offset from the word centre, heights at 85 %, plus the shake */
        int cx, cy, x0, x1;
        int y0, y1, u0 = t->u + p->u, v0 = t->v + p->v;
        u32 *q;
        letter_centre(k, x2, y2, &cx, &cy);
        x0 = (cx + ((2 * p->ox - L->w) * sx >> 12)) >> 1; x1 = (cx + ((2 * (p->ox + p->w) - L->w) * sx >> 12)) >> 1;
        y0 = (cy + ((2 * p->oy - L->h) * sy >> 12)) >> 1; y1 = (cy + ((2 * (p->oy + p->h) - L->h) * sy >> 12)) >> 1;
        /* user, 2026-11-27: "The letters animations need to be behind the UI layer (including command bars and score)":
         * FX_SLOT, as the orbs: linked after the command row, so it draws first, behind the row, the score and the rest of
         * the HUD (the combo words use slot 0, in front; they are hidden while this shows) */
        q = packet(10, FX_SLOT);
        q[1] = 0x2C808080;
        q[2] = (u16)x0 | (u32)(u16)y0 << 16;  q[3] = (u8)u0 | (u8)v0 << 8 | STEALER_CLUT << 16;
        q[4] = (u16)x1 | (u32)(u16)y0 << 16;  q[5] = (u8)(u0 + p->w) | (u8)v0 << 8 | (u32)t->tpage << 16;
        q[6] = (u16)x0 | (u32)(u16)y1 << 16;  q[7] = (u8)u0 | (u8)(v0 + p->h) << 8;
        q[8] = (u16)x1 | (u32)(u16)y1 << 16;  q[9] = (u8)(u0 + p->w) | (u8)(v0 + p->h) << 8;
    }
    if (!g_PauseFlag && (St.time -= g_FrameStep) <= 0)
        St.fall = 1;                              /* the bar is over: break up from the next frame (above) */
}
#endif

#ifdef CE_GFX_EXTENSION
/* ---- NEW CE (2026-11-27), Game Flow Extension builds: a ported stage's song tail ----
 * User: "First groove stages hang for too long when waiting for a fever time". After the chart's last beat (flow step
 * 4, MatchEnd_DecideWinner) the result flow waits for the stage song to stop (MatchEnd_WaitIdleAndBranch,
 * g_XaTrackPlaying == -1) before Fever Time or the result. Retail stops its songs 3.7..11.4 s after the chart (their
 * duration entries 80048CB0 are a few seconds short of the recordings); a ported stage's entry is the whole recording
 * (docs/PORTING_BAG1.md s6), 13..23 s after the chart on Capoeira, Heat, Hiro, Strike and Kitty-N (1G). On a ported
 * stage (its kind-0 pre-draw is the ports' shared wrapper 801DB6B8; the stage byte reads 0 there, measured on disc al),
 * outside Practice, a song still playing SONG_TAIL frames after step 4 began now fades out over a
 * second (Xa_RequestFade(0x3C), as Pause; Xa_Update calls Xa_StopNow at the fade's end), and the flow carries on as
 * retail. Native stages keep their own timing. Called once per displayed frame from Gfx_Frame (gfx_ext.c): the pool's
 * HUD unit had no room (43,124 bytes needed). */
#define SONG_TAIL (4 * 60)
extern s16 g_XaTrackPlaying;                 /* @0x8008A350 -1 none */
extern void (*g_StagePreDraw[])(void);      /* @0x80052F44 per stage kind; [0] = 801DB6B8 on every BAG1 port */
#define BAG1_PORT_PREDRAW 0x801DB6B8u        /* the ported stages' shared draw wrapper (as CE_HammStageCull) */
extern void Xa_RequestFade(int v);           /* exe 80035A80 */
static s32 Tail = 0;                         /* g_XaClock when step 4 was first seen; -1 once faded; 0 outside */

void Meter_SongTail(void)
{
    MATCH_BSS;
    if (g_FlowStep < 4 || g_FlowStep > 5 || g_GameType == 3) {
        Tail = 0;
        return;
    }
    if (g_XaTrackPlaying == -1 || Tail < 0)
        return;
    if (Tail == 0) {
        Tail = g_XaClock > 0 ? g_XaClock : 1;
        return;
    }
    if ((u32)g_StagePreDraw[0] == BAG1_PORT_PREDRAW && g_XaClock - Tail > SONG_TAIL) {
        Tail = -1;
        Xa_RequestFade(0x3C);
    }
}
#endif

void Meter_DrawEffects(void)
{
    Orb *o;
    int s, u = g_HudSprites[0].u + 13, v = (g_HudSprites[0].v - 77) & 0xFF;
#ifdef CE_GFX_EXTENSION
    {
        MATCH_BSS;
        int on = active();
        if (on)
            losses();
        /* user, 2026-11-27: "ensure that show stealer appears even if combat is set to vanilla": the steal is the
         * retail turn logic (g_StolenTurn), so it shows under CLASSIC too; not in Practice (no opponent) */
        if (g_GameType != 3)
            stealer();
        if (!on)
            return;
    }
#else
    if (!active()) return;
#endif
    for (o = Orbs; o < Orbs + ORBS; o++) {
        int x, y, t = o->phase;
        if (!o->side || t < 0 || t % 3 == 2) continue;   /* the clip's flicker: every third frame skipped */
        x = curve(o->sx, o->sx + o->fan, o->side == 2 ? 477 : 36, t);
        y = curve(o->sy, o->sy - 60, 211, t);
        ft4(x - 4, y - 3, x + 4, y + 3, u, v, u + 12, v + 7, g_HudSprites[6].clut + ((t >> 1) & 3) * 0x40,
            0x808080, FX_SLOT);                   /* the stock's own glowing rows 0..3 */
    }
    for (s = 0; s < 2; s++) {
        MeterView *V = &View[s];
        CombatSide *C = &CE_Combat[s];
        s16 h[2], f[2], c[2];
        int cx, cy, rx, ry, i, b, glow;
        u32 *mode;
        cues(s, V->wave);
        if (!V->aura && !C->tint) continue;
        mode = packet(2, FX_SLOT);                /* linked first, runs last: the HUD's own mode again */
        mode[1] = 0xE1000200 | (g_HudSprites[0].tpage & 0x1FF);
        project(s, CHAR_HEAD, h);
        project(s, CHAR_FOOT, f);
        project(s, CHAR_CHEST, c);
        /* Across: the chest, the body's middle. (Until 2026-11-20 the head / foot midpoint: one foot node, so a
         * step to the side pulled the glow off the dancer.) Down: halfway from head to foot. */
        cx = c[0]; cy = (h[1] + f[1]) >> 1;
        ry = ((f[1] - h[1]) >> 1) + 14;
        if (ry < 20) ry = 20;
        rx = (ry * 5 >> 3) + 6;                   /* a wider oval (tuned on screen 2026-11-18) */
        /* The collecting aura (blue, bright at the middle) while this side's orbs fly, and the Counter's Rebel's
         * Guard (user, 2026-11-22, after Joker's guard: "the blue spiral on the bottom of Joker", with a still of it):
         * cyan arcs circling on the floor round the dancer's feet, three strokes of four segments, each a third of a
         * turn spiralling outward (radius 10/16 to 21/16 of 1.25x the oval's width), half as bright at its trailing end
         * as at its leading one, turning about once a second, for one bar after a Good Counter (CombatSide.tint
         * bit 7). Both fade over their last 8 frames. For a bar after any
         * defence (tint's low 7 bits, combat.c) the defender gets no collecting aura: it is not lit blue. One fan
         * loop draws both: the aura's wedges start at the middle (r0 0) and end on the rim (r1 = r2 = 16/16). */
        if (C->tint)
            V->aura = 0;
        for (b = 0; b < 2; b++) {
            int k = b ? (C->tint & 0x80 ? C->tint & 0x7F : 0) : V->aura, sx = rx, sy = ry, rim = 0, rot = 0;
            if (!k)
                continue;
            if (b) {
                k = k > 8 ? 0xF0 : k * 30;
                cy = f[1];                           /* the floor under the feet, seen at a slant, centred under */
                sx += sx >> 2;                       /* the body (one foot node pulled it aside, runtime image m) */
                sy = sx * 5 >> 4;                    /* the still's ring is about 3x as wide as it is tall */
                rot = g_XaClock * -72;
                rim = k << 16 | (k * 7 >> 3) << 8 | k >> 2;    /* cyan, as the still */
                glow = (rim >> 1) & 0x7F7F7F;        /* the trailing edge half as bright (additive) */
            } else {
                k *= 20;                             /* fades over the last 8 frames */
                if (k > 0xA0) k = 0xA0;              /* first capture at 0x60 read too faint */
                glow = k << 16 | (k * 3 >> 3) << 8 | k >> 3;   /* blue, a little green */
            }
            for (i = 0; i < 12; i++) {               /* a soft fan. The flame wisps (spiky triangles) went on */
                int a = i * 341 + rot, r0 = 0, r1 = 16, r2 = 16, t[6];   /* 2026-11-20 (user) */
                int px = sx * sn(a + 1024), py = sy * sn(a), qx = sx * sn(a + 1365), qy = sy * sn(a + 341);
                if (b) {
                    r0 = (i & 3) * 2 + 10; r1 = r0 + 3; r2 = r0 + 5;    /* a stroke, spiralling out */
                }
                t[0] = cx + (px * r0 >> 16); t[1] = cy + (py * r0 >> 16);
                t[2] = cx + (px * r1 >> 16); t[3] = cy + (py * r1 >> 16);
                t[4] = cx + (qx * r2 >> 16); t[5] = cy + (qy * r2 >> 16);
                tri(t, glow, rim);
            }
        }
        mode = packet(2, FX_SLOT);                /* linked last, runs first: additive (abr 1), dithered */
        mode[1] = 0xE1000220;
        if (V->aura)
            V->aura--;                            /* Meter_Frame sets 8 while this side's orbs fly */
        if (C->tint)
            C->tint = (C->tint & 0x7F) > g_FrameStep ? C->tint - g_FrameStep : 0;
    }
}

/* ---- The JAMMER / PARRY / DODGE hint word and its binding (moved from timing_display.c action_label, 2026-11-22) ----
 * action_label picks the word (6 Attack, 7 Dodge, 8 Parry) and the binding (the remapping profile) and the binding's
 * fourth-beat bounce (`scale`); this draws them. Sheet rectangles {u, v, w} from tools/hud_hints.py: the seven-row
 * letters are the exact retail name-label pixels with the native blue name CLUT row 12; L1/L2/CIRCLE are 2 px
 * narrower since 2026-11-05 (L is cut where KELLY's L starts). Shared binding centre: the bright timing window,
 * x = 214 / 469, fixed for Attack, Parry, Dodge and remapped bindings; words end at one fixed right edge (the widest
 * shoulder binding's half, 11), so the stacked Dodge and Attack/Parry rows align; wider Circle/Cross fallbacks keep
 * their 10 px gap. The word stays at 0.75x; only the binding pulses around that smaller base. Name gray row 4 ends
 * at RGB5(23,23,23); Dodge's modulation makes RGB5(31,10,6), the Circle icon's red ink, scaled by its own alpha.
 * NEW CE (user, 2026-11-22): while a heavy is ready (JAMMER with both circles full) the word and its binding glow
 * bright blue and breathe (a smooth sine of about 1.6 s; "make the glow animated", the same day: until then they
 * stepped through the stock circles' 0,1,2,3,2,1 pulse, which read as still): the letters brighten and dim, and an
 * additive halo of the same glyphs grows from 1.0x to 1.25x and back, brightest at its widest. A shine runs across
 * the letters: a 7-texel additive slice of the
 * same glyphs. Each draw links at the slot's head, so the layers go shine, letters, halo and the GPU draws halo,
 * letters, shine. */
extern void PolyFT4_DrawScaledCentered_Exe(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                           u16 tpage, int scale, int semi, void *ot);   /* exe 8002D68C */
static const u8 hint_rgb[2][3] = {{128, 128, 128}, {173, 56, 34}};   /* neutral; Dodge's red */
static const u8 hint_words[9][3] = {{0, 224, 21}, {28, 224, 27}, {60, 224, 24}, {90, 224, 30}, {0, 232, 78},
                                    {84, 232, 71}, {124, 224, 99}, {156, 232, 75}, {0, 240, 76}};

void Meter_HintLabel(int side, int word, int button, int alpha, int scale)
{
    MATCH_BSS;
    static const u8 shine[3] = {0x90, 0xA0, 0xB0};
    /* the breath (user, 2026-11-22: "make the glow animated"): a smooth sine of about 1.6 s, 0..64 */
    int w = (sn(g_XaClock * 40) + 4096) >> 7, i, l, dodge = word == 7, x = 214 + side * 255, sc = scale,
        t = ((g_XaClock * 2) & 127) - 22 - hint_words[word][2], half = hint_words[button][2] * 3u / 4 / 2;
    /* JAMMER glows while a heavy is ready (two full attacks). DODGE glowed warm while a heavy was on its way
     * (2026-11-23, in place of the band) until 2026-11-25 (user: "Dodge sprite should not glow when a player has two
     * full attacks"): it never glows now */
    int ready = word == 6 && g_MatchSide[side].attack_stock >= 2;
    u8 lit[3] = {0x50 + w, 0x98 + w, 0xFF}, halo[3] = {0x10, 0x28 + (w >> 1), 0x50 + w};
    const u8 *d, *c;
    for (i = 0; i < 2; i++) {                     /* the binding, then the word */
        d = hint_words[i ? word : button];
        if (i) {
            x -= (half < 11 ? 11 : half) + 10 + (d[2] * 3u / 4 + 1) / 2;
            sc = 3072;
            t = ((g_XaClock * 2) & 127) - 8;
        }
        for (l = !ready; l < 2 + ready; l++) {    /* 0 shine, 1 letters, 2 halo */
            int u = d[0], n = d[2], xx = x;
            c = l == 1 ? (ready ? lit : hint_rgb[dodge]) : l ? halo : shine;
            if (!l) {
                if ((unsigned)t >= (unsigned)(n - 3))
                    continue;
                xx += ((2 * t + 7 - n) * sc >> 13);
                u += t;
                n = 7;
            }
            PolyFT4_DrawScaledCentered_Exe(c[0] * alpha >> 7, c[1] * alpha >> 7, c[2] * alpha >> 7, xx,
                                           141 - dodge * 37, g_HudSprites[0].u + u, g_HudSprites[0].v + d[1],
                                           g_HudSprites[1].clut + (12 - dodge * 8) * 0x40, n, 7,
                                           g_HudSprites[0].tpage, l == 2 ? sc + (sc * w >> 8) : sc, l != 1 ? 2 : 0,
                                           g_OrderingTableTop);
        }
    }
}

/* ---- The native stock circles (moved from decomp/timing_display/timing_display.c, 2026-11-18) ----
 * Hud_DrawAttackStockP1/P2 (entries 80095004 / 800951F0, j-veneers to Meter_StockP1/P2) and
 * Hud_AnimateAttackStock: packet-identical to retail under Classic rules (test_timing_display.py).
 * NEW CE: the animation is fed the displayed number of full circles and has a gain branch.
 * Retail (BAG2CE 0, game_flow_retail Hud_DrawAttackStockP1/P2 80095004/800951F0, Hud_AnimateAttackStock 800953D4): the
 * animation is fed the side's attack_stock (MatchSide +0x1B); any other count than the shown one plays the losing
 * steps; no liquid, no orbs or cues after P2's circles. */
extern u8 CE_StockTables[28];               /* @0x8009EC28 */
extern AttackStockAnim g_AttackStockAnim[2]; /* @0x8009EE40 */
extern void hud_shake(int side, s16 *dx, s16 *dy);           /* HUD unit */
extern void hud_sprite(u32 xy, u32 uvclut, u32 wh, u32 rgb, int slot);   /* HUD unit */
#define XY(x,y) ((u16)(x)|((u32)(u16)(y)<<16))
#define UVC(u,v,c) ((u8)(u)|((u32)(u8)(v)<<8)|((u32)(u16)(c)<<16))
#define OT_LINK(ot,p) (*(u32*)(p)=(*(u32*)(p)&0xff000000u)|(*(u32*)(ot)&0xffffff),*(u32*)(ot)=(*(u32*)(ot)&0xff000000u)|((u32)(p)&0xffffff))
static void anim(u8 stock,AttackStockAnim *a)
{
    int shown=a->shown;
#if BAG2CE
    if(stock>shown) {a->shown=shown=stock;a->frame=a->idle_timer=a->lose_step=0;}  /* NEW CE: a gain (rebalance) */
#endif
    if(shown==stock) {
        a->u=CE_StockTables[16+shown];a->palette=CE_StockTables[shown]+CE_StockTables[4+a->frame];
        a->idle_timer+=(u8)g_FrameStep;
        if(a->idle_timer>11) {a->frame=(a->frame+1)%CE_StockTables[12+shown];a->idle_timer=0;}
    } else {
        a->u=CE_StockTables[17];a->palette=CE_StockTables[19+shown]+a->lose_step;
        a->lose_timer+=(u8)g_FrameStep;
        if(a->lose_timer>11) {
            a->lose_step++;
            if(a->lose_step>=CE_StockTables[23+shown]) {
                a->lose_step=a->frame=a->idle_timer=0;a->shown=shown-1;
            }
            a->lose_timer=0;
        }
    }
}

static void attack_stock(int side)
{
    s16 dx,dy;AttackStockAnim *a=&g_AttackStockAnim[side];u32 *p;int u,v;
#if BAG2CE
    hud_shake(side,&dx,&dy);anim(Meter_Frame(side,&dx),a);
    u=g_HudSprites[0].u+a->u;v=g_HudSprites[0].v-84;
    if(active()) liquid(side,u,v,dx,dy,a->shown);   /* linked first: drawn over the circles */
#else
    MATCH_BSS;
    hud_shake(side,&dx,&dy);anim(g_MatchSide[side].attack_stock,a);   /* retail: the real stock */
    u=g_HudSprites[0].u+a->u;v=g_HudSprites[0].v-84;
#endif
    if(!side) {
        hud_sprite(XY(24-dx,205-dy),UVC(u+2,v,g_HudSprites[6].clut+a->palette*0x40),XY(23,14),0x808080,0);
        return;
    }
    p=g_PrimNextPtr;g_PrimNextPtr=p+10;
    p[0]=0x09000000;p[1]=0x2C808080;
    p[2]=XY(465+dx,205+dy);p[4]=XY(489+dx,205+dy);
    p[6]=p[2]+(14u<<16);p[8]=p[4]+(14u<<16);
    p[3]=UVC(u+25,v,g_HudSprites[6].clut+a->palette*0x40);
    p[5]=UVC(u+1,v,g_HudSprites[0].tpage);
    *(u16*)(p+7)=(u8)(u+25)|((u8)(v+14)<<8);
    *(u16*)(p+9)=(u8)(u+1)|((u8)(v+14)<<8);
    OT_LINK((u32*)g_OrderingTableTop,p);
}
void Meter_StockP1(void){attack_stock(0);}
#if BAG2CE
void Meter_StockP2(void){attack_stock(1);Meter_DrawEffects();}
#else
void Meter_StockP2(void){attack_stock(1);}        /* retail: the circles only */
#endif
