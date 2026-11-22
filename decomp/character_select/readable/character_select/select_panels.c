/*
 * select_panels.c -- per-player portrait panels, name labels, the profile
 * card, heading, player tags and the centre emblem.
 * Component: Character Select (per-object tables live in the Select Extension).
 *
 * MANUALLY MAINTAINED readable representation (see select_flow.c header).
 * Every per-character lookup here is indexed by OBJECT id (cursor->index),
 * never by screen position.
 */
#include "../bag2_select_externals.h"
#include "../select_variants/select_variants.h"
#include "../select_soundtrack/select_soundtrack.h"   /* NEW CE 2026-11-18: the SOUNDTRACK screen's card/name gates */

extern TimSprite Select_PortraitSprites[24];  /* 800A2900, runtime-filled */
extern TimSprite Retail_PortraitSprites[19];  /* 80096160 (only .w/.h read here) */
extern SelectColor Select_PanelColors[24];    /* 800A2E80 */
extern SelectNameLabel Select_NameLabels[24]; /* 800A2F00 */
extern SelectProfile Select_Profiles[24];     /* 800A3000 */
extern TimSprite LabelSheets[4];              /* 80096760 */
extern TimSprite SelectUiSprites[11];         /* 80096820 */
extern s8 PortraitWaveOffsets[32];            /* 80096DB4 */
extern const char s_MALE[], s_FEMALE[], s_BLANK[];          /* 8008F744, 8008F74C, 8008F6C8 */
extern const char s_AGE[], s_HGT[], s_WGT[], s_B[], s_W[], s_H[]; /* 8008F754..8008F768 */

/* Profile text buffers inside g_ProfileText (0x80096F8C..). */
#define TXT_SEX    ((char *)0x80096F8C)
#define TXT_AGE    ((char *)0x80096F94)
#define TXT_HGT    ((char *)0x80096F9C)
#define TXT_WGT    ((char *)0x80096FA4)
#define TXT_B      ((char *)0x80096FAC)
#define TXT_W      ((char *)0x80096FB4)
#define TXT_H      ((char *)0x80096FBC)
#define TXT_UNIT_H ((char *)0x80096FC4)   /* 1 glyph + NUL */
#define TXT_UNIT_W ((char *)0x80096FC6)   /* 1 glyph + NUL */

/* NOTATION (inline at every use in the original): DR_TPAGE + SPRT, 7 words. */
static SPRT *alloc_sprt(DR_TPAGE **mode_out)
{
    u32 *p = g_PrimNext;
    g_PrimNext = p + 7;
    *mode_out = (DR_TPAGE *)p;
    SetSprt(p + 2);
    return (SPRT *)(p + 2);
}

/* ------------------------------------------------------------------------ */
/* 80092100  Portrait_Upload                            Confirmed           */
/* Record [side] supplies the destination VRAM rects (P1 512,0 / P2 640,0 per
 * notes); record [index] supplies the source image. CE thunk 800A2450 makes
 * the table Select_PortraitSprites.                                         */
int Portrait_Upload(SelectCursor *c)
{
    TimSprite *slot = &Select_PortraitSprites[c->side];
    TimSprite *img  = &Select_PortraitSprites[c->index];

    slot->w = 152;
    slot->h = 240;
    slot->pixel_rect[2] = 76;     /* 152 px at 8 bpp = 76 VRAM words */
    slot->pixel_rect[3] = 240;
    LoadImage(slot->pixel_rect, img->pixel_data);
    LoadImage2(slot->clut_rect, img->clut_data);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80092EB0  PlayerPanel_Draw                           Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original except two CE-base relocation
 * thunks (80092EC8 -> 800A2464: portrait record table 800A2900 and width
 * 152; 80092F44 -> 800A24B4: tint table 800A2E80), which this C reads
 * directly. Checked against all 256 instructions: dim shade 0x20 unless the
 * object is selectable (0x80); while anim_timer < 9 the state draw comes
 * first, then the tag (the choosing slide reads anim_timer after the state
 * draw incremented it), then the name label at scale anim*0x80 + 0xC00;
 * settled, a DR_TPAGE+SPRT portrait at OT 0x190 and the breathing tag; the
 * backdrop tile takes the RETAIL record's w/h (80096160 + side*0x30).     */
int PlayerPanel_Draw(SelectCursor *c)
{
    int side = c->side, wob, a;
    /* NEW CE 2026-11-19 (user): in VERSUS the 1P / 2P tag sits at the top of its portrait (x 28 / 388: the 96-wide
     * tag centred on x 0..151 / 360..511, y 10, 18 since 2026-11-20, 26 since 2026-11-21) and the name, 3/4 of its size, is centred on its portrait (x 82 /
     * 430: 13/16 at 76 / 436 ran Strike's off the screen's right edge), clear of the middle column and the song box under the stage select. Passed as PlayerTag_Draw's and
     * NameLabel_Draw's own offsets and scale (both functions are full in place).
     * 2026-11-20 (user: "the 1p and 2p indicators ... slightly lower", "the characters names ... on the same level as
     * the 'vs' text"): tags 8 rows lower (y 18); names 17 rows lower, their middle (216) on the VS emblem's lettering
     * (rows 205..227 on the stage select). 2026-11-21 (user: "move the 1p and 2p indicators down more"; the variant
     * number and ALT now sit in the portraits' top corners, select_variants.c draw_marks): 8 rows lower again (y 26). */
    int k = g_GameType == 2 ? side * 2 - 1 : 0;          /* -1 P1, +1 P2 in VERSUS, else 0 */
    int tx = k * 88, ty = k ? -16 : 0, nx = k * 40, ny = k ? 17 : 0;
    u8 shade = 0x20;                                     /* dim when not selectable */
    SelectColor rgb;
    TimSprite *slot = &Select_PortraitSprites[side];

    slot->w = 152;
    slot->h = 240;
    slot->pixel_rect[2] = 128;                           /* overwritten scratch fields */
    slot->pixel_rect[3] = 256;
    if (g_SelectScreen.selectable_mask & (1u << c->index))
        shade = 0x80;
    /* The original copies the 4-byte record with lwl/lwr; only r, g, b are read. */
    rgb.r = Select_PanelColors[c->index].r;
    rgb.g = Select_PanelColors[c->index].g;
    rgb.b = Select_PanelColors[c->index].b;

    if (c->anim_timer < 9) {                             /* animating after move/decision */
        if (c->state == CURSOR_COMMAND_MODE) {
            PlayerPanel_DrawCommandMode(c, &rgb.r);
            PlayerTag_Draw(c, tx, ty, 0x1000, 0x1000);
        } else if (c->state == CURSOR_CHOOSING) {
            PlayerPanel_DrawChoosing(c, &rgb.r, shade);
            PlayerTag_Draw(c, tx + (side * 2 - 1) * c->anim_timer * 4, ty, 0x1000, 0x1000);
        } else if (c->state == CURSOR_DECIDED) {
            PlayerPanel_DrawDecided(c);
            PlayerTag_Draw(c, tx, ty, 0x1000, 0x1000);
        }
        a = c->anim_timer * 0x80 + 0xC00;
        NameLabel_Draw(side, c->index, nx, ny, k ? a * 3 >> 2 : a, shade);
    } else {                                             /* settled: plain portrait */
        DR_TPAGE *mode;
        SPRT *s = alloc_sprt(&mode);
        s->r0 = s->g0 = s->b0 = shade;
        s->x0 = c->panel->x; s->y0 = c->panel->y;
        s->u0 = slot->u; s->v0 = slot->v; s->clut = slot->clut;
        s->w = slot->w; s->h = slot->h;
        SetDrawTPage(mode, 1, 1, slot->tpage);
        OT_LINK(OT_SLOT(0x190), s);
        OT_LINK(OT_SLOT(0x190), mode);

        /* Idle "breathing" of the player tag, phase-shifted per side. */
        wob = (int)(u16)g_SinTable[((g_SelectFrameCounter * 0x40 + side * 0x400) & 0xFFF) + 0x400] << 16;
        if (c->state == CURSOR_DECIDED) {
            PlayerTag_Draw(c, tx, ty, 0x1000, 0x1000);
        } else {
            a = wob >> 21;
            PlayerTag_Draw(c, tx, ty + (wob >> 26), a + 0x1000, 0x1000 - a);
        }
        NameLabel_Draw(side, c->index, nx, ny, k ? 0xC00 : 0x1000, shade);
    }
    /* Tinted backdrop. Its size comes from the RETAIL portrait record [side]
     * (0x80096170/72 + side*0x30), the one remaining direct read of 0x80096160. */
    Tile_Draw(rgb.r, rgb.g, rgb.b, c->panel->x, c->panel->y,
              Retail_PortraitSprites[side].w, Retail_PortraitSprites[side].h, 0, OT_SLOT(0x1B8));
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80094E78  PlayerPanel_DrawChoosing                   Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original except two CE-base thunks
 * (80094EC8 -> 800A2478 portrait records; 80094F34 -> 800A24C8 tint table).
 * Checked against all 126 instructions: wave strips at OT 0x190 with
 * amplitude (8 - anim) >> 1; each tint channel is (cur*anim + prev*(8-anim))
 * / 8 rounded toward zero; anim_timer then increments.                      */
int PlayerPanel_DrawChoosing(SelectCursor *c, u8 *rgb_out, u8 shade)
{
    TimSprite *slot = &Select_PortraitSprites[c->side];
    int t = c->anim_timer, k, v;

    /* Portrait as 240 one-pixel strips offset by the wave table; the
     * amplitude shrinks from 4 to 0 over the 8-frame wipe-in. */
    Sprite_DrawWaveStrips(shade, shade, shade, c->panel->x, c->panel->y,
                          slot->u, slot->v, slot->clut, slot->w, slot->h, slot->tpage,
                          0, 240, (8 - t) >> 1, OT_SLOT(0x190));
    /* Cross-fade the tint from the previous object to the current one. */
    for (k = 0; k < 3; k++) {
        v = (&Select_PanelColors[c->index].r)[k] * t + (&Select_PanelColors[c->prev_index].r)[k] * (8 - t);
        rgb_out[k] = (u8)(v / 8);                        /* signed divide (round toward 0) */
    }
    c->anim_timer++;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80095070  PlayerPanel_DrawCommandMode                Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original except two CE-base thunks
 * (800950BC -> 800A248C portrait records; 800951F8 -> 800A24DC tints).
 * Checked against all 131 instructions; the banner height is read unsigned
 * (lhu), its growth is anim * 16.                                           */
int PlayerPanel_DrawCommandMode(SelectCursor *c, u8 *rgb_out)
{
    TimSprite *slot = &Select_PortraitSprites[c->side];
    TimSprite *banner = &SelectUiSprites[9];
    DR_TPAGE *mode;
    SPRT *s = alloc_sprt(&mode);
    int grow = c->anim_timer * 16;

    s->r0 = s->g0 = s->b0 = 0x80;
    s->x0 = c->panel->x; s->y0 = c->panel->y;
    s->u0 = slot->u; s->v0 = slot->v; s->clut = slot->clut;
    s->w = slot->w; s->h = slot->h;
    SetDrawTPage(mode, 1, 1, slot->tpage);
    OT_LINK(OT_SLOT(0x190), s);
    OT_LINK(OT_SLOT(0x190), mode);

    /* Banner opens vertically from its centre. */
    CommandModeLabel_Draw(c, 0, ((u16)banner->h >> 1) - (((u16)banner->h * grow) >> 8), 0x80, grow);
    rgb_out[0] = Select_PanelColors[c->index].r;
    rgb_out[1] = Select_PanelColors[c->index].g;
    rgb_out[2] = Select_PanelColors[c->index].b;
    c->prev_index = c->index;
    c->anim_timer++;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 8009527C  PlayerPanel_DrawDecided                    Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original except the CE-base thunk
 * (800952C0 -> 800A24A0 portrait records). Checked against all 110
 * instructions: the shake reads g_SelectCursor[side].anim_timer & 7 and
 * the sine table as s16 >> 10 (lhu, sll 16, sra 26).                       */
int PlayerPanel_DrawDecided(SelectCursor *c)
{
    TimSprite *slot = &Select_PortraitSprites[c->side];
    int k = g_SelectCursor[c->side].anim_timer & 7;   /* same cursor in practice */
    DR_TPAGE *mode;
    SPRT *s = alloc_sprt(&mode);

    s->r0 = s->g0 = s->b0 = 0x80;
    s->x0 = c->panel->x + (g_SinTable[k * 0x200] >> 10);          /* short shake */
    s->y0 = c->panel->y + (g_SinTable[k * 0x200 + 0x400] >> 10);
    s->u0 = slot->u; s->v0 = slot->v; s->clut = slot->clut;
    s->w = slot->w; s->h = slot->h;
    SetDrawTPage(mode, 1, 1, slot->tpage);
    OT_LINK(OT_SLOT(0x190), s);
    OT_LINK(OT_SLOT(0x190), mode);
    c->anim_timer++;
    return 1;
}

/* CE select variants (NEW CE CODE, 2026-11-01): FIRST GROOVE beneath BAG1 variants' names,
 * drawn by the variant package (select_variants.c) with this name's box top left and its scale
 * (the package derives the shade from selectable_mask, as PlayerPanel_Draw does). A separate helper placed in CommandModeLabel_Draw's slot (ce_c_functions
 * LOCAL_FUNCTIONS) keeps NameLabel_Draw inside its original range. */
static __attribute__((noinline)) void variants_label(int side, int object, int x, int y, int scale)
{
    if (VARIANT_PACKAGE->magic == VARIANT_MAGIC)
        VARIANT_PACKAGE->label(side, object, x, y, scale);
}

/* ------------------------------------------------------------------------ */
/* 800932B0  NameLabel_Draw                             Confirmed           */
int NameLabel_Draw(int side, int object, int dx, int dy, int scale, u8 shade)
{
    SelectNameLabel *lab = &Select_NameLabels[object];      /* CE thunk 800A24F0 */
    /* NEW CE 2026-11-18: no name while the SOUNDTRACK screen's song list is selected (select_soundtrack.h open; while
     * browsing the grid the card holds the list but the name stays). */
    if (SOUNDTRACK->open)
        return 1;
    /* Burger Dog (22), Pinky (20, decomp/pinky/select/pinky_select.c) and Gas-O (21,
     * decomp/gaso/select/gaso_select.c) have dedicated sheets; Pinky's and Gas-O's are 0x40
     * apart (computed: a three-way choice becomes a CSWTCH table this link has no room for). */
    TimSprite *sheet = object == 22 ? (TimSprite *)0x800A2DC0 :
                       (unsigned)(object - 20) < 2 ? (TimSprite *)(0x800A2E00 + (object - 20) * 0x40)
                                                  : &LabelSheets[lab->sheet];
    int x = side * 268 + 122 - (lab->w >> 1) + dx;
    int y = 199 - (lab->h >> 1) + dy - ((object == 22) << 3);
    /* CE 2026-11-01: Burger Dog's two-line (48-row) name sits 8 px higher so the FIRST GROOVE
     * label beneath it ends on line 231, the last line inside the overscan-safe picture
     * (DuckStation shows lines 8..231). One-line names already leave 16 lines. */
    /* Hamm's 48 visible rows match Hiro's 34 visible rows. */
    if (object == 19) scale = scale * 17 / 24;
    /* CLUT row advances with this side's command mode (Likely: label colour
     * per mode). */
    u16 clut = sheet->clut + (u16)((s8)g_SelectCursor[side].command_mode << 6);

    if (scale == 0x1000) {
        DR_TPAGE *mode;
        SPRT *s = alloc_sprt(&mode);
        s->r0 = s->g0 = s->b0 = shade;
        s->x0 = (s16)x; s->y0 = (s16)y;
        s->u0 = sheet->u + lab->u; s->v0 = sheet->v + lab->v;
        s->clut = clut;
        s->w = lab->w; s->h = lab->h;
        SetDrawTPage(mode, 1, 1, sheet->tpage);
        OT_LINK(OT_SLOT(0x50), s);
        OT_LINK(OT_SLOT(0x50), mode);
    } else {
        int sw = (lab->w * scale) >> 12;
        int sh = (lab->h * scale) >> 12;
        int sy;
        sy = object == 19 || object == 22 ? y + ((lab->h - sh) >> 1) : y - ((lab->h - sh) >> 1);
        /* Note the asymmetric centring in the original: +(w-sw)/2 but -(h-sh)/2. */
        PolyFT4_DrawRect(shade, shade, shade,
                         x + ((lab->w - sw) >> 1), sy,
                         x + ((lab->w - sw) >> 1) + sw, sy + sh,
                         sheet->u + lab->u, sheet->v + lab->v, clut, lab->w, lab->h,
                         sheet->tpage, 1, OT_SLOT(0x50));
    }
    variants_label(side, object, x, y, scale);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80093D90  Profile_FormatText                         Confirmed           */
int Profile_FormatText(s8 object)
{
    SelectProfile *p = &Select_Profiles[object];            /* CE thunk 800A2504 */
    int len;

    FormatDecimal(p->age, TXT_AGE, 8);
    FormatDecimal(p->height, TXT_HGT, 8);
    FormatDecimal(p->bust, TXT_B, 8);
    FormatDecimal(p->waist, TXT_W, 8);
    FormatDecimal(p->hip, TXT_H, 8);
    if (p->sex == 0)       strncpy(TXT_SEX, s_MALE, 5);
    else if (p->sex == 1)  strncpy(TXT_SEX, s_FEMALE, 7);
    else if (p->sex == -1) strncpy(TXT_SEX, s_BLANK, 2);
    /* other values leave the previous text */

    FormatDecimal(p->weight_x10, TXT_WGT, 8);
    len = strlen(TXT_WGT);
    if (p->weight_x10 > 0) {
        if ((p->weight_x10 % 10) == 0) {
            TXT_WGT[len - 1] = TXT_WGT[len];                  /* "450" -> "45"   */
        } else {
            TXT_WGT[len + 1] = TXT_WGT[len];                  /* "455" -> "45.5" */
            TXT_WGT[len] = TXT_WGT[len - 1];
            TXT_WGT[len - 1] = '.';
        }
    }
    /* Unit glyphs (font-specific characters; meaning of 'a','b','m','t' as
     * cm/kg/m/t is Likely, not verified). */
    TXT_UNIT_W[0] = 'b'; TXT_UNIT_H[0] = 'a'; TXT_UNIT_H[1] = 0; TXT_UNIT_W[1] = 0;
    if (object == 11) { TXT_UNIT_H[0] = 'm'; TXT_UNIT_W[0] = 't'; }   /* Robo-Z Gold */
    if (object == 15) { TXT_UNIT_W[0] = 0; }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80094774  FormatDecimal                              Confirmed           */
int FormatDecimal(s16 value, char *buf, s8 size)
{
    int i, j, pos;

    if (value < 0) {
        if (value == -2) { buf[0] = buf[1] = buf[2] = 'd'; buf[3] = 0; return 0; }
        if (value == -1) { buf[0] = buf[1] = buf[2] = '?'; buf[3] = 0; return 0; }
        /* other negatives fall through and are formatted as below */
    }
    /* Write digits right-aligned from buf[size-2] down to buf[1] at most
     * (buf[0] is never a digit slot, so at most size-2 digits), then shift
     * the string to the start of buf. Checked: raw/linked 80094774. */
    buf[size - 1] = 0;
    pos = size - 2;
    if (pos > 0) {
        buf[pos] = '0' + value % 10;
        value /= 10;
        while (value > 0 && --pos > 0) {
            buf[pos] = '0' + value % 10;
            value /= 10;
        }
    }
    for (i = 0, j = pos; buf[j] != 0; i++, j++)
        buf[i] = buf[j];
    buf[i] = buf[j];
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80093FB0  Profile_Draw                               Confirmed           */
int Profile_Draw(void)
{
    TimSprite *frame = &SelectUiSprites[7];                /* 0x80096970; lhu 0x160(s5) at 80093FF4 */
    int L = g_ActiveSide * (0xBD - frame->w);              /* profile sits on the idle side */
    int base = L + 0xA5;                                    /* label column */
    DR_TPAGE *mode;
    SPRT *s;
    /* NEW CE 2026-11-18: while the SOUNDTRACK screen's card grows, the stats fade (brightness k) and the package
     * draws the frame; at full size nothing is drawn here (select_soundtrack.h). Retail: k = 0x80, card = 0. */
    int card = SOUNDTRACK->card, k = 0x80 - card;
    if (card >= 0x80)
        return 1;

    Font_DrawText(k, k, k, base, 0x52, 3, 0, 1, s_AGE);
    Font_DrawText(k, k, k, base, 0x60, 3, 0, 1, s_HGT);
    Font_DrawText(k, k, k, base, 0x6E, 3, 0, 1, s_WGT);
    Font_DrawText(k, k, k, base, 0x7C, 3, 0, 1, s_B);
    Font_DrawText(k, k, k, base, 0x8A, 3, 0, 1, s_W);
    Font_DrawText(k, k, k, base, 0x97, 3, 0, 1, s_H);
    /* Values right-aligned at L + 0x108; units just after. */
    Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_AGE, 1), 0x52, 3, 0, 1, TXT_AGE);
    Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_HGT, 1), 0x60, 3, 0, 1, TXT_HGT);
    Font_DrawText(k, k, k, L + 0x108, 0x60, 3, 0, 1, TXT_UNIT_H);
    Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_WGT, 1), 0x6E, 3, 0, 1, TXT_WGT);
    Font_DrawText(k, k, k, L + 0x108, 0x6E, 3, 0, 1, TXT_UNIT_W);
    if (TXT_B[0] == '?') {                                  /* unknown measurements: right-align */
        Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_B, 1), 0x7C, 3, 0, 1, TXT_B);
        Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_W, 1), 0x8A, 3, 0, 1, TXT_W);
        Font_DrawText(k, k, k, L + 0x108 - Font_TextWidth(TXT_H, 1), 0x97, 3, 0, 1, TXT_H);
    } else {                                                /* centred at L + 0xF7 */
        Font_DrawText(k, k, k, L + 0xF7 - (Font_TextWidth(TXT_B, 1) >> 1), 0x7C, 3, 0, 1, TXT_B);
        Font_DrawText(k, k, k, L + 0xF7 - (Font_TextWidth(TXT_W, 1) >> 1), 0x8A, 3, 0, 1, TXT_W);
        Font_DrawText(k, k, k, L + 0xF7 - (Font_TextWidth(TXT_H, 1) >> 1), 0x97, 3, 0, 1, TXT_H);
    }
    /* Sex word centred under the card. */
    Font_DrawText(k, k, k,
                  g_ActiveSide * (0xBD - frame->w) + 0xA2 + (frame->w >> 1) - (Font_TextWidth(TXT_SEX, 1) >> 1),
                  0xA5, 3, 0, 1, TXT_SEX);

    if (card)                                               /* the package draws the growing card */
        return 1;
    s = alloc_sprt(&mode);                                  /* card frame */
    s->r0 = s->g0 = s->b0 = 0x80;
    s->x0 = (s16)(g_ActiveSide * (0xBC - frame->w) + 0xA3);
    s->y0 = 0x4B;
    s->u0 = frame->u; s->v0 = frame->v; s->clut = frame->clut;
    s->w = frame->w; s->h = frame->h;
    SetDrawTPage(mode, 1, 1, frame->tpage);
    OT_LINK(OT_SLOT(0x78), s);
    OT_LINK(OT_SLOT(0x78), mode);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800948B8  Heading_Draw                               Likely (content)    */
int Heading_Draw(s16 dx, s16 dy, s8 variant)
{
    TimSprite *h = &SelectUiSprites[3];
    DR_TPAGE *mode;
    SPRT *s = alloc_sprt(&mode);

    SetSemiTrans(s, 1);
    s->r0 = s->g0 = s->b0 = 0x80;
    s->x0 = dx - 0x67 + g_SelectIconGroup.origin.x;          /* follows the grid */
    s->y0 = dy + 12;                                         /* CE edit 80094934 (retail 16) */
    s->u0 = h->u; s->v0 = h->v + variant * 20;               /* 1 = character, 0 = stage heading */
    s->clut = h->clut;
    s->w = 208; s->h = 20;
    SetDrawTPage(mode, 1, 1, h->tpage);
    OT_LINK(OT_SLOT(0x28), s);
    OT_LINK(OT_SLOT(0x28), mode);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80094A28  PlayerTag_Draw                             Likely (content)    */
/* ENABLED C (in place, 2026-11-04). Retail-original (62 instructions equal retail):
 * SelectUiSprites[1], V + side*28 as a byte, 96x28 scaled by 4.12 factors,
 * semi 1, OT slot 0x28.                                                     */
int PlayerTag_Draw(SelectCursor *c, int dx, int dy, int scale_x, int scale_y)
{
    TimSprite *t = &SelectUiSprites[1];
    int x = dx + c->side * 184 + 116;
    PolyFT4_DrawRect(0x80, 0x80, 0x80, x, dy + 42,
                     x + ((scale_x * 0x60) >> 12), dy + ((scale_y * 0x1C) >> 12) + 42,
                     t->u, t->v + c->side * 28, t->clut, 0x60, 0x1C, t->tpage, 1, OT_SLOT(0x28));
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80094B20  PanelBackground_Draw                       Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original (51 instructions equal retail).    */
int PanelBackground_Draw(void)
{
    s16 x = g_PanelSlot[0].x + 152;
    s16 w = g_PanelSlot[1].x - g_PanelSlot[0].x - 151;
    Tile_Draw(0x60, 0xB8, 0xE8, x, 34, w, 240, 0, OT_SLOT(0x140));   /* lower band */
    Tile_Draw(0xBC, 0xDB, 0xF2, x, 0, w, 34, 0, OT_SLOT(0x140));     /* top strip  */
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80094BEC  CommandModeLabel_Draw                      Likely (content)    */
int CommandModeLabel_Draw(SelectCursor *c, int dx, int dy, int scale_x, int scale_y)
{
    TimSprite *b = &SelectUiSprites[9];
    int x = c->side * 364 + dx + 19;
    u16 clut = b->clut + (u16)((s8)c->command_mode << 6);   /* colour row per mode */

    if (scale_x == 0x80 && scale_y == 0x80) {
        DR_TPAGE *mode;
        SPRT *s = alloc_sprt(&mode);
        SetSemiTrans(s, 1);
        s->r0 = s->g0 = s->b0 = 0x80;
        s->x0 = (s16)x; s->y0 = (s16)(dy + 99);
        s->u0 = b->u; s->v0 = b->v; s->clut = clut;
        s->w = b->w; s->h = b->h;
        SetDrawTPage(mode, 1, 1, b->tpage | 0x40);            /* tpage | 0x40: blend mode bits */
        OT_LINK(OT_SLOT(0x28), s);
        OT_LINK(OT_SLOT(0x28), mode);
    } else {
        PolyFT4_DrawRect(0x80, 0x80, 0x80, x, dy + 99,
                         x + ((b->w * scale_x) >> 7), dy + ((b->h * scale_y) >> 7) + 99,
                         b->u, b->v, clut, b->w, b->h, b->tpage, 3, OT_SLOT(0x28));
    }
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80093D04  CenterEmblem_Draw                          Likely (content)    */
int CenterEmblem_Draw(int scale, int angle)
{
    TimSprite *e = &SelectUiSprites[2];
    PolyFT4_DrawRotScaled(0x80, 0x80, 0x80, 256, 209, e->u, e->v, e->clut, 83, 63,
                          e->tpage, scale, (u16)angle, 0, OT_SLOT(0xC8));
    return 1;
}
