/* Options > TWEAKS > SOUNDTRACK: paged song rows (2026-11-09; first version, one Kelly (1G) row, 2026-11-07).
 * New CE code.
 *
 * The page lists a PAGE row and up to four songs. Logical cursor rows (g_OptionsRow, 0x80191AD5):
 *   1      PAGE n          y 62        Cross/Start arms it; while armed Left/Right change the page (wrapping)
 *                                      and the yellow selector arrows show beside the number; Cross/Start,
 *                                      Triangle or Up/Down disarm it.
 *   2..5   song rows       y 90..174   Cross/Start opens the US/JP box on the row's current value.
 * Every page reuses rows 2..5 for its own songs, so the native SOUNDTRACK machinery keeps working by row:
 * the cursor (CE_MenuDispatch draws it at row - 1), the popup frame (CE_MenuPopupHook, 62 + (row - 1) * 28),
 * and the box's US/JP choices, which the packed controller (CE Options Pages) draws from its six-entry row-y
 * table (62..202, then CE_MenuText's -28) and toggles with Up/Down; Triangle cancels the box there.
 * This wrapper owns the rest of the page: navigation (Up/Down wrap within the page, PAGE row included),
 * opening the box on the row's value, storing the confirmed choice and closing the box, and the labels and
 * values. The packed controller draws no SOUNDTRACK row any more: its page-2 label pointers are the empty
 * string and its SOUNDTRACK bit table is zero (tools/options_menus/soundtrack_pages.py), so its value loop
 * skips every row and its own open/store would be a no-op even if it saw a key.
 *
 * Songs: the native four (COMET, SHORTY, KITTY-N, KELLY, the JP-theme bits of save +0x47 in the expanded 0x94
 * layout: Studio 8004F687 = old +0x37, which the save relink retargets to +0x47 for every absolute reader such as
 * the XA swap at 8002ECF4; this file addresses the block through the relinked base pointer, so it must use the
 * expanded offset. +0x37 here is cleared[24], Strike (1G); fixed 2026-11-18, notes/soundtrack_tweaks_offset_20261118/HANDOFF.md),
 * then the registry's port songs (generated soundtrack_rows.h, tools/options_menus/soundtrack_rows.py: bit
 * stage.alt_bit of save +0x3B, which roster.c Roster_StageLoad reads). The page is UI state only; entering
 * SOUNDTRACK shows page 1 with the cursor on the PAGE row (first_row of the page, unchanged).
 * The save block is addressed through the remapping allocation's pointer word (800A37E0), which the relinker
 * moves with g_Save, as widescreen_menu.c does.
 *
 * Arrows: the Japanese BAG2 character-select arrow that the Controller Remap P1/P2 selector draws (CE Options
 * Menus 800A3600, a 24x12 TIM: left arrow and its reflection; pixels (960,304), CLUT (960,502);
 * notes/controller_remap_players_20261028/japanese_arrows). This page uploads it on entry and draws it as
 * that selector does, at the same x (288 / 350) and before the panel.
 *
 * Linked into CE Options Menus 800A6600..800A6DEF (the unused tail of the DEBUG heading's original TIM
 * slot). Wraps the update/dispatch chain (previous: WIDESCREEN, then DEBUG CPU LEVEL, Controller Remap and
 * the CE submenus). */
#include "options_style.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(a) (*(volatile u8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define STATE ((volatile u8 *)0x8009E58C)   /* CE Options: page, popup open, saved row, choice */
#define ROW B(0x80191AD5)                   /* Options cursor row */
#define TRANSITION W(0x80191BE4)            /* native panel flash active */
#define PAD1_NEW H(0x8005FD62)
#define PAD2_NEW H(0x8005FD6A)
#define OT_CONTENT (*(void **)0x8006EE74)   /* the Controller Remap page's content sprites */
enum { SOUNDTRACK_PAGE = 2, PAGE_ROW = 1, FIRST_SONG = 2, PER_PAGE = 4 };
enum { LABEL_X = 94, VALUE_X = OPTIONS_VALUE_X, ARROW_LEFT_X = 288, ARROW_RIGHT_X = 350, ARROW = 12 };
enum { PAD_UP = 0x1000, PAD_RIGHT = 0x2000, PAD_DOWN = 0x4000, PAD_LEFT = 0x8000,
       PAD_BACK = 0x0010, PAD_OK = 0x0840 /* Cross | Start */ };
enum { SAVE_TWEAKS = 0x47, SAVE_PORTS = 0x3B };   /* expanded (0x94) layout offsets from the relinked base */

typedef struct { const char *label; u8 offset, bit; } Song;

extern u8 *volatile save;   /* g_Save, through the remapping allocation's pointer word */
extern void PreviousUpdate(void), PreviousDispatch(void (*)(void));
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);
extern void LoadImage(const short *,const void *);
extern void DrawScaled(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,void *);
/* CE Options Pages strings (the labels the packed controller drew before 2026-11-09) */
extern const char CE_SoundtrackComet[], CE_SoundtrackShorty[], CE_SoundtrackKittyN[], CE_SoundtrackKelly[];
extern const u8 CE_SelectorArrowTim[];   /* CE Options Menus 800A3600 */

#include "soundtrack_rows.h"
static const Song songs[] = {
    { CE_SoundtrackComet, SAVE_TWEAKS, 0x08 },
    { CE_SoundtrackShorty, SAVE_TWEAKS, 0x04 },
    { CE_SoundtrackKittyN, SAVE_TWEAKS, 0x01 },
    { CE_SoundtrackKelly, SAVE_TWEAKS, 0x02 },
    SOUNDTRACK_PORT_SONGS
};
enum { SONGS = sizeof songs / sizeof songs[0], PAGES = (SONGS + PER_PAGE - 1) / PER_PAGE };
static const char *const value[2] = { "US", "JP" };
static const char page_label[] = "PAGE";
static char page_digit[2] = "1";
/* Font 1 widths of '1'..'9' (glyph table 800522BC): the digit is centred between the arrows. */
static const u8 digit_width[9] = { 11, 15, 16, 17, 15, 17, 17, 16, 16 };

static u8 page, armed, last_state;

#define NOINLINE __attribute__((noinline))
static NOINLINE int songs_on_page(void) { int n = SONGS - page * PER_PAGE; return n < PER_PAGE ? n : PER_PAGE; }
static NOINLINE const Song *song_at(int row) { return &songs[page * PER_PAGE + row - FIRST_SONG]; }
static NOINLINE int is_jp(const Song *s) { return !!(save[s->offset] & s->bit); }
static NOINLINE void swallow(u16 bits) { PAD1_NEW &= ~bits; PAD2_NEW &= ~bits; }
static NOINLINE void sound(int id) { Effect(id,-1,-1,-1); }
static int row_y(int row) { return 62 + (row - 1) * 28; }
static NOINLINE void text(int x, int row, int selected, const char *s)
{
    Text(128,128,128,x,row_y(row),selected ? 6 : 5,0,1,s);
}

static void enter(void)
{
    /* The texels and CLUT match what the Controller Remap page uploads there, so no texture-cache line
     * can hold other data for them (only that page and this one draw from (960,304) / CLUT (960,502)). */
    const u8 *tim = CE_SelectorArrowTim;
    page = armed = 0;
    LoadImage((const short *)(tim + 12), tim + 20);
    LoadImage((const short *)(tim + 56), tim + 64);
}

static void navigate(u16 keys, int row)
{
    int last = FIRST_SONG - 1 + songs_on_page();
    if (keys & (PAD_UP | PAD_DOWN)) {
        armed = 0;
        if (keys & PAD_UP) row = row <= PAGE_ROW ? last : row - 1;
        else row = row >= last ? PAGE_ROW : row + 1;
        ROW = row;
        sound(0x200);
    } else if (row == PAGE_ROW) {
        if (keys & PAD_OK) { armed = !armed; sound(0x201); }
        else if (armed && (keys & PAD_BACK)) { armed = 0; sound(0x201); }
        else if (armed && (keys & (PAD_LEFT | PAD_RIGHT))) {
            page = keys & PAD_RIGHT ? (page + 1 == PAGES ? 0 : page + 1) : (page ? page - 1 : PAGES - 1);
            sound(0x200);
        }
    } else if (keys & PAD_OK) {
        /* Open the box on the row's current value (the packed controller's bits are zero here). */
        STATE[3] = is_jp(song_at(row));
        STATE[1] = 1;
        sound(0x201);
    }
}

void CE_SoundtrackPortsUpdate(void)
{
    int state = STATE[0];
    if (state == SOUNDTRACK_PAGE && last_state != SOUNDTRACK_PAGE) enter();
    last_state = state;
    if (state == SOUNDTRACK_PAGE && !TRANSITION) {
        u16 keys = PAD1_NEW | PAD2_NEW;
        int row = ROW;
        if (!STATE[1]) {
            /* Triangle leaves SOUNDTRACK (packed controller) unless it disarms the PAGE row. */
            u16 owned = PAD_UP | PAD_DOWN | PAD_OK | PAD_LEFT | PAD_RIGHT | (armed ? PAD_BACK : 0);
            navigate(keys, row);
            swallow(owned);
        } else if (row >= FIRST_SONG && (keys & PAD_OK)
                   && W(0x80191AC4) == OPTIONS_POPUP_W && W(0x80191AC8) == OPTIONS_POPUP_H) {
            /* Store the confirmed choice and close the box (the packed controller's bit here is 0). */
            const Song *s = song_at(row);
            u8 *at = save + s->offset;
            *at = (*at & ~s->bit) | (STATE[3] ? s->bit : 0);
            STATE[1] = 0;
            sound(0x201);
            swallow(PAD_OK);
        }
    }
    PreviousUpdate();
}

static void arrow(int x, int right)
{
    /* As the Controller Remap selector: 12x12, u 0 / 12, v 48 of tpage (960,256), CLUT (960,502). */
    DrawScaled(128,128,128,x,row_y(PAGE_ROW),right ? ARROW : 0,48,(502 << 6) | 60,
        ARROW,ARROW,ARROW,ARROW,31,0,0,OT_CONTENT);
}

void CE_SoundtrackPortsDispatch(void (*native)(void))
{
    int row, n, cursor = ROW;
    if (STATE[0] != SOUNDTRACK_PAGE) { PreviousDispatch(native); return; }
    /* Sprites go in before the panel, as on the Controller Remap page. */
    if (armed && cursor == PAGE_ROW && !STATE[1]) {
        arrow(ARROW_LEFT_X, 0);
        arrow(ARROW_RIGHT_X, 1);
    }
    PreviousDispatch(native);
    page_digit[0] = '1' + page;
    text(LABEL_X, PAGE_ROW, cursor == PAGE_ROW, page_label);
    text((ARROW_LEFT_X + ARROW + ARROW_RIGHT_X) / 2 - digit_width[page] / 2, PAGE_ROW, cursor == PAGE_ROW,
         page_digit);
    n = songs_on_page();
    for (row = FIRST_SONG; row < FIRST_SONG + n; row++) {
        const Song *s = song_at(row);
        text(LABEL_X, row, cursor == row, s->label);
        /* Inside an open box the packed controller draws the choices. */
        if (!(STATE[1] && cursor == row))
            text(VALUE_X, row, cursor == row, value[is_jp(s)]);
    }
}
