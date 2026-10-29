/*
 * pinky_select.c -- Pinky's character-select name label (select object 20, native id 21).
 *
 * The label is the user-supplied TIM tools/assets/pinky/select_name.tim (176x34, 4bpp, no CLUT:
 * it uses the resident character-select name palette, like Burger Dog's). Neither select package
 * has 3 KB of free space in one piece, so tools/pinky_select.py stores it as two halves in proven
 * zero gaps of the CE Select Assets package (row 43): rows 0-16 after Hamm's label (800AD1B0),
 * rows 17-33 after Hamm's portrait (800B68A0). Each half is {x, y, w, h} followed by its pixels.
 *
 * Pinky_SelectSetup is linked at 800A8A68 (zero padding after Burger Dog's setup); Burger Dog's
 * setup now ends with a jump here instead of to Hamm's setup, and this routine calls Hamm's.
 * NameLabel_Draw (select_panels.c) draws object 20 from PINKY_SHEET.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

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
extern void Hamm_SelectSetup(void);                            /* row 43, 800A8100 */

#define PINKY_SHEET        ((TimSprite *)0x800A2E00)       /* Select Extension padding */
#define RETAIL_LABEL_SHEET ((const TimSprite *)0x80096790) /* its CLUT = the name palette */
#define LABEL_TOP          ((const s16 *)0x800AD1B0)
#define LABEL_BOTTOM       ((const s16 *)0x800B68A0)
#define LABEL_TPAGE        31      /* 4bpp page at VRAM (960,256) */
#define LABEL_V            48      /* her label starts at VRAM y 304, below Burger Dog's (256..303) */
/* Her stage preview (user-supplied, tools/assets/pinky/stage_preview.png, as a 186x60 8bpp TIM
 * like Hamm's) is archive row 156, loaded into the dead compressed entry-13 buffer after the
 * row-43 package (800C40A0..800F8CF8 is unused once entry 13 is decompressed); StagePreview_Upload
 * (select_stage.c) uploads it for stage 15. */
#define PREVIEW_ROW        156
#define PREVIEW            ((void *)0x800C4800)

void Pinky_SelectSetup(void)
{
    Archive_LoadEntry(PREVIEW_ROW, PREVIEW);
    LoadImage(LABEL_TOP, LABEL_TOP + 4);
    LoadImage(LABEL_BOTTOM, LABEL_BOTTOM + 4);
    PINKY_SHEET->u = 0;
    PINKY_SHEET->v = LABEL_V;
    PINKY_SHEET->clut = RETAIL_LABEL_SHEET->clut;
    PINKY_SHEET->tpage = LABEL_TPAGE;
    Hamm_SelectSetup();
}
