/* Hiro's overlay Setup (CharOverlay_Setup[side][8], ovl+0x40C0; P1 801D05D0, P2 801D7C24), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes (P1 and P2, costumes 1 and 2: the same code relocated; the CE copies
 * differ only in Setup's first two words, the effect-module stub jump). Run on every overlay load and RETRY
 * (Match_ReplayReset). CE: the combat effect-module registration (fx_register.h) comes first.
 *
 * What it does: copies node transforms inside the actor's node list (the 0x28-byte block at +0x00 and the word at
 * +0x28): nodes 19, 21, 23 from 15; nodes 20, 22, 24 from 18; node 25 from 12. Then the overlay's own init
 * routines, the last two with the actor.
 * Proof: python tools/prove_exe.py --units Hiro_Setup_C1_P1,... (tools/proof_units/character_setups_b.py).
 */
/* 2026-11-27: the callee Setup sends event 0 is the character's CharOverlay_Event handler (exe table 800565DC; decomp/character_overlays/final_link): named <Char>_Event. */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct { u32 w[10]; } NodePose;   /* +0x00 node transform block, copied as a whole (0x28 bytes) */

typedef struct ModelNode {                 /* 0xB0 bytes (decomp/main_executable/readable/animation_request.c) */
    NodePose pose;                         /* +0x00 */
    u32 pose_28;                           /* +0x28 copied with the block */
    u8 opaque2C[0x84];
} ModelNode;

typedef struct Actor {
    u8 opaque000[0x28];
    ModelNode *nodes;                      /* +0x028 node list */
} Actor;

void Hiro_Event(Actor *actor, int flag);     /* ovl+0x3654 (shape as Columbo_Event) */
void Hiro_InitProps(Actor *actor, int which);   /* ovl+0x3D50 (calls ovl+0x3654 twice) */
void Hiro_Init10B4(Actor *actor);               /* ovl+0x10B4 */
void Hiro_Init58(Actor *actor);                 /* ovl+0x58 */

#define COPY_POSE(n, d, s) do { (n)[d].pose_28 = (n)[s].pose_28; (n)[d].pose = (n)[s].pose; } while (0)

void Hiro_Setup(Actor *actor)
{
    ModelNode *n;
#if BAG2CE
    FX_REGISTER();
#endif
    n = actor->nodes;
    COPY_POSE(n, 19, 15);
    COPY_POSE(n, 20, 18);
    COPY_POSE(n, 21, 15);
    COPY_POSE(n, 22, 18);
    COPY_POSE(n, 23, 15);
    COPY_POSE(n, 24, 18);
    COPY_POSE(n, 25, 12);
    Hiro_Event(actor, 0);
    Hiro_InitProps(actor, -1);
    Hiro_Init10B4(actor);
    Hiro_Init58(actor);
}
