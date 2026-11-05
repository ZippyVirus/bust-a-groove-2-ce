/*
 * select_extension.c -- the CE Select Extension (BUST2.BIN archive entry 40,
 * loaded to 0x80098000 by CE_Select_LoadRow40 in Character Select).
 *
 * MANUALLY MAINTAINED readable representation. Assembly source of intent:
 * ghidra/assembly/select_icons.s (layout filled in by tools/select_icons.py).
 * The CURRENT bytes differ from that source in one place: the loader's tail
 * jump was edited in Ghidra (800A209C: j 0x80092928 -> j 0x8002D9B4).
 * Checked against raw/linked and raw/studio 800A2000, 800A20A4, 800A211C,
 * 800A2400..800A2504 and the instructions (all short, fully read).
 *
 * Package layout (Confirmed from current bytes):
 *   80098000  DFS_ package, 2 children
 *   80098020    child 0: FRIDA name label TIM (4bpp, RECT at 0x8009802C)
 *   80098800    child 1: Frida portrait TIM (8bpp, CLUT 0x80098814, pixels 0x80098A20)
 *   800A2000  code (load, init wrapper, store fix-up)          352 bytes
 *   800A2400  14 relocation thunks                              280 bytes
 *   800A2800  Select_Grid_ObjectIDs   s16[7][4]  (on disc)
 *   800A2840  Select_Icon_UV          SelectIconUV[24] (on disc)
 *   800A2900  Select_PortraitSprites  TimSprite[24]  (ZERO on disc, filled at load)
 *   800A2E80  Select_PanelColors      SelectColor[24] (on disc)
 *   800A2F00  Select_NameLabels       SelectNameLabel[24] (on disc)
 *   800A3000  Select_Profiles         SelectProfile[24] (on disc)
 *   800A3200  Select_IconAtlasTim     4bpp TIM, 176x196 px, uploaded to VRAM (960,0)
 * Everything else in 0x80098000..0x800A7573 is zero padding.
 * Current table values: select_extension_tables.c (generated).
 */
#include "../bag2_select_externals.h"

extern TimSprite Retail_PortraitSprites[19];       /* Character Select 0x80096160 */
extern TimSprite Select_PortraitSprites[24];       /* 800A2900 */

/* ------------------------------------------------------------------------ */
/* 800A2000  CE_Select_LoadIconsAndDescriptors           Confirmed          */
/* ENABLED C (in place, 2026-11-04). NEW CE C reconstructing CE code (41
 * instructions, all read; the tail jump 800A209C is a Studio edit, adopted).
 * Entered by a tail call from CE_Select_LoadRow40. The records are copied
 * word by word, as the original loops do (no struct-copy helper exists).    */
int CE_Select_LoadIconsAndDescriptors(void)
{
    u32 *dst = (u32 *)Select_PortraitSprites;
    const u32 *src = (const u32 *)Retail_PortraitSprites;
    int i;

    /* 1) Upload the 24-icon atlas: RECT at 0x800A320C = (960,0,44,196). */
    LoadImage((s16 *)0x800A320C, (void *)0x800A3214);

    /* 2) Copy the 18 retail portrait records, already resolved by
     *    SelectAssets_Load, word by word (0xD8 words = 18 * 0x30 bytes). */
    for (i = 0; i < 18 * 12; i++)
        *dst++ = *src++;

    /* 3) Objects 18..23 start as complete copies of Heat's record (0x30 bytes
     *    = 12 words, copied six times). */
    for (i = 0; i < 6; i++) {
        int k;
        for (k = 0; k < 12; k++)
            *dst++ = ((const u32 *)Select_PortraitSprites)[k];
    }

    /* 4) Object 18 (Frida) points at the portrait inside this package. */
    Select_PortraitSprites[18].clut_data  = (void *)0x80098814;
    Select_PortraitSprites[18].pixel_data = (void *)0x80098A20;

    /* 5) CE (Ghidra edit 800A209C): j 0x8002D9B4 in the main executable:
     *    Archive_LoadEntry(43, 0x800A8000) (stage picker), then the port
     *    asset chain and SelectMusic_Start. The frame is popped in the delay slot. */
    return CE_LoadStagePickerThenMusic();
}

/* ------------------------------------------------------------------------ */
/* 800A20A4  CE_IconGrid_InitWrapper                     Confirmed          */
/* ENABLED C (in place, 2026-11-04). NEW CE C reconstructing CE code (30
 * instructions, all read). Called (jal at 8008F834) with IconGrid_Initialize's
 * 7 arguments: a0..a3 in registers and 3 more on the caller's stack, which
 * it re-pushes.                                                            */
int CE_IconGrid_InitWrapper(SelectIcon *icons, void *unused, SelectIconUV *uv,
                            u16 tpage, u16 clut, u8 shade, u8 cursor_bits)
{
    u32 *w;
    int i;

    /* Clear the whole CE icon group 0x80097000..0x800972AB (header + 24). */
    for (w = (u32 *)0x80097000; w != (u32 *)0x800972AC; w++)
        *w = 0;
    IconGrid_Initialize(icons, unused, uv, tpage, clut, shade, cursor_bits);
    /* Every icon samples the dedicated atlas page (tpage 15 = VRAM x 960). */
    for (i = 0; i < 24; i++)
        g_SelectIconGroup.icon[i].tpage = 15;
    return 1;
}

/* ------------------------------------------------------------------------ */
/* 800A211C  CE_Select_StoreFixup_Range                  Confirmed          */
/* Heat test positions (objects 19..23) store as Heat, costume 0.            */
void CE_Select_StoreFixup_Range(void)
{
    if ((u32)g_PlayerCharacter[0] >= 19) { g_PlayerCharacter[0] = 0; g_PlayerCostume[0] = 0; }
    if ((u32)g_PlayerCharacter[1] >= 19) { g_PlayerCharacter[1] = 0; g_PlayerCostume[1] = 0; }
    /* j 0x80096E00 (Character Select), itself 'j 0x8002DA6C' (Ghidra edit):
     * Frida_Select_PreserveCostume in the main executable, which jumps to
     * SelectState_BeginExit (80090B34). See ce_external_hooks.c. */
    Frida_Select_PreserveCostume();
}

/* ------------------------------------------------------------------------ */
/* 800A2400..800A2517  Relocation thunks                 Confirmed          */
/* Each replaces a retail 'addiu reg, reg, lo(table)' and the instruction
 * after it. The patched site jumps here; the thunk loads the CE table
 * address, replays the displaced instruction, and jumps back to site+8.
 * In C, a thunk is just "the retail code used a different table":
 *
 *  thunk     site      function                     reg  table (new)   replayed instruction
 *  800A2400  800922B8  IconGrid_Initialize          s1   800A2800 grid  sw   s0,0(sp)
 *  800A2414  8009235C  IconGrid_Initialize          t4   800A2800 grid  sll  t0,t1,1
 *  800A2428  8009260C  IconGrid_Initialize          t0   800A2800 grid  sll  v1,t2,3
 *  800A243C  8008F814  CharacterSelect_Init         a2   800A2840 UV    lui  v0,0x8009
 *  800A2450  80092114  Portrait_Upload              s0   800A2900 desc  sw   ra,0x1c(sp)
 *  800A2464  80092EC8  PlayerPanel_Draw             a0   800A2900 desc  addiu v1,zero,0x98
 *  800A2478  80094EC8  PlayerPanel_DrawChoosing     v1   800A2900 desc  sll  v0,a0,1
 *  800A248C  800950BC  PlayerPanel_DrawCommandMode  v0   800A2900 desc  sll  t0,s2,1
 *  800A24A0  800952C0  PlayerPanel_DrawDecided      v0   800A2900 desc  sll  a2,s1,1
 *  800A24B4  80092F44  PlayerPanel_Draw             v0   800A2E80 color sll  v1,a3,2
 *  800A24C8  80094F34  PlayerPanel_DrawChoosing     a3   800A2E80 color lb   v0,0x1a(s0)
 *  800A24DC  800951F8  PlayerPanel_DrawCommandMode  a0   800A2E80 color lb   v0,0x1a(s1)
 *  800A24F0  800932D8  NameLabel_Draw               v0   800A2F00 names sw   s2,0x48(sp)
 *  800A2504  80093DC0  Profile_FormatText           v0   800A3000 prof. sw   s0,0x10(sp)
 *
 * Retail tables these replace: grid 800960D0, UV 80096A30, portraits
 * 80096160, colours 80096118, names 80096B00, profiles 80096BC4. Every
 * reference to those six retail tables in draw/input code now goes through
 * a thunk, except PlayerPanel_Draw's backdrop size (0x80096170 + side*0x30).
 */
