/* C reconstruction of tools/build_debug_menu.py::generate(), not a new design.
 * DIAGNOSTIC ONLY: compressed payload replacement is not enabled. This makes
 * the controller understandable without pretending it is an editable binary.
 * The extern state/table objects below correspond to generator symbol names.
 */
#include "options.h"
enum { PAGE_MAIN, PAGE_TWEAKS, PAGE_SOUNDTRACK, PAGE_DEBUG, PAGE_STAGE, PAGE_RIVALS };
enum { UP=0x1000, DOWN=0x4000, CROSS=0x40, START=0x800, BACK=0x10 };
typedef struct { u8 page, popup, saved_main_row, choice; } CEOptionsState;
extern CEOptionsState CEOptions;           /* payload symbol state */
extern const char *CEOptionsLabels[3];     /* payload symbol labels */
extern const char *CEOptionsPages[6][5];   /* payload symbol pages */
/* Current tables, including the legacy PAGE_STAGE (no current entry route). */
static const u8 first_row[6] = {0,0,1,0,0,1};
static const u8 last_row[6] = {4,1,4,1,1,2};
static const u8 parent[6] = {0,0,1,0,3,1};
static const u8 parent_row[6] = {0,0,0,0,0,1};
static const u8 row_y[5] = {62,90,118,146,174};
/* Generator values. Studio data edits since 2026-11-09 (tools/options_menus/soundtrack_pages.py):
 * the SOUNDTRACK bits (8009E642..45) are {0,0,0,0} and CEOptionsPages[2][1..4] (8009E5D8..E7) point at
 * the empty string 8009E6BE, so this controller draws no SOUNDTRACK row (the value loop below skips a zero
 * bit) and its popup open/store is a no-op there. CE_SoundtrackPortsUpdate/Dispatch (soundtrack_ports.c,
 * NEW CE code) own the paged rows; this controller still runs the open box's Up/Down choice and Triangle
 * cancel, and draws its choices from the six-entry row-y copy 8009E6E5 (popup choice draw 8009E3B4). */
static const u8 soundtrack_bits[5] = {0,8,4,1,2};
static const u8 rivals_bits[5] = {0,16,32,0,0};
static const char * const values[6][2] = {
    {0,0},{0,0},{"US","JP"},{0,0},{0,0},{"OFF","ON"}
};
void Options_UpdateRetail(void);          /* 80092828 */
void Options_UpdateRetailPopup(void);     /* 800951A0 */
void Options_CloseAudio(void);            /* 800927F4 */
void Options_PrepareMode(void);           /* 8002C9CC, name provisional */
void Options_ResetMode(void);             /* 8001FE24, name provisional */
void Font_DrawText(u8 r,u8 g,u8 b,s16 x,s16 y,u16 palette,int flags,s16 font,const char *text);

static void effect(int id) { Sound_PlayEffect(id,-1,-1,-1); }
static u8 row_bit(int row)
{
    return CEOptions.page == PAGE_SOUNDTRACK ? soundtrack_bits[row] : rivals_bits[row];
}
static void text(const char *s,int x,int y,int palette)
{
    Font_DrawText(128,128,128,x,y,palette,0,1,s);
}
static void item(const char *s,int row,int x)
{
    /* Empty strings are intentional: the wrapper draws rows 3 and 4 each frame. */
    text(s,x,row_y[row],g_OptionsRow == row ? 6 : 5);
}
static void enter(int page)
{
    CEOptions.page = page;
    g_OptionsRow = first_row[page];
    effect(0x201);
}
static void launch(int progression)
{
    Options_CloseAudio(); Options_PrepareMode(); Options_ResetMode();
    OPT_U8(0x8005FC7C) = progression;
    OPT_U8(0x8005FB78 + progression) = 1;
    OPT_U8(0x8005FBB8) = 0;
    OPT_S16(0x8005E6A4) = 1;
    CEOptions.page = 0;
    OPT_S32(0x8005E7B4) = 33;
    OPT_U8(0x80060CC4) = 2;
    OPT_S32(0x80060CC0) = 12;
}
static void block_native_input(void)
{
    OPT_U16(0x8005FD60)=0; OPT_U16(0x8005FD62)=0;
    OPT_U16(0x8005FD68)=0; OPT_U16(0x8005FD6A)=0;
}

/* payload entry: updates input, then renders native frame, then added rows. */
void CEOptions_Update(void)
{
    unsigned pressed = OPT_U16(0x8005FD62) | OPT_U16(0x8005FD6A);
    int page = CEOptions.page, row = g_OptionsRow;
    if (page == PAGE_MAIN) {
        if (!(g_OptionsSubmenu | g_OptionsPopupState | OPT_U8(0x80191AA8) |
              OPT_U32(0x80191BE4)) && (pressed & CROSS) && (row == 3 || row == 4)) {
            CEOptions.saved_main_row = row;
            enter(row == 3 ? PAGE_TWEAKS : PAGE_DEBUG);
            block_native_input();
        }
    } else {
        if (CEOptions.choice == 2) {
            if (Options_TransitionAtPeak()) {
                CEOptions.choice = 0;
                OPT_U8(0x8002ED48) = 2;
                launch(0);
                return;
            }
        } else if (CEOptions.popup) {
            if (pressed & BACK) {
                CEOptions.popup = 0; effect(0x201);
            } else if (pressed & (UP|DOWN)) {
                CEOptions.choice ^= 1; effect(0x200);
            } else if (pressed & (CROSS|START)) {
                u8 bit = row_bit(row), value = OPT_U8(0x8004F687) & ~bit;
                if (CEOptions.choice) value |= bit;
                OPT_U8(0x8004F687) = value;
                CEOptions.popup = 0; effect(0x201);
            }
        } else if (pressed & BACK) {
            CEOptions.page = parent[page];
            g_OptionsRow = CEOptions.page ? parent_row[page] : CEOptions.saved_main_row;
            effect(0x201);
        } else if (pressed & (UP|DOWN)) {
            /* Up wins when both are pressed. Unlike the retail input routines,
             * this path DOES NOT start the cursor pulse or support held repeat. */
            g_OptionsRow = pressed & UP ?
                (row == first_row[page] ? last_row[page] : row-1) :
                (row == last_row[page] ? first_row[page] : row+1);
            effect(0x200);
        } else if (pressed & (CROSS|START)) {
            if (page == PAGE_SOUNDTRACK || page == PAGE_RIVALS) {
                CEOptions.choice = !!(OPT_U8(0x8004F687) & row_bit(row));
                CEOptions.popup = 1; effect(0x201);
            } else if (page == PAGE_TWEAKS) {
                enter(row == 0 ? PAGE_SOUNDTRACK : PAGE_RIVALS);
            } else if (page == PAGE_DEBUG && row == 0) {
                CEOptions.choice = 2; Options_TransitionStart(); effect(0x201);
            } else if (page == PAGE_DEBUG) {
                OPT_U8(0x8002ED48) = 1; launch(0); return;
            } else {
                launch(row == 0 ? 7 : 16); return;
            }
        }
        block_native_input();
    }
    page = CEOptions.page;
    for (row=0;row<3;row++) CEOptionsLabels[row] = CEOptionsPages[page][row];
    Options_UpdateRetail();
    if (g_OptionsSubmenu) return;
    item(CEOptionsPages[page][3],3,94); item(CEOptionsPages[page][4],4,94);
    if (page != PAGE_SOUNDTRACK && page != PAGE_RIVALS) return;
    for (row=1;row<=last_row[page];row++) {
        if (CEOptions.popup && g_OptionsRow == row) continue;
        item(values[page][!!(OPT_U8(0x8004F687) & row_bit(row))],row,312);
    }
    if (CEOptions.popup) {
        int y = row_y[g_OptionsRow];
        text(values[page][0],312,y+3,CEOptions.choice == 0 ? 6 : 5);
        text(values[page][1],312,y+15,CEOptions.choice == 0 ? 5 : 6);
    }
}

/* Rendered before the native panel and after primitive reset. Moving this
 * into CEOptions_Update's trailing drawing changes the GPU layering. */
void CEOptions_PopupHook(void)
{
    Options_UpdateRetailPopup();
    if (CEOptions.popup)
        Options_DrawPopupFrame(304,row_y[g_OptionsRow],42,10,128,128,128,0);
}
int CEOptions_TransitionHook(void)
{
    return CEOptions.choice == 2 ? 0 : Options_TransitionAtPeak();
}
