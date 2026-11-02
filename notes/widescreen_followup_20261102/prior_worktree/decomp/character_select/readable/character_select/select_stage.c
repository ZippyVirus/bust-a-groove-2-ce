/*
 * select_stage.c -- the VS (and game type 3) stage select that follows the
 * character choice: open/cancel, the stage ring cursor, preview and name.
 * Component: Character Select, with CE hooks into the stage picker package
 * (archive entry 43 at 0x800A8000, not a Studio program).
 *
 * MANUALLY MAINTAINED readable representation (see select_flow.c header).
 */
#include "../bag2_select_externals.h"

extern s8 StageRing_StageIds[17];      /* 800960F8: 12 native, Frida, Hamm, Pinky, Gas-O, RANDOM */
extern TimSprite StagePreviewSprites[13];   /* 800964F0 */
extern TimSprite SelectUiSprites[11];
extern const char *CE_Picker_StageNamePtrs[16];   /* 800A8800 (entry 43): 13 retail, FRIDA, HAMM, PINKY */
extern int IconGroup_OriginX_VS;

#define RING_SLOTS     16   /* CE edits 80091110..8009157C: retail 13; 16 with Pinky (tools/pinky_studio.py) */
#define RING_RANDOM    15   /* slot shown as "RANDOM" */

/* ------------------------------------------------------------------------ */
/* 80090358  StageSelect_Open                           Confirmed           */
int StageSelect_Open(void)
{
    int i, r;
    SelectCursor *st = &g_SelectCursor[2];

    g_SelectIconGroup.origin.home_x = g_SelectIconGroup.origin.x;
    g_SelectIconGroup.origin.home_y = g_SelectIconGroup.origin.y;
    for (i = 0; i < 24; i++) {                       /* scatter: remember home, random velocity */
        SelectMotion *m = &g_SelectIconGroup.icon[i].pos;
        m->home_x = m->x;
        m->home_y = m->y;
        m->vx = (s16)((rand() & 31) - 16);
        r = rand();
        m->vy = (s16)((r / 24) * 24 - r);            /* = -(r % 24) for r >= 0 */
    }
    g_PanelSlot[2].home_y = 79;
    g_PanelSlot[2].y = -21;
    st->state = CURSOR_CHOOSING;
    g_PanelSlot[2].x = g_SelectIconGroup.origin.x - 93;
    st->stage_id = StageRing_StageIds[st->index];

    /* CE edit 80090461: |= 0x2800 (retail 0x0800). Bit 13 = Frida stage, always.
     * Bit 11 (Robo-Z Gold's stage) only if a player picked object 11. */
    g_SelectScreen.stage_mask |= 0x2800;
    if (g_SelectCursor[0].index != 11 && g_SelectCursor[1].index != 11) {
        g_SelectScreen.stage_mask &= ~0x800u;
        if (st->stage_id == 11) {
            st->index = 0;
            st->stage_id = 0;
        }
    }
    g_PanelSlot[2].home_x = g_PanelSlot[2].x;
    StagePreview_Upload(st);
    Portrait_Upload(&g_SelectCursor[0]);
    Portrait_Upload(&g_SelectCursor[1]);
    g_SelectScreen.state = SELECT_STATE_TO_STAGE_SELECT;
    g_SelectScreen.timer = 0;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80090874  StageSelect_Cancel                         Confirmed           */
int StageSelect_Cancel(void)
{
    int i;
    for (i = 0; i < 24; i++) {
        g_SelectIconGroup.icon[i].pos.x = g_SelectIconGroup.icon[i].pos.home_x;
        g_SelectIconGroup.icon[i].pos.y = g_SelectIconGroup.icon[i].pos.home_y;
    }
    g_PanelSlot[2].home_y = -101;
    g_SelectScreen.state = SELECT_STATE_BACK_TO_CHARACTERS;
    g_SelectScreen.timer = 0;
    g_PanelSlot[2].home_x = g_PanelSlot[2].x;
    return 1;
}

/* NOTATION (inline, written out four times in the original): move the ring
 * cursor one slot, skipping stages not in stage_mask. */
static void ring_step(SelectCursor *st, int dir)
{
    st->prev_index = st->index;
    do {
        st->index += dir;
        if (st->index > RING_SLOTS - 1) st->index = 0;
        if (st->index < 0) st->index = RING_SLOTS - 1;
    } while ((g_SelectScreen.stage_mask & (1u << StageRing_StageIds[st->index])) == 0);
    st->stage_id = StageRing_StageIds[st->index];
}

/* ------------------------------------------------------------------------ */
/* 8009105C  StageCursor_Input                          Confirmed           */
/* Checked: raw/linked 8009105C (CE picker inline), instructions 80091600..
 * 80091664 for the retail random path.                                      */
int StageCursor_Input(SelectCursor *st)
{
    int i, players = (g_GameType == 2) ? 2 : 1, side = g_ActiveSide, changed = 0;
    s8 old;
    unsigned r;

    for (i = 0; i < players; i++) {                  /* VS: either player may steer */
        u16 p = PAD_PRESSED(side);
        if (p & PAD_RIGHT) { ring_step(st, +1); changed = 1; }
        if (p & PAD_LEFT)  { ring_step(st, -1); changed = 1; }
        if ((p & PAD_CROSS) || (p & PAD_CIRCLE)) {
            st->anim_timer = 0;
            st->state = CURSOR_DECIDED;
            Sfx_Play(0x201, -1, -1, -1);
        }
        side = g_ActiveSide ^ 1;
    }
    /* Auto-repeat reads BOTH pads' held words regardless of mode. */
    if (((PAD_HELD(0) | PAD_HELD(1)) & (PAD_RIGHT | PAD_LEFT)) == 0) {
        st->repeat_timer[0] = 0;
        st->repeat_step[0] = 1;
    } else {
        st->repeat_timer[0] += st->repeat_step[0];
        if ((s8)st->repeat_timer[0] > 14) {
            st->repeat_timer[0] = 0;
            if ((PAD_HELD(0) | PAD_HELD(1)) & PAD_RIGHT) { ring_step(st, +1); changed = 1; }
            if ((PAD_HELD(0) | PAD_HELD(1)) & PAD_LEFT)  { ring_step(st, -1); changed = 1; }
        }
    }

    /* RANDOM slot: every 4th frame show a different available stage. */
    if (st->index == RING_RANDOM && (g_SelectFrameCounter & 3) == 3) {
        old = st->stage_id;
        do {
            /* Guarded CE picker 800A8300: all 14 real stage slots precede
             * RANDOM. Retail modulo-12 path is unreachable. */
            r = (unsigned)rand() % 14;
            st->stage_id = StageRing_StageIds[r];
        } while ((g_SelectScreen.stage_mask & (1u << st->stage_id)) == 0 || st->stage_id == old);
        changed = 1;
    }
    if (changed) {
        if (st->index != RING_RANDOM && st->prev_index != RING_RANDOM)
            Sfx_Play(0x200, -1, -1, -1);
        StagePreview_Upload(st);
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800921B8  StagePreview_Upload                        Confirmed           */
/* The preserved CE assembly enters picker 800A8000 and returns through an
 * interior retail continuation for other stages. The C build replaces the
 * COMPLETE callable routine via j 800A2200, with its own ordinary o32 frame.
 * It implements both paths below without calling that interior continuation. */
int StagePreview_Upload(SelectCursor *st)
{
    TimSprite *dst = &StagePreviewSprites[0];        /* its rects are the VRAM slot */
    /* Pinky's stage (15): her TIM (row 156) is loaded to 800C4800 by Pinky_SelectSetup
     * (decomp/pinky/select/pinky_select.c); same layout and VRAM slot as Hamm's below. */
    if (st->stage_id == 15) {
        LoadImage((s16 *)0x80096518, (void *)0x800C4A20);
        LoadImage2((s16 *)0x80096510, (void *)0x800C4814);
        return 1;
    }
    /* Gas-O's stage (16): his TIM (row 212) is loaded to 800C7800 by Gaso_SelectSetup
     * (decomp/gaso/select/gaso_select.c), same layout. */
    if (st->stage_id == 16) {
        LoadImage((s16 *)0x80096518, (void *)0x800C7A20);
        LoadImage2((s16 *)0x80096510, (void *)0x800C7814);
        return 1;
    }
    if (st->stage_id == 14) {
        LoadImage((s16 *)0x80096518, (void *)0x800B7220);
        LoadImage2((s16 *)0x80096510, (void *)0x800B7014);
        return 1;
    }
    if (st->stage_id == 13) {
        LoadImage(dst->pixel_rect, (void *)0x800A9220);   /* picker TIM pixels */
        LoadImage2(dst->clut_rect, (void *)0x800A9014);   /* picker TIM CLUT   */
        return 1;
    }
    /* The old retail path began at 800921C0 with an existing stack frame.
     * Reproduce its work in this complete function, not as an interior call. */
    LoadImage(dst->pixel_rect, StagePreviewSprites[st->stage_id].pixel_data);
    LoadImage2(dst->clut_rect, StagePreviewSprites[st->stage_id].clut_data);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80093610  StagePanel_DrawPreview                     Confirmed (shape)   */
/* Checked: raw/linked 80093610 (line colours and coordinates transcribed). */
int StagePanel_DrawPreview(SelectMotion *panel)
{
    SelectCursor *st = &g_SelectCursor[2];
    TimSprite *img = &StagePreviewSprites[0];
    DR_TPAGE *mode;
    SPRT *s;
    s16 x = panel->x, y = panel->y;
    u32 *p;

    if (st->anim_timer < 8) {                        /* shake for 8 frames after deciding */
        int k = st->anim_timer & 7;
        st->anim_timer++;
        y = panel->y + (g_SinTable[k * 0x200 + 0x400] >> 10);
        x = panel->x + (g_SinTable[k * 0x200] >> 10);
    }
    p = g_PrimNext; g_PrimNext = p + 7;
    mode = (DR_TPAGE *)p; s = (SPRT *)(p + 2);
    SetSprt(s);
    s->r0 = s->g0 = s->b0 = 0x80;
    s->x0 = x; s->y0 = y;
    s->u0 = img->u; s->v0 = img->v; s->clut = img->clut;
    s->w = img->w; s->h = img->h;
    SetDrawTPage(mode, 1, 1, img->tpage);
    OT_LINK(OT_SLOT(0xF0), s);
    OT_LINK(OT_SLOT(0xF0), mode);

    /* Six LINE_G2 border lines; colours pulse with sine/cosine of the frame
     * counter. Values are bytes (wraparound as in the original). */
    {
        int sn = g_SinTable[(g_SelectFrameCounter & 0x3F) * 0x40];
        int cs = g_SinTable[(g_SelectFrameCounter & 0x3F) * 0x40 + 0x400];
        u8 sr = (u8)(sn * 0x77 >> 12), sg = (u8)(sn * 7 >> 12), sb = (u8)(sn * 0x6F >> 12);
        u8 cr = (u8)(cs * 0x77 >> 12), cg = (u8)(cs * 7 >> 12), cb = (u8)(cs * 0x6F >> 12);
        /* corner colours: A = base+sin, B = base-sin, C = base+cos, D = base-cos */
        u8 Ar = 0x88 + sr, Ag = 0xF8 + sg, Ab = 0x90 + sb;
        u8 Br = 0x88 - sr, Bg = 0xF8 - sg, Bb = 0x90 - sb;
        u8 Cr = 0x88 + cr, Cg = 0xF8 + cg, Cb = 0x90 + cb;
        u8 Dr = 0x88 - cr, Dg = 0xF8 - cg, Db = 0x90 - cb;
        s16 x0 = x - 1, y0 = y - 1, right = x + img->w, x1 = right + 1, y1 = y + img->h;

        LineG2_Draw(Ar, Ag, Ab, Dr, Dg, Db, x0, y0, x1, y0, 0, OT_SLOT(0xF0));          /* top        */
        LineG2_Draw(Ar, Ag, Ab, Cr, Cg, Cb, x0, y0, x0, y1, 0, OT_SLOT(0xF0));          /* left       */
        LineG2_Draw(Ar, Ag, Ab, Cr, Cg, Cb, x - 2, y0, x - 2, y1, 0, OT_SLOT(0xF0));    /* left, outer */
        LineG2_Draw(Dr, Dg, Db, Br, Bg, Bb, x1, y0, x1, y1, 0, OT_SLOT(0xF0));          /* right      */
        LineG2_Draw(Dr, Dg, Db, Br, Bg, Bb, right + 2, y0, right + 2, y1, 0, OT_SLOT(0xF0)); /* right, outer */
        LineG2_Draw(Cr, Cg, Cb, Br, Bg, Bb, x0, y1, x1, y1, 0, OT_SLOT(0xF0));          /* bottom     */
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80093AD0  StagePanel_DrawName                        Confirmed           */
int StagePanel_DrawName(int stage_id)
{
    const char *name;
    int width, pulse;
    TimSprite *arrow = &SelectUiSprites[4];          /* record at 0x800968E0 (+0xE = 0x800968EE) */

    if (g_SelectCursor[2].index == RING_RANDOM)
        stage_id = 12;                               /* picker table entry 12 = "RANDOM" */
    name = CE_Picker_StageNamePtrs[stage_id];        /* CE: moved from 0x80096B90 / 0x80096D80 */
    width = Font_TextWidth(name, 1);
    Font_DrawText(0x80, 0x80, 0x80,
                  (s16)(g_PanelSlot[2].x - ((width >> 1) - 93)),
                  (s16)(StagePreviewSprites[0].h + 81), 3, 0, 1, name);

    pulse = ((s16)g_SinTable[(g_SelectFrameCounter & 0x7F) * 0x20] >> 7) - 0x80;
    /* The 12 is register s8, which the compiler shares with the RANDOM slot constant above.
     * CE 2026-11-02 (tools/stage_arrows.py): when the stage ring grew (RANDOM 12 -> 16) the
     * arrows were drawn 16x16 and showed neighbouring sheet art; s8 is reloaded with 12 before
     * these calls. The mirrored right arrow samples u+w .. u+1 (it lost its own tip column and
     * showed the next image's first column, also in retail), so it is passed u - 1. */
    PolyFT4_DrawScaledCentered_Exe(pulse, pulse, 0x80, (s16)(g_PanelSlot[2].x + 1),
                          (s16)(StagePreviewSprites[0].h + 86), arrow->u, arrow->v, arrow->clut,
                          12, 12, arrow->tpage, 0x1000, 1, OT_SLOT(0x28));     /* left arrow */
    PolyFT4_DrawScaledCentered(pulse, pulse, 0x80, (s16)(g_PanelSlot[2].x + 185),
                               (s16)(StagePreviewSprites[0].h + 86), arrow->u - 1, arrow->v, arrow->clut,
                               12, 12, arrow->tpage, 0x1000, 1, OT_SLOT(0x28)); /* right arrow (helper mirrors it) */
    return 1;
}
