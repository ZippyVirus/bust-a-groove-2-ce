/*
 * archive_dir.c -- NEW CE code (2026-11-02) replacing Archive_OpenToc 8001F454 and Archive_StartRead
 * 8001F5E8 (and, since 2026-11-27, the body of Archive_PollRead 8001F69C). The retail routines are decompiled in
 * ../readable/archive_load.c; this is their rewrite for a compact RAM directory. tools/archive_dir.py links it at
 * relinked addresses and installs it in the final link, as tools/added_stages.py does.
 *
 * Retail copies the file's directory to RAM as 8 bytes per row, 501 rows in 0xFB0 bytes, with globals
 * right after it. On disc the directory keeps its format, so every tool still reads it as before; RAM
 * keeps 4 bytes per row in part of the same slot:
 *     u16 sector    the row's first sector in the file (offsets are all 2048-aligned)
 *     u16 size16    its size in 16-byte units, rounded up; bit 15: the row is compressed (2026-11-27)
 * Archive_StartRead returns the rounded size. Readers of that size, from an audit of every module
 * (notes/character_capacity/research/size_users.py): Character Select's row 13 (decompression buffer, 4 bytes later)
 * and Title's rows 9 and 10 (multiples of 16, unchanged). The sector count read is exactly the retail one.
 *
 * 2026-11-27 (NEW CE, notes/disc_71min_20261127/HANDOFF.md):
 *  - The RAM directory is built by the final link (tools/archive_dir.py bake) and loaded with the executable, so
 *    Archive_OpenToc only finds BUST2.BIN (Game_Main's only call; the name argument is that constant) and keeps its
 *    position. The startup clear begins after the directory.
 *  - Compressed rows (tools/archive_dir.py compress, format lzb.h). The read is the same whole-row sector span as
 *    before (the stored bytes are at its start, the rest of the span is the next rows' sectors), so callers' buffers
 *    see no larger write. Archive_StartRead notes a compressed read; Archive_PollRead decodes it in place when
 *    CdReadSync reports it complete and only then returns 0. Every reader polls through Archive_PollRead (directly
 *    or through Archive_LoadEntry, which calls it): no other code calls CdReadSync after an archive read (audit of the
 *    executable and every overlay, 2026-11-27).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u8 minute, second, sector, track; } __attribute__((aligned(4))) CdlLOC;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;
typedef struct { u16 sector, size16; } DirEntry;
#include "lzb.h"

extern CdlLOC g_Bust2Loc;                  /* 8005E7D8, relinked */
extern DirEntry g_ArchiveDir[];            /* the RAM directory (tools/archive_dir.py) */
extern CdlFILE *CdSearchFile(CdlFILE *fp, const char *name);
extern int CdControl(u8 com, const void *param, u8 *result);
extern int CdRead(int sectors, void *buf, int mode);
extern int CdReadSync(int mode, u8 *result);
extern int CdPosToInt(const CdlLOC *p);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);

__attribute__((section(".ce.Archive_Path"))) const char s_Bust2Path[16] = "\\BUST2.BIN;1";

u32 Archive_OpenToc(const char *file)
{
    CdlFILE fp;

    (void)file;
    while ((u32)CdSearchFile(&fp, s_Bust2Path) + 1 < 2)   /* NULL or -1: search again */
        ;
    g_Bust2Loc = fp.pos;
    return 0;                                             /* Game_Main ignores the count */
}

/* The read waiting to be decoded: its buffer and its RAM directory size word (bit 15: compressed). */
__attribute__((section(".ce.Archive_Pending"))) u32 g_ArchivePending[2] = {0, 0};

int Archive_StartRead(int entry, void *dest)
{
    DirEntry e = g_ArchiveDir[entry];
    int size = (int)(e.size16 & 0x7FFF) << 4;
    CdlLOC loc;                            /* CdIntToPos fills minute/second/sector, all CdlSetloc reads */

    CdIntToPos(CdPosToInt(&g_Bust2Loc) + e.sector, &loc);
    CdControl(2 /* CdlSetloc */, &loc, 0);
    CdRead((size + 0x7FF) >> 11, dest, 0x80 /* CdlModeSpeed, 2048-byte sectors */);
    g_ArchivePending[0] = (u32)dest;
    g_ArchivePending[1] = e.size16;
    return size;
}

/* 8001F69C jumps here. Retail: return CdReadSync(1, result). When the read is complete and was a compressed row,
 * decode it in place first (the pending size word is cleared before decoding, so a later poll does nothing). */
__asm__(".section .text.Archive_PollRead,\"ax\",@progbits\n"
        ".globl Archive_PollRead\n"
        ".set noreorder\n"
        "Archive_PollRead:\n"
        "    addiu $sp, $sp, -32\n"                  /* retail's frame: o32 home area 0..15 (libcd writes there), */
        "    sw    $ra, 24($sp)\n"                   /* result 16..23, ra 24 (2026-11-27: a 24-byte frame with ra */
        "    li    $a0, 1\n"                         /* at 16 had its ra overwritten and leaked the stack)      */
        "    jal   CdReadSync\n"
        "    addiu $a1, $sp, 16\n"                   /* result[8] above the home area, as retail */
        "    bnez  $v0, 1f\n"                        /* sectors left or an error: as retail */
        "    lui   $t0, %hi(g_ArchivePending)\n"
        "    lw    $a1, %lo(g_ArchivePending + 4)($t0)\n"
        "    lw    $a0, %lo(g_ArchivePending)($t0)\n"
        "    andi  $t1, $a1, 0x8000\n"
        "    beqz  $t1, 1f\n"
        "    andi  $a1, $a1, 0x7FFF\n"
        "    sw    $zero, %lo(g_ArchivePending + 4)($t0)\n"
        "    jal   Lzb_DecodeAsm\n"
        "    sll   $a1, $a1, 4\n"                    /* size = (size16 & 0x7FFF) << 4 */
        "    move  $v0, $zero\n"
        "1:  lw    $ra, 24($sp)\n"
        "    nop\n"                                  /* load delay: jr must see the reloaded ra (as retail) */
        "    jr    $ra\n"
        "    addiu $sp, $sp, 32\n"
        ".set reorder\n"
        ".previous\n");

/* Lzb_DecodeAsm(a0 = buffer, a1 = size): lzb.h's Lzb_Decode in MIPS I (load delays and branch delay slots explicit;
 * leaf, t0..t9 and v1 only). The magic is not checked: only a compressed row's flag leads here. */
__asm__(".section .text.Lzb_DecodeAsm,\"ax\",@progbits\n"
        ".globl Lzb_DecodeAsm\n"
        ".set noreorder\n"
        "Lzb_DecodeAsm:\n"
        "    lw    $t2, 4($a0)\n"                    /* raw */
        "    lw    $t3, 8($a0)\n"                    /* stream */
        "    move  $t4, $a0\n"
        "    addu  $t5, $a0, $t2\n"                  /* prefix end = buf + raw */
        "1:  beq   $t4, $t5, 2f\n"                   /* prefix to the buffer start */
        "    addiu $t7, $t5, 12\n"                   /*   (delay) stream start, once the loop ends */
        "    lbu   $t6, 12($t4)\n"
        "    addiu $t4, $t4, 1\n"
        "    b     1b\n"
        "    sb    $t6, -1($t4)\n"
        "2:  move  $t5, $t7\n"                       /* t5 = end: the stream's first byte */
        "    addu  $t7, $t5, $t3\n"                  /* t7 = in: one past its last byte */
        "    addu  $t8, $a0, $a1\n"                  /* t8 = out = buf + size */
        "3:  beq   $t7, $t5, 9f\n"                   /* while in > end: a control byte */
        "    addiu $t9, $zero, 8\n"
        "    addiu $t7, $t7, -1\n"
        "    lbu   $v1, 0($t7)\n"
        "4:  beq   $t7, $t5, 9f\n"                   /* up to 8 items, while in > end */
        "    andi  $t0, $v1, 1\n"
        "    bnez  $t0, 5f\n"
        "    srl   $v1, $v1, 1\n"
        "    addiu $t7, $t7, -1\n"                   /* literal */
        "    lbu   $t0, 0($t7)\n"
        "    addiu $t8, $t8, -1\n"
        "    b     6f\n"
        "    sb    $t0, 0($t8)\n"
        "5:  lbu   $t0, -1($t7)\n"                   /* match: A */
        "    lbu   $t1, -2($t7)\n"                   /*        B */
        "    addiu $t7, $t7, -2\n"
        "    andi  $t2, $t0, 15\n"
        "    andi  $t3, $t0, 0xF0\n"
        "    sll   $t3, $t3, 4\n"
        "    or    $t3, $t3, $t1\n"
        "    addiu $t3, $t3, 1\n"                    /* distance */
        "    addiu $t4, $zero, 15\n"
        "    bne   $t2, $t4, 7f\n"
        "    addiu $t2, $t2, 3\n"                    /* (delay) length 3..17 */
        "    addiu $t7, $t7, -1\n"
        "    lbu   $t2, 0($t7)\n"
        "    nop\n"
        "    addiu $t2, $t2, 18\n"                   /* length 18..273 */
        "7:  addu  $t4, $t8, $t3\n"                  /* source: distance above the write position */
        "8:  addiu $t4, $t4, -1\n"
        "    lbu   $t0, 0($t4)\n"
        "    addiu $t8, $t8, -1\n"
        "    addiu $t2, $t2, -1\n"
        "    bnez  $t2, 8b\n"
        "    sb    $t0, 0($t8)\n"
        "6:  addiu $t9, $t9, -1\n"
        "    bnez  $t9, 4b\n"
        "    nop\n"
        "    b     3b\n"
        "    nop\n"
        "9:  jr    $ra\n"
        "    nop\n"
        ".set reorder\n"
        ".previous\n");

/* 8001F69C: retail Archive_PollRead's first words become a jump to the code above (the 36-byte retail body is too
 * small). */
__asm__(".section .text.Archive_PollJump,\"ax\",@progbits\n"
        ".set noreorder\n"
        "    j     Archive_PollRead\n"
        "    nop\n"
        ".set reorder\n"
        ".previous\n");
