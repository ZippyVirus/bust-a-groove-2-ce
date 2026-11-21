/* "1st Groove" under a 1st Groove character's name on the US VS screen. NEW CE code (2026-11-18).
 *
 * User request 2026-11-18: "Can you add the "1st Groove" under the characters name on the US vs screen, like it is on
 * the CSS?" The US VS screen (Scene_LoadStep 80033324, game type 2 with CE_VsPresentationMode 2) draws, on its first
 * two frames only (g_SceneDrawFrame 8008A2DC < 2: one frame per display buffer, then the image stays), each side's
 * portrait and its name sprite, the name centred at (112 | 400, 0xCC) from the TimTable records 8005638C (P1) and
 * 8005647C (P2): u +0xE, v +0xF, w +0x10, h +0x12, clut +0x14 (plus 0x40 per command mode), tpage +0x16.
 *
 * Vs_FirstGroove runs just before the names are built (tools/vs_first_groove.py: the call at 800334B8 goes through a
 * wrapper that calls CE_VsPresentationMode first). For a side whose character is a 1st Groove one (an id of 19 or more:
 * on the US screen only the 1st Groove ids reach it, tools/vs_presentation.py), it draws the select screen's 1st
 * Groove texture (tools/assets/select/first_groove.tim, 132x16 4bpp, still in VRAM at words (960,376) from the select
 * screen: texture page 31, u 0, v 120; runtime check notes/vs_first_groove_20261118) under the name with the name's own
 * palette (a sprite, as the names are), as select_variants.c label_draw does, and lifts the name so the label stays inside the visible lines. The
 * name's centre line is read by Scene_LoadStep from a halfword in each table's terminator record (+0x34 of the name
 * record: P1 800563C0, P2 800564B0; the terminator's bytes after its empty name are never read), which this function
 * writes for both sides every drawn frame (0xCC, the retail constant, for every other side).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 *volatile g_PrimNext;                       /* 80052E10: next free primitive word */
extern volatile u8 g_PackedPlayer[2];                   /* 8008A318, relinked: costume << 5 | id */
extern volatile u8 g_SceneDrawFrame;                    /* 8008A2DC, relinked */
extern volatile u8 g_PlayerCommandMode[2];              /* 8005FBBC, relinked */
extern u32 *volatile g_OrderingTable;                   /* 8006EE88, relinked: the drawn frame's OT */
extern u8 g_VsNameRecord[];                             /* 8005638C: P1's name record, P2's at + RECORD_STRIDE */

#define RECORD_STRIDE   0xF0
#define NAME_Y          0xCC     /* retail centre line of both names */
#define NAME_Y_SLOT     0x34     /* record + 0x34: the following terminator record's spare halfword */
#define FIRST_PORT_ID   19
#define LABEL_W         132
#define LABEL_H         16
#define LABEL_U         0
#define LABEL_V         120
#define LABEL_TPAGE     31
#define LABEL_GAP       LABEL_GAP_ROWS   /* from tools/vs_first_groove.py */
#define SAFE_BOTTOM     231      /* last visible line (DuckStation shows 8..231) */
#define OT_NAMES        0xFFE    /* the names' OT entry */
/* SetDrawTPage(p, 1, 1, LABEL_TPAGE) as the names' prims do: E1 | draw-to-display 0x400 | dither 0x200 | page */
#define TPAGE_CMD       (0xE1000000u | 0x400 | 0x200 | LABEL_TPAGE)

/* The label sprite: DR_TPAGE (2 words) then SPRT (5 words), linked at the head of the names' OT entry, so it is drawn
 * after the portraits (0xFFF) and after the names (inserted later into 0xFFE, so drawn first). */
void Vs_LabelSprite(u32 xy, u32 clut)
{
    u32 *p = g_PrimNext, *ot = g_OrderingTable + OT_NAMES;
    g_PrimNext = p + 7;
    p[1] = TPAGE_CMD;
    p[2] = 0x04000000 | (*ot & 0xFFFFFF);
    p[3] = 0x64808080;                              /* textured sprite, colour 0x80 (texel colour) */
    p[4] = xy;
    p[5] = clut << 16 | LABEL_V << 8 | LABEL_U;
    p[6] = LABEL_H << 16 | LABEL_W;
    p[0] = 0x01000000 | ((u32)(p + 2) & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

/* One side: the name's centre line, and the label under a 1st Groove name (a tail call, so no stack frame). */
void Vs_FirstGroove(int side)
{
    u8 *rec = g_VsNameRecord + side * RECORD_STRIDE;
    int h = *(u16 *)(rec + 0x12);
    int y = NAME_Y, top, over;

    if ((g_PackedPlayer[side] & 0x1F) < FIRST_PORT_ID) {
        *(u16 *)(rec + NAME_Y_SLOT) = y;
        return;
    }
    top = y - (h >> 1) + h + LABEL_GAP;
    over = top + LABEL_H - (SAFE_BOTTOM + 1);
    if (over > 0) {
        y -= over;
        top -= over;
    }
    *(u16 *)(rec + NAME_Y_SLOT) = y;
    Vs_LabelSprite((u32)top << 16 | ((side ? 400 : 112) - LABEL_W / 2),
                   (u16)(*(u16 *)(rec + 0x14) + g_PlayerCommandMode[side] * 0x40));
}

/* The call at 800334B8: CE_VsPresentationMode (800483AC) returns the mode in v0 and v1 (Scene_LoadStep tests v1).
 * Unless the screen is the name-only one (1), and only on the two drawn frames, both sides go through Vs_FirstGroove,
 * which writes each name's centre line (so the names keep the retail 0xCC on every other screen frame too: the
 * halfwords are only read on drawn frames). */
__asm__(
    "    .section .text.Vs_PresentationDraw,\"ax\",@progbits\n"
    "    .globl Vs_PresentationDraw\n"
    "    .set noreorder\n"
    "Vs_PresentationDraw:\n"
    "    addiu $sp, $sp, -24\n"
    "    sw $ra, 16($sp)\n"
    "    jal CE_VsPresentationMode\n"
    "    nop\n"
    "    sw $v0, 20($sp)\n"
    "    addiu $t0, $v0, -1\n"
    "    lui $t1, %hi(g_SceneDrawFrame)\n"
    "    lbu $t1, %lo(g_SceneDrawFrame)($t1)\n"
    "    beqz $t0, 1f\n"
    "    sltiu $t1, $t1, 2\n"
    "    beqz $t1, 1f\n"
    "    nop\n"
    "    jal Vs_FirstGroove\n"
    "    move $a0, $zero\n"
    "    jal Vs_FirstGroove\n"
    "    li $a0, 1\n"
    "1:  lw $v0, 20($sp)\n"
    "    lw $ra, 16($sp)\n"
    "    move $v1, $v0\n"
    "    jr $ra\n"
    "    addiu $sp, $sp, 24\n"
    "    .set reorder\n");
