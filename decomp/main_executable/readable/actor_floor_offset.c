/*
 * actor_floor_offset.c -- the per-character vertical spawn offset Actor_BindData gives a dancer
 * (Main Executable, FUN_80029088 "Actor_BindData", excerpt 80029390..800293CC and the call after it).
 *
 * DECOMPILED 2026-11-07 from the retail executable and the current candidate bytes while fixing Burger Dog
 * (BAG1) floating above the floor (notes/bdog_port/FLOAT_FIX.md). Readable representation only; not built
 * into the disc. Labels: Confirmed = read in the bytes and checked at runtime; Likely = strong evidence;
 * NEW CE = not original logic.
 */

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;

/* Retail 80052C9C (Confirmed): s16 [6], ids 12..17 = -88, -80, -88, -40, -236 (McLoad), -144 (H-Kong).
 * The index 6 read by the ending host (id 18) lands on the zero after the table. */
extern s16 g_SecretFloorOffset[6];

/* Retail 80029390..800293CC (Confirmed): the "secret character" path. pos[] is the bind position
 * {x, y, z} on the stack (local_20/1c/18 in Ghidra's output); y = 0 for ids below 12. Negative y lowers
 * the dancer: runtime 2026-11-07, Burger Dog (slot 25) at y = -80 stands on the floor of Hamm's stage,
 * at 0 he floats about 80 units up, at +80 further up. */
static int floor_offset_retail(const u8 *actor)
{
    int id = actor[4];
    if (id >= 12)                                   /* sltiu 12 / bnez: every id from 12 up */
        return g_SecretFloorOffset[id - 12];
    return 0;
}

/* CE range fix (native_tables.RANGE_FIXES, 2026-10-28, NEW CE): ids 12..18 only, so native ids 19+
 * (Frida, Hamm, Pinky, Gas-O, Heat (BAG1), Strike (BAG1)) and the roster slots 25/26 take 0 instead of
 * reading past the table. */
static int floor_offset_range_fix(const u8 *actor)
{
    unsigned k = actor[4] - 12;
    return k < 7 ? g_SecretFloorOffset[k] : 0;
}

/* NEW CE (2026-11-07, tools/roster.py draw_offset_hook, rewritten at link time with a guard on the range
 * fix's exact words; same 15 instructions). The table moves to the vacated CharDrawParam slot 80052C7C
 * (CharDrawParam itself lives at 80056B48 since 2026-11-02) as signed bytes in units of 4 (every retail
 * value is a multiple of 4), ids 12..26: retail 12..17, 0 for 18..24, and the two roster slots 25/26,
 * which every roster record writes when it binds (Burger Dog: -13 = -52, BAG1's -80 x 85/128). */
extern s8 g_FloorOffset4[15];                       /* 80052C7C */

static int floor_offset_ce(const u8 *actor)
{
    unsigned k = actor[4] - 12;                     /* addiu v0, v0, -12; sltiu at, v0, 15 */
    return k < 15 ? g_FloorOffset4[k] * 4 : 0;      /* lb a0, 0(at); sll a0, a0, 2; sw a0, 0x14(sp) */
}

/* BAG1 (SCUS_942.63 800309D0..80030A04, Confirmed by reading the bytes; same bind position array passed to
 * 800320C0 as BAG2 passes to 8002B40C): BAG1 id 12 (Columbo) -0x40, id 13 (Burger Dog) -0x50, id 5 +0x38,
 * every other id 0. BAG1 has no table; the values are immediates in an if-chain. */
static int floor_offset_bag1(const u8 *bag1_actor)
{
    switch (bag1_actor[2]) {                        /* BAG1 keeps the character id at +2 */
    case 12: return -0x40;
    case 13: return -0x50;
    case 5:  return 0x38;
    default: return 0;
    }
}
