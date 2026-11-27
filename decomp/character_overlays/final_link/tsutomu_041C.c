/* Tsutomu_GetActors: Tsutomu's overlay, ovl+0x41C (P1 801CC92C) / ovl+0x14 (P2 801D3B78), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes, every instruction (31 words; costume 1 and 2 copies are identical, the
 * P2 copy is a smaller build: code 0x408 lower, data 0x1CD8 lower relative to its base). Readable predecessor:
 * decomp/tsutomu/readable/tsutomu_attack_camera.c (2026-11-13, not compiled).
 * Only caller: Tsutomu_AttackCamera_Start (ovl+0x564 / P2 ovl+0x15C, tsutomu_0564.c), out = &g_TsutomuActors.
 * Retail: out = { g_DancerObjects[side][0..1], g_DancerObjects[side ^ 1][0..1] } of chr (chr[5] = side), re-reading
 * the side byte for every store (u8 may alias out).
 *
 * CE: identical in prelink (Studio keeps the retail bytes). FINAL LINK (tools/victim_framing.py patch_readers, NEW CE
 * 2026-11-13): the routine is compacted (the side read once, the four pointers loaded, then stored) and its freed
 * words compute the victim's attack-camera distance once:
 *     id' = id < 18 ? id : BaseCharacter[id];  g_FramingH = Tsutomu_Framing[id']
 * BaseCharacter (retail 80052684, 18 rows) is at its relinked home with 27 rows (tools/native_tables.py): ports 19..24
 * take their template's row, the roster slots 25/26 are written by each roster record. g_FramingH is a new halfword
 * after the copy's body (its effect module): P1 801D32AC (ovl+0x6D9C), P2 801D8C28 (ovl+0x50C4). The attack start
 * and the reframe (tsutomu_0564.c, tsutomu_0A34.c) read it instead of Tsutomu_Framing[victim id].
 * Proof: python tools/prove_exe.py --units FL_Tsutomu_GetActors_C1_P1,... --modes retail,ce,final
 * (tools/proof_units/final_link_g1.py).
 */
#include "../../game_flow/match_judge/bag2ce.h"

typedef unsigned char u8;
typedef short s16;

typedef struct {                       /* g_TsutomuActors (P1 801D2284, P2 801D7C00) */
    u8 *self, *self2;                  /* +0 / +4: Tsutomu and his companion slot */
    u8 *victim, *victim2;              /* +8 / +C: the opponent and its companion */
} TsutomuActors;

extern u8 *g_DancerObjects[2][2];      /* 80060E30 [side][0 = dancer, 1 = companion] */

#if BAG2CE_LINKED
/* NEW CE (final link, tools/victim_framing.py): the framing lookup for every victim id. */
#define FRAMING_ROWS 18                /* Tsutomu_Framing has rows for ids 0..17 */
extern u8 BaseCharacter[];             /* 80052684 (relinked: 27 rows) template id of every added id */
extern s16 Tsutomu_Framing[];          /* 801D14BC (P1) attack-camera distance per victim id */
extern s16 Tsutomu_Framing_P2[];       /* 801D6E38 (P2) */
extern s16 g_FramingH;                 /* ovl+0x6D9C (P1 801D32AC) NEW: the distance for the stored victim */
extern s16 g_FramingH_P2;              /* ovl+0x50C4 (P2 801D8C28) */
#if OVL_BASE == 0x801D3B64u
#define Tsutomu_Framing Tsutomu_Framing_P2
#define g_FramingH g_FramingH_P2
#endif
#endif

void Tsutomu_GetActors(u8 *chr, TsutomuActors *out)
{
#if BAG2CE_LINKED
    unsigned side = chr[5];
    u8 **mine = g_DancerObjects[side], **theirs = g_DancerObjects[side ^ 1];
    u8 *self = mine[0], *self2 = mine[1], *victim = theirs[0], *victim2 = theirs[1];
    unsigned id;

    out->self = self;
    out->self2 = self2;
    out->victim = victim;
    out->victim2 = victim2;
    id = victim[4];
    if (id >= FRAMING_ROWS)
        id = BaseCharacter[id];        /* an added id is framed like its template */
    g_FramingH = Tsutomu_Framing[id];
#else
    out->self = g_DancerObjects[chr[5]][0];
    out->self2 = g_DancerObjects[chr[5]][1];
    out->victim = g_DancerObjects[chr[5] ^ 1][0];
    out->victim2 = g_DancerObjects[chr[5] ^ 1][1];
#endif
}
