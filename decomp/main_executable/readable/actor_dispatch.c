/*
 * actor_dispatch.c -- the two character-overlay dispatchers of the Main Executable: Actor_SendEvent 80030600 and
 * Actor_SendClipEvent 800306B4. Compilable C, vanilla plus the final link's table move as `#if BAG2CE_LINKED`.
 *
 * DECOMPILED 2026-11-27 from the USA bytes (every instruction); PROVEN by tools/prove_exe.py
 * (tools/proof_units/exe_x3.py, units Actor_SendEvent / Actor_SendClipEvent) beside the USA executable, the CE prelink
 * executable (byte-identical routines) and the disc's executable.
 *
 * CE: the prelink keeps the retail bytes. The final link (tools/native_tables.py, the save-block/table index edit)
 * moves both tables to their new homes with 32 rows per side (CharOverlay_Event 800565DC -> 8005E790,
 * CharOverlay_HandlerC 80056674 -> 8005E880) and rewrites the row arithmetic: side * 76 -> side << 7 and
 * side * 72 -> side << 7 (nops in the freed words). Ids 19..31 are CE characters and roster slots.
 */
typedef unsigned char u8;
typedef unsigned int  u32;
typedef void (*ActorEventFn)(u8 *actor, int event);
typedef void (*ActorClipEventFn)(u8 *actor, int value, int frames);

#if BAG2CE_LINKED
#define EVENT_ROWS 32
#define CLIP_EVENT_ROWS 32
#else
#define EVENT_ROWS 19             /* ids 0..18 */
#define CLIP_EVENT_ROWS 18        /* ids 0..17 */
#endif
extern ActorEventFn CharOverlay_Event[2][EVENT_ROWS];             /* 800565DC [side & 1][id] (g_ActorEventHandlers) */
extern ActorClipEventFn CharOverlay_HandlerC[2][CLIP_EVENT_ROWS]; /* 80056674 [side][id] */

/* 80030600  Actor_SendEvent(actor, event)                                                         Confirmed
 * The event handler of the actor's character in the overlay loaded for its side. The halfword test at +4 is
 * (id | side << 8) & 0x2FF == 0x20C: Columbo (id 12) as a companion (side bit 1) is BAG2 Shorty's partner and lives in
 * Shorty's overlay, so his events go to Shorty's handler (id 5). Callers: the match judge, clip events, endings. */
void Actor_SendEvent(u8 *actor, int event)
{
    if ((*(u32 *)(actor + 4) & 0x2FF) == 0x20C)
        CharOverlay_Event[actor[5] & 1][5](actor, event);
    else
        CharOverlay_Event[actor[5] & 1][actor[4]](actor, event);
}

/* 800306B4  Actor_SendClipEvent(actor, value, frames)                                             Likely (name)
 * A type-0x10 clip event (the clip-event loop in Actor_SetClip 8002ABA8, call at 8002AF60): the character's
 * CharOverlay_HandlerC[side][id] with the event value and the request's frames. The side byte is not masked (the
 * companion side bit would index past the table; no caller passes a companion). */
void Actor_SendClipEvent(u8 *actor, int value, int frames)
{
    CharOverlay_HandlerC[actor[5]][actor[4]](actor, value, frames);
}
