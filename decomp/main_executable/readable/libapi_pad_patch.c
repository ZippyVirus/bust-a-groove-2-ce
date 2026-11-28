/*
 * libapi_pad_patch.c -- 8004BEB4 and 8004BF2C (Main Executable). Compilable C, PROVEN 2026-11-27 by tools/prove_exe.py
 * (tools/proof_units/exe_x1.py).
 *
 * Retail (and CE prelink, unchanged): two PsyQ 4.7 LIBAPI routines of the old pad library (psyq_symbols_USA.csv,
 * Confirmed by signature): _patch_pad 8004BEB4 and _remove_ChgclrPAD 8004BF2C. BAG2 drives its pads with LIBPAD
 * (PadInitDirect), so InitPAD / StartPAD and these two are dead code; both patch the BIOS's B0 kernel table entry
 * 0x5B (GetB0Table = B(57h)) inside a critical section, saving ra in a library global.
 *
 * NEW CE (final link, soundtrack_pick.install, 28 + 24 words): the space holds the SOUNDTRACK song draw, Song_Pick at
 * 8004BEB4..8004BF5F, then Song_StageClear at 8004BF60 (decomp/main_executable/c_build/soundtrack_pick.c, hand
 * assembly; its comment gives the reference C, restated below and proven against the disc's bytes). 8004BF2C is no
 * routine entry on the disc (it is inside Song_Pick), so its unit has no final reference (see exe_x1.py).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

#if BAG2CE_LINKED
int rand(void);                                         /* 8004B5DC BIOS A0:2Fh */
#define CE_SONG_TABLE ((const u8 *)0x8001F720)          /* {track, key, default}[], key 0xFF ends (final-only) */
#define CE_SONG_RAM   ((u8 *)0x80061DA0)                /* [1] rolled key + 1, [2] chosen, [5 + slot] saved weight */
#define CE_VCOUNT     (*(volatile u32 *)0x80058790)     /* libetc vblank count */

/* 8004F650 Song_Walk (NEW CE): over the entries of group `key`: weight = explicit (saved bit 7) or the registry
 * default (0 while an after_stage_clear default has bit 7) + add; sum them, or (pick) choose the entry r falls in. */
static u32 Song_Walk(u32 key, u32 r, u32 add, int pick, u32 *chosen)
{
    const u8 *e = CE_SONG_TABLE;
    const s8 *t = (const s8 *)(CE_SONG_RAM + 5);
    u32 sum = 0;
    for (; e[1] != 0xFF; e += 3, t++) {
        u32 w;
        if (e[1] != key)
            continue;
        if (*t < 0)
            w = *t & 0x7F;
        else
            w = (s8)e[2] < 0 ? 0 : (u32)(s8)e[2];
        w += add;
        sum += w;
        if (r < w && pick)
            *chosen = e[0];
        r -= w;
    }
    return sum;
}

/* 8004BEB4 Song_Pick(request) (NEW CE 2026-11-18): the track to play for a request; one roll per scene. */
u32 Song_Pick(u32 key)
{
    u32 add = 0, lim, r, chosen = 0;
    if (CE_SONG_RAM[1] == key + 1)
        return CE_SONG_RAM[2];
    lim = Song_Walk(key, 0, 0, 0, &chosen);
    if (lim == 0) {
        add = 1;
        lim = Song_Walk(key, 0, 1, 0, &chosen);     /* every weight 0: equally likely; no entry: not a group */
        if (lim == 0)
            return key;
    }
    r = (((u32)rand() ^ CE_VCOUNT) & 0x7FFF) * lim >> 15;
    Song_Walk(key, r, add, 1, &chosen);
    CE_SONG_RAM[1] = key + 1;
    CE_SONG_RAM[2] = chosen;
    return chosen;
}

/* 8004BF60 Song_StageClear (NEW CE 2026-11-19, GameFlow_FinishMatch calls it on a one-player win): every unset saved
 * byte of the group rolled this scene takes its registry default byte, bit 7 included (Song_Walk's mark mode). */
extern short g_GameType;                                /* 8005E6A4 (relinked: 8005FB44) */
void Song_StageClear(void)
{
    const u8 *e = CE_SONG_TABLE;
    u8 *t = CE_SONG_RAM + 5;
    u32 key = CE_SONG_RAM[1] - 1;                       /* the rolled key + 1 (0: no roll; -1 matches no entry) */
    if (g_GameType != 1)
        return;
    for (; e[1] != 0xFF; e += 3, t++)
        if (e[1] == key && *t == 0)
            *t = e[2];
}

/* The proof units name the retail routines; on the disc their entries hold this code (8004BF2C is inside Song_Pick,
 * so its unit has no final reference: exe_x1.py says so instead of running it). */
u32 _patch_pad(u32 key) __attribute__((alias("Song_Pick")));
void _remove_ChgclrPAD(void) __attribute__((alias("Song_StageClear")));
#else
int  EnterCriticalSection(void);                        /* 8004B6DC LIBAPI syscall(1) */
int  ExitCriticalSection(void);                         /* 8004B6EC LIBAPI syscall(2) */
int  FlushCache(void);                                  /* 8004B60C LIBAPI */
extern u32 g_PatchPadRa;                                /* 8008F418 LIBAPI: ra kept across the BIOS calls */
extern u32 g_PadHandlerA;                               /* 8008F420 */
extern u32 g_PadHandlerB;                               /* 8008F424 */
extern u32 g_RemoveChgclrRa;                            /* 8008F428 */

static u8 *GetB0Table(void)                             /* B(57h): t1 = 0x57, call 0xB0 */
{
    u8 *table;
    __asm__ volatile("li $t1, 0x57\n\tli $t2, 0xB0\n\tjalr $t2\n\tnop\n\tmove %0, $v0"
                     : "=r"(table) : : "t1", "t2", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t3", "t4", "t5",
                       "t6", "t7", "t8", "t9", "ra", "memory");
    return table;
}

/* 8004BEB4 _patch_pad (PsyQ LIBAPI PATCH) */
void _patch_pad(void)
{
    u32 *p;
    int k;
    g_PatchPadRa = (u32)__builtin_return_address(0);
    EnterCriticalSection();
    p = *(u32 **)(GetB0Table() + 0x16C);
    g_PadHandlerA = (u32)p + 0x884;
    g_PadHandlerB = (u32)p + 0x894;
    for (k = 11; k; k--, p++)
        p[0x594 / 4] = 0;
    FlushCache();
}

/* 8004BF2C _remove_ChgclrPAD (PsyQ LIBAPI CHCLRPAD) */
void _remove_ChgclrPAD(void)
{
    u32 *p;
    int k;
    g_RemoveChgclrRa = (u32)__builtin_return_address(0);
    EnterCriticalSection();
    p = (u32 *)(*(u8 **)(GetB0Table() + 0x16C) + 0x62C);
    for (k = 9; k; k--)
        *p++ = 0;
    FlushCache();
    ExitCriticalSection();
}
#endif
