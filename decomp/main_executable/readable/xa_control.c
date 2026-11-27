/*
 * xa_control.c -- the XA music stop, CD mixer volume and fade request (Main Executable 800356F8, 800359A0, 80035A80).
 *
 * DECOMPILED IN FULL, COMPILED AND PROVEN 2026-11-27 (decompilation batch 10, group M2, tools/proof_units/exe_m2.py:
 * the USA executable with BAG2CE 0, the candidate's prelink with BAG2CE 1, the disc with BAG2CE_LINKED 1). Vanilla
 * routines that CE calls (Game Flow, Character Select, the CE Xa_ApplyTrackVolume / route chain in xa_track_map.c and
 * xa_volume_native.c); CE did not change their bytes, the final link only relocates the XA globals (+0x14A0). No
 * BAG2CE diff. Supersedes the drafts in decomp/feature_integration/retail_xa_helpers.c (Retail_Xa_ApplyCdMixVolume,
 * Retail_Xa_RequestFade). The other XA routines (Xa_Init, Xa_Play, Xa_SeekFile, Xa_Update) are in xa_track_map.c,
 * Xa_ApplyTrackVolume in xa_volume_native.c. Studio (pre-relink) addresses.
 *
 * The CD library calls are stubs in the proof (never the drive): CdControl records its command and parameter words,
 * CdMix records the four attenuation bytes it is given. Xa_StopNow 800358C8 (pause until the drive accepts, the
 * playing state reset, the applied volume re-sent; retail_xa_helpers.c) is a stub too.
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla (no CE diff in this file) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern u8  g_XaFadeTotal;       /* 8008A330: fade length in frames */
extern u8  g_XaFadeLeft;        /* 8008A331 */
extern s16 g_XaLoop;            /* 8008A348: & 1 restart at the end, & 2 fading out */
extern s32 g_XaStartSector;     /* 8008A34C */
extern s16 g_XaTrack;           /* 8008A350: playing track, -1 none */
extern s32 g_XaClock;           /* 8008A354 */
extern s32 g_XaSector;          /* 8008A358 */
extern u8  g_XaChannel;         /* 8008A35D */
extern u8  g_SoundMode;         /* 8005E6B8: 0 stereo, 1 mono (sound_core.c) */

void Xa_StopNow(void);                                       /* 800358C8 */
int  CdControl(u8 com, const u8 *param, u8 *result);         /* 80043F5C */
int  CdMix(const u8 *atv);                                   /* 8004431C (CdMix | DsMix by signature) */

/* 800356F8 Xa_Stop, Likely: stop now, then forget the track (track -1, flags 0, channel 0, clock 0, sector and start
 * -1) and send CdlMute (0x0B). Returns CdControl's result (callers ignore it). */
int Xa_Stop(void)
{
    Xa_StopNow();
    g_XaTrack = -1;
    g_XaLoop = 0;
    g_XaChannel = 0;
    g_XaClock = 0;
    g_XaSector = -1;
    g_XaStartSector = -1;
    return CdControl(0x0B, 0, 0);
}

/* 800359A0 Xa_ApplyCdMixVolume(volume), Confirmed: the CD-to-SPU attenuation (CdlATV order: L->L, L->R, R->R, R->L).
 * Stereo: level on L->L and R->R. Mono: half the (byte) level on all four. Returns CdMix's result. */
int Xa_ApplyCdMixVolume(unsigned volume)
{
    u8 atv[4];
    u8 level = (u8)volume;

    if (g_SoundMode == 0) {
        atv[0] = level;
        atv[1] = 0;
        atv[2] = level;
        atv[3] = 0;
    } else {
        level >>= 1;
        atv[0] = level;
        atv[1] = level;
        atv[2] = level;
        atv[3] = level;
    }
    return CdMix(atv);
}

/* 80035A80 Xa_RequestFade(frames), Confirmed: a fade-out of `frames` (byte) frames; Xa_Update counts it down (flag 2).
 * Zero is accepted here (what a zero fade then does is Xa_Update's business). */
void Xa_RequestFade(unsigned frames)
{
    u8 n = (u8)frames;

    g_XaFadeTotal = n;
    g_XaFadeLeft = n;
    g_XaLoop |= 2;
}
