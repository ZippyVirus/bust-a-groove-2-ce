/* MANUALLY MAINTAINED readable C. XA track -> disc position (Xa_Play 80035760) and the NEW CE track map
 * (tools/xa_track_map.py, 2026-11-12). Decompiled 2026-11-12 from the USA candidate's executable bytes
 * (BAG2_build/candidate/files/SLUS_011.59, 17bbea98); every statement below was checked against the disassembly,
 * line by line. Addresses are linked addresses (Studio addresses are the same below the BSS: the globals at
 * 8008xxxx are Studio + 0x14A0).
 *
 * Retail unless marked NEW CE.
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed short s16;

extern s16 g_XaTrack;          /* 8008B7F0 (Studio 8008A350): playing track, -1 none                              */
extern s16 g_XaLoop;           /* 8008B7E8: loop flag, = loop & 1                                                  */
extern u32 g_XaStartPos;       /* 8008B7F8 / 8008B7EC: read position words, set below                              */
extern u8  g_XaChannel;        /* 8008B7FD: channel of the playing track                                           */
extern u8  g_XaFilePos[28][4]; /* 80038988: CdlLOC of each XA file (min, sec, frame, 0), index = track >> 3. 28
                                  entries = 112 bytes. Retail 32 tracks / 8 = 4 entries; the CE grew it to the 24
                                  ending files + 4 BUST2_0x files. Filled at boot (80035640 area: CdSearchFile of
                                  the name list at 8004F950, copying each result's 4-byte position).               */
extern u16 g_XaLength[224];    /* 80048CB0: seconds a track may play (CE table, retail 80056B88 x 32)              */
extern u8  g_XaVolume[224];    /* 80048E70: per-track level (CE table, retail 80056BC8 x 32)                       */

int  CdControl (int cmd, void *param, void *result);   /* 80043F5C: issue a command                                 */
int  CdControlB(int cmd, void *param, void *result);   /* 800441CC: issue; returns 0 until the drive accepts it     */
enum { CdlSetloc = 2, CdlPause = 9, CdlDemute = 0x0C, CdlMute = 0x0B, CdlSetfilter = 0x0D, CdlSetmode = 0x0E,
       CdlSeekL = 0x15, CdlReadS = 0x1B };

/* NEW CE (tools/xa_track_map.py): 80056B88 XaMap_Lookup, scanning the pair list at 8004F518
 * ({logical, physical} byte pairs, logical 0 ends it; up to 17 pairs). Identity for every track not listed.
 * Called by the two stubs below with the track in t0; returns the physical track (file * 8 + channel) in t0.     */
extern u8 g_XaMapPairs[36];                            /* NEW CE 8004F518                                         */
static u32 XaMap_Lookup(u32 track)                     /* NEW CE 80056B88 (hand-assembled, 11 words)              */
{
    const u8 *p = g_XaMapPairs;
    for (;;) {
        u32 logical = p[0];
        p += 2;
        if (logical == 0)
            return track;                              /* end of list: the track plays where its number says     */
        if (logical == track)
            return p[-1];
    }
}

/* 80035760 Xa_Play(track, loop) -> 0, or -1 when refused. Confirmed (this pass: every instruction 80035770..800358C4).
 * The first three words are the CE hook chain: 80035768 `j 8005F6D0` (bag1_fever stub) -> 80038E80 (added-stage /
 * Hamm route) -> 8004AA44 -> 8002ECF0 (soundtrack swap), which returns to 80035770 with a0 possibly rewritten. */
int Xa_Play(int track, int loop)
{
    u8 filter[2], mode;
    int ok, file;
    u8 *loc;

    if (track >= 224 || g_XaTrack != -1)               /* CE limit (retail 32); one track at a time                */
        return -1;
    CdControl(CdlMute, 0, 0);
    filter[0] = 1;                                     /* file number 1: every BAG2 XA file is written as file 1   */
    /* retail: filter[1] = track & 7; */
    filter[1] = XaMap_Lookup(track) & 7;               /* NEW CE hook 800357D0 `j stubA` replaces `andi v1,s1,7`   */
    g_XaChannel = filter[1];                           /* 8008B7FD                                                 */
    CdControlB(CdlSetfilter, filter, 0);
    mode = 0xC8;                                       /* XA ADPCM on, filter on, 2x speed, send sectors           */
    CdControlB(CdlSetmode, &mode, 0);
    do {
        /* retail: file = track >> 3; */
        file = XaMap_Lookup(track) >> 3;               /* NEW CE hook 80035810 `j stubB`; v0 = physical track      */
        loc  = g_XaFilePos[file];
        ok   = CdControlB(CdlReadS, loc, 0);           /* retried until the drive takes it                         */
    } while (!ok);
    CdControl(CdlDemute, 0, 0);
    g_XaTrack = track;                                 /* LOGICAL track: Xa_Update, the length and level tables    */
    g_XaLoop  = loop & 1;                              /*   and the ending music state all keep using it          */
    g_XaStartPos = ((u32)loc[0] << 16) + ((u32)loc[1] << 8) + loc[2];   /* BCD min/sec/frame as one word, read back
                                                                           from the table entry (not a sector no.) */
    /* 8008B7F4 = 0: elapsed counter restarts (word at -0x480C) */
    return 0;
}

/* 80035930 Xa_SeekFile(track): when no track plays, CdlSeekL to the file of `track` (file = track >> 3, entry
 * g_XaFilePos[file]) until the drive accepts it. It primes the drive for the select screens' music. NOT remapped
 * by the CE map (no room for a third stub): a moved track primes its logical file, and Xa_Play's ReadS seeks again.
 * Confirmed 2026-11-12 (disassembly 80035930..8003599F). */
void Xa_SeekFile(int track)
{
    if (g_XaTrack == -1)
        while (!CdControlB(CdlSeekL, g_XaFilePos[track >> 3], 0))
            ;
}
