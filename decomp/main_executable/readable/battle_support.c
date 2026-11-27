/* Main-executable routines the 1v1 battle (Game Flow Match_UpdateFrame 8009A058)
 * calls, besides the pad judgement (pad_input.c) and the animation request
 * (animation_request_excerpt.c, animation_status.c). Original BAG2 logic,
 * reconstructed 2026-11-06 from the current Studio decompilation and checked
 * against the instructions as stated per routine. Analysis C, NOT an enabled
 * replacement; addresses are prelink (= retail for these code ranges).
 * See decomp/game_flow/BATTLE.md for how the pieces fit.
 *
 * Actor: the dancer object g_Actors[side].actor (pointer at 0x80060E30 + side*8;
 * the second word 0x80060E34 + side*8 is a companion actor or 0). Bytes used here:
 *   +4 character id (0 Heat .. 17 Hustle Kong), +5 side (bit 1 marks a companion)
 *   +0x15A0.. effect particle state, +0x1722 effect variant, +0x1724 effect id,
 *   +0x1726 effect duration (counter ring: set by Match_UpdateFrame to one bar)
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
#define V(type,address) (*(volatile type *)(address))
typedef void (*ActorFn)(u8 *actor);
typedef void (*ActorEventFn)(u8 *actor,int event);

void Effect_StartHitA(u8 *actor);        /* 8001A640, effect 1: hit_effects.c (proven, 2026-11-27) */
void Effect_StartHitB(u8 *actor);        /* 80019D20, effects 2/3 (variant 0 / 7). Unknown detail */
void Effect_StartBurst(u8 *actor);       /* 8001B320, effects 10..19: hit_effects.c (proven, 2026-11-27):
                                            ids 10..14 set a radius of 300/400/500/600/600 x actor
                                            scale (+0x1518); ids 15..19 take sizes from fixed values
                                            and the per-level table 0x8004F748.. x the stage scale */
void Effect_StartCounterRing(u8 *actor); /* 80018BE0, effect 21: 24 particles, angle step 0x2AA,
                                            lasting actor+0x1726 frames (then cleared) */

/* The four Effect_* names above are descriptive names from this pass (Likely);
 * only their selection by id is decompiled here. The per-frame update / draw of
 * effects 1, 2/3 and 10..19 (Effect_UpdateHitA 8001A8AC, Effect_UpdateHitB 80019E0C,
 * Effect_DrawBurstFan 8001D028, Effect_DrawBurstRing 8001D408) and the result /
 * attack camera (battle_camera.c: Camera_StartResultShot 8001525C,
 * Camera_UpdateAttackTarget 800163DC) are in their own proven files. */

/* 80019AE0 Actor_StartEffect: the C is actor_core.c (proven against the USA, prelink and disc images, batch 10, notes/ce_census_20261126/HANDOFF.md). */

/* 80030600 Actor_SendEvent, Confirmed (instructions 80030600..800306B0).
 * Per-character event handler, table 0x800565DC[(side & 1) * 19 + character].
 * Special case: the word at +4 masked with 0x2FF equal to 0x20C, i.e. character
 * 12 (Columbo) with side bit 1 (his companion actor), uses entry 5 of the row.
 * Events seen from the battle: 0x640 (Pander CPU slip), 0x848/0x849 (Robo-Z
 * Gold section changes), 0x852 (Robo-Z Gold on stage kind 11 in Fever), 0x4B0 / 0x8FD (Comet /
 * Sushi Boy intro poses), and SideAnim.pending_event with the next clip.
 */
void Actor_SendEvent(u8 *actor,int event)
{
    ActorEventFn *row=(ActorEventFn *)(0x800565DCu+(actor[5]&1)*0x4C);
    if((*(u32 *)(actor+4)&0x2FF)==0x20C) row[5](actor,event);
    else row[actor[4]](actor,event);
}

/* 80013E50 Camera_InitMatch: the C is actor_core.c (proven against the USA, prelink and disc images, batch 10, notes/ce_census_20261126/HANDOFF.md). */

/* 8001DFAC Match_LoadSharedArchive: the C is archive_core.c (proven against the USA, prelink and disc images, batch 10, notes/ce_census_20261126/HANDOFF.md). */

/* 8001361C Exe_FrameUpdateA: the C is frame_core.c (proven against the USA, prelink and disc images, batch 10, notes/ce_census_20261126/HANDOFF.md).
 *
 * 8002F1EC Exe_FrameUpdateB = per-frame stage update and draw, Likely: stage
 * kind callbacks 0x80052F44 (before) and 0x80052F78 (after), RotTransPers
 * on-screen test per stage node, Stage_DrawNodeList for the visible nodes.
 *
 * 80031E70 Match_ReplayReset, Likely: Frame_ResetGraphics, then for each side
 * with a dancer (character != 0xFF): flags +0..+3 = 1,1,1,0, clear motion words
 * +0x830/+0x1494/+0x1498, scale +0x1544 = 0x1000, restore the spawn transform
 * (+0x1514.. -> +0x14E4.., identity 0x80052030.. -> +0x14F4/+0x1504, root
 * +0x1524.. -> +0x14B8..), reset model node state (80031E50; per-character node
 * offsets for ids 8, 11, 13, 17), do the same for the companion actor, call the
 * per-character init 0x800549FC[side*19 + character]; finally 80031C1C, the
 * stage reset 8002F0E8 and the stage-kind callback 0x80055F98, and clear
 * 0x8005E6CC and 0x8005F7C8.
 */
