/*
 * select_pool.c -- CE: Options > TWEAKS > RIVALS > CHARACTER POOL on the
 * character-select screen, and RANDOM CHARACTER SELECT campaign rivals drawn
 * from that pool. Component: Select Extension (placed in the zero padding of
 * the SelectState_ExitFade reservation, 800A1900..800A1FFF).
 *
 * BUILD SOURCE (enabled C, not a reconstruction). pool_load and pool_store are
 * placed in the padding of StagePreview_Upload and IconGrid_Initialize. Main-exe state 13 (the
 * select screen's per-frame update) points at CE_Pool_SelectUpdate, which runs
 * the native CharacterSelect_Update (8008F9B0) every frame. Design and tests:
 * notes/CHARACTER_POOL.md.
 */
#include "../bag2_select_externals.h"
#include "../select_variants/select_variants.h"

/* ===== Editable controls =============================================== */
#define POOL_MODE        4      /* CE marker 8002ED48: set by Options, cleared when it reopens */
#define POOL_DEFAULT     0x7BFu /* objects 0-5, 7-10: the ten regular dancers */
#define POOL_DIM         0x30   /* icon brightness outside the pool (0x80 = normal) */
#define SFX_ADD          0x201
#define SFX_REMOVE       0x200
#define RIVAL_TRIES      255    /* repeat-avoidance budget per campaign node */
/* ===== End of editable controls ======================================== */

/* Saved pool (inside the 0x84-byte block written to the memory card).
 * Bit n of the pool = select object n. Stored XOR POOL_DEFAULT, so a save
 * without CE data means the default pool. Objects 0-15 live in 8004F685/86,
 * except that Pander's bit (6) holds Frida (object 18); objects 16-17 are
 * bits 6-7 of 8004F687 (bits 0-3 soundtrack, bit 4 RANDOM CHARACTER SELECT). */
#define POOL_SAVE        ((u8 *)0x8004F685)
#define TWEAK_BYTE       RAM(u8, 0x8004F687)
#define RANDOM_SELECT    0x10
#define OBJ_PANDER       6
#define OBJ_ROBO_Z       11
/* Raw bits that never load as their object: Pander's (6) holds Frida, Robo-Z's (11) Heat's 1st Groove entry.
 * Pander stays out of the pool (user request 2026-10-29; the editor hides his cell). */
#define POOL_HIDDEN      (1u << OBJ_PANDER | 1u << OBJ_ROBO_Z)
/* NEW CE 2026-11-17 (user request): Robo-Z Gold (object 11) and Robo-Z (1G) (his family's pool entry) are pool
 * entries for the final fight only: the boss nodes that retail fills with Robo-Z take one of them at random, the
 * other nodes never do, and the pool always keeps at least one of them (Gold when none is chosen). Gold is saved
 * as "left out" in bit 6 of POOL_ENTRY_SAVE, so old cards and the default pool keep the retail final fight. */
#define ROBO_GOLD_OUT    0x40
/* Robo-Z (1G) is pool entry 7 (tools/bag1_ports.json pool_entries[7] = [11, 38]; test_rival_pool checks it, as a
 * lookup over the entries does not fit the select code's free room). */
#define ROBO_ENTRY       7
#define ROBO_ROUTE       38     /* its route value (roster id), pool_entries[7][1] */
#define ROBO_BITS        (1u << OBJ_ROBO_Z | POOL_PORT << ROBO_ENTRY)
#define OBJ_FRIDA        18
/* The 1st Groove variant of a family that also has its BAG2 self (Heat, user request 2026-11-02;
 * Strike, 2026-11-02) is a pool entry of its own: pool bit POOL_PORT_BIT + k for entry k (its route value is
 * POOL_ENTRIES[k][1]). L1/R1 pick the entry in the editor (select_variants.c pool_frame); costumes are not pooled.
 * With REPEAT RIVALS off it is the BAG2 self's counterpart, like a clone pair.
 * NEW CE 2026-11-25 (user: "expand the pool", for Columbo (1G)): nine entries. The entries start at bit 23, the
 * reserved / RANDOM cell's bit, which is never a pool member (RANDOM is not offered in the editor and its bit never
 * loads), so entry k is bit 23 + k (until 2026-11-25: 24 + k, eight entries). Their save bits are unchanged
 * (pool_load / pool_store), so old cards keep their entries; entry 8 is saved in bit 7 of POOL_ENTRY_SAVE. */
#define POOL_PORT_BIT    23
#define POOL_PORT        (1u << POOL_PORT_BIT)
#define POOL_PORTS       (0x1FFu << POOL_PORT_BIT)
/* Pool entry k: its family's select object and its route value, from the registry (tools/port_registry.py,
 * written at link into the freed RAM; Studio address, the relink moves it). */
/* An explicit lui/addiu pair: GCC would otherwise share an upper half with other globals, and the relink moves this
 * address and BaseCharacter's far enough apart that no shared upper half can reach both. */
#define POOL_ENTRIES     ({ const u8 *p_; __asm__("lui %0, 0x8006; addiu %0, %0, -0x1658" : "=r"(p_)); p_; })
#define POOL_ENTRY_MAX   9
/* Entries 2..7 are saved in bits 0..5 of cleared[27], a byte of the save that ids never use and old cards hold
 * as zero, which means "not in the pool"; bit 6 is ROBO_GOLD_OUT (2026-11-17), bit 7 entry 8 (2026-11-25, Columbo
 * (1G); it was preserved, nothing else writes this byte). */
#define POOL_ENTRY_SAVE  0x3A
#define POOL_ENTRY8      0x80
#define ROUTE_FRIDA      19     /* route marker for Frida (experiment helpers resolve it) */
/* Expanded-save layout byte +91: low bits 3 = independent remaps plus the
 * extended pool. Bits 2/3/4 store objects 19/20/22; bit 5 stored Pander (hidden since 2026-10-29,
 * so never pooled) and stores Strike's 1st Groove entry (entry 1: pool bit 25 until 2026-11-25, 24 since) since 2026-11-02;
 * bit 6 stores Gas-O (object 21, 2026-10-29; it was a reserved, preserved bit).
 * Tweak bit 5 independently enables Repeat Rivals (both members of a pair).
 * Legacy raw bit 6 still stores Frida, and raw bit 11 now stores Robo-Z. */
/* Separate call: callers use expanded-save offsets. Keeping the save anchor
 * out of the codec prevents GCC combining old-layout field constants with it. */
__attribute__((noinline)) static u8 *pool_block(void)
{
    return g_SaveUnlockFlags - 0x17;
}
/* Nodes on each of the four campaign paths, and the boss nodes (7, 12, 15
 * Robo-Z, 16 Pander) that the pool draw leaves alone; the Robo-Z nodes take the final-fight pick
 * (2026-11-17). notes/RANDOM_OPPONENTS_RESEARCH.md */
#define PATH_A           0x000FFu
#define PATH_B           0x01C1Fu
#define PATH_C           0x01F07u
#define PATH_D           0x1E307u
#define BOSS_NODES       0x19080u
/* Pristine route table kept by the CE new-campaign stub (random_rivals.patch). */
/* An explicit lui/addiu pair (2026-11-17): the global-data relink moves this table (native_tables
 * CampaignRoutePristine) and follows lui/addiu, but GCC chose lui/ori here once rivals_final was split off,
 * which the relink left at the old address (the refill then saw every route as already filled). */
#define ROUTE_PRISTINE   ({ const u8 *p_; __asm__("lui %0, 0x8003; addiu %0, %0, -0x1076" : "=r"(p_)); p_; })


/* The game never seeds the BIOS generator (no srand call or stub anywhere), so
 * every reset replayed the same rand() sequence and the first pool rival was
 * always the same (Capoeira). The refill runs on the first select-screen frame,
 * where the root counters sit at the same point of the frame on every boot, so
 * the seed's variation comes from libetc's Vcount (vblanks since power-on,
 * 80058790, read by VSync(-1) at 800401D8): how long the player took on the
 * title and menus. Root counters (dot clock, system clock / 8) are mixed in.
 * Runtime 2026-10-28: without Vcount two scripted boots refilled identical
 * routes. BIOS srand = A0 function 0x30
 * (rand, 0x2F, has the exe stub 8004B5DC). */
#define RCNT_DOT         RAM(volatile u16, 0x1F801100)
#define RCNT_SYS8        RAM(volatile u16, 0x1F801120)
#define VCOUNT           RAM(volatile u32, 0x80058790)
__attribute__((noinline)) static void rivals_seed(void)
{
    /* BIOS rand is an LCG (x * 1103515245 + 12345, bits 16-30), so seeds one apart already
     * give different picks; no extra mixing (the reservation is full). */
    register u32 seed __asm__("a0") = ((u32)RCNT_SYS8 << 16 | RCNT_DOT) ^ VCOUNT;

    __asm__ volatile(".set push\n\t.set noreorder\n\t"
                     "li $t2, 0xA0\n\tjalr $t2\n\tli $t1, 0x30\n\t.set pop"
                     : "+r"(seed)
                     :
                     : "v0", "v1", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4",
                       "t5", "t6", "t7", "t8", "t9", "ra", "memory");
}

__attribute__((noinline)) static u32 pool_load(void)
{
    u8 *save = pool_block();
    u32 raw = save[0x45] | save[0x46] << 8 | (u32)(save[0x47] & 0xC0) << 10;
    u8 version = save[0x91];
    u32 pool = (raw & ~(1u << OBJ_PANDER)) | ((raw & (1u << OBJ_PANDER)) << 12);
    if ((version & 3) == 3)
        pool |= (u32)(version & 0x20) << (POOL_PORT_BIT - 4) | (u32)(version & 12) << 17
              | (u32)(version & 16) << 18 | (u32)(version & 0x40) << 15
              | (u32)(save[POOL_ENTRY_SAVE] & 0x3F) << (POOL_PORT_BIT + 2)
              | (u32)(save[POOL_ENTRY_SAVE] & POOL_ENTRY8) << (POOL_PORT_BIT + 1);
    else pool &= ~(1u << 11); /* Previously reserved; do not invent a legacy choice. */
    pool ^= POOL_DEFAULT;
    pool = (pool & ~POOL_HIDDEN) | (pool >> 11 & 1) << POOL_PORT_BIT;   /* POOL_PORT: legacy saves cleared bit 11 */
    /* Gold unless left out by a layout-3 save, and always when no other Robo-Z is chosen (2026-11-17) */
    if ((version & 3) != 3 || !(save[POOL_ENTRY_SAVE] & ROBO_GOLD_OUT) || !(pool & ROBO_BITS))
        pool |= 1u << OBJ_ROBO_Z;
    return pool;
}

__attribute__((noinline)) static void pool_store(u32 pool)
{
    u32 raw = pool ^ POOL_DEFAULT;
    u8 *save = pool_block();
    u8 version = save[0x91];
    raw = (raw & ~(1u << OBJ_PANDER | 1u << 11)) | ((pool >> 12) & (1u << OBJ_PANDER)) | (pool >> POOL_PORT_BIT & 1) << 11;
    save[0x45] = (u8)raw;
    save[0x46] = (u8)(raw >> 8);
    save[0x47] = (save[0x47] & 0x3F) | (u8)((raw >> 10) & 0xC0);
    if ((version & 3) < 2) { /* Preserve a legacy shared P2 mapping on migration. */
        save[0x92] = save[0x3F];save[0x93] = save[0x40];
    }
    save[POOL_ENTRY_SAVE] = ((u8)(pool >> (POOL_PORT_BIT + 2)) & 0x3F) | ((u8)(pool >> (POOL_PORT_BIT + 1)) & POOL_ENTRY8)
                          | (pool >> OBJ_ROBO_Z & 1 ? 0 : ROBO_GOLD_OUT);
    save[0x91] = (version & 0x80) | 3 | (u8)((pool >> 17) & 12) | (u8)((pool >> 18) & 16)
              | (u8)((pool >> (POOL_PORT_BIT - 4)) & 0x20) | (u8)((pool >> 15) & 0x40);
}

/* The native BaseCharacter table defines the six clone pairs (12..17).
 * Remove only the opposite member of pairs already fought on a shared path.
 * The same member remains eligible when a small pool exhausts repeat retries. */
__attribute__((noinline)) static u32 pool_without_clones(u32 pool,const u8 *row,u32 shared)
{
    int node,clone;
    const u8 *entry = POOL_ENTRIES;
    if (TWEAK_BYTE & 0x20) return pool;
    for (node=0;node<17;node++) if (shared>>node&1) {
        /* An entry and its family's own character count as a pair */
        for (clone = 0; clone < POOL_ENTRY_MAX; clone++) {
            if (row[node] == entry[clone * 2]) pool &= ~(POOL_PORT << clone);
            if (row[node] == entry[clone * 2 + 1]) pool &= ~(1u << entry[clone * 2]);
        }
        for (clone=12;clone<18;clone++) {
            int base=((const u8 *)0x80052684)[clone];
            if(row[node]==base) pool &= ~(1u<<clone);
            if(row[node]==clone) pool &= ~(1u<<base);
        }
    }
    return pool;
}

/* Pool members whose clone counterpart is also in the pool (none while Repeat Rivals is on). */
__attribute__((noinline)) static u32 pool_pair_members(u32 pool)
{
    u32 pairs = 0;
    int clone, base;
    const u8 *entry = POOL_ENTRIES;
    if (TWEAK_BYTE & 0x20) return 0;
    for (clone = 0; clone < POOL_ENTRY_MAX; clone++)  /* entry k and its family's own character */
        if ((pool >> (POOL_PORT_BIT + clone) & 1) && (pool >> entry[clone * 2] & 1))
            pairs |= POOL_PORT << clone | 1u << entry[clone * 2];
    for (clone = 12; clone < 18; clone++) {
        base = ((const u8 *)0x80052684)[clone];
        if ((pool >> clone & 1) && (pool >> base & 1))
            pairs |= 1u << clone | 1u << base;
    }
    return pairs;
}

/* Uniform 0..n-1 (n <= 32) by rejection, so no value is favoured. */
__attribute__((noinline)) static int rand_below(int n)
{
    int r;
    do r = rand() & 31; while (r >= n);
    return r;
}

__attribute__((noinline)) static int bit_count(u32 v)
{
    int n = 0;
    for (; v; v &= v - 1) n++;
    return n;
}

/* The random single slots (bits 0-6) of the seven every path shares; *singles = the pool's
 * dancers without a counterpart in it. */
__attribute__((noinline)) static u32 rivals_slots(u32 pool, u32 *singles)
{
    u32 slots = 0, bit;
    int n = bit_count(pool), s, k;

    *singles = pool & ~pool_pair_members(pool);
    s = bit_count(*singles);
    k = 7 * s / n;
    if (rand_below(n) < 7 * s % n)
        k++;
    if (7 - k > (n - s) / 2)
        k = 7 - (n - s) / 2;
    if (k > s)
        k = s;
    while (k) {
        bit = 1u << rand_below(7);
        if (!(slots & bit)) {
            slots |= bit;
            k--;
        }
    }
    return slots;
}

/* The final fight (NEW CE 2026-11-17): one of the chosen Robo-Zs (pool_load keeps at least one; the boss needs
 * no unlock, as retail fights him locked), the same on every path's last node that retail gives Robo-Z. */
__attribute__((noinline)) static void rivals_final(u8 *row, const u8 *pristine, u32 finals, int r)
{
    /* Gold (object 11 = route 11) and/or Robo-Z (1G) (entry ROBO_ENTRY, route ROBO_ROUTE); r: a rand() value */
    int pick = (finals >> (POOL_PORT_BIT + ROBO_ENTRY) & 1) && (!(finals >> OBJ_ROBO_Z & 1) || (r & 1))
             ? ROBO_ROUTE : OBJ_ROBO_Z;

    /* BOSS_NODES' Robo-Z nodes 7, 12, 15 (Pander's 16 stays) */
    if (pristine[7] == OBJ_ROBO_Z) row[7] = (u8)pick;
    if (pristine[12] == OBJ_ROBO_Z) row[12] = (u8)pick;
    if (pristine[15] == OBJ_ROBO_Z) row[15] = (u8)pick;
}

/* New campaign: the stub restored the route row; fill its non-boss nodes from
 * the pool, avoiding a repeat on any path while the retry budget lasts.
 * Equal chances under the clone rule (user report 2026-10-30): excluding a
 * fought dancer's counterpart made the five dancers without one about 1.4x as
 * likely on later nodes. Every path has the same seven slots (nodes 0-2, 3|8,
 * 4|9, 5|10|13, 6|11|14). Each path gets k "single" slots for dancers with no
 * counterpart in the pool and 7-k pair slots, with k = 7*S/N rounded at random
 * so its mean is exact, on random slots. Picks within a class are symmetric, so
 * each of the N members has chance 1/N at every node (exact for pools of 14 or
 * more; smaller pools with clone pairs are as close as the rule allows). Nodes
 * 10-11 (paths B and C) are filled right after 0-2, so every node only avoids
 * dancers of one path and a free dancer of its class always exists. */
__attribute__((noinline)) static void rivals_refill(void)
{
    u8 *row = &g_RouteTable[g_RouteIndex * 17];
    const u8 *pristine = ROUTE_PRISTINE + g_RouteIndex * 17;
    u32 pool = pool_load(), filled = 0, shared, eligible, singles, slots, bit;
    int node, k, pick, tries, i;
    int burger = Variant_ObjectIdentity(22);        /* NEW CE 2026-11-05: his roster id, or -1 (Hamm alias) */

    for (node = 0; node < 17; node++)
        if (row[node] != pristine[node])
            return;                                  /* already filled */
    /* Robo-Z's entries fill only the final fight; the boss needs no unlock (retail fights him locked) */
    rivals_seed();
    rivals_final(row, pristine, pool & ROBO_BITS, rand());
    pool &= (g_SelectScreen.unlocked_mask | POOL_PORTS) & ~ROBO_BITS;
    if (pool == 0)
        pool = POOL_DEFAULT;
    if ((pool >> 19 & 1) && burger < 0)
        pool &= ~(1u << 22);                         /* the Hamm alias: one entry, one chance */
    slots = rivals_slots(pool, &singles);
    for (i = 0; i < 13; i++) {
        /* Fill order 0 1 2 10 11 3 4 8 9 5 6 13 14 (nibbles; a table would need .rodata). */
        node = (i < 8 ? 0x843BA210u >> 4 * i : 0xED659u >> 4 * (i - 8)) & 15;
        shared = 0;
        if (PATH_A >> node & 1) shared |= PATH_A;
        if (PATH_B >> node & 1) shared |= PATH_B;
        if (PATH_C >> node & 1) shared |= PATH_C;
        if (PATH_D >> node & 1) shared |= PATH_D;
        shared &= filled;
        eligible = pool_without_clones(pool,row,shared);
        bit = slots >> (node < 8 ? node : node < 13 ? node - 5 : node - 8) & 1;
        if (eligible & (bit ? singles : ~singles))
            eligible &= bit ? singles : ~singles;
        tries = RIVAL_TRIES;
        for (;;) {
            pick = rand() & 31;
            if (!(eligible >> pick & 1))
                continue;
            /* Objects 18..21 are one campaign value higher: Frida 19 (ROUTE_FRIDA), Hamm 20,
             * Pinky 21 and Gas-O 22 (their native ids). Burger Dog (22) is his own identity (roster
             * id 32, 2026-11-05) or, without his port, the Hamm alias's route 20.
             * Arithmetic, not an if-chain: GCC turns that chain into a lookup table (CSWTCH)
             * that the relocated function's link has no room for. */
            if (pick == 22)
                pick = burger >= 0 ? burger : 20;
            else if (pick >= POOL_PORT_BIT)           /* a pool entry (bit 23 is entry 0 since 2026-11-25) */
                pick = POOL_ENTRIES[(pick - POOL_PORT_BIT) * 2 + 1];
            else if ((unsigned)(pick - OBJ_FRIDA) < 4)
                pick += ROUTE_FRIDA - OBJ_FRIDA;
            for (k = 0; k < 17; k++)
                if ((shared >> k & 1) && row[k] == pick)
                    break;
            if (k == 17 || --tries <= 0)
                break;
        }
        row[node] = (u8)pick;
        filled |= 1u << node;
    }
}

/* CE select variants (NEW CE CODE, 2026-11-01): L1/R1 variants, number, hint, the 1st Groove
 * labels and the confirmed variant's costume/identity, after the native frame. The package decides
 * per mode (2026-11-02: ordinary select, Debug Stage Select and the pool editor). Placed in
 * Profile_FormatText's slot (LOCAL_FUNCTIONS): the select exit reservation is full. */
static __attribute__((noinline)) void variants_frame(void)
{
    if (VARIANT_PACKAGE->magic == VARIANT_MAGIC)
        VARIANT_PACKAGE->frame();
}

/* State 13 (character select update). The table entry at 8004F7AC points here. */
__attribute__((used)) static void CE_Pool_SelectUpdate(void)
{
    SelectScreenState *s = &g_SelectScreen;
    u8 mode = g_CE_DebugRoute[0];

    /* (mode 2, the Debug Stage Select, was routed here until 2026-11-19; its DEBUG row is gone and its slot holds
     * the VERSUS CPU routine (versus_cpu.c, same name), which the variant package's pool_frame calls on every select.) */
    /* The variant package's pool_frame decides (2026-11-19): the pool editor (marker 4) runs there; SOUNDTRACK (marker 5,
     * NEW CE 2026-11-18) and the VERSUS select (whose stage select lists a stage's songs, NEW CE 2026-11-19) go to the
     * SOUNDTRACK package; any other select returns at once. */
    if (VARIANT_PACKAGE->magic == VARIANT_MAGIC)
        VARIANT_PACKAGE->pool_frame(pool_load, pool_store);
    /* NEW CE 2026-11-27: TENGOKU MIX (the title's one-player mode 3, 8002ED4A) always draws the rivals from the pool;
     * the TWEAKS > RIVALS RANDOM SELECT bit (TWEAK_BYTE & RANDOM_SELECT) no longer decides. FIRST GROOVE fills its own
     * route in the Game Flow Extension; SECOND GROOVE keeps the retail route. */
    if (mode == 0 && g_CE_DebugRoute[2] == 3 && g_GameType == 1 && g_RouteNode == 0)
        rivals_refill();
    CharacterSelect_Update();                    /* 8008F9B0, compiled in place since 2026-11-04 */
    variants_frame();
    if (mode < POOL_MODE || !s->exiting)
        return;
    if (s->exit_state == 6)
        s->exit_state = 20;                          /* back to Options instead of the title */
    /* Pool edits stay active in RAM; Options > SAVE DATA persists them. */
}
