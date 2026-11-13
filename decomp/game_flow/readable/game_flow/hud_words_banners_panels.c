/*
 * hud_words_banners_panels.c -- Game Flow overlay (BUST2.BIN entry 4, RAM
 * 0x8008F6C0), 80091F40..80094247: fly-out of the pop-up word letters (the
 * rest of the pop-up system is in hud_lamp_meter_and_popups.c), result
 * banners, STAGE / CONTINUE? text, name labels, score panels, HUD reset and
 * the per-frame HUD draw.
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: register-level details (delay slots,
 * 16-bit truncations written as (s16) casts) are summarised. Each function
 * names the raw file and the instruction ranges it was checked against:
 *   decomp/game_flow/raw/linked/<ADDR>_<Name>.c
 *
 * Retail code except 80093E18..80093E28 (CE Frida HUD label hook, see
 * Hud_DrawNameLabel).
 *
 * Types: bag2_game_flow_types.h (HudPopup, PopupGlyph, PopupGlyphDef,
 * LampMeter, ScorePanelFx, AttackStockAnim, ScoreCounter, ButtonPopup,
 * MatchSide). TimSprite is in decomp/character_select/readable/
 * bag2_select_types.h; POLY_FT4, SPRT, DR_TPAGE and the PsyQ / exe
 * prototypes are as in bag2_select_externals.h (not included: its g_* macros
 * predate game_flow_globals.h).
 *
 * Global aliases: g_LampMeter (0x8009EE80) covers several separately named
 * BSS bytes in game_flow_globals.h. This file uses the struct fields:
 *   g_LampMeter.col[k].count = g_HudIndicator[k*0x4C] (0x8009EEC8 + k*0x4C)
 *   g_LampMeter.matched      = g_HudFlag_EF68        (0x8009EF68)
 *   g_LampMeter.finale       = g_HudHandlerIndex     (0x8009EF69)
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"

/* NOTATION (inline in the original): PsyQ AddPrim on an ordering-table word. */
/* g_OrderingTableTop (0x8006EE74) points at a 4-word table; slot n = +n*4. */

/* Game Flow data (labels in annotations.json) */
extern const u8  *HudWord_LetterDelays[6];   /* 8009EABC -> HudWord_Delays_A/B/C (8009EAA4/8009EAAC/8009EAB4) */
extern PopupGlyphDef JitterWord_Glyphs[9];   /* 8009EAD4 */
extern s8         JitterWord_XAdjust[12];    /* 8009EB0C {0,0,0,-3,0,16,-3,0,0,...} */
extern void     (*LampMeter_Handlers[2])(void); /* 8009EB18 {LampMeter_Update, LampMeter_UpdateMatchFinale} */
extern PopupGlyphDef NameLabel_Records[2][18]; /* 8009EB20 [costume][character] */
extern u16        NameLabel_AnchorX[2];      /* 8009EBF8 {48, 464} */
extern u8         NameLabel_ClutRowByMode[4];/* 8009EBFC {5, 12, 7, 0} */
extern char       Str_STAGE[];               /* 8008F75C "STAGE " */
extern char       Str_10[];                  /* 8008F764 "10" */
extern char       Str_CONTINUE[];            /* 8008F768 "CONTINUE?" */

/* In hud_lamp_meter_and_popups.c */
void HudPopup_DrawGlyph(PopupGlyphDef *def, u8 type, PopupGlyph *g, u8 miss, s16 jitter, u8 index);
void HudPopup_ResetSide(HudPopupSide *s);
void HudPopup_UpdateSide(u8 side, u8 level);
void LampMeter_Init(void);

/* NOTATION (inline in the original): every banner/label below allocates a
 * 7-word packet = DR_TPAGE (8 bytes, SetDrawTPage at 8004AF6C writes a 1-word
 * E1 tpage packet) followed by a SPRT, fills the SPRT with grey 0x80, sets the
 * tpage packet (dfe=1, dtd=1), then links the SPRT and after it the mode packet
 * at the head of *ot (so the tpage packet runs first). Not a function in the
 * original: each caller has its own inline copy. */
static void hud_sprite(s16 x, s16 y, u8 u, u8 v, u16 clut, s16 w, s16 h, u16 tpage, u32 *ot)
{
    DR_TPAGE *mode = (DR_TPAGE *)g_PrimNext;
    SPRT    *s    = (SPRT *)((u32 *)g_PrimNext + 2);
    g_PrimNext = (u32 *)g_PrimNext + 7;
    SetSprt(s);
    s->r0 = 0x80; s->g0 = 0x80; s->b0 = 0x80;
    s->x0 = x;    s->y0 = y;
    s->u0 = u;    s->v0 = v;
    s->clut = clut;
    s->w = w;     s->h = h;
    SetDrawTPage(mode, 1, 1, tpage);
    OT_LINK(ot, s);
    OT_LINK(ot, mode);
}

/* ------------------------------------------------------------------------ */
/* 80091F40  HudPopup_InitGlyphs                        Likely              */
/* Checked: raw/linked 80091F40; instructions 80091F40-80092094.            */
/* Called from HudPopup_UpdateSide state 3 (words 3..5 only).               */
void HudPopup_InitGlyphs(PopupGlyphDef *glyphs /* unused */, u8 count, HudPopup *word)
{
    int i;
    PopupGlyph *l = word->glyph;

    word->step_time = 0x10;                 /* stored in the delay slot before the count test */
    for (i = 0; i < count; i++, l++) {
        l->rot_x = 0; l->rot_y = 0; l->rot_z = 0;
        l->x = l->home_x;
        l->y = l->home_y;
        l->spin_x = rand() % 64 + 64;
        l->spin_y = rand() % 64 + 64;
        l->spin_z = rand() % 64 + 64;
        l->scale  = 0x1000;
        l->timer  = 0;
        l->duration = HudWord_LetterDelays[word->type][i];
        if (l->duration == 0) {
            /* No delay: state 1 at once with duration = hold_time. On the
             * only path seen (HudPopup_DrawGlyphs clears hold_time when it
             * moves the word to state 3) hold_time is 0 here, so such a
             * letter is drawn once at home and enters state 2 on the next
             * update without swinging; state 2 then starts at the midpoint
             * (see HudPopup_UpdateGlyphs), a jump of d in one update (not
             * checked on screen). Zero delays occur
             * in the tables used here: B (type 3) 00 0C 18 0C 00, C (types
             * 4-5) 00 08 10 18 18 10 08 00 (8009EAAC/8009EAB4). */
            l->timer    = 0;
            l->state    = 1;
            l->duration = word->hold_time;
        } else {
            l->state = 0;                    /* wait `duration` frames first */
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 80092098  HudPopup_UpdateGlyphs                      Likely              */
/* Checked: raw/linked 80092098; instructions 80092098-80092520 (state      */
/* dispatch 800921A4-800921D8, target maths 8009210C-800921A0 with the      */
/* halving sll 15 / sra 16 at 8009215C and 8009219C, state 3                */
/* 80092478-800924BC).                                                      */
void HudPopup_UpdateGlyphs(PopupGlyphDef *glyphs, u8 count, HudPopup *word, u8 *done_code)
{
    int i;
    s16 finished = 0;                       /* letters already in state 3 */
    PopupGlyph *l = word->glyph;
    PopupGlyphDef *g = glyphs;

    word->jitter_tick += g_FrameStep;
    for (i = 0; i < count; i++, l++, g++) {
        s8  type = word->type;
        /* Target = lamp column type-3: x 0xEF + 16*(type-3), y 3 px above the
         * row of the lamp that column will light next (count%3+1). The read
         * is 0x8009EDE4 + type*0x4C (folded base), i.e. col[type-3].count;
         * only words 3..5 reach this function.
         * dx/dy are HALF the distance home -> target ((v << 15) >> 16):
         * state 1 ends at home + d, state 2 ends at home + 2d = the target. */
        s16 dx = (s16)((((type - 3) * 16) | 7) - (l->home_x - 0xE8)) >> 1;
        u8  cnt = g_LampMeter.col[type - 3].count;
        s16 dy = (s16)((0xDB - l->home_y) - ((cnt % 3 + 1) * 7 + 3)) >> 1;

        switch (l->state) {
        case 0:   /* waiting: drawn like a still word (with jitter) */
            HudPopup_DrawGlyph(g, word->type, l, word->miss, word->jitter_tick, i & 0xFF);
            l->timer += g_FrameStep;
            goto step_done;

        case 1: { /* swing to the midpoint and grow to 2.5x (quarter sine over 16 frames) */
            s16 sn = g_SinTable[(l->timer & 0x3F) * 0x40];
            l->x = (s16)((l->home_x * 0x1000 + sn * dx) >> 12);
            l->y = (s16)((l->home_y * 0x1000 + sn * dy) >> 12);
            l->rot_y += l->spin_y * g_FrameStep;
            l->scale  = (s16)((sn * 3) >> 1) + 0x1000;
            l->rot_x += l->spin_x * g_FrameStep;
            l->rot_z += l->spin_z * g_FrameStep;
            HudPopup_DrawSpinningGlyph(l, g, (u32 *)g_OrderingTableTop, word->miss);
            l->timer += g_FrameStep;
        step_done:
            if (l->timer >= l->duration) {
                l->timer    = 0;
                l->duration = word->step_time;  /* 0x10 from HudPopup_InitGlyphs */
                l->state++;
            }
            break;
        }

        case 2: { /* fly on to the target while shrinking from 2.5x to 0 */
            s16 a  = (s16)(l->timer << 6);                      /* (timer << 22) >> 16 */
            s16 cq = g_SinTable[(a & 0xFC0) + 0x400];           /* cosine */
            l->x = (s16)((l->home_x * 0x1000 + dx * 0x2000 - cq * dx) >> 12);
            l->y = (s16)((l->home_y * 0x1000 + dy * 0x2000 - cq * dy) >> 12);
            l->rot_x += l->spin_x * g_FrameStep;
            l->rot_y += l->spin_y * g_FrameStep;
            l->scale  = (s16)((g_SinTable[(a + 0x400) & 0xFFF] * 5) >> 1);
            l->rot_z += l->spin_z * g_FrameStep;
            HudPopup_DrawSpinningGlyph(l, g, (u32 *)g_OrderingTableTop, word->miss);
            l->timer += g_FrameStep;
            if (l->timer >= l->duration) {   /* duration unchanged */
                l->timer = 0;
                l->state++;
            }
            break;
        }

        case 3:   /* finished: when every letter is here, report and free the word */
            finished = (s16)(finished + 1);
            if (finished >= count) {
                /* = g_WordDoneCode[side]; LampMeter_Update adds a lamp for 6..8 */
                *done_code = (u8)((type + 3) * (g_LampMeter.matched ^ 1));
                word->state = 0;
            }
            break;
        }
    }
    if (word->jitter_tick > 2)
        word->jitter_tick = 0;
}

/* ------------------------------------------------------------------------ */
/* 80092524  HudPopup_DrawSpinningGlyph                 Likely              */
/* Checked: raw/linked 80092524; instructions 80092524-80092814.            */
void HudPopup_DrawSpinningGlyph(PopupGlyph *letter, PopupGlyphDef *glyph, u32 *ot, u8 alt_clut)
{
    u32 m[8];                                   /* MATRIX copied from g_IdentityMatrix */
    s32 c0[3], c1[3], c2[3], c3[3];             /* VECTOR corners (pad words unused) */
    s32 hw, hh;
    POLY_FT4 *p;
    int k;

    for (k = 0; k < 8; k++) m[k] = g_IdentityMatrix[k];
    RotMatrix((void *)letter, m);               /* rot_x/y/z/pad_06 read as an SVECTOR */
    SetRotMatrix(m);
    hw = (s32)(glyph->w * letter->scale) >> 13; /* half size: scale 0x1000 -> w/2 */
    hh = (s32)(glyph->h * letter->scale) >> 13;
    c0[0] = -hw; c0[1] = -hh; c0[2] = 0;
    c1[0] =  hw; c1[1] = -hh; c1[2] = 0;
    c2[0] = -hw; c2[1] =  hh; c2[2] = 0;
    c3[0] =  hw; c3[1] =  hh; c3[2] = 0;
    ApplyRotMatrixLV(c0, c0);
    ApplyRotMatrixLV(c1, c1);
    ApplyRotMatrixLV(c2, c2);
    ApplyRotMatrixLV(c3, c3);

    p = (POLY_FT4 *)g_PrimNext;
    SetPolyFT4(p);
    p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80;
    if (alt_clut == 0)                          /* callers pass HudPopup.miss */
        p->clut = g_HudSprites[2].clut + glyph->clut_row * 0x40;   /* 0x80056040 */
    else
        p->clut = g_HudSprites[2].clut + 0x140;                    /* CLUT row 5 */
    p->tpage = g_HudSprites[2].tpage;                              /* 0x80056042 */
    /* glyph u/v are used as absolute here (HudPopup_DrawGlyph adds
     * g_HudSprites[2].u/.v to them) */
    p->u0 = p->u2 = glyph->u;             p->v0 = p->v1 = glyph->v;
    p->u1 = p->u3 = glyph->u + glyph->w;  p->v2 = p->v3 = glyph->v + glyph->h;
    p->x0 = letter->x + (s16)c0[0];  p->x1 = letter->x + (s16)c1[0];
    p->x2 = letter->x + (s16)c2[0];  p->x3 = letter->x + (s16)c3[0];
    p->y0 = letter->y + (s16)c0[1];  p->y1 = letter->y + (s16)c1[1];
    p->y2 = letter->y + (s16)c2[1];  p->y3 = letter->y + (s16)c3[1];
    OT_LINK(ot, p);
    g_PrimNext = (u32 *)g_PrimNext + 10;
}

/* ------------------------------------------------------------------------ */
/* 80092818  Hud_DrawJitterWord                         Likely              */
/* Checked: raw/linked 80092818; instructions 80092818-80092A0C (rand order */
/* 80092868/800928B8/800928E8, u/v masked to 8 bits 80092950/80092958).     */
void Hud_DrawJitterWord(void)
{
    int i;
    s16 pen = 0;                                /* running x */
    for (i = 0; i < 9; i++) {
        PopupGlyphDef *g = &JitterWord_Glyphs[i];
        s8  adj = JitterWord_XAdjust[i];
        s16 x = (s16)(adj + pen + 0x86 + rand() % 5);
        s16 y = (s16)(rand() % 5 + 0x66);
        s16 scale = (s16)((rand() % 16) * 0x40 + 0xE00);    /* 0.875 .. 1.11 */
        PolyFT4_DrawScaledCentered_Exe(0x80, 0x80, 0x80, x, y,
            (u8)(g_HudSprites[2].u + g->u), (u8)(g_HudSprites[2].v + g->v),
            g_HudSprites[2].clut + g->clut_row * 0x40,
            g->w, g->h, g_HudSprites[2].tpage, scale, 0,
            OT_TOP_SLOT(1));
        pen = (s16)(pen + g->w + adj);
    }
}

/* ------------------------------------------------------------------------ */
/* 80092A10  Hud_DrawReady                              Confirmed           */
/* Checked: raw/linked 80092A10; instructions 80092A10-80092B24.            */
void Hud_DrawReady(void)  /* "Ready": VRAM dump 2026-11-12 */
{
    TimSprite *t = &g_HudSprites[2];                       /* 0x8005602C */
    hud_sprite(0x9D, 0x67, t->u, (u8)(t->v - 0x43), t->clut + 0x340 /* row 13 */,
               0xC5, 0x22, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80092B28  Hud_DrawGo                                 Confirmed           */
/* Checked: raw/linked 80092B28; instructions 80092B28-80092C40.            */
void Hud_DrawGo(void)     /* "Go!": VRAM dump 2026-11-12 */
{
    TimSprite *t = &g_HudSprites[2];
    hud_sprite(0xCB, 0x68, (u8)(t->u + 0x5C), (u8)(t->v - 0x68), t->clut + 0x340 /* row 13 */,
               0x69, 0x20, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80092C44  Hud_DrawStageNumber                        Confirmed           */
/* Checked: raw/linked 80092C44; instructions 80092C44-80092D84.            */
void Hud_DrawStageNumber(u8 stage)
{
    char num[3];
    s16 w_label, w10, wnum;

    /* Font_DrawText's return value (the drawn width) is used here although
     * the shared prototype declares it void. */
    w_label = Font_DrawText(0x80, 0x80, 0x80, 0x38, 0x18, 8, 0, 1, Str_STAGE);
    if (stage < 10) {
        num[0] = stage + '0';
        num[1] = 0;
    } else {
        num[0] = stage / 10 + '0';
        num[1] = stage % 10 + '0';
        num[2] = 0;
    }
    w10  = Font_TextWidth(Str_10, 1);            /* "10": number is centred in a 2-digit box */
    wnum = Font_TextWidth(num, 1);
    Font_DrawNumber(0x80, 0x80, 0x80,            /* (r,g,b,x,y,palette,semi,font,value) */
                    (s16)((s16)(w_label + 0x38) + (w10 - wnum) / 2), 0x18, 8, 0, 1, stage);
}

/* ------------------------------------------------------------------------ */
/* 80092D88  Continue_DrawCountdown                     Confirmed           */
/* Checked: raw/linked 80092D88; instructions 80092D88-80092E74.            */
void Continue_DrawCountdown(s8 count)
{
    char digit[2];
    int w;

    w = Font_TextWidth(Str_CONTINUE, 1);
    Font_DrawText(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x6C, 9, 0, 1, Str_CONTINUE);
    digit[0] = count + '0';
    digit[1] = 0;
    w = Font_TextWidth(digit, 1);
    Font_DrawNumber(0x80, 0x80, 0x80, (s16)((0x200 - w) / 2), 0x7A, 9, 0, 1, count);
}

/* ------------------------------------------------------------------------ */
/* 80092E78  Continue_DrawGameOver                      Likely              */
/* Checked: raw/linked 80092E78; instructions 80092E78-80092FB4.            */
void Continue_DrawGameOver(void)
{
    TimSprite *t = &g_HudSprites[7];                       /* 0x8005611C, whole image */
    hud_sprite((s16)((0x200 - (u16)t->w) / 2), (s16)((0xF0 - (u16)t->h) / 2),
               t->u, t->v, t->clut, t->w, t->h, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* CE 2026-11-05: the five Result_Draw* constructors below are the retail     */
/* logic. In CE builds their ranges hold the packet-identical table version  */
/* in decomp/timing_display/timing_display.c (banner(), banners[]); each     */
/* native entry is `j banner; li a0,first|count<<4`. Verified against these   */
/* retail bytes by test_result_banners_match_retail_packets.                 */
/* ------------------------------------------------------------------------ */
/* 80092FB8  Result_DrawLose1P                          Likely              */
/* Checked: raw/linked 80092FB8; instructions 80092FB8-800931DC.            */
void Result_DrawLose1P(void)
{
    TimSprite *t = &g_HudSprites[2];
    /* first word: same glyph rectangle as Result_DrawWin1P, CLUT row 11 */
    hud_sprite(0x83, 0x67, t->u, (u8)(t->v - 0x21), t->clut + 0x2C0,
               0x6B, 0x21, t->tpage, OT_TOP_SLOT(1));
    hud_sprite(0xF5, 0x6B, (u8)(t->u + 0x74), (u8)(t->v - 0x1C), t->clut + 0x2C0,
               0x87, 0x1A, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 800931E0  Result_DrawWin1P                           Likely              */
/* Checked: raw/linked 800931E0; instructions 800931E0-80093400.            */
void Result_DrawWin1P(void)
{
    TimSprite *t = &g_HudSprites[2];
    hud_sprite(0x99, 0x67, t->u, (u8)(t->v - 0x21), t->clut + 0x280 /* row 10 */,
               0x6B, 0x21, t->tpage, OT_TOP_SLOT(1));
    /* "win" word: same rectangle as in Result_DrawP1Wins / P2Wins */
    hud_sprite(0x10B, 0x6A, t->u, (u8)(t->v - 0x68), t->clut + 0x280,
               0x5C, 0x1B, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80093404  Result_DrawP1Wins                          Likely              */
/* Checked: raw/linked 80093404; instructions 80093404-8009361C.            */
void Result_DrawP1Wins(void)
{
    TimSprite *t8 = &g_HudSprites[8];                      /* 0x8005614C */
    TimSprite *t  = &g_HudSprites[2];
    hud_sprite(0x59, 0x66, t8->u, t8->v, t8->clut, 0xEB, 0x24, t8->tpage, OT_TOP_SLOT(1));
    hud_sprite(0x14B, 0x6A, t->u, (u8)(t->v - 0x68), t->clut + 0x280,
               0x5C, 0x1B, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80093620  Result_DrawP2Wins                          Likely              */
/* Checked: raw/linked 80093620; instructions 80093620-8009383C.            */
void Result_DrawP2Wins(void)
{
    TimSprite *t8 = &g_HudSprites[8];
    TimSprite *t  = &g_HudSprites[2];
    hud_sprite(0x5C, 0x67, t8->u, (u8)(t8->v + 0x24), t8->clut, 0xE5, 0x21, t8->tpage,
               OT_TOP_SLOT(1));
    hud_sprite(0x148, 0x6A, t->u, (u8)(t->v - 0x68), t->clut + 0x280,
               0x5C, 0x1B, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80093840  Result_DrawDraw                            Likely              */
/* Checked: raw/linked 80093840; instructions 80093840-80093950.            */
void Result_DrawDraw(void)
{
    TimSprite *t = &g_HudSprites[2];
    hud_sprite(0xAE, 0x68, t->u, (u8)(t->v + 0x70), t->clut /* row 0 */,
               0xA4, 0x1F, t->tpage, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 80093954  Hud_ResetMatchState                        Likely              */
/* Checked: raw/linked 80093954; instructions 80093954-80093AD0 (stores     */
/* 80093984 sh, 800939CC-80093A54, ButtonPopup store 80093A8C).             */
void Hud_ResetMatchState(void)
{
    int side;
    g_ResultBannerTimer = 0;                               /* sh at 80093984 */
    for (side = 0; side < 2; side++) {
        ScorePanelFx    *fx = &g_ScorePanelFx[side];
        AttackStockAnim *sa = &g_AttackStockAnim[side];
        ScoreCounter    *sc = &g_ScoreCounter[side];

        fx->out_left.r  = 0; fx->out_left.g  = 0; fx->out_left.b  = 0;
        fx->out_right.r = 0; fx->out_right.g = 0; fx->out_right.b = 0;
        fx->cur_right.r = 0; fx->cur_right.g = 0; fx->cur_right.b = 0x7F;
        fx->cur_left.r  = 0; fx->cur_left.g  = 0; fx->cur_left.b  = 0x7F;
        fx->effect = 0;                                    /* 0x8009EE22 + side*0x14 */
        fx->timer  = 0;
        sa->shown = 2; sa->frame = 0; sa->lose_step = 0;
        sa->u = 0; sa->palette = 0; sa->idle_timer = 0; sa->lose_timer = 0;
        sc->shown = 0; sc->last_target = 0; sc->step = 0;
        *(s16 *)&sc->unk_0C = 0;                           /* halfword store (sh at 80093A54) */
        HudPopup_ResetSide(&g_HudPopups[side]);            /* 0x8009EF70 + side*0x226 */
        g_ButtonPopup[side].active = 0;                    /* 0x8009EE75 + side*6 */
    }
    LampMeter_Init();
}

/* ------------------------------------------------------------------------ */
/* 80093AD4  Hud_DrawMatchOverlay                       Likely              */
/* Checked: raw/linked 80093AD4; instructions 80093AD4-80093C9C.            */
void Hud_DrawMatchOverlay(void)
{
    if (g_GameType == 3) {                 /* one-player branch (CE Debug Practice uses it) */
        HudPopup_UpdateSide(g_ActiveSide, (u8)g_MatchSide[g_ActiveSide].streak); /* low byte */
        Hud_DrawButtonPopup(g_ActiveSide);
        return;
    }
    if (g_FlowStep < 6)
        Hud_DrawBothSides();
    if ((u32)(g_FlowStep - 4) >= 2)      /* only phases 4 and 5 show the result */
        return;
    if (g_FlowStep == 5) {
        g_ResultBannerTimer += g_FrameStep;
        if (g_ResultBannerTimer >= 0x8C) { /* banner hidden after 140 frames of phase 5 */
            g_ResultBannerTimer = 0x8C;
            return;
        }
    }
    if (g_GameType == 2) {                 /* VS */
        switch (g_MatchWinner) {
        case 1: Result_DrawP1Wins(); break;
        case 2: Result_DrawP2Wins(); break;
        case 3: Result_DrawDraw();   break;
        }
    } else {
        u8 w = g_MatchWinner;
        if (w == 0) return;
        if (w < 3) {
            if (w == g_ActiveSide + 1) Result_DrawWin1P();
            else                       Result_DrawLose1P();
        } else if (w == 3) {
            Result_DrawDraw();
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 80093CA0  Hud_DrawBothSides                          Likely              */
/* Checked: raw/linked 80093CA0; instructions 80093CA0-80093D84.            */
void Hud_DrawBothSides(void)
{
    Hud_DrawNameLabel(0);
    Hud_DrawNameLabel(1);
    Hud_DrawScore(0xA2,  0xD5, g_Score[0], &g_ScoreCounter[0], 0);
    Hud_DrawScore(0x1A7, 0xD5, g_Score[1], &g_ScoreCounter[1], 1);
    Hud_DrawScorePanelP1();
    Hud_DrawScorePanelP2();
    Hud_DrawAttackStockP1();
    Hud_DrawAttackStockP2();
    HudPopup_UpdateSide(0, (u8)g_MatchSide[0].streak);    /* lbu 0x8005FC2E */
    HudPopup_UpdateSide(1, (u8)g_MatchSide[1].streak);    /* lbu 0x8005FC60 */
    LampMeter_Handlers[g_LampMeter.finale]();              /* 8009EB18[0x8009EF69] */
    Hud_DrawButtonPopup(0);
    Hud_DrawButtonPopup(1);
}

/* ------------------------------------------------------------------------ */
/* 80093D88  Hud_DrawNameLabel                          Confirmed           */
/* Checked: raw/linked 80093D88; instructions 80093D88-80093FA0; retail     */
/* bytes at 80093E18-80093E28 (Game_Flow_retail.bin via gf_ce_sites.txt).   */
/* CE: 80093E18 is `jal CE_HudLabelOffset` (0x8004A9F8, hud_label, patches/ */
/* experimental/frida/frida_slot_bin.patch) replacing the inline            */
/* costume*108; for costume >= 2 the helper also discards the id*6 term, so */
/* the record is exactly the Frida label at 0x8004AA34 {56,168,68,7,slot 1} */
/* (8004AA18-8004AA30; notes/FRIDA_PORT_RESEARCH.md).                       */
void Hud_DrawNameLabel(u8 side)
{
    u8 *dancer = *(u8 **)(g_Actors + side * 8);           /* 0x80060E30 + side*8 */
    u8  id      = dancer[4];
    u8  costume = dancer[6];
    PopupGlyphDef *rec;
    TimSprite *slot;
    DR_TPAGE *mode = (DR_TPAGE *)g_PrimNext;
    SPRT    *s    = (SPRT *)((u32 *)g_PrimNext + 2);
    g_PrimNext = (u32 *)g_PrimNext + 7;

    /* retail: rec = &NameLabel_Records[costume][id]  (0x8009EB20 + costume*108 + id*6)
     * CE:     costume < 2 -> same; else rec = (PopupGlyphDef *)0x8004AA34 */
    rec  = &NameLabel_Records[costume][id];
    slot = &((TimSprite **)g_CharTexSlots)[side * 19 + id][rec->clut_row];  /* 0x30-byte slots */

    SetSprt(s);
    s->r0 = 0x80; s->g0 = 0x80; s->b0 = 0x80;
    s->x0 = (s16)(NameLabel_AnchorX[side] - rec->w * side); /* P2 label right-aligned at 464 */
    s->y0 = 0xC6;
    s->u0 = slot->u + rec->u;
    s->v0 = slot->v + rec->v;
    s->clut = g_HudSprites[1].clut                          /* 0x80056010 */
            + NameLabel_ClutRowByMode[(u8)g_PlayerCommandMode[side]] * 0x40;
    s->w = rec->w;
    s->h = rec->h;
    SetDrawTPage(mode, 1, 1, slot->tpage);
    OT_LINK(OT_TOP_SLOT(0), s);
    OT_LINK(OT_TOP_SLOT(0), mode);
}

/* ------------------------------------------------------------------------ */
/* 80093FA4  Hud_DrawScorePanelP1                       Likely              */
/* Checked: raw/linked 80093FA4; instructions 80093FA4-800940F8.            */
void Hud_DrawScorePanelP1(void)
{
    ScorePanelFx *fx = &g_ScorePanelFx[0];                 /* 0x8009EE10 */
    s16 sx = 0, sy = 0;
    if (fx->effect == 2) {                                 /* shake, decaying over 0x60 frames */
        int amp = 0x60 - fx->timer;
        int a   = (fx->timer & 7) * 0x200;                 /* 8 steps per turn */
        sx = (s16)(((amp >> 3) * g_SinTable[a]) >> 12);
        sy = (s16)(((amp >> 4) * g_SinTable[a + 0x400]) >> 12);
    }
    Hud_UpdateScorePanelColors(0, &fx->out_left, &fx->out_right);   /* updates colours, effect timer */
    PolyGT4_DrawGradientRect(*(u32 *)&fx->out_left, *(u32 *)&fx->out_right,
                 *(u32 *)&fx->out_left, *(u32 *)&fx->out_right,
                 (s16)(0x12 - sx), (s16)(0xCA - sy),
                 g_HudSprites[0].u, (u8)(g_HudSprites[0].v - 0x68),
                 g_HudSprites[4].clut + 0x40, 200, 0x14, g_HudSprites[0].tpage,
                 0, OT_TOP_SLOT(1));
}

/* ------------------------------------------------------------------------ */
/* 800940FC  Hud_DrawScorePanelP2                       Likely              */
/* Checked: raw/linked 800940FC; instructions 800940FC-80094248.            */
void Hud_DrawScorePanelP2(void)
{
    ScorePanelFx *fx = &g_ScorePanelFx[1];                 /* 0x8009EE24 */
    s16 sx = 0, sy = 0;
    if (fx->effect == 2) {
        int amp = 0x60 - fx->timer;
        int a   = (fx->timer & 7) * 0x200;
        sx = (s16)(((amp >> 3) * g_SinTable[a]) >> 12);
        sy = (s16)(((amp >> 4) * g_SinTable[a + 0x400]) >> 12);
    }
    Hud_UpdateScorePanelColors(1, &fx->out_left, &fx->out_right);
    PolyGT4_DrawGradientRectMirrored(*(u32 *)&fx->out_left, *(u32 *)&fx->out_right,
                 *(u32 *)&fx->out_left, *(u32 *)&fx->out_right,
                 (s16)(sx + 0x126), (s16)(sy + 0xCA),      /* shake added, not subtracted */
                 g_HudSprites[0].u, (u8)(g_HudSprites[0].v - 0x68),
                 g_HudSprites[4].clut + 0x40, 200, 0x14, g_HudSprites[0].tpage,
                 0, OT_TOP_SLOT(1));
}
