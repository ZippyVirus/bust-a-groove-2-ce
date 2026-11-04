/*
 * select_assets.c -- loading the screen's archive entry, the CE row-40 load
 * hook, and starting the select music.
 * Component: Character Select (80096E3C is CE code inside this program).
 *
 * MANUALLY MAINTAINED readable representation (see select_flow.c header).
 */
#include "../bag2_select_externals.h"

extern TimSprite SelectUiSprites[11];         /* 80096820 */
extern TimSprite Retail_PortraitSprites[19];  /* 80096160 */
extern TimSprite StagePreviewSprites[13];     /* 800964F0 */
extern TimSprite LabelSheets[4];              /* 80096760 */

/* ------------------------------------------------------------------------ */
/* 8009281C  SelectAssets_Load                          Likely (callee roles) */
/* ENABLED C (in place, 2026-11-04). Retail-original (67 instructions equal
 * retail). Checked against every instruction: the load repeats until the
 * BPE_ magic is present; the decompressed archive starts at the next word
 * boundary after the compressed copy (signed (size + 3) / 4 * 4); the sound
 * handle is cleared before the bank lookup and set from the bank group.     */
int SelectAssets_Load(void)
{
    int size, child;
    u8 *archive;
    void *bank;
    u8 info[4];                                       /* scratch for Bpe_Decompress; Unknown */

    do {                                              /* retry until the BPE_ magic is present */
        size = Archive_LoadEntry(13, g_Entry13Buffer);
    } while (!IsBpeMagic(g_Entry13Buffer));

    /* Decompressed archive follows the compressed copy, word-aligned. */
    archive = g_Entry13Buffer + ((size + 3) / 4) * 4;
    Bpe_Decompress(g_Entry13Buffer, archive, info);

    g_SelectScreen.sound_handle = 0;
    Archive_GetChild(archive, 0, &bank);              /* child 0: sound groups */
    Sound_SetReverb(3, 0x7F, 0x7F);                   /* reverb type 3, full depth (Likely) */
    g_SelectScreen.sound_handle = (u8)Sound_OpenBankGroup(bank, 0);   /* closed on exit */

    /* Children 1.. are TIMs consumed in this order. UI and label sheets are
     * decompressed and uploaded now; portraits and stage previews are only
     * resolved (pointers into the archive) and uploaded when shown. */
    child = TimTable_DecompressUpload(SelectUiSprites, archive, 1);
    child = TimTable_Resolve(Retail_PortraitSprites, archive, child);
    child = TimTable_Resolve(StagePreviewSprites, archive, child);
    TimTable_DecompressUpload(LabelSheets, archive, child);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80092928  SelectMusic_Start                          Likely (callee roles) */
/* Retail: called from CharacterSelect_Init. CE: reached as the last link of
 * the load chain 80096E3C -> 800A2000 -> 8002D9B4 -> here.                  */
int SelectMusic_Start(void)
{
    int track;
    Xa_Stop();
    Xa_Update(0);
    track = g_ChallengerFlag ? 14 : 13;
    Xa_SeekFile(track);
    Xa_ApplyTrackVolume(track);
    Xa_Play(track, 0);
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 80096E3C  CE_Select_LoadRow40                        Confirmed (CE code) */
/* KEPT AS CE MACHINE CODE (deliberately; read in full 2026-11-04, 13
 * instructions, generated originally by tools/build_frida_select_art.py into
 * the former slot padding after the retail overlay body). This readable body
 * is diagnostic; the compiled CharacterSelect_Init calls the original entry.
 * Reason: Sprite_DrawWaveStrips reads PortraitWaveOffsets (80096DB4, 32
 * entries) with the UNMASKED frame counter for its first strip (a retail
 * quirk), so these bytes are sampled as wave offsets at counters 136..187 of
 * every visit; changing them moves that portrait strip during the wipe.
 * Each link of the load chain is an ordinary o32 function that tail-calls the
 * next, so control finally returns to CharacterSelect_Init.                 */
int CE_Select_LoadRow40(void)
{
    Archive_LoadEntry(40, (void *)0x80098000);        /* the Select Extension package */
    /* FRIDA name label TIM (child 0): RECT at 0x8009802C, pixels at +8. */
    LoadImage((s16 *)0x8009802C, (void *)0x80098034);
    /* j 0x800A2000 with this frame already popped: */
    return CE_Select_LoadIconsAndDescriptors();       /* -> 8002D9B4 -> SelectMusic_Start */
}
