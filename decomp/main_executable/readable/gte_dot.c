/*
 * gte_dot.c -- 80035C48 Gte_Dot (Main Executable; name Speculative), decompiled 2026-11-27 from the USA bytes
 * 80035C48..80035C98 (21 instructions; callers 800188D8 / 8001895C in CE_FridaCpuCostumeJump's range and 8001AD00).
 * PROVEN 2026-11-27 by tools/prove_exe.py (unit Gte_Dot, tools/proof_units/exe_x1.py, which hooks tools/gte_model.py's
 * MVMVA onto both sides' COP2 instructions and compares every command with its register file and the final GTE
 * registers) against the USA, prelink and disc executables. decomp/main_executable/readable/hit_effects.c calls it
 * Vec_CrossY ("GTE OP"); the command word 4A406012 is MVMVA (op 0x12), not OP (0x0C): a dot product.
 *
 * The dot product of two 3-vectors given as 32-bit components (only their low halfwords are read) on the GTE:
 * V0 = a (VXY0, VZ0), rotation row 3 = b (R31R32, R33), MVMVA (sf 0, mx = rotation, v = V0, no translation, lm 0),
 * result MAC3 = b.x * a.x + b.y * a.y + b.z * a.z (32 bits, no shift). Quirk kept: it overwrites row 3 of the GTE
 * rotation matrix and leaves MAC1/MAC2/IR1..3 changed.
 *
 * NEW CE (prelink, 1 word): the busy-wait after the command (`li at, 2` then a 3-pass countdown) starts at 0 (one
 * pass); mfc2 interlocks on the result anyway (the frame-rate work, notes/frame_rate_profiling). Same result: the
 * diff is timing only, so no differential run can tell it (the ce run with the retail count also passes).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */

int Gte_Dot(const int *a, const int *b)
{
    unsigned int vxy = (unsigned short)a[0] | (unsigned int)(unsigned short)a[1] << 16;
    unsigned int vz = (unsigned short)a[2];
    unsigned int r3132 = (unsigned short)b[0] | (unsigned int)(unsigned short)b[1] << 16;
    unsigned int r33 = (unsigned short)b[2];
    int mac3;
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t.set noat\n\t"
        "mtc2  %1, $0\n\t"          /* VXY0 */
        "mtc2  %2, $1\n\t"          /* VZ0 */
        "ctc2  %3, $3\n\t"          /* R31R32 */
        "ctc2  %4, $4\n\t"          /* R33 */
        ".word 0x4A406012\n\t"      /* MVMVA sf 0, mx 0 (rotation), v 0, cv 3 (none), lm 0 */
#if BAG2CE
        "li    $at, 0\n"            /* NEW CE: no extra wait */
#else
        "li    $at, 2\n"
#endif
        "1:\tbnez $at, 1b\n\t"
        "addiu $at, $at, -1\n\t"
        "mfc2  %0, $27\n\t"         /* MAC3 */
        "nop\n\t.set pop"
        : "=r"(mac3) : "r"(vxy), "r"(vz), "r"(r3132), "r"(r33) : "at", "memory");
    return mac3;
}
