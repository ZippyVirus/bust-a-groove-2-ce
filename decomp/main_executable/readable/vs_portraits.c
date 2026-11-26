/*
 * Retail BAG2 (USA SLUS_011.59) VERSUS-screen portrait load, Scene_LoadStep (Main 80033324) excerpt
 * 80033390..80033468, readable C checked against the current bytes (decompiled 2026-11-25 for the Robo-Z (1G) P2
 * portrait report, notes/bag1_p2_voices_20261124/HANDOFF.md). Not compiled; Studio addresses.
 *
 * Each side's portrait row comes from LoadPortraits[side][id] (80056990, [2][18] u16; CE moves it to [2][32] and a
 * roster record writes its slot's rows from its template). The CE Studio helpers CE_PortraitRowP1 8003ACCC /
 * CE_PortraitRowP2 8003ACE4 (6 words each) only do that table read; each call is followed by three nops.
 */
typedef unsigned char u8;
typedef unsigned short u16;

extern u8  g_PackedPlayer[2];          /* 8008A318: costume << 5 | id */
extern u16 g_LoadPortraits[2][18];     /* 80056990 */
extern u8 *g_PortraitBuffer;           /* 8008A2E0 (lw -0x5D20) */
extern const void TimTable_PortraitP1[], TimTable_PortraitP1Extra[];   /* 800562CC, 800563EC */
extern const void TimTable_PortraitP2[], TimTable_PortraitP2Extra[];   /* 8005644C, 800564DC */
void Archive_ReadRow(int row, void *buffer);                           /* 8001F6C0 */
int  TimTable_DecompressUpload(const void *table, void *buffer, int n);/* 800302CC */

static void Vs_LoadPortraits(void)
{
    int n;
    /* P1 */
    Archive_ReadRow(g_LoadPortraits[0][g_PackedPlayer[0] & 0x1F], g_PortraitBuffer);
    n = TimTable_DecompressUpload(TimTable_PortraitP1, g_PortraitBuffer, 0);
    /* Robo-Z Gold (11) and Sushi Boy (13): their portrait rows (P1 77 / 83, P2 78 / 84) carry a third TIM, which
     * this second table uploads; every other row has two TIMs. */
    if ((g_PackedPlayer[0] & 0x1F) == 11 || (g_PackedPlayer[0] & 0x1F) == 13)
        TimTable_DecompressUpload(TimTable_PortraitP1Extra, g_PortraitBuffer, n);
    /* P2 */
    Archive_ReadRow(g_LoadPortraits[1][g_PackedPlayer[1] & 0x1F], g_PortraitBuffer);
    n = TimTable_DecompressUpload(TimTable_PortraitP2, g_PortraitBuffer, 0);
    if ((g_PackedPlayer[1] & 0x1F) == 11 || (g_PackedPlayer[1] & 0x1F) == 13)
        TimTable_DecompressUpload(TimTable_PortraitP2Extra, g_PortraitBuffer, n);
}

/* CE (2026-11-25, tools/vs_presentation.py install_portrait_rows, link time): a 1st Groove roster slot (25 / 26)
 * loads its template's rows (Robo-Z (1G): 77 / 78) but failed the id test, skipped the third TIM and showed the wrong
 * picture as P2 ("robo z first groove has their versus sprite facing the wrong direction"). The nops after each
 * helper call now save the row it returned in VsPortraitRows[side] (a 4-byte data-area block), and the id test reads
 * that row instead:  if (row == LoadPortraits[side][11] || row == LoadPortraits[side][13]) upload the extra part.
 * Natives take exactly the retail path (their rows are unique per id). */

/* The VS draw, a later Scene_LoadStep state (readable outline of 80033600..80033C4C):
 *   P1: if (id == 11) draw Robo-Z Gold's extra sprites (80033600); if (id == 13) Sushi Boy's (800336FC, s6 = 13).
 *   P2: if (id == 11) extra sprites (800339EC); if (id == 13) Sushi Boy's (80033A60);
 *       if ((unsigned)(id - 9) < 3) draw the P2 portrait as a sprite, as it is (80033AE8: Bi-O, Capoeira, Robo-Z Gold,
 *       whose P2 rows 52 / 54 / 78 hold their own left-facing art)
 *       else draw it mirrored (80033BE4: every other character's P2 row repeats its P1 art).
 * CE (2026-11-25): the id-11 and id 9..11 tests read VsPortraitRows (P2: row >> 1) instead of the packed id, so a 1st
 * Groove slot on those rows (Robo-Z (1G), Capoeira (1G)) is drawn like its template; the mirror test checks the row
 * against a mask (rows >> 1 are distinct mod 32: sllv moves the row's bit to the sign, bgez = mirrored). The id-13
 * tests stay retail (no port uses Sushi Boy's rows). */
