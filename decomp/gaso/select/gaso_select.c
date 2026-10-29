/*
 * gaso_select.c -- Gas-O's character-select setup (select object 21, native id 22).
 *
 * The name label is the user-supplied TIM tools/assets/gaso/select_name.tim (176x34, 4bpp, no
 * CLUT: it uses the resident character-select name palette, like Pinky's and Burger Dog's).
 * It travels in his stage-preview row (archive row 212) after the preview TIM, as {x, y, w, h}
 * followed by its pixels (tools/build_gaso.py, gaso_select.label_block), so it needs no room in
 * the select packages: the row-43 zero runs are image pixels (Hamm's portrait at 800AD800 is
 * mostly black), not free space.
 *
 * His portrait is Bi-O's (user request 2026-10-29): object 21's portrait record becomes a copy of
 * object 9's, which SelectAssets_Load has already resolved (Select Extension copies objects
 * 18..23 from Heat's record before this runs).
 *
 * Gaso_SelectSetup is linked at 800A8260 (zero padding before the RANDOM helper); Burger
 * Dog's setup now ends with a jump here, and this routine continues into Pinky's setup, which
 * continues into Hamm's. NameLabel_Draw (select_panels.c) draws object 21 from GASO_SHEET.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct TimSprite {          /* decomp/character_select/readable/bag2_select_types.h */
    char *name;
    s16 unk_04, vram_clut_x, vram_clut_y, vram_pixel_x, vram_pixel_y;
    u8 u, v;
    s16 w, h;
    u16 clut, tpage;
    void *clut_data, *pixel_data;
    s16 clut_rect[4], pixel_rect[4];
} TimSprite;
_Static_assert(sizeof(TimSprite) == 0x30, "TimSprite layout");

extern void LoadImage(const s16 *rect, const void *pixels);   /* exe 80048234 */
extern int Archive_LoadEntry(int row, void *dest);             /* exe 8001F6C0, synchronous */
extern void Pinky_SelectSetup(void);                           /* row 43, 800A8A68 */

#define GASO_SHEET         ((TimSprite *)0x800A2E40)       /* Select Extension padding */
#define PORTRAITS          ((TimSprite *)0x800A2900)       /* Select_PortraitSprites[24] */
#define RETAIL_LABEL_SHEET ((const TimSprite *)0x80096790) /* its CLUT = the name palette */
#define LABEL_TPAGE        31      /* 4bpp page at VRAM (960,256) */
#define LABEL_V            82      /* VRAM y 338, below Pinky's label (304..337) */
#define OBJECT_GASO        21
#define OBJECT_BIO         9
/* His stage preview (archive row 212, a 186x60 8bpp TIM like Pinky's) is loaded into the dead
 * compressed entry-13 buffer after Pinky's (800C4800 + her 11,692 bytes); StagePreview_Upload
 * (select_stage.c) uploads it for his stage 16. */
#define PREVIEW_ROW        212
#define PREVIEW            ((void *)0x800C7800)
#define LABEL              ((const s16 *)0x800CA5C0)  /* PREVIEW + 0x2DC0 (gaso_select.LABEL_OFFSET) */

void Gaso_SelectSetup(void)
{
    const u32 *src = (const u32 *)&PORTRAITS[OBJECT_BIO];
    u32 *dst = (u32 *)&PORTRAITS[OBJECT_GASO];
    int i;

    Archive_LoadEntry(PREVIEW_ROW, PREVIEW);
    LoadImage(LABEL, LABEL + 4);
    GASO_SHEET->u = 0;
    GASO_SHEET->v = LABEL_V;
    GASO_SHEET->clut = RETAIL_LABEL_SHEET->clut;
    GASO_SHEET->tpage = LABEL_TPAGE;
    for (i = 0; i < (int)(sizeof(TimSprite) / 4); i++)
        dst[i] = src[i];
    Pinky_SelectSetup();
}
