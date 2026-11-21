/* VERSUS without a second controller (NEW CE 2026-11-19, user). Compiled C in the slot of the retired Debug Stage
 * Select (CE_DebugSelect_Update, 800A8C00; its DEBUG row was removed at the user's request, this file was
 * debug_select.c), called first on every select by the variant package's pool_frame (select_variants.c), before
 * CharacterSelect_Update.
 *
 * VERSUS is offered with one controller (the title's pad check always passes, tools/menu_circle_back.py). While
 * controller 2 is missing P2 is the CPU: controller 1 steers P2's cursor once P1 has decided (Triangle on P2's grid
 * steps P1 back), as the Debug Stage Select routed it. Once P2's character is chosen the CPU is locked for this
 * select and its match: the P2 CPU LEVEL override (800527FD, tools/options_menus/debug_page.c) is set (Match_
 * UpdateFrame treats a side with an override as not human; Match_ResetState takes its level), and controller 2 is
 * ignored even if plugged in later. A controller plugged in before that gives P2 back to it (VERSUS_CPU[0] = 0, its
 * cursor blue again, select_grid.c). The next select puts the override back. State: select_variants.h VERSUS_CPU.
 * The match's pause check reads VERSUS_CPU too (tools/versus_cpu_pad_check.py, 2026-11-20): with P2 locked it needs
 * controller 1 only, so the match no longer stops on CONTROLLER REMOVED.
 *
 * Backing out (user report 2026-11-20: "when backing out on the stage select, you are unable to change the cpu
 * player"): on the stage select controller 1's Triangle (Circle is Triangle in the select, Pad_Read) is handed to P2,
 * so the native stage select sends the CPU's cursor back to the grid (SelectState_StageSelect: stage_owner = P2;
 * SelectState_IconsReturn re-inits that cursor alone) with P1 still decided. Once the CPU's dancer is open again the
 * lock is released (override restored) and controller 1 steers it as before; Triangle there steps P1 back too. */
#include "../bag2_select_externals.h"
#include "../select_variants/select_variants.h"

#define PAD_STATUS2   (*(volatile u16 *)0x800606FE)   /* g_PadStatus[1] (Pad_Read): status | type << 8 */
#define VERSUS_LEVEL  50                              /* P2's level unless DEBUG > P2 CPU LEVEL is set (0..100) */

/* The CPU LEVEL bytes 800527FC/FD, addressed from 0x80052840 as debug_page.c does: tools/native_tables.py retargets
 * any reference into 800527F4..8005283F to the relocated VsNames table, and the constant built in the asm keeps GCC
 * from folding the offset back into a lui/lo pair. */
static __attribute__((noinline)) volatile u8 *cpu_override(void)
{
    u32 end;
    __asm__("lui %0, 0x8005\n\tori %0, %0, 0x2840" : "=r"(end));
    return (volatile u8 *)(end - 0x44);
}

/* Named CE_DebugSelect_Update: the slot's region key in tools/ce_c_functions.py and the C import receipts (the routine
 * is the VERSUS CPU update since 2026-11-19). Optimised for size since 2026-11-20: the slot (0x300 bytes, shared with
 * rivals_slots and cpu_override) had no room for the back-out routing at -O2's tail duplication. */
__attribute__((optimize("Os"))) void CE_DebugSelect_Update(void)
{
    u8 *v = (u8 *)VERSUS_CPU;                           /* main-loop state only: no volatile reloads */
    u8 *o = (u8 *)cpu_override();                       /* [1] the P2 CPU LEVEL override (0xFF: none) */
    u16 *pad = g_PadWords;                              /* [0] held 1, [1] pressed 1, [4] held 2, [5] pressed 2 */
    SelectCursor *c = g_SelectCursor;
    int state = g_SelectScreen.state, cpu;

    __asm__("" : "+r"(v));                              /* one register for the state bytes (slot room) */
    cpu = v[0];

    /* a new select, or the CPU's dancer open again (backed out of the stage select): unlocked, its level put back
     * (at a new select the status test below decides afresh) */
    if (cpu == 2 && (state == SELECT_STATE_SETUP_CURSORS || c[1].state == CURSOR_CHOOSING)) {
        o[1] = v[1];
        cpu = 1;
    }
    if (g_GameType != 2 || g_CE_DebugRoute[0] != 0) {
        v[0] = 0;
        return;
    }
    if (cpu < 2) {                                      /* status 0 and a digital (4) or analog (7) pad: P2 plays */
        int status = PAD_STATUS2;
        cpu = (status & 0xFF) || !(0x90 >> (status >> 12) & 1);
    }
    if (cpu == 1 && c[1].state == CURSOR_DECIDED) {     /* P2 chosen: the CPU from now on, at the DEBUG level if set */
        cpu = 2;
        v[1] = o[1];
        if (o[1] == 0xFF)
            o[1] = VERSUS_LEVEL;
    }
    v[0] = cpu;
    if (!cpu)
        return;
    /* while P1 has decided on the grid, controller 1 steers P2 (Triangle on P2's grid steps P1 back); elsewhere
     * controller 1 drives P1 and controller 2's own samples never reach P2, except that on the stage select (and
     * while the icons fly back) controller 1's back button is P2's: back to the CPU's choice, one step at a time. */
    if (state == SELECT_STATE_STAGE_SELECT || state == SELECT_STATE_BACK_TO_CHARACTERS) {
        pad[5] = pad[1] & (PAD_TRIANGLE | PAD_CIRCLE);
        pad[1] &= ~(PAD_TRIANGLE | PAD_CIRCLE);
        pad[4] = 0;
        return;
    }
    if (state == SELECT_STATE_CHOOSING && c[0].state == CURSOR_DECIDED) {
        if (c[1].state != CURSOR_CHOOSING || !(pad[1] & PAD_TRIANGLE)) {
            pad[4] = pad[0];
            pad[5] = pad[1];
            pad[0] = pad[1] = 0;
            return;
        }
        c[0].state = CURSOR_CHOOSING;
        c[0].command_mode = 0;
        Portrait_Upload(&c[0]);
        pad[1] &= ~PAD_TRIANGLE;
    }
    pad[4] = pad[5] = 0;
}
