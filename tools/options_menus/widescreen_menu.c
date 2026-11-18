/* Options > TWEAKS > WIDESCREEN OFF/ON (2026-11-01). New CE code.
 *
 * Row 2 of TWEAKS (row 3 until 2026-11-18). Cross/Start opens the same OFF/ON popup as the Soundtrack rows: the
 * packed controller and CE_MenuPopupHook already run that popup for any page (frame growth,
 * Up/Down choice in CEOptions state byte 3, Triangle/Cross close it). Only the confirmed
 * choice is stored here, because the packed controller writes Tweaks bits through its
 * per-page row table, which has no entry for this row.
 *
 * The setting is bit 7 of expanded-save byte +0x91 (preserved by the rival-pool and
 * Controller Remap writers; saved with the normal memory-card save). The resident code
 * (tools/widescreen/resident.S) reads it every frame. Addressed through the remapping
 * allocation's save pointer word (800A37E0), which the relinker moves with g_Save.
 *
 * Linked into CE Options Menus 800A7500..800A77FF. Wraps the update/dispatch chain
 * (previous: DEBUG CPU LEVEL, then Controller Remap, then the CE submenus). */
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
/* TWEAKS row 2 since 2026-11-18 (TWEAKS > SOUNDTRACK removed, rows below moved up; was 3). */
enum { TWEAKS_PAGE = 1, WIDESCREEN_ROW = 2, ROW_Y = 62 + WIDESCREEN_ROW * 28, VALUE_X = OPTIONS_VALUE_X };
enum { PAD_OK = 0x0840 /* Cross | Start */ };
enum { SAVE_FLAGS = 0x91, WIDESCREEN_BIT = 0x80 };

extern u8 *volatile save;   /* g_Save, through the remapping allocation's pointer word */
extern void PreviousUpdate(void), PreviousDispatch(void (*)(void));
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);

const char CE_WidescreenLabel[] = "WIDESCREEN";
static const char *const value[2] = { "OFF", "ON" };

/* The popup frame finished growing (CE_MenuPopupHook: 42 x 10). */
static int popup_ready(void) { return W(0x80191AC4) == OPTIONS_POPUP_W && W(0x80191AC8) == OPTIONS_POPUP_H; }
static int widescreen(void) { return !!(save[SAVE_FLAGS] & WIDESCREEN_BIT); }

void CE_WidescreenUpdate(void)
{
    if (STATE[0] == TWEAKS_PAGE && ROW == WIDESCREEN_ROW && !TRANSITION) {
        u16 keys = PAD1_NEW | PAD2_NEW;
        if (!STATE[1]) {
            if (keys & PAD_OK) {
                /* Open the popup on the current value; the packed controller would
                 * otherwise read Cross here as "enter a submenu". */
                STATE[3] = widescreen();
                STATE[1] = 1;
                Effect(0x201,-1,-1,-1);
                PAD1_NEW &= ~PAD_OK;
                PAD2_NEW &= ~PAD_OK;
            }
        } else if (popup_ready() && (keys & PAD_OK)) {
            /* The packed controller closes the popup on this same press. */
            save[SAVE_FLAGS] = (save[SAVE_FLAGS] & ~WIDESCREEN_BIT) | (STATE[3] ? WIDESCREEN_BIT : 0);
        }
    }
    PreviousUpdate();
}

void CE_WidescreenDispatch(void (*native)(void))
{
    PreviousDispatch(native);
    if (STATE[0] != TWEAKS_PAGE) return;
    if (STATE[1] && ROW == WIDESCREEN_ROW) {
        /* Choices inside the popup, as the packed controller draws Soundtrack's. */
        if (popup_ready()) {
            /* Native Vibration order: ON above OFF. STATE[3] remains the bit value. */
            Text(128,128,128,VALUE_X,ROW_Y + OPTIONS_CHOICE_TOP,STATE[3] ? 6 : 5,0,1,value[OPTIONS_VALUE_ON]);
            Text(128,128,128,VALUE_X,ROW_Y + OPTIONS_CHOICE_BOTTOM,STATE[3] ? 5 : 6,0,1,value[OPTIONS_VALUE_OFF]);
        }
        return;
    }
    /* Preserve Claude's Vibration-style row: the value appears only in the popup. */
}
