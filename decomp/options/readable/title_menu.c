/* Title menu (Title and Options overlay): readable C of the retail routine at 8009996C, title substate 2, plus the
 * NEW CE 1 PLAYER MODE box (2026-11-27, user request: "have 1 player mode on the title screen draw a menu box using
 * the same animation and style as the mix mode difficulty box").
 *
 * DECOMPILED from the Studio bytes (raw: ../raw/studio/8009996C.c; 1234 instructions, 8009996C..8009ACB3). The
 * retail parts below keep the original order of every test, every packet and every OT link: the title links all its
 * packets at the head of g_OrderingTable[0], so a packet linked earlier is drawn later (the fade, linked first, is
 * on top; the copyright band, linked last here, and the background linked by 80098A5C after this routine are at the
 * back). Built in place: tools/ce_c_functions.py IN_PLACE 'Title_MenuUpdate' (the whole 0x1348-byte slot; the last
 * MENU_STATE_BYTES of it hold the CE box state, zero on disc, so every title overlay load starts with the box shut).
 *
 * Retail (Confirmed from the instructions unless noted):
 * - Rows 0..4: 1player game, 2player game, practice, dance view, options. Up/Down on either pad; held: repeats every
 *   8th frame after 20. Row 1 is skipped unless both ports hold a pad type 4 or 7 (80098A5C); row 3 unless any Dance
 *   View completion byte is set.
 * - Cross or Start (0x840) on pad 1 or 2 chooses (g_ActiveSide = that pad); the decide sound plays, the title song
 *   fades and the screen fades to black; once the song and the sound are done the title's sound banks close and the
 *   chosen state starts. Idle for g_TitleIdleSeconds starts the attract demo instead.
 *
 * NEW CE (marked below):
 * - Choosing row 0 opens the MODE box instead (FIRST GROOVE / SECOND GROOVE / TENGOKU MIX, tools/title_mode_box.py):
 *   the COMMAND box's 8-frame open from its centre (PlayerPanel_DrawCommandMode 80095070), Up/Down with its 15-frame
 *   repeat and sound 0x200, Cross/Circle/Start choose (sound 0x201), Triangle closes it without a sound (as the
 *   COMMAND box). The chosen mode is g_OnePlayerMode (resident, 8002ED4A); then the retail row-0 exit runs.
 * - While the box is open the other four rows are hidden and an ending-style text box describes the highlighted mode
 *   (user: "experiment with drawing a subtitle box (from the character endings) on the title screen that changes
 *   depending on what mode is selected"; variant C approved 2026-11-27).
 * - Any other row clears g_OnePlayerMode.
 */
#include "title_menu.h"
#include "title_mode_assets.h"

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } POLY_F4;   /* 24 bytes */

/* ---- NEW CE: box state in the slot's zero tail ---------------------------------------------------------------- */
#define MENU_STATE_BYTES 16
#define MENU_STATE ((volatile TitleModeBox *)(0x8009996C + 0x1348 - MENU_STATE_BYTES))
typedef struct TitleModeBox {
    u8 open;          /* 1 while the MODE box is shown (also during the exit fade after a choice) */
    u8 timer;         /* frames since it opened: 0..8 grow, then 9 = full size */
    u8 row;           /* highlighted mode row 0..MODE_ROWS-1 */
    u8 side;          /* the pad that opened it */
    u8 repeat;        /* Up/Down held frames, as SelectCursor.repeat_timer[0] */
    u8 chosen;        /* 1 once a mode was chosen: input stops, the exit fade runs */
} TitleModeBox;
_Static_assert(sizeof(TitleModeBox) <= MENU_STATE_BYTES, "MODE box state");

static u32 *tm_alloc_prim(int words)
{
    u32 *p = g_PrimNext;
    g_PrimNext = p + words;
    return p;
}

static void tm_link(void *prim)
{
    OT_LINK(g_OrderingTable, prim);
}

/* A DR_TPAGE + SPRT pair (7 words), linked sprite first, as every title sprite. */
static void tm_sprite(int x, int y, int u, int v, int w, int h, int clut, int tpage, int shade, int semi)
{
    u32 *p = tm_alloc_prim(7);
    SPRT *s = (SPRT *)(p + 2);
    SetSprt(s);
    if (semi)
        SetSemiTrans(s, 1);
    s->r0 = s->g0 = s->b0 = (u8)shade;
    s->x0 = (s16)x; s->y0 = (s16)y;
    s->u0 = (u8)u; s->v0 = (u8)v;
    s->clut = (u16)clut;
    s->w = (s16)w; s->h = (s16)h;
    SetDrawTPage(p, 1, 1, tpage);
    tm_link(s);
    tm_link(p);
}

static void tm_record_sprite(int record, int x, int y, int dv, int w, int h, int clut_row, int shade)
{
    const TimSprite *t = &TitleSprites[record];
    tm_sprite(x, y, t->u, t->v + dv, w, h, t->clut + clut_row * 0x40, t->tpage, shade, 0);
}

/* A full-width flat quad (the fade and the copyright band). */
static POLY_F4 *tm_flat_quad(int y0, int y1, int r, int g, int b)
{
    POLY_F4 *q = (POLY_F4 *)tm_alloc_prim(6);
    SetPolyF4(q);
    q->r0 = (u8)r; q->g0 = (u8)g; q->b0 = (u8)b;
    q->x0 = 0;     q->y0 = (s16)y0;
    q->x1 = 0x200; q->y1 = (s16)y0;
    q->x2 = 0;     q->y2 = (s16)y1;
    q->x3 = 0x200; q->y3 = (s16)y1;
    return q;
}

/* ---- Retail cursor movement --------------------------------------------------------------------------------- */
static void tm_cursor_step(int dir)
{
    int row = g_TitleCursor + dir;
    if (row == 1 && !g_TitleTwoPads)
        row += dir;
    g_TitleCursor = row;
    if (row == 3 && !g_TitleDanceViewSum)
        g_TitleCursor = row + dir;
    if (g_TitleCursor < 0)
        g_TitleCursor = 4;
    if (g_TitleCursor > 4)
        g_TitleCursor = 0;
    Sfx_Play(0x200, -1, -1, -1);
}

/* One direction: a press moves at once (and restarts the frame counter); a hold moves every 8th frame after 20. */
static void tm_cursor_dir(u16 mask, volatile s32 *held_frames, int dir)
{
    if ((u16)((PAD_PRESSED(0) & mask) + (PAD_PRESSED(1) & mask)) != 0) {
        g_FlowStep = 0;
        tm_cursor_step(dir);
        g_FlowPhase = 0;
        *held_frames = 0;
    } else if ((u16)((PAD_HELD(0) & mask) + (PAD_HELD(1) & mask)) == 0) {
        *held_frames = 0;
    } else if (++*held_frames > 0x14 && (g_FlowPhase & 7) == 0) {
        g_FlowStep = 0;
        tm_cursor_step(dir);
    }
}

/* The decide: sound, song fade, then the exit fade runs. */
static void tm_title_choose(void)
{
    g_TitleChosen = 1;
    g_TitleLeaving = 1;
    g_TitleConfirmSfx = Sfx_PlaySlot(0x201, -1, -1, -1);
    Xa_RequestFade(0x1E);
}

/* ---- NEW CE: the MODE box ----------------------------------------------------------------------------------- */
/* Upload the box (entry 14 child 7) and the descriptions (child 8), each a 4bpp TIM with its own VRAM position,
 * from the title's asset buffer (Title_Init loaded entry 14 there). Returns 0 when the buffer does not hold them. */
static int tm_mode_upload(void)
{
    int k;
    for (k = 7; k <= 8; k++) {
        u32 *tim;
        u8 *pixels;
        if (*(u32 *)TITLE_ASSET_BUFFER != 0x5F534644 || ((u32 *)TITLE_ASSET_BUFFER)[1] != 9 ||   /* "DFS_", 9 */
            Archive_GetChild(TITLE_ASSET_BUFFER, k, (void **)&tim) <= 0 || tim[0] != 0x10 || tim[1] != 8)
            return 0;
        LoadImage((const s16 *)(tim + 3), tim + 5);                 /* CLUT block: size, rect, colours */
        pixels = (u8 *)(tim + 2) + tim[2];
        LoadImage((const s16 *)(pixels + 4), pixels + 12);
    }
    return 1;
}

static void tm_mode_open(int side)
{
    volatile TitleModeBox *m = MENU_STATE;
    if (!tm_mode_upload()) {           /* no box assets: the retail 1player game exit, mode left unset */
        g_OnePlayerMode = MODE_NONE;
        tm_title_choose();
        return;
    }
    m->open = 1;
    m->timer = 0;
    m->chosen = 0;
    m->repeat = 0;
    m->side = (u8)side;
    m->row = g_OnePlayerModeLast ? (u8)(g_OnePlayerModeLast - 1) : 1;   /* first time: SECOND GROOVE (NORMAL's row) */
    Sfx_Play(0x201, -1, -1, -1);
}

static int tm_mode_step(u16 pad)
{
    volatile TitleModeBox *m = MENU_STATE;
    int row = m->row;
    if (pad & PAD_UP)
        row = row ? row - 1 : MODE_ROWS - 1;
    else if (pad & PAD_DOWN)
        row = row + 1 < MODE_ROWS ? row + 1 : 0;
    else
        return 0;
    m->row = (u8)row;
    return 1;
}

/* As CommandMode_Input (80091A2C): a press steps at once; a hold steps every 15 frames. */
static void tm_mode_input(void)
{
    volatile TitleModeBox *m = MENU_STATE;
    int side = m->side, changed;
    u16 pressed = PAD_PRESSED(side), held = PAD_HELD(side);

    g_FlowStep = 0;                 /* no attract demo while the box is open */
    changed = tm_mode_step(pressed);
    if ((held & (PAD_UP | PAD_DOWN)) == 0) {
        m->repeat = 0;
    } else if (++m->repeat > 14) {
        m->repeat = 0;
        changed |= tm_mode_step(held);
    }
    if (changed)
        Sfx_Play(0x200, -1, -1, -1);
    if (pressed & (PAD_CROSS | PAD_CIRCLE | PAD_START)) {
        m->chosen = 1;
        g_OnePlayerMode = (u8)(m->row + 1);
        g_OnePlayerModeLast = (u8)(m->row + 1);
        g_ActiveSide = (s8)side;
        tm_title_choose();
    } else if (pressed & PAD_TRIANGLE) {
        m->open = 0;
    }
}

/* The ending-style text box: rounded corners of radius 8 drawn as inset rows; subtracted, twice the ending box's
 * darkening (variant C). Insets 5 3 2 1 1 for the top five rows (the circle test of the approved preview), packed in
 * an immediate: in-place C has no .rodata. */
#define CORNER_INSET(k)  ((k) < 4 ? (0x01020305u >> ((k) * 8)) & 0xFF : 1)

static void tm_dark_row(int x, int y, int w, int h)
{
    TILE *t = (TILE *)tm_alloc_prim(4);
    SetTile(t);
    SetSemiTrans(t, 1);
    t->r0 = t->g0 = t->b0 = 0xA0;
    t->x0 = (s16)x; t->y0 = (s16)y;
    t->w = (s16)w; t->h = (s16)h;
    tm_link(t);
}

static void tm_mode_draw(void)
{
    volatile TitleModeBox *m = MENU_STATE;
    int row = m->row, k, top = DESC_BOX_Y + DESC_TOP(row), right = DESC_RIGHT_W(row);

    /* Linked first = drawn last: the box, then the description text, then the dark text box under both. */
    if (m->timer > 8) {
        tm_sprite(MODE_BOX_X, MODE_BOX_Y, MODE_BOX_U, MODE_BOX_V, MODE_BOX_W, MODE_BOX_H,
               MODE_BOX_CLUT + (row << 6), MODE_BOX_TPAGE | 0x40, 0x80, 1);
    } else {
        /* PlayerPanel_DrawCommandMode: scale_y = timer * 16 / 128, growing from the box's centre line. */
        int grow = m->timer * 16;
        int y0 = MODE_BOX_Y + (MODE_BOX_H >> 1) - ((MODE_BOX_H * grow) >> 8);
        int y1 = y0 + ((MODE_BOX_H * grow) >> 7);
        POLY_FT4 *q = (POLY_FT4 *)tm_alloc_prim(10);
        SetPolyFT4(q);
        SetSemiTrans(q, 1);
        q->r0 = q->g0 = q->b0 = 0x80;
        q->x0 = q->x2 = MODE_BOX_X;
        q->x1 = q->x3 = MODE_BOX_X + MODE_BOX_W;
        q->y0 = q->y1 = (s16)y0;
        q->y2 = q->y3 = (s16)y1;
        q->u0 = q->u2 = MODE_BOX_U;
        q->u1 = q->u3 = MODE_BOX_U + MODE_BOX_W;   /* setUVWH: right and bottom edges excluded */
        q->v0 = q->v1 = MODE_BOX_V;
        q->v2 = q->v3 = MODE_BOX_V + MODE_BOX_H;
        q->clut = (u16)(MODE_BOX_CLUT + (row << 6));
        q->tpage = MODE_BOX_TPAGE | 0x40;          /* semi-transparency mode 2 (subtract) for the body texels */
        tm_link(q);
        m->timer++;
        return;                                    /* the description appears once the box is open */
    }
    tm_sprite(DESC_TEXT_X, top, 0, DESC_V + row * DESC_ROW_H, DESC_LEFT_W, DESC_H(row),
           DESC_CLUT, DESC_TPAGE_LEFT, 0x80, 0);
    if (right)
        tm_sprite(DESC_TEXT_X + DESC_LEFT_W, top, 0, DESC_V + row * DESC_ROW_H, right, DESC_H(row),
               DESC_CLUT, DESC_TPAGE_RIGHT, 0x80, 0);
    tm_dark_row(DESC_BOX_X, DESC_BOX_Y + 5, DESC_BOX_W, DESC_BOX_H - 10);
    for (k = 0; k < 5; k++) {
        int in = CORNER_INSET(k);
        tm_dark_row(DESC_BOX_X + in, DESC_BOX_Y + k, DESC_BOX_W - 2 * in, 1);
        tm_dark_row(DESC_BOX_X + in, DESC_BOX_Y + DESC_BOX_H - 1 - k, DESC_BOX_W - 2 * in, 1);
    }
    {
        u32 *t = tm_alloc_prim(2);
        SetDrawTPage(t, 1, 1, 0x40);               /* blend mode 2 for the untextured dark rows above */
        tm_link(t);
    }
}

/* ---- 8009996C  Title_MenuUpdate ----------------------------------------------------------------------------- */
void Title_MenuUpdate(void)
{
    volatile TitleModeBox *m = MENU_STATE;
    int k;

    if (!g_TitleLeaving) {
        if (m->open) {                                       /* NEW CE */
            if (!m->chosen)
                tm_mode_input();
        } else {
            tm_cursor_dir(PAD_UP, &g_TitleRepeatUp, -1);
            tm_cursor_dir(PAD_DOWN, &g_TitleRepeatDown, 1);
            if (g_TitleCursor == 1 && !g_TitleTwoPads)
                g_TitleCursor = 0;
            if (g_GlobalState == 7 && g_XaTrackPlaying == -1)
                g_TitleIdleSeconds = 4;                      /* the title song ended: a short wait */
            if (PAD_PRESSED(0) & (PAD_CROSS | PAD_START))
                g_ActiveSide = 0;
            else if (PAD_PRESSED(1) & (PAD_CROSS | PAD_START))
                g_ActiveSide = 1;
            else {
                if (g_TitleIdleSeconds * 60 <= g_FlowStep) {
                    g_TitleLeaving = 1;
                    g_TitleChosen = 0;
                    Xa_RequestFade(0x1E);
                }
                goto draw;
            }
            if (g_TitleCursor == 0)                          /* NEW CE: 1player game opens the MODE box */
                tm_mode_open(g_ActiveSide);
            else {
                g_OnePlayerMode = MODE_NONE;                 /* NEW CE */
                tm_title_choose();
            }
        }
    } else {
        g_TitleFade += 0x19;
        if (g_TitleFade > 0xFF)
            g_TitleFade = 0xFF;
        if (g_TitleFade > 0xFE && g_XaTrackPlaying == -1 && g_SfxSlots[g_TitleConfirmSfx * 4] == -1) {
            Sound_CloseBanksFrom(g_TitleSoundBanks);
            Sound_SetMixLevel(0, 0);
            Frame_EndCleanup();
            if (!g_TitleChosen) {                            /* idle: the attract demo */
                g_FlowPhase = 0;
                g_GlobalState = 0x21;
                g_NextOverlayMode = 0;
                g_NextState = 10;
            } else if (g_TitleCursor == 4) {
                g_GlobalState = 0x14;                        /* Options_Init */
            } else if ((u32)g_TitleCursor < 4) {
                /* Retail jump table 8008F7F4: row 0 -> Campaign_InitNewRun, select (state 12), game type 1; row 1
                 * -> VS select (state 16), type 2; rows 2/3 -> select, Practice 3 / Dance View 4; the others first
                 * call 8001FEF4. An if-chain here (in-place C has no .rodata for a jump table). */
                if (g_TitleCursor == 0)
                    Campaign_InitNewRun();
                else
                    Title_InitOtherModes();
                g_GlobalState = 0x21;
                g_NextOverlayMode = 2;
                g_NextState = g_TitleCursor == 1 ? 0x10 : 0x0C;
                g_GameType = (s16)(g_TitleCursor + 1);
            }
        }
    }

draw:
    /* The fade: the whole screen minus g_TitleFade (blend mode 2), on top of everything. */
    {
        POLY_F4 *fade = tm_flat_quad(0, 0xF0, g_TitleFade, g_TitleFade, g_TitleFade);
        u32 *mode = tm_alloc_prim(2);
        SetSemiTrans(fade, 1);
        SetDrawTPage(mode, 1, 1, 0x40);
        tm_link(fade);
        tm_link(mode);
    }
    if (m->open)                                             /* NEW CE: under the fade, over the menu */
        tm_mode_draw();
    /* The side art: left as a sprite, right as the same texture flipped. */
    {
        const TimSprite *t = &TitleSprites[TITLE_SIDE_ART];
        tm_sprite(0, 0, t->u, t->v, 0x6C, 0xF0, t->clut, t->tpage, 0x80, 0);
        Title_DrawMirroredQuad(0x80, 0x80, 0x80, 0x194, 0, t->u, t->v, t->clut, 0x6C, 0xF0, t->tpage, 0,
                               g_OrderingTable);
    }
    /* The logo halves: settled, or squashed with the frame counter while g_TitleLogoSettle climbs to 10. */
    {
        const TimSprite *l = &TitleSprites[TITLE_LOGO_LEFT], *r = &TitleSprites[TITLE_LOGO_RIGHT];
        if (g_TitleLogoSettle == 10) {
            tm_sprite(0x69, 0x19, l->u, l->v, 0xB0, 0x4A, l->clut, l->tpage, 0x80, 0);
            tm_sprite(0x119, 0x19, r->u, r->v, 0x87, 0x4A, r->clut, r->tpage, 0x80, 0);
        } else {
            int a = (g_FlowPhase & 3) * 0x400;
            s16 dw = (s16)(g_SinTable[a + 0x400] >> 10);
            s16 h2 = (s16)(0x4A - (g_SinTable[a] >> (g_TitleLogoSettle & 31)));
            Title_DrawLogoWobble(0x80, 0x80, 0x80, 0x69, 0x19, l->u, l->v, l->clut, 0xB0, 0x4A,
                                 (u16)(0xB0 - dw), h2, l->tpage, 0, 2, g_OrderingTable);
            Title_DrawLogoWobble(0x80, 0x80, 0x80, 0x119, 0x19, r->u, r->v, r->clut, 0x87, 0x4A,
                                 (u16)(0x87 - dw), h2, r->tpage, 0, 3, g_OrderingTable);
        }
    }
    /* The five rows: highlighted row in CLUT row 0, the others row 1; a disabled row at half brightness.
     * NEW CE: rows 1..4 are hidden while the MODE box is open. */
    /* Row y 68 7E 94 A7 BB and width BA BA 79 94 65, packed in immediates (no .rodata in place). */
    for (k = 0; k < 5; k++) {
        int shade = (k == 1 && !g_TitleTwoPads) || (k == 3 && !g_TitleDanceViewSum) ? 0x40 : 0x80;
        int y = k < 4 ? (0xA7947E68u >> (k * 8)) & 0xFF : 0xBB;
        int w = k < 4 ? (0x9479BABAu >> (k * 8)) & 0xFF : 0x65;
        if (k && m->open)
            break;
        tm_record_sprite(TITLE_ROWS_SPRITE, g_TitleRowX[k], y, k * 0x18, w, 0x18, g_TitleCursor != k, shade);
    }
    /* The copyright line and its band. */
    tm_record_sprite(TITLE_COPYRIGHT, 0x80, 0xD8, 0, 0x100, 0x0C, 0, 0x80);
    tm_link(tm_flat_quad(0xD6, 0xE2, 0xA8, 0xD0, 0xE8));
    if ((u32)g_FlowPhase == (u32)((s32)g_FlowPhase / 3) * 3 && ++g_TitleLogoSettle > 10)
        g_TitleLogoSettle = 10;
}
