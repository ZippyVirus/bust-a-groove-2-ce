/*
 * roster.c -- NEW CE code (2026-11-02): loaded character slots. Not decompiled original logic.
 * Design and evidence: notes/character_capacity/DESIGN.md section 3.
 *
 * Only two dancers exist in a match. A roster character (id >= ROSTER_FIRST) has no rows of its own in
 * the per-id tables: P1 dances as id SLOT_FIRST and P2 as id SLOT_FIRST + 1, and when a scene starts loading,
 * the character's record is copied into those ids' rows. Every native reader still indexes table[id]
 * with a small id, and the packed byte keeps its 5-bit id. Ids below ROSTER_FIRST never reach this path.
 *
 * Roster_SceneEntry is entered from the first instruction of Scene_LoadStep 80033324 (tools/roster.py
 * rewrites that word to a jump): a0 == 0 means a scene starts. Every caller computes the packed
 * bytes just before, and has stopped XA first (Match_Prepare case 0, the VS and Practice paths), so
 * the synchronous read does not interrupt a song. Retry skips Scene_LoadStep and keeps the binding.
 *
 * A record is one archive row, generated at link time by tools/roster.py:
 *     stage directory entry (u16 sector, u16 size16), u16 call, u8 track, u8 has_stage, u16 blocks[2],
 *     u32 values, u16 stride, u8 alt_track, u8 alt_bit: the stage's 14 host values, every stride bytes
 *     (2026-11-05: Gas-O's shared values, or those of the added stage a character shares, e.g. Burger Dog's
 *     on Hamm's stage); alt_track / alt_bit are retired (2026-11-18, written as 0): the stage's song is
 *     Song_Pick(track), the per-scene choice among its registry versions (tools/soundtrack_songs.json,
 *     decomp/main_executable/c_build/soundtrack_pick.c)
 *     then blocks for slot 0, then for slot 1: u32 dest, u16 length, data, padded to 4 bytes
 * A record's blocks also write the RAM directory's window rows, which the tables' rows for the slot name, so a
 * roster character's own rows need no RAM directory row at all. Nothing here knows that: it is just another block.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 address, value; } Slot;
typedef struct { u16 sector, size16; } DirEntry;
typedef struct { DirEntry stage; u16 call; u8 track, has_stage; u16 blocks[2]; const u32 *values; u16 stride; u8 alt_track, alt_bit; } RosterHeader;
typedef struct { u32 dest; u16 length; u8 data[2]; } RosterBlock;

extern int g_PlayerCharacter[2];             /* 8005FB90, relinked: a full word per side */
extern u8 g_PlayerCostume[2];                /* 8005FB58, relinked */
extern u8 g_PackedPlayer[2];                 /* 8008A318, relinked: costume << 5 | id */
extern u8 g_StageMarker;                     /* 8002ED49: Debug Stage Select 0x80 | stage */
extern u32 g_FridaHookPtr;                   /* 80055F64 */
extern u8 g_AddedStageTrack;                 /* 80052684 */
extern const Slot HammSlots[14];             /* 800396DC: the host stage's slot addresses */
extern DirEntry g_ArchiveDir[];              /* the RAM directory */
extern const u8 g_RosterIcons[];             /* map record per roster id */
extern int Archive_LoadEntry(int row, void *dest);
extern int Archive_StartRead(int row, void *dest);
extern int Frida_StageLoad(int row, void *dest);
extern void Memcpy_Fast(void *d, const void *s, int n);   /* 8001F038 */
extern unsigned Song_Pick(unsigned track);   /* soundtrack_pick.c: this scene's version of a stage song */

/* The roster character each slot holds, and the one its rows were last written for (the data area) */
extern u8 g_Roster[2];
extern u8 g_RosterBound[2];
extern u8 g_SelectObjects[2];                /* the cells the commit chose (select_variants.c apply_identities) */

/* Scene_LoadStep's first two instructions moved here. a0 is the function's only argument, and it is 0
 * when Roster_Bind has run, so that is what it gets back. */
__asm__(".section .text.Roster_SceneEntry,\"ax\",@progbits\n"
        ".globl Roster_SceneEntry\n"
        ".set noreorder\n"
        "Roster_SceneEntry:\n"
        "    bnez  $a0, 1f\n"
        "    nop\n"
        "    addiu $sp, $sp, -24\n"
        "    sw    $ra, 20($sp)\n"
        "    jal   Roster_Bind\n"
        "    nop\n"
        "    lw    $ra, 20($sp)\n"
        "    addiu $sp, $sp, 24\n"
        "    move  $a0, $zero\n"
        "1:  addiu $sp, $sp, -0x68\n"
        "    j     0x8003332C\n"
        "    sw    $ra, 0x64($sp)\n"
        ".set reorder\n"
        ".previous\n");

__asm__(".section .text.Roster_SelectOpen,\"ax\",@progbits\n"
        ".globl Roster_SelectOpen\n"
        ".set noreorder\n"
        "Roster_SelectOpen:\n"
        "    addiu $sp, $sp, -24\n"
        "    sw    $ra, 20($sp)\n"
        "    jal   Roster_SelectCells\n"
        "    nop\n"
        "    lw    $ra, 20($sp)\n"
        "    j     0x800A8A00\n"
        "    addiu $sp, $sp, 24\n"
        ".set reorder\n"
        ".previous\n");

/* Read a roster character's record into buffer. 0 when there is none: never reached by registered data. */
__attribute__((noinline)) static int read_record(unsigned roster, void *buffer)
{
    int row = RECORD_FIRST_ROW + roster - ROSTER_FIRST;
    if (roster - ROSTER_FIRST >= RECORD_ROWS || !g_ArchiveDir[row].size16)
        return 0;
    Archive_LoadEntry(row, buffer);
    return 1;
}

__attribute__((noinline)) static void apply_blocks(const RosterHeader *h, int side)
{
    const u8 *p = (const u8 *)(h + 1);
    int i;
    for (i = -(side ? h->blocks[0] : 0); i < h->blocks[side]; i++) {
        const RosterBlock *b = (const RosterBlock *)p;
        if (i >= 0)
            Memcpy_Fast((void *)b->dest, b->data, b->length);
        p += (6 + b->length + 3) & ~3u;
    }
}

__attribute__((noinline)) static void set_slot(int side, int id)
{
    g_PlayerCharacter[side] = id;
    g_PackedPlayer[side] = id + (g_PlayerCostume[side] << 5);
}

__attribute__((noinline)) static void bind_side(int side)
{
    u32 buffer[512];
    unsigned r = g_PlayerCharacter[side];

    if (r < ROSTER_FIRST || g_PackedPlayer[side] == 0xFF)
        return;
    if (g_RosterBound[side] != r) {
        if (!read_record(r, buffer)) {           /* dance as the first character, not an unbound slot */
            set_slot(side, 0);
            return;
        }
        apply_blocks((const RosterHeader *)buffer, side);
        g_RosterBound[side] = (u8)r;
    }
    g_Roster[side] = (u8)r;
    set_slot(side, SLOT_FIRST + side);
}

__attribute__((noinline)) void Roster_Bind(void)
{
    bind_side(0);
    bind_side(1);
    /* The mirror rule compares ids, which are different slots: same character, same costume flips P2's */
    if (g_PlayerCharacter[0] == SLOT_FIRST && g_PlayerCharacter[1] == SLOT_FIRST + 1
        && g_Roster[0] == g_Roster[1] && g_PlayerCostume[0] == g_PlayerCostume[1]) {
        g_PlayerCostume[1] ^= 1;
        g_PackedPlayer[1] ^= 0x20;
    }
}

/* AddedStage_Load found no entry in its list. The stage of a roster character, chosen by the Debug Stage
 * Select marker (0x80 | stage) or by the CPU's identity (P2's slot), is in that character's record;
 * otherwise this is the native path it always was. */
__attribute__((noinline)) int Roster_StageLoad(int row, void *dest)
{
    unsigned marker = g_StageMarker, roster = 0;
    u32 buffer[512];
    const RosterHeader *h = (const RosterHeader *)buffer;

    if (marker >= 0x80 + FIRST_ROSTER_STAGE)
        roster = marker - (0x80 + FIRST_ROSTER_STAGE) + ROSTER_FIRST;
    else if (!marker && (g_PackedPlayer[1] & 0x1F) == SLOT_FIRST + 1)
        roster = g_Roster[1];
    if (read_record(roster, buffer) && h->has_stage) {
        const Slot *slot = HammSlots;
        const u32 *v = h->values;
        do {
            *(u32 *)slot->address = *v;
            v = (const u32 *)((const u8 *)v + h->stride);
        } while (++slot < HammSlots + 14);
        *(u16 *)CALL_ADDRESS = h->call;
        g_AddedStageTrack = Song_Pick(h->track);
        g_ArchiveDir[STAGE_WINDOW] = h->stage;
        return Archive_StartRead(STAGE_WINDOW, dest);
    }
    g_FridaHookPtr = 0x80054A94;
    return Frida_StageLoad(row, dest);
}

/* Called when the select screen opens, before it places its cursors from the stored characters. An added character's id
 * is not a cell (ids 24..26 are past the grid), so the commit remembered the cell it was picked from. Main 8002D9D4, the
 * tail of the select setup, jumps to Roster_SelectOpen instead of straight to the setup chain at 800A8A00. */
__attribute__((noinline)) void Roster_SelectCells(void)
{
    if ((unsigned)g_PlayerCharacter[0] >= 19)
        g_PlayerCharacter[0] = g_SelectObjects[0];
    if ((unsigned)g_PlayerCharacter[1] >= 19)
        g_PlayerCharacter[1] = g_SelectObjects[1];
}

/* The campaign map's record for a value CE_CampaignMapIcon does not resolve itself: BAG1 versions use their
 * BAG2 selves' records, a slot means its bound character, a roster id has a record byte, the rest is '?'. */
__attribute__((noinline)) int Roster_MapIcon(int rival)
{
    unsigned r = rival;
    if (r == 23 || r == 24)
        return r - 23;
    if (r - SLOT_FIRST < 2)
        r = g_Roster[r - SLOT_FIRST];
    return r - ROSTER_FIRST < ROSTER_ICONS ? g_RosterIcons[r - ROSTER_FIRST] : 12;   /* ids 32..83 (2026-11-25) */
}
