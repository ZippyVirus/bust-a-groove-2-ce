/*
 * sound_options.c -- readable reconstruction of the retail SOUND OPTION page (Title and Options overlay),
 * diagnostic only (not linked). Decompiled 2026-11-18 with the SOUNDTRACK feature
 * (notes/soundtrack_menu_20261118/PLAN.md s5).
 *
 * Evidence: MIPS listing of the current Studio bytes of "Title and Options" (patches/ghidra/edits.json workspace
 * image), 8009387C..80094A74 (Sound_OptionsPage, Ghidra FUN_8009387c) and 80092ebc..80093118 (the BGM TEST
 * music hand-off inside Options_UpdateRetail 80092828). Every branch below was read from that listing; names marked
 * "Likely" are inferred from use, not from strings.
 *
 * CE changes to these bytes (both NEW CE, tools/options_menus/sound_soundtrack.py):
 *   - row 2's label string 8008F7A8 reads "SOUNDTRACK" instead of "BGM TEST";
 *   - the BGM TEST song-name sprite is drawn with w = h = 0 (80093D98 li v1,0xC0 -> 0; 80093DA0 li v0,0x14 -> 0);
 *   - CE_SoundtrackRowUpdate (sound_soundtrack.c), at the head of the Options update chain, runs before this page
 *     every frame and swallows Cross/Start/Left/Right on row 2, so the BGM TEST input below never runs in CE.
 */
#include "options.h"

/* Options work area at 80191AB8 (g_Options, fields used here) */
#define OPT_SUBMENU      OPT_U8(0x80191AB8)   /* 0 main list, 1 SOUND OPTION, ... */
#define OPT_POPUP        OPT_S8(0x80191AB9)   /* non-zero while a popup is open */
#define OPT_MAIN_ROW     OPT_S8(0x80191AD5)
#define OPT_SOUND_ROW    OPT_S8(0x80191AD6)   /* 0 SOUND MODE, 1 BGM VOLUME, 2 BGM TEST, 3 SE VOLUME, 4 VOICE TEST */
#define OPT_POPUP_CHOICE OPT_U8(0x80191ADA)
#define OPT_FRAME        OPT_U16(0x80191B18)  /* frame counter, +1 per Options_UpdateRetail */
#define BGM_MENU_NEXT    OPT_U8(0x80191B1A)   /* Likely: when XA goes idle, play the menu song (15), not the test song */
#define BGM_TEST_ACTIVE  OPT_U8(0x80191B1B)   /* a BGM TEST song was requested since the page opened */
#define BGM_TEST_INDEX   OPT_S16(0x80191B1C)  /* 0..11 into BGM_TEST_ORDER */
#define VOICE_INDEX      OPT_S16(0x80191B1E)  /* 0..2 */
#define VOICE_HANDLE     OPT_S16(0x80191B20)
#define REPEAT(i)        OPT_S32(0x80191B38 + 4 * (i))  /* hold counters: BGM right, BGM left, voice right, voice left */
#define BGM_FADING       OPT_U8(0x80191B58)   /* Xa_RequestFade(30) issued; volume is not re-applied meanwhile */
#define TRANSITION_BUSY  OPT_S32(0x80191BE4)

#define BGM_TEST_ORDER   ((const s8 *)0x8009C4F0)   /* 12 XA tracks in menu order */
#define VOICE_NAMES      ((const char *const *)0x8009C4E4)
#define VOICE_SFX        ((const u16 *)0x8009C570)
#define ROW_POS          ((const s32 *)0x8009C3F4)  /* x, y per row (words; table 8009C3C4 + 0x30) */
#define SPRITES          ((const u8 *)0x8009BEF8)   /* Options sprite records, 0x30 bytes: u +14, v +15, clut +20, tpage +22 */
#define BGM_VOLUME       OPT_U8(0x8008A332)
#define SE_VOLUME        OPT_U16(0x8006EFA8)
#define SOUND_MODE       OPT_U8(0x8005E6B8)         /* 1 = stereo (popup choice 0) */
#define g_XaTrackPlaying OPT_S16(0x8008A350)
/* Unlock bytes in the save image (retail g_Save 8004F650 +0x17 / +0x18; relinked to the moved save instance) */
#define UNLOCK_17        OPT_U8(0x8004F667)
#define UNLOCK_18        OPT_U8(0x8004F668)

/* PAD_TRIANGLE 0x10, PAD_CROSS 0x40, PAD_RIGHT 0x2000, PAD_LEFT 0x8000 (bag2_select_types.h) */
#define PRESSED(bit) ((OPT_U16(0x8005FD62) & (bit)) || (OPT_U16(0x8005FD6A) & (bit)))
#define HELD(bit)    ((OPT_U16(0x8005FD60) & (bit)) || (OPT_U16(0x8005FD68) & (bit)))

static const char *const LABELS[5] = {   /* 8008F794, 8008F79C, 8008F7A8 (CE: "SOUNDTRACK"), 8008F7B4, 8008F7C0 */
    (const char *)0x8008F794, (const char *)0x8008F79C, (const char *)0x8008F7A8,
    (const char *)0x8008F7B4, (const char *)0x8008F7C0 };

/* Retail entries this page calls (Confirmed by the jal targets; names from decomp/main_executable and decomp/options
 * annotations; Options_DrawSlider / Options_SliderInput Likely, from their arguments and use here). */
void Options_DrawHeading(int menu);                                  /* 80095C6C */
void Options_DrawCursor(int menu);                                   /* 80095E90 */
void Options_DrawPanel(void);                                        /* 800963D0 */
void Options_InputUp(int menu);                                      /* 80097538 */
void Options_InputDown(int menu);                                    /* 800976E0 */
void Options_DrawSlider(int x, int y, int value, int which);         /* 800972B4 */
void Options_SliderInput(int which);                                 /* 80097054: 0 BGM, 1 SE */
/* Font_DrawText 8001F970, Sfx_Play 8002D230, SetSprt, SetDrawTPage, g_PrimNext, g_OrderingTable: bag2_select_externals.h\n * (included by function_prototypes.h). Sfx_Play is declared void there; it returns the voice handle in v0. */
int Sfx_PlayHandle(int id, int a, int b, int c) __asm__("Sfx_Play");   /* the same entry, typed with its result */
void Sfx_Stop(int handle);                                           /* 8002D2DC */
void Sfx_StopAll(void);                                              /* 8002CF88 */
void Xa_RequestFade(int v);                                          /* 80035A80 */
void Xa_SeekFile(int track);                                         /* 80035930 */
void Xa_ApplyTrackVolume(int track);                                 /* 80035BE0 */

static void effect(int id) { Sfx_Play(id, -1, -1, -1); }

/* AddPrim into the ordering-table head, as the listing inlines it (24-bit link words). */
static void add_prim(void *prim)
{
    u32 *ot = g_OrderingTable, *p = prim;
    *p = (*p & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0x00FFFFFF);
}

/* One textured sprite from an Options sprite record: an 8-byte DR_TPAGE then a 20-byte SPRT from g_PrimNext, the
 * sprite linked first and the tpage after it (so the tpage is drawn first). */
static void sprite(int record, int x, int y, int w, int h, int dv, int dclut)
{
    const u8 *r = SPRITES + 0x30 * record;
    u8 *tpage = (u8 *)g_PrimNext, *s = tpage + 8;
    g_PrimNext = (u32 *)(s + 20);
    SetSprt(s);
    s[4] = s[5] = s[6] = 128;
    *(s16 *)(s + 8) = x;  *(s16 *)(s + 10) = y;
    s[12] = r[14];        s[13] = r[15] + dv;
    *(u16 *)(s + 14) = *(const u16 *)(r + 20) + dclut;
    *(s16 *)(s + 16) = w; *(s16 *)(s + 18) = h;
    SetDrawTPage(tpage, 1, 1, *(const u16 *)(r + 22));
    add_prim(s);
    add_prim(tpage);
}

/* BGM TEST: step the index, skipping the songs 11 (unless UNLOCK_18) and 6 (unless UNLOCK_17); each skip is a second
 * step. Right wraps with a signed % 12 (mult 0x2AAAAAAB) after its skips; Left wraps below 0 to 11 and applies the
 * % 12 before its skips, as the listing orders them. */
static void bgm_step(int dir)
{
    BGM_TEST_INDEX += dir;
    if (dir > 0) {
        if (BGM_TEST_ORDER[BGM_TEST_INDEX] == 11 && !UNLOCK_18) BGM_TEST_INDEX++;
        if (BGM_TEST_ORDER[BGM_TEST_INDEX] == 6 && !UNLOCK_17)  BGM_TEST_INDEX++;
        BGM_TEST_INDEX %= 12;
    } else {
        if (BGM_TEST_INDEX < 0) BGM_TEST_INDEX = 11;
        BGM_TEST_INDEX %= 12;
        if (BGM_TEST_ORDER[BGM_TEST_INDEX] == 6 && !UNLOCK_17)  BGM_TEST_INDEX--;
        if (BGM_TEST_ORDER[BGM_TEST_INDEX] == 11 && !UNLOCK_18) BGM_TEST_INDEX--;
    }
    effect(0x200);
}

/* Left/Right with the Options hold repeat: first step on press, then after 21 held frames every 8th frame. */
static int stepped(int bit, int counter)
{
    if (PRESSED(bit)) {
        REPEAT(counter) = 0;
        return 1;
    }
    if (HELD(bit) && ++REPEAT(counter) >= 21 && !(OPT_FRAME & 7))
        return 1;
    if (!HELD(bit))
        REPEAT(counter) = 0;
    return 0;
}

/* 8009387C (Ghidra FUN_8009387c), Confirmed from the listing: SOUND OPTION, input and drawing in one routine. */
void Sound_OptionsPage(void)
{
    int k;

    Options_DrawHeading(1);

    /* Triangle: back to the main list (flash), stop effects; a BGM TEST song fades back to the menu song. */
    if (PRESSED(PAD_TRIANGLE) && !OPT_POPUP && !TRANSITION_BUSY) {
        Options_TransitionStart();
        Sfx_StopAll();
        effect(0x201);
        if (BGM_TEST_ACTIVE) {
            Xa_RequestFade(30);
            Xa_SeekFile(15);
            BGM_MENU_NEXT = 1;
        }
    }
    if (Options_TransitionAtPeak()) {
        OPT_SUBMENU = 0;
        OPT_MAIN_ROW = 0;
    }

    /* Row 1: BGM VOLUME slider (value 0..63) */
    Options_DrawSlider(240, 99, BGM_VOLUME >> 2, 0);                      /* 800972B4 */
    if (OPT_SOUND_ROW == 1 && !OPT_POPUP)
        Options_SliderInput(0);                                          /* 80097054 */
    if (!BGM_FADING)
        Xa_ApplyTrackVolume(g_XaTrackPlaying);

    /* Row 0: Cross opens the SOUND MODE popup (STEREO / MONO) */
    if (PRESSED(PAD_CROSS) && OPT_SOUND_ROW == 0 && !OPT_POPUP && !OPT_S32(0x80191AEC) && !TRANSITION_BUSY) {
        OPT_POPUP = 1;
        OPT_S32(0x80191ABC) = 174; OPT_S32(0x80191AC0) = 63;            /* popup frame x, y */
        OPT_S32(0x80191ACC) = 86;  OPT_S32(0x80191AD0) = 10;            /* inner w, row height */
        OPT_U8(0x80191AD4) = 4;
        OPT_S32(0x80191AF0) = 1; OPT_S32(0x80191AF4) = 0;
        OPT_S32(0x80191AF8) = 17; OPT_S32(0x80191AFC) = 2;
        OPT_POPUP_CHOICE = SOUND_MODE == 1 ? 0 : 1;
        effect(0x201);
    }
    if (!OPT_POPUP && !TRANSITION_BUSY) {
        Options_InputUp(1);
        Options_InputDown(1);
    }
    Options_DrawCursor(1);

    for (k = 0; k < 5; k++)                                              /* palette 6 = focused, 5 = other */
        Font_DrawText(128, 128, 128, (s16)ROW_POS[2 * k], (s16)ROW_POS[2 * k + 1], OPT_SOUND_ROW == k ? 6 : 5, 0, 1,
                      LABELS[k]);

    /* Row 2 value: the song-name sprite of the selected BGM TEST entry (record ORDER[i] + 12) at (228, 119),
     * retail 192 x 20; CE draws it 0 x 0 (the SOUNDTRACK row has no value). */
    sprite(BGM_TEST_ORDER[BGM_TEST_INDEX] + 12, 228, 119, 0 /* retail 192 */, 0 /* retail 20 */, 0, 0);

    /* Row 2: BGM TEST input (retail only; CE_SoundtrackRowUpdate swallows these keys on row 2) */
    if (OPT_SOUND_ROW == 2 && !OPT_POPUP) {
        if (PRESSED(PAD_CROSS) && !TRANSITION_BUSY) {
            /* Fade the current song; Options_UpdateRetail starts the test song when XA goes idle. */
            if (!BGM_FADING) {
                Xa_RequestFade(30);
                BGM_FADING = 1;
            }
            BGM_MENU_NEXT = 0;
            BGM_TEST_ACTIVE = 1;
            Xa_SeekFile(BGM_TEST_ORDER[BGM_TEST_INDEX]);
        }
        if (stepped(PAD_RIGHT, 0))
            bgm_step(+1);
        if (stepped(PAD_LEFT, 1))
            bgm_step(-1);
    }

    /* Row 3: SE VOLUME slider */
    Options_DrawSlider(240, 143, (SE_VOLUME >> 7) & 0xFF, 1);
    if (OPT_SOUND_ROW == 3 && !OPT_POPUP)
        Options_SliderInput(1);

    /* Row 4: VOICE TEST, name in palette 10 at (228, 168); Cross plays it, Left/Right cycle 0..2 */
    Font_DrawText(128, 128, 128, 228, 168, 10, 0, 1, VOICE_NAMES[VOICE_INDEX]);
    if (OPT_SOUND_ROW == 4 && !OPT_POPUP) {
        if (PRESSED(PAD_CROSS) && !TRANSITION_BUSY) {
            Sfx_Stop(VOICE_HANDLE);                                       /* 8002D2DC */
            VOICE_HANDLE = Sfx_PlayHandle(VOICE_SFX[VOICE_INDEX], -1, -1, -1);
        }
        if (stepped(PAD_RIGHT, 2)) {
            if (++VOICE_INDEX >= 3) VOICE_INDEX = 0;
            effect(0x200);
        }
        if (stepped(PAD_LEFT, 3)) {
            if (--VOICE_INDEX < 0) VOICE_INDEX = 2;
            effect(0x200);
        }
    }

    Options_DrawPanel();
    /* Button prompts: "back" always (records 1 and 10), "select" on rows that take Cross (0, 2, 4; records 1, 2). */
    sprite(1, 358, 205, 20, 14, 28, 128);
    sprite(10, 382, 209, 92, 8, 0, 0);
    if (OPT_SOUND_ROW == 0 || OPT_SOUND_ROW == 2 || OPT_SOUND_ROW == 4) {
        sprite(1, 282, 205, 20, 14, 0, 0);
        sprite(2, 306, 209, 44, 8, 0, 0);
    }
}

/*
 * Options_UpdateRetail 80092828, the BGM TEST music hand-off (80092FF8..800930AC), Confirmed: each frame while the
 * Options screen is not leaving (80191AA8 == 0) and XA is idle (g_XaTrackPlaying == -1):
 *
 *     if (BGM_MENU_NEXT) { Xa_ApplyTrackVolume(15); Xa_Play(15, 0); BGM_TEST_ACTIVE = 0; }   // menu song again
 *     else { Xa_ApplyTrackVolume(ORDER[i]); Xa_Play(ORDER[i], 0); BGM_MENU_NEXT = 1; }       // the test song once
 *     BGM_FADING = 0;
 *
 * So a BGM TEST song plays once after the fade and the menu song (track 15) follows. In CE, Cross on row 2 never
 * reaches the page (the SOUNDTRACK row opens the select instead), BGM_MENU_NEXT stays 1 and only the menu song loops;
 * the BGM TEST state is unused but kept (no retail byte of this hand-off is changed).
 *
 * The same routine's exit (80092F48..80093014): after the leave flash, Options_CloseAudio and, when AUTO SAVE
 * (g_Save +0x80) is on, a compare of SOUND MODE, BGM_VOLUME, SE_VOLUME and save +0x16 against the snapshot at
 * 80191B60 (+0x10/+0x12/+0x14/+0x16, +0x80): any change -> game state 32 (save), else state 6.
 */
