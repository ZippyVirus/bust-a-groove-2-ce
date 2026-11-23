/* gfx_pool.c -- NEW CE (2026-11-23, EXPERIMENTAL): the Game Flow Extension's loader, in the timing pool.
 *
 * Linked only when the extension is enabled (tools/game_flow_extension.py; ce_build.py --gf-extension). It sits
 * in a hole that meter_hud.c leaves in the pool when meter_hud.c moves to the extension.
 *
 * Every Game Flow install (Mode_LoadOverlay 8002A6C0 -> Overlay_Install 8001F7E0) reloads this file's data, so
 * gfx_ready is 0 again and the carried image (GFX_CARRY_DATA, inside the overlay body) is fresh. The first
 * Hud_ResetMatchState after an install copies it to GFX_BASE. Hud_ResetMatchState runs before every scene load in
 * all four entry paths (1P Match_Prepare / OnePlayer_Load, VS and Practice loads in match_load.c, the attract demo
 * at exe 8001E20C), and nothing writes the stage arena before the scene load (measured: arena all zero at the first
 * Scene_LoadStep). Nothing in the extension may run before that call: its code is only reached from match HUD
 * drawing and from Hud_ResetMatchState itself.
 */
#include "gfx_layout.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern void EnterCriticalSection(void);       /* exe 8004B6DC */
extern void ExitCriticalSection(void);        /* exe 8004B6EC */
extern void FlushCache(void);                 /* exe 8004B60C, BIOS A(44h) */
extern void __real_Hud_ResetMatchState(void); /* hud_popups.c (ld --wrap) */
extern void Gfx_Init(void);                   /* extension entry GFX_E_INIT */

static u8 gfx_ready = 0;                      /* .data (-fno-zero-initialized-in-bss): reset by every install */

void gfx_ensure(void)
{
    volatile u32 *d = (volatile u32 *)GFX_CARRY;
    volatile u32 *src, *dst;
    u32 n, i;

    if (gfx_ready)
        return;
    if (d[0] != GFX_MAGIC || d[1] != GFX_BASE)
        for (;;)                              /* image missing: stop here rather than run garbage */
            ;
    n = d[2] >> 2;
    src = (volatile u32 *)GFX_CARRY_DATA;
    dst = (volatile u32 *)GFX_BASE;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
        src[i] = 0;                           /* the stage arena starts zero, as without the extension */
    }
    for (i = 0; i < 8; i++)
        d[i] = 0;
    /* New code in RAM: invalidate the instruction cache before the first call into it (as Overlay_Install). */
    EnterCriticalSection();
    FlushCache();
    ExitCriticalSection();
    gfx_ready = 1;
    Gfx_Init();
}

void __wrap_Hud_ResetMatchState(void)
{
    gfx_ensure();
    __real_Hud_ResetMatchState();
}

extern void __real_Exe_FrameUpdateA(void);    /* exe 8001361C, every match frame (ld --wrap) */
extern void Gfx_Frame(void);                  /* extension entry GFX_E_FRAME */

void __wrap_Exe_FrameUpdateA(void)
{
    if (gfx_ready)                            /* never before the image is in place */
        Gfx_Frame();
    __real_Exe_FrameUpdateA();
}
