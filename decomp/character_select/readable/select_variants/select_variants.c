/*
 * select_variants.c -- NEW CE CODE (not a decompilation): character-select variants.
 *
 * Each select icon is a family; L1/R1 cycle the highlighted family's variants (costumes and
 * game versions) from a data-driven registry (tools/select_variants.json -> registry.c, built by
 * tools/select_variants.py). Shows a two-digit variant number that fades after the last switch,
 * a persistent L1/R1 hint while a family with several variants is highlighted, and the shared
 * FIRST GROOVE label beneath the name of every BAG1 variant. Both players are independent.
 *
 * Built by tools/select_variants.py into a package appended to the select extras row (archive
 * row 212, loaded to 800C7800 by Gaso_SelectSetup at every CharacterSelect_Init; the package
 * starts at VARIANT_PACKAGE_ADDR). Its .data/.bss are zero-initialised from the disc on every
 * load, so each visit to the select screen starts with variant 01 everywhere.
 *
 * Entered from two enabled C hooks (Studio):
 *   CE_Pool_SelectUpdate (select_pool.c): frame() after the native CharacterSelect_Update, in the
 *     ordinary select mode only (CE marker 0; not the pool editor or Debug Stage Select).
 *   NameLabel_Draw (select_panels.c): label() after every name, with the name's final position,
 *     scale, shade and CLUT, so FIRST GROOVE follows the name in every state and animation.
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

/* ===== Editable controls =============================================== */
#define VBL_PER_SECOND   60      /* NTSC USA disc: VSync(-1) counts 60 per second */
#define NUMBER_SHOW      VBL_PER_SECOND             /* visible for one second after the last switch */
#define NUMBER_FADE      (VBL_PER_SECOND / 4)       /* then fades for a quarter second */
#define HINT_PALETTE     5       /* Controller Remap row colour (Text(..., 5, 0, 1, ...)) */
#define NUMBER_SOURCE    7       /* font palette row copied for the number: white fill with a blue
                                    outline, the stats font's palette 3 (cream fill, orange outline)
                                    in the complementary hue. Row 4's ramp runs the other way and
                                    washed out on blue portraits (runtime screenshots 2026-11-01). */
#define FONT             1       /* the stats font, also the Controller Remap font */
#define CORNER_X         12      /* hint cluster inset from the outer screen edge (overscan-safe) */
#define CORNER_Y         16
#define NUMBER_LEVEL     0x80    /* texture modulation (0x80 = neutral; brighter washed the outline out) */
#define CLUSTER_GAP      4
#define LABEL_GAP        1       /* pixels between the name box and FIRST GROOVE */
#define SAFE_BOTTOM      231     /* last picture line inside the overscan-safe area (shown 8..231) */
#define SFX_SWITCH       0x200   /* the cursor-move sound */
/* ===== End of editable controls ======================================== */

/* FIRST GROOVE texture (tools/assets/select/first_groove.tim from the Lettering Studio preset):
 * 132x16, 4bpp, no CLUT (resident name palette), uploaded to VRAM words (960,376) =
 * texture page 31 (960,256) at u 0, v 120: free rows below Gas-O's name (runtime VRAM check). */
#define LABEL_W          132
#define LABEL_H          16
#define LABEL_TPAGE      31
#define LABEL_U          0
#define LABEL_V          120
/* The number's palette: NUMBER_SOURCE with the STP bit on every visible entry (the font CLUT has
 * STP only on its last entry, so blend modes would barely touch the glyphs), uploaded to a free
 * CLUT row at (944, 440). Font_DrawText reaches it as palette 16 + 200: palettes >= 16 take the
 * CLUT column of g_FontSheets[1] (944, 240) but keep the glyph page of g_FontSheets[0]. */
#define NUMBER_CLUT_X    944
#define NUMBER_CLUT_Y    440
#define NUMBER_PALETTE   (16 + (NUMBER_CLUT_Y - 240))

#define PAD_L1           0x0004
#define PAD_R1           0x0008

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
extern const u8 first_groove_pixels[LABEL_W / 2 * LABEL_H];
extern const u16 number_source_row[16];

typedef struct VariantState {
    u8  screen_state;          /* g_SelectScreen.state seen last frame (0xFF before the first) */
    u8  applied;               /* explicit identities stored for this exit */
    u8  family[2];             /* object the side's variant belongs to (0xFF: none yet) */
    u8  variant[2];            /* index into the family's variants */
    u8  cursor_state[2];       /* cursor state seen last frame */
    u8  shown[2];              /* portrait key believed to be in the side's VRAM slot */
    u8  confirmed[2];          /* the side confirmed this family/variant itself */
    u32 switched[2];           /* VSync(-1) at the last L1/R1 (0: none since the family changed) */
    u16 number_clut[16];
    u16 portrait_clut[256];    /* VARIANT_SWAP_RB fixture CLUT */
} VariantState;

static VariantState st = { 0xFF, 0, { 0xFF, 0xFF } };

static const s16 label_rect[4] = { 960, 376, LABEL_W / 4, LABEL_H };
static const s16 number_rect[4] = { NUMBER_CLUT_X, NUMBER_CLUT_Y, 16, 1 };

static const SelectVariant *current(int side, int object)
{
    const SelectFamily *f = &variant_families[object];
    int v = st.family[side] == object ? st.variant[side] : 0;
    return f->count ? &variant_table[f->first + v] : 0;
}

/* Portrait key: record, plus 0x80 for the red/blue fixture CLUT. */
static int portrait_key(int object, const SelectVariant *v)
{
    if (!v)
        return object;
    return (u8)v->portrait | (v->flags & VARIANT_SWAP_RB ? 0x80 : 0);
}

/* Portrait_Upload (80092100) with the variant's image. */
static void upload_portrait(int side, int key)
{
    TimSprite *slot = &PORTRAITS[side], *img = &PORTRAITS[key & 0x7F];
    const void *clut = img->clut_data;
    int i;

    slot->w = 152;
    slot->h = 240;
    slot->pixel_rect[2] = 76;
    slot->pixel_rect[3] = 240;
    LoadImage(slot->pixel_rect, img->pixel_data);
    if (key & 0x80) {
        const u16 *src = img->clut_data;
        for (i = 0; i < 256; i++) {
            u16 c = src[i];
            st.portrait_clut[i] = (c & 0x83E0) | (c >> 10 & 31) | (c & 31) << 10;
        }
        clut = st.portrait_clut;
    }
    LoadImage2(slot->clut_rect, clut);
    st.shown[side] = (u8)key;
}

/* Uploads that must be in VRAM while the screen runs; repeated on every screen-state change in
 * case another upload reused the rows. The number palette is rebuilt from the live font CLUT. */
static void upload_assets(void)
{
    int i;

    LoadImage(label_rect, first_groove_pixels);
    /* number_source_row: font palette row NUMBER_SOURCE, copied by the generator from the font
     * TIM's CLUT (BUST2.BIN entry 0 child 0, uploaded to (896,240)); entry 0 stays transparent. */
    for (i = 0; i < 16; i++)
        st.number_clut[i] = number_source_row[i] ? (number_source_row[i] | 0x8000) : 0;
    LoadImage2(number_rect, st.number_clut);
}

static void format_number(char *out, int n)
{
    /* Two digits minimum (01, 02 ...); more digits only for families with 100+ variants. */
    char tmp[4];
    int k = 0;
    do {
        tmp[k++] = (char)('0' + n % 10);
        n /= 10;
    } while (n && k < 3);
    if (k < 2)
        tmp[k++] = '0';
    while (k)
        *out++ = tmp[--k];
    *out = 0;
}

/* L1 [number] R1 at the outer top corner of the side's portrait. */
static void draw_cluster(int side, u32 now, const SelectVariant *v, int number)
{
    int wl = Font_TextWidth("L1", FONT), wr = Font_TextWidth("R1", FONT);
    int slot = Font_TextWidth("00", FONT);
    int total = wl + CLUSTER_GAP + slot + CLUSTER_GAP + wr;
    int x = side ? 512 - CORNER_X - total : CORNER_X;
    u32 elapsed = now - st.switched[side];
    char text[4];

    Font_DrawText(0x80, 0x80, 0x80, x, CORNER_Y, HINT_PALETTE, 0, FONT, "L1");
    Font_DrawText(0x80, 0x80, 0x80, x + total - wr, CORNER_Y, HINT_PALETTE, 0, FONT, "R1");
    if (st.switched[side] && elapsed < NUMBER_SHOW + NUMBER_FADE) {
        int semi = 0, level = NUMBER_LEVEL, w;
        if (elapsed >= NUMBER_SHOW) {
            int k = elapsed - NUMBER_SHOW;                       /* 0 .. NUMBER_FADE-1 */
            if (k < NUMBER_FADE / 3) {
                semi = 1;                                        /* 50% blend */
            } else {
                semi = 2;                                        /* additive, dimming to nothing */
                level = (NUMBER_LEVEL >> 1) * (NUMBER_FADE - k) / (NUMBER_FADE - NUMBER_FADE / 3);
            }
        }
        format_number(text, number);
        w = Font_TextWidth(text, FONT);
        Font_DrawText(level, level, level, x + wl + CLUSTER_GAP + ((slot - w) >> 1), CORNER_Y,
                      NUMBER_PALETTE, semi, FONT, text);
    }
    if (v && (v->flags & VARIANT_TEMP_PORTRAIT))
        Font_DrawText(0x80, 0x80, 0x80, side ? 512 - 8 - Font_TextWidth("TEMP ART", FONT) : 8, 150,
                      HINT_PALETTE + 1, 0, FONT, "TEMP ART");
}

/* Explicit identities (separate BAG1 ports): after the native commit chain has stored and fixed
 * up both sides, a confirmed variant with identity >= 0 replaces the stored id. The costume keeps
 * the native mirror rule's result (c->costume), so two players on one identity still differ. */
static void apply_identities(void)
{
    int side;
    for (side = 0; side < 2; side++) {
        SelectCursor *c = &CURSORS[side];
        const SelectVariant *v;
        if (!st.confirmed[side] || (u8)c->index >= 24)
            continue;
        v = current(side, c->index);
        if (v && v->identity >= 0) {
            PLAYER_CHAR(side) = v->identity;
            PLAYER_COSTUME(side) = c->costume;
        }
    }
}

static void frame(void)
{
    SelectScreenState *s = &SCREEN;
    int side, screen_changed = st.screen_state != (u8)s->state;
    u32 now = VSync(-1);

    if (screen_changed)
        upload_assets();
    st.screen_state = (u8)s->state;
    for (side = 0; side < 2; side++) {
        SelectCursor *c = &CURSORS[side];
        int object = c->index, key;
        const SelectFamily *f;
        const SelectVariant *v;

        if (c->state == CURSOR_INACTIVE || (unsigned)object >= 24) {
            st.cursor_state[side] = c->state;
            continue;
        }
        f = &variant_families[object];
        if (object != st.family[side]) {
            st.family[side] = (u8)object;
            st.variant[side] = 0;
            st.switched[side] = 0;
            st.shown[side] = (u8)object;              /* the native move uploaded record [object] */
        } else if (c->state != st.cursor_state[side] || screen_changed) {
            st.shown[side] = (u8)object;              /* back-steps and stage select re-upload it */
        }
        if (s->state == SELECT_STATE_CHOOSING && !s->exiting && c->state == CURSOR_CHOOSING
                && f->count > 1) {
            u16 pressed = PAD_PRESSED(side) & (PAD_L1 | PAD_R1);
            if (pressed == PAD_L1 || pressed == PAD_R1) {
                int n = f->count;
                st.variant[side] = (u8)((st.variant[side] + (pressed == PAD_R1 ? 1 : n - 1)) % n);
                st.switched[side] = now | 1;
                LoadImage2(number_rect, st.number_clut);
                Sfx_Play(SFX_SWITCH, -1, -1, -1);
            }
        }
        v = current(side, object);
        if (st.cursor_state[side] == CURSOR_CHOOSING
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
        if (s->state == SELECT_STATE_CHOOSING && !s->exiting && c->state == CURSOR_CHOOSING
                && f->count > 1)
            draw_cluster(side, now, v, st.variant[side] + 1);
    }
    if (s->state == SELECT_STATE_EXIT_FADE) {
        if (!st.applied)
            apply_identities();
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

/* FIRST GROOVE beneath the name: x, y = the name box's unscaled top left (after dx/dy);
 * scale = NameLabel_Draw's final scale. Drawn with the name's own CLUT (command-mode row
 * included) and PlayerPanel_Draw's shade rule (0x20 when the object cannot be chosen), so it
 * takes the name's colours and dimming. */
static void label(int side, int object, int x, int y, int scale)
{
    const SelectNameLabel *lab;
    const SelectVariant *v;
    int w, h, sh, bottom, lw, lh, cx;
    u8 shade = SCREEN.selectable_mask >> object & 1 ? 0x80 : 0x20;
    u16 clut;

    if ((unsigned)object >= 24)
        return;
    v = current(side, object);
    if (!v || !(v->flags & VARIANT_FIRST_GROOVE))
        return;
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
    bottom += LABEL_GAP;
    if (bottom + lh > SAFE_BOTTOM + 1)
        bottom = SAFE_BOTTOM + 1 - lh;                /* one-line names: the gap gives way */
    PolyFT4_DrawRect(shade, shade, shade, cx - (lw >> 1), bottom,
                     cx - (lw >> 1) + lw, bottom + lh, LABEL_U, LABEL_V, clut,
                     LABEL_W, LABEL_H, LABEL_TPAGE, scale == 0x1000 ? 0 : 1,
                     (u32 *)((u8 *)ORDERING_TABLE + 0x50));
}

__attribute__((section(".header"), used))
const VariantPackage variant_package = {
    VARIANT_MAGIC, frame, label, variant_families, variant_table, (unsigned char *)&st,
};
