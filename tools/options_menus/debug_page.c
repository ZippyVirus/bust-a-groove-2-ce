/* Options > DEBUG: paged rows, UNLOCK ALL and STAGE SKIP (2026-11-18). New CE code.
 *
 * Supersedes cpu_level.c (2026-10-28) as the one implementation of the DEBUG page; its P1/P2 CPU LEVEL
 * behaviour is unchanged and moved here. The page follows TWEAKS > SOUNDTRACK's paging (soundtrack_ports.c):
 * a PAGE row on top and up to four items below it. Logical cursor rows (g_OptionsRow, 0x80191AD5):
 *   0      PAGE n          y 62        Cross/Start arms it; while armed Left/Right change the page (wrapping)
 *                                      and the yellow selector arrows show beside the number; Cross/Start,
 *                                      Triangle or Up/Down disarm it.
 *   1..4   items           y 90..174
 * Page 1: ENDING VIEWER, P1 CPU LEVEL, P2 CPU LEVEL, UNLOCK ALL. Page 2: STAGE SKIP, COMBAT RULES (2026-11-20, the
 * combat rebalance's switch, moved here from the retired cpu_level.c row). (STAGE SELECT, the first item until
 * 2026-11-19, was removed at the user's request: VERSUS now runs without a second controller, P1 steering a CPU P2.)
 *
 * The packed controller (CE Options Pages) keeps the two launches it owns: Cross on its DEBUG row 0 starts
 * STAGE SELECT (panel flash, then character select), on any other DEBUG row ENDING VIEWER. This wrapper owns
 * navigation and the labels (the packed DEBUG label pointers are the empty string), and translates a launch
 * by presenting the packed controller's row (0 or 1) for that one call, then restoring the cursor row.
 * It also keeps running the STAGE SKIP box like WIDESCREEN's (widescreen_menu.c): Up/Down choice in state
 * byte 3, Triangle cancel, Cross close; its DEBUG bit table is zero, so its own store is a no-op.
 *
 * RAM-only bytes (resident exe, vacated VsNames slot; tools/native_tables.py STRINGS installs FF FF 00 00):
 *   800527FC/FD  P1/P2 CPU LEVEL, 0xFF = OFF, else 0..100 (Game Flow Match_ResetState/Match_UpdateFrame);
 *   800527FE     STAGE SKIP, 0 = OFF (retail rule), 1 = ON. Game Flow GameFlow_Init (800972BC) then keeps
 *                g_StageSkipEnabled (801CC4D4) set without checking the 18 clear flags, so the retail
 *                L2 + Start skip works in every 1P match (decomp/game_flow/readable/game_flow/
 *                flow_pause_sound_gauge.c).
 *   800527FF     COMBAT RULES, 0 = REBALANCE (shown REVISED), 1 = CLASSIC: Game Flow combat.c Combat_Classic
 *                (decomp/game_flow/match_judge/). Left/Right toggles it.
 * Addressed from 0x80052840 (see overrides()).
 *
 * UNLOCK ALL (an action, not a setting) writes the save block the way finishing the game does: the eight
 * unlock flags (+0x17..+0x1E: Pander, Robo-Z Gold, Columbo, Sushi Boy, Chichi & Sally, Michael Doi, McLoad,
 * Hustle Kong), cleared[0..17] (+0x1F..+0x30: Dance View and the retail stage-skip test) and the four route
 * cleared flags (expanded layout +0x41..+0x44). Port ids' cleared bytes are left alone: cleared[24], [27] and
 * [28] hold CE settings (Soundtrack, Character Pool), and no port is locked. The change is in RAM; the next
 * memory-card save keeps it. Its value column shows DONE once every one of those bytes is set.
 *
 * Linked in two pieces: the update/dispatch entries at the addresses the previous chain link (WIDESCREEN,
 * decomp/widescreen/menu_import.json) jumps to, 800A7800 and 800A7970 (cpu_level.c's reservation
 * 800A7800..800A7ABF), and the body in CE Options Menus 800A5700..800A60BF (the unused tail of the 47x25
 * heading TIM's slot, after its end 800A56BE). Wraps Controller Remap (800A2338 / 800A2C48). */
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
#define NOINLINE __attribute__((noinline))
#define ENTRY(name) __attribute__((section(".text." name)))

enum { DEBUG_PAGE = 3, PAGE_ROW = 0, FIRST_ITEM = 1, PER_PAGE = 4 };
enum { LABEL_X = 94, VALUE_X = OPTIONS_VALUE_X, ARROW_LEFT_X = 288, ARROW_RIGHT_X = 350, ARROW = 12 };
enum { PAD_UP = 0x1000, PAD_RIGHT = 0x2000, PAD_DOWN = 0x4000, PAD_LEFT = 0x8000,
       PAD_BACK = 0x0010, PAD_OK = 0x0840 /* Cross | Start */ };
enum { OFF = 0xFF, MAX_LEVEL = 100, STEP = 10 };
enum { ENDING_VIEWER, P1_CPU_LEVEL, P2_CPU_LEVEL, UNLOCK_ALL, STAGE_SKIP, COMBAT_RULES, ITEMS };
/* The packed controller's DEBUG rows: 0 launches STAGE SELECT (no longer offered), any other ENDING VIEWER. */
enum { PACKED_ENDING_VIEWER = 1 };
/* g_Save offsets, expanded layout (tools/save_block.py). */
enum { SAVE_UNLOCKS = 0x17, UNLOCKS = 8, SAVE_CLEARED = 0x1F, RETAIL_IDS = 18, SAVE_ROUTES = 0x41, ROUTES = 4 };

extern u8 *volatile save;   /* g_Save, through the remapping allocation's pointer word */
extern void PreviousUpdate(void), PreviousDispatch(void (*)(void));
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);
extern void LoadImage(const short *,const void *);
extern void DrawScaled(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,void *);
/* CE Options Pages strings (the labels the packed controller drew before 2026-11-18). */
extern const char CE_DebugEndingViewer[];
extern const u8 CE_SelectorArrowTim[];   /* CE Options Menus 800A3600 */

static const char *const labels[ITEMS] = {
    CE_DebugEndingViewer, "P1 CPU LEVEL", "P2 CPU LEVEL", "UNLOCK ALL", "STAGE SKIP", "COMBAT RULES"
};
enum { PAGES = (ITEMS + PER_PAGE - 1) / PER_PAGE };
static const char *const value[2] = { "OFF", "ON" };
static const char *const rules[2] = { "REVISED", "CLASSIC" };   /* COMBAT RULES; "REBALANCE" runs past the panel edge */
static const char page_label[] = "PAGE";
static char page_digit[2] = "1";
/* Font 1 widths of '1'..'9' (glyph table 800522BC): the digit is centred between the arrows. */
static const u8 digit_width[9] = { 11, 15, 16, 17, 15, 17, 17, 16, 16 };

static u8 page, armed, uploaded;
static signed char restore_row = -1;

/* The RAM-only bytes are addressed from 0x80052840, the first byte after the old VsNames slot.
 * tools/native_tables.py treats any lui/lo reference whose target lies in 800527F4..8005283F as a
 * VsNames reader and retargets it to the relocated table; 0x80052840 is in no character table and below
 * the moved BSS, so the relinker leaves it unchanged. The constant is built inside the asm so GCC can
 * neither fold the offset back into the lui/lo pair nor share this unmoved lui 0x8005 with the moved pad
 * words 0x8005FD62/6A (relink would fail). [0] [1] CPU LEVEL P1/P2, [2] STAGE SKIP, [3] COMBAT RULES. */
static NOINLINE volatile u8 *overrides(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return (volatile u8 *)(end - 0x44);
}

static NOINLINE void swallow(u16 bits) { PAD1_NEW &= ~bits; PAD2_NEW &= ~bits; }
static NOINLINE void sound(int id) { Effect(id,-1,-1,-1); }
static int row_y(int row) { return 62 + row * 28; }
static NOINLINE void text(int x, int y, int selected, const char *s)
{
    Text(128,128,128,x,y,selected ? OPTIONS_FONT_SELECTED : OPTIONS_FONT_IDLE,0,1,s);
}
static NOINLINE int items_on_page(void) { int n = ITEMS - page * PER_PAGE; return n < PER_PAGE ? n : PER_PAGE; }
static NOINLINE int item_at(int row) { return row >= FIRST_ITEM ? page * PER_PAGE + row - FIRST_ITEM : -1; }
/* The STAGE SKIP box finished growing (CE_MenuPopupHook: 42 x 10). */
static int popup_ready(void) { return W(0x80191AC4) == OPTIONS_POPUP_W && W(0x80191AC8) == OPTIONS_POPUP_H; }

static int cpu_step(int level, int dir)
{
    if (level == OFF) return dir > 0 ? 0 : MAX_LEVEL;
    level += dir * STEP;
    return (level < 0 || level > MAX_LEVEL) ? OFF : level;
}

static NOINLINE int unlocked(int write)
{
    static const u8 runs[3][2] = { { SAVE_UNLOCKS, UNLOCKS + RETAIL_IDS }, { SAVE_ROUTES, ROUTES }, { 0, 0 } };
    int r, i, all = 1;
    for (r = 0; runs[r][1]; r++)
        for (i = 0; i < runs[r][1]; i++) {
            u8 *at = save + runs[r][0] + i;
            if (write) *at = 1;
            else if (!*at) all = 0;
        }
    return all;
}

static NOINLINE void navigate(u16 keys, int row)
{
    int item = item_at(row), last = items_on_page();
    u16 owned = PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT | PAD_OK | (armed ? PAD_BACK : 0);
    volatile u8 *ram = overrides();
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
    } else if (item == P1_CPU_LEVEL || item == P2_CPU_LEVEL) {
        int dir = (keys & PAD_LEFT) ? -1 : (keys & PAD_RIGHT) ? 1 : 0;
        if (dir) {
            int side = item - P1_CPU_LEVEL;
            ram[side] = cpu_step(ram[side], dir);
            sound(0x200);
        }
    } else if (item == COMBAT_RULES) {
        if (keys & (PAD_LEFT | PAD_RIGHT)) {
            ram[3] ^= 1;                              /* the byte only ever holds 0 or 1 */
            sound(0x200);
        }
    } else if (keys & PAD_OK) {
        if (item == ENDING_VIEWER) {
            /* The packed controller launches it (and plays the confirm sound) on this same press. */
            restore_row = row;
            ROW = PACKED_ENDING_VIEWER;
            owned &= ~PAD_OK;
        } else if (item == UNLOCK_ALL) {
            unlocked(1);
            sound(0x201);
        } else if (item == STAGE_SKIP) {
            /* Open the box on the current value, as WIDESCREEN does. */
            STATE[3] = ram[2] != 0;
            STATE[1] = 1;
            sound(0x201);
        }
    }
    swallow(owned);
}

static NOINLINE void update(void)
{
    int state = STATE[0];
    if (state != DEBUG_PAGE) { page = armed = uploaded = 0; return; }
    if (!uploaded) {
        /* The texels and CLUT match what the Controller Remap page and SOUNDTRACK upload there. */
        const u8 *tim = CE_SelectorArrowTim;
        LoadImage((const short *)(tim + 12), tim + 20);
        LoadImage((const short *)(tim + 56), tim + 64);
        uploaded = 1;
    }
    if (TRANSITION) return;
    if (!STATE[1]) navigate(PAD1_NEW | PAD2_NEW, ROW);
    else if (item_at(ROW) == STAGE_SKIP && popup_ready() && ((PAD1_NEW | PAD2_NEW) & PAD_OK))
        overrides()[2] = STATE[3];   /* the packed controller closes the box on this same press */
}

ENTRY("entry_update") void CE_DebugPageUpdate(void)
{
    update();
    PreviousUpdate();
    if (restore_row >= 0) { ROW = restore_row; restore_row = -1; }
}

static void arrow(int x, int right)
{
    /* As the Controller Remap selector: 12x12, u 0 / 12, v 48 of tpage (960,256), CLUT (960,502). */
    DrawScaled(128,128,128,x,row_y(PAGE_ROW),right ? ARROW : 0,48,(502 << 6) | 60,
        ARROW,ARROW,ARROW,ARROW,31,0,0,OT_CONTENT);
}

static NOINLINE void before_panel(void)
{
    /* Sprites go in before the panel, as on the Controller Remap page. */
    if (armed && ROW == PAGE_ROW && !STATE[1]) {
        arrow(ARROW_LEFT_X, 0);
        arrow(ARROW_RIGHT_X, 1);
    }
}

static NOINLINE void draw_value(int item, int row, int selected)
{
    volatile u8 *ram = overrides();
    char digits[4], *p = digits + 3;
    const char *s = 0;
    int y = row_y(row);
    if (item == P1_CPU_LEVEL || item == P2_CPU_LEVEL) {
        int level = ram[item - P1_CPU_LEVEL];
        s = value[0];
        if (level != OFF) {
            *p = 0;
            do { *--p = '0' + level % 10; level /= 10; } while (level);
            s = p;
        }
    } else if (item == UNLOCK_ALL) {
        if (unlocked(0)) s = "DONE";
    } else if (item == STAGE_SKIP) {
        if (STATE[1] && selected) {
            /* Choices inside the box, native Vibration order: ON above OFF; STATE[3] is the value. */
            if (popup_ready()) {
                text(VALUE_X, y + OPTIONS_CHOICE_TOP, STATE[3], value[OPTIONS_VALUE_ON]);
                text(VALUE_X, y + OPTIONS_CHOICE_BOTTOM, !STATE[3], value[OPTIONS_VALUE_OFF]);
            }
            return;
        }
        s = value[ram[2] != 0];
    } else if (item == COMBAT_RULES) {
        s = rules[ram[3] & 1];
    }
    if (s) text(VALUE_X, y, selected, s);
}

static NOINLINE void after_panel(void)
{
    int row, n = items_on_page(), cursor = ROW;
    page_digit[0] = '1' + page;
    text(LABEL_X, row_y(PAGE_ROW), cursor == PAGE_ROW, page_label);
    text((ARROW_LEFT_X + ARROW + ARROW_RIGHT_X) / 2 - digit_width[page] / 2, row_y(PAGE_ROW),
         cursor == PAGE_ROW, page_digit);
    for (row = FIRST_ITEM; row < FIRST_ITEM + n; row++) {
        int item = item_at(row);
        text(LABEL_X, row_y(row), cursor == row, labels[item]);
        draw_value(item, row, cursor == row);
    }
}

ENTRY("entry_dispatch") void CE_DebugPageDispatch(void (*native)(void))
{
    if (STATE[0] != DEBUG_PAGE) { PreviousDispatch(native); return; }
    before_panel();
    PreviousDispatch(native);
    after_panel();
}
