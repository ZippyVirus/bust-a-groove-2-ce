/*
 * xa_map.c -- NEW CE code (2026-11-18): the XA track map. Not decompiled original logic.
 * Design: notes/arcade_songs_20261118/PLAN.md s6.5; built and installed by the final link (tools/xa_track_map.py,
 * called from tools/relayout.py apply), so every address here is a linked address. Decompiled retail logic the hooks
 * replace: decomp/main_executable/readable/xa_track_map.c (Xa_Play, Xa_SeekFile, Xa_Init).
 *
 * Retail finds a track on disc from its number alone: file = track >> 3 (g_XaFilePos 80038988, 28 CdlLOC words filled
 * at boot), channel = track & 7. Everything else keyed by a track (the length table 80048CB0, the level table 80048E70,
 * the ending music lists, the song registry, titles, charts, g_XaTrack) stays the LOGICAL track. XaMap holds one byte
 * per logical track 0..223: the PHYSICAL track (file << 3 | channel) that holds its audio; identity for every track that
 * did not move. Three hooks read it:
 *   800357D0 Xa_Play     andi v1, s1, 7      -> j XaMap_Channel   (CdlSetfilter channel = map & 7)
 *   80035810 Xa_Play     bgez s1, 8003581C   -> j XaMap_File      (80035820 takes v0 >> 3 as the file index)
 *   80035960 Xa_SeekFile bgez a1, 8003596C   -> j XaMap_Seek      (the select screens' CdlSeekL to the track's file)
 * Each stub runs with the replaced word's delay slot already executed (800357D4 sb v0; 80035814 move v0, s1;
 * 80035964 nop) and returns to the word after the replaced branch's target logic.
 *
 * RAM. The map takes the 28 XA file-name strings' room: retail and CE searched the 28 files at boot by name from a
 * pointer table (80048F50) of 18-byte strings (80010E00.., 8001F720.., 8004BBC8..), read nowhere else
 * (notes/arcade_songs_20261118/research/ref_scan.py). Xa_Init's search loop (80035670..800356BC, rewritten in place,
 * same 20 words) now builds each name in one template with XaName and searches it, so the strings and the table are
 * free: XaMap 8004BBC8 (224 bytes), XaName 80010E00, the template 80056BB4 (after the stubs, in the retail XA tables slot).
 */
typedef unsigned char u8;

extern int CdSearchFile(void *fp, const char *name);    /* 80040FCC (PsyQ libcd) */
#define STR_(...) #__VA_ARGS__
#define STR(...) STR_(__VA_ARGS__)

/* Xa_Init's search loop, in place of 80035670..800356BC (20 words; the retail loop walked s1 over the name table and
 * counted s0 down from 27). s2 = g_XaFilePos, s1 = file index 0..27; the CdlLOC copy (lwl/lwr pairs) is retail's. v0 is
 * 0x80040000 on entry (80035668's delay slot lui). Falls into 800356C0 (jal 800356F8) as retail did. */
__asm__(".section .text.XaInit_Loop,\"ax\",@progbits\n"
        ".globl XaInit_Loop\n"
        ".set noreorder\n"
        "XaInit_Loop:\n"
        "    addiu $s2, $v0, -0x7678\n"         /* 80038988 g_XaFilePos */
        "    move  $s1, $zero\n"
        "1:  jal   XaName\n"                    /* a1 = the name of file s1 */
        "    move  $a0, $s1\n"
        "    jal   CdSearchFile\n"
        "    addiu $a0, $sp, 0x10\n"
        "    addiu $v0, $v0, 1\n"
        "    sltiu $v0, $v0, 2\n"               /* 0 or -1: not found yet, search again */
        "    bnez  $v0, 1b\n"
        "    nop\n"
        "    lwl   $v0, 0x13($sp)\n"
        "    lwr   $v0, 0x10($sp)\n"
        "    nop\n"
        "    swl   $v0, 3($s2)\n"
        "    swr   $v0, 0($s2)\n"
        "    addiu $s1, $s1, 1\n"
        "    sltiu $v0, $s1, 28\n"
        "    bnez  $v0, 1b\n"
        "    addiu $s2, $s2, 4\n"
        "    nop\n"
        ".set reorder\n"
        ".previous\n");

/* a0 = file index 0..27 -> a1 = "\XA\BUST2_0n.XA;1" (n = a0 + 1) for 0..3, "\XA\BUST2Enn.XA;1" (nn = a0 - 3) after.
 * Writes characters 9..11 of the template. Leaf; clobbers t0..t3. */
__asm__(".section .text.XaName,\"ax\",@progbits\n"
        ".globl XaName\n"
        ".set noreorder\n"
        "XaName:\n"
        "    lui   $a1, %hi(XaNameTemplate)\n"
        "    addiu $a1, $a1, %lo(XaNameTemplate)\n"
        "    sltiu $t0, $a0, 4\n"
        "    li    $t1, 0x45\n"                 /* 'E' */
        "    beqz  $t0, 1f\n"
        "    addiu $t2, $a0, -3\n"              /* BUST2Enn: nn = a0 - 3 */
        "    li    $t1, 0x5F\n"                 /* '_' */
        "    addiu $t2, $a0, 1\n"               /* BUST2_0n: n = a0 + 1 */
        "1:  sb    $t1, 9($a1)\n"
        "    li    $t3, 0x30\n"                 /* tens digit */
        "2:  sltiu $t0, $t2, 10\n"
        "    bnez  $t0, 3f\n"
        "    nop\n"
        "    addiu $t2, $t2, -10\n"
        "    b     2b\n"
        "    addiu $t3, $t3, 1\n"
        "3:  sb    $t3, 10($a1)\n"
        "    addiu $t2, $t2, 0x30\n"
        "    jr    $ra\n"
        "    sb    $t2, 11($a1)\n"
        ".set reorder\n"
        ".previous\n");

/* 18 bytes exactly (no padding: the chart track list follows it in the same freed block). */
__asm__(".section .data.XaNameTemplate,\"aw\",@progbits\n"
        ".p2align 0\n"
        ".globl XaNameTemplate\n"
        "XaNameTemplate:\n"
        "    .asciz \"\\\\XA\\\\BUST2E01.XA;1\"\n"
        ".previous\n");

/* 800357D0: v1 = physical channel. 800357D8 continues (lui v0; sb v1, 0x11(sp) ...).
 * 2026-11-27 (tools/xa_regroup.py): the CdlSetfilter file number follows the physical file's parity, 1 for an even file
 * index and 9 for an odd one ((map & 8) | 1; map bit 3 = file index bit 0), so the drive's read-ahead past a track's end
 * never passes the next file's audio. The replaced word's delay slot (800357D4 sb v0, 0x10(sp)) has already stored
 * retail's file number 1; this overwrites it. v0 is free (800357D8 reloads it). The nop is the lbu's load delay. */
__asm__(".section .text.XaMap_Channel,\"ax\",@progbits\n"
        ".globl XaMap_Channel\n"
        ".set noreorder\n"
        "XaMap_Channel:\n"
        "    lui   $v1, %hi(XaMap)\n"
        "    addu  $v1, $v1, $s1\n"
        "    lbu   $v1, %lo(XaMap)($v1)\n"
        "    nop\n"
        "    andi  $v0, $v1, 8\n"
        "    ori   $v0, $v0, 1\n"
        "    sb    $v0, 0x10($sp)\n"
        "    j     0x800357D8\n"
        "    andi  $v1, $v1, 7\n"
        ".set reorder\n"
        ".previous\n");

/* 80035810: v0 = physical track; 8003581C (li a0, 0x1B) and 80035820 (sra v0, v0, 3) take the file index from it. */
__asm__(".section .text.XaMap_File,\"ax\",@progbits\n"
        ".globl XaMap_File\n"
        ".set noreorder\n"
        "XaMap_File:\n"
        "    lui   $v0, %hi(XaMap)\n"
        "    addu  $v0, $v0, $s1\n"
        "    lbu   $v0, %lo(XaMap)($v0)\n"
        "    j     0x8003581C\n"
        "    nop\n"
        ".set reorder\n"
        ".previous\n");

/* 80035960 (also the retry loop's target): a1 = physical track; 8003596C (sra a1, a1, 3) takes the file index. s1 is
 * Xa_SeekFile's track argument. */
__asm__(".section .text.XaMap_Seek,\"ax\",@progbits\n"
        ".globl XaMap_Seek\n"
        ".set noreorder\n"
        "XaMap_Seek:\n"
        "    lui   $a1, %hi(XaMap)\n"
        "    addu  $a1, $a1, $s1\n"
        "    lbu   $a1, %lo(XaMap)($a1)\n"
        "    j     0x8003596C\n"
        "    nop\n"
        ".set reorder\n"
        ".previous\n");

/* The map itself, generated by tools/xa_track_map.py (xa_map_table.h: XA_MAP_BYTES, 224 comma-separated values). */
#include "xa_map_table.h"
__asm__(".section .rodata.XaMap,\"a\",@progbits\n"
        ".p2align 0\n"
        ".globl XaMap\n"
        "XaMap:\n"
        "    .byte " STR(XA_MAP_BYTES) "\n"
        ".previous\n");
