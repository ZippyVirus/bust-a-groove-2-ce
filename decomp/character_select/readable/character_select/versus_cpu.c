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
 * cursor blue again, select_grid.c). The next select puts the override back. State: select_variants.h VERSUS_CPU. */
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
 * is the VERSUS CPU update since 2026-11-19). */
void CE_DebugSelect_Update(void)
{
    u8 *v = (u8 *)VERSUS_CPU;                           /* main-loop state only: no volatile reloads */
    u16 *pad = g_PadWords;                              /* [0] held 1, [1] pressed 1, [4] held 2, [5] pressed 2 */
    SelectCursor *c = g_SelectCursor;
    int state = g_SelectScreen.state, cpu = v[0];

    if (state == SELECT_STATE_SETUP_CURSORS) {          /* a new select: undo what the last VERSUS set */
        if (cpu == 2)
            cpu_override()[1] = v[1];
        cpu = 0;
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
        u8 *o = (u8 *)cpu_override();
        cpu = 2;
        v[1] = o[1];
        if (o[1] == 0xFF)
            o[1] = VERSUS_LEVEL;
    }
    v[0] = cpu;
    if (!cpu)
        return;
    /* while P1 has decided on the grid, controller 1 steers P2 (Triangle on P2's grid steps P1 back); elsewhere,
     * the stage select included, controller 1 drives P1 and controller 2's own samples never reach P2. (As in VERSUS
     * with two controllers, P2 stays chosen when the stage select's Triangle sends P1 back to the grid.) */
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
