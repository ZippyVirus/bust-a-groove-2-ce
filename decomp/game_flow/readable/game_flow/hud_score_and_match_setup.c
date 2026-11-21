/*
 * hud_score_and_match_setup.c -- Game Flow 8009424C..80096A93 (slice C):
 * bottom-of-screen HUD (score panels, score digits, attack stock,
 * pressed-button pop-ups), the RETRY/QUIT box, next-match preparation
 * (opponent, costume, scene load), the per-frame match update with the
 * CONTINUE countdown, the campaign clear/unlock recorder and the match audio
 * shutdown.
 * Component: Game Flow (BUST2.BIN entry 4, RAM 0x8008F6C0..0x8009EDFA).
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: register-level details (delay slots,
 * exact integer widths, packet pointer arithmetic) are summarised. Each
 * function names the raw file it was checked against
 *   decomp/game_flow/raw/linked/<ADDR>_<Name>.c
 * plus the instruction ranges read with gfdis.py (current CE bytes; retail
 * bytes where a CE site is involved).
 *
 * CE sites in this slice (everything else is retail code; the retail/CE
 * byte diff over 8009424C..80096A93 is exactly these 16 words):
 *   80096374/78/88/8C  random rivals: jal CE_RemapRouteMarker (remap route value)
 *   800963BC..C8       random rivals: secret = Route_SecretCharacterByRoute[route]
 *   80096434/38/3C     Frida CPU: jal CE_FridaCpuCostumeJump (-> 0x800449EC)
 *   8009650C/14/28/30  Frida slot: packed byte = id + (costume << 5)
 *   80096564           Ghidra edit: jal CE_SelectedStage (frida_runtime.s selected_stage)
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"
/* PsyQ packet types (SPRT, TILE, DR_TPAGE, POLY_FT4), TimSprite, OT_LINK,
 * PAD_PRESSED, g_RouteIndex (0x8005FB50), g_RouteNode (0x8005FC7C) and the
 * exe routine prototypes. Where both headers name the same address,
 * game_flow_globals.h is the authority for this component. */

/* ---- Local layouts (not in bag2_game_flow_types.h) ----------------------- */

/* PsyQ libgpu POLY_GT4 as written by 80095520/80095704 after SetPolyGT4
 * (exe 8004AEAC: len 0x0C, code 0x3C). 52 bytes. */
typedef struct POLY_GT4 {
    u32 tag;                /* +00 */
    u8  r0, g0, b0, code;   /* +04 */
    s16 x0, y0;             /* +08 */
    u8  u0, v0;             /* +0C */
    u16 clut;               /* +0E */
    u8  r1, g1, b1, pad1;   /* +10 */
    s16 x1, y1;             /* +14 */
    u8  u1, v1;             /* +18 */
    u16 tpage;              /* +1A */
    u8  r2, g2, b2, pad2;   /* +1C */
    s16 x2, y2;             /* +20 */
    u8  u2, v2;             /* +24 */
    u16 pad3;               /* +26 */
    u8  r3, g3, b3, pad4;   /* +28 */
    s16 x3, y3;             /* +2C */
    u8  u3, v3;             /* +30 */
    u16 pad5;               /* +32 */
} POLY_GT4;

/* DR_TPAGE immediately followed by a SPRT, one 28-byte allocation
 * (g_PrimNext += 7 words). Used by every SPRT draw in this file. */
typedef struct SprtWithMode {
    DR_TPAGE mode;          /* +00 8 bytes; SetDrawTPage(&mode, 1, 1, tpage) */
    SPRT     sprt;          /* +08 20 bytes */
} SprtWithMode;

/* NOTATION: ordering-table slot n of the 4-entry top table (byte offset n*4). */
#define OT_SLOT_TOP(n)        ((u32 *)g_OrderingTableTop + (n))

/* ---- Overlay data (annotations.json labels) ------------------------------ */
extern Rgb4 ScoreColor_Left[5];        /* 8009EC00 u8[5][4], blue..red */
extern Rgb4 ScoreColor_Right[5];       /* 8009EC14 u8[5][4] */
extern u8   StockIdle_PaletteBase[4];  /* 8009EC28 {0x0F,4,0,0} */
extern u8   StockIdle_PaletteCycle[8]; /* 8009EC2C {0,1,2,3,2,1,0,0} */
extern u8   StockIdle_FrameCount[4];   /* 8009EC34 {1,6,6,0} */
extern u8   Stock_U[4];                /* 8009EC38 {0x36,0x1C,0,0} */
extern u8   StockLose_PaletteBase[4];  /* 8009EC3C {0x0B,0x08,0,0}, read as 8009EC3B[shown] */
extern u8   StockLose_Steps[4];        /* 8009EC40 {4,3,0,0},       read as 8009EC3F[shown] */
extern Rgb4 ButtonGlowColor[8];        /* 8009EC44 u8[8][4] */
extern s16  ButtonPopup_X[2];          /* 8009EC64 {214,470} */
extern u8   RetryMenu_Palette[4];      /* 8009EC68 {0x0B,0x0C,..}: [0] normal, [1] selected */
extern s8   Route_SecretCharacterByRoute[4]; /* 8009EC70 {16,13,15,17} (CE data) */
extern s8   Retail_SecretOf[12];       /* 8009EC74 (CE: no longer read here) */
extern char Str_RETRY[], Str_QUIT[], Str_CONTOROLLER[], Str_CONTROLLER[], Str_REMOVED[]; /* 8008F774.. */

/* ---- Routines without a project name (main executable) ------------------- */
void Match_LoadSharedArchive(u32 buffer, u32 scratch); /* exe 8001DFAC: archive entry 8 into buffer (main_executable/readable/battle_support.c). Likely */
void Camera_InitMatch(void);               /* exe 80013E50: reset the match camera director. Likely */

/* NOTATION (inline in the original, repeated in five functions): the hit-shake
 * offset of a score panel while fx->effect == 2. */
static void shake_offset(const ScorePanelFx *fx, s16 *dx, s16 *dy)
{
    int left = 0x60 - fx->timer;
    int a = (fx->timer & 7) * 0x200;
    *dx = (s16)(((left >> 3) * g_SinTable[a] * 16) >> 16);
    *dy = (s16)(((left >> 4) * g_SinTable[a + 0x400] * 16) >> 16);
}

/* NOTATION (inline in the original): allocate DR_TPAGE+SPRT, link both at
 * slot (SPRT first, then DR_TPAGE in front so the mode is applied first). */
#define LINK_SPRT_WITH_MODE(slot, p) do { OT_LINK((slot), &(p)->sprt); OT_LINK((slot), &(p)->mode); } while (0)

/* ------------------------------------------------------------------------ */
/* 8009424C  Hud_UpdateScorePanelColors                 Likely              */
/* Checked: raw/linked 8009424C; instructions 8009424C..80094330 (flag      */
/* latch), 80094330..800943E8 (step toward target).                         */
void Hud_UpdateScorePanelColors(int side, Rgb4 *left, Rgb4 *right)
{
    ScorePanelFx *fx = &g_ScorePanelFx[side];            /* 0x8009EE10 + side*0x14 */
    int s, t;

    /* Target colours from the score (left/right are fx->out_left/out_right). */
    Hud_ScoreColorForScore(g_Score[side] /* 0x8005FBE8 */, left, right);

    if (g_ScoreFlashRequest[side]) {                     /* 0x8005FBC6 */
        fx->effect = 1; fx->timer = 0; g_ScoreFlashRequest[side] = 0;
    }
    if (g_ScoreShakeRequest[side]) {                     /* 0x8005FC12 */
        fx->effect = 2; fx->timer = 0; g_ScoreShakeRequest[side] = 0;
    }

    if (fx->effect == 1) {
        /* Flash: both edges the same colour, pulsing with the timer. */
        s = g_SinTable[(fx->timer * 0xA5) & 0xFFF];
        t = s + 0x1000;                                  /* 0..0x2000 */
        left->g = right->g = (u8)((t * 16) >> 13);
        left->r = right->r = (u8)(left->g + (((0x1000 - s) * 0x7F) >> 13));
        left->b = right->b = (u8)((t * 15) >> 11);
    } else if (fx->effect == 0) {
        /* No effect: each component of cur_* moves one step toward the
         * target and is written back as the output. The step is
         * +1 - (((target - cur) >> 6) & 2): +1 for 0 < diff < 128,
         * -1 for diff < 0 (all table colours are <= 0x7F). */
        #define STEP(out, cur) if ((out) != (cur)) { (cur) += 1 - ((((int)(out) - (int)(cur)) >> 6) & 2); (out) = (cur); }
        STEP(left->r,  fx->cur_left.r);
        STEP(left->g,  fx->cur_left.g);
        STEP(left->b,  fx->cur_left.b);
        STEP(right->r, fx->cur_right.r);
        STEP(right->g, fx->cur_right.g);
        STEP(right->b, fx->cur_right.b);
        #undef STEP
    }
    /* effect 2 (shake): colours left at the target; the drawers shake. */

    fx->timer += g_FrameStep;                            /* 0x8006EE8C */
    if (fx->timer > 0x60)
        fx->effect = 0;

    if (g_ScorePanelPulse[side] == 1) {                       /* 0x8005FB42 */
        int a = (g_MatchTimer /* 0x8006EE78 */ & 0x3F) * 0x40;
        right->r = 0x80 - (u8)((g_SinTable[a]         *  0x7F) >> 12);
        right->g = 0x80 - (u8)((g_SinTable[a + 0x400] * -0x7F) >> 12);
        right->b = 0x80 - (u8)((g_SinTable[a]         * -0x7F) >> 12);
        left->r  = 0x80 - (u8)((g_SinTable[a + 0x400] * -0x7F) >> 12);
        left->g  = 0x80 - (u8)((g_SinTable[a]         * -0x7F) >> 12);
        left->b  = 0x80 - (u8)((g_SinTable[a + 0x400] *  0x7F) >> 12);
    }
}

/* ------------------------------------------------------------------------ */
/* 800946D8  Hud_ScoreColorForScore                     Likely              */
/* Checked: raw/linked 800946D8. Thresholds are g_ChartScoringBeats * {0, 4500,     */
/* 9300, 14100, 18900} / 256; colours blue->cyan->green->yellow->red.       */
void Hud_ScoreColorForScore(int score, Rgb4 *left, Rgb4 *right)
{
    s16 th[5];
    int i, span, lead, blend, d;

    th[0] = 0;
    th[1] = (s16)((g_ChartScoringBeats * 0x1194) / 256);         /* signed /256 (adds 0xFF if negative) */
    th[2] = (s16)((g_ChartScoringBeats * 0x2454) / 256);
    th[3] = (s16)((g_ChartScoringBeats * 0x3714) / 256);
    th[4] = (s16)((g_ChartScoringBeats * 0x49D4) / 256);

    if (score >= th[4]) {
        i = 4;
    } else {
        i = 0;                                           /* also when score < 0 */
        for (int k = 3; k >= 0; k--)
            if (score >= th[k]) { i = k; break; }
    }

    if (i == 4) {
        *left  = ScoreColor_Left[4];                     /* 8009EC10 */
        *right = ScoreColor_Right[4];                    /* 8009EC24 */
        return;
    }

    span  = (s16)(th[i + 1] - th[i]);
    blend = span / 2;
    lead  = span / 10;
    d     = (s16)(score - th[i]);

    /* Hold colour i for the first tenth, blend over the next half, then
     * hold colour i+1. Division by blend == 0 traps (break 7). */
    if (d < lead)
        *left = ScoreColor_Left[i];
    else if (d > lead + blend)
        *left = ScoreColor_Left[i + 1];
    else {
        left->r = ScoreColor_Left[i].r + ((ScoreColor_Left[i + 1].r - ScoreColor_Left[i].r) * (d - lead)) / blend;
        left->g = ScoreColor_Left[i].g + ((ScoreColor_Left[i + 1].g - ScoreColor_Left[i].g) * (d - lead)) / blend;
        left->b = ScoreColor_Left[i].b + ((ScoreColor_Left[i + 1].b - ScoreColor_Left[i].b) * (d - lead)) / blend;
    }

    if (d < lead)
        *right = ScoreColor_Right[i];
    else if (d > lead + blend)
        *right = ScoreColor_Right[i + 1];
    else {
        right->r = ScoreColor_Right[i].r + ((ScoreColor_Right[i + 1].r - ScoreColor_Right[i].r) * (d - lead)) / blend;
        right->g = ScoreColor_Right[i].g + ((ScoreColor_Right[i + 1].g - ScoreColor_Right[i].g) * (d - lead)) / blend;
        right->b = ScoreColor_Right[i].b + ((ScoreColor_Right[i + 1].b - ScoreColor_Right[i].b) * (d - lead)) / blend;
    }
}

/* ------------------------------------------------------------------------ */
/* 80094B44  Hud_DrawScore                              Likely              */
/* Checked: raw/linked 80094B44; instructions 80094B44..80094F00.           */
/* Called by Hud_DrawBothSides: (0xA2,0xD5, P1 score, &counter[0], 0) and        */
/* (0x1A7,0xD5, P2 score, &counter[1], 1); counters at 0x8009EE50/60.       */
void Hud_DrawScore(s16 x, s16 y, int target, ScoreCounter *c, int side)
{
    ScorePanelFx *fx = &g_ScorePanelFx[side];
    s16 dx = 0, dy = 0;
    int value, n = 0;
    SprtWithMode *p;

    if (fx->effect == 2) {                               /* shake away from the centre */
        shake_offset(fx, &dx, &dy);
        dx *= side * 2 - 1;
        dy *= side * 2 - 1;
    }

    if (c->last_target != target)
        c->step = ((target - c->shown) / 100) * 10;
    if (c->shown != target) {
        c->shown += c->step * g_FrameStep;
        if ((c->step > 0 && c->shown > target) || (c->step < 0 && c->shown < target) || c->step == 0) {
            c->shown = target;
            c->step = 0;
        }
    }
    c->last_target = target;

    /* Digits right to left, 15 px apart; the sheet holds 1..9,0, so digit
     * d is cell (d + 9) % 10. */
    value = c->shown;
    while (value > 9) {
        p = (SprtWithMode *)g_PrimNext; g_PrimNext += 7;     /* 0x80052E10 */
        SetSprt(&p->sprt);
        p->sprt.r0 = p->sprt.g0 = p->sprt.b0 = 0x80;
        p->sprt.x0 = x + dx - n * 15;
        p->sprt.y0 = y + dy;
        p->sprt.u0 = g_HudSprites[0].u + ((value % 10 + 9) % 10) * 16;   /* 80055FDA */
        p->sprt.v0 = g_HudSprites[0].v - 0x70;                            /* 80055FDB */
        p->sprt.w = 16; p->sprt.h = 5;
        p->sprt.clut = g_HudSprites[4].clut;                              /* 800560A0 */
        SetDrawTPage(&p->mode, 1, 1, g_HudSprites[0].tpage);               /* 80055FE2 */
        LINK_SPRT_WITH_MODE(g_OrderingTableTop, p);                       /* slot 0 */
        n++;
        value /= 10;
    }
    /* last (most significant) digit, same fields */
    p = (SprtWithMode *)g_PrimNext; g_PrimNext += 7;
    SetSprt(&p->sprt);
    p->sprt.r0 = p->sprt.g0 = p->sprt.b0 = 0x80;
    p->sprt.x0 = x + dx - n * 15;
    p->sprt.y0 = y + dy;
    p->sprt.u0 = g_HudSprites[0].u + ((value + 9) % 10) * 16;
    p->sprt.v0 = g_HudSprites[0].v - 0x70;
    p->sprt.w = 16; p->sprt.h = 5;
    p->sprt.clut = g_HudSprites[4].clut;
    SetDrawTPage(&p->mode, 1, 1, g_HudSprites[0].tpage);
    LINK_SPRT_WITH_MODE(g_OrderingTableTop, p);
}

/* ------------------------------------------------------------------------ */
/* 80095004  Hud_DrawAttackStockP1                      Likely              */
/* Checked: raw/linked 80095004.                                             */
void Hud_DrawAttackStockP1(void)
{
    s16 dx = 0, dy = 0;
    SprtWithMode *p;

    if (g_ScorePanelFx[0].effect == 2)                   /* 0x8009EE22 */
        shake_offset(&g_ScorePanelFx[0], &dx, &dy);

    Hud_AnimateAttackStock(g_MatchSide[0].attack_stock /* 0x8005FC33 */, &g_AttackStockAnim[0] /* 0x8009EE40 */);

    p = (SprtWithMode *)g_PrimNext; g_PrimNext += 7;
    SetSprt(&p->sprt);
    p->sprt.r0 = p->sprt.g0 = p->sprt.b0 = 0x80;
    p->sprt.x0 = 0x18 - dx;
    p->sprt.y0 = 0xCD - dy;
    p->sprt.u0 = g_HudSprites[0].u + g_AttackStockAnim[0].u + 2;
    p->sprt.v0 = g_HudSprites[0].v - 0x54;
    p->sprt.w = 0x17; p->sprt.h = 0x0E;
    p->sprt.clut = g_HudSprites[6].clut + g_AttackStockAnim[0].palette * 0x40;   /* 80056100 */
    SetDrawTPage(&p->mode, 1, 1, g_HudSprites[0].tpage);
    LINK_SPRT_WITH_MODE(g_OrderingTableTop, p);
}

/* ------------------------------------------------------------------------ */
/* 800951F0  Hud_DrawAttackStockP2                      Likely              */
/* Checked: raw/linked 800951F0. Same icon as P1, mirrored: u0/u2 take the  */
/* right edge (+0x19) and u1/u3 the left edge (+1).                          */
void Hud_DrawAttackStockP2(void)
{
    s16 dx = 0, dy = 0;
    POLY_FT4 *p;
    u8 uL, uR, vT, vB;

    if (g_ScorePanelFx[1].effect == 2)                   /* 0x8009EE36 */
        shake_offset(&g_ScorePanelFx[1], &dx, &dy);

    Hud_AnimateAttackStock(g_MatchSide[1].attack_stock /* 0x8005FC65 */, &g_AttackStockAnim[1] /* 0x8009EE47 */);

    p = (POLY_FT4 *)g_PrimNext; g_PrimNext += 10;
    SetPolyFT4(p);
    p->r0 = p->g0 = p->b0 = 0x80;
    uL = g_HudSprites[0].u + g_AttackStockAnim[1].u + 0x01;
    uR = g_HudSprites[0].u + g_AttackStockAnim[1].u + 0x19;
    vT = g_HudSprites[0].v - 0x54;
    vB = g_HudSprites[0].v - 0x46;
    p->x0 = p->x2 = dx + 0x1D1;  p->x1 = p->x3 = dx + 0x1E9;
    p->y0 = p->y1 = dy + 0xCD;   p->y2 = p->y3 = dy + 0xDB;
    p->u0 = p->u2 = uR;          p->u1 = p->u3 = uL;
    p->v0 = p->v1 = vT;          p->v2 = p->v3 = vB;
    p->tpage = g_HudSprites[0].tpage;
    p->clut  = g_HudSprites[6].clut + g_AttackStockAnim[1].palette * 0x40;
    OT_LINK(g_OrderingTableTop, p);
}

/* ------------------------------------------------------------------------ */
/* 800953D4  Hud_AnimateAttackStock                     Likely              */
/* Checked: raw/linked 800953D4; instructions 800953D4..8009551C.           */
/* Only counts down: when the real stock drops below the shown value it     */
/* plays StockLose_Steps[shown-1] steps, then shows one less.               */
void Hud_AnimateAttackStock(u8 stock, AttackStockAnim *a)
{
    u8 shown = a->shown;

    if (shown == stock) {
        a->u = Stock_U[shown];                                           /* 8009EC38 */
        a->palette = StockIdle_PaletteBase[shown] + StockIdle_PaletteCycle[a->frame];
        a->idle_timer += (u8)g_FrameStep;
        if (a->idle_timer > 11) {
            a->frame = (a->frame + 1) % StockIdle_FrameCount[shown];     /* traps if 0 */
            a->idle_timer = 0;
        }
    } else {
        a->u = Stock_U[1];                                               /* 8009EC39 = 0x1C */
        a->palette = StockLose_PaletteBase[shown - 1] + a->lose_step;   /* 8009EC3B[shown] */
        a->lose_timer += (u8)g_FrameStep;
        if (a->lose_timer > 11) {
            a->lose_step++;
            if (a->lose_step >= StockLose_Steps[shown - 1]) {            /* 8009EC3F[shown] */
                a->lose_step = 0;
                a->frame = 0;
                a->idle_timer = 0;
                a->shown = shown - 1;
            }
            a->lose_timer = 0;
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 80095520  PolyGT4_DrawGradientRect                   Confirmed           */
/* Checked: raw/linked 80095520. Gouraud textured rectangle; colours are    */
/* packed RGB words (low byte R). abr: 0 = opaque, n = semi-transparent     */
/* with ABR n-1. Used for the P1 score panel (Hud_DrawScorePanelP1).                */
void PolyGT4_DrawGradientRect(u32 rgb0, u32 rgb1, u32 rgb2, u32 rgb3,
                              s16 x, s16 y, u8 u, u8 v, u16 clut, s16 w, s16 h,
                              u16 tpage, int abr, u32 *slot)
{
    POLY_GT4 *p = (POLY_GT4 *)g_PrimNext;
    g_PrimNext += 13;
    SetPolyGT4(p);                                       /* exe 8004AEAC: len 12, code 0x3C */
    if (abr != 0) {
        SetSemiTrans(p, 1);
        tpage |= (abr - 1) << 5;
    }
    /* vertex 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right */
    p->r0 = rgb0; p->g0 = rgb0 >> 8; p->b0 = rgb0 >> 16;
    p->r1 = rgb1; p->g1 = rgb1 >> 8; p->b1 = rgb1 >> 16;
    p->r2 = rgb2; p->g2 = rgb2 >> 8; p->b2 = rgb2 >> 16;
    p->r3 = rgb3; p->g3 = rgb3 >> 8; p->b3 = rgb3 >> 16;
    p->x0 = p->x2 = x;      p->x1 = p->x3 = x + w;
    p->y0 = p->y1 = y;      p->y2 = p->y3 = y + h;
    p->u0 = p->u2 = u;      p->u1 = p->u3 = u + w;
    p->v0 = p->v1 = v;      p->v2 = p->v3 = v + h;
    p->clut = clut;
    p->tpage = tpage;
    OT_LINK(slot, p);
}

/* ------------------------------------------------------------------------ */
/* 80095704  PolyGT4_DrawGradientRectMirrored           Confirmed           */
/* Checked: raw/linked 80095704. As 80095520 but flipped horizontally:      */
/* rgb0/rgb1 and rgb2/rgb3 swap sides and U runs from u+w-1 down to u.      */
/* Used for the P2 score panel (Hud_DrawScorePanelP2).                              */
void PolyGT4_DrawGradientRectMirrored(u32 rgb0, u32 rgb1, u32 rgb2, u32 rgb3,
                                      s16 x, s16 y, u8 u, u8 v, u16 clut, s16 w, s16 h,
                                      u16 tpage, int abr, u32 *slot)
{
    POLY_GT4 *p = (POLY_GT4 *)g_PrimNext;
    g_PrimNext += 13;
    SetPolyGT4(p);
    if (abr != 0) {
        SetSemiTrans(p, 1);
        tpage |= (abr - 1) << 5;
    }
    p->r0 = rgb1; p->g0 = rgb1 >> 8; p->b0 = rgb1 >> 16;   /* top-left gets rgb1 */
    p->r1 = rgb0; p->g1 = rgb0 >> 8; p->b1 = rgb0 >> 16;
    p->r2 = rgb3; p->g2 = rgb3 >> 8; p->b2 = rgb3 >> 16;
    p->r3 = rgb2; p->g3 = rgb2 >> 8; p->b3 = rgb2 >> 16;
    p->x0 = p->x2 = x;           p->x1 = p->x3 = x + w;
    p->y0 = p->y1 = y;           p->y2 = p->y3 = y + h;
    p->u0 = p->u2 = u + w - 1;   p->u1 = p->u3 = u;
    p->v0 = p->v1 = v;           p->v2 = p->v3 = v + h;
    p->clut = clut;
    p->tpage = tpage;
    OT_LINK(slot, p);
}

/* ------------------------------------------------------------------------ */
/* 800958F4  Hud_DrawButtonPopup                        Likely              */
/* Checked: raw/linked 800958F4; instructions 800958F4..80095990 (trigger   */
/* condition), 80095DA0..80095F5C (both draw calls; the 15th "argument" in  */
/* the raw output is a stack temporary, not passed).                        */
void Hud_DrawButtonPopup(u8 side)
{
    ButtonPopup *b = &g_ButtonPopup[side];               /* 0x8009EE70 + side*6 */
    MatchSide   *m = &g_MatchSide[side];                 /* 0x8005FC18 + side*0x32 */
    u16 button;
    int start = 0, angle, scale, s;

    /* Only on a judge frame, for a perfect bar (m->perfect, +0x2B) with a
     * judged command (m->result_kind, +0x2A: 1 move, 2 attack/dodge). */
    if (g_JudgeTick /* 0x8005FBC8 */ && m->perfect == 1 && m->result_kind != 0) {
        button = (m->result_kind == 1) ? g_SideAnim[side].first_mask   /* 0x8005E2FA + side*0x24 */
                                       : m->first_mask;                /* 0x8005FC1C + side*0x32 */
        switch (button) {                                /* PsyQ pad bits */
        case 0x0020: b->icon = 0; b->clut = g_HudSprites[3].clut;         start = 1; break; /* circle   80056070 */
        case 0x0040: b->icon = 1; b->clut = g_HudSprites[3].clut;         start = 1; break; /* cross    */
        case 0x0010: b->icon = 2; b->clut = g_HudSprites[4].clut + 0x380; start = 1; break; /* triangle 800560A0 */
        case 0x0080: b->icon = 3; b->clut = g_HudSprites[4].clut + 0x380; start = 1; break; /* square   */
        case 0x2000: b->icon = 4; b->clut = g_HudSprites[9].clut + 0xC0;  start = 1; break; /* right    80056190 */
        case 0x8000: b->icon = 5; b->clut = g_HudSprites[9].clut + 0x80;  start = 1; break; /* left     */
        case 0x1000: b->icon = 6; b->clut = g_HudSprites[9].clut;         start = 1; break; /* up       */
        case 0x4000: b->icon = 7; b->clut = g_HudSprites[9].clut + 0x40;  start = 1; break; /* down     */
        }
        if (start) {
            b->timer = 0;
            b->active = 1;
        }
    }

    if (b->active != 1)
        return;

    b->timer += g_FrameStep;
    if (b->timer > 11) {
        b->timer = 12;
        b->active = 0;
    }
    angle = (s16)((b->timer << 10) / 12 + 0x200);        /* 0x200..0x600 */
    scale = (g_SinTable[angle & 0xFFF] >> 1) + 0x800;

    if (b->icon < 4)                                     /* face button, 40x24 cells stacked in V */
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, ButtonPopup_X[side], 0x79,
            g_HudSprites[0].u - 0x38, g_HudSprites[0].v + b->icon * 24 + 0x60,
            b->clut, 0x28, 0x18, g_HudSprites[0].tpage, scale, 0,
            OT_SLOT_TOP(1));                             /* g_OrderingTableTop + 4 bytes */
    else                                                 /* d-pad arrow, 21x12 cells side by side */
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, ButtonPopup_X[side], 0x79,
            g_HudSprites[0].u + (b->icon - 4) * 22 - 0x80, g_HudSprites[0].v + 0x40,
            b->clut, 0x15, 0x0C, g_HudSprites[0].tpage, scale * 2, 0,
            OT_SLOT_TOP(1));

    if (angle <= 0x400) {                                /* glow ring during the first half */
        s = g_SinTable[angle & 0xFFF];
        PolyFT4_DrawScaledCentered_Exe(
            (ButtonGlowColor[b->icon].r * s) >> 12,      /* 8009EC44 */
            (ButtonGlowColor[b->icon].g * s) >> 12,
            (ButtonGlowColor[b->icon].b * s) >> 12,
            ButtonPopup_X[side], 0x79,
            g_HudSprites[0].u - 0x38, g_HudSprites[0].v - 0x40,
            g_HudSprites[1].clut + 0x100,                /* 80056010 */
            0x37, 0x20, g_HudSprites[0].tpage, (scale * 15) / 10, 2,
            OT_SLOT_TOP(2));                             /* g_OrderingTableTop + 8 bytes */
    }
}

/* ------------------------------------------------------------------------ */
/* 80095F90  RetryMenu_Draw                             Likely              */
/* Checked: raw/linked 80095F90; strings 8008F774..8008F7A3.                */
/* Caller Pause_UpdateMenu (selection 0x8005FC08: 0 RETRY, 1 QUIT).              */
void RetryMenu_Draw(u8 selection)
{
    u32 pressed;                                         /* written, not used here */
    int ok, w;
    SprtWithMode *p;

    ok = Pad_ReadPressedCheckConnected(&pressed);        /* 0 = controller missing/not a pad */

    w = Font_TextWidth(Str_RETRY, 1);                    /* 8008F774 "RETRY" */
    Font_DrawText(0x80, 0x80, 0x80, (0x200 - w) / 2, 0x6B,
                  RetryMenu_Palette[selection ^ 1], 0, 1, Str_RETRY);
    w = Font_TextWidth(Str_QUIT, 1);                     /* 8008F77C "QUIT" */
    Font_DrawText(0x80, 0x80, 0x80, (0x200 - w) / 2, 0x7B,
                  RetryMenu_Palette[selection], 0, 1, Str_QUIT);

    if (ok == 0) {
        /* Width measured on the misspelt "CONTOROLLER" (8008F784) but the
         * correct "CONTROLLER" (8008F790) is drawn; centred on 0x210. */
        w = Font_TextWidth(Str_CONTOROLLER, 1);
        Font_DrawText(0x80, 0x80, 0x80, (0x210 - w) / 2, 0x8E, 6, 0, 1, Str_CONTROLLER);
        w = Font_TextWidth(Str_REMOVED, 1);              /* 8008F79C "REMOVED" */
        Font_DrawText(0x80, 0x80, 0x80, (0x200 - w) / 2, 0x9A, 6, 0, 1, Str_REMOVED);
        PolyFT4_DrawScaledCentered_Exe(0x00, 0x14, 0x8F, 0x100, 0x87,
            g_HudSprites[0].u, g_HudSprites[0].v - 0x40, g_HudSprites[4].clut + 0x80,
            0x58, 0x20, g_HudSprites[0].tpage, 0x1F80, 1, OT_SLOT_TOP(1));
    } else {
        p = (SprtWithMode *)g_PrimNext; g_PrimNext += 7;
        SetSprt(&p->sprt);
        SetSemiTrans(&p->sprt, 1);
        p->sprt.r0 = 0x00; p->sprt.g0 = 0xA8; p->sprt.b0 = 0xAF;
        p->sprt.x0 = 0xD4; p->sprt.y0 = 0x68;
        p->sprt.u0 = g_HudSprites[0].u; p->sprt.v0 = g_HudSprites[0].v - 0x40;
        p->sprt.w = 0x58; p->sprt.h = 0x20;
        p->sprt.clut = g_HudSprites[4].clut + 0x80;
        SetDrawTPage(&p->mode, 1, 1, g_HudSprites[0].tpage);
        LINK_SPRT_WITH_MODE(OT_SLOT_TOP(1), p);
    }
}

/* ------------------------------------------------------------------------ */
/* 800962F4  Match_Prepare                              Likely              */
/* Checked: raw/linked 800962F4 (opponent part and the CE stage call are     */
/* garbled there: Ghidra shows CE_SelectedStage's result stored to           */
/* g_SceneParam304 and 0 to g_SceneStage); instructions 800962F4..800966A0   */
/* current, 80096374..8009643C and 80096500..80096578 also retail.           */
/* Flow phase 0 of state 15 (GameFlow_Update). g_FlowSubStep == 0 picks the  */
/* opponent once; g_FlowStep: 0 stop audio, 1 start scene load, 2 poll load, */
/* 3 init the match.                                                         */
void Match_Prepare(void)
{
    if (g_FlowSubStep /* 0x8005E7C0 */ == 0) {
        /* --- choose this node's opponent (once) --- */
        int route_val = g_RouteTable[(s8)g_RouteIndex * 17 + g_RouteNode];   /* 0x800526AC; lb 0x8005FB50, lbu 0x8005FC7C; lbu */
        int me    = g_ActiveSide;                                         /* 0x8005FBB8 */
        int other = (me + 1) & 1;
        int mine;

        /* CE (80096374 jal, delay slot t0 = route_val): CE_RemapRouteMarker
         * takes and returns v1 (preserves v0): 19 (Frida marker) -> 0; any
         * other value >= 12 -> g_StageAliasTable[v] (0x80052E08: 12..17 ->
         * 5,2,10,7,4,8; 18 -> 0); below 12 unchanged.
         * Retail: g_StageId = (s8)route_val. */
        g_StageId = (s16)CE_RemapRouteMarker(route_val);                  /* 0x8005FB56 */
        /* CE: the raw lbu value (secret ids and 19 kept).
         * Retail (80096388/8C): (s16)(s8)route_val. */
        g_PlayerCharacter[other] = route_val;                             /* 0x8005FB90 */
        g_PlayerCommandMode[other] = g_PlayerCommandMode[me];             /* 0x8005FBBC; store in the delay slot at 800963B8 */

        if (g_RouteNodeState[g_RouteNode] >= 2) {        /* 0x8005FB78, lb: secret encounter */
            /* CE: Route_SecretCharacterByRoute[(s8)g_RouteIndex] (8009EC70).
             * Retail: Retail_SecretOf[(s8)route_val] (8009EC74). */
            g_PlayerCharacter[other] = Route_SecretCharacterByRoute[(s8)g_RouteIndex];
        }

        /* Mirror rule: same character (12 counts as 5) -> opposite costume.
         * CE: route values 19 (Frida) and 20 (Hamm) are their ids since 2026-11-18, so
         * Frida v Frida and Hamm v Hamm mirror here (before, as Heat costumes, they never did). */
        mine = g_PlayerCharacter[me];
        if (mine == 12)
            mine = 5;
        if (mine == g_PlayerCharacter[other]) {
            g_PlayerCostume[other] = (g_PlayerCostume[me] + 1) & 1;          /* 0x8005FB58 */
        } else {
            /* Retail (80096434..3C): g_PlayerCostume[other] = 0.
             * Since 2026-11-18 (tools/frida_hamm_ids.py) CE_FridaCpuCostumeJump does just that
             * (addu v0, a2, v0; jr ra; sb zero, 0(v0)): routes 19/20 are Frida's and Hamm's ids,
             * and the mirror rule above covers them like every native character.
             * Since 2026-11-19 (tools/roster.py retry_cpu_hook) its jr ra is `j Roster_RetryCpu`
             * (decomp/main_executable/c_build/roster.c): this opponent pick also runs on a Retry
             * (g_FlowSubStep is 0 again) while case 0 below skips the scene load, so a roster
             * character's raw route id never reached Roster_Bind; Roster_RetryCpu puts the
             * still-bound slot id and its loaded costume back when g_RetryRequested is set.
             * Before (Heat costumes 2..5):
             * CE: jal CE_FridaCpuCostumeJump -> j 0x800449EC with a2 = other,
             * v0 = &g_PlayerCostume[0] (delay slot), t2 = &g_PlayerCharacter[0]:
             *   g_PlayerCostume[other] = 0;
             *   if (g_PlayerCharacter[other] == 19) {
             *       g_PlayerCharacter[other] = 0;
             *       g_PlayerCostume[other] = (g_PlayerCharacter[me] == 0 && g_PlayerCostume[me] >= 2)
             *                                ? g_PlayerCostume[me] ^ 1 : 2;
             *   } */
            CE_FridaCpuCostumeJump(/* a2 = other, v0 = &g_PlayerCostume[0], t2 = &g_PlayerCharacter[0] */);
        }
        g_FlowSubStep = 1;
    }

    switch (g_FlowStep /* 0x8005E7BC */) {
    case 0:
        Hud_ResetMatchState();
        Xa_Stop();
        g_XaWaitStart = 1;                               /* 0x8005F7C4; branch delay slot, both paths */
        if (g_RetryRequested != 0) {                     /* 0x8005FC92: retry, scene already loaded */
            g_FlowStep = 3;
            return;
        }
        Sfx_StopAll();
        g_FlowStep = 1;
        return;

    case 1:
        Frame_ResetGraphics();
        Match_LoadSharedArchive(0x800DDF88, 0x800DDF98);
        /* Packed player bytes: id + (costume << 5) (CE, frida_slot);
         * retail: id + (costume == 1 ? 0x20 : 0). */
        g_PackedPlayer[0] = (u8)(g_PlayerCharacter[0] + (g_PlayerCostume[0] << 5));   /* 0x8008A318 */
        g_PackedPlayer[1] = (u8)(g_PlayerCharacter[1] + (g_PlayerCostume[1] << 5));   /* 0x8008A319 */
        g_SceneParam314 = (void *)0x80155234;
        g_SceneParam310 = (void *)0x800DDF98;
        /* Retail (80096564): lbu a1, 0x8005FB56 -> stage byte = (u8)g_StageId.
         * CE (Ghidra edit): jal CE_SelectedStage. Its delay slot (80096568,
         * addiu v0 -> 0x8009F3C0) runs first and the callee keeps v0 and a0
         * (= 0); it touches only t0, t1 and a1, and returns the stage in a1:
         * (u8)g_StageId, or (*(u8 *)0x8002ED49 & 0x7F) when bit 7 of that
         * byte is set, with 13 -> 0. */
        g_SceneParam304 = (void *)0x8009F3C0;            /* stored at 8009656C, after the call */
        g_SceneStage = CE_SelectedStage();               /* 0x8008A308, sb a1 in the delay slot of the next jal */
        Scene_LoadStep(0);                               /* start the scene load */
        g_FlowStep = 2;
        /* falls into case 2 in the same call */
    case 2:
        if (Scene_LoadStep(1) == 0)                      /* poll: 0 = done */
            g_FlowStep = 3;
        return;

    case 3:
        g_MatchTimer = 0;                                /* 0x8006EE78 */
        g_MatchMusicStarted = 0;                         /* 0x8005F7C8 */
        g_UnknownE6CC = 0;
        Camera_InitMatch();
        Actor_BindData(&g_SideAnimCtrl[0x00], ((void **)g_Actors)[0]);   /* 0x80060CC8, *0x80060E30 */
        Actor_BindData(&g_SideAnimCtrl[0x98], ((void **)g_Actors)[2]);   /* 0x80060D60, *0x80060E38 */
        Actor_BindData(&g_SideAnimCtrl[0x4C], ((void **)g_Actors)[1]);   /* 0x80060D14, *0x80060E34 */
        Actor_BindData(&g_SideAnimCtrl[0xE4], ((void **)g_Actors)[3]);   /* 0x80060DAC, *0x80060E3C */
        Chart_Load(*(u8 *)g_StageObject);                /* stage object's first byte */
        g_SideAnim[0].next_clip = 0x6A; g_SideAnim[0].clip_param = 0xF8000000; g_SideAnim[0].pending_event = 0;
        g_SideAnim[1].next_clip = 0x6A; g_SideAnim[1].clip_param = 0xF8000000; g_SideAnim[1].pending_event = 0;
        Match_ResetState();
        Sound_SetMixLevel(g_StageMixLevel[g_StageId], g_StageMixLevel[g_StageId]);   /* lh g_StageId */
        LoopSfx_StartPair();
        g_RetryRequested = 0;                            /* 0x8005FC92 */
        g_ContinueCount = -1;                            /* 0x8005FC0C: countdown not started */
        g_FlowPhase   = 1;                               /* 0x8005E7B8: play (Match_Update) */
        g_FlowStep    = 0;
        g_FlowSubStep = 0;
        return;
    }
}

/* ------------------------------------------------------------------------ */
/* 800966A4  Match_Update                               Likely              */
/* Checked: raw/linked 800966A4; instructions 800966A4..800968C8.           */
/* Flow phase 1 of state 15. Runs the match state machine, then while       */
/* g_MatchMusicStarted (0x8005F7C8) is set and g_FlowStep == 8 runs the     */
/* CONTINUE countdown (g_FlowSubStep: 0 counting, 1 game over, 2 leave).    */
void Match_Update(void)
{
    s8 before;
    int k;
    u16 pressed;

    Match_UpdateFrame();                                      /* per-frame match state machine */

    if (g_MatchMusicStarted == 0 || g_FlowStep != 8)
        return;

    if (g_ContinueCount < 0) {                       /* first frame: start at 9 */
        g_ContinueCount = 9;
        g_FlowSubStep = 0;
        g_ContinueTimer = 60;                       /* frames per count */
    }
    before = g_ContinueCount;

    if (g_FlowSubStep == 0) {
        pressed = PAD_PRESSED(g_ActiveSide);             /* 0x8005FD62 + side*8 */
        if (pressed & 0x800) {                           /* Start: continue (retry the match) */
            g_RetryRequested = 1;                    /* 0x8005FC92 */
            g_FlowPhase = 2;
        } else {
            g_ContinueTimer -= g_FrameStep;
            if (g_ContinueTimer <= 0 || (pressed & 0xF0)) {   /* face buttons speed it up */
                g_ContinueCount -= 1;
                g_ContinueTimer = 60;
            }
            if (g_ContinueCount <= 0) {
                g_FlowSubStep = 1;
                g_ContinueTimer = 120;
            }
            if (before != g_ContinueCount)
                Sfx_Play(0x0E, -1, -1, -1);
        }
        Continue_DrawCountdown(g_ContinueCount);               /* "CONTINUE?" + digit (other slice) */
        for (k = 0; k < g_FrameStep; k++)
            if ((rand() & 0x3F) == 0)
                Hiro_PlayVoice(g_ActiveSide);              /* random dancer voice (other slice) */
    } else if (g_FlowSubStep == 1) {
        g_ContinueTimer -= g_FrameStep;
        if (g_ContinueTimer <= 0 || (PAD_PRESSED(g_ActiveSide) & 0x800))
            g_FlowSubStep = 2;
        Continue_DrawGameOver();                                  /* centred sprite after the countdown (other slice) */
    } else {
        g_FlowPhase = 2;                                 /* no continue */
    }
}

/* ------------------------------------------------------------------------ */
/* 800968CC  Campaign_RecordClearUnlocks                Likely              */
/* Checked: raw/linked 800968CC; instructions 800968CC..80096A54.           */
/* Called by GameFlow_FinishMatch after winning a final node (7, 12 or 16).         */
/* Save block 0x8004F650; returns nonzero if any flag was newly set.        */
int Campaign_RecordClearUnlocks(void)
{
    u8 *save = (u8 *)0x8004F650;
    int changed = 0, cleared = 0, k;
    int ch = g_PlayerCharacter[g_ActiveSide];

    if (g_SaveDanceViewFlags[ch] == 0) {                 /* 0x8004F66F + id: cleared with id */
        g_SaveDanceViewFlags[ch] = 1;
        changed = 1;
    }
    if (g_SaveRouteCleared[(s8)g_RouteIndex] == 0) {     /* 0x8004F681 + route (lb route) */
        g_SaveRouteCleared[(s8)g_RouteIndex] = 1;
        changed = 1;
    }
    if (ch == 5) {                                       /* Shorty -> unlock[2] (object 12) */
        if (g_SaveUnlockFlags[2] == 0) { g_SaveUnlockFlags[2] = 1; changed = 1; }
    } else if (ch == 10) {                               /* Capoeira -> unlock[4] (object 14) */
        if (g_SaveUnlockFlags[4] == 0) { g_SaveUnlockFlags[4] = 1; changed = 1; }
    }
    if (g_RouteNodeState[9] >= 2) {                      /* 0x8005FB81: met the node-9 secret */
        changed = 1;                                     /* set unconditionally */
        save[0x0D + (u8)Route_SecretCharacterByRoute[(s8)g_RouteIndex]] = 1;   /* 0x8004F65D + id = g_SaveUnlockFlags[id - 10] */
    }
    for (k = 0; k < 12; k++)                             /* regular characters only */
        if (g_SaveDanceViewFlags[k] != 0)
            cleared++;
    if (cleared > 5 && g_SaveUnlockFlags[1] == 0) {      /* 0x8004F668 -> object 11 */
        g_SaveUnlockFlags[1] = 1;
        changed = 1;
    }
    if (cleared > 10 && g_SaveUnlockFlags[0] == 0) {     /* 0x8004F667 -> object 6 */
        g_SaveUnlockFlags[0] = 1;
        changed = 1;
    }
    return changed;
}

/* ------------------------------------------------------------------------ */
/* 80096A58  Match_StopAudio                            Likely              */
/* Checked: raw/linked 80096A58; instructions 80096A58..80096A90.           */
/* Called by GameFlow_FinishMatch on every exit from the match.                     */
void Match_StopAudio(void)
{
    Sfx_StopAll();
    Sound_SetMixLevel(0, 0);
    Sound_CloseBanksFrom(2);
    g_UnknownE6B4 = 1;                                   /* 0x8005E6B4, Unknown; also set by the QUIT path of Pause_UpdateMenu */
}
