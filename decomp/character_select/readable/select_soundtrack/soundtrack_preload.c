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
#define GAME_TYPE     (*(volatile short *)0x8005E6A4)          /* g_GameType: 2 = VERSUS (Studio address, relinked) */
#define HUD_PACK_ROW  8
#define BUFFER        ((void *)0x800C7800)
#define STATIC_CHILD  11
#define TITLE_CHILD   12

extern void FlushCache(void);                               /* exe 8004B60C: the BIOS FlushCache wrapper */

void Soundtrack_SelectPreload(void)
{
    static const s16 band_a[4] = { 0, 240, 512, 16 }, band_b[4] = { 32, 496, 480, 16 };
    u32 *child, *to;
    int k, n;

    /* SOUNDTRACK (marker 5), and since 2026-11-19 the VERSUS select, whose stage select lists a stage's songs too
     * (select_soundtrack.c); since 2026-11-22 also the ONE PLAYER select (the RANDOM cell's name) and, with it, any
     * select of game types 1 and 2 without a CE marker; all but SOUNDTRACK leave out the last upload, its heading */
    if (CE_MARKER == 5 || (!CE_MARKER && (unsigned short)(GAME_TYPE - 1) < 2)) {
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
                /* the child starts with its upload table: count, then {x, y, w, h; offset} (2026-11-19) */
                n = child[0] - (CE_MARKER != 5);
                for (k = 0; k < n; k++)
                    LoadImage((const s16 *)&child[1 + 3 * k], (const u8 *)child + child[3 + 3 * k]);
                DrawSync(0);
            }
            /* the package's resident parts (select_soundtrack.c GAP("r"), "q", "s", "t": RAM unused while the select runs;
             * HUD pack child CODE_CHILD, 2026-11-19; a table of {address, words, words...} since 2026-11-22), copied word
             * for word, then the instruction cache flushed as the ending viewer does before running its unpacked code */
            if (((u32 *)BUFFER)[1] > CODE_CHILD) {
                Archive_GetChild(BUFFER, CODE_CHILD, &child);
                for (n = *child++; n > 0; n--) {
                    to = (u32 *)*child++;
                    for (k = *child++; k > 0; k--)
                        *to++ = *child++;
                }
                FlushCache();
            }
        }
    }
    Gaso_SelectSetup();
}
