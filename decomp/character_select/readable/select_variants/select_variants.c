/*
 * select_variants.c -- NEW CE CODE (not a decompilation): character-select variants.
 *
 * Each select icon is a family; L1/R1 cycle the highlighted family's variants (costumes and
 * game versions) from a data-driven registry (tools/select_variants.json -> registry.c, built by
 * tools/select_variants.py). Shows a two-digit variant number that fades after the last switch,
 * a persistent L1/R1 hint while a family with several variants is highlighted, and the shared
 * "1st Groove" label beneath the name of every BAG1 variant and over the stage-select preview of
 * every BAG1 stage. Both players are independent. Whether a label is drawn comes only from origin
 * metadata in the registry (variant `game`, stage `game`), never from character or stage ids.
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
#define POOL_PORT_BIT    24      /* select_pool.c POOL_PORT: the 1st Groove variant of family object k
                                  * has pool bit 24 + k (Heat 24, Strike 25; 2026-11-02) */
#define POOL_PORTS       (0xFFu << POOL_PORT_BIT)
#define SELECT_OBJECTS   ((volatile u8 *)LINKED_SELECT_OBJECTS)
#define POOL_ENTRIES     ((const u8 *)LINKED_POOL_ENTRIES)     /* {object, route}[8], tools/port_registry.py */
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
/* The number's palette: NUMBER_SOURCE with the STP bit on every visible entry (the font CLUT has
 * STP only on its last entry, so blend modes would barely touch the glyphs), uploaded to a free
 * CLUT row at (944, 440). Font_DrawText reaches it as palette 16 + 200: palettes >= 16 take the
 * CLUT column of g_FontSheets[1] (944, 240) but keep the glyph page of g_FontSheets[0]. */
#define NUMBER_CLUT_X    944
#define NUMBER_CLUT_Y    440
#define NUMBER_PALETTE   (16 + (NUMBER_CLUT_Y - 240))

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
#define CE_MARKER        RAM(u8, LINKED_CE_MARKER)   /* 0 select, 2 Debug Stage Select, 4 pool editor */
#define SIN_TABLE        ((const s16 *)LINKED_SIN_TABLE)
#define STAGE_PANEL      ((const SelectMotion *)0x80096F74)   /* g_PanelSlot[2] */
#define STAGE_PREVIEW    ((const TimSprite *)0x800964F0)      /* StagePreviewSprites[0]: the panel's slot */
#define STAGE_RING       ((const s8 *)0x800960F8)             /* StageRing_StageIds[ring slot] */
#define STAGE_IDS        32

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
    u16 number_clut[16];
    u16 portrait_clut[256];    /* VARIANT_SWAP_RB fixture CLUT */
    s8  stage_timer;           /* stage cursor anim_timer seen last frame (stage label shake) */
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

/* NEW CE: Gas-O's supplied portrait TIM (152x240 8bpp) in row 212 (tools/select_variants.py GASO_PORTRAIT). 2026-11-03. */
#define GASO_PORTRAIT          0x800DD000u
#define GASO_PORTRAIT_RECORD   21

/* Portrait key: record, plus 0x80 for the red/blue fixture CLUT. */
static int portrait_key(int object, const SelectVariant *v)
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

/* Portrait_Upload (80092100) with the variant's image. */
static void upload_portrait(int side, int key)
{
    TimSprite *slot = &PORTRAITS[side], *img = &PORTRAITS[key & 0x1F];
    const void *clut = img->clut_data;
    const void *pixels = img->pixel_data;
    int i;

    /* NEW CE asset: both Heat versions share the supplied art. The row is
     * loaded before the native update; never alter the retail archive or descriptor. */
    if ((key & 0x1F) == 0) {
        clut = (const void *)0x800D0014;
        pixels = (const void *)0x800D0220;
    }
    /* NEW CE asset: Gas-O's supplied art replaces his record's inherited image the same way. */
    if ((key & 0x1F) == GASO_PORTRAIT_RECORD) {
        clut = (const void *)(GASO_PORTRAIT + 0x14);
        pixels = (const void *)(GASO_PORTRAIT + 0x220);
    }

    slot->w = 152;
    slot->h = 240;
    slot->pixel_rect[2] = 76;
    slot->pixel_rect[3] = 240;
    LoadImage(slot->pixel_rect, pixels);
    if (key & 0x40) {
        for (i = 0; i < 256; i++)
            st.portrait_clut[i] = 0;  /* every index transparent, including the prior portrait */
        clut = st.portrait_clut;
    } else if (key & 0x80) {
        const u16 *src = clut;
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
 * up both sides, a confirmed variant with identity >= 0 replaces the stored id. The native mirror
 * rule compares select objects, so two variants of one family (BAG2 Heat and BAG1 Heat) would have
 * one costume flipped although they are different characters (2026-11-02): when an identity was
 * applied on either side, both sides of that family get the costume their variant chose, and only
 * two equal final (id, costume) pairs flip the later player's costume, as the native rule does. */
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
    if (!own)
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
    if ((unsigned)id >= STAGE_IDS || STAGE_RING[(u8)c->index] != id || !(stage_flags[id] & VARIANT_FIRST_GROOVE))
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

static int pool_entries(const SelectFamily *f, int upto)
{
    int i, n = 0;
    for (i = 0; i <= upto; i++)
        n += pool_entry(f, i);
    return n;
}

/* The pool entry of an identity (its route value), or -1. */
static int pool_entry_of(int identity)
{
    int k;
    for (k = 0; k < 8; k++)
        if (POOL_ENTRIES[k * 2 + 1] == identity)
            return k;
    return -1;
}

/* The pool bit of the entry the side shows. */
static u32 pool_bit(int side, int object)
{
    const SelectVariant *v = current(side, object);
    int k = v && v->identity >= 0 ? pool_entry_of(v->identity) : -1;
    return 1u << (k >= 0 ? POOL_PORT_BIT + k : object);
}

/* The pool editor, before the native update (moved here from select_pool.c, 2026-11-02, to share
 * the variant state). X or Circle adds or removes the entry under the cursor; Triangle leaves only
 * while the pool is not empty. An icon is lit while any of its entries is in the pool; the portrait
 * and name dim by the entry shown. */
static void pool_frame(u32 (*load)(void), void (*store)(u32))
{
    SelectScreenState *s = &SCREEN;
    int side = ACTIVE_SIDE, object, n;
    SelectCursor *c = &CURSORS[side];
    SelectIcon *icon = ICON_GROUP->icon;
    u32 pool = load(), bit, allowed = s->unlocked_mask | POOL_PORTS;
    u32 lit;
    u16 pressed;

    /* LoadUnlocks supplies the normal unlocked roster, including added dancers. */
    if (s->state == SELECT_STATE_SETUP_CURSORS
            && ((u32)PLAYER_CHAR(side) >= 24 || !(s->unlocked_mask >> PLAYER_CHAR(side) & 1)))
        PLAYER_CHAR(side) = 0;
    PAD_PRESSED(side ^ 1) = 0;
    object = c->index;
    if (!s->exiting && c->state == CURSOR_CHOOSING) {
        pressed = PAD_PRESSED(side);
        bit = pool_bit(side, object);
        if ((pressed & (0x0040 | 0x0020)) && (s->unlocked_mask >> object & 1)) {
            pool ^= bit;
            store(pool);
            Sfx_Play(pool & bit ? SFX_POOL_ADD : SFX_POOL_REMOVE, -1, -1, -1);
        }
        pressed &= PAD_POOL_KEEP;
        if (!(pool & allowed))
            pressed &= ~PAD_TRIANGLE_;
        PAD_PRESSED(side) = pressed;
    }
    pool &= allowed;
    lit = pool & s->unlocked_mask;
    for (n = 0; n < 24; n++) {
        const SelectFamily *f = &variant_families[n];
        int i;
        for (i = 0; i < f->count; i++)
            if (pool_entry(f, i) && variant_table[f->first + i].identity >= 0) {
                int k = pool_entry_of(variant_table[f->first + i].identity);
                if (k >= 0 && (pool >> (POOL_PORT_BIT + k) & 1))
                    lit |= 1u << n;
            }
        icon[n].shade = lit >> n & 1 ? 0x80 : POOL_DIM;
    }
    /* Portrait and name follow the entry under the cursor. */
    s->selectable_mask = pool_bit(side, object) & pool ? lit | 1u << object : lit & ~(1u << object);
}

static void frame(void)
{
    SelectScreenState *s = &SCREEN;
    int side, debug, in_pool, screen_changed = st.screen_state != (u8)s->state;
    u32 now = VSync(-1);

    if (screen_changed)
        upload_assets();
    st.screen_state = (u8)s->state;
    debug = CE_MARKER == 2 || CE_MARKER == 3;        /* Debug Stage Select (3 once it exits) */
    in_pool = CE_MARKER == 4;                        /* the pool editor shares all of this */
    if (CE_MARKER != 0 && !debug && !in_pool)
        return;
    stage_label();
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
                && (in_pool ? pool_entries(f, f->count - 1) > 1 : f->count > 1)
                && !(debug && side && CURSORS[0].state != CURSOR_DECIDED)) {
            /* Debug Stage Select: controller 1 for P1, then (once P1 decided) for P2 */
            u16 pressed = PAD_PRESSED(debug ? 0 : side) & (PAD_L1 | PAD_R1);
            if (pressed == PAD_L1 || pressed == PAD_R1) {
                int n = f->count, k, step = pressed == PAD_R1 ? 1 : n - 1, i = st.variant[side];
                /* Dance View (game type 4) has no route for added character ids (Pinky and Gas-O
                 * are not offered there either): skip variants with their own identity. */
                for (k = 0; k < n; k++) {
                    i = (i + step) % n;
                    if (in_pool ? pool_entry(f, i)
                                : GAME_TYPE != 4 || variant_table[f->first + i].identity < 0)
                        break;
                }
                st.variant[side] = (u8)i;
                st.switched[side] = now | 1;
                LoadImage2(number_rect, st.number_clut);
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
        if (s->state == SELECT_STATE_CHOOSING && !s->exiting && c->state == CURSOR_CHOOSING
                && (in_pool ? pool_entries(f, f->count - 1) > 1 : f->count > 1)
                && !(debug && side && CURSORS[0].state != CURSOR_DECIDED))
            draw_cluster(side, now, v, in_pool ? pool_entries(f, st.variant[side]) : st.variant[side] + 1);
    }
    if (s->state == SELECT_STATE_EXIT_FADE && !in_pool) {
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

/* 1st Groove beneath the name: x, y = the name box's unscaled top left (after dx/dy);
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
    bottom += LABEL_GAP - ((LABEL_RAISE * scale) >> 12);
    if (bottom + lh > SAFE_BOTTOM + 1)
        bottom = SAFE_BOTTOM + 1 - lh;                /* one-line names: the gap gives way */
    PolyFT4_DrawRect(shade, shade, shade, cx - (lw >> 1), bottom,
                     cx - (lw >> 1) + lw, bottom + lh, LABEL_U, LABEL_V, clut,
                     LABEL_W, LABEL_H, LABEL_TPAGE, scale == 0x1000 ? 0 : 1,
                     (u32 *)((u8 *)ORDERING_TABLE + 0x50));
}

__attribute__((section(".header"), used))
const VariantPackage variant_package = {
    VARIANT_MAGIC, frame, label, variant_families, variant_table, (unsigned char *)&st, stage_previews,
    pool_frame,
};
