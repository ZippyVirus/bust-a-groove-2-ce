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
extern u32 g_FridaHookPtr;      /* 80055F64 */
extern u8 g_AddedStageTrack;    /* 80052684 (vacated BaseCharacter slot, zeroed at link time):
                                 * XA track of the installed added stage, 0 none */

typedef struct { u32 address, value; } Slot;
extern const Slot HammSlots[SLOTS];      /* 800396DC (Hamm_Stage_Slots) */
extern const u32 PinkyValues[SLOTS];     /* 800296E0 */
extern const u32 GasoValues[SLOTS];      /* 8004F490 */

extern int Archive_StartRead(int row, void *dest);   /* 8001F5E8 */
extern int Frida_StageLoad(int row, void *dest);      /* 80018818 */

typedef struct {
    u8 marker;          /* Debug Stage Select marker */
    u8 identity;        /* packed CPU identity & 0xDF (costume bit ignored) */
    u8 row;             /* archive row of the stage package */
    u8 track;           /* its XA track */
    const u32 *values;  /* its 14 host-table values ... */
    u32 stride;         /* ... every `stride` bytes (Hamm's sit in (address, value) pairs) */
} AddedStage;

/* The stage list lives in the vacated CharDanceBytes slot (8004F460, after the campaign route
 * backup), linked from added_stages.c's .rodata.added; terminated by marker 0. */
extern const AddedStage added[];
#endif
