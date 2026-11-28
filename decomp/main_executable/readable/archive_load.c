/*
 * archive_load.c -- synchronous BUST2.BIN entry loads, the libetc vblank counter and the
 * sound-effect slot allocator (Main Executable).
 *
 * CE 2026-11-27: Archive_PollRead (8001F69C) now jumps to CE code that, after CdReadSync reports the read complete,
 * decodes an LZB-compressed row in place (../c_build/archive_dir.c, ../c_build/lzb.h); Archive_OpenToc no longer reads
 * the file directory (the RAM directory is baked into the executable). Archive_LoadEntry is unchanged and still the
 * retail loop below. Audit 2026-11-27: every archive reader polls through Archive_PollRead or Archive_LoadEntry.
 * CE 2026-11-02: the disc no longer runs Archive_OpenToc or Archive_StartRead as written here. The final link replaces both with
 * ../c_build/archive_dir.c (tools/archive_dir.py), a compact RAM directory. This file stays the record of the retail logic,
 * and the Studio program still holds those bytes.
 *
 * DECOMPILED from the current Studio bytes (Ghidra output reconciled with the disassembly,
 * 2026-11-01). Readable representation; not built into the disc. The CE select setup chain
 * (Burger Dog -> Gas-O -> Pinky -> Hamm) loads its rows with Archive_LoadEntry before the select
 * music starts; a later synchronous read would interrupt the XA music stream.
 */

typedef unsigned char u8;
typedef unsigned int  u32;
typedef short         s16;

typedef struct { u8 minute, second, sector, track; } CdlLOC;   /* BCD, PsyQ libcd */
typedef struct ArchiveToc {                                    /* RAM copy of the BUST2.BIN header */
    char tag[4];                                               /* "DF2_" */
    u32 count;                                                 /* 501 */
    struct { u32 offset, size; } entry[501];
} ArchiveToc;

extern ArchiveToc *g_ArchiveToc;            /* 8005E7F0 */
extern CdlLOC g_Bust2Loc;                   /* 8005E7D8: BUST2.BIN start on the disc */
extern volatile u32 g_Vcount;               /* 80058790: vblanks since libetc ResetCallback */

/* PsyQ library routines, identified by their bodies (Likely: no debug strings). */
int  CdPosToInt(const CdlLOC *p);           /* 80040F4C: BCD m:s:f -> sector, minus 150 */
CdlLOC *CdIntToPos(int i, CdlLOC *p);       /* 80043E0C */
int  CdControl(u8 com, const u8 *param, u8 *result);  /* 80043F5C: com 2 = CdlSetloc */
int  CdRead(int sectors, u32 *buf, int mode);         /* 80044A6C: mode & 0x30 picks 2048/2340/2328-byte sectors */
int  CdReadSync(int mode, u8 *result);      /* 80044C08: mode 1 = poll, returns sectors left */
void Sfx_PlayInSlot(int slot, int id, int a, int b, int c);   /* 8002D050 */

/* ------------------------------------------------------------------------ */
/* 8004010C  VSync                                       Confirmed           */
/* PsyQ libetc VSync: -1 returns the vblank counter g_Vcount; 1 returns the
 * hsyncs since the last call; 0 / n wait for the next / n-th vblank. NTSC: 60
 * counts per second. (Body summarised: GPU status polling and the wait loop.)   */
int VSync(int mode);

/* ------------------------------------------------------------------------ */
/* 8001F454  Archive_OpenToc                             Confirmed           */
/* Decompiled 2026-11-02 (Strike (BAG1) port: why archive rows cannot be appended).
 * Called once from Game_Main (8001E8F4) with the file name. Builds "\NAME;1"
 * (upper-cased; strings 800102B4 "\\" and 800102B8 ";1"), finds it with
 * CdSearchFile, reads the first two sectors (4096 bytes: room for 511 entries)
 * into a stack buffer, retrying until the read succeeds and the tag is "DF2_",
 * keeps the file's CdlFILE record (position at 8005E7D8 g_Bust2Loc, +6 words),
 * then copies only 0xFB0 bytes (header + 501 entries) to 8005E7F8, which the
 * globals at 8005F7A8 follow. g_ArchiveToc points at the stack buffer during the
 * read and at the copy afterwards. Returns the entry count. A larger directory
 * needs a larger copy, and the globals after it moved (tools/relayout.py moves
 * the whole BSS by one shift only; notes/strike1_port/PORTING_LOG.md).          */
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;  /* PsyQ, 24 bytes */
extern CdlFILE g_Bust2File;                 /* 8005E7D8 (g_Bust2Loc is its .pos) */
extern ArchiveToc g_ArchiveTocCopy;         /* 8005E7F8, 0xFB0 bytes */
CdlFILE *CdSearchFile(CdlFILE *fp, const char *name);   /* 80040FCC (Likely: libcd body) */
char *strcat(char *d, const char *s);       /* 8004B55C: BIOS A(0x15) */
void Memcpy_Fast(void *d, const void *s, int n);        /* 8001F038 */

static int IsDf2Magic(const ArchiveToc *t) /* 8001F8B4, Confirmed */
{
    return *(const u32 *)t->tag == 0x5F324644;          /* "DF2_" */
}

u32 Archive_OpenToc(const char *file)
{
    char path[80] = "\\";
    u32 buffer[1024];                       /* the two sectors read */
    CdlFILE fp;
    u8 result[8];
    char *c;
    int left;

    strcat(path, file);
    g_ArchiveToc = (ArchiveToc *)buffer;
    for (c = path; *c; c++)
        if ((u8)(*c - 'a') < 26)
            *c -= 0x20;
    strcat(path, ";1");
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
    CdRead((size + 0x7FF) >> 11, (u32 *)dest, 0x80 /* CdlModeSpeed, 2048-byte sectors */);
    return size;
}

/* ------------------------------------------------------------------------ */
/* 8001F69C  Archive_PollRead                            Confirmed           */
int Archive_PollRead(void)
{
    u8 result[8];
    return CdReadSync(1, result);           /* > 0 sectors left, 0 done, < 0 error */
}

/* ------------------------------------------------------------------------ */
/* 8001F6C0  Archive_LoadEntry                           Confirmed           */
/* Synchronous: restart the whole read until it completes without error.         */
int Archive_LoadEntry(int entry, void *dest)
{
    int size, left;

    do {
        size = Archive_StartRead(entry, dest);
        do
            left = Archive_PollRead();
        while (left > 0);
    } while (left != 0);
    return size;
}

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
