/* Title screen menu (Title and Options overlay, BUST2.BIN entry 2): names and addresses for title_menu.c.
 * MANUALLY MAINTAINED. Decompiled 2026-11-27 from the Studio bytes of 800987F8 (init), 80098A5C (update) and
 * 8009996C (menu); see decomp/options/raw/studio/ for the raw output. Overlay BSS (8019xxxx) does not move with the
 * relink; the resident globals below are address-marked externs (tools/ce_c_functions.marker_bindings) so each
 * access gets its own %hi/%lo pair for tools/relayout.py. */
#ifndef BAG2_TITLE_MENU_H
#define BAG2_TITLE_MENU_H
#include "options.h"

/* ---- Title overlay BSS (Confirmed: set by Title_Init 800987F8, read/written by Title_MenuUpdate) ---- */
#define g_TitleDanceViewSum   OPT_S32(0x80191C30)   /* sum of the 14 Dance View completion bytes: 0 = row 3 locked */
#define g_TitleIdleSeconds    OPT_S32(0x80191C34)   /* attract timeout in seconds: 22 (14 from state 8); 4 once the
                                                       title song has ended */
#define g_TitleSubstate       OPT_S32(0x80191C3C)   /* 0 fade in, 1 logo drop, 2 menu (table 8009C810) */
#define g_TitleCursor         OPT_S32(0x80191C40)   /* 0 1player game .. 4 options */
#define g_TitleFade           OPT_S32(0x80191C44)   /* fade-out brightness subtracted from the screen, 0..255 */
#define g_TitleLeaving        OPT_S32(0x80191C48)   /* 1: a choice (or the timeout) was made; fading out */
#define g_TitleChosen         OPT_S32(0x80191C4C)   /* 1: a row was confirmed; 0: the idle timeout (attract demo) */
#define g_TitleTwoPads        OPT_S32(0x80191CC0)   /* 1: both ports hold a pad type 4 or 7 (80098A5C): row 1 enabled */
#define g_TitleRepeatUp       OPT_S32(0x80191CC8)   /* frames Up has been held */
#define g_TitleRepeatDown     OPT_S32(0x80191CCC)   /* frames Down has been held */
#define g_TitleSoundBanks     OPT_S32(0x80191CD0)   /* Sound_OpenBankGroup handle of entry 14 child 0 */
#define g_TitleLogoSettle     OPT_S32(0x80191CD4)   /* 8 at init, +1 every 3rd frame up to 10 = logo settled */
#define g_TitleConfirmSfx     OPT_S32(0x80191CD8)   /* Sfx_Play slot of the decide sound (the exit waits for it) */
#define g_TitleRowX           ((s16 *)0x80191CE0)   /* [5] row x: A3 A3 C4 B6 CE */

/* Title sprite records (TimSprite, 0x30 bytes each; filled by TimTable_DecompressUpload from entry 14). */
#define TitleSprites          ((TimSprite *)0x8009C638)
enum { TITLE_ROWS_SPRITE = 0, TITLE_LOGO_LEFT = 1, TITLE_LOGO_RIGHT = 2, TITLE_COPYRIGHT = 4, TITLE_SIDE_ART = 5 };

/* CE (2026-11-27): the title asset buffer. Retail loads entry 14 to 8009E800; CE edits 80098864/80098869 move it
 * to 800B0000 (tools/build_options_menus.py, the Options extension occupies 800A0000..800A7FFF). */
#define TITLE_ASSET_BUFFER    ((void *)0x800B0000)

/* ---- Main executable ---------------------------------------------------------------------------------------- */
/* bag2_select_externals.h (included through the forced function_prototypes.h) already declares g_GlobalState,
 * g_NextState, g_NextOverlayMode, g_GameType, g_ActiveSide, g_XaTrackPlaying, g_PadWords, g_OrderingTable,
 * g_PrimNext, g_SinTable and the libgpu / sound / archive routines used here. */
#include "../../character_select/readable/bag2_select_externals.h"
extern s32 g_FlowPhase; /* @0x8005E7B8 */           /* the title's frame counter (reset on a cursor press) */
extern s32 g_FlowStep; /* @0x8005E7BC */            /* idle frames (+= g_FrameStep), reset by any cursor move */
extern s16 g_SfxSlots[56]; /* @0x8006EEE8 */        /* 14 x {id, ...}: [slot * 4] = -1 when free */
/* Sfx_Play returns the slot it used; the select header declares it void, so the title calls it typed here. */
#define Sfx_PlaySlot          ((int (*)(int, int, int, int))0x8002D230)

/* CE resident bytes in the exe's CE marker word 8002ED48 (below the relinked BSS; zero at boot). [0] and [1] are
 * the Debug route bytes; [2] and [3] are NEW CE 2026-11-27. */
#define g_OnePlayerMode       (*(volatile u8 *)0x8002ED4A)   /* 0 none (a CE debug launch), 1 FIRST GROOVE,
                                                                2 SECOND GROOVE, 3 TENGOKU MIX */
#define g_OnePlayerModeLast   (*(volatile u8 *)0x8002ED4B)   /* the MODE box's last row + 1 (this session) */
enum { MODE_NONE = 0, MODE_FIRST_GROOVE = 1, MODE_SECOND_GROOVE = 2, MODE_TENGOKU_MIX = 3 };

void Campaign_InitNewRun(void);                                  /* 8001FE24 */
void Title_InitOtherModes(void);                                 /* 8001FEF4 (VS / Practice / Dance View) */
void Frame_EndCleanup(void);                                     /* 8002C9CC */
void SetPolyF4(void *p);                                         /* 8004AE4C */
/* Retail title helpers (Title and Options), still machine code. */
void Title_DrawMirroredQuad(u8 r, u8 g, u8 b, s16 x, s16 y, u8 u, u8 v, u16 clut, s16 w, s16 h, u16 tpage,
                            int semi, u32 *ot);                  /* 8009ACB4: POLY_FT4, texture flipped in x */
void Title_DrawLogoWobble(u8 r, u8 g, u8 b, s16 x, s16 y, u8 u, u8 v, u16 clut, int w, s16 h, u16 w2, s16 h2,
                          u16 tpage, int semi, int anchor, u32 *ot); /* 8009AE4C: the logo's squash/stretch */

void Title_MenuUpdate(void);
#endif
