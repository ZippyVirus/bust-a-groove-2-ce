/*
 * soundtrack_preload.c -- NEW CE CODE, 2026-11-18: the song-title textures for the SOUNDTRACK character select.
 *
 * The SOUNDTRACK screen (CE marker 5, select_soundtrack.c) draws the arcade-style song titles and the note of the match
 * intro HUD. They are children 11 (band A, VRAM (0,240) 512x16 words: the title pieces and the note block) and 12
 * (band B, (32,496) 480x16) of the HUD pack, BUST2.BIN entry 8 (tools/song_title.py); a match uploads them in
 * CE_SongTitle_Load (timing_display.c). On the select screen those rows are unused (runtime VRAM dumps 2026-11-18,
 * notes/soundtrack_menu_20261118/runtime/vram_select.json).
 *
 * The select setup chain (CE_LoadStagePickerThenMusic -> 800A8A00 Burger Dog -> Gas-O -> Pinky -> Hamm, then
 * SelectMusic_Start) runs before the select music starts, so a CD read here does not interrupt a song. Burger Dog's
 * setup tail (800A8A60) enters here instead of Gaso_SelectSetup; in marker 5 the HUD pack is read into the dead
 * entry-13 buffer that Gaso_SelectSetup fills with row 212 right after (800C7800, 201,976 bytes; the pack is about
 * 113 KB), the two bands are uploaded and drawn out (DrawSync) before that buffer is overwritten. Otherwise nothing
 * happens. Linked at CE Select Assets and Hooks 800A8330 (zero padding after the RANDOM helper, no references; tools/
 * select_soundtrack.py checks it).
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

extern int Archive_LoadEntry(int row, void *dest);          /* exe 8001F6C0, synchronous */
extern int Archive_Valid(void *pack);                        /* exe 8001F86C: 0 = read again (the HUD pack loader's loop) */
extern int Archive_GetChild(void *pack, int child, u32 **out); /* exe 8001F8CC */
extern void LoadImage(const s16 *rect, const void *pixels); /* exe 80048234 */
extern int DrawSync(int mode);                              /* exe 80047F88 */
extern void Gaso_SelectSetup(void);                         /* 800A8260: loads row 212 into the same buffer */

#include "soundtrack_preload_data.h"                         /* generated: US/JP/KR lettering, scroll arrow */

#define CE_MARKER     (*(volatile u8 *)0x8002ED48)
#define HUD_PACK_ROW  8
#define BUFFER        ((void *)0x800C7800)
#define STATIC_CHILD  11
#define TITLE_CHILD   12

/* Small text in the stats lettering at 3/4 size in the variant hint's palette (font 2, the narrower 10-row cut of the stats
 * font: font 1 at 3/4 needs 68 + 58 px for RARELY / OFTEN, the card is 109 wide; font 2 needs 44 + 37, runtime 2026-11-18), as the variant package draws CHANGE
 * VARIANT: L1/R1 (select_variants.c draw_small_text); right = 1 aligns its end at x. Capitals and spaces (font 1 has no
 * space glyph). Used by the SOUNDTRACK bar for RARELY / OFTEN (user, 2026-11-18); here because the select package in row
 * 212 had no room, and this region stays resident on the select screen. NEW CE. */
extern int PolyFT4_DrawRect(u8 r, u8 g, u8 b, int x0, int y0, int x1, int y1, u8 u, u8 v, unsigned short clut, u8 tw,
                            u8 th, unsigned short tpage, int semi, u32 *ot);           /* select 80095830 */
typedef struct { char *name; s16 a, b, c, d, e; u8 u, v; s16 w, h; unsigned short clut, tpage; } FontSheet;   /* TimSprite */
#define LABEL_PALETTE 5                                    /* select_variants.c HINT_PALETTE */
#define LABEL_BRIGHT  0xB0                                 /* between the hint's 0x80 and the 0xE0 the user found too bright */

void Soundtrack_SelectPreload(void)
{
    static const s16 band_a[4] = { 0, 240, 512, 16 }, band_b[4] = { 32, 496, 480, 16 };
    u32 *child;
    int k;

    if (CE_MARKER == 5) {
        do                          /* as the match's HUD pack loader (8003227C) */
            Archive_LoadEntry(HUD_PACK_ROW, BUFFER);
        while (!Archive_Valid(BUFFER));
        if (((u32 *)BUFFER)[1] > TITLE_CHILD) {
            Archive_GetChild(BUFFER, STATIC_CHILD, &child);
            LoadImage(band_a, child);
            DrawSync(0);
            Archive_GetChild(BUFFER, TITLE_CHILD, &child);
            LoadImage(band_b, child);
            DrawSync(0);
            /* then the SOUNDTRACK art (HUD pack child ART_CHILD, song_title.py install): the US / JP / KR tags into band B
             * page 22's free texels, the scroll arrow (page 20's tail), the controller hint beside band B, and their CLUTs
             * under the title CLUT rows, all free on this screen (select_soundtrack.py art_layout) */
            if (((u32 *)BUFFER)[1] > ART_CHILD) {
                Archive_GetChild(BUFFER, ART_CHILD, &child);
                for (k = 0; k < ART_UPLOADS; k++)
                    LoadImage(art_rect[k], (const u8 *)child + art_offset[k]);
                DrawSync(0);
            }
        }
    }
    Gaso_SelectSetup();
}

void Soundtrack_SmallText(const char *text, int x, int y, int right)
{
    const u8 *table = *(const u8 * volatile *)(LINKED_FONT_TABLES + 8), *g;   /* font 2: the stats lettering, narrower */
    const FontSheet *sheet = (const FontSheet *)LINKED_FONT_SHEETS;
    const char *p;
    int w = 0, a = 0;
    for (p = text; *p; p++)
        w += *p == ' ' ? 9 : table[4 + 3 * (*p - 32) + 2];
    if (right)                      /* the ink's end at x: each glyph's width ends with one spacing column */
        x -= (w - 1) * 3 / 4;
    for (p = text; *p; p++) {
        if (*p == ' ') {
            a += 9;
            continue;
        }
        g = table + 4 + 3 * (*p - 32);
        PolyFT4_DrawRect(LABEL_BRIGHT, LABEL_BRIGHT, LABEL_BRIGHT, x + a * 3 / 4, y, x + (a + g[2]) * 3 / 4, y + table[2] * 3 / 4, sheet->u + g[0],
                         sheet->v + g[1], sheet->clut + LABEL_PALETTE * 0x40, g[2], table[2], sheet->tpage, 0,
                         (u32 *)(*(u8 * volatile *)LINKED_ORDERING_TABLE + 0x6C));   /* the bar's slot: under the note (0x68), user */
        a += g[2];
    }
}

/* The SOUNDTRACK list's controller hint in the Options screen's own prompt art (tools/soundtrack_hint_art.py): "Square
 * PLAY", or "Square STOP" while the focused song plays (user, 2026-11-18: Square alone plays and stops; the Triangle PLAY
 * piece is gone). Texel for texel, the square 14 rows from y at a fixed place, the word centred on it; the longer word
 * ends at x, where the variant hint ends. NEW CE. */
void Soundtrack_Hint(int x, int y, int stop)
{
    const short *p;
    int k;
    x -= HINT_W;
    for (k = 0; k < 2; k++) {
        p = hint_piece[k + (k & stop)];     /* Square, then PLAY (piece 1) or STOP (piece 2); stop is 0 or 1. 2026-11-19:
                                             * two passes instead of three with a skip, 8 bytes for the arcade titles */
        PolyFT4_DrawRect(0x80, 0x80, 0x80, x + p[5], y + p[6], x + p[5] + p[2], y + p[6] + p[3], p[0], p[1], p[4], p[2],
                         p[3], HINT_TPAGE, 0, *(u32 * volatile *)LINKED_FONT_OT_TOP);
    }
}