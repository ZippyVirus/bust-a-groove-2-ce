/* VERSUS players (NEW CE 2026-11-19, user). Compiled C in the slot of the retired Debug Stage Select
 * (CE_DebugSelect_Update, 800A8C00; its DEBUG row was removed at the user's request, this file was debug_select.c),
 * called first on every select by the variant package's pool_frame (select_variants.c), before CharacterSelect_Update.
 *
 * Since 2026-11-22 the VERSUS rules live in the SOUNDTRACK package's resident code (select_soundtrack/versus_players.c
 * Versus_Update, first in its gap s at VERSUS_UPDATE, copied there by Soundtrack_SelectPreload in the VERSUS select):
 * who plays each side (P2 waits until P1 has chosen or controller 2 presses a button; Square hands a choosing player's
 * side to the CPU, P1's too; the CPU side's own controller takes it back), the pads (the other player steers the CPU
 * once it has decided; its back button returns the CPU's pick from the stage select), and the CPU's level (its CPU
 * LEVEL box's, over the DEBUG value). This slot keeps what every select needs: a locked CPU's override put back when
 * the next select starts (P1's or P2's: VERSUS_CPU[0] bit 4), and the state cleared outside VERSUS.
 * History: 2026-11-19 P2 the CPU while controller 2 was missing (pad status); 2026-11-20 the back-out routing
 * (user: "when backing out on the stage select, you are unable to change the cpu player"); both now in Versus_Update.
 * The match's pause check reads VERSUS_CPU too (tools/versus_cpu_pad_check.py): with P2 the locked CPU it needs
 * controller 1 only. State: select_variants.h VERSUS_CPU. */
#include "../bag2_select_externals.h"
#include "../select_variants/select_variants.h"

#define VERSUS_UPDATE ((void (*)(volatile u8 *))0x800C40A0u)   /* tools/select_soundtrack.py VS_UPDATE_AT */

/* The CPU LEVEL bytes 800527FC/FD ([0] P1, [1] P2; 0xFF = OFF), addressed from 0x80052840 as debug_page.c does:
 * tools/native_tables.py retargets any reference into 800527F4..8005283F to the relocated VsNames table, and the
 * constant built in the asm keeps GCC from folding the offset back into a lui/lo pair. */
static __attribute__((noinline)) volatile u8 *cpu_override(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return (volatile u8 *)(end - 0x44);
}

/* Named CE_DebugSelect_Update: the slot's region key in tools/ce_c_functions.py and the C import receipts (the routine
 * is the VERSUS update since 2026-11-19). */
__attribute__((optimize("Os"))) void CE_DebugSelect_Update(void)
{
    volatile u8 *v = VERSUS_CPU;
    volatile u8 *o = cpu_override();
    int cpu = v[0];

    /* a new select: a locked CPU's override put back (bits 0..3 = 2 locked; bit 4 = the CPU side is P1) */
    if (g_SelectScreen.state == SELECT_STATE_SETUP_CURSORS && (cpu & 0xF) == 2) {
        o[cpu >> 4 ^ 1] = v[1];
        v[0] = 0;
    }
    if (g_GameType != 2 || g_CE_DebugRoute[0] != 0) {
        v[0] = 0;
        return;
    }
    VERSUS_UPDATE(o);
}
