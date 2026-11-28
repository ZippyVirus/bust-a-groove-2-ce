/*
 * xa_volume_native.c -- Xa_ApplyTrackVolume 80035BE0..80035C47 (Main Executable). Compilable C, PROVEN 2026-11-27 by
 * tools/prove_exe.py (tools/proof_units/exe_x1.py; USA, CE prelink and CE disc). Retail bytes first inspected
 * 2026-11-03; the CE body (Studio, 25 of 26 words) is the routing version of game_flow/c_build/xa_volume.c.
 *
 * Retail: level = master (8008A332) x track level (80056BC8[track & 0xFF], 32 tracks) / 127, kept in 8008A35C and
 * applied to the CD mixer. NEW CE (prelink): the level table is the 224-track one at 80048E70 (tools/xa_track_map.py)
 * and stage song 0 / 16 takes the level of the song Xa_Play's route chain will really play (the base character's on
 * the Hamm stage, Frida's 29 on hers; see xa_track_map.c Xa_RouteTrack), then the call is a tail call.
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef unsigned int u32;

void Xa_ApplyCdMixVolume(int volume);                   /* 800359A0 Confirmed */
extern u8 g_XaMasterVolume;                             /* 8008A332 */
extern u8 g_XaVolume;                                   /* 8008A35C */
extern u8 g_XaTrackLevelRetail[32];                     /* 80056BC8 */
#if BAG2CE
extern u8 g_XaTrackLevelCE[224];                        /* 80048E70 NEW CE */
#define CE_STAGE_HANDLER  (*(u32 *)0x80052F44)          /* literal: hand-written CE code, not relinked */
#define CE_BASE_CHAR0     (*(u8 *)0x80052684)
#endif

/* 80035BE0 Xa_ApplyTrackVolume(track), Confirmed */
void Xa_ApplyTrackVolume(int track)
{
    u32 t = track & 0xFF;
#if BAG2CE
    if ((t & 0xEF) == 0) {
        if (CE_BASE_CHAR0 != 0)
            t = CE_BASE_CHAR0;            /* Hamm stage reading (the chain reads it only on that stage; here always) */
        else if (CE_STAGE_HANDLER == 0x801DB214)
            t = 0x1D;
    }
    g_XaVolume = (u8)((u32)g_XaTrackLevelCE[t] * g_XaMasterVolume / 127u);
    Xa_ApplyCdMixVolume(g_XaVolume & 0xFF);
#else
    g_XaVolume = (u8)((int)(g_XaMasterVolume * g_XaTrackLevelRetail[t]) / 127);
    Xa_ApplyCdMixVolume(g_XaVolume);
#endif
}
