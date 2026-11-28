/* Chichi and Sally's overlay Setup (CharOverlay_Setup[side][14], ovl+0x322C; P1 801CF73C, P2 801D6D90), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes (P1 and P2, costumes 1 and 2: the same code relocated; the CE copies
 * differ only in Setup's first two words, the effect-module stub jump). Run on every overlay load and RETRY
 * (Match_ReplayReset). CE: the combat effect-module registration (fx_register.h) comes first.
 *
 * What it does: sets the actor's first three bytes to 1 (+0 active: drawn / updated; +1, +2 not traced), then the
 * overlay's own init routines.
 * Proof: python tools/prove_exe.py --units ChichiSally_Setup_C1_P1,... (tools/proof_units/character_setups_b.py).
 */
/* 2026-11-27: the callee Setup sends event 0 is the character's CharOverlay_Event handler (exe table 800565DC; decomp/character_overlays/final_link): named <Char>_Event. */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

typedef unsigned char u8;

typedef struct Actor {
    u8 active;                             /* +0x000 nonzero = drawn / updated */
    u8 flag01;                             /* +0x001 (sb 1) */
    u8 flag02;                             /* +0x002 (sb 1) */
} Actor;

void ChichiSally_Event(Actor *actor, int flag);    /* ovl+0x2EA8 (shape as Columbo_Event) */
void ChichiSally_InitProps(Actor *actor, int which);  /* ovl+0x2FF4 (calls ovl+0x2EA8 twice) */
void ChichiSally_Init2610(Actor *actor);              /* ovl+0x2610 */
void ChichiSally_Init148(void);                       /* ovl+0x148 */

void ChichiSally_Setup(Actor *actor)
{
#if BAG2CE
    FX_REGISTER();
#endif
    actor->active = 1;
    actor->flag01 = 1;
    actor->flag02 = 1;
    ChichiSally_Event(actor, 0);
    ChichiSally_InitProps(actor, -1);
    ChichiSally_Init2610(actor);
    ChichiSally_Init148();
}
