/*
 * hud_lamp_meter_and_popups.c -- Game Flow 8008F864..80091F3F: the centre
 * "lamp meter" (3 columns x up to 3 lamps between the two players' HUDs) and
 * the per-side judgement word pop-ups (letter glyphs + "MISS" text). The
 * letter fly-out of words 3..5 (HudPopup_InitGlyphs/UpdateGlyphs) is in
 * hud_words_banners_panels.c.
 * Component: Game Flow (BUST2.BIN entry 4, RAM 0x8008F6C0). All retail code:
 * no CE patch site lies in this range.
 *
 * MANUALLY MAINTAINED readable representation. NOT compilable source and not
 * guaranteed behaviour-equivalent: delay slots, register widths and the exact
 * order of independent stores are summarised. Each function names the raw
 * file (decomp/game_flow/raw/linked/<ADDR>_<Name>.c) and the instruction
 * ranges it was checked against.
 *
 * Types: bag2_game_flow_types.h (LampMeter, MeterColumn, MeterLamp, HudPopup,
 * HudPopupSide, PopupGlyph, PopupGlyphDef, MatchSide). TimSprite is in
 * decomp/character_select/readable/bag2_select_types.h; POLY_FT4 and the
 * PsyQ / exe prototypes are as in bag2_select_externals.h (not included: its
 * g_* macros predate game_flow_globals.h).
 *
 * Global aliases: g_LampMeter (0x8009EE80) covers several separately named
 * BSS bytes in game_flow_globals.h. This file uses the struct fields:
 *   g_LampMeter.col[0].count = g_HudIndicator[0]   (0x8009EEC8, stride 0x4C)
 *   g_LampMeter.event[side]  = g_WordDoneCode[side] (0x8009EF64)
 *   g_LampMeter.matched      = g_HudFlag_EF68       (0x8009EF68)
 *   g_LampMeter.finale       = g_HudHandlerIndex    (0x8009EF69)
 */
#include "../bag2_game_flow_types.h"
#include "../game_flow_globals.h"
#include "../bag2_game_flow_externals.h"

/* NOTATION (inline in the original): PsyQ AddPrim on an ordering-table word. */

/* ---- Overlay data used here (labels in annotations.json) ---- */
extern s8   LampFlyoffDir[8];                   /* 8009E920 {1,-1,1, -1,1,-1} + 2 pad; stored in MeterLamp.dir, read as u8 */
extern u8   LampFinaleDelay[2][3][3];           /* 8009E928 two 3x3 permutations of 1..9 */
extern u8   PopupGlyphCount[6];                 /* 8009E93C {6,6,6,5,8,8} */
extern PopupGlyphDef *PopupGlyphTables[6];      /* 8009EA30 -> PopupGlyphDefs 8009E944.. per word type */
extern s16  PopupWordWidth[6];                  /* 8009EA48 {99,100,100,114,199,219} */
extern s8  *PopupSpacing[6];                    /* 8009EA74 */
extern s8   PopupSpacingSum[6];                 /* 8009EA8C {0,0,0,-4,-19,-32} */
extern u8   PopupNextState[6];                  /* 8009EA94 {0,0,0,3,3,3} */
extern void (*PopupJitterFns[2])(PopupGlyph *g, u8 type, u8 index);  /* 8009EA9C {HudPopup_JitterGlyph, HudPopup_JitterNone} */
extern void (*LampMeter_Handlers[2])(void);     /* 8009EB18 {LampMeter_Update, LampMeter_UpdateMatchFinale}, index g_LampMeter.finale */

/* ---- In hud_words_banners_panels.c ---- */
void HudPopup_InitGlyphs(PopupGlyphDef *glyphs, u8 count, HudPopup *word);
void HudPopup_UpdateGlyphs(PopupGlyphDef *glyphs, u8 count, HudPopup *word, u8 *done_code);

/* NOTATION (inline in the original): the 15x6 lamp sprite used by the meter.
 * UV from g_HudSprites[0] (u-16, v-8, computed once per call), CLUT from
 * g_HudSprites[1].clut + (column+1)*0x40, tpage g_HudSprites[0].tpage, white, no blend. */
#define DRAW_LAMP(x, y, u, v, column, scale, angle)                               \
    PolyFT4_DrawRotScaledCentered(0x80, 0x80, 0x80, (x), (y), (u), (v),           \
        (u16)(g_HudSprites[1].clut + ((column) + 1) * 0x40), 15, 6, g_HudSprites[0].tpage,\
        (scale), (angle), (u32 *)g_OrderingTableTop)

/* MeterLamp.dir quirk (lbu 0xb at 8008FE3C/8008FE7C and in finale state 4): dir is 1 or 0xFF and is read
 * UNSIGNED everywhere. For the spin angle (& 0xFFF) 0xFF behaves like -1 only
 * modulo 4096 (it adds 255*step*32). For the x drift the s16 product
 * (i+1)*0xFF*8 (fly-off) or (k+1)*0xFF*16 (finale) is a large POSITIVE value
 * (2040..12240), so a "dir = -1" lamp drifts far to the right instead of a few
 * pixels left. Kept as in the code. */

#define LAMP_X(column)  ((s16)((column) * 16 + 0xEF))
#define LAMP_Y(row)     ((s16)(0xDB - (row) * 7))

/* ------------------------------------------------------------------------ */
/* 8008F864  LampMeter_Init                             Likely              */
/* Checked: raw/linked 8008F864; instructions 8008F864..8008FA38 (rand()%3 is
 * signed, inner lamp loop counter reset per column at 8008F9C0). */
void LampMeter_Init(void)
{
    int c, i, pick;
    MeterColumn *col;

    memset(&g_LampMeter, 0, 0xEE);              /* 0x8009EE80..0x8009EF6D */
    g_LampMatchPlayers = 0;
    g_LampMatchLatched = 0;

    if (g_GameType == 3) {                      /* meter disabled: no events are fed in this mode */
        g_LampMeter.matched = 1;
        g_LampMeter.finale = 1;                 /* LampMeter_UpdateMatchFinale with state 0 = nothing */
        g_LampMeter.finale_state = 0;
        return;
    }

    for (c = 0; c < 3; c++) {                   /* random starting count 1..3 per column */
        u8 n = (u8)(rand() % 3 + 1);
        g_LampMeter.col[c].shown = n;
        g_LampMeter.col[c].count = n;
    }
    g_LampMeter.finale_state = 1;
    g_LampMeter.event[1] = 0;  g_LampMeter.event[0] = 0;
    g_LampMeter.match_by[1] = 0; g_LampMeter.match_by[0] = 0;
    g_LampMeter.matched = 0;
    g_LampMeter.finale = 0;
    g_LampMeter.pulse_count = 0;
    g_LampMeter.pulse_limit = 5;

    /* Never start with all three equal: only columns 1 and 2 are compared,
     * and one of them (random) is moved to the next count. */
    if (g_LampMeter.col[1].count == g_LampMeter.col[2].count) {
        pick = rand() % 2 + 1;
        col = &g_LampMeter.col[pick];
        col->count = col->count % 3 + 1;
        col->shown = col->count;
    }

    for (c = 0; c < 3; c++) {                   /* starting lamps are already lit */
        col = &g_LampMeter.col[c];
        col->pending = 0;
        col->flyoff_active = 0;
        for (i = 0; i < col->shown; i++)
            col->lit[i].state = 6;
    }
}

/* ------------------------------------------------------------------------ */
/* 8008FA3C  LampMeter_Update                           Likely              */
/* Checked: raw/linked 8008FA3C; instructions 8008FA3C..80090124 (event
 * handling, fly-off switch via table 8008F6C4), 8009012C..800905B4 (lit-lamp
 * switch via table 8008F6DC, final match test). Per-frame handler 0 of
 * LampMeter_Handlers, called from Hud_DrawBothSides. */
void LampMeter_Update(void)
{
    u8 u = (u8)(g_HudSprites[0].u - 16);            /* 80055FDA */
    u8 v = (u8)(g_HudSprites[0].v - 8);             /* 80055FDB */
    u8 litCount[3];
    int c, i, k;
    MeterColumn *col;
    MeterLamp *L;

    /* -- P1 event: add a lamp to column event-6 -- */
    if (g_LampMeter.event[0] > 5) {
        col = &g_LampMeter.col[g_LampMeter.event[0] - 6];
        col->count = col->count % 3 + 1;
        if (col->shown == 3) {                  /* overflow: all three lamps fly off */
            col->flyoff_active = 1;
            col->flyoff[2].state = 1; col->flyoff[1].state = 1; col->flyoff[0].state = 1;
            col->pending++;
        } else {
            col->shown++;
            col->lit[col->shown - 1].state = 3; /* pop-in */
        }
    }
    /* -- P2 event (same, but does not restart a fly-off P1 already started
     *    on the same column, and blinks first when both hit the same column) -- */
    if (g_LampMeter.event[1] > 5) {
        col = &g_LampMeter.col[g_LampMeter.event[1] - 6];
        col->count = col->count % 3 + 1;
        if (col->shown == 3) {
            col->pending++;
            if (g_LampMeter.event[0] != g_LampMeter.event[1]) {
                col->flyoff_active = 1;
                col->flyoff[2].state = 1; col->flyoff[1].state = 1; col->flyoff[0].state = 1;
            }
        } else {
            col->shown++;
            col->lit[col->shown - 1].state = 3;
            if (g_LampMeter.event[0] == g_LampMeter.event[1])
                col->lit[col->shown - 1].state = 1;
        }
    }
    if (g_LampMeter.event[0] != 0 || g_LampMeter.event[1] != 0) {
        if (g_LampMeter.col[0].count == g_LampMeter.col[1].count &&
            g_LampMeter.col[0].count == g_LampMeter.col[2].count) {
            g_LampMeter.matched = 1;
            g_LampMeter.match_by[0] = g_LampMeter.event[0] / 6;   /* 1 if P1 fed this frame */
            g_LampMeter.match_by[1] = g_LampMeter.event[1] / 6;
        }
        g_LampMeter.event[0] = 0;
        g_LampMeter.event[1] = 0;
    }

    for (c = 0; c < 3; c++) {
        u8 finished = 0;
        int dirSel;
        col = &g_LampMeter.col[c];
        dirSel = rand() & 1;                    /* rand() is called every frame for every column */

        /* -- fly-off lamps (jump table 8008F6C4, states 0..4) -- */
        for (i = 0; i < col->flyoff_active * 3; i++) {
            s16 x = LAMP_X(c), y = LAMP_Y(i);
            s16 k;
            L = &col->flyoff[i];
            switch (L->state) {
            case 1:
                L->duration = 8;
                L->field_0x00 = 0;
                L->dir = (u8)LampFlyoffDir[i + dirSel * 3];
                L->angle = 0;
                L->state++;                     /* timer is NOT reset here */
                if (col->pending != 0) {        /* relight `pending` lamps from the bottom */
                    col->shown = 0;
                    col->lit[2].state = 0; col->lit[1].state = 0; col->lit[0].state = 0;
                    do {
                        col->lit[col->shown].state = (u8)(3 - col->shown * 2); /* row0 3 (pop), row1 1 (blink), row2 0xFF (never drawn) */
                        col->pending--;
                        col->shown++;
                    } while (col->pending != 0);
                }
                /* fall through */
            case 2:                             /* rise: 16 px up over 8 frames, spinning */
                k = (s16)((i + 1) * L->dir * 8);
                L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                DRAW_LAMP((s16)(x + (k * L->timer) / L->duration),
                          (s16)(y - (L->timer << 4) / L->duration), u, v, c, 0x1000, L->angle);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) {
                    L->timer = 0;
                    L->duration = 0x18;
                    L->state++;
                }
                break;
            case 3:                             /* fall: 0x53 px down over 24 frames */
                k = (s16)((i + 1) * L->dir * 8);
                L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5) * (s16)g_FrameStep) & 0xFFF;
                DRAW_LAMP((s16)((s16)(x + k) + (k * L->timer) / L->duration),
                          (s16)(y + (L->timer * 0x53) / L->duration), u, v, c, 0x1000, L->angle);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) {
                    L->timer = 0;
                    L->duration = 0;
                    L->state++;
                }
                break;
            case 4:
                finished++;
                if (finished > 2)
                    col->flyoff_active = 0;
                break;
            }
        }

        /* -- lit lamps (jump table 8008F6DC, states 0..6) -- */
        litCount[c] = 0;
        for (i = 0; i < col->shown; i++) {
            s16 x = LAMP_X(c), y = LAMP_Y(i);
            L = &col->lit[i];
            switch (L->state) {
            case 1:                             /* hold 6 frames at 1.0 before popping */
                L->timer = 0;
                L->duration = 6;
                L->state++;
                /* fall through */
            case 2:
                DRAW_LAMP(x, y, u, v, c, 0x1000, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration)
                    L->state++;
                break;
            case 3:                             /* pop-in: scale 0 -> 2.0 -> 1.0 */
                L->timer = 0;
                L->duration = 0x10;
                L->scale = 0;
                L->angle = 0;
                L->state++;
                /* fall through */
            case 4:
                L->scale = 0x2000 - g_SinTable[(((L->timer << 10) / L->duration) & 0xFFF) + 0x400] * 2;
                DRAW_LAMP(x, y, u, v, c, L->scale, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) {
                    L->scale = 0x2000;
                    L->timer = 0;
                    L->duration = 0x10;
                    L->state++;
                }
                break;
            case 5:
                L->scale = 0x2000 - g_SinTable[((L->timer << 10) / L->duration) & 0xFFF];
                DRAW_LAMP(x, y, u, v, c, L->scale, 0);
                L->timer += g_FrameStep;
                if (L->timer >= L->duration) {
                    L->scale = 0x1000;
                    L->state++;
                    if (i == 2 && col->pending != 0) {  /* an overflow arrived while popping lamp 3 */
                        col->flyoff_active = 1;
                        col->shown = 0;
                        col->flyoff[2].state = 1; col->flyoff[1].state = 1; col->flyoff[0].state = 1;
                    }
                }
                break;
            case 6:                             /* steady */
                DRAW_LAMP(x, y, u, v, c, 0x1000, 0);
                litCount[c]++;
                break;
            }
        }
    }

    /* Switch to the finale once the display has caught up with the match. */
    if (g_LampMeter.matched == 1 &&
        g_LampMeter.col[0].count + g_LampMeter.col[1].count + g_LampMeter.col[2].count ==
        litCount[0] + litCount[1] + litCount[2])
        g_LampMeter.finale = 1;
}

/* ------------------------------------------------------------------------ */
/* 800905B8  LampMeter_UpdateMatchFinale                Likely              */
/* Checked: raw/linked 800905B8; instructions 800905B8..80090E78 (state table
 * 8008F6FC; pulse scale computed once before the column loop at 800906D8;
 * the pulse timer advances inside the column loop, 3x per frame; lamp
 * table 8008F714). Handler 1 of LampMeter_Handlers. */
void LampMeter_UpdateMatchFinale(void)
{
    u8 u = (u8)(g_HudSprites[0].u - 16);
    u8 v = (u8)(g_HudSprites[0].v - 8);
    int c, k, row, r;
    MeterLamp *L;

    switch (g_LampMeter.finale_state) {
    case 1:
        row = (g_LampMeter.col[0].count - 1) & 0xFF;
        g_LampMeter.col[0].lit[row].timer = 0;
        g_LampMeter.col[0].lit[row].duration = 0x20;
        g_LampMeter.pulse_count = 0;
        g_LampMatchPlayers = g_LampMeter.match_by[0] + g_LampMeter.match_by[1] * 2;   /* 8005FBC5 */
        g_LampMatchLatched = g_LampMatchPlayers;                                      /* 8005FBF4 */
        g_LampMeter.finale_state++;
        /* fall through */
    case 2: {                                   /* pulse the top row of all three columns */
        s16 pulse;
        row = (g_LampMeter.col[0].count - 1) & 0xFF;
        L = &g_LampMeter.col[0].lit[row];       /* column 0's lamp is the shared timer */
        pulse = (s16)(g_SinTable[((L->timer << 11) / L->duration) & 0xFFF] + 0x1000);  /* 1.0 -> 2.0 -> 1.0 */
        for (c = 0; c < 3; c++) {
            DRAW_LAMP(LAMP_X(c), LAMP_Y(row), u, v, c, pulse, 0);
            for (k = 0; k < row; k++)           /* rows below at 1.0 (drawn from y 0xDB upward) */
                DRAW_LAMP(LAMP_X(c), LAMP_Y(k), u, v, c, 0x1000, 0);
            L->timer += g_FrameStep;
            if (L->timer >= L->duration) {
                L->timer = 0;
                L->duration = 0x20;
                if (++g_LampMeter.pulse_count >= g_LampMeter.pulse_limit) {
                    g_LampMeter.pulse_count = 0;
                    g_LampMeter.pulse_limit = 1;
                    if (g_LampMatchPlayers == -1)   /* set to -1 by code outside this file */
                        g_LampMeter.finale_state++;
                }
            }
        }
        break;
    }
    case 3:                                     /* launch every lit lamp with a staggered delay */
        r = rand();
        for (c = 0; c < 3; c++) {
            const u8 *delay = LampFinaleDelay[r & 1][c];
            g_LampMeter.col[c].flyoff_active = 1;   /* reused as "finale lamps busy" */
            for (k = g_LampMeter.col[0].count - 1; k >= 0; k--) {   /* column 0's count for all */
                L = &g_LampMeter.col[c].lit[k];
                L->timer = 0;
                L->duration = *delay++;
                L->dir = (rand() & 1) ? 0xFF : 1;
                L->scale = 0x1000;
                L->state = 1;
            }
        }
        g_LampMeter.finale_state++;
        /* fall through */
    case 4:
        for (c = 0; c < 3; c++) {
            u8 done = 0;
            for (k = 0; k < g_LampMeter.col[0].count; k++) {
                s16 x = LAMP_X(c), y = LAMP_Y(k), kk;
                L = &g_LampMeter.col[c].lit[k];
                switch (L->state) {             /* table 8008F714 */
                case 1:                         /* wait duration*8 frames */
                    DRAW_LAMP(x, y, u, v, c, 0x1000, 0);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration * 8) {
                        L->timer = 0; L->duration = 0x18; L->state++;
                    }
                    break;
                case 2:                         /* rise 32 px, spinning */
                    L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                    DRAW_LAMP((s16)(x + ((s16)((k + 1) * L->dir * 16) * L->timer) / L->duration),
                              (s16)(y - (L->timer << 5) / L->duration), u, v, c, 0x1000, L->angle);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration) {
                        L->timer = 0; L->duration = 0x24; L->state++;
                    }
                    break;
                case 3:                         /* fall 0x53 px */
                    kk = (s16)((k + 1) * L->dir * 16);
                    L->angle = (L->angle + L->dir * (s16)(g_FrameStep << 5)) & 0xFFF;
                    DRAW_LAMP((s16)((s16)(x + kk) + (kk * L->timer) / L->duration),
                              (s16)(y + (L->timer * 0x53) / L->duration), u, v, c, 0x1000, L->angle);
                    L->timer += g_FrameStep;
                    if (L->timer >= L->duration) {
                        L->timer = 0; L->duration = 0; L->state++;
                    }
                    break;
                case 4:
                    done++;
                    if (done >= g_LampMeter.col[0].count)
                        g_LampMeter.col[c].flyoff_active = 0;
                    break;
                }
            }
        }
        if (!g_LampMeter.col[2].flyoff_active && !g_LampMeter.col[0].flyoff_active &&
            !g_LampMeter.col[1].flyoff_active)
            g_LampMeter.finale_state = 0;       /* meter stays empty for the rest of the match */
        break;
    }
}

/* ------------------------------------------------------------------------ */
/* 80090EA8  PolyFT4_DrawRotScaledCentered              Confirmed           */
/* Checked: raw/linked 80090EA8; instructions 80090EA8..80091124. The
 * offsets are 32-bit products shifted with sra 24 (80090FD8..80091018), so
 * they are signed 8-bit values, same as Ghidra's char casts. Unlike
 * Character Select's PolyFT4_DrawRotScaled (80095B24) there is no *8/5
 * aspect fix, no -1 on the UV extent and no blend parameter. */
void PolyFT4_DrawRotScaledCentered(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut,
                                   int w, int h, u16 tpage, int scale, s16 angle, u32 *ot)
{
    POLY_FT4 *p = (POLY_FT4 *)g_PrimNext;
    int c  = g_SinTable[(angle & 0xFFF) + 0x400];
    int s  = g_SinTable[angle & 0xFFF];
    int hw = (s16)w >> 1, hh = (s16)h >> 1;
    int ax = ((c * hw - s * hh) * scale) >> 24;
    int ay = ((s * hw + c * hh) * scale) >> 24;
    int bx = ((c * -hw - s * hh) * scale) >> 24;
    int by = ((s * -hw + c * hh) * scale) >> 24;

    g_PrimNext = (u32 *)g_PrimNext + 10;
    SetPolyFT4(p);
    p->r0 = r; p->g0 = g; p->b0 = b;
    p->u0 = u;     p->v0 = v;
    p->u1 = u + w; p->v1 = v;
    p->u2 = u;     p->v2 = v + h;
    p->u3 = u + w; p->v3 = v + h;
    p->tpage = tpage; p->clut = clut;
    p->x0 = cx - ax; p->y0 = cy - ay;
    p->x1 = cx - bx; p->y1 = cy - by;
    p->x2 = cx + bx; p->y2 = cy + by;
    p->x3 = cx + ax; p->y3 = cy + ay;
    OT_LINK(ot, p);                             /* p->tag = (p->tag & 0xFF000000) | (*ot & 0xFFFFFF); *ot = ... | p */
}

/* ------------------------------------------------------------------------ */
/* 80091128  HudPopup_ResetSide                         Likely              */
/* Checked: raw/linked 80091128; instructions 80091128..800911E8. Called for
 * both sides from Hud_ResetMatchState (Game Flow HUD init). */
void HudPopup_ResetSide(HudPopupSide *s)
{
    int i, j;
    s->last_streak = 0;
    s->last_miss = 0;
    for (i = 0; i < 2; i++) {
        HudPopup *p = &s->popup[i];
        p->hold_time = 0;  p->step_time = 0;
        p->state = 0;  p->type = 0;  p->miss = 0;
        p->text_timer = 0;  p->text_duration = 0;
        p->text_x = 0;  p->text_y = 0;
        p->jitter_tick = 0;
        for (j = 0; j < 8; j++) {
            PopupGlyph *g = &p->glyph[j];
            g->x = 0; g->y = 0; g->home_x = 0; g->home_y = 0;   /* +12..+18 */
            g->timer = 0; g->duration = 0; g->state = 0;
            g->rot_x = 0; g->rot_y = 0; g->rot_z = 0;
            /* two word copies: +08..+0B = +00..+03, +0C..+0F = +04..+07,
             * so field_0x0E receives pad_06, which is never cleared;
             * scale (+0x10) is not touched either. */
            g->spin_x = 0; g->spin_y = 0;
            g->spin_z = 0; g->field_0x0E = g->pad_06;
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 800911EC  HudPopup_UpdateSide                        Likely              */
/* Checked: raw/linked 800911EC; instructions 800911EC..80091534 (spawn test
 * 80091240..800912DC; state table 8008F72C, states 0..4). Called from
 * Hud_DrawBothSides for both sides with the low byte of
 * g_MatchSide[side].streak (+0x16, lbu at 0x8005FC2E/0x8005FC60), and from
 * Hud_DrawMatchOverlay for g_ActiveSide only when g_GameType == 3. The
 * parameter keeps the annotations.json name `level`; it is the streak. */
void HudPopup_UpdateSide(u8 side, u8 level)
{
    HudPopupSide *s = &g_HudPopups[side];       /* 8009EF70 + side*0x226 */
    MatchSide *ms = &g_MatchSide[side];         /* 8005FC18 + side*0x32 */
    int i;

    if (g_JudgeTick &&
        (level >= 3 || (ms->miss && !ms->hit_flag_b)) &&
        (s->last_streak != level || (!s->last_miss && ms->miss)))
        HudPopup_Spawn(s->popup, level, side);
    s->last_streak = level;
    s->last_miss = ms->miss;

    for (i = 0; i < 2; i++) {
        HudPopup *p = &s->popup[i];
        switch (p->state) {                         /* jump table 8008F72C, 0 = free */
        case 1: {
            s16 width = PopupWordWidth[p->type];    /* read even for type < 0 (unused then) */
            if (p->miss) {
                HudPopup_StartMissText(p, (s16)(side * 0x112 + 100), 0xB4);
                if (p->miss && p->type < 0)
                    goto started;                   /* miss without a word: text only */
            }
            HudPopup_LayoutGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p,
                                  (s16)(side * 0x100 + (0x100 - width) / 2), 0xA6);
            /* y 0xA6 (li at 800913E8). A 2026-11-03 CE edit moved it to 0x92; the
             * gameplay fixes of that branch restored the retail 0xA6
             * (notes/gameplay_fixes_20261103/import_hint_layout.py), so the bytes
             * are retail again. Compiled C since 2026-11-18: match_judge/hud_popups.c. */
        started:
            p->state++;
        }   /* fall through */
        case 2:
            if (p->text_duration > 0)
                HudPopup_DrawMissText(p);
            if (p->step_time > 0)                   /* word display length (one bar) */
                HudPopup_DrawGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p);
            break;
        case 3:                                     /* words 3..5 fly to the lamp meter */
            HudPopup_InitGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p);
            p->state++;
            /* fall through */
        case 4:
            HudPopup_UpdateGlyphs(PopupGlyphTables[p->type], PopupGlyphCount[p->type], p,
                         &g_LampMeter.event[side]);  /* = g_WordDoneCode[side]; (type+3)*(matched^1) at the end */
            break;
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 80091538  HudPopup_Spawn                             Likely              */
/* Checked: raw/linked 80091538; instructions 80091538..800915A4. */
void HudPopup_Spawn(HudPopup *p, s8 level, u8 side)
{
    int i;
    for (i = 0; i < 2; i++, p++) {              /* first free of the two slots; none free = dropped */
        if (p->state == 0) {
            p->state = 1;
            p->type = level - 3;
            p->jitter_tick = 0;
            p->miss = g_MatchSide[side].miss;       /* 8005FC41 + side*0x32 */
            return;
        }
    }
}

/* ------------------------------------------------------------------------ */
/* 800915A8  HudPopup_StartMissText                     Likely              */
/* Checked: raw/linked 800915A8; instructions 800915A8..800915D8. */
void HudPopup_StartMissText(HudPopup *p, s16 x, s16 y)
{
    p->text_x = x;
    p->text_y = y;
    p->step_time = 0;                           /* LayoutGlyphs may set it again */
    p->text_timer = 0;
    p->text_duration = (s16)((g_BarFrames * 3) / 4);   /* signed division */
}

/* ------------------------------------------------------------------------ */
/* 800915DC  HudPopup_LayoutGlyphs                      Likely              */
/* Checked: raw/linked 800915DC; instructions 800915DC..800916F4. Glyph
 * centres: x0 + accumulated (width + spacing) + width/2 + spacing[i]
 * - spacingSum/2, so the word is centred on x0 + PopupWordWidth/2. */
void HudPopup_LayoutGlyphs(PopupGlyphDef *def, u8 count, HudPopup *p, s16 x, s16 y)
{
    s16 advance = 0;
    int i;
    for (i = 0; i < count; i++, def++) {
        PopupGlyph *g = &p->glyph[i];
        s8 sp = PopupSpacing[p->type][i];
        g->home_y = y;  g->y = y;
        g->home_x = (s16)(sp + (def->w >> 1) + x + advance + (-PopupSpacingSum[p->type] >> 1));
        g->x = g->home_x;
        g->rot_x = 0; g->rot_y = 0; g->rot_z = 0;
        g->scale = 0x1000;
        g->timer = 0; g->duration = 0;
        advance = (s16)(advance + def->w + sp);
    }
    /* +0x100/+0x102 serve here as the word's display timer / length */
    p->hold_time = 0;
    p->step_time = g_BarFrames;                 /* one measure */
}

/* ------------------------------------------------------------------------ */
/* 800916F8  HudPopup_DrawMissText                      Likely              */
/* Checked: raw/linked 800916F8; instructions 800916F8..800917AC (string =
 * first entry of g_ChallengerTextSets[g_TextSetIndex] (0x80052B40, i.e.
 * g_MessageGroups[2 + index]); "MISS" for 0. g_TextSetIndex is read with lbu
 * here although the global is declared s8).
 * CE 2026-11-17: replaced by the compiled copy in decomp/timing_display/timing_display.c
 * (same packets for MISS; EARLY/LATE for a press outside the Good window). */
void HudPopup_DrawMissText(HudPopup *p)
{
    Font_DrawText(0x80, 0x80, 0x80, p->text_x, p->text_y, 13, 0, 2,
                  *(char **)g_ChallengerTextSets[(u8)g_TextSetIndex]);
    p->text_timer += g_FrameStep;
    if (p->text_timer >= p->text_duration) {
        p->text_timer = 0;
        p->text_duration = 0;
        if (p->type < 0)                        /* text-only pop-up: free the slot */
            p->state = 0;
    }
}

/* ------------------------------------------------------------------------ */
/* 800917B0  HudPopup_DrawGlyphs                        Likely              */
/* Checked: raw/linked 800917B0; instructions 800917B0..800918D0. */
void HudPopup_DrawGlyphs(PopupGlyphDef *def, u8 count, HudPopup *p)
{
    int i;
    p->jitter_tick += g_FrameStep;
    for (i = 0; i < count; i++)
        HudPopup_DrawGlyph(&def[i], p->type, &p->glyph[i], p->miss, p->jitter_tick, (u8)i);
    if (p->jitter_tick > 2)
        p->jitter_tick = 0;
    p->hold_time += g_FrameStep;                /* display timer */
    if (p->hold_time >= p->step_time) {
        p->hold_time = 0;                       /* so HudPopup_InitGlyphs later sees 0 */
        p->step_time = 0;
        /* words 3..5 go on to fly to the meter, unless the meter already matched */
        p->state = PopupNextState[p->type] * (g_LampMeter.matched ^ 1);
    }
}

/* ------------------------------------------------------------------------ */
/* 800918D4  HudPopup_DrawGlyph                         Likely              */
/* Checked: raw/linked 800918D4; instructions 800918D4..800919F4. Also
 * called by HudPopup_UpdateGlyphs (hud_words_banners_panels.c) while the glyphs fly. */
void HudPopup_DrawGlyph(PopupGlyphDef *def, u8 type, PopupGlyph *g, u8 miss, s16 jitter, u8 index)
{
    u16 clut;
    if (jitter > 2)                             /* every 3rd frame: re-randomise position/scale */
        PopupJitterFns[g_PauseFlag](g, type, index);   /* [1] is an empty stub while paused */
    if (miss == 0)
        clut = g_HudSprites[2].clut + def->clut_row * 0x40;   /* 80056040 */
    else
        clut = g_HudSprites[2].clut + 0x140;                  /* CLUT row 5 for a missed word */
    PolyFT4_DrawScaledCenteredY85(0x80, 0x80, 0x80, g->x, g->y,
                                  (u8)(g_HudSprites[2].u + def->u), (u8)(g_HudSprites[2].v + def->v), clut,
                                  def->w, def->h, g_HudSprites[2].tpage, g->scale, 0,
                                  (u32 *)g_OrderingTableTop);
}

/* ------------------------------------------------------------------------ */
/* 800919F8  PolyFT4_DrawScaledCenteredY85              Confirmed           */
/* Checked: raw/linked 800919F8; instructions 800919F8..80091BFC. Same as
 * exe PolyFT4_DrawScaledCentered_Exe (8002D68C) except: the height is
 * scaled by 85/100 and the UV extent is w-1 / h-1. Not mirrored. */
void PolyFT4_DrawScaledCenteredY85(u8 r, u8 g, u8 b, s16 cx, s16 cy, u8 u, u8 v, u16 clut,
                                   s16 w, s16 h, u16 tpage, int scale, int semi, u32 *ot)
{
    POLY_FT4 *p = (POLY_FT4 *)g_PrimNext;
    int sw = (scale * w) >> 12;
    int sh = ((scale * h * 0x55) / 100) >> 12;
    s16 x0 = cx - sw / 2, y0 = cy - sh / 2;     /* signed halving as in the original */
    s16 x1 = x0 + sw,     y1 = y0 + sh;

    g_PrimNext = (u32 *)g_PrimNext + 10;
    SetPolyFT4(p);
    if (semi != 0) {
        SetSemiTrans(p, 1);
        tpage |= (u16)((semi - 1) * 0x20);
    }
    p->r0 = r; p->g0 = g; p->b0 = b;
    p->u0 = u;         p->v0 = v;
    p->u1 = u + w - 1; p->v1 = v;
    p->u2 = u;         p->v2 = v + h - 1;
    p->u3 = u + w - 1; p->v3 = v + h - 1;
    p->tpage = tpage; p->clut = clut;
    p->x0 = x0; p->y0 = y0;  p->x1 = x1; p->y1 = y0;
    p->x2 = x0; p->y2 = y1;  p->x3 = x1; p->y3 = y1;
    OT_LINK(ot, p);
}

/* ------------------------------------------------------------------------ */
/* 80091C00  HudPopup_JitterGlyph                       Likely              */
/* Checked: raw/linked 80091C00 (body 80091C00..80091C47 + 80091F20..80091F37;
 * the cases 80091C48..80091F1F are reached through jump table 8008F744);
 * instructions 80091C00..80091F34. rand() is 0..0x7FFF, so the signed
 * remainders below are plain remainders. Entry 0 of PopupJitterFns. */
void HudPopup_JitterGlyph(PopupGlyph *g, u8 type, u8 index)
{
    s16 scale;
    switch (type) {
    case 0:
    case 1:
        g->y = g->home_y - 1 + rand() % 2;
        if (index != 0) goto common;
        scale = (rand() % 16) * 0x70 + 0xE80;   /* first letter larger */
        break;
    case 2:
        g->y = g->home_y - 1 + rand() % 2;
        if (index != 0) goto common;
        scale = (rand() % 16) * 0x60 + 0xE00;
        break;
    case 3:
        g->x = g->home_x - 1 + rand() % 3;
        g->y = g->home_y - 1 + rand() % 3;
        g->scale = (s16)((((rand() % 16) * 0x40 + 0xE00) * 0x73) / 100);
        return;
    case 4:
        g->x = g->home_x - 2 + rand() % 5;
        g->y = g->home_y - 2 + rand() % 5;
        goto common;
    case 5:
        g->x = g->home_x - 2 + rand() % 5;
        g->y = g->home_y - 2 + rand() % 5;
        if (index != 0) goto common;
        scale = (rand() % 16) * 0x60 + 0xF00;
        break;
    default:                                    /* type >= 6 (unsigned): untouched */
        return;
    }
    g->scale = scale;
    return;
common:
    g->scale = (s16)((rand() % 16) * 0x40 + 0xE00);
}

/* ------------------------------------------------------------------------ */
/* 80091F38  HudPopup_JitterNone                        Confirmed           */
/* Checked: raw/linked 80091F38; instructions 80091F38..80091F3C (jr ra; nop).
 * Entry 1 of PopupJitterFns (8009EA9C), selected by g_PauseFlag in
 * HudPopup_DrawGlyph, so letters keep their last jittered position and scale
 * while the game is paused. The caller passes (g, type, index); the
 * annotations.json prototype lists no parameters because none are read. */
void HudPopup_JitterNone(void)
{
}
