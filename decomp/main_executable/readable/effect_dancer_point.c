/*
 * effect_dancer_point.c -- 8002EFFC Effect_DancerPoint (Main Executable; name Speculative, from its callers
 * Effect_StartCounterRing 80018D70 and 80018DD8). Compilable C, PROVEN 2026-11-27 by tools/prove_exe.py
 * (tools/proof_units/exe_x1.py) against the USA executable (-DBAG2CE=0), the CE prelink executable (-DBAG2CE=1) and
 * the CE disc (-DBAG2CE=1 -DBAG2CE_LINKED=1; relocation only there).
 *
 * On stage kind 11 (the Robo stage) an effect point is given in a dancer's frame: rotate it by the dancer's root
 * matrix (model + 0x14C4) and add the matrix's translation; on every other stage it is copied unchanged.
 * NEW CE (tools/stage11_view.py, the rider view): the stage kind is read from the stage object's byte +3 instead of +0
 * (CE stages alias their kind there).
 */
#include "../../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: vanilla */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { short m[3][3]; int t[3]; } MATRIX;     /* PsyQ MATRIX: t at +0x14 */
void ApplyMatrixSV(MATRIX *m, const void *v, u16 *r);   /* 80045D7C PsyQ LIBGTE (GTE: a stub in the proof) */

extern u8 *g_StageObject;             /* 8008A2C8 Likely */
extern u8 *g_DancerObjects[2][2];     /* 80060E30 Confirmed: {actor, companion} per side (8-byte stride) */

void Effect_DancerPoint(const u32 *point, u16 *out, int side)
{
#if BAG2CE
    u8 kind = g_StageObject[3];
#else
    u8 kind = g_StageObject[0];
#endif
    if (kind == 11) {
        MATRIX *m = (MATRIX *)(g_DancerObjects[side][0] + 0x14C4);
        ApplyMatrixSV(m, point, out);
        out[0] += (u16)m->t[0];
        out[1] += (u16)m->t[1];
        out[2] += (u16)m->t[2];
    } else {
        ((u32 *)out)[0] = point[0];
        ((u32 *)out)[1] = point[1];
    }
}
