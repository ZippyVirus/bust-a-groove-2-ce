/*
 * xa_track_map.c -- the resident XA streaming routines (Main Executable): Xa_Init 8003564C, Xa_Play 80035760,
 * Xa_SeekFile 80035930, Xa_Update 80035AA8. Compilable C, PROVEN 2026-11-27 by tools/prove_exe.py (units in
 * tools/proof_units/exe_x1.py) against three references: the USA executable (-DBAG2CE=0), the CE prelink executable
 * (-DBAG2CE=1) and the CE disc's executable (-DBAG2CE=1 -DBAG2CE_LINKED=1).
 *
 * First decompiled 2026-11-12 (xa_track_map) and 2026-11-18 (SOUNDTRACK, the former xa_play.c), rewritten 2026-11-27 as
 * the vanilla routines with the CE changes marked:
 *   #if BAG2CE         the prelink (Studio) changes: 224-track limit, the 28-file position / name / length tables in
 *                      reclaimed space, and the hand-assembled route chain Xa_Play's third word jumps into;
 *   #if BAG2CE_LINKED  what tools/relayout.py apply() adds at the final link (tools/final_link_census.py):
 *                      xa_track_map.install (the logical -> physical track table 8004BBC8 read by three stubs, the
 *                      file-name builder 80010E00 Xa_Init calls), bag1_fever.install (the Fever head of the chain),
 *                      soundtrack_pick.install (Song_XaHook at 8002ECF0, replacing the retired TWEAKS swap).
 * Globals are given at their Studio (= retail) addresses; the final mode translates them (BSS +0x14A0). Addresses the
 * CE's hand-written code reads are literal (`CE_*` macros): that code was not relinked, so they must not move.
 *
 * The CD calls are stubs in the proof (their command and parameter bytes are recorded).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef struct { u8 minute, second, sector, track; } CdlLOC;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;

int  CdInit(void);                                      /* 80040DFC PsyQ LIBCD: 1 when the drive answered */
CdlFILE *CdSearchFile(CdlFILE *fp, const char *name);   /* 80040FCC PsyQ LIBCD: 0 not found, -1 busy */
int  CdControl(int com, const u8 *param, u8 *result);   /* 80043F5C PsyQ LIBCD */
int  CdControlB(int com, const u8 *param, u8 *result);  /* 800441CC PsyQ LIBCD: 0 until the drive takes it */
void Xa_Stop(void);                                     /* 800356F8 Likely: Xa_StopNow, then idle state */
void Xa_StopNow(void);                                  /* 800358C8 Confirmed: mute, CdlPause, g_XaTrack = -1 */
void Xa_ResumeTrack(void);                              /* 800359F8 Speculative: Xa_Update(1) calls it first */
void Xa_ApplyCdMixVolume(int volume);                   /* 800359A0 Confirmed */
void Xa_ApplyTrackVolume(int track);                    /* 80035BE0 Confirmed (xa_volume_native.c) */
int  Song_Pick(int track);                              /* 8004BEB4 NEW CE (final link only; soundtrack_lib.c) */
int  Xa_Play(int track, int flag);

extern s16 g_XaLoop;            /* 8008A348: & 1 restart at the end, & 2 fading out */
extern s32 g_XaStartSector;     /* 8008A34C: BCD min:sec:sector of the playing file, as one word */
extern s16 g_XaTrack;           /* 8008A350: playing track, -1 none */
extern s32 g_XaClock;           /* 8008A354: 60 ticks a second since the start */
extern s32 g_XaSector;          /* 8008A358 */
extern u8  g_XaFadeTotal;       /* 8008A330: fade length in frames */
extern u8  g_XaFadeLeft;        /* 8008A331 */
extern u8  g_XaMasterVolume;    /* 8008A332: the SOUND menu's music level */
extern u8  g_XaVolume;          /* 8008A35C: applied level (master x track level / 127) */
extern u8  g_XaChannel;         /* 8008A35D */

/* Retail tables: 4 XA files, 32 tracks */
extern CdlLOC g_XaFilePosRetail[4];            /* 8008A338 */
extern const char *g_XaFileNamesRetail[4];     /* 80056B78 */
extern u16 g_XaLengthRetail[32];               /* 80056B88: seconds a track may play */
#if BAG2CE
/* NEW CE (tools/xa_track_map.py): 28 XA files (BUST2_01..04, BUST2E01..24), 224 tracks */
extern CdlLOC g_XaFilePosCE[28];               /* 80038988 */
extern const char *g_XaFileNamesCE[28];        /* 80048F50 (prelink; the final link builds the names instead) */
extern u16 g_XaLengthCE[224];                  /* 80048CB0 */
#define XA_TRACKS    224
#define XA_FILES     28
#define g_XaFilePos  g_XaFilePosCE
#define g_XaLength   g_XaLengthCE
#else
#define XA_TRACKS    32
#define XA_FILES     4
#define g_XaFilePos  g_XaFilePosRetail
#define g_XaLength   g_XaLengthRetail
#endif

enum { CdlMute = 0x0B, CdlDemute = 0x0C, CdlSetfilter = 0x0D, CdlSetmode = 0x0E, CdlSeekL = 0x15, CdlReadS = 0x1B };

#if BAG2CE_LINKED
/* NEW CE (xa_track_map.install): physical track (file * 8 + channel) of every logical track; the stubs 80056B78,
 * 80056B8C (Xa_Play) and 80056BA0 (Xa_SeekFile) read it. */
#define CE_XA_PHYS     ((const u8 *)0x8004BBC8)
/* NEW CE (xa_track_map.install, 80010E00 XaName): one name buffer "\XA\BUST2_0n.XA;1" / "\XA\BUST2Enn.XA;1" */
#define CE_XA_NAME     ((char *)0x80056BB4)
static char *XaName(u32 file)
{
    char *t = CE_XA_NAME;
    u32 kind = 'E', n = file - 3;
    u32 tens = '0';
    if (file < 4) {
        kind = '_';
        n = file + 1;
    }
    t[9] = kind;
    while (n >= 10) {
        n -= 10;
        tens++;
    }
    t[10] = tens;
    t[11] = n + '0';
    return t;
}
#define XA_PHYSICAL(track) CE_XA_PHYS[track]
#else
#define XA_PHYSICAL(track) (track)
#endif

/* 8003564C Xa_Init, Confirmed: wait for libcd, find every XA file and keep its position, stop, full volume. */
int Xa_Init(void)
{
    CdlFILE fp;
    CdlLOC *pos = g_XaFilePos;
#if BAG2CE_LINKED
    u32 file;
    while (!CdInit())
        ;
    for (file = 0; file < XA_FILES; file++, pos++) {
        while ((u32)((int)CdSearchFile(&fp, XaName(file)) + 1) < 2)   /* retry on 0 and -1 */
            ;
        *pos = fp.pos;
    }
#else
#if BAG2CE
    const char **name = g_XaFileNamesCE;
#else
    const char **name = g_XaFileNamesRetail;
#endif
    int left;
    while (!CdInit())
        ;
    for (left = XA_FILES - 1; left >= 0; left--, name++, pos++) {
        while ((u32)((int)CdSearchFile(&fp, *name) + 1) < 2)
            ;
        *pos = fp.pos;
    }
#endif
    Xa_Stop();
    g_XaMasterVolume = 0x7F;
    Xa_ApplyCdMixVolume(0x7F);
    return 0;
}

#if BAG2CE
/* NEW CE: the route chain 80035768 jumps into (hand assembly; each link may change the track, then continues).
 * Returns the track Xa_Play then plays. Literal addresses: none of it was relinked. */
#define CE_STAGE_HANDLER  (*(u32 *)0x80052F44)   /* Likely: the loaded stage overlay's handler (Hamm 801DB6B8,
                                                     Frida 801DB214) */
#define CE_BASE_CHAR0     (*(u8 *)0x80052684)    /* g_BaseCharacter[0] at its Studio address */
static int Xa_RouteTrack(int t)
{
#if BAG2CE_LINKED
    /* 8005F6D0 bag1_fever.install: track 28 (the Fever loop) gets BAG1 Fever timing unless the code word 80013E18 is
     * the retail jal (an alternative build), and plays as track 22. */
    if (t == 0x1C && *(u32 *)0x80013E18 != 0x0C005E94) {
        ((s16 *)0x8004F274)[0] = 0x71;
        ((s16 *)0x8004F274)[1] = 0x37F;
        Xa_ApplyTrackVolume(0x16);
        t = 0x16;
    } else {
        ((s16 *)0x8004F274)[0] = 0x62;
        ((s16 *)0x8004F274)[1] = 0x30A;
    }
#endif
    /* 80038E80 (Hamm / added-stage route): stage song 0 or 16 on the Hamm stage plays the base character's song,
     * on Frida's it becomes 0 */
    if (((u32)t & 0xFFEF) == 0) {
        if (CE_STAGE_HANDLER == 0x801DB6B8)
            t = CE_BASE_CHAR0;
        else if (CE_STAGE_HANDLER == 0x801DB214)
            t = 0;
    }
    /* 8004AA44 (Frida): track 0 on Frida's stage is her song 29 */
    if (t == 0 && CE_STAGE_HANDLER == 0x801DB214)
        t = 0x1D;
#if BAG2CE_LINKED
    /* 8002ECF0 Song_XaHook (soundtrack_pick.install, NEW CE 2026-11-18): bit 8 asks for the exact track (the
     * SOUNDTRACK preview); otherwise the registry picks the scene's variant, whose own level is applied. */
    if (t & 0x100)
        return t & 0xFF;
    {
        int pick = Song_Pick(t);
        if (pick != (t & 0xFF))
            Xa_ApplyTrackVolume(pick);
        return pick;
    }
#else
    /* 8002ECF0 (prelink; retired TWEAKS soundtrack swap): tracks 7 / 4 / 5 / 2 play their +16 variant when the
     * matching bit of save byte 8004F687 is set */
    {
        u8 flags = *(u8 *)0x8004F687;
        if ((t == 7 && (flags & 1)) || (t == 4 && (flags & 2)) || (t == 5 && (flags & 4)) || (t == 2 && (flags & 8)))
            return t + 0x10;
        return t;
    }
#endif
}
#endif

/* 80035760 Xa_Play(track, flag), Confirmed: start XA track `track` (file track / 8, channel track % 8); refused (-1)
 * when the track is out of range or another track plays. flag & 1: Xa_Update restarts it at its end. */
int Xa_Play(int track, int flag)
{
    u8 filter[2], mode[1];
    const CdlLOC *loc;
#if BAG2CE
    track = Xa_RouteTrack(track);     /* 80035768 `move s1, a0` -> `j` the chain (see above) */
#endif
    if (track >= XA_TRACKS || g_XaTrack != -1)
        return -1;
    CdControl(CdlMute, 0, 0);
    filter[0] = 1;                    /* every BAG2 XA file is written as file 1 */
    /* CE 2026-11-27 (tools/xa_regroup.py, disc-size branch): XaMap_Channel then overwrites it with (XaMap[track] & 8) | 1,
     * i.e. 1 for an even physical file index and 9 for an odd one, the number the regroup writes into that file's
     * sectors. Merged 2026-11-28 after the proofs of 2026-11-27: re-run the XA units against a current disc. */
    filter[1] = XA_PHYSICAL(track) & 7;
    g_XaChannel = filter[1];
    CdControlB(CdlSetfilter, filter, 0);
    mode[0] = 0xC8;                   /* double speed, XA-ADPCM, filter */
    CdControlB(CdlSetmode, mode, 0);
    do {
        loc = &g_XaFilePos[XA_PHYSICAL(track) / 8];
    } while (!CdControlB(CdlReadS, (const u8 *)loc, 0));
    CdControl(CdlDemute, 0, 0);
    g_XaTrack = track;                /* the logical track: Xa_Update, the length and level tables keep using it */
    g_XaLoop = flag & 1;
    g_XaSector = (loc->second << 8) + loc->sector;
    g_XaClock = 0;
    g_XaSector += loc->minute << 16;
    g_XaStartSector = g_XaSector;
    return 0;
}

/* 80035930 Xa_SeekFile(track), Confirmed: when no track plays, CdlSeekL to the track's file until the drive takes it
 * (primes the drive for the select screens' music). The final link remaps it too (stub 80056BA0). */
void Xa_SeekFile(int track)
{
    if (g_XaTrack != -1)
        return;
    while (!CdControlB(CdlSeekL, (const u8 *)&g_XaFilePos[XA_PHYSICAL(track) / 8], 0))
        ;
}

/* 80035AA8 Xa_Update(resume), Confirmed: once a frame. At the track's length (seconds) a looping track restarts and
 * any other stops; while fading (g_XaLoop & 2) the level steps down to 0 and the track stops. */
void Xa_Update(int resume)
{
    int track;
    if (resume == 1)
        Xa_ResumeTrack();
    track = g_XaTrack;
    if (track == -1)
        return;
    if (g_XaClock / 60 >= g_XaLength[track]) {
        if (g_XaLoop & 1) {
            g_XaTrack = -1;
            Xa_Play(track, 1);
        } else {
            Xa_StopNow();
        }
    }
    if (!(g_XaLoop & 2))
        return;
    if (g_XaFadeLeft == 0) {
        g_XaFadeTotal = 0;
        g_XaFadeLeft = 0;
        Xa_StopNow();
        return;
    }
    g_XaFadeLeft--;
    Xa_ApplyCdMixVolume((((int)g_XaFadeLeft << 12) * g_XaVolume / (int)g_XaFadeTotal >> 12) & 0xFF);
}
