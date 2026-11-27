/*
 * hamm_stage_cull.c -- the routine at 8004BD18 (main executable): a PsyQ library routine in retail, CE_HammStageCull
 * in CE. NEW 2026-11-27 (decompilation batch X2): decompiled from the retail USA and candidate prelink bytes, compiled
 * and proven by tools/proof_units/exe_x2.py (unit Exe_8004BD18) against the USA executable (BAG2CE 0), the
 * candidate's prelink (BAG2CE 1) and the disc (BAG2CE 1, BAG2CE_LINKED 1).
 *
 * Retail: nothing in the game calls it (its two callers, FUN_8004BBC8 and FUN_8004BC58, are unreferenced library code
 * too). In a critical section it installs a pair of handlers (8004BD90, 8004BDF8) into a four-word block at 8008F408
 * (+0 and +0xC cleared), registers the block with FUN_8004BE7C(1, block) and FUN_8004BE6C(1, block), and returns 1.
 * Name Speculative (PsyQ_InstallHandlerPair); the callees are unnamed library routines.
 *
 * CE (prelink, 20 of 30 words; notes/hamm_despawn_20261119/stage_cull_edit.py, 2026-11-19): CE replaced the body with
 * a new routine, CE_HammStageCull (NEW CE CODE; the retail words after 8004BD64 stay as dead code). Exe_FrameUpdateB
 * calls it at 8002F314, between RotTransPers and the FLAG test, with a private convention: v0 holds RotTransPers'
 * FLAG word and comes back unchanged, except on Hamm's restaurant stage (stage kind 0 with Hamm's DRAW wrapper
 * 801DB6B8 as the stage's pre-draw step, and its call word at 801DB704 checked), where it returns 0 and sets the
 * caller's s1 (the radius allowance K) to 0x10000000, so every object whose origin lies in the depth window passes the
 * screen tests. The same effect is stated inline in the caller's C (stage_visibility.c, Exe_FrameUpdateB, proven by
 * tools/proof_units/exe_x3.py with this routine running natively); this file is the callee as its own routine.
 * The final link only relocates the g_StageObject read (+0x14A0).
 */
#ifndef BAG2CE
#define BAG2CE 1
#endif
#ifndef BAG2CE_LINKED
#define BAG2CE_LINKED 0
#endif

typedef unsigned char u8;
typedef unsigned int u32;

#if BAG2CE
extern u8 *g_StageObject;                            /* 8008A2C8 */
extern u32 g_StagePreDrawFirst;                      /* 80052F44 (g_StagePreDraw[0]) */
#define HAMM_DRAW_WRAPPER 0x801DB6B8u                /* Hamm's stage overlay */
#define HAMM_WRAPPER_CALL (*(volatile u32 *)0x801DB704)   /* the wrapper's call word: jal 801E2164 = 0x0C078859 */
register u32 g_FrameUpdateB_K __asm__("$17");        /* the caller's s1 (Exe_FrameUpdateB's K) */

u32 CE_HammStageCull(void)                           /* NEW CE */
{
    u32 flag;

    __asm__ volatile("move %0, $2" : "=r"(flag));   /* the caller's v0: RotTransPers' FLAG */
    if (g_StagePreDrawFirst == HAMM_DRAW_WRAPPER && HAMM_WRAPPER_CALL == 0x0C078859u && g_StageObject[0] == 0) {
        g_FrameUpdateB_K = 0x10000000;
        return 0;
    }
    return flag;
}
extern __typeof__(CE_HammStageCull) Exe_8004BD18 __attribute__((alias("CE_HammStageCull")));
#else
void EnterCriticalSection(void);                     /* 8004B6DC */
void ExitCriticalSection(void);                      /* 8004B6EC */
void FUN_8004BE7C(int mode, u32 *block);             /* 8004BE7C */
void FUN_8004BE6C(int mode, u32 *block);             /* 8004BE6C */
void Handler_8004BD90(void);                         /* 8004BD90 */
void Handler_8004BDF8(void);                         /* 8004BDF8 */
extern u32 g_LibHandlerBlock[4];                     /* 8008F408 */

int PsyQ_InstallHandlerPair(void)
{
    EnterCriticalSection();
    g_LibHandlerBlock[1] = (u32)Handler_8004BD90;
    g_LibHandlerBlock[2] = (u32)Handler_8004BDF8;
    g_LibHandlerBlock[0] = 0;
    g_LibHandlerBlock[3] = 0;
    FUN_8004BE7C(1, g_LibHandlerBlock);
    FUN_8004BE6C(1, g_LibHandlerBlock);
    ExitCriticalSection();
    return 1;
}
extern __typeof__(PsyQ_InstallHandlerPair) Exe_8004BD18 __attribute__((alias("PsyQ_InstallHandlerPair")));
#endif
