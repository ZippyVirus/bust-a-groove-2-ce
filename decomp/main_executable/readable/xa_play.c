/*
 * xa_play.c -- readable reconstruction of Xa_Play 80035760..800358C7 (Main Executable), analysis only (not built).
 * Decompiled 2026-11-18 with Options > SOUNDTRACK (notes/soundtrack_menu_20261118/PLAN.md s5). Evidence: MIPS listing
 * of the current Studio bytes (patches/ghidra/edits.json workspace image), read instruction by instruction.
 *
 * Retail: the third word, 80035768, is `move s1, a0` (s1 = track). CE replaces it with a `j` into a chain of NEW CE
 * routes that each may change s1 and then continue: Fever 8005F6D0 -> Hamm/added-stage route 80038E80 -> Frida
 * 8004AA44 -> Song_XaHook 8002ECF0 (tools/soundtrack_pick.py, NEW CE 2026-11-18) -> back to 80035770. Song_XaHook
 * replaces the retired TWEAKS soundtrack stub at 8002ECF0 (decomp/legacy_features CE_SoundtrackTrack_Legacy):
 *
 *     if (track & 0x100) s1 = track & 0xFF;              // exact request (the SOUNDTRACK preview), no pick
 *     else               s1 = Song_Pick(track);          // registry variant group: the scene's rolled variant
 *
 * Callers found by scanning every component for `jal 80035760` (Confirmed): Main 80035B34 (Xa_Update loop restart,
 * flag 1), Game Flow 800987C4 / 8009DD4C (the match song, track byte 8008A308) and 800990F4 (track 28), Character
 * Select 80092968 (select music 13, or 14 when 8005FB71 is set), Title and Options 80092630, 8009305C / 8009309C (BGM
 * TEST hand-off, decomp/options/readable/sound_options.c) and 800988FC (track 30). 8008A308 is written by the match
 * setups (Main 8001E2D0, Game Flow 80096578 / 80099CA0: = g_Stage 8005FB56, then Scene_LoadStep(0)) and by Game Flow
 * 8009D95C (stage, or table 80052E14[stage - 12] for stages >= 12). So every stage song, Dance View's included,
 * reaches the pick through this entry; which 8009D95C caller is Dance View is not established (Likely Mode 1's).
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

int CdControl(u8 com, u8 *param, u8 *result);        /* 80043F5C */
int CdControlB(u8 com, u8 *param, u8 *result);       /* 800441CC PsyQ LIBCD, Confirmed (psyq_symbols_USA.csv) */

#define g_XaLoop          (*(s16 *)0x8008A348)       /* flag & 1: Xa_Update restarts the track at its end */
#define g_XaStartSector   (*(s32 *)0x8008A34C)
#define g_XaTrackPlaying  (*(s16 *)0x8008A350)       /* -1 idle */
#define g_XaClock         (*(s32 *)0x8008A354)       /* 60 ticks a second since the start */
#define g_XaSector        (*(s32 *)0x8008A358)
#define g_XaChannel       (*(u8 *)0x8008A35D)
#define XA_FILE_POS       ((const u8 *)0x80038988)   /* CdlLOC (minute, second, sector) per XA file, 4 bytes */

/* 80035760, Confirmed: start XA track `track` (file track / 8, channel track % 8). Refused (-1) for track >= 224 or
 * while another track plays. */
int Xa_Play(int track, int flag)
{
    u8 param[8], mode[8];
    const u8 *loc;

    /* 80035768: CE route chain here (see header); retail s1 = track */
    if (track >= 224 || g_XaTrackPlaying != -1)
        return -1;
    CdControl(11 /* CdlMute */, 0, 0);
    param[0] = 1;                        /* CdlFILTER file 1 */
    param[1] = track & 7;                /* channel */
    g_XaChannel = track & 7;
    CdControlB(13 /* CdlSetfilter */, param, 0);
    mode[0] = 200;                       /* 0xC8: double speed, XA-ADPCM, XA filter */
    CdControlB(14 /* CdlSetmode */, mode, 0);
    loc = XA_FILE_POS + 4 * (track / 8);
    while (!CdControlB(27 /* CdlReadS */, (u8 *)loc, 0))
        ;
    CdControl(12 /* CdlDemute */, 0, 0);
    g_XaTrackPlaying = track;
    g_XaLoop = flag & 1;
    g_XaSector = (loc[0] << 16) + (loc[1] << 8) + loc[2];
    g_XaClock = 0;
    g_XaStartSector = g_XaSector;
    return 0;
}
