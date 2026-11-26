/*
 * xa_beatclock_retail.c -- the XA music player and the clock the beat engine follows (Main Executable).
 *
 * RETAIL RECONSTRUCTION, USA. Read 2026-11-25 from untouched bytes only (static; nothing observed at run time):
 *   SLUS_011.59 sha256 9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab (load 80010000, file +0x800)
 * Listings: notes/vanilla_beatclock_20261125/static/exe_8003564C_xa.lst (+ rdis.py exe ranges quoted below).
 * Map and state tables: notes/vanilla_beatclock_20261125/STATIC_MAP.md. Documentation only, not built.
 *
 * Retail vs CE: decomp/main_executable/readable/xa_play.c, xa_track_map.c and xa_volume_native.c describe the CE
 * image. In CE, Xa_Play's third word is a route-chain jump, the track limit is 224, the file table is 28 CdlLOC
 * entries at 80038988 and 80056B88/80056BC8 hold NEW CE code (XaMap_*). In RETAIL (this file) the limit is 32,
 * the file table is 4 entries at 8008A338 (BSS), 80056B88 is the track-length table and 80056BC8 the per-track
 * volume table. Everything below is retail.
 *
 * Confidence: Confirmed = every statement read from the instruction quoted; Likely = purpose inferred from use;
 * Unknown = role not established. PsyQ names come from decomp/main_executable/psyq_symbols_USA.csv (Confirmed
 * signature matches: CdInit 80040DFC, CdSearchFile 80040FCC, CdControl 80043F5C, CdControlB 800441CC,
 * CdMix 8004431C (shared stub, Unknown which of CdMix/DsMix), VSyncCallback 800403AC, DrawSyncCallback 80047E90).
 */

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* ---- XA player state, BSS 8008A328..8008A35D (all writers listed in STATIC_MAP.md s2) -------------------- */
extern u8  g_XaGetlocResult[8];  /* 8008A328 Confirmed: CdlGetlocL result buffer (Xa_PollPosition 80035A34)      */
extern u8  g_XaFadeLength;       /* 8008A330 Confirmed: fade length in Xa_Update calls (Xa_RequestFade 80035A8C)  */
extern u8  g_XaFadeLeft;         /* 8008A331 Confirmed: calls left in the fade (80035A98, 80035B88)               */
extern u8  g_XaMasterVolume;     /* 8008A332 Confirmed: 0x7F at boot (800356D8); Options writes it (exe 80024D0C) */
extern u8  g_XaFilePos[4][4];    /* 8008A338 Confirmed: CdlLOC of BUST2_01..04.XA, filled once by Xa_Init         */
extern u16 g_XaFlags;            /* 8008A348 Confirmed: bit0 loop at length (80035854), bit1 fade (80035A9C)      */
extern u32 g_XaCurPos;           /* 8008A34C Confirmed: last CD position, BCD mm<<16|ss<<8|ff, -1 = none          */
extern s16 g_XaTrackPlaying;     /* 8008A350 Confirmed: track 0..31 now streaming, -1 = idle                      */
extern s32 g_XaClock;            /* 8008A354 Confirmed: +1 per vertical blank (8001ED48), zeroed on start/stop    */
extern u32 g_XaStartPos;         /* 8008A358 Confirmed: CdlLOC of the track's file, packed like g_XaCurPos        */
extern u8  g_XaTrackVolume;      /* 8008A35C Confirmed: master * table / 127 (80035C2C); restored on stop         */
extern u8  g_XaChannel;          /* 8008A35D Confirmed: CdlSetfilter channel = track & 7 (800357E4)               */

/* ---- exe data (retail values dumped by notes/vanilla_beatclock_20261125/static/xa_chart_facts.py) ---------- */
extern const char *g_XaFileNames[4];     /* 80056B78 Confirmed: "\XA\BUST2_01.XA;1" .. "\XA\BUST2_04.XA;1"         */
extern const u16 g_XaTrackSeconds[32];   /* 80056B88 Confirmed (retail): play length in seconds, Xa_Update 80035AF8 */
extern const u8  g_XaTrackLevel[32];     /* 80056BC8 Confirmed (retail): per-track level, Xa_ApplyTrackVolume       */
extern u8  g_SoundMono;                  /* 8005E6B8 Likely: 0 stereo, else mono (Xa_ApplyCdMixVolume 800359A8)     */

extern u32 g_VblankCount;        /* 8005E7B0 Confirmed: +1 per vertical blank (8001ED38); Game_Main zeroes it at
                                  * 8001EC00 and turns its delta into 8005E6BC each frame (8001EA48..8001EA64)      */
extern s32 g_VSyncInterval;      /* 8005E6CC Likely: argument of Game_Main's VSync call (8001EA30 lw a0 -> jal
                                  * VSync 8004010C); Game Flow sets 2 when the song starts (80098790, 80098820)
                                  * and 0 in match setup / Retry (800965B0, 8003226C) -> 30 fps during the dance    */

int  CdInit(void);                                   /* 80040DFC */
int  CdSearchFile(u8 *fp, const char *name);         /* 80040FCC, returns 0 or -1 on failure */
int  CdControl(u8 com, u8 *param, u8 *result);       /* 80043F5C */
int  CdControlB(u8 com, u8 *param, u8 *result);      /* 800441CC, returns 0 while the command is refused */
void CdMix(u8 *atv);                                 /* 8004431C */
void Pad_Read(void *dst);                            /* 80022940 */
void PadHistory_Record(void);                        /* 800229FC, name Likely (148-entry ring 8005FDB8) */

enum { CdlSetfilter = 0x0D, CdlSetmode = 0x0E, CdlReadS = 0x1B, CdlMute = 0x0B, CdlDemute = 0x0C,
       CdlPause = 0x09, CdlGetlocL = 0x10, CdlSeekL = 0x15 };

/* ============================================================================================================
 * The clock source. Game_Main registers this with VSyncCallback (8001E8A0..8001E8A8) before entering its state
 * loop, so it runs in the vertical-blank interrupt, every 1/60 s (NTSC), independent of game frames.
 * 8001ED0C Game_VSyncCallback (name Likely; behaviour Confirmed). */
void Game_VSyncCallback(void)
{
    Pad_Read((void *)0x80060700);    /* 8001ED18: both pads into the match pad copy                      */
    PadHistory_Record();             /* 8001ED20: g_PadHistoryIndex 800606F8 = (idx + 1) % 148; copy
                                      *           80060700.. into ring 8005FDB8 + idx*8 (+0x4A0 for pad 2) */
    g_VblankCount++;                 /* 8001ED2C..8001ED38                                                 */
    g_XaClock++;                     /* 8001ED3C..8001ED48: unconditional -- never frozen, only zeroed      */
}
/* Consequences (Confirmed from the instructions above and the writers in STATIC_MAP.md s2):
 *  - g_XaClock is NOT derived from the CD. It counts vertical blanks since the last zeroing. The CD is only used
 *    once per song start to decide WHEN to zero it (Game Flow Match_StartMusic, beat_engine_retail.c).
 *  - Pad history slot k and the clock value are written in the same interrupt, so PadJudge_ReadBar can turn a
 *    history slot into a clock time: slot (g_PadHistoryIndex - g_FrameStep + 1) <-> g_XaClock - g_FrameStep + 1
 *    (80011C6C..80011CC0). Input timing is exact to one vertical blank regardless of the game frame rate.
 *  - 8001ED54 (DrawSyncCallback, 8001E8B0..8001E8B4) stores the root-counter time 800227EC into 8005E7CC; it does
 *    not touch the clock. */

/* ============================================================================================================
 * 8003564C Xa_Init, Confirmed. Called once from Game_Main (8001E8D8). */
int Xa_Init(void)
{
    u8 fp[0x18];
    int i;
    while (CdInit() == 0) ;                               /* 80035660..80035668 */
    for (i = 0; i < 4; i++) {                             /* s0 = 3 .. 0, 800356B4..800356B8 */
        while ((unsigned)(CdSearchFile(fp, g_XaFileNames[i]) + 1) < 2) ;   /* retry while 0 or -1, 80035684..80035694 */
        *(u32 *)g_XaFilePos[i] = *(u32 *)fp;              /* CdlLOC (minute, second, sector BCD) 8003569C..800356AC */
    }
    Xa_Stop();                                            /* 800356C0 */
    g_XaMasterVolume = 0x7F;                              /* 800356D8 */
    Xa_ApplyCdMixVolume(0x7F);                            /* 800356D4 */
    return 0;
}

/* 800356F8 Xa_Stop, Confirmed. Callers: Game Flow prepare step 0 (1P 8009649C, VS 80099BC8, Practice 8009D890),
 * the state-33 mode change 8002A798 (8002A7A0), attract demo 8001E214, others in the exe (80024F48, 80035510). */
void Xa_Stop(void)
{
    Xa_StopNow();                                         /* 80035700 */
    g_XaTrackPlaying = -1;                                /* 80035714 */
    g_XaFlags = 0;                                        /* 8003571C */
    g_XaChannel = 0;                                      /* 80035728 */
    g_XaClock = 0;                                        /* 80035730 */
    g_XaStartPos = 0xFFFFFFFF;                            /* 80035738 */
    g_XaCurPos = 0xFFFFFFFF;                              /* 8003574C (delay slot) */
    CdControl(CdlMute, 0, 0);                             /* 80035748 */
}

/* 80035760 Xa_Play(track, loop), Confirmed. track = file*8 + channel: file BUST2_0(track/8 + 1).XA, channel
 * track & 7. Every song in a file is read from the FILE START (CdlReadS at g_XaFilePos[track/8]); the channel
 * filter picks the song. Returns -1 when refused, 0 when started. */
int Xa_Play(int track, int loop)
{
    u8 filter[8], mode[8];
    int file;
    if (track >= 32 || g_XaTrackPlaying != -1) return -1;   /* 80035774 slti 0x20; 80035798..800357A0 */
    CdControl(CdlMute, 0, 0);                             /* 800357B8 */
    filter[0] = 1;                                        /* 800357D4: XA file number 1 (every BUST2_0n.XA) */
    filter[1] = track & 7;                                /* 800357D0/800357DC */
    g_XaChannel = track & 7;                              /* 800357E4 */
    CdControlB(CdlSetfilter, filter, 0);                  /* 800357E0 */
    mode[0] = 0xC8;                                       /* 800357FC: double speed | XA-ADPCM | SF filter */
    CdControlB(CdlSetmode, mode, 0);                      /* 800357F8 */
    file = track / 8;                                     /* 80035810..80035820 (signed /8) */
    while (CdControlB(CdlReadS, g_XaFilePos[file], 0) == 0) ;   /* 8003582C..80035834: retried until accepted */
    CdControl(CdlDemute, 0, 0);                           /* 80035840 */
    g_XaTrackPlaying = track;                             /* 80035850 */
    g_XaFlags = loop & 1;                                 /* 80035800/80035854 */
    g_XaStartPos = (g_XaFilePos[file][0] << 16) + (g_XaFilePos[file][1] << 8) + g_XaFilePos[file][2];
                                                          /* 80035864..80035898 (two stores, same value) */
    g_XaClock = 0;                                        /* 80035888 */
    g_XaCurPos = g_XaStartPos;                            /* 8003589C */
    return 0;                                             /* 80035880 */
}

/* 800358C8 Xa_StopNow, Confirmed. Callers: Xa_Stop, Xa_Update (length reached, fade finished), exe 8001E664,
 * 80035468. */
void Xa_StopNow(void)
{
    CdControl(CdlMute, 0, 0);                             /* 800358D8 */
    while (CdControlB(CdlPause, 0, 0) == 0) ;             /* 800358E8..800358F0 */
    g_XaTrackPlaying = -1;                                /* 8003590C */
    g_XaClock = 0;                                        /* 80035914 */
    g_XaFlags = 0;                                        /* 8003591C: also cancels a fade in progress */
    Xa_ApplyCdMixVolume(g_XaTrackVolume);                 /* 80035900/80035918: undo the fade attenuation */
}

/* 80035930 Xa_SeekFile(track), Confirmed: only when idle, CdlSeekL to the track's file start (retried). */
void Xa_SeekFile(int track)
{
    if (g_XaTrackPlaying != -1) return;                   /* 80035940..8003594C */
    while (CdControlB(CdlSeekL, g_XaFilePos[track / 8], 0) == 0) ;   /* 80035960..80035984 */
}

/* 800359A0 Xa_ApplyCdMixVolume(gain), Confirmed. CdlATV order L->L, L->R, R->R, R->L. */
void Xa_ApplyCdMixVolume(u8 gain)
{
    u8 atv[4];
    if (g_SoundMono == 0) { atv[0] = gain; atv[1] = 0; atv[2] = gain; atv[3] = 0; }   /* 800359B8..800359C8 */
    else { atv[0] = atv[1] = atv[2] = atv[3] = gain >> 1; }                              /* 800359CC..800359DC */
    CdMix(atv);                                                                          /* 800359E0 */
}

/* 800359F8 Xa_PollPosition, name Likely, behaviour Confirmed. Reached only from Xa_Update(1). */
void Xa_PollPosition(void)
{
    if (g_XaTrackPlaying == -1) { g_XaCurPos = 0xFFFFFFFF; return; }   /* 80035A10..80035A20 */
    CdControlB(CdlGetlocL, 0, g_XaGetlocResult);          /* 80035A34: not retried; result may be stale */
    if ((s8)g_XaGetlocResult[1] < 0) return;              /* 80035A3C..80035A44: second byte >= 0x80 = no data */
    g_XaCurPos = (g_XaGetlocResult[0] << 16) + (g_XaGetlocResult[1] << 8) + g_XaGetlocResult[2];
                                                          /* 80035A4C..80035A68: absolute mm:ss:ff, BCD */
}

/* 80035A80 Xa_RequestFade(calls), Confirmed. Callers: Pause_CheckOpen 0x3C (e4 800974C0), challenger 0x43
 * (e4 800971F4), Fever end 0x50 (e4 80099220), exe 8001E528/8001E55C (attract demo). */
void Xa_RequestFade(u8 calls)
{
    g_XaFadeLength = calls;                               /* 80035A8C */
    g_XaFadeLeft = calls;                                 /* 80035A98 */
    g_XaFlags |= 2;                                       /* 80035A90..80035AA4 */
}

/* 80035AA8 Xa_Update(poll), Confirmed. Called ONCE PER GAME FRAME (not per vertical blank) at the top of
 * GameFlow_Update (e4 80096E2C), VsMatch_Update (8009D670), Practice_Update (8009E5E8) and the attract demo
 * (exe 8001E71C), always with poll = g_XaWaitStart 8005F7C4. */
void Xa_Update(int poll)
{
    int t, secs;
    if (poll == 1) Xa_PollPosition();                     /* 80035AB4..80035ABC */
    t = g_XaTrackPlaying;
    if (t == -1) return;                                  /* 80035AD0 */
    secs = g_XaClock / 60;                                /* 80035ADC..80035B0C: 0x88888889 magic, signed */
    if (secs >= g_XaTrackSeconds[t]) {                    /* 80035AF8..80035B14 */
        if (g_XaFlags & 1) {                              /* 80035B1C..80035B28: looping track */
            g_XaTrackPlaying = -1;                        /* 80035B30 */
            Xa_Play(t, 1);                                /* 80035B34 */
        } else {
            Xa_StopNow();                                 /* 80035B44: the match songs (loop = 0) END HERE */
        }
    }
    if (g_XaFlags & 2) {                                  /* 80035B4C..80035B58 */
        if (g_XaFadeLeft == 0) {                          /* 80035B60..80035B68 */
            g_XaFadeLength = 0; g_XaFadeLeft = 0;         /* 80035B74/80035B7C */
            Xa_StopNow();                                 /* 80035B78 */
        } else {
            g_XaFadeLeft--;                               /* 80035B6C/80035B88 */
            Xa_ApplyCdMixVolume((u8)((((u32)g_XaFadeLeft << 12) * g_XaTrackVolume / g_XaFadeLength) >> 12));
                                                          /* 80035B8C..80035BC8 (div by zero -> break 7) */
        }
    }
}
/* Note (Confirmed): the length test uses g_XaClock, so a song "ends" g_XaTrackSeconds[t] * 60 vertical blanks
 * after the clock was last zeroed -- for match songs that is the moment Match_StartMusic saw the CD move. The
 * table is 4..12 s shorter than each channel's audio (xa_chart_facts.log), so the drive is paused before the
 * channel's last sector. */

/* 80035BE0 Xa_ApplyTrackVolume(track), Confirmed. */
void Xa_ApplyTrackVolume(int track)
{
    u32 v = g_XaMasterVolume * g_XaTrackLevel[track & 0xFF];   /* 80035BF0..80035C0C */
    g_XaTrackVolume = (u8)(v / 127);                      /* 80035C10..80035C2C: 0x81020409 magic, >> 6 */
    Xa_ApplyCdMixVolume(g_XaTrackVolume);                 /* 80035C30 */
}

/* ============================================================================================================
 * 8002A798 State33_ChangeMode (name Likely; reached through the state table, no direct caller). Every mode change
 * (Pause QUIT, Practice QUIT, game over, VS exit, ...) stops XA without a fade. */
void State33_ChangeMode(void)
{
    Xa_Stop();                                            /* 8002A7A0 */
    ModeOverlay_Load(*(u8 *)0x80060CC4);                  /* 8002A7B0 (8002A6C0) */
    Sfx_StopAll();                                        /* 8002A7B8 (8002CF88) */
    *(s32 *)0x8005E7B4 = *(s32 *)0x80060CC0;              /* 8002A7C4..8002A7D0: g_GlobalState = g_NextState */
}

/* ============================================================================================================
 * Clock users inside the pad judge (exe, called from Game Flow Match_UpdateFrame). Only the clock arithmetic is
 * written out; the full routines are in decomp/main_executable/readable/pad_input.c (differential-tested against retail).
 *  80011700 PadJudge_OpenWindow(delay): for both side records 8005E2E8 + 0x24*k: +0 = g_XaClock + delay
 *           (80011728..80011744), +4 = 0, +8 = +0x14 = -1, +0x10 = 0.
 *  80011C3C PadJudge_ReadBar(side, rec, window_end): t1 = a3 = g_XaClock (80011C6C/80011C70); record +4 =
 *           g_XaClock (80011CCC); first history slot = g_PadHistoryIndex - g_FrameStep + 1 wrapped by 148
 *           (80011CAC..80011CE8), first time = g_XaClock - g_FrameStep + 1 (80011CB4..80011CB8).
 *  80011F00 PadJudge_FinishBar(side, rec): s1 = g_XaClock (80011F10); timing is measured against
 *           g_BarStartFrame 8005FC0E (80011F3C..80011F74).
 */
