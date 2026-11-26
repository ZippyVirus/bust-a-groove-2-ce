/* combat_fx.h -- NEW CE (combat rebalance Phase D, 2026-11-21): character effect modules.
 *
 * A character whose attack has an effect (combat_tuning.json profiles with an effect) carries that effect's code in
 * its own overlay: tools/combat/fx_modules.py compiles decomp/combat_fx/combat_fx_module.c once per character and
 * side and appends it after the overlay's code and bss, inside the side's load window (0x7654 bytes; the window
 * past an overlay's bss is unused, notes/combat_rebalance_20261117/FX_MODULES.md). The pool holds only this
 * dispatcher's side: the module's profile row replaces a pool row, and six calls reach its code.
 *
 * Registration: the build moves the first two instructions of the overlay's Setup routine (exe table
 * CharOverlay_Setup, called on every load and every retry) into a stub at the module's start, which stores the
 * module's address in CE_FxMod[side] and continues into Setup. Nothing clears CE_FxMod when another overlay loads,
 * so Combat_Reset accepts the pointer only when the word it points at is CB_FX_TAG | the side's character id: a
 * module left in RAM by an earlier character has another id, and fx_modules.py proves that no overlay holds a
 * tag-like word at any module address.
 */
#ifndef COMBAT_FX_H
#define COMBAT_FX_H
#include "combat.h"

typedef struct CombatProfile { u8 rate_q7; u8 category; u8 kd[2]; u16 transfer[2]; u8 effect; u8 effect_arg[2]; u8 flags; } CombatProfile;
_Static_assert(sizeof(CombatProfile) == 12, "CombatProfile is 12 bytes");

#define CB_FX_TAG 0xCEF10000u            /* | character id (0..255) */

typedef struct CombatFx {
    u32 tag;                                         /* CB_FX_TAG | character id */
    CombatProfile profile;                           /* the character's profile row (combat_tuning.h CB_FX_*_ROW) */
    /* a landed hit (CB_HIT) on `victim`, after its knockdown is set; `sender` receives what the status moves.
     * The module that sets a status also sets CE_Combat[victim].fx = this module's side + 1 */
    void (*hit)(int victim, int heavy, int sender);
    int  (*points)(int victim, int points, int cmd); /* D6e, the victim's award while this module's status is on it */
    int  (*gain)(int victim, int q8);                /* the victim's meter gain while this module's status is on it */
    void (*bar)(int victim);                         /* end of every bar while this module's status is on it */
    /* every frame the victim's command row is drawn while this module's status is on it (a downed victim's too
     * since 2026-11-22, for Gravity's waiting band: every hook checks kd_bars itself), right after the row's draw: `seq` is the offered command (final button first, 0-terminated), as the native
     * tables hold it; `icons` the row's first packet (Hud_DrawCommandRow: one 7-word DR_TPAGE + SPRT packet per
     * icon, final button first). P4 group A (2026-11-22): the trap marks, reads and draws here; group B: the
     * presentation changes (wobble, shrink) rewrite the icons and the command changes mark theirs */
    void (*row)(int victim, const u16 *seq, u32 *icons);
    /* Command_SelectNext offers `id` (nonzero) to the victim while it is up and this module's status is on it:
     * the command to offer instead (P4 group B, command transformations) */
    int  (*pick)(int victim, int id);
} CombatFx;
_Static_assert(sizeof(CombatFx) == 40, "CombatFx is 40 bytes (fx_modules.py reads it)");

extern CombatFx *CE_FxMod[2];            /* written by the overlays' Setup stubs, checked by Combat_Reset */

void Combat_AddMeter(int side, int q8);  /* meter change (either sign), clamped; the stock follows */

#endif
