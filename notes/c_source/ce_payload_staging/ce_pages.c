/* CE Options pages: TWEAKS, SOUNDTRACK, RIVALS, DEBUG, STAGE SELECT.
 *
 * BUILD SOURCE. This file is compiled into the CE Options payload that the
 * loader in Title and Options unpacks to 0x8009DF00 (Studio program
 * "CE Additions/Options/CE Options Pages"). Edit it, save, and run
 * Build Edited C.cmd with Studio open. tools/ce_c_payload.py compiles, links,
 * validates and packs it; the Python side only builds and checks the bytes.
 *
 * Behavior matches the former generator tools/build_debug_menu.py::generate()
 * instruction for instruction in control flow (reviewed 2026-10-22).
 */
#include "options.h"

/* ===== Editable controls ===============================================
 * Screen positions are in PS1 GPU pixels. Rows 0-4 are the five Options list
 * rows; the native list draws labels for rows 0-2, this file draws rows 3-4
 * and the value column. Palette 5 is the normal label color, 6 the
 * highlighted (red) one.
 */

/* Label y of rows 0-4. The build also writes rows 0-2 into the native label
 * table, the native cursor table (y - CEOptions_CursorRise) and VIBRATION's
 * popup y (row 2), so this one table moves the whole list. */
const u8 CEOptions_RowY[5] = {62, 90, 118, 146, 174};

/* Build-time only (not loaded into the game): native cursor dot placement. */
__attribute__((section(".ce_layout"), used)) const s16 CEOptions_CursorX = 70;
__attribute__((section(".ce_layout"), used)) const s16 CEOptions_CursorRise = 2;

#define LABEL_X          94   /* x of the labels this file draws (rows 3-4) */
#define VALUE_X          312  /* x of the value column (US/JP, OFF/ON) */
#define POPUP_FIRST_DY   3    /* first choice's y below the row */
#define POPUP_SECOND_DY  15   /* second choice's y below the row */
#define POPUP_FRAME_DX   (-8) /* popup frame x relative to VALUE_X */
#define POPUP_INNER_W    42   /* popup frame inner size; VIBRATION uses 42x10 */
#define POPUP_INNER_H    10
#define PALETTE_NORMAL   5
#define PALETTE_SELECTED 6
#define TEXT_GRAY        128  /* Font_DrawText color, 128 = unmodulated */
#define SFX_MOVE         0x200
#define SFX_CONFIRM      0x201

/* Pages and their rows. An empty string hides a row. Rows 0-2 of the main page
 * are the retail labels SOUND OPTION, MEMORY CARD and VIBRATION. */
enum { PAGE_MAIN, PAGE_TWEAKS, PAGE_SOUNDTRACK, PAGE_DEBUG, PAGE_STAGE, PAGE_RIVALS, PAGE_COUNT };
#define RETAIL_SOUND_OPTION ((const char *)0x8008F76C)
#define RETAIL_MEMORY_CARD  ((const char *)0x8008F77C)
#define RETAIL_VIBRATION    ((const char *)0x8008F788)
const char * const CEOptions_PageRows[PAGE_COUNT][5] = {
    [PAGE_MAIN]       = {RETAIL_SOUND_OPTION, RETAIL_MEMORY_CARD, RETAIL_VIBRATION, "TWEAKS", "DEBUG"},
    [PAGE_TWEAKS]     = {"SOUNDTRACK", "RIVALS", "", "", ""},
    [PAGE_SOUNDTRACK] = {"SOUNDTRACK", "COMET", "SHORTY", "KITTY-N", "KELLY"},
    [PAGE_DEBUG]      = {"STAGE SELECT", "ENDING VIEWER", "", "", ""},
    [PAGE_STAGE]      = {"ROBO-Z", "PANDER", "", "", ""},   /* legacy page, no current entry route */
    [PAGE_RIVALS]     = {"RIVALS", "RANDOM RIVALS", "ADD SECRETS", "", ""},
};
/* First and last selectable row; parent page for Back and the row selected there. */
static const u8 first_row[PAGE_COUNT]  = {0, 0, 1, 0, 0, 1};
static const u8 last_row[PAGE_COUNT]   = {4, 1, 4, 1, 1, 2};
static const u8 parent[PAGE_COUNT]     = {0, 0, 1, 0, 3, 1};
static const u8 parent_row[PAGE_COUNT] = {0, 0, 0, 0, 0, 1};
/* Saved-setting bit per row in the spare save byte (see SOUNDTRACK_BYTE). */
static const u8 soundtrack_bits[5] = {0, 8, 4, 1, 2};   /* COMET, SHORTY, KITTY-N, KELLY */
static const u8 rivals_bits[5]     = {0, 16, 32, 0, 0}; /* RANDOM RIVALS, ADD SECRETS */
/* Value text for bit clear / bit set. */
static const char * const values[PAGE_COUNT][2] = {
    [PAGE_SOUNDTRACK] = {"US", "JP"},
    [PAGE_RIVALS]     = {"OFF", "ON"},
};
/* DEBUG launches: STAGE SELECT row 0 -> progression 7 (Robo-Z), row 1 -> 16 (Pander). */
#define STAGE_PROGRESSION_ROW0 7
#define STAGE_PROGRESSION_ROW1 16
/* ===== End of editable controls ======================================== */

enum { UP = 0x1000, DOWN = 0x4000, CROSS = 0x40, START = 0x800, BACK = 0x10 };
#define SOUNDTRACK_BYTE OPT_U8(0x8004F687)   /* spare byte inside the saved settings block */
#define VIEWER_FLAG     OPT_U8(0x8002ED48)   /* 1 ending viewer, 2 debug stage select */
#define PAD_NEW_1       OPT_U16(0x8005FD62)
#define PAD_NEW_2       OPT_U16(0x8005FD6A)

/* Runtime state. Starts at zero each time the loader unpacks the payload. */
typedef struct { u8 page, popup, saved_main_row, choice; } CEOptionsState;
CEOptionsState CEOptions_State;   /* choice: popup highlight 0/1, or 2 = Stage Select fade pending */
/* The native main list reads its three label pointers here (patched loads at
 * 80093420/70/BC). Filled every frame from CEOptions_PageRows. */
const char *CEOptions_MainLabels[3] = {RETAIL_SOUND_OPTION, RETAIL_MEMORY_CARD, RETAIL_VIBRATION};

void Options_UpdateRetail(void);          /* 80092828 */
void Options_UpdateRetailPopup(void);     /* 800951A0 */
void Options_CloseAudio(void);            /* 800927F4 */
void Options_PrepareMode(void);           /* 8002C9CC, name provisional */
void Options_ResetMode(void);             /* 8001FE24, name provisional */
void Font_DrawText(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int flags, s16 font, const char *text);

static void effect(int id) { Sound_PlayEffect(id, -1, -1, -1); }
static u8 row_bit(int row)
{
    return CEOptions_State.page == PAGE_SOUNDTRACK ? soundtrack_bits[row] : rivals_bits[row];
}
static void text(const char *s, int x, int y, int palette)
{
    Font_DrawText(TEXT_GRAY, TEXT_GRAY, TEXT_GRAY, x, y, palette, 0, 1, s);
}
static void item(const char *s, int row, int x)
{
    /* Empty strings are intentional: rows 3 and 4 are drawn every frame. */
    text(s, x, CEOptions_RowY[row], g_OptionsRow == row ? PALETTE_SELECTED : PALETTE_NORMAL);
}
static void block_native_input(void)
{
    OPT_U16(0x8005FD60) = 0; OPT_U16(0x8005FD62) = 0;
    OPT_U16(0x8005FD68) = 0; OPT_U16(0x8005FD6A) = 0;
}
static void enter(int page)
{
    CEOptions_State.page = page;
    g_OptionsRow = first_row[page];
    effect(SFX_CONFIRM);
}
static void launch(int progression)
{
    Options_CloseAudio(); Options_PrepareMode(); Options_ResetMode();
    OPT_U8(0x8005FC7C) = progression;
    OPT_U8(0x8005FB78 + progression) = 1;
    OPT_U8(0x8005FBB8) = 0;
    OPT_S16(0x8005E6A4) = 1;
    CEOptions_State.page = PAGE_MAIN;
    OPT_S32(0x8005E7B4) = 33;
    OPT_U8(0x80060CC4) = 2;
    OPT_S32(0x80060CC0) = 12;
}

/* Returns 1 after starting a launch (the frame is not drawn). */
static int page_input(unsigned pressed, int page, int row)
{
    CEOptionsState *st = &CEOptions_State;
    if (st->choice == 2) {
        if (Options_TransitionAtPeak()) {
            st->choice = 0;
            VIEWER_FLAG = 2;
            launch(0);
            return 1;
        }
    } else if (st->popup) {
        if (pressed & BACK) {
            st->popup = 0; effect(SFX_CONFIRM);
        } else if (pressed & (UP | DOWN)) {
            st->choice ^= 1; effect(SFX_MOVE);
        } else if (pressed & (CROSS | START)) {
            u8 bit = row_bit(row), value = SOUNDTRACK_BYTE & ~bit;
            if (st->choice) value |= bit;
            SOUNDTRACK_BYTE = value;
            st->popup = 0; effect(SFX_CONFIRM);
        }
    } else if (pressed & BACK) {
        st->page = parent[page];
        g_OptionsRow = st->page ? parent_row[page] : st->saved_main_row;
        effect(SFX_CONFIRM);
    } else if (pressed & (UP | DOWN)) {
        /* Up wins when both are pressed. Unlike the retail input routines,
         * this path does not start the cursor pulse or support held repeat. */
        g_OptionsRow = pressed & UP ?
            (row == first_row[page] ? last_row[page] : row - 1) :
            (row == last_row[page] ? first_row[page] : row + 1);
        effect(SFX_MOVE);
    } else if (pressed & (CROSS | START)) {
        if (page == PAGE_SOUNDTRACK || page == PAGE_RIVALS) {
            st->choice = (SOUNDTRACK_BYTE & row_bit(row)) != 0;
            st->popup = 1; effect(SFX_CONFIRM);
        } else if (page == PAGE_TWEAKS) {
            enter(row == 0 ? PAGE_SOUNDTRACK : PAGE_RIVALS);
        } else if (page == PAGE_DEBUG && row == 0) {
            st->choice = 2; Options_TransitionStart(); effect(SFX_CONFIRM);
        } else if (page == PAGE_DEBUG) {
            VIEWER_FLAG = 1; launch(0); return 1;
        } else {
            launch(row == 0 ? STAGE_PROGRESSION_ROW0 : STAGE_PROGRESSION_ROW1); return 1;
        }
    }
    block_native_input();
    return 0;
}

/* Options update for game state 21 (entered through CEOptions_Loader). Handles
 * the added pages' input, runs the native update with this page's labels,
 * then draws rows 3-4 and the value column. */
__attribute__((section(".text.ce_entry")))
void CEOptions_Update(void)
{
    CEOptionsState *st = &CEOptions_State;
    unsigned pressed = PAD_NEW_1 | PAD_NEW_2;
    int page = st->page, row = g_OptionsRow;
    if (page == PAGE_MAIN) {
        if (!(g_OptionsSubmenu | g_OptionsPopupState | OPT_U8(0x80191AA8) | OPT_U32(0x80191BE4))
                && (pressed & CROSS) && (row == 3 || row == 4)) {
            st->saved_main_row = row;
            enter(row == 3 ? PAGE_TWEAKS : PAGE_DEBUG);
            block_native_input();
        }
    } else if (page_input(pressed, page, row)) {
        return;
    }
    page = st->page;
    for (row = 0; row < 3; row++) CEOptions_MainLabels[row] = CEOptions_PageRows[page][row];
    Options_UpdateRetail();
    if (g_OptionsSubmenu) return;
    item(CEOptions_PageRows[page][3], 3, LABEL_X);
    item(CEOptions_PageRows[page][4], 4, LABEL_X);
    if (page != PAGE_SOUNDTRACK && page != PAGE_RIVALS) return;
    for (row = 1; row <= last_row[page]; row++) {
        if (st->popup && g_OptionsRow == row) continue;
        item(values[page][(SOUNDTRACK_BYTE & row_bit(row)) != 0], row, VALUE_X);
    }
    if (st->popup) {
        int y = CEOptions_RowY[g_OptionsRow];
        text(values[page][0], VALUE_X, y + POPUP_FIRST_DY, st->choice == 0 ? PALETTE_SELECTED : PALETTE_NORMAL);
        text(values[page][1], VALUE_X, y + POPUP_SECOND_DY, st->choice == 0 ? PALETTE_NORMAL : PALETTE_SELECTED);
    }
}

/* Replaces the Options update's call to the retail popup routine (80092864).
 * Runs after primitive reset and before the panel, so the frame sits above
 * the panel like VIBRATION's; moving it changes the GPU layering. */
void CEOptions_PopupHook(void)
{
    Options_UpdateRetailPopup();
    if (CEOptions_State.popup)
        Options_DrawPopupFrame(VALUE_X + POPUP_FRAME_DX, CEOptions_RowY[g_OptionsRow],
                               POPUP_INNER_W, POPUP_INNER_H, TEXT_GRAY, TEXT_GRAY, TEXT_GRAY, 0);
}

/* Replaces the native list's transition query (80093364) so a pending Stage
 * Select fade does not open SOUND OPTION; page_input owns that exit. */
int CEOptions_TransitionHook(void)
{
    return CEOptions_State.choice == 2 ? 0 : Options_TransitionAtPeak();
}
