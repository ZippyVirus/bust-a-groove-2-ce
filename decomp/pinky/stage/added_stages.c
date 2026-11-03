/*
 * added_stages.c -- install and score the BAG1 stages added on host stage 0 (Hamm, Pinky).
 *
 * Replaces two hand-assembled hooks of tools/hamm_studio.py with one data-driven version:
 *
 *  AddedStage_Load (Main 800403E0, was Hamm_Stage_Load, 0x90 bytes): called from the Dance View
 *  wrapper 80038EBC (jal) for the stage row load of Scene_LoadStep (800341C0), a0 = native row,
 *  a1 = destination. When an added stage is chosen (Debug Stage Select marker 8002ED49) or is the
 *  CPU's identity (packed P2 byte), its 14 host-table values are installed and its archive row is
 *  read instead; otherwise the native path continues into Frida's loader (80018818) as before.
 *  The installed stage is remembered in g_AddedStageActive for the song route.
 *
 *  The song route stays the hand-written hook at 80038E80 (it runs inside the XA request
 *  routine's open frame with only t5..t7 free, too tight for compiled C); four guarded Studio
 *  instruction edits make it load g_AddedStageTrack instead of Hamm's constant track 27
 *  (tools/added_stages.py ROUTE_EDITS).
 *
 * The slot addresses are the same for every added stage (the host stage-0 table entries), so
 * Hamm's original (address, value) table at 800396DC supplies them; Pinky's values live in the
 * dead padding 800296E0 (skipped by `b 80029740`). The list lives in the vacated CharDanceBytes slot
 * after the campaign route backup (8004F460..8004F4C8); Gas-O's values (2026-10-29) moved from there
 * to the new data area on 2026-11-02 (tools/native_tables.py RESERVED).
 */
#include "added_stages.h"

/* One initialiser per registered stage, in order (tools/bag1_ports.json `added_stages`, written by
 * tools/added_stages.py): marker, identity, row, track, values, stride, 0, call. */
const AddedStage added[ADDED_STAGES] __attribute__((section(".rodata.added"))) = {
#include "added_stage_list.inc"
};

/* The found path's tail, in the dead padding after Pinky's values (8002971C..80029740, skipped by
 * `b 80029740`; the old list room): AddedStage_Load's own room is full (CE 2026-11-02). */
__attribute__((noinline, section(".text.AddedStage_Finish")))
int AddedStage_Finish(const AddedStage *s, void *dest)
{
    /* the per-frame jal's low half (its high half CALL_HIGH came with the values) */
    *(volatile unsigned short *)CALL_ADDRESS = s->call;
    g_AddedStageTrack = s->track;
    return Archive_StartRead(s->row, dest);
}

int AddedStage_Load(int row, void *dest)
{
    const AddedStage *s = added;
    unsigned marker = g_StageMarker;
    unsigned field = marker == 0;                     /* match the marker, else the CPU identity */
    unsigned key = marker ? marker : (g_PackedP2 & 0xDF);

    g_AddedStageTrack = 0;
    if (g_DebugActive == 0) {
        do {
            if (((const u8 *)s)[field] == key) {
                const Slot *slot = HammSlots;
                const u32 *v = s->values;
                unsigned step = s->stride;
                do {
                    *(u32 *)slot->address = *v;
                    v = (const u32 *)((const u8 *)v + step);
                } while (++slot < HammSlots + SLOTS);
                return AddedStage_Finish(s, dest);
            }
        } while (++s != added + ADDED_STAGES);
    }
    return Roster_StageLoad(row, dest);   /* a roster character's stage, else the native path into Frida's loader */
}
