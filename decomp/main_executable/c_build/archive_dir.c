/*
 * archive_dir.c -- NEW CE code (2026-11-02) replacing Archive_OpenToc 8001F454 and Archive_StartRead
 * 8001F5E8. The retail routines are decompiled in ../readable/archive_load.c; this is their rewrite
 * for a compact RAM directory. tools/archive_dir.py links it at relinked addresses and installs it in
 * the final link, as tools/added_stages.py does.
 *
 * Retail copies the file's directory to RAM as 8 bytes per row, 501 rows in 0xFB0 bytes, with globals
 * right after it. On disc the directory keeps its format, so every tool still reads it as before; RAM
 * keeps 4 bytes per row, which holds 752 rows in part of the same slot:
 *     u16 sector    the row's first sector in the file (offsets are all 2048-aligned)
 *     u16 size16    its size in 16-byte units, rounded up: at most 1,048,560 bytes
 * Archive_StartRead returns the rounded size. Readers of that size, from an audit of every module
 * (notes/character_capacity/research/size_users.py): Character Select's row 13 (decompression buffer, 4 bytes later)
 * and Title's rows 9 and 10 (multiples of 16, unchanged). The sector count read is exactly the retail one.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 minute, second, sector, track; } __attribute__((aligned(4))) CdlLOC;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;
typedef struct { u16 sector, size16; } DirEntry;

extern CdlLOC g_Bust2Loc;                  /* 8005E7D8, relinked */
extern DirEntry g_ArchiveDir[];            /* the RAM directory (tools/archive_dir.py) */
extern const char s_Root[], s_Version[];   /* 800102B4 "\\", 800102B8 ";1" */
extern char *strcat(char *d, const char *s);
extern CdlFILE *CdSearchFile(CdlFILE *fp, const char *name);
extern int CdControl(u8 com, const void *param, u8 *result);
extern int CdRead(int sectors, void *buf, int mode);
extern int CdReadSync(int mode, u8 *result);
extern int CdPosToInt(const CdlLOC *p);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);

u32 Archive_OpenToc(const char *file)
{
    char path[80];
    u32 buffer[DIR_SECTORS * 512];
    CdlFILE fp;
    u8 result[8];
    char *c;
    u32 count, i;
    int left;

    path[0] = s_Root[0];
    path[1] = 0;
    strcat(path, file);
    for (c = path; *c; c++)
        if ((u8)(*c - 'a') < 26)
            *c -= 0x20;
    strcat(path, s_Version);
    do {
        while ((u32)CdSearchFile(&fp, path) + 1 < 2)   /* NULL or -1: search again */
            ;
        CdControl(2 /* CdlSetloc */, &fp.pos, 0);
        CdRead(DIR_SECTORS, buffer, 0x80);
        while ((left = CdReadSync(1, result)) > 0)
            ;
    } while (left != 0 || buffer[0] != 0x5F324644);    /* "DF2_" */
    g_Bust2Loc = fp.pos;
    count = buffer[1];
    for (i = 0; i < count && i < RAM_ROWS; i++) {
        g_ArchiveDir[i].sector = (u16)(buffer[2 + i * 2] >> 11);
        g_ArchiveDir[i].size16 = (u16)((buffer[3 + i * 2] + 15) >> 4);
    }
    return count;
}

int Archive_StartRead(int entry, void *dest)
{
    DirEntry e = g_ArchiveDir[entry];
    int size = (int)e.size16 << 4;
    CdlLOC loc = g_Bust2Loc;

    CdIntToPos(CdPosToInt(&g_Bust2Loc) + e.sector, &loc);
    CdControl(2 /* CdlSetloc */, &loc, 0);
    CdRead((size + 0x7FF) >> 11, dest, 0x80 /* CdlModeSpeed, 2048-byte sectors */);
    return size;
}
