/* hud_popups.c -- the judgement-word pop-ups, their letter fly-out to the lamp meter, and the
 * per-frame match HUD dispatcher, as compiled C.
 *
 * ORIGINAL LOGIC, RECONSTRUCTED (2026-11-18), from decomp/game_flow/readable/game_flow/
 * hud_lamp_meter_and_popups.c and hud_words_banners_panels.c, checked against every instruction of the
 * current Studio bytes (retail, no CE edits in these ranges; the y 0xA6 at 800913E8 is retail again since
 * the 2026-11-03 gameplay fixes restored it):
 *   80091128 HudPopup_ResetSide          800911EC HudPopup_UpdateSide      80091538 HudPopup_Spawn
 *   800915A8 HudPopup_StartMissText      800915DC HudPopup_LayoutGlyphs    800916F8 HudPopup_DrawMissText
 *   800917B0 HudPopup_DrawGlyphs         800918D4 HudPopup_DrawGlyph       80091F40 HudPopup_InitGlyphs
 *   80092098 HudPopup_UpdateGlyphs       80092524 HudPopup_DrawSpinningGlyph
 *   80093954 Hud_ResetMatchState         80093AD4 Hud_DrawMatchOverlay     80093CA0 Hud_DrawBothSides
 * Only Hud_ResetMatchState (main executable 8001E20C, Game Flow 80096494, 80099BC0, 8009D888) and
 * Hud_DrawMatchOverlay (8009D55C) are called from outside, so only they keep entry veneers; the rest
 * are internal to this unit. HudPopup_UpdateSide's state table 8008F72C is no longer read.
 * Checked by tools/test_match_judge_decomp.py (HudPopupsDifferential). Rebuilt for space.
 */
#include "match_bss.h"
#include "bag2ce.h"                          /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py) */
#include "combat.h"

extern const HudSprite g_HudSprites[3];      /* @0x80055FCC */
extern const s16 g_SinTable[];               /* @0x8004F800 */
extern const u32 g_IdentityMatrix[8];        /* @0x80052000 */
extern char **const g_ChallengerTextSets[];  /* @0x80052B40 */
extern s32 g_FrameStep;                      /* @0x8006EE8C */
extern void *g_OrderingTableTop;             /* @0x8006EE74 */
extern u32 *g_PrimNextPtr;                   /* @0x80052E10 */
extern LampMeter g_LampMeter;                /* @0x8009EE80 Game Flow BSS (not moved by the relink) */
extern HudPopupSide g_HudPopups[2];          /* @0x8009EF70 */
extern s16 g_ResultBannerTimer;              /* @0x8009EE00 */
extern ScorePanelFx g_ScorePanelFx[2];       /* @0x8009EE10 */
extern AttackStockAnim g_AttackStockAnim[2]; /* @0x8009EE40 */
extern ScoreCounter g_ScoreCounter[2];       /* @0x8009EE50 */
extern ButtonPopup g_ButtonPopup[2];         /* @0x8009EE70 */
/* NEW CE (Gas-O jar timing, 2026-11-17; merged here 2026-11-20): the miss text says EARLY or LATE for a timing miss.
 * timing_display.c HudPopup_DrawMissText is retail's 800916F8 with that change (draw, 3/4-bar timer, free). */
extern void HudPopup_DrawMissText(HudPopup *p);
extern const u8 PopupGlyphCount[6];          /* @0x8009E93C */
extern PopupGlyphDef *const PopupGlyphTables[6]; /* @0x8009EA30 */
extern const s16 PopupWordWidth[6];          /* @0x8009EA48 */
extern const s8 *const PopupSpacing[6];      /* @0x8009EA74 */
extern const s8 PopupSpacingSum[6];          /* @0x8009EA8C */
extern const u8 PopupNextState[6];           /* @0x8009EA94 */
typedef void JitterFn(PopupGlyph *g, u8 type, u8 index);
typedef void HandlerFn(void);
extern JitterFn *const PopupJitterFns[2];  /* @0x8009EA9C */
extern const u8 *const HudWord_LetterDelays[6]; /* @0x8009EABC */
extern HandlerFn *const LampMeter_Handlers[2]; /* @0x8009EB18 */

extern int  rand(void);
extern int  Font_DrawText(int r, int g, int b, int x, int y, int palette, int semi, int font, const char *text);
extern void SetPolyFT4(void *p);
extern void RotMatrix(void *angles, void *m);           /* exe 8004633C */
extern void SetRotMatrix(void *m);                      /* exe 80045F4C */
extern void ApplyRotMatrixLV(void *in, void *out);      /* exe 80045C3C */
extern void LampMeter_Init(void);
extern void Meter_Reset(void);
extern void PolyFT4_DrawScaledCenteredY85(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut,
    s16 w, s16 h, u16 tpage, int scale, int semi, u32 *ot);
extern void Hud_DrawNameLabel(u8 side);                 /* Game Flow 80093D88, native (Frida label hook) */
extern void Hud_DrawScore(s16 x, s16 y, int target, ScoreCounter *c, int side);
extern void Hud_DrawScorePanelP1(void), Hud_DrawScorePanelP2(void);
extern void Hud_DrawAttackStockP1(void), Hud_DrawAttackStockP2(void);
extern void Hud_DrawButtonPopup(u8 side);
extern void Result_DrawLose1P(void), Result_DrawWin1P(void), Result_DrawP1Wins(void),
            Result_DrawP2Wins(void), Result_DrawDraw(void);

static void ResetSide(HudPopupSide *s)
{
    HudPopup *p;
    PopupGlyph *g;
    s->last_streak = 0;
    s->last_miss = 0;
    for (p = s->popup; p < s->popup + 2; p++) {
        p->hold_time = 0; p->step_time = 0;
        p->state = 0; p->type = 0; p->miss = 0;
        p->text_timer = 0; p->text_duration = 0; p->text_x = 0; p->text_y = 0;
        p->jitter_tick = 0;
        for (g = p->glyph; g < p->glyph + 8; g++) {
            g->x = 0; g->y = 0; g->home_x = 0; g->home_y = 0;
            g->timer = 0; g->duration = 0; g->state = 0;
            g->rot_x = 0; g->rot_y = 0; g->rot_z = 0;
            g->spin_x = 0; g->spin_y = 0; g->spin_z = 0;
            g->field_0x0E = g->pad_06;             /* QUIRK: the original copies words +00..+07 to +08..+0F */
        }
    }
}

void Hud_ResetMatchState(void)
{
    int side;
    g_ResultBannerTimer = 0;
    for (side = 0; side < 2; side++) {
        ScorePanelFx *fx = &g_ScorePanelFx[side];
        AttackStockAnim *sa = &g_AttackStockAnim[side];
        ScoreCounter *sc = &g_ScoreCounter[side];
        fx->out_left.r = fx->out_left.g = fx->out_left.b = 0;
        fx->out_right.r = fx->out_right.g = fx->out_right.b = 0;
        fx->cur_right.r = fx->cur_right.g = 0; fx->cur_right.b = 0x7F;
        fx->cur_left.r = fx->cur_left.g = 0; fx->cur_left.b = 0x7F;
        fx->effect = 0; fx->timer = 0;
#if BAG2CE
        sa->shown = Combat_Classic() ? 2 : CB_START_Q8 / CB_CIRCLE_Q8;   /* NEW CE: the meter's start */
#else
        sa->shown = 2;                             /* retail: two stock circles */
#endif
        sa->frame = 0; sa->lose_step = 0;
        sa->u = 0; sa->palette = 0; sa->idle_timer = 0; sa->lose_timer = 0;
        sc->shown = 0; sc->last_target = 0; sc->step = 0;
        *(s16 *)&sc->unk_0C = 0;                   /* halfword store */
        ResetSide(&g_HudPopups[side]);
        g_ButtonPopup[side].active = 0;
    }
    LampMeter_Init();
#if BAG2CE
    Meter_Reset();                                /* NEW CE: the meter display */
#endif
}

static void DrawGlyph(PopupGlyphDef *def, u8 type, PopupGlyph *g, u8 miss, s16 jitter, u8 index)
{
    MATCH_BSS;
    const HudSprite *t = &g_HudSprites[2];
    if (jitter > 2)                                /* every 3rd frame; [1] is a no-op while paused */
        PopupJitterFns[g_PauseFlag](g, type, index);
    PolyFT4_DrawScaledCenteredY85(0x80, 0x80, 0x80, g->x, g->y, t->u + def->u, t->v + def->v,
        t->clut + (miss ? 0x140 : def->clut_row * 0x40), def->w, def->h, t->tpage, g->scale, 0,
        g_OrderingTableTop);
}

/* Rotated, scaled letter in flight (GTE rotation of the four corners). */
static void DrawSpinningGlyph(PopupGlyph *l, PopupGlyphDef *d, u32 *ot, u8 alt)
{
    const HudSprite *t = &g_HudSprites[2];
    u32 m[8];
    s32 c[4][4];
    s32 hw = (s32)(d->w * l->scale) >> 13, hh = (s32)(d->h * l->scale) >> 13;
    u32 *p;
    int k;
    for (k = 0; k < 8; k++) m[k] = g_IdentityMatrix[k];
    RotMatrix(l, m);
    SetRotMatrix(m);
    for (k = 0; k < 4; k++) {
        c[k][0] = k & 1 ? hw : -hw;
        c[k][1] = k & 2 ? hh : -hh;
        c[k][2] = 0;
    }
    for (k = 0; k < 4; k++) ApplyRotMatrixLV(c[k], c[k]);
    p = g_PrimNextPtr;
    SetPolyFT4(p);
    ((u8 *)p)[4] = ((u8 *)p)[5] = ((u8 *)p)[6] = 0x80;
    ((u16 *)p)[7] = t->clut + (alt ? 0x140 : d->clut_row * 0x40);
    ((u16 *)p)[11] = t->tpage;
    for (k = 0; k < 4; k++) {
        ((u8 *)p)[12 + k * 8] = d->u + (k & 1 ? d->w : 0);
        ((u8 *)p)[13 + k * 8] = d->v + (k & 2 ? d->h : 0);
        ((s16 *)p)[4 + k * 4] = l->x + (s16)c[k][0];
        ((s16 *)p)[5 + k * 4] = l->y + (s16)c[k][1];
    }
    *p = (*p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    g_PrimNextPtr = p + 10;
}

/* Words 3..5 only: start every letter's fly-out to the lamp meter. */
static void InitGlyphs(u8 count, HudPopup *w)
{
    PopupGlyph *l = w->glyph;
    int i;
    w->step_time = 0x10;
    for (i = 0; i < count; i++, l++) {
        u8 delay;
        l->rot_x = 0; l->rot_y = 0; l->rot_z = 0;
        l->x = l->home_x;
        l->y = l->home_y;
        l->spin_x = rand() % 64 + 64;
        l->spin_y = rand() % 64 + 64;
        l->spin_z = rand() % 64 + 64;
        l->scale = 0x1000;
        l->timer = 0;
        delay = HudWord_LetterDelays[w->type][i];
        l->duration = delay;
        if (delay == 0) {                          /* no delay: swing at once for hold_time frames */
            l->timer = 0;
            l->state = 1;
            l->duration = w->hold_time;
        } else
            l->state = 0;
    }
}

static void spin(PopupGlyph *l)
{
    s16 f = g_FrameStep;
    l->rot_x += l->spin_x * f;
    l->rot_y += l->spin_y * f;
    l->rot_z += l->spin_z * f;
}

static void UpdateGlyphs(PopupGlyphDef *g, u8 count, HudPopup *w, u8 *done)
{
    PopupGlyph *l = w->glyph;
    s16 finished = 0;
    int i;
    w->jitter_tick += g_FrameStep;
    for (i = 0; i < count; i++, l++, g++) {
        s8 type = w->type;
        int hx = l->home_x, hy = l->home_y;
        /* half the way from home to the lamp the column type-3 lights next (col[type-3].count) */
        int dx = (s32)((u32)((((type - 3) * 16) | 7) - (hx - 0xE8)) << 15) >> 16;
        int dy = (s32)((u32)((0xDB - hy) - ((g_LampMeter.col[type - 3].count % 3 + 1) * 7 + 3)) << 15) >> 16;
        switch (l->state) {
        case 0:                                    /* waiting: a still, jittering letter */
            DrawGlyph(g, w->type, l, w->miss, w->jitter_tick, i);
            goto step;
        case 1: {                                  /* swing to the midpoint, grow to 2.5x */
            s16 sn = g_SinTable[(l->timer & 0x3F) * 0x40];
            l->x = (hx * 0x1000 + sn * dx) >> 12;
            l->y = (hy * 0x1000 + sn * dy) >> 12;
            l->scale = (s16)((sn * 3) >> 1) + 0x1000;
            spin(l);
            DrawSpinningGlyph(l, g, g_OrderingTableTop, w->miss);
        step:
            l->timer += g_FrameStep;
            if (l->timer >= l->duration) {
                l->timer = 0;
                l->duration = w->step_time;
                l->state++;
            }
            break;
        }
        case 2: {                                  /* on to the lamp, shrinking to nothing */
            int a = (s32)((u32)l->timer << 22) >> 16;
            s16 cq = g_SinTable[(a & 0xFC0) + 0x400];
            l->x = (hx * 0x1000 + dx * 0x2000 - cq * dx) >> 12;
            l->y = (hy * 0x1000 + dy * 0x2000 - cq * dy) >> 12;
            l->scale = (g_SinTable[(a + 0x400) & 0xFFF] * 5) >> 1;
            spin(l);
            DrawSpinningGlyph(l, g, g_OrderingTableTop, w->miss);
            l->timer += g_FrameStep;
            if (l->timer >= l->duration) {
                l->timer = 0;
                l->state++;
            }
            break;
        }
        case 3:                                    /* all letters home: report the word, free it */
            if (++finished >= count) {
                *done = (type + 3) * (g_LampMeter.matched ^ 1);
                w->state = 0;
            }
            break;
        }
    }
    if (w->jitter_tick > 2) w->jitter_tick = 0;
}

static void UpdateSide(u8 side, u8 streak)
{
    MATCH_BSS;
    HudPopupSide *s = &g_HudPopups[side];
    MatchSide *ms = &g_MatchSide[side];
    HudPopup *p;

    if (g_JudgeTick && (streak > 2 || (ms->miss && !ms->hit_flag_b)) &&
        (s->last_streak != streak || (!s->last_miss && ms->miss))) {
        for (p = s->popup; p < s->popup + 2; p++)  /* HudPopup_Spawn: first free slot, else dropped */
            if (p->state == 0) {
                p->state = 1;
                /* NEW CE 2026-11-25: retail spawns type = streak - 3 unbounded and indexes the six-word tables
                 * (PopupGlyphCount, PopupGlyphTables, PopupSpacing, PopupNextState: streaks 3..8) with it; retail
                 * chains never pass 8. CE chains can (a VERSUS CPU 100 reached 11 after a groove draw: type 8 read
                 * past the tables, the letter layout faulted at 800914F8 or wrote glyphs past g_HudPopups into the
                 * stage arena, and Mesh_Draw later ran on that garbage: the mid-song hangs of discs ac/ad,
                 * notes/combat_rebalance_20261117/HANDOFF.md). Longer streaks show FREEZE, the last word. */
#if BAG2CE
                p->type = (streak > 8 ? 8 : streak) - 3;
#else
                p->type = streak - 3;              /* retail (HudPopup_Spawn 80091538) */
#endif
                p->jitter_tick = 0;
                p->miss = ms->miss;
                break;
            }
    }
    s->last_streak = streak;
    s->last_miss = ms->miss;

    for (p = s->popup; p < s->popup + 2; p++) {
        PopupGlyphDef *defs = PopupGlyphTables[p->type];
        u8 count = PopupGlyphCount[p->type];
        switch (p->state) {
        case 1: {
            s16 width = PopupWordWidth[p->type];
            if (p->miss) {                         /* HudPopup_StartMissText */
                p->text_x = side * 0x112 + 100;
                p->text_y = 0xB4;
                p->step_time = 0;
                p->text_timer = 0;
                p->text_duration = g_BarFrames * 3 / 4;
            }
            if (!p->miss || p->type >= 0) {        /* HudPopup_LayoutGlyphs */
                PopupGlyph *l = p->glyph;
                PopupGlyphDef *d = defs;
                s16 x = side * 0x100 + (0x100 - width) / 2, adv = 0;
                int i;
                for (i = 0; i < count; i++, l++, d++) {
                    s8 sp = PopupSpacing[p->type][i];
                    l->home_y = l->y = 0xA6;
                    l->home_x = l->x = sp + (d->w >> 1) + x + adv + (-PopupSpacingSum[p->type] >> 1);
                    l->rot_x = 0; l->rot_y = 0; l->rot_z = 0;
                    l->scale = 0x1000;
                    l->timer = 0; l->duration = 0;
                    adv += d->w + sp;
                }
                p->hold_time = 0;
                p->step_time = g_BarFrames;        /* one bar */
            }
            p->state++;
        }   /* fall through */
        case 2:
            if (p->text_duration > 0)              /* HudPopup_DrawMissText (MISS, or EARLY / LATE: CE) */
                HudPopup_DrawMissText(p);
            if (p->step_time > 0) {                /* HudPopup_DrawGlyphs */
                int i;
                p->jitter_tick += g_FrameStep;
                for (i = 0; i < count; i++)
                    DrawGlyph(&defs[i], p->type, &p->glyph[i], p->miss, p->jitter_tick, i);
                if (p->jitter_tick > 2) p->jitter_tick = 0;
                p->hold_time += g_FrameStep;
                if (p->hold_time >= p->step_time) {
                    p->hold_time = 0;
                    p->step_time = 0;
                    p->state = PopupNextState[p->type] * (g_LampMeter.matched ^ 1);
                }
            }
            break;
        case 3:
            InitGlyphs(count, p);
            p->state++;
            /* fall through */
        case 4:
            UpdateGlyphs(defs, count, p, &g_LampMeter.event[side]);
            break;
        }
    }
}

/* NEW CE (plan 5.5, 9.1): the JAMMER hint (inside Hud_DrawButtonPopup, HUD unit, fixed) hides at zero
 * stock, so for this draw it is shown a zero stock while the opponent is knocked down and a launch would be
 * refused. PARRY stays shown against a heavy: a Just R1 (Reflect) beats one, a Good R1 fails (user,
 * 2026-11-19; it was hidden until then). */
#if BAG2CE
static void hints(int s)
{
    MATCH_BSS;
    u8 *stock = &g_MatchSide[s].attack_stock, keep = *stock;
    if (CE_Combat[s ^ 1].kd_bars)
        *stock = 0;
    Hud_DrawButtonPopup(s);
    *stock = keep;
}
#else
#define hints(s) Hud_DrawButtonPopup(s)          /* retail: the button pop-ups as they are */
#endif

static void DrawBothSides(void)
{
    MATCH_BSS;
    Hud_DrawNameLabel(0);
    Hud_DrawNameLabel(1);
    Hud_DrawScore(0xA2, 0xD5, g_Score[0], &g_ScoreCounter[0], 0);
    Hud_DrawScore(0x1A7, 0xD5, g_Score[1], &g_ScoreCounter[1], 1);
    Hud_DrawScorePanelP1();
    Hud_DrawScorePanelP2();
    Hud_DrawAttackStockP1();
    Hud_DrawAttackStockP2();
    UpdateSide(0, (u8)g_MatchSide[0].streak);
    UpdateSide(1, (u8)g_MatchSide[1].streak);
    LampMeter_Handlers[g_LampMeter.finale]();
    hints(0);
    hints(1);
}

void Hud_DrawMatchOverlay(void)
{
    MATCH_BSS;
    u8 w;
    if (g_GameType == 3) {                         /* Practice: the active side's words only */
        UpdateSide(g_ActiveSide, (u8)g_MatchSide[g_ActiveSide].streak);
        Hud_DrawButtonPopup(g_ActiveSide);
        return;
    }
    if (g_FlowStep < 6) DrawBothSides();
    if ((u32)(g_FlowStep - 4) >= 2) return;        /* the result shows in phases 4 and 5 */
    if (g_FlowStep == 5) {
        g_ResultBannerTimer += g_FrameStep;
        if (g_ResultBannerTimer > 0x8B) { g_ResultBannerTimer = 0x8C; return; }
    }
    w = g_MatchWinner;
    if (g_GameType == 2) {                         /* VS */
        if (w == 1) Result_DrawP1Wins();
        else if (w == 2) Result_DrawP2Wins();
        else if (w == 3) Result_DrawDraw();
    } else if (w == 1 || w == 2) {
        if (w == g_ActiveSide + 1) Result_DrawWin1P();
        else Result_DrawLose1P();
    } else if (w == 3)
        Result_DrawDraw();
}
