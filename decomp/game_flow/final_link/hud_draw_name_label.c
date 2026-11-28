/* Hud_DrawNameLabel (Game Flow 80093D88, 540 B), USA BAG2: the dancer's name label (DR_TPAGE + SPRT in ordering-table
 * slot 0) at y 198; the right side's label ends at its anchor (x = anchor - width * side); the CLUT row follows the
 * side's command mode. Retail C from the retail Game Flow decomp (src/game_flow_retail/game_flow.c, candidate).
 *
 * CE: native code in every CE image; only the final link changes it (tools/relayout.py with tools/native_tables.py):
 * CharTexSlots moves to its new home with 32 entries per side, and NameLabel_Records moves from Game Flow data to the
 * executable. Proven 2026-11-27 by tools/prove_exe.py (tools/proof_units/game_flow_final.py), USA / prelink / disc.
 */
#include "../match_judge/bag2ce.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;

typedef struct HudTimSprite { void *name; s16 unk_04, clut_x, clut_y, pixel_x, pixel_y; u8 u, v; u16 w, h, clut, tpage;
                              void *clut_data, *pixel_data; s16 clut_rect[4], pixel_rect[4]; } HudTimSprite;
typedef struct NameLabelRecord { u8 u, v, w, h; u16 sprite; } NameLabelRecord;

#if BAG2CE_LINKED
#define CHAR_ROWS 32                         /* NEW CE (final link): 32 characters per side */
#else
#define CHAR_ROWS 19
#endif
#if BAG2CE_LINKED
#define LABEL_ROWS 32                        /* NEW CE (final link): NameLabel_Records [costume][32] in the executable */
#else
#define LABEL_ROWS 18
#endif

extern u8 *g_Actors[4];                      /* 80060E30 {P1, P1 companion, P2, P2 companion} */
extern u32 *g_PrimNext;                      /* 80052E10 */
extern HudTimSprite *CharTexSlots[2][CHAR_ROWS];   /* 800548CC [side][character]: the label sheet records */
extern NameLabelRecord NameLabel_Records[2][LABEL_ROWS];   /* 8009EB20 [costume][character] */
extern u16 NameLabel_AnchorX[2];             /* 8009EBF8 */
extern u8 NameLabel_ClutRowByMode[];         /* 8009EBFC */
extern u8 g_PlayerCommandMode[2];            /* 8005FBBC */
extern u16 g_HudSprite1Clut;                 /* 80056010 (g_HudSprites[1].clut) */
extern u32 *g_OrderingTableTop;              /* 8006EE74 */
void SetSprt(void *p);                       /* 8004AECC */
void SetDrawTPage(void *p, int dfe, int dtd, int tpage);   /* 8004AF6C */

static void link_prim(u32 *ot, void *prim)
{
    u32 *p = (u32 *)prim;
    __asm__ volatile("" ::: "memory");
    *p = (*p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

void Hud_DrawNameLabel(int side_arg)
{
    u32 side = side_arg & 0xFF;
    u8 *actor = g_Actors[side * 2];
    u32 *mode = g_PrimNext;
    u8 *sp = (u8 *)(mode + 2);
    u8 chr = actor[4], costume = actor[6];
    NameLabelRecord *rec = &NameLabel_Records[costume][chr];
    HudTimSprite *tex;
    s16 x;
    g_PrimNext = (u32 *)(sp + 20);
    tex = &CharTexSlots[side][chr][rec->sprite];
    x = NameLabel_AnchorX[side] - rec->w * side;
    SetSprt(sp);
    sp[4] = sp[5] = sp[6] = 0x80;
    *(s16 *)(sp + 8) = x;
    *(s16 *)(sp + 10) = 0xC6;
    sp[12] = tex->u + rec->u;
    sp[13] = tex->v + rec->v;
    *(u16 *)(sp + 14) = g_HudSprite1Clut + (NameLabel_ClutRowByMode[g_PlayerCommandMode[side]] << 6);
    *(u16 *)(sp + 16) = rec->w;
    *(u16 *)(sp + 18) = rec->h;
    SetDrawTPage(mode, 1, 1, tex->tpage);
    link_prim(g_OrderingTableTop, sp);
    link_prim(g_OrderingTableTop, mode);
}
