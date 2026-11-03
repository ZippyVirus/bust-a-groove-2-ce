/* added_stages.h -- shared by added_stages.c (loader) and added_stage_xa.c (song route). */
#ifndef ADDED_STAGES_H
#define ADDED_STAGES_H
typedef unsigned char u8;
typedef unsigned int u32;

#define SLOTS 14
/* Globals are linker symbols (tools/added_stages.py), so one lui serves neighbours and the
 * loader can be linked at relinked addresses. */
extern u8 g_DebugActive;        /* Studio 8008A308: nonzero = native debug stage path */
extern u8 g_PackedP2;           /* Studio 8008A319: CPU identity, costume << 5 | id */
extern u8 g_StageMarker;        /* 8002ED49: Debug Stage Select 0x80 | ring slot */
extern u8 g_AddedStageTrack;    /* 80052684 (vacated BaseCharacter slot, zeroed at link time):
                                 * XA track of the installed added stage, 0 none */

typedef struct { u32 address, value; } Slot;
extern const Slot HammSlots[SLOTS];      /* 800396DC (Hamm_Stage_Slots) */
extern const u32 PinkyValues[SLOTS];     /* 800296E0 */
extern const u32 GasoValues[SLOTS];      /* new data area (native_tables RESERVED; 8004F490 until 2026-11-02) */

extern int Archive_StartRead(int row, void *dest);   /* 8001F5E8 */
extern int Roster_StageLoad(int row, void *dest);     /* decomp/main_executable/c_build/roster.c */

typedef struct {
    u8 marker;          /* Debug Stage Select marker */
    u8 identity;        /* packed CPU identity & 0xDF (costume bit ignored) */
    u8 row;             /* archive row of the stage package */
    u8 track;           /* its XA track */
    const u32 *values;  /* its 14 host-table values ... */
    u8 stride;          /* ... every `stride` bytes (Hamm's sit in (address, value) pairs) */
    u8 pad;
    unsigned short call;/* CE 2026-11-02: low half of the stage's per-frame `jal` (CALL_HIGH | call is
                         * stored in host slot CALL_SLOT after the values, for every entry). The added
                         * stages share the base 801DB1B8 and Pinky's prefix layout, so their values
                         * differ only in that call: Heat (BAG1) reuses Gas-O's values with his own call
                         * (no room for another 56-byte copy). tools/added_stages.py checks each entry's
                         * call equals its own values[CALL_SLOT]. */
} AddedStage;

#ifndef ADDED_STAGES    /* tools/added_stages.py passes the registry's count (room for 8 12-byte entries, 8004F460..8004F4C8) */
#error build with tools/added_stages.py
#endif
#define CALL_SLOT    12 /* HammSlots[12] = Main 80013E18, the stage's per-frame jal */
#define CALL_ADDRESS 0x80013E18u /* HammSlots[CALL_SLOT].address (code: never moved by the relink) */
#define CALL_HIGH    0x0C070000u /* jal into 801C0000..801FFFFF (the stage window) */

/* The stage list lives in the vacated CharDanceBytes slot (8004F460, after the campaign route
 * backup, up to the widescreen block at 8004F4C8), linked from added_stages.c's .rodata.added;
 * ADDED_STAGES entries (no terminator). */
extern const AddedStage added[ADDED_STAGES];
#endif
