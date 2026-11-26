/* Columbo's overlay Setup (CharOverlay_Setup[side][12], ovl+0x1748; P1 801CDC58, P2 801D52AC), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes (both copies: the same code relocated). Run by the executable on every
 * overlay load and RETRY (Match_ReplayReset). CE: the combat effect-module registration (fx_register.h, the stub
 * tools/combat/fx_modules.py installs; proven on its own by tools/prove_fx_setup.py) comes first.
 * Proof: python tools/prove_exe.py --units Columbo_Setup_C1_P1,... (tools/proof_units/character_setups.py).
 */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

void Columbo_InitPose(void *actor, int flag);    /* ovl+0x11F0 */
void Columbo_InitProps(void *actor, int which);  /* ovl+0x1574 */
void Columbo_InitStage(void);                    /* ovl+0xA4 */

void Columbo_Setup(void *actor)
{
#if BAG2CE
    FX_REGISTER();
#endif
    Columbo_InitPose(actor, 0);
    Columbo_InitProps(actor, -1);
    Columbo_InitStage();
}
