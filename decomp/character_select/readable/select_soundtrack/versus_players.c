/*
 * versus_players.c -- NEW CE CODE (not a decompilation): who plays each side of the VERSUS character select.
 * Included by select_soundtrack.c: its functions are placed in that package's resident gaps (q, r, s, t: RAM the select
 * leaves unused, filled by Soundtrack_SelectPreload in the ONE PLAYER, VERSUS and SOUNDTRACK selects), and entered
 * from CE_DebugSelect_Update (versus_cpu.c, 800A8C00, every select before CharacterSelect_Update) in VERSUS only, as
 * Versus_Update, first in gap s (tools/select_soundtrack.py VS_UPDATE_AT).
 *
 * History: round 7 (2026-11-19) made VERSUS playable with one controller, P2 the CPU while controller 2 was missing;
 * 2026-11-20 the back-out to the CPU's pick; 2026-11-22 (user, two requests):
 *   "Ensure that even when a second controller [is in], the second player appears as a cpu on the 2 player css until a
 *   input from the second player is detected. The second cursor and portrait shouldn't appear until either the first
 *   players character is selected (cpu), or the second controller input is detected (human player). When either of
 *   these happens, the second portrait grows to show comets color and portrait. The default background color (when the
 *   second player is [not there]) should be the default blue (that's behind the CSS). When the 2nd controller input is
 *   confirmed in the game, the standard confirm sound that is already in the sound bank should be emitted. When the
 *   cursor is a cpu, the cursor text should say "CPU" in the same Tengoku mix font, size, and color. After choosing a
 *   cpus difficulty (Easy, Normal, or Mix), another box appears (in the same style) titled "CPU LEVEL" (ensure the
 *   sizing works). By default, the cursor is selected on 30. But the options range from 10-90. The selected cpu level
 *   should override the debug menu's cpu level choice."
 *   "Square should be the button to revert the player character back to a CPU, even for player 1. [...] The square
 *   button only works when selecting a character, not when the the character is already confirmed. No controller hint
 *   is needed as of now."
 *
 * State, VERSUS_CPU[0] (select_variants.h; resident byte 8001F7DE): bits 0..3 V_HUMAN (both sides are players),
 * V_CPU (the CPU side, steered by the other player once that player has decided), V_LOCKED (the CPU's dancer, command
 * mode and level chosen: its CPU LEVEL override set for the match), V_WAITING (P2 hidden, every select's start); bit 4
 * V_P1: the CPU side is P1 (else P2). [1]: the CPU side's override before the lock (0xFF: OFF, the DEBUG value), put
 * back when the CPU's dancer is open again or the next select starts (versus_cpu.c). The match reads [0] == 2 (P2 the
 * locked CPU: controller 1 alone is needed, tools/versus_cpu_pad_check.py); a P1 CPU needs controller 2's player, so
 * both pads are in and the retail check stays.
 *
 * Rules, each VERSUS frame before CharacterSelect_Update:
 *   - the CPU side's own controller (status 0, a digital or analog pad) pressing any button before the lock: that side
 *     is a player again (the press only joins);
 *   - Square on a player's own pad while its cursor is choosing, both sides being players: that side is the CPU (the
 *     other player then picks for it after its own pick: command mode, then the CPU LEVEL box);
 *   - waiting: P1's decided dancer makes P2 the CPU;
 *   - the CPU's cursor decided: locked, its override = the level its CPU LEVEL box chose (the cursor's byte +1D,
 *     stage_id, which only the stage cursor uses), over any DEBUG > CPU LEVEL value. That level is also kept in the
 *     save tail (Song_Ram + 4, byte SONG_CPU_LEVEL: tools/soundtrack_songs.py CPU_LEVEL_AT; the card stores the tail in
 *     each record, soundtrack_pick.c), and every select opens both boxes on it (30 when never set; user 2026-11-22:
 *     "Ensure that the selected cpu level persists through saves"); a level changed in this select is written to the
 *     card at the exit fade's dark frame (save(), as the SOUNDTRACK screen does).
 * Pads (route): while the player has decided on the grid, its controller steers the CPU (Triangle on the CPU's grid
 * steps the player back); on the stage select (and while the icons fly back) the player's back button is the CPU's, so
 * the native stage select returns the CPU's cursor; otherwise the CPU side's pad words are cleared.
 * Screen (versus_ui): P2 waiting is an inactive cursor (SelectState_Choosing neither draws its panel nor marks its icon;
 * anim_timer 0 keeps CharacterSelect_TryCommit from committing P1 alone) whose panel slot sits at the screen's right
 * edge, so PanelBackground_Draw's blue bands reach it; joining, P2 starts on Comet (since 2026-11-23 on its last VERSUS
 * dancer when it has one: select_variants.c VS_LAST), its portrait and panel colour
 * growing from the panel's centre over GROW_FRAMES, then the native wipe-in; a side taken by a player or handed to the
 * CPU plays the confirm sound (0x201, CharacterCursor_Input's); the CPU LEVEL box (vs_box, vs_draw) replaces the CPU's
 * command box once its difficulty is chosen; the CPU side's grid tag says CPU and its tags (grid and portrait) are grey
 * (tags).
 */

#define VCPU             ((u8 *)LINKED_VERSUS_CPU)
#define PLAYER_CHAR(k)   RAM(s32, LINKED_PLAYER_CHARACTER + (k) * 4)   /* g_PlayerCharacter: SelectCursors_Setup's cells */
#define PADW(k)          ((u16 *)LINKED_PAD + (k) * 4)       /* side k's pad words: [0] held, [1] newly pressed */
#define PAD_STATUS(k)    RAM(u16, LINKED_PAD_STATUS + (k) * 2) /* g_PadStatus[k] (Pad_Read): status | type << 8 */
#define V_HUMAN          0
#define V_CPU            1
#define V_LOCKED         2
#define V_WAITING        3
#define V_P1             0x10
#define C_INACTIVE       0        /* SelectCursorState */
#define C_CHOOSING       1
#define C_COMMAND        2
#define C_DECIDED        3
#define S_SETUP          0        /* SelectScreenStateId */
#define S_BACK           4
#define UI_COMMAND_BOX   ((TimSprite *)0x800969D0)            /* SelectUiSprites[9]: the command (difficulty) box */
#define BOX_W            112
#define BOX_H            56
#define BOX_Y0           99       /* CommandModeLabel_Draw: x side * 364 + 19, y 99 */
#define TITLE_Y          3        /* the header lettering's first row in the box (COMMAND's) */
#define VALUE_Y          28       /* the middle value's top: NORMAL's row; the others 14 rows above and below */
#define VALUE_STEP       14
#define PORTRAIT_SLOT    ((const TimSprite *)0x800A2930)      /* Select_PortraitSprites[1]: P2's portrait in VRAM */
#define PANEL_COLOURS    ((const u32 *)0x800A2E80)            /* Select_PanelColors: r, g, b, 0 */
#define COMET            2
#define GROW_FRAMES      8
#define WAIT_X           512      /* P2's panel x while it waits (1P puts an idle P2 there) */
#define HOME_X           360      /* its VERSUS place (PanelSlot_X_BySide[2]) */
#define CENTRE_X         436      /* the panel's centre: 360 + 152 / 2 */
#define CENTRE_Y         120
#define LEVEL_FIRST      30
#define LEVEL_REPEAT     15       /* frames per step while Up/Down are held (CommandMode_Input repeats after 15) */
#define XY(x, y)         ((u32)(y) << 16 | (u16)(x))

int Portrait_Upload(SelectCursor *c);                         /* 80092100, Character Select */
/* GCC 12 threads branchy code into copies of its paths even at -Os (these functions were 1.5x to 2x larger) */
#define COMPACT __attribute__((optimize("Os", "no-thread-jumps", "no-tree-dominator-opts", "no-tree-vrp", "no-shrink-wrap")))

/* A POLY_FT4 (brightness 0x80) from corner xy0 to corner xy1 (XY) showing texels uv (u | v << 8) to uv + wh (w | h << 8,
 * u + w <= 255); ct = clut | tpage << 16, subtractive when the tpage's blend bits are set (the command box's). */
static COMPACT GAP("c") void quad(u32 xy0, u32 xy1, int uv, int wh, u32 ct, u32 *ot)
{
    u32 *p = prim(9, ot);
    p[1] = ct & 0x00600000u ? 0x2E808080u : 0x2C808080u;
    p[2] = xy0;
    p[3] = ct << 16 | uv;
    p[4] = (xy0 & 0xFFFF0000u) | (xy1 & 0xFFFF);
    p[5] = (ct & 0xFFFF0000u) | (uv + (wh & 0xFF));
    p[6] = (xy1 & 0xFFFF0000u) | (xy0 & 0xFFFF);
    p[7] = uv + (wh & 0xFF00);
    p[8] = xy1;
    p[9] = uv + wh;
}

/* The tags' palettes and texels, every VERSUS frame, as GPU image loads (GP0 A0) and VRAM copies (GP0 80) in the
 * portraits' slot 0x190, before the tags (0x28) draw; GP0 01 then clears the texture cache (without it the grid tags
 * kept the cached CLUT, runtime 2026-11-19). Each side's entries (runtime/tag_clut_probe.py 2026-11-19 for P2; the
 * sheets' own pixels for P1, tools/versus_level_art.py) take the sheet's colours, or grey of the same brightness order
 * while that side is the CPU (P2 also while it waits): the portrait tags' CLUT (512,481) entries 1..10 (P1's red streak
 * 1, 3, 6, 8; P2's blue 4, 9) and the grid tags' (528,485) entries 2..9 (P1's tag 2, 5, 8; P2's 3, 4, 6). Then each grid
 * tag's texels: its CPU tag while its side is the CPU, else its retail tag again. Until 2026-11-22 tag_colours (P2's
 * colours only). Since 2026-11-22 (user: "the 2p should say CPU on its cursor on its portrait") the portrait emblems too:
 * the CPU side's "Cpu" (Tengoku Mix C and u with the emblem's own p, tools/cpu_emblem_art.py), else the retail one. The
 * sheet words are the disc's: a change to the select UI sheet's palettes must update them. */
static const u16 tag_sheet[18] __attribute__((section(".rodata.gap.q"))) = {
    0x0407, 0x1084, 0x080F, 0x48C0, 0x397A, 0x0C17, 0x2D6B, 0x101F, 0x7520, 0x01B0,   /* portrait 1..10 */
    0x51DF, 0x69D2, 0x6D2C, 0x28B6, 0x7B5A, 0x1A7A, 0x673F, 0x1F3F };                /* grid 2..9 */
static const u16 tag_grey[18] __attribute__((section(".rodata.gap.r"))) = {   /* gap r since 2026-11-23 (q's room) */
    0x1084, 0, 0x2108, 0x2529, 0, 0x318C, 0, 0x4210, 0x4210, 0,
    0x4E73, 0x4E73, 0x39CE, 0x39CE, 0x6F7B, 0, 0x6F7B, 0 };
#define TAG_P1           (1u << 0 | 1u << 2 | 1u << 5 | 1u << 7 | 1u << 10 | 1u << 13 | 1u << 16)
#define TAG_P2           (1u << 3 | 1u << 8 | 1u << 11 | 1u << 12 | 1u << 14)

static COMPACT GAP("t") void tags(int v)
{
    u32 *p = prim(32, OT(0x190)), grey = (v & V_P1 ? TAG_P1 : v ? TAG_P2 : 0);
    u16 *h = (u16 *)&p[4];
    int k;

    p[1] = 0xA0000000u;
    p[2] = 481u << 16 | (512 + 1);
    p[3] = 1u << 16 | 10;
    p[9] = 0xA0000000u;
    p[10] = 485u << 16 | (528 + 2);
    p[11] = 1u << 16 | 8;
    for (k = 0; k < 18; k++, h++) {
        if (k == 10)
            h += 6;                                   /* words 9..11: the second load's command */
        *h = grey >> k & 1 ? tag_grey[k] : tag_sheet[k];
    }
    p[16] = p[20] = 0x80000000u;
    p[17] = VS_TAG_SRC + (v & V_P1 ? 0 : 0x80000);
    p[21] = VS_TAG_SRC + (v && !(v & V_P1) ? 0x100000 : 0x180000);
    p[18] = VS_TAG_DST;
    p[22] = VS_TAG_DST + 0x80000;
    p[19] = p[23] = VS_TAG_SIZE;
    p[24] = p[28] = 0x80000000u;                      /* the portrait emblems: "Cpu" or the retail "1p" / "2p" */
    p[25] = v & V_P1 ? VS_EMBLEM_CPU1 : VS_EMBLEM_1P;
    p[29] = v && !(v & V_P1) ? VS_EMBLEM_CPU2 : VS_EMBLEM_2P;
    p[26] = VS_EMBLEM_DST;
    p[30] = VS_EMBLEM_DST + 0x1C0000;
    p[27] = p[31] = VS_EMBLEM_SIZE;
    p[32] = 0x01000000u;
}

/* grow 1..8: P2's portrait (uploaded at the join: Comet's, or since 2026-11-23 its last VERSUS dancer's) and that dancer's
 * panel colour, grow / 8 of their size about the panel's centre, in front of the blue bands (0x140) and behind the grid. level 10..90 (0: closed): the CPU LEVEL box at
 * x over open / 8 of its height, then its title and the level with the one before and after it: the retail command box
 * with VS_BLANK_CLUT (its words and header ink turned into the interior and the teal), the title in the header's
 * lettering, the values in NORMAL's (tools/versus_level_art.py); CLUT row 0 shows NORMAL's inks yellow on red, row 1
 * grey. */
COMPACT __attribute__((noinline, section(".text.gap.q.first"))) void Soundtrack_VersusDraw(u32 grow, u32 level, u32 open, int x, int v)
{
    const TimSprite *t = PORTRAIT_SLOT;
    int w = 76 * grow >> 3, h = 120 * grow >> 3, k, n, y;
    u32 art;

    tags(v);
    if (grow) {
        quad(XY(CENTRE_X - w, CENTRE_Y - h), XY(CENTRE_X + w, CENTRE_Y + h), t->u | t->v << 8, 152 | 240 << 8,
             t->clut | t->tpage << 16, OT(0x100));
        flat_rect(CENTRE_X - w, CENTRE_Y - h, CENTRE_X + w, CENTRE_Y + h, PANEL_COLOURS[(u8)CURSORS[1].index], OT(0x108));
    }
    if (!level)
        return;
    t = UI_COMMAND_BOX;
    h = open * (BOX_H / 8);
    quad(XY(x, BOX_Y0 + ((BOX_H - h) >> 1)), XY(x + BOX_W, BOX_Y0 + ((BOX_H + h) >> 1)), t->u | t->v << 8,
         BOX_W | BOX_H << 8, VS_BLANK_CLUT | (t->tpage | 0x40) << 16, OT(0x28));
    if (h < BOX_H)
        return;
    art = t->clut | VS_ART_TPAGE << 16;
    quad(XY(x + (BOX_W - VS_TITLE_W) / 2, BOX_Y0 + TITLE_Y), XY(x + (BOX_W + VS_TITLE_W) / 2, BOX_Y0 + TITLE_Y + VS_TITLE_H),
         VS_TITLE_V << 8, VS_TITLE_W | VS_TITLE_H << 8, art, OT(0x20));
    x += (BOX_W - VS_VALUE_W) / 2;
    for (k = -1; k <= 1; k++) {                       /* the level, the one before and the one after */
        n = level / 10 + k;
        if (n < 1 || n > 9)
            continue;
        y = BOX_Y0 + VALUE_Y + k * VALUE_STEP;
        quad(XY(x, y), XY(x + VS_VALUE_W, y + 10), (n - 1) * VS_VALUE_W | VS_DIGITS_V << 8, VS_VALUE_W | 10 << 8,
             art + (k != 0) * 64, OT(0x20));
    }
}

/* The pads while a side is the CPU: see the header. */
static COMPACT GAP("s") void route(int side, int state)
{
    SelectCursor *c = CURSORS;
    u16 *s = PADW(side), *h = PADW(side ^ 1);

    if (state == SELECT_STAGE || state == S_BACK) {
        s[1] = h[1] & (PAD_TRIANGLE | PAD_CIRCLE);
        h[1] &= ~(PAD_TRIANGLE | PAD_CIRCLE);
        s[0] = 0;
        return;
    }
    if (state == SELECT_CHOOSING && c[side ^ 1].state == C_DECIDED) {
        if (c[side].state != C_CHOOSING || !(h[1] & PAD_TRIANGLE)) {
            s[0] = h[0];
            s[1] = h[1];
            h[0] = h[1] = 0;
            return;
        }
        c[side ^ 1].state = C_CHOOSING;               /* Triangle on the CPU's grid: the player steps back */
        c[side ^ 1].command_mode = 0;
        Portrait_Upload(&c[side ^ 1]);
        h[1] &= ~PAD_TRIANGLE;
    }
    s[0] = s[1] = 0;
}

/* The select's exit fade (a match or the title), at its dark frame: a CPU level changed in this select goes to the card
 * now, as the SOUNDTRACK screen saves its weights (save(); st.snapshot: the tail on entry, taken by update()). */
static COMPACT GAP("c") void vs_save(void)
{
    if (SCREEN.exiting && SCREEN.fade_timer >= 16 && !st.saved) {
        st.saved = 1;
        /* 2026-11-25 (user: the difficulty "persists through the game like the previous selected character and cpu
         * difficulty"): any of the VERSUS bytes (CPU level 52, last dancers 53/54, difficulties 55), not the level alone;
         * one word (TAIL + 52 is Song_Ram + 56, and the snapshot is word aligned) */
        if (*(const u32 *)&TAIL[SONG_CPU_LEVEL] != *(const u32 *)&st.snapshot[SONG_CPU_LEVEL])
            save();
    }
}

/* NEW CE 2026-11-23 (user: "the previous selected character in versus mode should persist when going back into the
 * versus screen"): the save tail's SONG_VS_LAST bytes (tools/soundtrack_songs.py VS_LAST_AT) hold each side's last
 * VERSUS cell + 1 (0: none yet). setup: the select's setup frame, before SelectCursors_Setup places the cursors from
 * g_PlayerCharacter (which the other modes overwrite): each kept cell goes there (a card's unlocks never close again,
 * and the cells come with that card's tail). Else (the stage select, both
 * sides decided): the cells are kept (RANDOM's too: it rolls only at the exit): vs_open and vs_keep, in gaps c and e
 * (row 212, loaded with every select): gap s had no room. */
static COMPACT GAP("c") void vs_open(void)
{
    u8 *t = &TAIL[SONG_VS_LAST];
    unsigned k, n;

    for (k = 0; k < 2; k++)
        if ((n = t[k] - 1u) < 24)
            PLAYER_CHAR(k) = (s32)n;
}

static COMPACT GAP("e") void vs_keep(SelectCursor *c)
{
    u8 *t = &TAIL[SONG_VS_LAST];

    t[0] = (u8)(c[0].index + 1);
    t[1] = (u8)(c[1].index + 1);
}

/* o: the CPU LEVEL override bytes (800527FC: [0] P1, [1] P2; 0xFF = OFF), from versus_cpu.c. */
/* NEW CE 2026-11-25 (user: picking a random stage "spoils the selected characters portrait and stage, de render stage
 * preview only when random stage is selected"): once the RANDOM stage is chosen (the stage cursor decided on the ring's
 * RANDOM slot) StageCursor_Input stops cycling and the preview would show the real stage until the screen is black.
 * The preview's sprite record gets height 0 then (StagePanel_DrawPreview draws no picture; its border lines meet in one
 * pulsing line), and its own 60 otherwise (the 186 x 60 slot; the record is select-overlay data, reloaded with every
 * select). Versus_Update runs every VERSUS frame before CharacterSelect_Update draws the preview. No room for a drawn
 * cover in the gaps (2026-11-25). */
static COMPACT GAP("t") void stage_cover(int state)
{
    const SelectCursor *c = &CURSORS[2];
    ((TimSprite *)PREVIEW_SPRITE)->h = (u8)c->index == STAGE_RING_RANDOM_SLOT && (c->state == C_DECIDED || state == 5) ? 0 : 60;
}

COMPACT __attribute__((noinline, section(".text.gap.s.first"))) void Versus_Update(u8 *o)
{
    SelectCursor *c = CURSORS;
    u8 *v = VCPU;
    int state = SCREEN.state, side = v[0] & V_P1 ? 0 : 1, mode = v[0] & 0xF, k;
    u16 *p;

    if (mode == V_LOCKED && c[side].state == C_CHOOSING) {   /* the CPU's dancer open again (backed out of the stage) */
        o[side] = v[1];
        mode = V_CPU;
    }
    if (state == S_SETUP) {                           /* every select: P2 waits, hidden */
        mode = V_WAITING;
        side = 1;
        k = TAIL[SONG_CPU_LEVEL];                     /* both CPU LEVEL boxes open on the last level chosen */
        c[0].stage_id = c[1].stage_id = (unsigned)(k - 10) <= 80 ? k : LEVEL_FIRST;
        vs_open();                                    /* the last VERSUS dancers (2026-11-23) */
    }
    if (state == SELECT_STAGE)
        vs_keep(c);
    stage_cover(state);                               /* 2026-11-25: no stage preview under a chosen RANDOM */
    p = PADW(side);
    k = PAD_STATUS(side);
    if ((mode & 1) && p[1] && !(k & 0xFF) && (0x90 >> (k >> 12) & 1)) {
        mode = V_HUMAN;                                 /* the CPU side's own controller: its player again */
        p[0] = p[1] = 0;
    }
    for (k = 0; k < 2 && mode == V_HUMAN; k++)          /* Square while choosing: that side to the CPU */
        if ((PADW(k)[1] & PAD_SQUARE) && c[k].state == C_CHOOSING) {
            side = k;
            mode = V_CPU;
            PADW(k)[1] = 0;
        }
    if (mode == V_WAITING && c[0].state == C_DECIDED)
        mode = V_CPU;                                   /* P1 chosen: the CPU takes P2 */
    if (mode == V_CPU && c[side].state == C_DECIDED) {
        mode = V_LOCKED;                                /* its dancer, command mode and CPU LEVEL chosen */
        v[1] = o[side];
        o[side] = TAIL[SONG_CPU_LEVEL] = c[side].stage_id;   /* kept in the save tail: the card keeps it */
    }
    v[0] = (u8)(mode ? mode | (side ? 0 : V_P1) : 0);
    if (mode)
        route(side, state);
    vs_save();
}
