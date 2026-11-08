/* Options > TWEAKS > SOUNDTRACK: rows for ported songs (2026-11-07). New CE code.
 *
 * Row 5 of SOUNDTRACK, "Kelly (1G)": US or JP for BAG1 Kelly's stage song (Kelly (BAG1), roster id 33).
 * The packed controller (CE Options Pages) keeps the page's native rows 1..4 and its last-row byte (4);
 * this wrapper extends navigation to row 5, opens the same US/JP popup as the other rows (the packed
 * controller and CE_MenuPopupHook then run it: frame growth, Up/Down choice in CEOptions state byte 3,
 * Cross/Triangle close), stores the confirmed choice, and draws the row's label and value. The packed
 * controller writes Soundtrack bits through its per-row table, whose row-5 entry is 0 (page 3's row 0),
 * so its own store changes nothing for this row; it also skips value text for a zero bit. Its popup
 * choices are drawn at a row-y table that CE Options Pages now holds with a sixth entry (202).
 *
 * The setting is bit 0 of save byte +0x3B (cleared[28]; no character id uses it, old cards hold 0 =
 * US). The roster stage loader (decomp/main_executable/c_build/roster.c Roster_StageLoad) plays the
 * record's alternate track when that bit is set. Addressed through the remapping allocation's save
 * pointer word (800A37E0), which the relinker moves with g_Save, as widescreen_menu.c does.
 *
 * Linked into CE Options Menus 800A6600..800A6DEF (the unused tail of the DEBUG heading's original TIM
 * slot; no reference into it, tools/kelly1_studio.py). Wraps the update/dispatch chain (previous:
 * WIDESCREEN, then DEBUG CPU LEVEL, Controller Remap and the CE submenus). */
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
enum { SOUNDTRACK_PAGE = 2, FIRST_ROW = 1, NATIVE_LAST = 4, PORT_ROW = 5 };
/* Soundtrack rows draw 28 px higher than their logical row (menus.c row_y): row 5 sits at 174. */
enum { ROW_Y = 62 + (PORT_ROW - 1) * 28, LABEL_X = 94, VALUE_X = 312 };
enum { PAD_UP = 0x1000, PAD_DOWN = 0x4000, PAD_OK = 0x0840 /* Cross | Start */ };
enum { SAVE_SOUNDTRACK = 0x3B, KELLY1_JP = 0x01 };

extern u8 *volatile save;   /* g_Save, through the remapping allocation's pointer word */
extern void PreviousUpdate(void), PreviousDispatch(void (*)(void));
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);
extern const char CE_SoundtrackKelly1Label[];   /* CE Options Pages, beside the page strings */

static const char *const value[2] = { "US", "JP" };

static int popup_ready(void) { return W(0x80191AC4) == OPTIONS_POPUP_W && W(0x80191AC8) == OPTIONS_POPUP_H; }
static int jp(void) { return !!(save[SAVE_SOUNDTRACK] & KELLY1_JP); }
static void swallow(u16 bits) { PAD1_NEW &= ~bits; PAD2_NEW &= ~bits; }
static void move_to(int row, u16 bits) { ROW = row; Effect(0x200,-1,-1,-1); swallow(bits); }

void CE_SoundtrackPortsUpdate(void)
{
    if (STATE[0] == SOUNDTRACK_PAGE && !TRANSITION) {
        u16 keys = PAD1_NEW | PAD2_NEW;
        if (!STATE[1]) {
            if (ROW == PORT_ROW) {
                if (keys & PAD_DOWN) move_to(FIRST_ROW, PAD_UP | PAD_DOWN);
                else if (keys & PAD_UP) move_to(NATIVE_LAST, PAD_UP | PAD_DOWN);
                else if (keys & PAD_OK) {
                    /* Open the popup on the current value (the packed controller's row table has no
                     * bit for this row, so it would always open on US). */
                    STATE[3] = jp();
                    STATE[1] = 1;
                    Effect(0x201,-1,-1,-1);
                    swallow(PAD_OK);
                }
            } else if (ROW == NATIVE_LAST && (keys & PAD_DOWN)) {
                move_to(PORT_ROW, PAD_UP | PAD_DOWN);
            } else if (ROW == FIRST_ROW && (keys & PAD_UP)) {
                move_to(PORT_ROW, PAD_UP | PAD_DOWN);
            }
        } else if (ROW == PORT_ROW && popup_ready() && (keys & PAD_OK)) {
            /* The packed controller closes the popup on this same press. */
            save[SAVE_SOUNDTRACK] = (save[SAVE_SOUNDTRACK] & ~KELLY1_JP) | (STATE[3] ? KELLY1_JP : 0);
        }
    }
    PreviousUpdate();
}

void CE_SoundtrackPortsDispatch(void (*native)(void))
{
    PreviousDispatch(native);
    if (STATE[0] != SOUNDTRACK_PAGE) return;
    Text(128,128,128,LABEL_X,ROW_Y,ROW == PORT_ROW ? 6 : 5,0,1,CE_SoundtrackKelly1Label);
    /* Inside an open popup the packed controller draws the choices (row-y table entry 5). */
    if (!(STATE[1] && ROW == PORT_ROW))
        Text(128,128,128,VALUE_X,ROW_Y,ROW == PORT_ROW ? 6 : 5,0,1,value[jp()]);
}
