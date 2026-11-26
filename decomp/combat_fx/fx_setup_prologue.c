/* fx_setup_prologue.c -- the combat effect-module registration as C (NEW CE, decompilation proof 2026-11-27).
 *
 * tools/combat/fx_modules.py stub() installs, in every overlay copy of a character with an effect module, a 13-word
 * stub ahead of the overlay's Setup routine (CharOverlay_Setup[side][id], run on every load and RETRY): Setup's
 * first two instructions move into the stub, Setup's entry becomes `j stub`, and the stub ends with `j Setup + 8`.
 * Its effect is this prologue: while Game Flow is the mode overlay (CE_FxModTag holds FXMOD_MAGIC, combat.c), the
 * side's module header address goes to CE_FxMod[side]; then the vanilla Setup runs unchanged. v0, v1 and t9 are
 * clobbered (nothing lives in them at Setup's entry).
 *
 * Proven by tools/prove_fx_setup.py: for every patched overlay copy, the shipped Setup entry (stub, moved words) and
 * this C (tail call to the vanilla Setup) reach Setup + 8 with the same RAM, arguments, saved registers, sp and ra,
 * in the prelink image and on the disc. The Setup bodies themselves are vanilla; their decompilation is separate.
 *
 * Built per overlay copy: -DFX_SIDE (0 P1, 1 P2), -DFX_HEADER (the module header address in that copy's window),
 * -DFX_SETUP (the copy's Setup entry).
 */
#include "../game_flow/match_judge/bag2ce.h"

#define FXMOD_MAGIC 0x47584D46u               /* "FMXG": combat.c sets it in CE_FxModTag while Game Flow is loaded */

extern unsigned int CE_FxModTag;              /* Game Flow pool (decomp/timing_display/imported.json) */
extern void *CE_FxMod[2];                     /* Game Flow pool: each side's module header, or 0 */
typedef void SetupFn(int a0, int a1, int a2, int a3);

void FxSetup_Entry(int a0, int a1, int a2, int a3)
{
#if BAG2CE
    if (CE_FxModTag == FXMOD_MAGIC)
        CE_FxMod[FX_SIDE] = (void *)FX_HEADER;
#endif
    ((SetupFn *)FX_SETUP)(a0, a1, a2, a3);    /* the vanilla Setup (a tail call: same sp and ra) */
}
