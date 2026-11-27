/*
 * memcard_save.c -- the save-file write, read and load retry (Main Executable): MemCard_Save 800239CC, MemCard_Load
 * 80023C90, MemCard_LoadRetry 80023E90. Compilable C; MemCard_Save and MemCard_Load PROVEN 2026-11-27 by
 * tools/prove_exe.py (tools/proof_units/exe_x1.py) against the USA executable (-DBAG2CE=0), the CE prelink executable
 * (-DBAG2CE=1, unchanged there) and the CE disc (-DBAG2CE=1 -DBAG2CE_LINKED=1). First decompiled 2026-11-18 with
 * Options > SOUNDTRACK (PLAN.md s5); layout notes in notes/native_ids/SAVE_BLOCK.md.
 *
 * The prelink bytes are retail here. The final link (tools/relayout.py) then
 *   - moves g_Save (8004F650 -> 800548CC) and grows the record copy from 0x84 to 0x94 bytes (tools/save_block.py,
 *     cleared[32]): the address follows from the relink map, the size is `RECORD_BYTES` below;
 *   - NEW CE 2026-11-18 (soundtrack_pick.install): MemCard_Save 80023A64 `move v0, a1` -> `jal Song_TailPack`
 *     (8002EF8C: the 56-byte SOUNDTRACK tail into both records at +0x94, inside the checksummed 0xFC bytes, and the
 *     merge flag cleared); MemCard_Load's record copy at 80023D34 -> the save-block load (800565DC, migrates a 0x84
 *     record) and the tail unpack into Song_Ram unless a merge is running.
 * The card I/O (PsyQ LIBAPI open/lseek/read/write/close, the card event helpers) are stubs in the proof.
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

int  open(const char *name, int mode);                  /* 8004B6FC LIBAPI */
int  lseek(int fd, int offset, int whence);             /* 8004B70C */
int  read(int fd, void *buf, int n);                    /* 8004B71C */
int  write(int fd, void *buf, int n);                   /* 8004B72C */
int  close(int fd);                                     /* 8004B73C */
int  MemCard_Ready(int port);                           /* 800238C0 Likely: 0 when the card answers */
int  MemCard_Probe(int port);                           /* 80023814 Confirmed */
int  MemCard_FileMissing(int port);                     /* 80023978 (annotated MemCard_FileExists, Likely): the
                                                           file is created when it returns non-zero, so the
                                                           polarity of that name is reversed (Speculative) */
int  SaveRecord_Bad(const u8 *record);                  /* 80023C48 Confirmed: 0 when word 63 = XOR of words 0..62 */

extern const char g_SaveName[];                         /* 80052848 "bu00:BASLUS-01159..." */
extern const u8 g_SaveHeader[512];                      /* 8005285C card header and icon; byte 3 = block count */
extern u8 g_Save[];                                     /* 8004F650 (relinked to 800548CC) */
#if BAG2CE_LINKED
#define RECORD_BYTES 0x94                               /* save_block.py: cleared[32] */
#define CE_SONG_RAM  ((u8 *)0x80061DA0)                 /* NEW CE: [0] merge flag, [4..0x3B] the SOUNDTRACK tail */
#define CE_SaveBlock_Load ((void (*)(const u8 *, u8 *))0x800565DC)   /* NEW CE save_block.py (literal: final-only) */
static void Song_TailPack(u8 *record)                   /* 8002EF8C NEW CE (soundtrack_pick.install) */
{
    u32 *src = (u32 *)(CE_SONG_RAM + 4), *dst = (u32 *)(record + 0x94);
    int k;
    CE_SONG_RAM[0] = 0;
    for (k = 0; k < 14; k++) {
        dst[k] = src[k];
        dst[k + 0x40] = src[k];                         /* the second record, +0x100 */
    }
}
#else
#define RECORD_BYTES 0x84                               /* 33 words */
#endif

/* 800239CC MemCard_Save(port), Confirmed: header + two identical records (+0x200, +0x300) with the XOR of their first
 * 63 words in word 63, written and read back to verify. 0, -1, or 1 when the file cannot be created. */
int MemCard_Save(int port)
{
    u8 buf[1024], check[1024];
    u32 sum = 0;
    int fd, n, k;

    if (MemCard_Ready(port))
        return -1;
    for (k = 0; k < 1024; k++)
        buf[k] = 0;
    for (k = 0; k < 512; k += 4)
        *(u32 *)(buf + k) = *(const u32 *)(g_SaveHeader + k);
#if BAG2CE_LINKED
    Song_TailPack(buf + 0x200);
#endif
    for (k = 0; k < RECORD_BYTES; k += 4)
        *(u32 *)(buf + 0x200 + k) = *(const u32 *)(g_Save + k);
    for (k = 0; k < RECORD_BYTES; k += 4)
        *(u32 *)(buf + 0x300 + k) = *(const u32 *)(g_Save + k);
    for (k = 0; k < 63; k++)
        sum ^= ((u32 *)(buf + 0x200))[k];
    *(u32 *)(buf + 0x2FC) = sum;
    *(u32 *)(buf + 0x3FC) = sum;
    if (MemCard_Probe(port))
        return -1;
    if (MemCard_FileMissing(port)) {                    /* create with the header's block count */
        fd = open(g_SaveName, ((s8)g_SaveHeader[3] << 16) | 0x200);
        if (fd == -1)
            return 1;
        close(fd);
    }
    fd = open(g_SaveName, 2);
    if (fd == -1)
        return -1;
    n = write(fd, buf, 1024);
    close(fd);
    if (n != 1024)
        return -1;
    fd = open(g_SaveName, 1);
    if (fd == -1)
        return -1;
    n = read(fd, check, 1024);
    close(fd);
    if (n != 1024)
        return -1;
    for (k = 0; k < 1024; k++)
        if (buf[k] != check[k])
            return -1;
    return 0;
}

/* 80023C90 MemCard_Load(port), Confirmed: read the two records (file offset 512) and load the first valid one. */
int MemCard_Load(int port)
{
    u8 rec[512];
    const u8 *use;
    int fd, n;

    if (MemCard_Ready(port))
        return -1;
    fd = open(g_SaveName, 1);
    if (fd == -1 || lseek(fd, 512, 0) == -1)            /* a failed seek leaves the file open */
        return -1;
    n = read(fd, rec, 512);
    close(fd);
    if (n != 512)
        return -1;
    use = rec;
    if (SaveRecord_Bad(use)) {
        use = rec + 256;
        if (SaveRecord_Bad(use))
            return -1;
    }
#if BAG2CE_LINKED
    CE_SaveBlock_Load(use, g_Save);
    if (CE_SONG_RAM[0] == 0) {                          /* not merging: the card's SOUNDTRACK tail wins */
        int k;
        for (k = 0; k < 14; k++)
            ((u32 *)(CE_SONG_RAM + 4))[k] = ((const u32 *)(use + 0x94))[k];
    }
    CE_SONG_RAM[0] = 0;
#else
    {
        int k;
        for (k = 0; k < RECORD_BYTES; k += 4)
            *(u32 *)(g_Save + k) = *(const u32 *)(use + k);
    }
#endif
    return 0;
}

/* 80023E90 MemCard_LoadRetry(port), Confirmed (unchanged in CE; not a proof unit): MemCard_Load up to six times. The
 * merge callers (8002436C AUTO SAVE switched on, 80025040 state 32) call CE Song_LoadMerge 8002EFC0 instead in the
 * final image (it sets the merge flag and jumps here). */
int MemCard_LoadRetry(int port)
{
    int tries;
    for (tries = 1; ; tries++) {
        if (!MemCard_Load(port))
            return 0;
        if (tries >= 6)
            return -1;
    }
}
