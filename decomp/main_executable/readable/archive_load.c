/*
 * archive_load.c -- synchronous BUST2.BIN entry loads, the libetc vblank counter and the
 * sound-effect slot allocator (Main Executable).
 *
 * Archive_OpenToc 8001F454 and Archive_StartRead 8001F5E8: compilable C, vanilla plus the CE rewrite as
 * `#if BAG2CE_LINKED`, PROVEN 2026-11-27 by tools/prove_exe.py (tools/proof_units/exe_x3.py, units Archive_OpenToc /
 * Archive_StartRead) beside the USA executable (BAG2CE 0), the CE prelink executable (BAG2CE 1: the prelink keeps the
 * retail bytes) and the disc's executable (BAG2CE_LINKED 1). The final link (tools/archive_dir.py, archive_dir.install_
 * code) replaces both routines with ../c_build/archive_dir.c, a compact RAM directory (4 bytes per row): that source is
 * included here as the CE code, so it stays the one implementation. The other routines in this file are readable
 * reconstructions (DECOMPILED from the Studio bytes 2026-11-01) not run by a proof.
 *
 * CE 2026-11-27 (disc-size branch, claude/disc-71min-20261127): Archive_PollRead (8001F69C) now jumps to CE code that,
 * after CdReadSync reports the read complete, decodes an LZB-compressed row in place (../c_build/archive_dir.c,
 * ../c_build/lzb.h); Archive_OpenToc no longer reads the file directory (the RAM directory is baked into the
 * executable). Archive_LoadEntry is unchanged. Audit 2026-11-27: every archive reader polls through Archive_PollRead or
 * Archive_LoadEntry. Merged 2026-11-28 after the proofs of 2026-11-27: re-run tools/prove_exe.py for the archive units
 * against a disc built from this source.

 * The CE select setup chain (Burger Dog -> Gas-O -> Pinky -> Hamm) loads its rows with Archive_LoadEntry before the
 * select music starts; a later synchronous read would interrupt the XA music stream.
 */

typedef unsigned char u8;
typedef unsigned int  u32;
typedef short         s16;

extern volatile u32 g_Vcount;               /* 80058790: vblanks since libetc ResetCallback */
int  CdReadSync(int mode, u8 *result);      /* 80044C08: mode 1 = poll, returns sectors left */
void Sfx_PlayInSlot(int slot, int id, int a, int b, int c);   /* 8002D050 */

/* ------------------------------------------------------------------------ */
/* 8004010C  VSync                                       Confirmed           */
/* PsyQ libetc VSync: -1 returns the vblank counter g_Vcount; 1 returns the
 * hsyncs since the last call; 0 / n wait for the next / n-th vblank. NTSC: 60
 * counts per second. (Body summarised: GPU status polling and the wait loop.)   */
int VSync(int mode);

#if BAG2CE_LINKED
/* NEW CE (final link, tools/archive_dir.py): the compact RAM directory. RAM_ROWS and DIR_SECTORS are archive_dir.py's
 * values (568 rows; a 3-sector header read). */
#define RAM_ROWS 568
#define DIR_SECTORS 3
#include "../c_build/archive_dir.c"
#if 0   /* link addresses of the included source's externs (tools/prove_exe.py reads these comments; Studio addresses) */
extern DirEntry g_ArchiveDir[];             /* 8005EEC8: the RAM directory, disc 80060368 (relinked slot 8005FC98 + 0x6D0) */
extern const char s_Root[];                 /* 800102B4 "\\" */
extern const char s_Version[];              /* 800102B8 ";1" */
#endif
#else
/* ------------------------------------------------------------------------ */
/* 8001F454  Archive_OpenToc                             Confirmed           */
/* Decompiled 2026-11-02 (Strike (BAG1) port: why archive rows cannot be appended), every instruction re-checked
 * 2026-11-27. Called once from Game_Main (8001E8F4) with the file name. Builds "\NAME;1" (path[80] initialised from
 * the string "\\" at 800102B4: its two bytes, then memset of the other 78; upper-cased; ";1" at 800102B8), finds it
 * with CdSearchFile (retried while it returns NULL or -1), reads the first two sectors (4096 bytes: room for 511
 * entries) into a stack buffer, retrying until the read completes and the tag is "DF2_", keeps the file's CdlFILE
 * record (position at 8005E7D8 g_Bust2Loc, +6 words), then copies only 0xFB0 bytes (header + 501 entries) to
 * 8005E7F8, which the globals at 8005F7A8 follow. g_ArchiveToc points at the stack buffer during the read (the
 * reads and the magic test go through it) and at the copy afterwards. Returns the entry count. A larger directory
 * needs a larger copy, and the globals after it moved (tools/relayout.py moves the whole BSS by one shift only;
 * notes/strike1_port/PORTING_LOG.md).                                                                        */
typedef struct { u8 minute, second, sector, track; } CdlLOC;   /* BCD, PsyQ libcd */
typedef struct ArchiveToc {                                    /* RAM copy of the BUST2.BIN header */
    char tag[4];                                               /* "DF2_" */
    u32 count;                                                 /* 501 */
    struct { u32 offset, size; } entry[501];
} ArchiveToc;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;  /* PsyQ, 24 bytes */

extern ArchiveToc *g_ArchiveToc;            /* 8005E7F0 */
extern CdlFILE g_Bust2File;                 /* 8005E7D8 (g_Bust2Loc is its .pos) */
extern CdlLOC g_Bust2Loc;                   /* 8005E7D8: BUST2.BIN start on the disc */
extern ArchiveToc g_ArchiveTocCopy;         /* 8005E7F8, 0xFB0 bytes */
extern const char s_Root[];                 /* 800102B4 "\\" */
extern const char s_Version[];              /* 800102B8 ";1" */

/* PsyQ library routines (decomp/main_executable/psyq_symbols_USA.csv; libcd ones Likely by their bodies). */
int  CdPosToInt(const CdlLOC *p);           /* 80040F4C: BCD m:s:f -> sector, minus 150 */
CdlLOC *CdIntToPos(int i, CdlLOC *p);       /* 80043E0C */
int  CdControl(u8 com, const u8 *param, u8 *result);  /* 80043F5C: com 2 = CdlSetloc */
int  CdRead(int sectors, u32 *buf, int mode);         /* 80044A6C: mode & 0x30 picks 2048/2340/2328-byte sectors */
CdlFILE *CdSearchFile(CdlFILE *fp, const char *name);   /* 80040FCC */
char *strcat(char *d, const char *s);       /* 8004B55C: BIOS A(0x15) */
void *memset(void *d, int c, u32 n);        /* 8004B5CC: LIBC memset */
void Memcpy_Fast(void *d, const void *s, int n);        /* 8001F038 */
int  IsDf2Magic(const ArchiveToc *t);       /* 8001F8B4: *(u32 *)t == "DF2_" */

u32 Archive_OpenToc(const char *file)
{
    char path[80];                          /* sp+0x10 */
    u32 buffer[1024];                       /* sp+0x60: the two sectors read */
    CdlFILE fp;                             /* sp+0x1060 */
    u8 result[8];                           /* sp+0x1078 */
    char *c;
    int left;

    path[0] = s_Root[0];                    /* = "\\": the initialiser of a char[80] */
    path[1] = s_Root[1];
    memset(path + 2, 0, 0x4E);
    strcat(path, file);
    g_ArchiveToc = (ArchiveToc *)buffer;
    for (c = path; *c; c++)
        if ((u32)((u8)*c - 'a') < 26)
            *c -= 0x20;
    strcat(path, s_Version);
    do {
        while ((u32)CdSearchFile(&fp, path) + 1 < 2)   /* NULL or -1: search again */
            ;
        CdControl(2, (const u8 *)&fp.pos, 0);
        CdRead(2, (u32 *)g_ArchiveToc, 0x80);
        while ((left = CdReadSync(1, result)) > 0)
            ;
    } while (left != 0 || !IsDf2Magic(g_ArchiveToc));
    g_Bust2File = fp;
    Memcpy_Fast(&g_ArchiveTocCopy, g_ArchiveToc, 0xFB0);
    g_ArchiveToc = &g_ArchiveTocCopy;
    return g_ArchiveTocCopy.count;
}

/* ------------------------------------------------------------------------ */
/* 8001F5E8  Archive_StartRead                           Confirmed           */
/* Seek to the entry's sector (its offset is 2048-aligned) and start a 2048-byte
 * sector read of the whole entry into dest. Returns the entry size in bytes.    */
int Archive_StartRead(int entry, void *dest)
{
    u32 offset = g_ArchiveToc->entry[entry].offset;
    int size = (int)g_ArchiveToc->entry[entry].size;
    CdlLOC loc = g_Bust2Loc;

    CdIntToPos(CdPosToInt(&g_Bust2Loc) + (offset >> 11), &loc);
    CdControl(2 /* CdlSetloc */, (u8 *)&loc, 0);
    CdRead((u32)(size + 0x7FF) >> 11, (u32 *)dest, 0x80 /* CdlModeSpeed, 2048-byte sectors; srl: unsigned */);
    return size;
}
#endif

/* ------------------------------------------------------------------------ */
/* 8001F69C  Archive_PollRead                            Confirmed           */
int Archive_PollRead(void)
{
    u8 result[8];
    return CdReadSync(1, result);           /* > 0 sectors left, 0 done, < 0 error */
}

/* 8001F6C0 Archive_LoadEntry: the C is archive_core.c (proven against the USA, prelink and disc images, batch 10, notes/ce_census_20261126/HANDOFF.md). */

/* ------------------------------------------------------------------------ */
/* 8002D230  Sfx_Play                                    Confirmed           */
/* First free of the 14 eight-byte slots at 8006EEE8 (halfword -1 = free); no
 * free slot drops the sound. Select ids: 0x200 move, 0x201 decide, 0x202 VS.    */
extern s16 g_SfxSlots[14][4];               /* 8006EEE8 */

void Sfx_Play(int id, s16 a, s16 b, s16 c)
{
    int slot;

    for (slot = 0; slot < 14; slot++)
        if (g_SfxSlots[slot][0] == -1)
            break;
    if (slot < 14)
        Sfx_PlayInSlot(slot, id, a, b, c);
}
