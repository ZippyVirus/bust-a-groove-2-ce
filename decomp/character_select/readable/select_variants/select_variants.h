/*
 * select_variants.h -- CE character-select variants: the package layout shared by the
 * package (select_variants.c, built by tools/select_variants.py) and the two Studio C hooks
 * that enter it (CE_Pool_SelectUpdate in select_pool.c, NameLabel_Draw in select_panels.c).
 *
 * Each select icon is a FAMILY (its select object). A family lists one or more VARIANTS
 * (costumes and game versions). L1/R1 cycle the highlighted family's variants; the number of
 * variants comes from the registry (tools/select_variants.json), never from a fixed maximum.
 *
 * MANUALLY MAINTAINED. Plain C only (also read by the package generator's layout checks).
 */
#ifndef SELECT_VARIANTS_H
#define SELECT_VARIANTS_H

/* The package is appended to the select extras row (archive row 212: Gas-O's stage preview and
 * name label, loaded to 800C7800 by Gaso_SelectSetup in every CharacterSelect_Init) at offset
 * 0x3A00. The load budget of that row ends at 800F8CF8 (decompressed entry 13). */
#define VARIANT_PACKAGE_ADDR   0x800CB200u
#define VARIANT_MAGIC          0x53560000u   /* lui-only constant: the hooks test it in two instructions */
/* Heat (BAG1)'s stage preview TIM (186x60 8bpp, the layout of every stage preview) follows the
 * package in the same row (tools/build_heat1.py places it; StagePreview_Upload reads it for stage 17;
 * tools/select_variants.py checks the package ends before it). 2026-11-02. */
#define HEAT1_PREVIEW          0x800CD000u

/* Variant flags. */
#define VARIANT_FIRST_GROOVE   0x01   /* Bust A Groove (BAG1) origin: draw "1st Groove" under the name
                                         (variants) or over the stage-select preview (stage_flags) */
#define VARIANT_TEMP_PORTRAIT  0x02   /* test fixture: portrait is temporary art, labelled TEMP ART on screen */
#define VARIANT_SWAP_RB        0x04   /* test fixture: portrait CLUT with red and blue exchanged */

typedef struct SelectVariant {
    unsigned char costume;     /* costume the commit stores (native path: 0/1 = the family's own costumes) */
    signed char   identity;    /* -1: the family's normal commit path; >= 0: this character id is stored
                                  after the commit (a separate BAG1 port, never a costume swap) */
    signed char   portrait;    /* Select_PortraitSprites record (0..23) whose pixels are shown */
    unsigned char flags;       /* VARIANT_* */
} SelectVariant;

typedef struct SelectFamily {
    unsigned char first;       /* index of its first variant in the variant table */
    unsigned char count;       /* number of selectable variants (0 or 1: no switching) */
} SelectFamily;

/* Package header at VARIANT_PACKAGE_ADDR. */
typedef struct VariantPackage {
    unsigned int magic;                                              /* VARIANT_MAGIC */
    void (*frame)(void);                                             /* after CharacterSelect_Update */
    void (*label)(int side, int object, int x, int y, int scale);  /* end of NameLabel_Draw:
                                       name box top left and final scale */
    const SelectFamily *families;                                    /* [24], for tests */
    const SelectVariant *variants;
    unsigned char *state;                                            /* struct VariantState, for tests */
    const unsigned int *stage_previews;                              /* [32] preview TIM address per stage id
                                       (0: a native stage), read by StagePreview_Upload (2026-11-02) */
    void (*pool_frame)(unsigned int (*load)(void), void (*store)(unsigned int)); /* the pool editor,
                                       before CharacterSelect_Update (2026-11-02) */
} VariantPackage;

#define VARIANT_PACKAGE ((const VariantPackage *)VARIANT_PACKAGE_ADDR)

/* NEW CE 2026-11-19 (user): who plays each VERSUS side. Two resident bytes after Song_Table's block
 * (tools/soundtrack_pick.py keeps the table out of them; zero at boot):
 *   [0] bits 0..3: 0 = both sides are players (or not VERSUS); 1 = one side is the CPU, steered by the other player once
 *       that player has decided; 2 = the same, locked once the CPU's dancer, command mode and CPU LEVEL were chosen (its
 *       CPU LEVEL override, 800527FC + side, set for the match); 3 = P2 waiting, hidden (every VERSUS select starts so,
 *       2026-11-22). Bit 4 (2026-11-22): the CPU side is P1 (else P2). The match's pause check reads [0] == 2 (P2 the
 *       locked CPU: controller 1 alone, tools/versus_cpu_pad_check.py).
 *   [1] while locked: that override's value before (0xFF = OFF), put back when the CPU's dancer is open again or the
 *       next select starts.
 * Until 2026-11-22 only P2 could be the CPU, and only while controller 2 was missing. The rules: select_soundtrack/
 * versus_players.c (entered from versus_cpu.c); the screen: select_variants.c versus_ui; IconGrid_DrawCursor draws the
 * CPU side's cursor grey. */
#define VERSUS_CPU ((volatile unsigned char *)0x8001F7DEu)

/* NEW CE (2026-11-05): the character id a select object's first variant stores after the commit, or -1
 * for the family's native commit chain (also when no package is loaded). Burger Dog's cell 22 carries
 * his roster id once his port is registered (tools/select_variants.json); without it the cell is the
 * older Hamm alias, which the pool and the mirror rule still treat as Hamm. */
static inline int Variant_ObjectIdentity(int object)
{
    const VariantPackage *p = VARIANT_PACKAGE;
    if (p->magic != VARIANT_MAGIC || !p->families[object].count)
        return -1;
    return p->variants[p->families[object].first].identity;
}

#endif
