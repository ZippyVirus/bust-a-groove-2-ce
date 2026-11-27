/* Columbo_Event: Columbo's overlay, ovl+0x11F0 (P1 801CD700, P2 801D4D54), USA BAG2.
 *
 * DECOMPILED 2026-11-27 from the retail bytes, every instruction (215 words). P1, P2 and costume 1 / 2 copies are the
 * same code relocated. CharOverlay_Event[side][12] (800565DC: row 0 entry 12 = 801CD700, row 1 entry 12 = 801D4D54);
 * Setup calls it with code 0 (decomp/character_overlays/setup/columbo_setup.c, there named Columbo_InitPose).
 * Codes (Confirmed from the bytes; meanings Likely):
 *   0           reset: g_ColumboFace = 0xFF, then code 0x65
 *   0x65..0x67  face frame 0..2: MoveImage of a 4 x 28 VRAM rect from the texture slot's strip (+0x58 + 0 / 4 / 8,
 *               +0x5A + 0x58) to the slot's page + (0x24, 0x68), or + (2, 0xC0) for costume 2 (actor +6 != 0),
 *               unless g_ColumboFace already shows that frame
 *   0x385..0x387  outside Dance View (actor +7 == 0) in game types 1/2: Game Flow 800976AC (Dancer_StartVibration) /
 *               800976D4 / 800976DC
 * The texture slot is CharTexSlots[side][12] (800548CC, [2][19] pointers; Columbo is id 12).
 *
 * CE: identical in prelink. FINAL LINK (native_tables/save_block index edit, tools/native_tables.py): CharTexSlots
 * moved to its relinked home with 32 rows per side; the relink rewrote the three side * 19 * 4 multiply chains to
 * side << 7 (15 words). Stated as CHAR_ROWS.
 * Proof: python tools/prove_exe.py --units FL_Columbo_Event_C1_P1,... --modes retail,ce,final
 * (tools/proof_units/final_link_g1.py).
 */
#include "../../game_flow/match_judge/bag2ce.h"

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;

typedef struct { s16 x, y, w, h; } RECT;
typedef struct {                       /* a character texture slot record (executable data); Likely */
    u8 opaque0[0x28];
    s16 page_x, page_y;                /* +0x28 / +0x2A VRAM destination of the face frames */
    u8 opaque2C[0x2C];
    u16 src_x, src_y;                  /* +0x58 / +0x5A VRAM home of the frame strip */
} TexSlot;

#if BAG2CE_LINKED
/* NEW CE (tools/native_tables.py at final link): 32 ids per side at the table's new home (side << 7). */
#define CHAR_ROWS 32
#else
#define CHAR_ROWS 19
#endif
extern TexSlot *CharTexSlots[2][CHAR_ROWS];  /* 800548CC [side][character] */
extern u16 g_GameType;                 /* 8005E6A4 1 = normal 1P, 2 = VS, ... */
int MoveImage(RECT *r, int x, int y);  /* 800482F4 PsyQ libgpu */
void Dancer_StartVibration(u8 *actor); /* 800976AC Game Flow */
void GameFlow_Empty76D4(u8 *actor);    /* 800976D4 Game Flow, empty (jr ra) */
void GameFlow_Empty76DC(u8 *actor);    /* 800976DC Game Flow, empty (jr ra) */

extern u8 g_ColumboFace;               /* ovl+0x2448 (P1 801CE958, P2 801D5FAC) frame shown, 0xFF = none */

#define COLUMBO 12

static void face(u8 *chr, int frame)
{
    TexSlot *t = CharTexSlots[chr[5]][COLUMBO];
    RECT r;

    r.x = t->src_x + 4 * frame;
    r.w = 4;
    r.h = 0x1C;
    r.y = t->src_y + 0x58;
    if (chr[6] == 0)
        MoveImage(&r, t->page_x + 0x24, t->page_y + 0x68);
    else
        MoveImage(&r, t->page_x + 2, t->page_y + 0xC0);
    g_ColumboFace = frame;
}

void Columbo_Event(u8 *chr, unsigned code)
{
    switch (code) {
    case 0:
        g_ColumboFace = 0xFF;
        Columbo_Event(chr, 0x65);
        break;
    case 0x65:
        if (g_ColumboFace != 0)
            face(chr, 0);
        break;
    case 0x66:
        if (g_ColumboFace != 1)
            face(chr, 1);
        break;
    case 0x67:
        if (g_ColumboFace != 2)
            face(chr, 2);
        break;
    case 0x385:
        if (chr[7] == 0 && (unsigned)(g_GameType - 1) < 2)
            Dancer_StartVibration(chr);
        break;
    case 0x386:
        if (chr[7] == 0 && (unsigned)(g_GameType - 1) < 2)
            GameFlow_Empty76D4(chr);
        break;
    case 0x387:
        if (chr[7] == 0 && (unsigned)(g_GameType - 1) < 2)
            GameFlow_Empty76DC(chr);
        break;
    }
}
