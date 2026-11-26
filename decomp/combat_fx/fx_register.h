/* fx_register.h -- the combat effect-module registration every patched overlay Setup starts with (NEW CE).
 *
 * tools/combat/fx_modules.py stub(), proven on all 106 patched copies by tools/prove_fx_setup.py (fx_setup_prologue.c).
 * A character's Setup C (decomp/character_overlays/setup/*.c) puts FX_REGISTER() first under `#if BAG2CE`; the
 * proof runner defines FX_SIDE and FX_HEADER for the copy it runs (from that copy's stub), or leaves FX_HEADER
 * undefined for a copy without a module (then FX_REGISTER() is empty).
 */
#ifndef FX_REGISTER_H
#define FX_REGISTER_H
#define FXMOD_MAGIC 0x47584D46u               /* "FMXG": combat.c sets it in CE_FxModTag while Game Flow is loaded */
extern unsigned int CE_FxModTag;              /* Game Flow pool (decomp/timing_display/imported.json) */
extern void *CE_FxMod[2];                     /* Game Flow pool: each side's module header, or 0 */
#ifdef FX_HEADER
#define FX_REGISTER() do { if (CE_FxModTag == FXMOD_MAGIC) CE_FxMod[FX_SIDE] = (void *)FX_HEADER; } while (0)
#else
#define FX_REGISTER() do { } while (0)
#endif
#endif
