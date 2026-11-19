/*
 * select_soundtrack.h -- NEW CE (2026-11-18): Options > SOUND OPTION > SOUNDTRACK on the character-select screen (CE
 * marker 5). The package layout shared by the package (select_soundtrack.c, built by tools/select_soundtrack.py) and
 * the code that enters it: the variant package (select_variants.c: pool_frame -> frame, the L1/R1 filter) and Profile_Draw / NameLabel_Draw (select_panels.c: the card and name gates).
 *
 * The package sits in the select extras row (archive row 212, loaded to 800C7800 at every CharacterSelect_Init) at
 * SOUNDTRACK_PACKAGE_ADDR, in the free gap after Gas-O's portrait (800E60A0..800E7000). Outside marker 5 nothing
 * calls it and its `card` byte is zero (the row is reloaded with zeros there), so the gates do nothing.
 *
 * MANUALLY MAINTAINED. Plain C only.
 */
#ifndef SELECT_SOUNDTRACK_H
#define SELECT_SOUNDTRACK_H

#define SOUNDTRACK_PACKAGE_ADDR  0x800E60C0u
#define SOUNDTRACK_MAGIC         0x53540000u   /* lui-only constant */
#define SOUNDTRACK_MARKER        5             /* CE marker 8002ED48 (tools/options_menus/sound_soundtrack.c) */

typedef struct SoundtrackPackage {
    unsigned int magic;                          /* SOUNDTRACK_MAGIC */
    void (*frame)(void);                         /* input, state and drawing, before CharacterSelect_Update (pool_frame) */
    int (*offered)(int object, int identity);    /* L1/R1 and lighting: the entry has two or more songs */
    unsigned char card;                          /* 0: the retail card. Else Profile_Draw draws the stats text at
                                                    brightness 0x80 - card and no frame (the package draws the card),
                                                    nothing at all from 0x80 (always 0x80 on this screen: the card holds
                                                    the song list instead of the stats, user 2026-11-18). */
    unsigned char open;                          /* a list is selected: no name (NameLabel_Draw), variant hint, counter
                                                    or ALT */
    unsigned char pad[2];
} SoundtrackPackage;

#define SOUNDTRACK ((volatile SoundtrackPackage *)SOUNDTRACK_PACKAGE_ADDR)

#endif
