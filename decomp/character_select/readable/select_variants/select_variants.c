/*
 * select_variants.c -- NEW CE CODE (not a decompilation): character-select variants.
 *
 * Each select icon is a family; L1/R1 cycle the highlighted family's variants (costumes and
 * game versions) from a data-driven registry (tools/select_variants.json -> registry.c, built by
 * tools/select_variants.py). Shows the current/total variant number at the portrait's top left and ALT at its top right
 * for the alt costume (beside the 1P stats card until 2026-11-21), a persistent L1/R1 hint while a family with several
 * variants is highlighted, and the shared
 * "1st Groove" label beneath the name of every BAG1 variant and over the stage-select preview of
 * every BAG1 stage. Both players are independent. Whether a label is drawn comes only from origin
 * metadata in the registry (variant `game`, stage `game`), never from character or stage ids.
 * NEW CE 2026-11-21: the RANDOM cell (object 23, RANDOM_OBJECT): a cycling portrait, the RANDOM name, and a rolled
 * dancer and variant (frame_body, random_pick). Functions marked EXT1/EXT2/EXT3 are linked into three more free pieces
 * of row 212 (tools/select_variants.py EXT_SECTIONS), as the package's own room ran out.
 *
 * Built by tools/select_variants.py into a package appended to the select extras row (archive
 * row 212, loaded to 800C7800 by Gaso_SelectSetup at every CharacterSelect_Init; the package
 * starts at VARIANT_PACKAGE_ADDR). Its .data/.bss are zero-initialised from the disc on every
 * load, so each visit to the select screen starts with variant 01 everywhere.
 *
 * Entered from two enabled C hooks (Studio):
 *   CE_Pool_SelectUpdate (select_pool.c): frame() after the native CharacterSelect_Update (and after
 *     CE_DebugSelect_Update in Debug Stage Select). Variants and labels run in the ordinary select
 *     mode (CE marker 0) and in Debug Stage Select (marker 2, 3 from its exit), where controller 1
 *     drives whichever player is choosing (CE_DebugSelect_Update routes it, then clears pad 2), so
 *     the CPU opponent can be any variant (2026-11-02); the pool editor (marker 4) gets nothing.
 *   NameLabel_Draw (select_panels.c): label() after every name, with the name's final position,
 *     scale, shade and CLUT, so the label follows the name in every state and animation.
 *
 * The original logic this relies on was decompiled from the current bytes (2026-11-01):
 *   CharacterCursor_Input / CE_SelectConfirmState (select_cursor.c), PlayerPanel_Draw and
 *   NameLabel_Draw (select_panels.c), SelectState_Choosing (select_flow.c), the commit identity
 *   chain (external/ce_external_hooks.c), Font_DrawText / Font_TextWidth
 *   (decomp/main_executable/readable/font_text.c), VSync / Archive_LoadEntry / Sfx_Play
 *   (decomp/main_executable/readable/archive_load.c).
 *
 * Main Executable globals moved by the final relink are reached through LINKED_* addresses that
 * the generator computes with relayout.linked(); this package is outside the relinked modules.
 */
#include "../bag2_select_types.h"
#include "select_variants.h"
#include "../select_soundtrack/select_soundtrack.h"   /* NEW CE 2026-11-18: SOUND OPTION > SOUNDTRACK (CE marker 5) */
/* NEW CE 2026-11-16: the variant's name is the package's name image (registry "name_image"), not the family's
 * rectangle in the label sheet (tools/select_variants.py FLAG_NAME_IMAGE). Defined here, not in select_variants.h,
 * whose hash belongs to the Studio C import receipt. */
#define VARIANT_NAME_IMAGE     0x08

/* ===== Editable controls =============================================== */
#define HINT_PALETTE     5       /* native blue hint font palette */
#define FONT             1       /* native stats font */
#define HINT_Y           219     /* lowered five pixels from214 */
#define HINT_SIZE        10      /* sixteenths: CHANGE VARIANT: L1/R1 at 10/16 of the stats font (3/4 until 2026-11-21,
                                    user: "shrink ... slightly so its not protruding into the characters portraits"; 11/16
                                    until 2026-11-22, user: "make sure that you shrunk the size ... slightly") */
/* The variant number (current/total) at a portrait's top left and ALT at its top right while its costume is the alt
 * costume (costume 1) (user, 2026-11-21: "on the top left of both portraits, add the alt slot indicator, and to the top
 * right of the portrait, add the alt indicator if the costume is classified as an alt"). Beside the 1P stats card
 * (below it / above it, odd variants) until then. */
#define MARK_INSET       6       /* from the portrait's left / right edge (the portrait is 152 wide) */
#define MARK_Y           10      /* from the portrait's top: the first lines shown are 8.. */
#define MARK_EDGE        14      /* ... and at least this far inside the screen's left and right edges: the overscan
                                    crop hides ~8 columns there (runtime 2026-11-21: "02/04" lost its 0 at inset 6) */
#define MARK_LEFT_EDGE   14      /* ... the left one (user 2026-11-22: "The 01/04 on the top left of the first character
                                    should be a couple of pixels to the left", then "needed to shift to the right, not the
                                    left": 12 for a build, then 16; 2026-11-23: "the positioning of 01/04 on the versus screen
                                    needs to be a couple of pixels to the left": 14) */
/* The portrait marks are the VERSUS screen's only (user 2026-11-23: "the positioning of this indicator, and the alt
 * indicator should only be the way it is on the multiplayer screen, not the single player screen"): every other select
 * (ONE PLAYER, PRACTICE, Dance View, the pool editor, SOUNDTRACK) has them beside its stats card again, as before
 * 2026-11-21: the number right-aligned STATS_INSET inside the card's right edge, COUNTER_GAP below the card, ALT
 * ALT_GAP above it, drawn only while Profile_Draw draws the card (the active side, the other cursor inactive). */
#define STATS_INSET      8       /* from the card's right edge (4 until 2026-11-05: "slightly to the left") */
#define COUNTER_GAP      4       /* below the stats frame */
#define ALT_GAP          12      /* above the stats frame */
/* NEW CE 2026-11-21 (user): the last free cell, object 23, is RANDOM in the ONE PLAYER and VERSUS selects
 * (CharacterSelect_LoadUnlocks unlocks it only there). Its portrait cycles through the dancers at the RANDOM stage's
 * pace (StageCursor_Input: a new stage every 4th frame); its name is RANDOM in the stage select's own lettering (the
 * stats font, palette 3: StagePanel_DrawName); the dancer and variant are rolled when the stage is chosen (VERSUS) or
 * when the choice is made (ONE PLAYER, which has no stage select). */
#define RANDOM_OBJECT    23
/* RANDOM's name: the Lettering Studio's Tengoku Mix lettering (tools/random_name_art.py, user 2026-11-22: "The Random
 * character name should be in the Tengoku Mix font, generated from the project site"; the stage select's RANDOM
 * lettering, stats font palette 3, until then), 176 x 34 4-bit in texture page 31 at v 164, uploaded by the
 * SOUNDTRACK preloader in the ONE PLAYER and VERSUS selects, drawn with the name sheets' CLUT and command-mode row. */
#define RANDOM_NAME_W    176
#define RANDOM_NAME_H    34
#define RANDOM_NAME_V    164
#define RANDOM_PACE      3       /* g_SelectFrameCounter & RANDOM_PACE == RANDOM_PACE: every 4th frame */
/* RANDOM's panel: one colour, the select's own blue (PanelBackground_Draw's lower band 60 B8 E8, the colour behind the
 * waiting P2), set as Select_PanelColors[23] whenever the screen changes (upload_assets). Until 2026-11-22 the panel took
 * each shown dancer's colour, a full-panel colour flash every 4th frame (user: "Pick a single color for the background of
 * random to avoid potential seizures"). {r, g, b, 0} as one word. */
#define RANDOM_PANEL     0x00E8B860u
#define LABEL_GAP        1       /* pixels between the name box and the 1st Groove label */
#define LABEL_RAISE      7       /* ... minus the name box's empty bottom rows: the label sits right
                                    under the lettering (user requests 2026-11-02: "much higher" from
                                    0, then "slightly lower" from 10) */
#define STAGE_INSET_X    5       /* stage label: ink inset from the preview's right edge */
#define STAGE_INSET_Y    3       /* ... and from its bottom edge (the reference picture's lower right) */
#define SAFE_BOTTOM      231     /* last picture line inside the overscan-safe area (shown 8..231) */
#define SFX_SWITCH       0x200   /* the cursor-move sound */
#define SFX_POOL_ADD     0x201
#define SFX_POOL_REMOVE  0x200
#define POOL_DIM         0x30    /* icon brightness outside the pool (0x80 = normal) */
#define POOL_PORT_BIT    23      /* select_pool.c POOL_PORT: pool entry k has pool bit 23 + k (24 + k until 2026-11-25,
                                  * when the pool grew to 9 entries for Columbo (1G); Heat 23, Strike 24, ...) */
#define POOL_ENTRY_COUNT 9       /* select_pool.c POOL_ENTRY_MAX */
#define POOL_PORTS       (0x1FFu << POOL_PORT_BIT)
#define SELECT_OBJECTS   ((volatile u8 *)LINKED_SELECT_OBJECTS)
#define POOL_ENTRIES     ((const u8 *)LINKED_POOL_ENTRIES)     /* {object, route}[9], tools/port_registry.py */
/* ===== End of editable controls ======================================== */

/* 1st Groove texture (tools/assets/select/first_groove.tim, Lettering Studio First Groove preset):
 * 132x16, 4bpp, no CLUT (resident name palette), uploaded to VRAM words (960,376) =
 * texture page 31 (960,256) at u 0, v 120: free rows below Gas-O's name (runtime VRAM check). */
#define LABEL_W          132
#define LABEL_H          16
#define LABEL_TPAGE      31
#define LABEL_U          0
#define LABEL_V          120
#define LABEL_INK_RIGHT  109     /* first column right of the label's ink (Studio export, 1st Groove) */
/* Name image (NEW CE 2026-11-16, user report "Robo Z's first game nameplate gets cut off in between Robo Z and
 * 1st Groove"): ROBO-Z alone, generated by tools/select_variants.py name_image_robo_z() from BAG2's own ROBO-Z GOLD
 * label (GOLD removed, ROBO-Z's outline completed where the two lines' outlines merged). 164x28 4bpp, the name
 * sheet's palette, texels at NAME_IMAGE_PIXELS_ADDR in the select extras row, uploaded to VRAM words (960,392) =
 * texture page 31 at u 0, v 136: free rows below the 1st Groove label (runtime VRAM check, 1P and VS select). */
#define NAME_IMAGE_W     164
#define NAME_IMAGE_H     28
#define NAME_IMAGE_V     136
#define ONE_PLAYER_MODE  (*(volatile u8 *)0x8002ED4A)   /* NEW CE 2026-11-27: the title MODE box (title_menu.c) */
#define PAD_L1           0x0004
#define PAD_R1           0x0008
#define PAD_POOL_KEEP    (~(0x0040 | 0x0020 | 0x0100 | 0x0800))   /* not Cross, Circle, Select, Start */
#define PAD_TRIANGLE_    0x0010
#define ACTIVE_SIDE      RAM(s8, LINKED_ACTIVE_SIDE)
#define ICON_GROUP       ((SelectIconGroup *)0x80097000)

#define RAM(type, addr)  (*(volatile type *)(addr))
#define SCREEN           (*(SelectScreenState *)0x80096CBC)
#define CURSORS          ((SelectCursor *)0x80096EFC)
#define PORTRAITS        ((TimSprite *)0x800A2900)
#define NAME_LABELS      ((const SelectNameLabel *)0x800A2F00)
#define LABEL_SHEETS     ((const TimSprite *)0x80096760)
#define PAD_PRESSED(s)   RAM(u16, LINKED_PAD + 2 + (s) * 8)
#define PLAYER_CHAR(s)   RAM(s32, LINKED_PLAYER_CHARACTER + (s) * 4)
#define PLAYER_COSTUME(s) RAM(u8, LINKED_PLAYER_COSTUME + (s))
#define ORDERING_TABLE   RAM(u32 *, LINKED_ORDERING_TABLE)
#define GAME_TYPE        RAM(s16, LINKED_GAME_TYPE)
#define CHALLENGER       RAM(u8, LINKED_CHALLENGER)
#define CE_MARKER        RAM(u8, LINKED_CE_MARKER)   /* 0 select, 1 ending viewer, 2 Debug Stage Select, 4 pool editor */
#define SIN_TABLE        ((const s16 *)LINKED_SIN_TABLE)
#define STAGE_PANEL      ((const SelectMotion *)0x80096F74)   /* g_PanelSlot[2] */
#define STAGE_PREVIEW    ((const TimSprite *)0x800964F0)      /* StagePreviewSprites[0]: the panel's slot */
#define STAGE_RING       ((const s8 *)0x800960F8)             /* StageRing_StageIds[ring slot] */
#define STAGE_IDS        32
#define PANEL_COLORS     ((u32 *)0x800A2E80)                  /* Select_PanelColors, {r, g, b, 0} per object */
#define FRAME_COUNTER    RAM(s32, 0x80096F80)                 /* g_SelectFrameCounter */

int  rand(void);                                              /* exe 8004B5DC */
int  Profile_FormatText(s8 object);                           /* Character Select 80093D90 */
int  LoadImage(const s16 *rect, const void *data);
int  LoadImage2(const s16 *rect, const void *data);
int  Font_DrawText(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int semi, s16 font, const char *text);
int  Font_TextWidth(const char *text, int font);
void Sfx_Play(int id, int a, int b, int c);
int  VSync(int mode);
int  PolyFT4_DrawRect(u8 r, u8 g, u8 b, s16 x0, s16 y0, s16 x1, s16 y1, u8 u, u8 v, u16 clut,
                      u8 tw, u8 th, u16 tpage, int semi, u32 *ot);

extern const SelectFamily variant_families[24];      /* registry.c (generated) */
extern const SelectVariant variant_table[];
/* The 1st Groove texels (LABEL_W / 2 * LABEL_H bytes) sit in the select extras row at FIRST_GROOVE_PIXELS_ADDR
 * (tools/select_variants.py attach; moved out of the package 2026-11-15 to make room for the name crops). */
#define first_groove_pixels ((const u8 *)FIRST_GROOVE_PIXELS_ADDR)
#define name_image_pixels   ((const u8 *)NAME_IMAGE_PIXELS_ADDR)
extern const u8 stage_flags[STAGE_IDS];              /* registry.c: VARIANT_FIRST_GROOVE per stage id */
extern const unsigned int stage_previews[STAGE_IDS]; /* registry.c: added stages' preview TIM addresses */

typedef struct VariantState {
    u8  screen_state;          /* g_SelectScreen.state seen last frame (0xFF before the first) */
    u8  applied;               /* explicit identities stored for this exit */
    u8  family[2];             /* object the side's variant belongs to (0xFF: none yet) */
    u8  variant[2];            /* index into the family's variants */
    u8  cursor_state[2];       /* cursor state seen last frame */
    u8  shown[2];              /* portrait key believed to be in the side's VRAM slot */
    u8  confirmed[2];          /* the side confirmed this family/variant itself */
    u32 switched[2];           /* VSync(-1) at the last L1/R1 (0: none since the family changed) */
    s8  stage_timer;           /* stage cursor anim_timer seen last frame (stage label shake) */
    u8  random_shown[2];       /* NEW CE 2026-11-21: the dancer the RANDOM cell's portrait shows */
    u8  rolled;                /* NEW CE 2026-11-21: bit per side rolled at the VERSUS exit (the mirror rule after) */
} VariantState;
/* NEW CE 2026-11-23 (user: "the previous selected character in versus mode should persist when going back into the
 * versus screen"): [0] P1's and [1] P2's last VERSUS cell + 1 (0: none yet), in the save tail (tools/soundtrack_songs.py
 * VS_LAST_AT; with the tail it is on the card whenever the card is saved). Kept and put back by Versus_Update
 * (select_soundtrack/versus_players.c); here only P2's join reads it (versus_ui). [2]: each side's last command
 * difficulty (CommandMode_Input's command_mode 0..2, bits 2 * side; user 2026-11-23: "have the command difficulty persist
 * like the cpu difficulty does"), every select with a command box (command_keep). */
#define VS_LAST          ((u8 *)VS_LAST_ADDR)

/* VARIANT_SWAP_RB fixture CLUT and the empty portrait's CLUT: 512 bytes in the select extras row's gap after Heat
 * (BAG1)'s stage preview (tools/select_soundtrack.py PORTRAIT_CLUT), moved out of the package's .bss on 2026-11-18 to
 * give it room for the SOUNDTRACK screen's hooks; since 2026-11-21 in RAM outside the row (800C4400), where its old
 * place holds section ext1. */
#define EXT1 __attribute__((noinline, section(".text.ext1")))   /* tools/select_variants.py EXT_SECTIONS */
#define EXT2 __attribute__((noinline, section(".text.ext2")))
#define EXT3 __attribute__((noinline, section(".text.ext3")))
#define EXT4 __attribute__((noinline, section(".text.ext4")))   /* NEW CE 2026-11-25: the SOUNDTRACK package's spare tail */
#define EXT5 __attribute__((noinline, section(".text.ext5")))   /* NEW CE 2026-11-25: the tail of SOUNDTRACK gap b */
/* GCC 12 at -Os threads branchy code into copies of its paths; without that (and its helpers) the frame code is about
 * 130 bytes smaller, the room the 2026-11-23 additions needed (VS_COMPACT below adds noinline as well). */
#define SV_COMPACT __attribute__((optimize("Os", "no-thread-jumps", "no-tree-dominator-opts", "no-tree-vrp", "no-shrink-wrap")))
#define PORTRAIT_CLUT          ((u16 *)PORTRAIT_CLUT_ADDR)

/* The side's command box opens on its last difficulty (open), and the one shown is kept while it is open. The native
 * code starts a box at the cursor's command_mode, which every Triangle back-step clears to 0. */
static SV_COMPACT void command_keep(SelectCursor *c, int side, int open)
{
    int shift = side * 2;
    if (open)
        c->command_mode = (s8)(VS_LAST[2] >> shift & 3);
    else
        VS_LAST[2] = (u8)((VS_LAST[2] & ~(3 << shift)) | c->command_mode << shift);
}

static VariantState st = { 0xFF, 0, { 0xFF, 0xFF } };

static const s16 label_rect[4] = { 960, 376, LABEL_W / 4, LABEL_H };
static const s16 name_image_rect[4] = { 960, 256 + NAME_IMAGE_V, NAME_IMAGE_W / 4, NAME_IMAGE_H };

static EXT5 const SelectVariant *current(int side, int object)   /* ext5 since 2026-11-25 (room for pool_icons) */
{
    const SelectFamily *f = &variant_families[object];
    int v = st.family[side] == object ? st.variant[side] : 0;
    return f->count ? &variant_table[f->first + v] : 0;
}

/* Name crops (NEW CE, 2026-11-15, user request "For Robo-Z's first groove character on the css, ensure that 'Gold'
 * is removed"): a variant may show only the top rows / left columns of its family's name rectangle (registry
 * "name_rows" / "name_width": Robo-Z (1G) keeps the ROBO-Z line of BAG2's two-line ROBO-Z GOLD art). NameLabel_Draw
 * (Studio C) reads the family's rectangle from Select_NameLabels; the package sets the rectangle for the side about to
 * be drawn and puts the retail one back afterwards: frame() (after the native draws) prepares side 0 for the next
 * frame, label() after side 0's name prepares side 1, label() after side 1's restores. The table is reloaded with the
 * select extension at every CharacterSelect_Init, as this package is. */
extern const unsigned char variant_name_crop[][2];    /* registry.c: {rows, width}, 0 = the family's own */
/* 2026-11-27: in .ext1 (zero on the disc, row 212 is reloaded at every select), not .bss: the package's room. */
static SelectNameLabel crop_saved __attribute__((section(".text.ext1.crop_saved")));
static u8 crop_object = 0xFF;

static void name_crop(int side)
{
    SelectNameLabel *labels = (SelectNameLabel *)NAME_LABELS;
    const SelectVariant *v;
    int object, k;
    if (crop_object != 0xFF) {
        labels[crop_object] = crop_saved;
        crop_object = 0xFF;
    }
    if ((unsigned)side > 1)
        return;
    object = st.family[side];
    if ((unsigned)object >= 24 || !(v = current(side, object)))
        return;
    k = v - variant_table;
    if (!variant_name_crop[k][0])
        return;
    crop_saved = labels[object];
    crop_object = (u8)object;
    labels[object].h = variant_name_crop[k][0];
    if (variant_name_crop[k][1])
        labels[object].w = variant_name_crop[k][1];
    if (v->flags & VARIANT_NAME_IMAGE)
        labels[object].w = 0;        /* NameLabel_Draw draws nothing and passes the centre; label() draws the image */
}

/* NEW CE: Gas-O's supplied portrait TIM (152x240 8bpp) in row 212 (tools/select_variants.py GASO_PORTRAIT). 2026-11-03. */
#define GASO_PORTRAIT          0x800DD000u
#define GASO_PORTRAIT_RECORD   21

/* Portrait key: record, plus 0x80 for the red/blue fixture CLUT. */
static EXT2 int portrait_key(int object, const SelectVariant *v)
{
    if (!v)
        return object;
    if (v->portrait < 0)
        return 0x40;                 /* explicit empty portrait, distinct from the 0xFF cache sentinel */
    /* Bit 0x20: the record's image is replaced by supplied art, so the key must differ from the
     * [object] key the native cursor move leaves in st.shown, or the native image stays up. */
    return (v->portrait == 0 || v->portrait == GASO_PORTRAIT_RECORD ? 0x20 | v->portrait : (u8)v->portrait)
           | (v->flags & VARIANT_SWAP_RB ? 0x80 : 0);
}

/* Heat's supplied art (tools/select_variants.py heat_portrait) is 152x227, bottom-aligned in the 152x240 slot: its top
 * HEAT_BLANK rows are index 0 (transparent). Since 2026-11-21 only the first of them is in the row; the RAM of the
 * others holds section ext3 (tools/select_variants.py EXT_SECTIONS), and the upload sends that one zero row
 * HEAT_BLANK times. */
#define HEAT_PORTRAIT_TIM      0x800D0000u
#define HEAT_BLANK             13

/* Portrait_Upload (80092100) with the variant's image. */
static EXT1 void upload_portrait(int side, int key)
{
    TimSprite *slot = &PORTRAITS[side], *img = &PORTRAITS[key & 0x1F];
    const void *clut = img->clut_data;
    const u8 *pixels = img->pixel_data;
    s16 rect[4];
    int i, skip = 0;

    /* NEW CE asset: both Heat versions share the supplied art. The row is
     * loaded before the native update; never alter the retail archive or descriptor. */
    if ((key & 0x1F) == 0) {
        clut = (const void *)(HEAT_PORTRAIT_TIM + 0x14);
        pixels = (const u8 *)(HEAT_PORTRAIT_TIM + 0x220);
        skip = HEAT_BLANK;
    }
    /* NEW CE asset: Gas-O's supplied art replaces his record's inherited image the same way. */
    if ((key & 0x1F) == GASO_PORTRAIT_RECORD) {
        clut = (const void *)(GASO_PORTRAIT + 0x14);
        pixels = (const u8 *)(GASO_PORTRAIT + 0x220);
    }

    slot->w = 152;
    slot->h = 240;
    slot->pixel_rect[2] = 76;
    slot->pixel_rect[3] = 240;
    rect[0] = slot->pixel_rect[0];
    rect[1] = slot->pixel_rect[1];
    rect[2] = 76;
    rect[3] = 1;
    for (i = 0; i < skip; i++, rect[1]++)
        LoadImage(rect, pixels);      /* Heat: the blank top rows, all from its first (LoadImage queues the rect) */
    rect[3] = 240 - skip;
    LoadImage(rect, pixels + skip * 152);
    if (key & 0x40) {
        for (i = 0; i < 256; i++)
            PORTRAIT_CLUT[i] = 0;     /* every index transparent, including the prior portrait */
        clut = PORTRAIT_CLUT;
    } else if (key & 0x80) {
        const u16 *src = clut;
        for (i = 0; i < 256; i++) {
            u16 c = src[i];
            PORTRAIT_CLUT[i] = (c & 0x83E0) | (c >> 10 & 31) | (c & 31) << 10;
        }
        clut = PORTRAIT_CLUT;
    }
    LoadImage2(slot->clut_rect, clut);
    st.shown[side] = (u8)key;
}

/* Re-upload the 1st Groove label after screen-state changes in case another
 * upload reused its rows. Stats labels use the native font palette directly. */
static void upload_assets(void)
{
    LoadImage(label_rect, first_groove_pixels);
    LoadImage(name_image_rect, name_image_pixels);
    PANEL_COLORS[RANDOM_OBJECT] = RANDOM_PANEL;          /* NEW CE 2026-11-22: RANDOM's one panel colour */
}

/* NEW CE: stats-font caption with dedicated colon/slash glyphs from
 * tools/select_caption.py. No global font-table changes or borrowed font0 art.
 * Drawn at quarters scale (3 = the caption's 3/4, 4 = full stats size) with the
 * verified native quad helper (80095830). The glyphs sit at sheet (128,160)/
 * (136,160): the resident font is never reloaded, and gameplay rows 8/246 upload
 * over its top-left, which erased the first (0,0)/(8,0) placement after any
 * match. The right UV edge u+8 must stay below 256 (8-bit wrap). */
typedef struct CaptionGlyph { u8 u,v,width; } CaptionGlyph;
static const CaptionGlyph caption_punctuation[2]={{128,160,8},{136,160,8}};
static const CaptionGlyph *caption_glyph(int c,const u8 *table)
{
    if(c==':')return &caption_punctuation[0];
    if(c=='/')return &caption_punctuation[1];
    return (const CaptionGlyph *)(table+4+(c-32)*3);
}
/* x: the text's left (align 0), centre (1) or right end (2); size in sixteenths of the stats font (16 = its own size;
 * quarters until 2026-11-21, when the variant hint went to 11/16 and RANDOM's name needed 2x). */
static EXT3 void draw_small_text(const char *caption,int x,int align,int y,int palette,int size)
{
    const char *text;
    const u8 *table=(*(const u8 * volatile *)(LINKED_FONT_TABLES+FONT*4));
    const TimSprite *sheet=(const TimSprite *)LINKED_FONT_SHEETS;
    int width=0,advance=0,left;
    for(text=caption;*text;text++)
        width+=*text==' '?9:caption_glyph(*text,table)->width;
    left=x-width*size*align/32;
    for(text=caption;*text;text++) {
        const CaptionGlyph *g;
        if(*text==' ') {advance+=9;continue;}
        g=caption_glyph(*text,table);
        PolyFT4_DrawRect(0x80,0x80,0x80,left+advance*size/16,y,
            left+(advance+g->width)*size/16,y+table[2]*size/16,
            sheet->u+g->u,sheet->v+g->v,sheet->clut+palette*0x40,
            g->width,table[2],sheet->tpage,0,(*(u32 * volatile *)LINKED_FONT_OT_TOP));
        advance+=g->width;
    }
}
/* VERSUS: the variant number at the portrait's top left, ALT at its top right for the alt costume (2026-11-21, user; see
 * MARK_INSET); the other selects: beside the stats card (STATS_INSET, 2026-11-23). Full stats-text size in the CHANGE VARIANT caption's blue (user, 2026-11-05). The portrait is the side's
 * panel slot (PlayerPanel_Draw draws it at panel x, y), so the marks follow its slides. */
static EXT3 void draw_marks(int side,const SelectVariant *v,int number,int total)
{
    const SelectMotion *p=CURSORS[side].panel;
    int left=p->x+MARK_INSET,right=p->x+152-MARK_INSET,y=p->y+MARK_Y,alt_y=y,align=0;
    char text[6];
    if (v && (v->flags & VARIANT_TEMP_PORTRAIT))
        Font_DrawText(0x80, 0x80, 0x80, side ? 512 - 8 - Font_TextWidth("TEMP ART", FONT) : 8, 150,
                      HINT_PALETTE + 1, 0, FONT, "TEMP ART");
    text[0]='0'+number/10; text[1]='0'+number%10; text[2]='/';
    text[3]='0'+total/10; text[4]='0'+total%10; text[5]=0;
    if(GAME_TYPE!=2) {                   /* beside the stats card (see STATS_INSET), while Profile_Draw draws it */
        const TimSprite *card=(const TimSprite *)0x80096970;   /* SelectUiSprites[7] */
        if(side!=ACTIVE_SIDE || CURSORS[side^1].state!=CURSOR_INACTIVE)return;
        left=right=0xA3+card->w+side*(0xBC-card->w)-STATS_INSET;
        y=0x4B+card->h+COUNTER_GAP;
        alt_y=0x4B-ALT_GAP;
        align=2;
    } else {
        if(left<MARK_LEFT_EDGE)left=MARK_LEFT_EDGE;
        if(right>512-MARK_EDGE)right=512-MARK_EDGE;
    }
    draw_small_text(text,left,align,y,HINT_PALETTE,16);
    if(v && (v->costume&1))draw_small_text("ALT",right,2,alt_y,HINT_PALETTE,16);
}

/* NEW CE 2026-11-21: RANDOM (RANDOM_OBJECT). A dancer among the selectable ones (never RANDOM, nor `avoid`) and one of
 * its variants; for the cycling portrait (`shown`) only variants that have a portrait (Hamm and Pinky have none). */
static EXT3 const SelectVariant *random_pick(int *object, int avoid, int shown)
{
    const SelectFamily *f;
    const SelectVariant *v;
    int o;
    do {
        o = rand() % RANDOM_OBJECT;
        f = &variant_families[o];
        v = f->count ? &variant_table[f->first + rand() % f->count] : 0;
    } while (!v || !(SCREEN.selectable_mask >> o & 1) || o == avoid || (shown && v->portrait < 0));
    *object = o;
    return v;
}

/* The character id the native commit chain stores for select object o (select_cursor.c select_commit_identity:
 * Burger Dog 22 and Hamm 19 -> 20, Gas-O 21 -> 22, Pinky 20 -> 21, Frida 18 -> 19); identity variants are applied
 * after it by apply_identities. */
static EXT3 int commit_id(int o)
{
    return o == 22 || o == 19 ? 20 : o == 21 ? 22 : o == 20 ? 21 : o == 18 ? 19 : o;
}

/* Explicit identities (separate BAG1 ports): after the native commit chain has stored and fixed
 * up both sides, a confirmed variant with identity >= 0 replaces the stored id. The native mirror
 * rule compares select objects, so two variants of one family (BAG2 Heat and BAG1 Heat) would have
 * one costume flipped although they are different characters (2026-11-02): when an identity was
 * applied on either side, both sides of that family get the costume their variant chose, and only
 * two equal final (id, costume) pairs flip the later player's costume, as the native rule does.
 * Dance View (game type 4) has no route for added character ids (L1/R1 skip identity variants there):
 * a family whose shown variant has its own identity commits through the native chain instead
 * (2026-11-05: Burger Dog's cell, whose variants are all the roster port, stays Hamm there as before). */
static void apply_identities(void)
{
    const SelectVariant *v[2];
    int side, own = 0, same;

    for (side = 0; side < 2; side++) {
        const SelectCursor *c = &CURSORS[side];
        v[side] = st.confirmed[side] && (u8)c->index < 24 ? current(side, c->index) : 0;
        if (v[side] && v[side]->identity >= 0)
            own |= 1 << side;
        if (st.confirmed[side] && (u8)c->index < 24)
            SELECT_OBJECTS[side] = c->index;   /* where CharacterSelect_LoadUnlocks reopens the cursor */
    }
    if (!own || GAME_TYPE == 4)
        return;
    same = CURSORS[0].index == CURSORS[1].index && v[0] && v[1];
    for (side = 0; side < 2; side++) {
        if (own >> side & 1)
            PLAYER_CHAR(side) = v[side]->identity;
        if ((own >> side & 1) || same)
            PLAYER_COSTUME(side) = v[side]->costume;
    }
    if (same && PLAYER_CHAR(0) == PLAYER_CHAR(1) && PLAYER_COSTUME(0) == PLAYER_COSTUME(1))
        PLAYER_COSTUME(SCREEN.decide_time[1] >= SCREEN.decide_time[0]) ^= 1;
}

/* "1st Groove" over the stage-select preview of a BAG1 stage (stage_flags, from the registry's
 * stage origins). Drawn whenever the native code draws the stage name with its preview:
 * SelectState_StageSelect (state 3) and the VS exit fade (SelectState_ExitFade with game type 2
 * and no challenger), at the preview's own position, including StagePanel_DrawPreview's 8-frame
 * shake after a decision (its anim_timer has already advanced this frame). RANDOM previews a
 * random stage under a RANDOM name: the label follows the ring slot's own stage only, so it never
 * shows there (StageRing_StageIds[slot] differs from the previewed id, or is a BAG2 stage). Same
 * texture and name palette as the character label; ordering slot 0x50 is in front of the preview
 * (0xF0) and with the names. */
static void stage_label(void)
{
    const SelectScreenState *s = &SCREEN;
    const SelectCursor *c = &CURSORS[2];
    const TimSprite *img = STAGE_PREVIEW;
    int id = c->stage_id, x = STAGE_PANEL->x, y = STAGE_PANEL->y, k;

    if (s->state != SELECT_STATE_STAGE_SELECT
            && !(s->state == SELECT_STATE_EXIT_FADE && GAME_TYPE == 2 && !CHALLENGER))
        return;
    k = c->anim_timer;
    if (k != st.stage_timer && (u8)(k - 1) < 8) {     /* advanced this frame: the preview shook */
        st.stage_timer = (s8)k;
        k = (k - 1) & 7;
        y += SIN_TABLE[k * 0x200 + 0x400] >> 10;
        x += SIN_TABLE[k * 0x200] >> 10;
    } else {
        st.stage_timer = (s8)k;
    }
    if ((unsigned)id >= STAGE_IDS || STAGE_RING[(u8)c->index] != id || !(stage_flags[id] & VARIANT_FIRST_GROOVE))
        return;
    x += img->w - STAGE_INSET_X - LABEL_INK_RIGHT;
    y += img->h - STAGE_INSET_Y - LABEL_H;
    PolyFT4_DrawRect(0x80, 0x80, 0x80, x, y, x + LABEL_W, y + LABEL_H, LABEL_U, LABEL_V,
                     LABEL_SHEETS[(int)NAME_LABELS[0].sheet].clut, LABEL_W, LABEL_H, LABEL_TPAGE, 0,
                     (u32 *)((u8 *)ORDERING_TABLE + 0x50));
}

/* The pool editor offers one entry per identity (Heat, Strike: the BAG2 self and the 1st Groove self), not
 * every costume: a variant counts only if the one before it has another identity. */
static int pool_entry(const SelectFamily *f, int i)
{
    return i == 0 || variant_table[f->first + i].identity != variant_table[f->first + i - 1].identity;
}

/* An L1/R1 entry of the pool editor: a pool entry. (2026-11-18 to 2026-11-19 also the SOUNDTRACK character screen's
 * entries with songs, and panel_open() hid the hints under its song card; SOUNDTRACK is on the stage select since
 * 2026-11-19, so both went, for the room the VERSUS song list needed.) */
static __attribute__((noinline)) int entry_ok(const SelectFamily *f, int object, int i)
{
    return pool_entry(f, i);
}

static __attribute__((noinline)) int pool_entries(const SelectFamily *f, int object, int upto)
{
    int i, n = 0;
    for (i = 0; i <= upto; i++)
        n += entry_ok(f, object, i);
    return n;
}

/* The pool entry of an identity (its route value), or -1. */
static __attribute__((noinline)) int pool_entry_of(int identity)
{
    int k;
    for (k = 0; k < POOL_ENTRY_COUNT; k++)
        if (POOL_ENTRIES[k * 2 + 1] == identity)
            return k;
    return -1;
}

/* The pool bit of the entry the side shows. */
static EXT1 u32 pool_bit(int side, int object)     /* ext3 since 2026-11-22 (room) */
{
    const SelectVariant *v = current(side, object);
    int k = v && v->identity >= 0 ? pool_entry_of(v->identity) : -1;
    return 1u << (k >= 0 ? POOL_PORT_BIT + k : object);
}

/* NEW CE 2026-11-17 (user request): Robo-Z's entries, Gold (object 11) and his 1st Groove self, are the
 * final fight's candidates only (select_pool.c rivals_refill); the pool keeps at least one of them. */
#define OBJ_ROBO_Z       11
static EXT4 u32 robo_bits(void)      /* ext4 since 2026-11-25 (room for pool_icons) */
{
    const SelectFamily *f = &variant_families[OBJ_ROBO_Z];
    u32 m = 1u << OBJ_ROBO_Z;
    int i, k;
    for (i = 0; i < f->count; i++)
        if (variant_table[f->first + i].identity >= 0
                && (k = pool_entry_of(variant_table[f->first + i].identity)) >= 0)
            m |= 1u << (POOL_PORT_BIT + k);
    return m;
}

/* The pool editor, before the native update (moved here from select_pool.c, 2026-11-02, to share
 * the variant state). X or Circle adds or removes the entry under the cursor; Triangle leaves only
 * while the pool is not empty. Unfocused families show whether any entry is enabled;
 * the focused icon, portrait and name all follow the particular entry shown. Robo-Z's entries do not count
 * towards "not empty": they fill only the final fight (2026-11-17). */
/* VERSUS without a second controller (NEW CE 2026-11-19, user): CE_DebugSelect_Update (decomp/character_select/readable/
 * character_select/versus_cpu.c, compiled C in the retired Debug Stage Select's slot 800A8C00) routes the pads and
 * locks P2 as the CPU; called first on every select, before CharacterSelect_Update. */
#define VERSUS_CPU_UPDATE ((void (*)(void))0x800A8C00u)

/* NEW CE 2026-11-22 (user, two requests): "Ensure that even when a second controller [is in], the second player appears
 * as a cpu on the 2 player css until a input from the second player is detected. The second cursor and portrait
 * shouldn't appear until either the first players character is selected (cpu), or the second controller input is
 * detected (human player). When either of these happens, the second portrait grows to show comets color and portrait.
 * The default background color (when the second player is [not there]) should be the default blue (that's behind the
 * CSS). When the 2nd controller input is confirmed in the game, the standard confirm sound that is already in the sound
 * bank should be emitted. [...] After choosing a cpus difficulty (Easy, Normal, or Mix), another box appears (in the
 * same style) titled "CPU LEVEL" (ensure the sizing works). By default, the cursor is selected on 30. But the options
 * range from 10-90. The selected cpu level should override the debug menu's cpu level choice." and "Square should be the
 * button to revert the player character back to a CPU, even for player 1. [...]"
 * Who plays each side is decided by VERSUS_CPU_UPDATE (versus_cpu.c -> Versus_Update, select_soundtrack/
 * versus_players.c, whose header has the rules and VERSUS_CPU[0]'s states); this is the screen's side of it, every
 * VERSUS frame before CharacterSelect_Update:
 *   - P2 waiting: its cursor is inactive, so SelectState_Choosing neither draws its panel nor marks its icon, and its
 *     anim_timer 0 keeps CharacterSelect_TryCommit from committing P1 alone; P2's panel slot sits at the screen's right
 *     edge, so PanelBackground_Draw's blue bands (the middle column's) reach it;
 *   - joining: P2 starts on Comet; its portrait and Comet's panel colour grow from the panel's centre over VS_GROW
 *     frames (Soundtrack_VersusDraw), then the cursor is choosing with the native wipe-in (anim_timer 0);
 *   - a side taken by its player, or handed to the CPU with Square, plays the confirm sound 0x201
 *     (CharacterCursor_Input's);
 *   - Cross on the CPU's command box (its difficulty) opens the CPU LEVEL box in its place (Soundtrack_VersusDraw) and
 *     hides the native box (its sprite record's height 0, put back whenever the CPU LEVEL box is closed); the cursor
 *     stays in command mode, so TryCommit waits. Up/Down move the level (10..90, held: every VS_REPEAT frames), Cross
 *     decides (Versus_Update then sets the level as that side's override, over any DEBUG level), Triangle reopens the
 *     command box. The level is the CPU cursor's byte +1D (stage_id, which only the stage cursor uses), 30 at first;
 *   - the tags: Soundtrack_VersusDraw greys the CPU side's and writes CPU into its grid tag. */
#define VS_STATE          RAM(u8, LINKED_VERSUS_CPU)                  /* select_variants.h VERSUS_CPU[0] */
#define VS_P1             0x10                                         /* ... the CPU side is P1 */
#define VS_DRAW           ((void (*)(u32, u32, u32, int, int))0x800A8560u)   /* Soundtrack_VersusDraw (gap q) */
#define VS_BOX_H          RAM(s16, 0x800969E2)                        /* SelectUiSprites[9].h: the command box */
#define VS_PANEL_X        RAM(s16, 0x80096F68)                        /* g_PanelSlot[1].x */
#define VS_COMET          2
#define VS_GROW           8
#define VS_REPEAT         15      /* CommandMode_Input repeats a held Up/Down after 15 frames */
int  Portrait_Upload(SelectCursor *c);                               /* 80092100, Character Select */

static struct { u8 v, grow, open, t, rep; } vsp __attribute__((section(".text.ext1.vsp")));                     /* zero at every select (row 212 is reloaded) */
/* GCC 12 threads this branchy code into copies of its paths at -Os (versus_p2 was 1108 bytes): kept from that. */
#define VS_COMPACT __attribute__((noinline, optimize("Os", "no-thread-jumps", "no-tree-dominator-opts", "no-tree-vrp", \
                                                       "no-shrink-wrap")))

static EXT2 VS_COMPACT void vs_sfx(int id)
{
    Sfx_Play(id, -1, -1, -1);
}

/* The CPU in command mode: Cross opens the CPU LEVEL box; while it is open, Up/Down move the level, Triangle reopens the
 * command box and Cross decides. pad: the CPU side's pad words, [0] held, [1] pressed (the steering player's). Returns
 * whether the box is open. */
static EXT3 VS_COMPACT int vs_box(SelectCursor *c, u16 *pad)
{
    int pressed = pad[1], held = pad[0], level = c->stage_id, k;

    if (!vsp.open) {
        if (pressed & 0x0040) {                 /* Cross: its difficulty chosen, the CPU LEVEL box instead */
            vsp.t = 0;
            vs_sfx(SFX_POOL_ADD);
            pad[1] = 0;
            return 1;
        }
        return 0;
    }
    if (!(held & 0x5000))                       /* Up, Down */
        vsp.rep = 0;
    else if (++vsp.rep > VS_REPEAT) {
        vsp.rep = 0;
        pressed |= held;
    }
    k = (pressed & 0x4000 ? 10 : 0) - (pressed & 0x1000 ? 10 : 0);
    if (k && (unsigned)(level + k - 10) <= 80) {
        c->stage_id = (s8)(level + k);
        vs_sfx(SFX_SWITCH);
    }
    pad[0] = pad[1] = 0;
    if (!(pressed & (0x0010 | 0x0040)))         /* Triangle: the command box again; Cross: decided at this level */
        return 1;
    c->anim_timer = 0;
    if (pressed & 0x0040) {
        c->state = CURSOR_DECIDED;
        vs_sfx(SFX_POOL_ADD);
    }
    return 0;
}

static VS_COMPACT void versus_ui(void)
{
    int v = VS_STATE, st = v & 0xF, was = vsp.v & 0xF, k = vsp.grow, g, open = 0;
    SelectCursor *p2 = &CURSORS[1], *c = &CURSORS[v & VS_P1 ? 0 : 1];

    if (!c->stage_id)
        c->stage_id = 30;
    if (was == 3 && st != 3) {                  /* P2 joins: its last VERSUS dancer (VS_LAST), else Comet, growing in */
        if (p2->index != VS_LAST[1] - 1) {     /* none kept, or no longer unlocked (pool_frame left it) */
            p2->index = p2->prev_index = VS_COMET;
            p2->costume = 0;
        }
        Portrait_Upload(p2);
        k = 1;
    }
    if (vsp.v != v && st != 3 && (!st || !was))
        vs_sfx(SFX_POOL_ADD);                   /* a player takes its side, or hands it to the CPU */
    vsp.v = (u8)v;
    if (st == 3 || k) {
        p2->state = CURSOR_INACTIVE;
        p2->anim_timer = 0;
        VS_PANEL_X = 512;
    }
    g = k;
    if (k && ++k > VS_GROW) {
        k = 0;
        p2->state = CURSOR_CHOOSING;
        VS_PANEL_X = 360;
    }
    vsp.grow = (u8)k;
    if (st == 1 && c->state == CURSOR_COMMAND_MODE)
        open = vs_box(c, (u16 *)(LINKED_PAD + c->side * 8));
    vsp.open = (u8)open;
    VS_BOX_H = open ? 0 : 56;
    if (open && vsp.t < VS_GROW)
        vsp.t++;
    VS_DRAW(g, open ? c->stage_id : 0, vsp.t, c->side * 364 + 19, v);
}

/* NEW CE 2026-11-25 (user): "on the pool selector, make it so that the character portrait (for characters that contain
 * 1g and 2g variants) are split in half. When depending on which variant is selected and deselected, the appropriate half
 * will be highlighted or darkened (left half for 2nd groove, right half for 1st groove)." The grid icons of the pool
 * editor: a family that offers its BAG2 self (a variant without an identity, the object's own pool bit) and a 1st Groove
 * pool entry (pool_split, generated) shows the BAG2 self's state on the icon's left half and the 1st Groove entry's on
 * its right half. Both chosen: the whole icon lit; neither: the whole icon dim (POOL_DIM, as before); one of them: the
 * icon lit and the other half drawn again over it at POOL_DIM (its 22 texels, same CLUT, so transparent texels stay
 * transparent; a subtractive tile, tried first, also darkened the background round the icon's corners), in OT slot 0x9C:
 * in front of the icons at 0xA0, behind the cursor frame at 0x78. Locked cells stay whole. Every other icon
 * keeps the rule before 2026-11-25: lit when any of its entries is chosen, the focused one by the entry it shows.
 * Drawn here, before CharacterSelect_Update moves the icons, so a sliding grid shows the tile one frame behind.
 * Returns the cells to light (any entry chosen), for selectable_mask. */
extern const signed char pool_split[24];
static SV_COMPACT u32 pool_icons(u32 pool, int object, u32 bit)
{
    SelectIconGroup *g = ICON_GROUP;
    u32 unlocked = SCREEN.unlocked_mask, lit = pool & unlocked;
    int n, k, left, right;

    for (n = 0; n < 24; n++) {
        SelectIcon *ic = &g->icon[n];
        k = pool_split[n];
        left = pool >> n & 1;
        right = k >= 0 && (pool >> (POOL_PORT_BIT + k) & 1);
        lit |= (u32)right << n;
        ic->shade = (k >= 0 ? left | right : n == object ? bit != 0 : lit >> n & 1) ? 0x80 : POOL_DIM;
        if (k >= 0 && left != right && (unlocked >> n & 1)) {
            int o = left ? 22 : 0;                        /* the half whose variant is out of the pool */
            s16 x = g->origin.x + ic->pos.x + o, y = g->origin.y + ic->pos.y;
            PolyFT4_DrawRect(POOL_DIM, POOL_DIM, POOL_DIM, x, y, x + 22, y + 28, ic->u + o, ic->v, ic->clut, 22, ic->h,
                             ic->tpage, 0, (u32 *)((u8 *)ORDERING_TABLE + 0x9C));
        }
    }
    return lit;
}

static void pool_frame(u32 (*load)(void), void (*store)(u32))
{
    SelectScreenState *s = &SCREEN;
    int side = ACTIVE_SIDE, object;
    SelectCursor *c = &CURSORS[side];
    SelectIcon *icon = ICON_GROUP->icon;
    u32 pool, bit, allowed = s->unlocked_mask | POOL_PORTS;
    u32 lit;
    u16 pressed;

    /* Called before CharacterSelect_Update on every select since 2026-11-19 (CE_Pool_SelectUpdate). The SOUNDTRACK screen
     * (marker 5) owns its pad and lighting, and the VERSUS select (game type 2) hands its stage select's songs to the same
     * package; only the pool editor (marker 4) goes on here; any other select returns at once. */
    /* NEW CE 2026-11-22/23 (user: "Ensure that random is not a character that appears in the pool select menu, have its
     * icon gone there", then for the SOUNDTRACK and other selects "Yes, hide it everywhere"): wherever RANDOM is not
     * offered (CharacterSelect_LoadUnlocks unlocks object 23 only in the ONE PLAYER and VERSUS selects, marker 0), its
     * cell has no tile at all, as IconGrid_Initialize does for Pander in the pool editor (y 400, below the screen). Locked,
     * the cursor links already skip it and it cannot be chosen; only the locked tile showed. Every frame here, on every
     * select, rather than in that in-place Studio function; LoadUnlocks has set the mask before the grid is laid out. */
    if (!(s->unlocked_mask >> RANDOM_OBJECT & 1))
        icon[RANDOM_OBJECT].pos.y = 400;
    VERSUS_CPU_UPDATE();
    if (GAME_TYPE == 2)
        versus_ui();                                 /* NEW CE 2026-11-22: P2 waiting and joining, CPU LEVEL, tags */
    if (CE_MARKER != 4) {
        if ((CE_MARKER == SOUNDTRACK_MARKER || GAME_TYPE == 2) && SOUNDTRACK->magic == SOUNDTRACK_MAGIC)
            SOUNDTRACK->frame();
        return;
    }
    pool = load();
    /* LoadUnlocks supplies the normal unlocked roster, including added dancers. */
    if (s->state == SELECT_STATE_SETUP_CURSORS
            && ((u32)PLAYER_CHAR(side) >= 24 || !(s->unlocked_mask >> PLAYER_CHAR(side) & 1)))
        PLAYER_CHAR(side) = 0;
    PAD_PRESSED(side ^ 1) = 0;
    object = c->index;
    if (!s->exiting && c->state == CURSOR_CHOOSING) {
        pressed = PAD_PRESSED(side);
        bit = pool_bit(side, object);
        /* NEW CE 2026-11-17: the last chosen Robo-Z (Gold or 1st Groove) cannot be removed */
        if ((pressed & (0x0040 | 0x0020)) && (s->unlocked_mask >> object & 1)
                && !((pool & bit & robo_bits()) && !(pool & robo_bits() & ~bit))) {
            pool ^= bit;
            store(pool);
            Sfx_Play(pool & bit ? SFX_POOL_ADD : SFX_POOL_REMOVE, -1, -1, -1);
        }
        pressed &= PAD_POOL_KEEP;
        if (!(pool & allowed & ~robo_bits()))   /* Robo-Z fills only the final fight */
            pressed &= ~PAD_TRIANGLE_;
        PAD_PRESSED(side) = pressed;
    }
    pool &= allowed;
    bit = pool_bit(side, object) & pool;
    lit = pool_icons(pool, object, bit);
    /* Portrait and name follow the entry under the cursor. */
    s->selectable_mask = bit ? lit | 1u << object : lit & ~(1u << object);
}

/* NEW CE 2026-11-27: SECOND GROOVE (title one-player mode 2): L1/R1 then skips the variants with their own identity, as in
 * Dance View. In .ext2: the main section is full. */
static EXT2 int second_groove(void)
{
    return ONE_PLAYER_MODE == 2;
}

static SV_COMPACT void frame_body(void)
{
    SelectScreenState *s = &SCREEN;
    int side, debug, in_pool, screen_changed = st.screen_state != (u8)s->state;
    u32 now = VSync(-1);

    if (screen_changed)
        upload_assets();
    st.screen_state = (u8)s->state;
    debug = CE_MARKER == 2 || CE_MARKER == 3;        /* Debug Stage Select (3 once it exits) */
    in_pool = CE_MARKER >= 4;                        /* the pool editor (4) and SOUNDTRACK (5) share all of this */
    /* DEBUG > ENDING VIEWER (marker 1) is the ONE PLAYER select (game type 1) without command mode, so
     * it takes the whole 1P variant layer: L1/R1, the variant's costume, explicit identities at the
     * exit fade. 2026-11-06 fix: it used to return here, so the viewer committed the native chain's
     * id with costume 0 (BAG1 Heat -> Heat, Burger Dog -> Hamm, Comet costume 2 -> costume 1). */
    if (CE_MARKER != 0 && CE_MARKER != 1 && !debug && !in_pool)
        return;
    stage_label();
    if(s->state==SELECT_STATE_CHOOSING && !s->exiting)   /* VERSUS: centred (user) */
        draw_small_text("CHANGE VARIANT: L1/R1",GAME_TYPE==2?256:480,GAME_TYPE==2?1:2,HINT_Y,HINT_PALETTE,HINT_SIZE);
    for (side = 0; side < 2; side++) {
        SelectCursor *c = &CURSORS[side];
        int object = c->index, key;
        const SelectFamily *f;
        const SelectVariant *v;

        if (c->state == CURSOR_INACTIVE || (unsigned)object >= 24) {
            st.cursor_state[side] = c->state;
            continue;
        }
        /* NEW CE 2026-11-23, every cell since 2026-11-25 (user: the chosen difficulty "persists through the game like the
         * previous selected character and cpu difficulty"; the RANDOM cell skipped it): the command box opens on the
         * side's last difficulty, and the one shown is kept while it is open */
        if (!in_pool && c->state == CURSOR_COMMAND_MODE)
            command_keep(c, side, st.cursor_state[side] != CURSOR_COMMAND_MODE);
        /* RANDOM (NEW CE 2026-11-21): unlocked only in the ONE PLAYER and VERSUS selects. VERSUS rolls at its exit (the
         * stage was chosen; the native commit stored id 0 for the cell, so the rolled id is stored here, and the identity
         * and mirror rules below follow); ONE PLAYER (and a challenger) rolls once the choice is decided, 8 frames
         * before CharacterSelect_TryCommit stores it, so the native commit, mirror rule and rival routes see the dancer.
         * Until then the portrait shows a new dancer every 4th frame on RANDOM_PANEL (one colour since 2026-11-22). The
         * dancers are random_pick's: selectable_mask's, so only unlocked cells (on a new card not Pander, Robo-Z or the
         * six secret dancers, whose cells keep the "?" art once unlocked too). */
        if (object == RANDOM_OBJECT && (s->unlocked_mask >> RANDOM_OBJECT & 1)) {
            int vs = GAME_TYPE == 2 && !CHALLENGER;
            /* 2026-11-25 (user: the frame after picking a random stage "spoils the selected characters portrait"):
             * VERSUS rolls on the exit fade's black frame (fade_timer 16, ScreenFade_UpdateExit), not on its first */
            if (!(vs ? s->state == SELECT_STATE_EXIT_FADE && s->fade_timer >= 16 : c->state == CURSOR_DECIDED)) {
                if (object != st.family[side] || (FRAME_COUNTER & RANDOM_PACE) == RANDOM_PACE) {
                    v = random_pick(&key, st.random_shown[side], 1);
                    st.random_shown[side] = (u8)key;
                    upload_portrait(side, portrait_key(key, v));
                }
                st.family[side] = RANDOM_OBJECT;
                st.cursor_state[side] = c->state;
                continue;
            }
            v = random_pick(&object, -1, 0);
            f = &variant_families[object];
            c->index = c->prev_index = (s8)object;
            c->costume = v->costume;
            st.family[side] = (u8)object;
            st.variant[side] = (u8)(v - &variant_table[f->first]);
            st.confirmed[side] = 1;
            upload_portrait(side, portrait_key(object, v));   /* the cycle left another dancer's image in the slot */
            if (vs) {
                PLAYER_CHAR(side) = commit_id(object);
                PLAYER_COSTUME(side) = v->costume;
                st.rolled |= 1 << side;
            } else {
                Profile_FormatText(CURSORS[ACTIVE_SIDE].index);
            }
        }
        f = &variant_families[object];
        if (object != st.family[side]) {
            st.family[side] = (u8)object;
            st.variant[side] = 0;
            /* SOUNDTRACK: start on the first entry that has songs; a family with none stays on 0 (runtime
             * 2026-11-18: the earlier forward walk left Heat on its last variant, BAG1 Heat) */
            for (key = f->count; in_pool && key-- > 0; )
                if (entry_ok(f, object, key))
                    st.variant[side] = (u8)key;
            st.switched[side] = 0;
            st.shown[side] = (u8)object;              /* the native move uploaded record [object] */
        } else if (c->state != st.cursor_state[side] || screen_changed) {
            st.shown[side] = (u8)object;              /* back-steps and stage select re-upload it */
        }
        if (s->state == SELECT_STATE_CHOOSING && !s->exiting && c->state == CURSOR_CHOOSING
                && (in_pool ? pool_entries(f, object, f->count - 1) > 1 : f->count > 1)
                && !(debug && side && CURSORS[0].state != CURSOR_DECIDED)) {
            /* Debug Stage Select: controller 1 for P1, then (once P1 decided) for P2 */
            u16 pressed = PAD_PRESSED(debug ? 0 : side) & (PAD_L1 | PAD_R1);
            if (pressed == PAD_L1 || pressed == PAD_R1) {
                int n = f->count, k, step = pressed == PAD_R1 ? 1 : n - 1, i = st.variant[side];
                int any = GAME_TYPE != 4 && !second_groove();
                /* Dance View (game type 4) has no route for added character ids (Pinky and Gas-O
                 * are not offered there either): skip variants with their own identity. NEW CE 2026-11-27: so does
                 * SECOND GROOVE (the title's one-player mode 2, 8002ED4A; user: "the ability to change variants only
                 * to alternate skins rather than 1st groove counterparts"). The title clears the byte for every other
                 * row, so 2 means a 1P select opened from its MODE box. */
                for (k = 0; k < n; k++) {
                    i = (i + step) % n;
                    if (in_pool ? entry_ok(f, object, i) : any || variant_table[f->first + i].identity < 0)
                        break;
                }
                st.variant[side] = (u8)i;
                st.switched[side] = now | 1;
                Sfx_Play(SFX_SWITCH, -1, -1, -1);
                /* The same transition as moving to another character: CharacterCursor_Input
                 * restarts the panel animation with the old colour as the cross-fade source
                 * (PlayerPanel_Draw while anim_timer < 9) and clears the repeat timers. */
                c->anim_timer = 0;
                c->prev_index = (s8)object;
                for (k = 0; k < 8; k++)
                    c->repeat_timer[k] = 0;
            }
        }
        v = current(side, object);
        if (in_pool) {
            /* Nothing is confirmed here; the portrait and label below still follow the entry. */
        } else if (st.cursor_state[side] == CURSOR_CHOOSING
                && (c->state == CURSOR_COMMAND_MODE || c->state == CURSOR_DECIDED)) {
            if (v)
                c->costume = v->costume;              /* replaces Cross/Circle's 0/1 */
            st.confirmed[side] = 1;
        } else if (c->state == CURSOR_CHOOSING) {
            st.confirmed[side] = 0;
        }
        st.cursor_state[side] = c->state;
        key = portrait_key(object, v);
        if (key != st.shown[side])
            upload_portrait(side, key);
        /* on the portraits while they are drawn: the choosing state, and in VERSUS the stage select with its icon
         * flights and the exit fade (states 2..5) */
        if ((s->state == SELECT_STATE_CHOOSING ? !s->exiting : GAME_TYPE == 2 && (unsigned)(s->state - 2) < 4)
                && (in_pool ? pool_entries(f, object, f->count - 1) > 1 : f->count > 1)
                && !(debug && side && CURSORS[0].state != CURSOR_DECIDED))
            draw_marks(side, v, in_pool ? pool_entries(f, object, st.variant[side]) : st.variant[side] + 1,
                         in_pool?pool_entries(f,object,f->count-1):f->count);
    }
    /* the black frame of the exit fade since 2026-11-25 (after VERSUS's roll; 1P and challengers applied at its first) */
    if (s->state == SELECT_STATE_EXIT_FADE && s->fade_timer >= 16 && !in_pool) {
        if (!st.applied) {
            apply_identities();
            /* a rolled VERSUS side missed the native mirror rule (it compared the RANDOM cell): two equal dancers in
             * equal costumes give the rolled side (P2 when both rolled) the other costume, as that rule would */
            if (st.rolled && PLAYER_CHAR(0) == PLAYER_CHAR(1) && PLAYER_COSTUME(0) == PLAYER_COSTUME(1))
                PLAYER_COSTUME(st.rolled >> 1) ^= 1;
        }
        st.applied = 1;
    }
}

/* NameLabel_Draw's sheet choice (select_panels.c): Burger Dog, Pinky and Gas-O have their own
 * records; the others index the retail label sheets. */
static u16 name_clut(int side, int object, const SelectNameLabel *lab)
{
    const TimSprite *sheet = object == 22 ? (const TimSprite *)0x800A2DC0 :
                             (unsigned)(object - 20) < 2 ? (const TimSprite *)(0x800A2E00 + (object - 20) * 0x40)
                                                        : &LABEL_SHEETS[(int)lab->sheet];
    return sheet->clut + (u16)((s8)CURSORS[side].command_mode << 6);
}

/* 1st Groove beneath the name: x, y = the name box's unscaled top left (after dx/dy);
 * scale = NameLabel_Draw's final scale. Drawn with the name's own CLUT (command-mode row
 * included) and PlayerPanel_Draw's shade rule (0x20 when the object cannot be chosen), so it
 * takes the name's colours and dimming. Returns the label's top line (LABEL_NONE without a label). */
#define LABEL_NONE       0x7FFF
static int label_draw(int side, int object, int x, int y, int scale)
{
    const SelectNameLabel *lab;
    const SelectVariant *v;
    int w, h, sh, bottom, lw, lh, cx;
    u8 shade = SCREEN.selectable_mask >> object & 1 ? 0x80 : 0x20;
    u16 clut;

    if ((unsigned)object >= 24)
        return LABEL_NONE;
    v = current(side, object);
    if (!v || !(v->flags & VARIANT_FIRST_GROOVE))
        return LABEL_NONE;
    lab = &NAME_LABELS[object];
    clut = name_clut(side, object, lab);
    w = lab->w;
    h = lab->h;
    sh = (h * scale) >> 12;
    /* NameLabel_Draw's own vertical placement (its asymmetric centring included). */
    if (scale == 0x1000)
        bottom = y + h;
    else if (object == 19 || object == 22)
        bottom = y + ((h - sh) >> 1) + sh;
    else
        bottom = y - ((h - sh) >> 1) + sh;
    /* Hamm's name (object 19) carries an extra 17/24 to fit its 176x50 source; the shared label
     * follows only the panel's animation scale. */
    if (object == 19)
        scale = (scale * 24 + 16) / 17;
    lw = (LABEL_W * scale) >> 12;
    lh = (LABEL_H * scale) >> 12;
    cx = x + (w >> 1);
    bottom += LABEL_GAP - ((LABEL_RAISE * scale) >> 12);
    if (bottom + lh > SAFE_BOTTOM + 1)
        bottom = SAFE_BOTTOM + 1 - lh;                /* one-line names: the gap gives way */
    PolyFT4_DrawRect(shade, shade, shade, cx - (lw >> 1), bottom,
                     cx - (lw >> 1) + lw, bottom + lh, LABEL_U, LABEL_V, clut,
                     LABEL_W, LABEL_H, LABEL_TPAGE, scale == 0x1000 ? 0 : 1,
                     (u32 *)((u8 *)ORDERING_TABLE + 0x50));
    return bottom;
}

/* The name image in place of the family's rectangle, placed and scaled as NameLabel_Draw places a 164x28 name:
 * x = the centre (name_crop sets the width to 0), y = the top for an unscaled draw, its asymmetric centring when
 * scaled; the name's CLUT (command-mode row included) and shade rule, as label_draw.
 * label_top: the 1st Groove label's top line under it (LABEL_NONE for none). NEW CE 2026-11-17 (user report: ROBO-Z
 * cut off above 1st Groove): LABEL_RAISE assumes the retail names' empty bottom rows, but the image's outline reaches
 * row NAME_IMAGE_INK - 1, and the label sits at the overscan-safe floor (SAFE_BOTTOM), so it covered ROBO-Z's
 * bottom outline. The image rises until its last ink row is LABEL_GAP above the label. */
#define NAME_IMAGE_INK   28      /* rows 0..27 hold ink (tools/test_robo1_port checks the generated image) */
static void name_image_draw(int side, int object, int x, int y, int scale, int label_top)
{
    const SelectVariant *v;
    int sw, sh;
    u8 shade = SCREEN.selectable_mask >> object & 1 ? 0x80 : 0x20;

    if ((unsigned)object >= 24 || !(v = current(side, object)) || !(v->flags & VARIANT_NAME_IMAGE))
        return;
    sw = (NAME_IMAGE_W * scale) >> 12;
    sh = (NAME_IMAGE_H * scale) >> 12;
    if (scale != 0x1000)
        y -= (NAME_IMAGE_H - sh) >> 1;
    if (y + ((NAME_IMAGE_INK * scale) >> 12) + LABEL_GAP > label_top)
        y = label_top - LABEL_GAP - ((NAME_IMAGE_INK * scale) >> 12);
    x -= sw >> 1;
    PolyFT4_DrawRect(shade, shade, shade, x, y, x + sw, y + sh, 0, NAME_IMAGE_V,
                     name_clut(side, object, &NAME_LABELS[object]), NAME_IMAGE_W, NAME_IMAGE_H, LABEL_TPAGE,
                     scale == 0x1000 ? 0 : 1, (u32 *)((u8 *)ORDERING_TABLE + 0x50));
}

static void frame(void)
{
    frame_body();
    name_crop(0);                                    /* side 0's name in the next frame (name crops) */
}

static SV_COMPACT void label(int side, int object, int x, int y, int scale)
{
    /* with this side's (possibly cropped) rectangle; the name image keeps clear of the label */
    name_image_draw(side, object, x, y, scale, label_draw(side, object, x, y, scale));
    /* RANDOM (NEW CE 2026-11-21): its name rectangle is empty (0 x 0, Select_NameLabels[23]), so x, y are the name's
     * centre; since 2026-11-22 its Tengoku Mix name image (RANDOM_NAME_*) centred there at the name's scale (VERSUS 3/4),
     * with the names' CLUT, command-mode row and dimming (the stage select's RANDOM lettering at 1.5x before). */
    if (object == RANDOM_OBJECT && (SCREEN.unlocked_mask >> RANDOM_OBJECT & 1)) {
        int sw = RANDOM_NAME_W * scale >> 12, sh = RANDOM_NAME_H * scale >> 12;
        u8 shade = SCREEN.selectable_mask >> object & 1 ? 0x80 : 0x20;
        x -= sw >> 1;
        y -= sh >> 1;
        PolyFT4_DrawRect(shade, shade, shade, x, y, x + sw, y + sh, 0, RANDOM_NAME_V,
                         name_clut(side, object, &NAME_LABELS[object]), RANDOM_NAME_W, RANDOM_NAME_H, LABEL_TPAGE,
                         scale == 0x1000 ? 0 : 1, (u32 *)((u8 *)ORDERING_TABLE + 0x50));
    }
    if (side == 0)
        name_crop(1);                                /* side 1's name comes next */
    else
        name_crop(2);                                /* restore the retail rectangle */
}

__attribute__((section(".header"), used))
const VariantPackage variant_package = {
    VARIANT_MAGIC, frame, label, variant_families, variant_table, (unsigned char *)&st, stage_previews,
    pool_frame,
};
