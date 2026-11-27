/* McLoad's overlay Setup (CharOverlay_Setup[side][16], ovl+0x2DC8; P1 801CF2D8, P2 801D692C), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes (P1 and P2, costumes 1 and 2: the same code relocated; the CE copies
 * differ only in Setup's first two words, the effect-module stub jump). Run on every overlay load and RETRY
 * (Match_ReplayReset). CE: the combat effect-module registration (fx_register.h) comes first.
 *
 * What it does: only the overlay's own init routines (the third without arguments, the fourth with the actor).
 * Proof: python tools/prove_exe.py --units McLoad_Setup_C1_P1,... (tools/proof_units/character_setups_b.py).
 */
/* 2026-11-27: the callee Setup sends event 0 is the character's CharOverlay_Event handler (exe table 800565DC; decomp/character_overlays/final_link): named <Char>_Event. */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

void McLoad_Event(void *actor, int flag);    /* ovl+0x28FC (shape as Columbo_Event) */
void McLoad_InitProps(void *actor, int which);  /* ovl+0x2BDC (calls ovl+0x28FC) */
void McLoad_Init104(void);                      /* ovl+0x104 */
void McLoad_Init2658(void *actor);              /* ovl+0x2658 */

void McLoad_Setup(void *actor)
{
#if BAG2CE
    FX_REGISTER();
#endif
    McLoad_Event(actor, 0);
    McLoad_InitProps(actor, -1);
    McLoad_Init104();
    McLoad_Init2658(actor);
}
