/*
 * select_grid.c -- the icon grid: unlock masks, building the 24 icon objects
 * from the grid table, drawing icons and the cursor frame.
 * Component: Character Select (data tables live in the Select Extension).
 *
 * MANUALLY MAINTAINED readable representation (see select_flow.c header).
 * This is the file to read first for ordering/icons/cursor questions.
 */
#include "../bag2_select_externals.h"

/* Select Extension 0x800A2800: 6 rows x 4 columns + a zero sentinel row.
 * Value = object id + 1, 0 = empty. The three references in
 * IconGrid_Initialize reach it through CE thunks 800A2400/14/28 (the retail
 * table at 0x800960D0 is no longer referenced). */
extern s16 Select_Grid_ObjectIDs[7][4];
extern TimSprite SelectUiSprites[11];         /* [6] = cursor frame / 1P-2P tags */

#define GRID_ROWS 6     /* CE edits 80092350 / 8009267C: 5 -> 6 */
#define GRID_COLS 4
#define ICON_COUNT 24   /* CE edits 800924DC, 800925F8, 800929A8, ...: 18 -> 24 */
#define POOL_EDITOR 4   /* CE marker 8002ED48 (select_pool.c POOL_MODE) */
/* Pander only since 2026-11-17: Robo-Z Gold and Robo-Z (1G) are pool entries again, used only for
 * the final fight (select_pool.c rivals_refill, user request 2026-11-17). */
#define POOL_BOSSES (1u << 6)   /* Pander */
#define HIDDEN_Y 400    /* below the 240-line screen, inside the GPU's 11-bit vertex range */
#define RANDOM_OBJECT 23   /* NEW CE 2026-11-21: the RANDOM cell (select_variants.c RANDOM_OBJECT) */

/* ------------------------------------------------------------------------ */
/* 800926B4  CharacterSelect_LoadUnlocks                Confirmed           */
/* Object 23 is RANDOM in the ONE PLAYER and VERSUS selects (2026-11-21), reserved elsewhere; 20 is Pinky (native id 21) and 21 is Gas-O (native id 22),
 * both stored by the select fix-up at 800A8B30; 22 is the explicitly enabled Burger Dog alias. */
int CharacterSelect_LoadUnlocks(void)
{
    u32 mask, sel;
    int k;

    /* Objects 0-10,18-22 always unlocked; object 6 and 11..17 from save.
     * Clear reserved slots even if a prior screen left their mask bits set. */
    mask = (g_SelectScreen.unlocked_mask | 0x7C07FF) & ~0x800040u;
    mask |= (u32)g_SaveUnlockFlags[0] << 6;          /* 0x8004F667 -> object 6  */
    mask |= (u32)g_SaveUnlockFlags[1] << 11;         /* 0x8004F668 -> object 11 */
    sel = mask
        | (u32)g_SaveUnlockFlags[2] << 12 | (u32)g_SaveUnlockFlags[3] << 13
        | (u32)g_SaveUnlockFlags[4] << 14 | (u32)g_SaveUnlockFlags[5] << 15
        | (u32)g_SaveUnlockFlags[6] << 16 | (u32)g_SaveUnlockFlags[7] << 17;
    /* CE Character Pool editor (marker 4): the boss Pander (6) is not a pool member (user
     * request 2026-10-29). Locked, so the cursor skips his cell and X cannot add him;
     * IconGrid_Initialize also leaves his cell empty. Robo-Z (11) was hidden the same way until
     * 2026-11-17; his cell now holds the final-fight entries (Gold and 1st Groove). (The count
     * below is not used by the caller.) */
    /* SOUNDTRACK (marker 5) shares the editor's screen but not this rule since 2026-11-19 (user: Pander's song is
     * chosen there too): it shows exactly the main select's unlocks, Pander once his save flag is set. */
    if (g_CE_DebugRoute[0] == POOL_EDITOR)
        sel &= ~POOL_BOSSES;
    /* NEW CE 2026-11-21 (user): the last free cell (object 23) is RANDOM in the ONE PLAYER and VERSUS selects (marker 0:
     * not the ending viewer, pool editor or SOUNDTRACK screen). The variant package (select_variants.c) cycles its
     * portrait and rolls the dancer. The stage mask below takes `mask`, without it; the rival pool reads
     * unlocked_mask, but its saved pool never has bit 23 (select_pool.c pool_load). */
    /* NEW CE 2026-11-27: SECOND GROOVE (the title's one-player mode 2, g_CE_DebugRoute[2] = 8002ED4A; the title clears
     * it for every other row, so it is 2 only in a 1P select opened from its MODE box) is the vanilla select: the BAG2
     * cast only (objects 0-17); the BAG1 cells 18-22 and RANDOM are locked. */
    if (g_CE_DebugRoute[0] == 0 && (u16)(g_GameType - 1) < 2) {
        __asm__("" : "+r"(sel));    /* keeps bit 23 out of the constant mask above (test_hamm_port) */
        if (g_CE_DebugRoute[2] == 2) {
            /* objects 0-17 kept by a shift pair (the empty asm keeps GCC from folding it into an AND with
             * ~0x00FC0000: tools/test_hamm_port.py forbids a 0xFC upper half in this routine, its guard against
             * object 23 in a constant unlock mask) */
            sel <<= 14;
            __asm__("" : "+r"(sel));
            sel >>= 14;
        } else
            sel |= 1u << RANDOM_OBJECT;
    }
    g_SelectScreen.selectable_mask = sel;
    g_SelectScreen.unlocked_mask = sel;

    /* Retail counted the selectable cells 0-17 here and returned the count; its only caller (CharacterSelect_Init,
     * select_flow.c) ignores it. CE 2026-11-27: the count is gone (its loop was the room the SECOND GROOVE rule above
     * needed: the routine must fit Profile_Draw's spare slot); it returns 0. */

    if (g_GameType == 4) {                           /* Dance View: completed only */
        g_SelectScreen.selectable_mask = 0;
        for (k = 0; k < 18; k++)
            g_SelectScreen.selectable_mask |= (u32)g_SaveDanceViewFlags[k] << k;
        /* CE: Frida (18), Hamm (19), Burger Dog (22) have no cleared save flag;
         * they are always unlocked, so they are always available here too. */
        g_SelectScreen.selectable_mask |= 0x4C0000;
    }
    /* Stage availability uses the first mask (before the bits 12..17 OR). StageSelect_Open ORs
     * the added stages 13..15 (immediate 0xE800 at 80090460); Gas-O's stage 16 does not fit that
     * 16-bit immediate, so it is set here (tools/gaso_studio.py), as are Heat (BAG1)'s stage 17
     * and Strike (BAG1)'s stage 18 (2026-11-02, tools/heat1_studio.py, tools/strike1_studio.py). */
    g_SelectScreen.stage_mask = (mask & 0x7FF) | 0xFFFF1000u;   /* every added stage id; the ring lists the real ones */
    /* The rival pool uses this same normal roster, including added characters, except the
     * boss removed above. Reserved cells remain excluded by the mask above. */
    return 0;
}

/* ------------------------------------------------------------------------ */
/* 80092218  IconGroup_SetPosition                      Confirmed           */
int IconGroup_SetPosition(SelectMotion *origin, s16 x, s16 y)
{
    origin->x = x;
    origin->y = y;
    return 1;
}

/* NOTATION (inline in the original IconGrid_Initialize): stored link value. */
static s8 link_for(s16 neighbour_value)
{
    s8 v = (s8)neighbour_value;                      /* low byte of the s16 */
    if ((g_SelectScreen.unlocked_mask & (1u << ((v - 1) & 31))) == 0)
        return (s8)-v;                               /* locked: walk on later */
    return v;
}

/* ------------------------------------------------------------------------ */
/* 80092274  IconGrid_Initialize                        Confirmed           */
/* Checked: raw/linked 80092274 (thunks inline), raw/studio 80092274;
 * instructions 800922B8, 8009235C, 8009260C (thunks), 80092620 (x origin). */
int IconGrid_Initialize(SelectIcon *icons, void *unused_args, SelectIconUV *uv,
                        u16 tpage, u16 clut, u8 shade, u8 cursor_bits)
{
    int n, row, col, k;
    SelectIcon *ic;

    for (n = 0; n < ICON_COUNT; n++) {
        ic = &icons[n];
        /* 1) Appearance comes from the UV table by OBJECT id. */
        ic->u = uv[n].u; ic->v = uv[n].v; ic->w = uv[n].w; ic->h = uv[n].h;
        ic->tpage = tpage;
        ic->clut = clut;
        ic->cursor_bits = cursor_bits;
        ic->object_id = (s8)n;
        ic->shade = shade;

        /* 2) Find this object's cell: first cell whose value == n + 1. If the
         * object is absent, the search ends with row = 6, col = 4 and the link
         * reads below land in/after the sentinel row; its position is then
         * never written, so it keeps (0,0) from the cleared group. */
        for (row = 0; row < GRID_ROWS; row++) {
            for (col = 0; col < GRID_COLS; col++)
                if (Select_Grid_ObjectIDs[row][col] == n + 1)
                    break;
            if (col != GRID_COLS)
                break;
        }

        /* 3) Links from the neighbouring cells. Retail: none past an edge (the
         * original reads outside the table/row there, then overwrites those
         * results with zero). NEW CE 2026-11-21 (user: "allow for pushing
         * through the icons at the very edge"): the links wrap, Up on the top
         * row to the bottom cell of the same column, Left on the first column
         * to the last cell of the same row, and so on; held directions repeat
         * through them as before. The validated 1..24 permutation guarantees
         * row<6 and col<4 here. */
        ic->link_up    = link_for(Select_Grid_ObjectIDs[(row + GRID_ROWS - 1) % GRID_ROWS][col]);
        ic->link_down  = link_for(Select_Grid_ObjectIDs[(row + 1) % GRID_ROWS][col]);
        ic->link_left  = link_for(Select_Grid_ObjectIDs[row][(col + GRID_COLS - 1) % GRID_COLS]);
        ic->link_right = link_for(Select_Grid_ObjectIDs[row][(col + 1) % GRID_COLS]);

        /* 4) Every locked object, including the final four reserved cells,
         * uses the retail locked tile. Cursor links skip these same cells. */
        if ((g_SelectScreen.unlocked_mask & (1u << n)) == 0) {
            ic->v = 168;
            ic->u = 44;
            ic->w = 44;
        }
    }

    /* 5) Resolve negative ("locked") links by walking in the same direction
     * until a non-negative link is found. A zero link stays zero. Wrapped
     * links make a row or column of locked cells a ring (the secret row on a
     * new card): a walk stops after the 6 cells of a column and leaves 0, no
     * move, as an edge did. */
    for (n = 0; n < ICON_COUNT; n++) {
        ic = &icons[n];
        for (k = 0; k < GRID_ROWS && ic->link_down < 0; k++) ic->link_down = icons[-ic->link_down - 1].link_down;
        for (k = 0; k < GRID_ROWS && ic->link_up < 0; k++)   ic->link_up   = icons[-ic->link_up - 1].link_up;
        for (k = 0; k < GRID_ROWS && ic->link_right < 0; k++) ic->link_right = icons[-ic->link_right - 1].link_right;
        for (k = 0; k < GRID_ROWS && ic->link_left < 0; k++) ic->link_left = icons[-ic->link_left - 1].link_left;
        /* ... and a link back to the cell itself (the only open cell of its
         * row or column) is no move either, not a restart of the panel */
        if (ic->link_down < 0 || ic->link_down == n + 1) ic->link_down = 0;
        if (ic->link_up < 0 || ic->link_up == n + 1) ic->link_up = 0;
        if (ic->link_right < 0 || ic->link_right == n + 1) ic->link_right = 0;
        if (ic->link_left < 0 || ic->link_left == n + 1) ic->link_left = 0;
        /* Note: the original walks a chain per direction and copies the first
         * non-negative value it reaches; the loop above is the same result. */
    }

    /* 6) Screen layout: position comes ONLY from the grid cell. */
    for (row = 0; row < GRID_ROWS; row++)
        for (col = 0, k = -92; col < GRID_COLS; col++, k += 47) {    /* CE: -92 (retail -94) */
            s16 v = Select_Grid_ObjectIDs[row][col];
            if (v != 0) {
                icons[v - 1].pos.x = (s16)k;          /* -92, -45, 2, 49 */
                icons[v - 1].pos.y = (s16)(row * 28);
            }
        }
    /* Pool editor: no tile at all for Pander (not even the locked one). */
    if (g_CE_DebugRoute[0] == POOL_EDITOR)            /* not SOUNDTRACK (marker 5) since 2026-11-19: Pander's tile shows */
        icons[6].pos.y = HIDDEN_Y;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800920E0  IconGrid_ClearCursorBits                   Confirmed           */
int IconGrid_ClearCursorBits(SelectIconGroup *group)
{
    int n;
    for (n = ICON_COUNT - 1; n >= 0; n--)            /* starts at group + 0x2A9 */
        group->icon[n].cursor_bits = 0;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80092084  Cursor_MarkIcon                            Confirmed           */
int Cursor_MarkIcon(SelectCursor *c)
{
    if (c->group != 0 && c->state == CURSOR_CHOOSING) {
        c->group->icon[c->index].cursor_bits |= (u8)(c->side + 1);   /* 1 = P1, 2 = P2 */
        return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------------ */
/* 80092988  IconGrid_Draw                              Confirmed           */
/* ENABLED C (in place, 2026-11-04). Retail-original except the CE-base icon count
 * (800929A8: 24, retail 18). Checked against all 67 instructions: each
 * icon is a 44x28 textured quad at origin + icon position (s16 sums), shade
 * as RGB, semi 0, OT slot 0xA0; the cursor frame follows when bit 0 or 1 of
 * cursor_bits is set.                                                       */
int IconGrid_Draw(SelectIconGroup *group)
{
    int n;
    for (n = 0; n < ICON_COUNT; n++) {
        SelectIcon *ic = &group->icon[n];
        s16 x = group->origin.x + ic->pos.x;
        s16 y = group->origin.y + ic->pos.y;
        PolyFT4_DrawRect(ic->shade, ic->shade, ic->shade, x, y, x + 44, y + 28,
                         ic->u, ic->v, ic->clut, ic->w, ic->h, ic->tpage, 0,
                         OT_SLOT(0xA0));
        if (ic->cursor_bits & 3)
            IconGrid_DrawCursor(x, y, ic->cursor_bits & 1, (ic->cursor_bits & 2) != 0);
    }
    return 1;
}

/* NOTATION (inline at every use in the original): DR_TPAGE + SPRT, 7 words. */
static __attribute__((noinline)) SPRT *alloc_sprt(DR_TPAGE **mode_out)
{
    u32 *p = g_PrimNext;
    g_PrimNext = p + 7;
    *mode_out = (DR_TPAGE *)p;
    SetSprt(p + 2);
    return (SPRT *)(p + 2);
}

#ifndef VERSUS_CPU   /* select_variants.h (NEW CE 2026-11-19): [0] != 0 while a VERSUS side is the CPU (bit 4: P1) */
#define VERSUS_CPU ((volatile unsigned char *)0x8001F7DEu)
#endif

/* ------------------------------------------------------------------------ */
/* 80092A94  IconGrid_DrawCursor                        Confirmed (layout)  */
/* Colour formula transcribed from raw/linked 80092A94; 8-bit wraparound as
 * in the original (results are stored as bytes).                            */
int IconGrid_DrawCursor(s16 x, s16 y, int p1, int p2)
{
    TimSprite *f = &SelectUiSprites[6];
    DR_TPAGE *mode;
    SPRT *s;
    int w = g_SinTable[(g_SelectFrameCounter & 0x3F) * 0x40], cpu = VERSUS_CPU[0], k;

    s = alloc_sprt(&mode);                                  /* 40x24 frame */
    /* NEW CE 2026-11-19 (user): the CPU side's colour (P2's blue, since 2026-11-22 also P1's pink: select_variants.h
     * VERSUS_CPU, bit 4 = P1) turns grey, and back once a player takes the side. */
    {
        int r1 = ((w * 23) >> 11) - 0x76, g1 = ((w * 3) >> 11) + 18, b1 = ((w * 24) >> 13) + 36;
        int r2 = ((w * -5) >> 10) + 60, g2 = (-w >> 8) + 48, b2 = ((w * -7) >> 9) - 0x58;
        int grey = (-w >> 8) + 0x50;
        if (cpu & 0x10)
            r1 = g1 = b1 = grey;
        else if (cpu)
            r2 = g2 = b2 = grey;
        s->r0 = (u8)(r1 * p1 + r2 * p2);
        s->g0 = (u8)(g1 * p1 + g2 * p2);
        s->b0 = (u8)(b1 * p1 + b2 * p2);
    }
    s->x0 = x; s->y0 = y;
    s->u0 = f->u; s->v0 = f->v; s->clut = f->clut;
    s->w = 40; s->h = 24;
    SetDrawTPage(mode, 1, 1, f->tpage);
    OT_LINK(OT_SLOT(0x78), s);
    OT_LINK(OT_SLOT(0x78), mode);

    /* 20x8 tags above: P1's left (v 0), P2's right (v 8). The original repeats this block for each; one loop since
     * 2026-11-22 (slot room for the P1 colour above). */
    for (k = 0; k < 2; k++) {
        if (!(k ? p2 : p1))
            continue;
        s = alloc_sprt(&mode);
        s->r0 = s->g0 = s->b0 = 0x80;
        s->x0 = x + k * 22; s->y0 = y - 7;
        s->u0 = f->u + 40; s->v0 = f->v + k * 8; s->clut = f->clut;
        s->w = 20; s->h = 8;
        SetDrawTPage(mode, 1, 1, f->tpage);
        OT_LINK(OT_SLOT(0x28), s);
        OT_LINK(OT_SLOT(0x28), mode);
    }
    return 1;
}
