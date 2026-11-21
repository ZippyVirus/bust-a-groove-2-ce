/* Options > SOUND OPTION > SOUNDTRACK (2026-11-18). New CE code.
 *
 * User request 2026-11-18: TWEAKS > SOUNDTRACK goes; SOUND OPTION gets a SOUNDTRACK row where BGM TEST was. Choosing it
 * fades to a character select (CE marker 5) where each character's song versions get their chances
 * (decomp/character_select/readable/select_soundtrack/). This wrapper owns the row; the rest of the submenu is retail
 * (decompiled: decomp/options/readable/sound_options.c, FUN_8009387C = SoundOptions_Update):
 *   - Sound Options row 2 (g_SoundOptionsRow 80191AD6 == 2) in submenu 1 (g_OptionsSubmenu 80191AB8): Cross/Start
 *     starts the native panel flash (Options_TransitionStart 8009636C, as SOUND OPTION itself opens) and at its peak
 *     (Options_TransitionAtPeak 8009638C) launches the character select with marker 5, the way the packed controller
 *     launches DEBUG > STAGE SELECT (launch(), decomp/options/readable/ce_pages.c). Cross, Start, Left and Right are
 *     taken from the pad words on that row, so the retail BGM TEST input there (play, track stepping) never runs; its
 *     label is "SOUNDTRACK" in the old "BGM TEST" string slot and its song-name sprite has zero size
 *     (tools/options_menus/sound_soundtrack.py).
 *   - Back from the select (marker 5 when Options starts: CE_Pool_SelectUpdate turns the select's exit to the title
 *     into state 20): the marker is cleared and Sound Options opens with the cursor on SOUNDTRACK, as the pool editor
 *     reopens RIVALS.
 * Linked into CE Options Menus 800A6600..800A6DEF (the retired TWEAKS > SOUNDTRACK pages' reservation), at the head of
 * the update chain (previous: WIDESCREEN). Nothing to draw: the dispatch chain head goes straight to WIDESCREEN. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(a) (*(volatile u8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define SUBMENU   B(0x80191AB8)             /* 0 main list, 1 SOUND OPTION, 2 MEMORY CARD */
#define POPUP     B(0x80191AB9)             /* a native dropdown is open */
#define LEAVING   B(0x80191AA8)             /* Options is exiting */
#define MAIN_ROW  B(0x80191AD5)
#define SOUND_ROW B(0x80191AD6)
#define TRANSITION W(0x80191BE4)            /* native panel flash active */
#define PAD1_HELD H(0x8005FD60)
#define PAD1_NEW  H(0x8005FD62)
#define PAD2_HELD H(0x8005FD68)
#define PAD2_NEW  H(0x8005FD6A)
#define CE_PAGE   B(0x8009E58C)             /* packed controller page (0: main list) */
#define MARKER    B(0x8002ED48)             /* CE marker: 5 = the SOUNDTRACK character select */
enum { SOUND_OPTION = 1, SOUNDTRACK_ROW = 2, MARKER_SOUNDTRACK = 5 };
enum { PAD_LEFT = 0x8000, PAD_RIGHT = 0x2000, PAD_OK = 0x0840 /* Cross | Start */, PAD_ALL = 0xFFFF };

extern void PreviousUpdate(void);
extern void Effect(int,int,int,int);
extern void TransitionStart(void);          /* 8009636C */
extern int TransitionPeak(void);            /* 8009638C */
extern void CloseAudio(void);               /* 800927F4 Options_CloseAudio */
extern void PrepareMode(void);              /* 8002C9CC */
extern void ResetMode(void);                /* 8001FE24 */

static u8 launching;

/* The packed controller's launch() with progression 0 (DEBUG > STAGE SELECT, CHARACTER POOL): the ONE PLAYER
 * character select (game type 1), next state 12 after the overlay load. Studio addresses; the relink moves them. */
static void launch(void)
{
    CloseAudio();
    PrepareMode();
    ResetMode();
    B(0x8005FC7C) = 0;                      /* progression */
    B(0x8005FB78) = 1;
    B(0x8005FBB8) = 0;                      /* g_ActiveSide */
    H(0x8005E6A4) = 1;                      /* g_GameType: ONE PLAYER */
    CE_PAGE = 0;
    W(0x8005E7B4) = 33;                     /* overlay load state */
    B(0x80060CC4) = 2;
    W(0x80060CC0) = 12;                     /* then the character select */
}

static void go(void)
{
    launching = 0;
    MARKER = MARKER_SOUNDTRACK;
    launch();
}

static void swallow(u16 bits)
{
    PAD1_NEW &= ~bits; PAD2_NEW &= ~bits;
    PAD1_HELD &= ~bits; PAD2_HELD &= ~bits;
}

void CE_SoundtrackRowUpdate(void)
{
    if (MARKER == MARKER_SOUNDTRACK) {      /* back from the SOUNDTRACK character select */
        MARKER = 0;
        SUBMENU = SOUND_OPTION;
        SOUND_ROW = SOUNDTRACK_ROW;
        MAIN_ROW = 0;
        launching = 0;
    }
    /* The flash peak is a one-update window (Options_TransitionAtPeak) and the retail page (Sound_OptionsPage
     * 8009387C, run inside PreviousUpdate) acts on it too: it returns to the main list (SUBMENU 0, MAIN_ROW 0)
     * in the same frame. So once launching, the peak is taken before and after the chain whatever SUBMENU says;
     * the retail page's main-list reset is undone on the way back (marker 5 above). Runtime 2026-11-18: checking
     * only before the chain and only while SUBMENU == 1 never launched. */
    if (launching) {
        if (TransitionPeak()) {
            go();
            return;
        }
        if (!TRANSITION)
            launching = 0;                  /* the flash ended without a peak: give up */
        swallow(PAD_ALL);
    } else if (SUBMENU == SOUND_OPTION && SOUND_ROW == SOUNDTRACK_ROW && !POPUP && !LEAVING) {
        if (!TRANSITION && ((PAD1_NEW | PAD2_NEW) & PAD_OK)) {
            launching = 1;
            TransitionStart();
            Effect(0x201, -1, -1, -1);
        }
        swallow(PAD_OK | PAD_LEFT | PAD_RIGHT);
    }
    PreviousUpdate();
    if (launching && TransitionPeak())
        go();
}
