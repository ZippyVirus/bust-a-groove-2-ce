/* MANUALLY MAINTAINED readable C. Ending music list (Stage Play, overlay #3) and the XA routines it drives.
 * Decompiled 2026-11-06 for the ending backstory themes (tools/ending_themes.py), from the USA bytes
 * (Studio Stage Play / Main Executable; the candidate's linked overlay was compared word for word, its
 * exe-BSS addresses are these + 0x14A0). Exe BSS names below are Studio addresses.
 *
 * Retail unless marked NEW CE.
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"

/* ---- Main Executable ------------------------------------------------------------------------- */
extern u16 g_XaLength[224];     /* 80048CB0 CE table (retail 80056B88, 32): seconds a track may play  */
extern u8  g_XaVolume[224];     /* 80048E70 CE table (retail 80056BC8, 32): per-track mix level       */
extern s16 g_XaTrack;           /* 8008A350: playing track, -1 (0xFFFF) none                          */
extern s32 g_XaElapsed;         /* 8008A354: playback counter, /60 compared with g_XaLength            */
extern s16 g_XaFlags;           /* 8008A348: bit 0 loop, bit 1 fade-out                                */
extern u8  g_XaFadeTotal, g_XaFadeLeft;   /* 8008A330 / 8008A331 (Xa_RequestFade 80035A80)          */
extern u8  g_XaApplied;         /* 8008A35C: applied mix level (Xa_ApplyTrackVolume)                  */

/* 800358C8 Xa_StopNow (Confirmed, Studio decompilation 2026-11-06): CdControl(0x0B) (CdlMute), then
 * CdlPause (command 9 through 800441CC) until accepted; no track, counter 0, flags 0; re-applies the
 * current mix level. Every music-list step and the elapsed-length stop below end a clip with it. */
void Xa_StopNow(void);

/* 80035AA8 Xa_Update (Confirmed, Studio decompilation 2026-11-06). Per frame. */
void Xa_Update(int arg)
{
    if (arg == 1)
        FUN_800359F8();                                  /* raw packed CD read position query, NOT elapsed increment;
                                                         * full USA reconstruction: feature_integration/retail_xa_helpers.c */
    if (g_XaTrack == -1)
        return;
    if (g_XaLength[g_XaTrack] <= g_XaElapsed / 60) {     /* a clip ends by its LENGTH entry */
        if (!(g_XaFlags & 1))
            Xa_StopNow();
        else {
            int t = g_XaTrack;                           /* looping songs restart */
            g_XaTrack = -1;
            Xa_Play(t, 1);
        }
    }
    if (g_XaFlags & 2) {                                 /* fade-out requested */
        if (g_XaFadeLeft-- == 0) {
            g_XaFadeTotal = g_XaFadeLeft = 0;
            Xa_StopNow();
        } else
            Xa_ApplyCdMixVolume((g_XaFadeLeft * 0x1000 * g_XaApplied / g_XaFadeTotal) >> 12 & 0xFF);
    }
}

/* 80035760 Xa_Play(track, loop) (Confirmed for the parts below, 2026-11-06; the CE hook chain at 80035768
 * (fever, added-stage route, Frida, soundtrack swap 2/4/5/7 -> +16) runs before 80035770).
 * Refuses (returns -1) when track >= 224 (CE limit, retail 32) or while another track plays: callers stop
 * first. Otherwise CdlMute, CdlSetfilter {file 1, channel = track & 7}, CdlSetmode 0xC8, retries the
 * read at XA file track >> 3's position (table filled at boot by name lookup), CdlDemute, then records
 * g_XaTrack = track and the loop flag. One XA channel streams at a time: a second song cannot be mixed
 * at run time, which is why the CE backstory themes are mixed into the narration clips offline. */
int Xa_Play(int track, int loop);

/* ---- Stage Play (overlay #3), inside the ending update (state 27, 800927F8) ------------------- */
extern s32 *g_EndingMusicList;  /* 801C9D88: {time, track} pairs, a negative time ends the list      */
extern s32  g_EndingMusicState; /* 801C9D8C                                                           */
extern s32  g_EndingTimer;      /* 801C9EA0: 1/60 s (advances 2 per 30 fps frame)                     */
extern s8   g_EndingTrack;      /* 801C9E93: last requested track; 31 = credits starts the roll       */
extern u32  g_XaStartPos;       /* 8005F7D4: read position when the clip was requested                */
extern u32  g_XaReadPos;        /* 8008A358 / 8008A34C: CD read position words (libcd callback)       */

/* 80092AAC..80092BA8 (Confirmed, USA bytes, 2026-11-06). The CE host-events helper at 800925F0 runs first
 * (slots 6..8, ending_host_events) and returns g_EndingMusicState. */
static void EndingMusic_Step(int *ready /* sp+0x60 */)
{
    s32 track;

    switch (g_EndingMusicState) {
    case 0:                                              /* wait for the next entry's time */
        if (g_EndingMusicList[0] < 0 || g_EndingTimer < g_EndingMusicList[0])
            return;
        Xa_StopNow();                                    /* cuts the previous clip */
        track = g_EndingMusicList[1];
        /* NEW CE (80092B08 jal 800926C8, 2026-11-06): track = CE_EndingMusic_SoundtrackTrack(track);
         * see below. Retail had the load-delay nop here. */
        Xa_ApplyTrackVolume(track & 0xFF);              /* 80035BE0: master * g_XaVolume[track] / 127 */
        Xa_Play(track, 0);
        MUSIC_BUSY_S4_0C64 = 1;                          /* *(s4 + 0xC64), Unknown */
        g_EndingMusicState = 1;
        g_EndingTrack = (s8)track;
        g_XaStartPos = g_XaReadPos /* 8008A358 */;
        return;
    case 1:                                              /* until the stream has moved */
        *ready = 1;
        RAM(u32, 0x8008A354) = 0;                        /* g_XaElapsed restarts with the stream */
        if (g_XaStartPos < RAM(u32, 0x8008A34C)) {
            MUSIC_BUSY_S4_0C64 = 0;
            g_EndingMusicState = 2;
            g_EndingMusicList += 2;                      /* next {time, track} */
        }
        return;
    default:                                             /* 2, 3: two settle frames, then 0 */
        *ready = 1;
        if (++g_EndingMusicState >= 4)
            g_EndingMusicState = 0;
        return;
    }
}

/* NEW CE: 800926C8..80092707 (16 words in the unreachable tail of the retail hard-coded pointer code;
 * the CE pointer-table init jumps from 800925E8 to 80092708). Hand-assembled by tools/ending_themes.py
 * swap_code(); entered with s0 = the list's track (loaded in the jal's delay slot), returns it in s0.
 * Tracks >= 32 whose channel has a TWEAKS > SOUNDTRACK bit set (8004F687: ch 7 Kitty-N 1, ch 4 Kelly 2,
 * ch 5 Shorty 4, ch 2 Comet 8) move to their JP-theme copy: Comet +4 (ch 6 of the same odd file), the
 * others +8 (same channel of the next, even file). Capoeira's ch-2 tracks on even files move as well
 * and find an identical copy there. */
static s32 CE_EndingMusic_SoundtrackTrack(s32 track)
{
    u32 nibble;

    if ((u32)track >> 5 == 0)
        return track;
    nibble = (0x00802401u << (4 * (track & 7))) & ((u32)RAM(u8, 0x8004F687) << 28);
    if (nibble == 0)
        return track;
    return track + ((s32)nibble < 0 ? 4 : 8);
}
