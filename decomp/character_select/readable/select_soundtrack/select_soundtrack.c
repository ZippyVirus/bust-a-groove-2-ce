/*
 * select_soundtrack.c -- NEW CE CODE (not a decompilation), 2026-11-18: Options > SOUND OPTION > SOUNDTRACK on the
 * character-select screen (CE marker 5). User request and design: notes/soundtrack_menu_20261118/PLAN.md s1, s4.5-4.7.
 *
 * The screen is the CHARACTER POOL editor's select (CE_Pool_SelectUpdate treats marker 5 as the editor: pad ownership,
 * exit to Options; CharacterSelect_LoadUnlocks / IconGrid_Initialize give it the editor's roster), with:
 *   - lighting: an entry is lit when it has two or more songs (tools/soundtrack_songs.json owners); L1/R1 offer only
 *     such entries (the variant package asks offered()); a family with none is dark and Cross does nothing on it;
 *   - Cross/Circle on a lit entry: the stats card keeps its size (user, 2026-11-18: it does not grow), its stats fade, the name
 *     and prompts hide (the `card` byte gates Profile_Draw and NameLabel_Draw, select_panels.c) and the entry's song
 *     titles appear as a list: the arcade titles of the match intro HUD (VRAM bands of HUD pack children 11/12,
 *     uploaded by Soundtrack_SelectPreload before row 212 loads, tools/select_soundtrack.py), focus centred, the others
 *     smaller and darker, Up/Down scroll smoothly; a title wider than the card scrolls sideways after a rest;
 *   - the arcade music note is the cursor and bounces on the beat of the music playing (the select music, or the song
 *     Square previews; Square again on that song stops it; the confirm sound first, the track a few frames later);
 *   - Cross opens the bar under the focused title: a bar whose fill (0..100) is the version's weight, moved freely
 *     with Left/Right (no snapping); Cross or Triangle closes it; Triangle (or Circle) closes the list;
 *   - leaving the screen (Triangle on the grid) saves to the memory card at the dark frame of the exit fade when a
 *     weight changed (MemCard_ProbeRetry / MemCard_SaveRetry, as Controller Remap's commit).
 * Weights live in the save tail (Song_Ram + 4, decomp/main_executable/c_build/soundtrack_pick.c): byte [1 + slot],
 * bit 7 set = a weight in bits 0..6, else the registry default.
 *
 * Built by tools/select_soundtrack.py into the select extras row at SOUNDTRACK_PACKAGE_ADDR; linked addresses come from
 * the generator (this package is outside the relinked modules).
 */
#include "../bag2_select_types.h"
#include "../select_variants/select_variants.h"
#include "select_soundtrack.h"

typedef struct { s8 object, identity; u8 first, count; } StList;
typedef struct { u8 track, slot, title, tag, deflt, beat; } StSong;   /* beat: st_beats index (6 bytes since 2026-11-19) */
typedef struct { u16 first, len; } StBeat;                           /* XA ticks, 8.8 */
typedef struct { u8 width, u, tpage, w; } StTitle;
#include "soundtrack_data.h"                /* generated: st_lists, st_songs, st_titles, tag/label strings */

/* ===== Editable controls =============================================== */
#define CARD_Y          0x4B     /* Profile_Draw's card; the list stays inside it (user, 2026-11-18: no vertical growth) */
/* The card's tint, modulating the retail light-blue card (~#ACD8E8) to a deep violet (~#3C2366): opposite the yellow note,
 * clear under the cyan titles and both bar greens (user, 2026-11-18; restored by the user 2026-11-19 after the blue
 * violet of the portrait backdrop, #6477C0, modulation 0x4A/0x46/0x6A; deep blue and lavender before). */
#define CARD_R          0x2C
#define CARD_G          0x15
#define CARD_B          0x38
#define OPEN_FRAMES     8        /* the native panel animation length */
#define CAP             10       /* card frame rows kept unscaled at top and bottom */
#define INSET           6        /* card border to content */
#define NOTE_GAP        5
#define ROW_STEP        22       /* list rows, centre to centre (16-row titles, 6 rows between) */
#define TITLE_SCALE     0x100    /* 8.8: the focused title's size: as in the match (user, 2026-11-18: same size and resolution
                                    as the match intro; 0.7 was unreadable, 1.5 blurry and pixely) */
#define X_STRETCH       0x100    /* 8.8 width per size unit. Texel for texel, as the match intro draws it: measured on the
                                    emulator output, a select dot is ~5 % wider than a match dot (1.96 vs 1.87 px), and any
                                    fractional scale blurs the arcade lettering (1.25 / 1.5 / 0.84 all did) */
#define ROW_DIM         0x68     /* 8.8 of the focus's brightness for the other rows (darker, not smaller) */
#define DIM             0x60     /* the list's brightness while browsing the grid (user: darkened unless selecting) */
#define ARROW_ROOM      8        /* rows kept at the top and bottom of the card for the scroll arrows */
#define SHADOW          0x50     /* right-edge shadow of a cut-off title: subtractive strength at the edge (of 0xFF) */
#define SHADOW_H        6        /* half its height: 12 rows on the lettering's ink, thinner than the 16-row strip (user) */
#define SHADOW_W        14       /* its width; it weakens as the text end nears the edge, gone once it is inside */
#define TAG_GAP         3        /* texels between a title and its US / JP / KR tag in the scrolling strip */
#define NOTE_SCALE      0x100    /* 8.8: the music note cursor's size: native 26 x 16, as in the match */
#define NOTE_W          (SONG_NOTE_W * NOTE_SCALE >> 8)
#define NOTE_H          (SONG_NOTE_H * NOTE_SCALE >> 8)
#define MARQUEE_REST    120      /* frames on a too-wide title before it scrolls */
#define MARQUEE_END     60       /* frames at its end before it returns */
#define BAR_W           100      /* the bar: one weight unit per pixel */
#define BAR_H           6        /* thin, rounded ends (user, 2026-11-18): the note on it is the cursor */
#define BAR_ROOM        28       /* rows the opened bar and its labels add under the focused title */
#define BAR_DELAY       4        /* frames the room takes to open before the bar draws in */
#define BAR_GROW        10       /* frames the bar takes to draw in from left to right; then the note jumps onto it */
#define HINT_ROW        214      /* the controller hint's top row (the variant hint's text sits at 219) */
#define LABEL_GAP       6        /* rows between the bar and its end labels (clear of the note riding on the bar) */
#define LABEL_INSET     2        /* the labels' inset from the bar's two ends, the same at both */
#define START_DELAY     12       /* frames from the confirm sound to the preview's start, so it is heard whole (user) */
#define POOL_DIM        0x30     /* icon brightness of a dark entry (the pool editor's) */
#define SFX_MOVE        0x200
#define SFX_OK          0x201
#define DARK_GREEN      0x004000 /* the flashing command bar's colours (timing_display.c, CLUT rows 67/66) */
#define LIGHT_GREEN     0x00D850
/* ===== End of editable controls ======================================== */

#define RAM(type, addr)  (*(volatile type *)(addr))
#define SCREEN           (*(SelectScreenState *)0x80096CBC)
#define CURSORS          ((SelectCursor *)0x80096EFC)
#define ICONS            (((SelectIconGroup *)0x80097000)->icon)
#define CARD_SPRITE      ((const TimSprite *)0x80096970)       /* SelectUiSprites[7] */
#define PRIM_NEXT        RAM(u32 *, 0x80052E10)
#define OT(off)          ((u32 *)((u8 *)RAM(u32 *, LINKED_ORDERING_TABLE) + (off)))
#define PAD_HELD(s)      RAM(u16, LINKED_PAD + (s) * 8)
#define PAD_PRESSED(s)   RAM(u16, LINKED_PAD + 2 + (s) * 8)
#define ACTIVE_SIDE      RAM(s8, LINKED_ACTIVE_SIDE)
#define CE_MARKER        RAM(u8, LINKED_CE_MARKER)
#define XA_TRACK         RAM(s16, LINKED_XA_TRACK)
#define XA_CLOCK         RAM(s32, LINKED_XA_CLOCK)
#define SAVE             ((u8 *)LINKED_SAVE)
#define TAIL             ((u8 *)(SONG_RAM + 4))               /* [0] marker, [1 + slot] */
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define PAD_TRIANGLE 0x0010
#define PAD_CIRCLE 0x0020
#define PAD_CROSS 0x0040
#define PAD_SQUARE 0x0080
#define PAD_SELECT 0x0100
#define PAD_START 0x0800

int  Font_DrawText(u8 r, u8 g, u8 b, s16 x, s16 y, u16 palette, int semi, s16 font, const char *text);
void Sfx_Play(int id, int a, int b, int c);
int  PolyFT4_DrawRect(u8 r, u8 g, u8 b, s16 x0, s16 y0, s16 x1, s16 y1, u8 u, u8 v, u16 clut,
                      u8 tw, u8 th, u16 tpage, int semi, u32 *ot);
int  Xa_Play(int track, int flag);
void Xa_StopNow(void);
void Xa_SeekFile(int track);
void Xa_ApplyTrackVolume(int track);
int  MemCard_ProbeRetry(int port);
int  MemCard_SaveRetry(int port);
int  LoadImage(const s16 *rect, const void *pixels);   /* 80048234 PsyQ LIBGPU (RECT: x, y, w, h) */
int  DrawSync(int mode);                              /* 80047F88 */

enum { GRID, OPENING, LIST, BAR, CLOSING };

#define NOINLINE __attribute__((noinline))
#define GAP(name) __attribute__((noinline, section(".text.gap." name)))   /* placed in a small row-212 gap */

static struct {
    int ui, t, list, inited, saved, bar_t, start_t, repeat, hold;   /* start_t: frames until `preview` starts, 0 none */
    int focus, preview;            /* preview: the track Square plays, -1 none */
    int pos;                       /* list position, 8.8 rows, eases toward focus */
    int marquee, marquee_wait;
    int value;                     /* the bar, 8.8 weight units */
    u8  snapshot[SONG_TAIL_SIZE];  /* the tail on entry: save only when it changed */
    int shown;                     /* the hovered entry's list (grid preview), -1 none */
} st;

/* The variant a side shows (frame_body keeps it): its identity, or -1. */
static NOINLINE int shown_identity(int side, int object)
{
    const VariantPackage *p = VARIANT_PACKAGE;
    const SelectFamily *f = &p->families[object];
    if (p->magic != VARIANT_MAGIC || !f->count)
        return -1;
    return p->variants[f->first + (p->state[2 + side] == object ? p->state[4 + side] : 0)].identity;
}

/* The list of a select entry (identity -2: any entry of the family), or -1. */
static GAP("i") int list_of(int object, int identity)     /* gap: 2026-11-19, the songs' tempos */
{
    int k;
    for (k = 0; k < ST_LISTS; k++)
        if (st_lists[k].object == object && (identity == -2 || st_lists[k].identity == identity))
            return k;
    return -1;
}

static GAP("d") int offered(int object, int identity)     /* gap: 2026-11-19 (variant package pointer) */
{
    return list_of(object, identity) >= 0;
}

static GAP("b") void sfx(int id)     /* gap: 2026-11-19 */
{
    Sfx_Play(id, -1, -1, -1);
}

/* A song's weight as the picker reads it (soundtrack_pick.c): bit 7 = explicit, else the registry default. */
static GAP("e") int weight(const StSong *s)      /* gap: 2026-11-18, the arcade songs' data */
{
    int b = TAIL[1 + s->slot];
    return b & 0x80 ? b & 0x7F : s->deflt;
}

/* No Xa_SeekFile before the start (2026-11-18): its CdlSeekL waits for the seek to finish (CdControlB, ~20 frames
 * measured frame by frame), and the whole select froze meanwhile; Xa_Play's CdlReadS seeks to the file by itself. */
static GAP("b") void play(int track)
{
    Xa_StopNow();
    Xa_ApplyTrackVolume(track & 0xFF);
    Xa_Play(track, 0);              /* 0x100: an exact track, past the per-scene song choice (Song_XaHook) */
}

static GAP("f") void save(void)
{
    if (MemCard_ProbeRetry(0) != 0)
        return;                     /* no card or an unusable one: the weights stay in RAM */
    if (!TAIL[0]) {                 /* first save of a tail: free the retired TWEAKS > SOUNDTRACK bits */
        SAVE[0x47] &= 0xF0;
        SAVE[0x3B] &= 0xF0;
        TAIL[0] = 1;
    }
    SAVE[0x10] = RAM(u8, LINKED_SOUND_MODE);              /* as SAVE DATA and Controller Remap do */
    *(u16 *)(SAVE + 0x12) = RAM(u8, LINKED_BGM_VOLUME);
    *(u16 *)(SAVE + 0x14) = RAM(u16, LINKED_SE_VOLUME);
    MemCard_SaveRetry(0);
}

static GAP("b") void strip(int side, int keep)     /* gap: 2026-11-18 */
{
    PAD_PRESSED(side) &= keep;
    PAD_HELD(side) &= keep;
}

static GAP("e") void set_ui(int ui)     /* gap: 2026-11-19 */
{
    st.ui = ui;
    st.t = st.bar_t = st.hold = 0;
    sfx(SFX_OK);
}

static GAP("c") void stop_preview(void)
{
    if (st.preview >= 0 && (!st.start_t || XA_TRACK != 13))   /* a pending start from the select music: nothing to stop */
        play(13);
    st.preview = -1;
    st.start_t = 0;
}

/* Exit: save at the fully dark frame of the fade when a weight changed. */
static GAP("b") void leaving(void)
{
    int k;
    st.ui = GRID;
    if (SCREEN.fade_timer >= 16 && !st.saved) {
        st.saved = 1;
        for (k = 0; k < SONG_TAIL_SIZE; k++)
            if (st.snapshot[k] != TAIL[k]) {
                save();
                break;
            }
    }
}

/* The grid: lighting (two or more songs), and Cross/Circle on a lit entry opens its list. */
static GAP("b") void grid(int side, int pressed)
{
    SelectScreenState *s = &SCREEN;
    SelectCursor *c = &CURSORS[side];
    int ident = shown_identity(side, c->index), lit = 0, n, k;
    for (n = 0; n < 24; n++) {
        int on = (s->unlocked_mask >> n & 1) && list_of(n, n == c->index ? ident : -2) >= 0;
        ICONS[n].shade = on ? 0x80 : POOL_DIM;
        lit |= on << n;
    }
    s->selectable_mask = lit;
    k = list_of(c->index, ident);
    if (k != st.shown) {                    /* the card previews the hovered entry's list from its top (user) */
        st.shown = k;
        st.focus = st.pos = st.marquee = st.marquee_wait = 0;
        if (k >= 0)
            st.list = k;
    }
    if (c->state == CURSOR_CHOOSING && (pressed & (PAD_CROSS | PAD_CIRCLE)) && (lit >> c->index & 1) && k >= 0)
        set_ui(OPENING);
    strip(side, ~(PAD_CROSS | PAD_CIRCLE | PAD_START | PAD_SELECT | PAD_SQUARE));
}

static void update(void)
{
    SelectScreenState *s = &SCREEN;
    int side = ACTIVE_SIDE, k, pressed, held;
    const StList *l = &st_lists[st.list];

    if (!st.inited) {
        for (k = 0; k < SONG_TAIL_SIZE; k++)
            st.snapshot[k] = TAIL[k];
        st.preview = -1;
        st.shown = -2;
        st.inited = 1;
    }
    PAD_PRESSED(side ^ 1) = 0;
    PAD_HELD(side ^ 1) = 0;
    /* Any track that ends: the select music again, before CharacterSelect_Update reads -1 as "leave". */
    if (XA_TRACK == -1 && !s->exiting) {
        st.preview = -1;
        st.start_t = 0;
        play(13);
    }
    if (st.start_t && !--st.start_t)            /* the confirm sound has played: now the preview */
        play(0x100 | st.preview);
    if (s->exiting) {
        leaving();
        return;
    }
    pressed = PAD_PRESSED(side);
    held = PAD_HELD(side);
    if (st.ui == GRID) {
        grid(side, pressed);
        SOUNDTRACK->open = 0;            /* the name and the variant hint stay */
        SOUNDTRACK->card = 0x80;         /* no stats on this screen: the card holds the song list (user) */
        return;
    }
    strip(side, 0);                 /* the grid and the native exit do not react while the panel is up */
    SOUNDTRACK->open = 1;
    if (st.ui == OPENING || st.ui == CLOSING) {
        k = ++st.t;
        if (k >= OPEN_FRAMES) {
            st.t = OPEN_FRAMES;
            st.ui = st.ui == CLOSING ? GRID : LIST;
        }
        return;
    }
    if (st.ui == LIST) {
        int step = 0;
        if (pressed & (PAD_UP | PAD_DOWN))
            step = st.repeat = 0, step = pressed & PAD_UP ? -1 : 1;
        else if ((held & (PAD_UP | PAD_DOWN)) && ++st.repeat > 18 && !(st.repeat & 3))   /* held: repeat */
            step = held & PAD_UP ? -1 : 1;
        else if (!(held & (PAD_UP | PAD_DOWN)))
            st.repeat = 0;
        if (step && (unsigned)(st.focus + step) < l->count) {
            st.focus += step;
            st.marquee = st.marquee_wait = 0;
            sfx(SFX_MOVE);
        }
        k = st_songs[l->first + st.focus].track;
        if (pressed & PAD_SQUARE) {                         /* Square alone: play, again on that song stop (user) */
            sfx(SFX_OK);                                    /* first; the track follows START_DELAY frames later */
            if (st.preview == k) {
                stop_preview();
            } else {
                st.preview = k;
                st.start_t = START_DELAY;
            }
        } else if (pressed & PAD_CROSS) {
            st.value = weight(&st_songs[l->first + st.focus]) << 8;
            set_ui(BAR);
        } else if (pressed & (PAD_TRIANGLE | PAD_CIRCLE)) { /* Triangle closes the list as before PLAY/STOP; Circle too */
            stop_preview();
            set_ui(CLOSING);
        }
        return;
    }
    /* BAR: free movement, a slow start that speeds up while held, no fixed steps. */
    k = held & PAD_LEFT ? -1 : held & PAD_RIGHT ? 1 : 0;
    if (st.bar_t < BAR_DELAY + BAR_GROW)    /* the room opens, the bar draws in, the note jumps (draw) */
        st.bar_t++;
    if (k) {
        int speed = 24 + st.hold * 6;
        st.hold++;
        st.value += k * (speed > 640 ? 640 : speed);
        if (st.value < 0)
            st.value = 0;
        if (st.value > 100 << 8)
            st.value = 100 << 8;
        TAIL[1 + st_songs[l->first + st.focus].slot] = 0x80 | ((st.value + 0x80) >> 8);   /* no shake (user) */
    } else {
        st.hold = 0;
    }
    if (pressed & (PAD_CROSS | PAD_TRIANGLE)) {
        st.ui = LIST;
        sfx(SFX_OK);
    }
}

/* ---------------------------------------------------------------- drawing */

static GAP("f") u32 *prim(int words, u32 *ot)     /* gap: 2026-11-18 */
{
    u32 *p = (u32 *)PRIM_NEXT;
    PRIM_NEXT = p + words + 1;
    p[0] = (u32)words << 24 | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000u) | ((u32)p & 0xFFFFFF);
    return p;
}

/* Rows 240..255 (title bands A and B) end at their page's edge, where a polygon's v cannot reach 256: the texture
 * window maps v 0..15 onto them (timing_display.c TWIN_ROWS). Linked around a group: set last, reset first. */
static GAP("e") void window(u32 *ot, u32 word)     /* gap: 2026-11-18 */
{
    prim(1, ot)[1] = word;
}
#define TWIN_ROWS 0xE20F03C0u
#define TWIN_OFF  0xE2000000u

static GAP("c") void flat_rect(int x0, int y0, int x1, int y1, u32 bgr, u32 *ot)   /* POLY_F4, corners x0,y0 x1,y1 */
{
    u32 *p = prim(5, ot);
    p[1] = 0x28000000u | bgr;
    p[2] = (u32)(u16)x0 | (u32)y0 << 16;
    p[3] = (u32)(u16)x1 | (u32)y0 << 16;
    p[4] = (u32)(u16)x0 | (u32)y1 << 16;
    p[5] = (u32)(u16)x1 | (u32)y1 << 16;
}

/* The card frame stretched to rows top..bottom: the caps unscaled, the middle rows scaled. */
static GAP("c") void card(int x, int top, int bottom)
{
    const TimSprite *f = CARD_SPRITE;
    int part, y0, y1, v, h;
    for (part = 0; part < 3; part++) {
        y0 = part == 0 ? top : part == 1 ? top + CAP : bottom - CAP;
        y1 = part == 0 ? top + CAP : part == 1 ? bottom - CAP : bottom;
        v = part == 0 ? 0 : part == 1 ? CAP : f->h - CAP;
        h = part == 1 ? f->h - 2 * CAP : CAP;
        PolyFT4_DrawRect(CARD_R, CARD_G, CARD_B, x, y0, x + f->w, y1, f->u, f->v + v, f->clut, f->w, h, f->tpage, 0, OT(0x78));
    }
}

/* A texture strip drawn as the match intro draws its lettering (timing_display.c fade_sprite): the coverage mask (the
 * CLUT row below the colour row) subtracted, then the coverage-scaled colour added, both modulated by a (0x80: exactly
 * the opaque look; less fades into the card). Drawn opaque, the coverage colours left a dark fringe on every edge
 * texel: the "pixelated" look (user, 2026-11-18). v 0..SONG_H under the TWIN_ROWS window. */
static GAP("g") void blend2(int x0, int y0, int x1, int y1, int u, int tw, int clut, int tpage, int a, u32 *ot)
{
    /* the mask always at full strength, the colour at a: below 0x80 the lettering darkens (user: darkened unless
     * selecting) instead of fading into the card */
    PolyFT4_DrawRect(a, a, a, x0, y0, x1, y1, u, 0, clut, tw, SONG_H, tpage, 2, ot);         /* additive, drawn second */
    PolyFT4_DrawRect(0x80, 0x80, 0x80, x0, y0, x1, y1, u, 0, clut + 0x40, tw, SONG_H, tpage, 3, ot);   /* mask, first */
}

/* The note at x (left), centre y, pulsing on the beat of the music that plays (the select music by default); the pulse
 * grows it about its centre (user, 2026-11-18: it grew from the bottom left). */
static GAP("d") void note(int x, int y)
{
    int track = XA_TRACK, first = ST_SELECT_FIRST, len = ST_SELECT_BEAT, k, grow = 0, clock = XA_CLOCK << 8;
    u32 *ot = OT(0x68);
    for (k = 0; k < ST_SONGS; k++)
        if (st_songs[k].track == track)
            first = st_beats[st_songs[k].beat].first, len = st_beats[st_songs[k].beat].len;
    if (len > 0 && clock >= first && (k = (clock - first) % len) < 16 << 8)
        grow = ((16 << 8) - k) * 3 >> 12;                   /* 16 ticks after a beat: up to +3 px a side, then settle */
    window(ot, TWIN_OFF);
    blend2(x - grow, y - NOTE_H / 2 - grow, x + NOTE_W + grow, y + NOTE_H / 2 + grow, SONG_U_NOTE, SONG_NOTE_W,
           SONG_CLUT_NOTE, SONG_TPAGE_NOTE, 0x80, ot);
    window(ot, TWIN_ROWS);
}

/* The scroll arrow: Controller Remap's P1/P2 selector arrow (the Japanese select's 12x12 arrow), turned to point up at
 * build time and uploaded beside the title bands with its own CLUT (tools/select_soundtrack.py); flip draws it pointing
 * down. Opaque, one pass. Linked into the titles' slot, inside their TWIN_ROWS window (v relative to rows 240..255). */
static GAP("d") void arrow(int x, int y, int flip)
{
    u32 *p = prim(9, OT(0x70)), v0 = flip ? ST_ARROW_V + 11 : ST_ARROW_V, v1 = flip ? ST_ARROW_V - 1 : ST_ARROW_V + 12;
    p[1] = 0x2C808080u;
    p[2] = (u32)(u16)x | (u32)y << 16;
    p[3] = ST_ARROW_U | v0 << 8 | (u32)ST_ARROW_CLUT << 16;
    p[4] = (u32)(u16)(x + 12) | (u32)y << 16;
    p[5] = (ST_ARROW_U + 12) | v0 << 8 | (u32)ST_ARROW_TPAGE << 16;
    p[6] = (u32)(u16)x | (u32)(y + 12) << 16;
    p[7] = ST_ARROW_U | v1 << 8;
    p[8] = (u32)(u16)(x + 12) | (u32)(y + 12) << 16;
    p[9] = (ST_ARROW_U + 12) | v1 << 8;
}

/* A bar with rounded ends: three stacked rectangles (full height inset 2, two rows less inset 1, four less flush), for
 * h >= 5 and x1 - x0 >= 4. */
static GAP("e") void pill(int x0, int y0, int x1, int h, u32 bgr)
{
    flat_rect(x0 + 2, y0, x1 - 2, y0 + h, bgr, OT(0x6C));
    flat_rect(x0 + 1, y0 + 1, x1 - 1, y0 + h - 1, bgr, OT(0x6C));
    flat_rect(x0, y0 + 2, x1, y0 + h - 2, bgr, OT(0x6C));
}

/* Small text in the stats font at 3/4 size, as CHANGE VARIANT: L1/R1 (soundtrack_preload.c: resident in CE Select
 * Assets and Hooks, linked by tools/select_soundtrack.py; the package had no room). */
void Soundtrack_SmallText(const char *text, int x, int y, int right);
void Soundtrack_Hint(int x, int y, int stop);            /* soundtrack_preload.c: Square PLAY, or Square STOP */
#define small_text Soundtrack_SmallText

/* The bar under the focused title: a thin rounded bar, dark green surround, light green fill from the left to the 8.8
 * value (one unit per pixel), and the music note riding on it as its cursor at the fill's end (user, 2026-11-18: a bar
 * instead of the planned wedge, so the note can be the indicator, with rounded ends). `grown` frames after it opened it
 * draws in from left to right over BAR_GROW frames (after BAR_DELAY), and only then the note jumps onto it (user). It
 * holds still while the value moves (user, 2026-11-18: the shake is gone). Returns 1 once the note is on the bar. */
static GAP("e") int bar(int x0, int y0, int grown)
{
    int v = st.value >> 8, w;
    grown -= BAR_DELAY;
    w = grown <= 0 ? 0 : grown >= BAR_GROW ? BAR_W : BAR_W * grown / BAR_GROW;
    if (w < 4)
        return 0;
    if (v > w)
        v = w;
    if (v >= 4)
        pill(x0, y0, x0 + v, BAR_H, LIGHT_GREEN);
    /* the surround under the fill, in the same slot: a slot's last-linked packet is drawn first. (It was slot byte
     * 0x6E, not word-aligned: the first bar frame faulted and hung the game, runtime 2026-11-18.) */
    pill(x0 - 1, y0 - 1, x0 + w + 1, BAR_H + 2, DARK_GREEN);
    if (w < BAR_W)
        return 0;
    /* under the bar's ends with the same inset at both (user: RARELY / OFTEN, evenly spaced) */
    small_text(ST_LEFT_LABEL, x0 + LABEL_INSET - 1, y0 + BAR_H + LABEL_GAP, 0);   /* -1: the glyphs' blank first column */
    small_text(ST_RIGHT_LABEL, x0 + BAR_W - LABEL_INSET - 1, y0 + BAR_H + LABEL_GAP, 1);   /* measured 2026-11-18 */
    note(x0 + v - NOTE_W / 2, y0 + BAR_H / 2);           /* centred on the bar at the value */
    return 1;
}

/* One piece of a row's strip: texels off..off+w of the strip (at u in tpage), seen through the window skip..skip+avail
 * that starts at screen x; scale 8.8, centre y. */
static GAP("f") void piece(int x, int y, int scale, int shade, int u, int tpage, int off, int w, int skip, int avail)
{
    int a = off > skip ? off : skip, b = off + w < skip + avail ? off + w : skip + avail, x0;
    if (b <= a)
        return;
    u += a - off;
    if (u + b - a > 255)                    /* an 8-bit U: a strip ending at texel 256 wraps to 0 (track 2: 172 + 84) */
        b = a + 255 - u;
    x0 = x + ((a - skip) * scale * X_STRETCH >> 16);
    blend2(x0, y - (SONG_H * scale >> 9), x0 + ((b - a) * scale * X_STRETCH >> 16), y + (SONG_H * scale >> 9), u, b - a,
           SONG_CLUT_TITLE, tpage, shade, OT(0x70));
}

/* The shadow at a cut-off title's edge x1 (user, 2026-11-18): the right edge, or with left the left edge of a scrolled title;
 * rows y - h..y + h: semi-transparent POLY_G4 bands, clear SHADOW_W inside and subtracting k at the edge, with the right corners rounded like the bar's ends (rows inset
 * 2, 1, 0, 1, 2; the bands do not overlap, so nothing is subtracted twice). The E1 word linked after them runs first:
 * subtractive blending (abr 2) and dithering. Every select sprite links its own texture page first, and textured
 * polygons carry theirs, so the changed draw mode does not leak (character_select OT_LINK pairs). */
static NOINLINE void shadow(int x1, int y, int h, int k, int left)
{
    u32 *p, c = (u32)k * 0x010101u, ca = left ? c : 0, cb = left ? 0 : c;
    int i, in, rows, y0 = y - h, xa, xb;
    for (i = 0; i < 5; i++, y0 += rows) {
        in = i < 3 ? 2 - i : i - 2;
        rows = i == 2 ? 2 * h - 4 : 1;
        xa = left ? x1 + in : x1 - SHADOW_W;             /* left: the edge at x1, clear at x1 + SHADOW_W */
        xb = left ? x1 + SHADOW_W : x1 - in;
        p = prim(8, OT(0x6C));
        p[1] = 0x3A000000u | ca;
        p[2] = (u32)(u16)xa | (u32)y0 << 16;
        p[3] = cb;
        p[4] = (u32)(u16)xb | (u32)y0 << 16;
        p[5] = ca;
        p[6] = (u32)(u16)xa | (u32)(y0 + rows) << 16;
        p[7] = cb;
        p[8] = (u32)(u16)xb | (u32)(y0 + rows) << 16;
    }
    window(OT(0x6C), 0xE1000240u);
}

/* A row's strip width in texels: its title, then (same-title entries) TAG_GAP and its tag. */
static GAP("h") int strip_w(const StSong *s)
{
    return st_titles[s->title].w + (s->tag < ST_TAGS ? TAG_GAP + st_tag_w[s->tag] : 0);
}

/* One list row: its strip (the title, and a tagged row's US / JP / KR tag in the same arcade lettering right after it,
 * scrolling with it; user, 2026-11-18) at x (left), centre y, scale 8.8, brightness, `skip` texels scrolled away (the
 * marquee), clipped at clip1. skip < 0: a row away from the focus (shown from its start). A title cut off at clip1 gets
 * a right-edge shadow that weakens as its end nears the edge. */
static GAP("a") void row(const StSong *s, int x, int y, int scale, int shade, int skip, int clip1)
{
    const StTitle *t = &st_titles[s->title];
    int avail, over, lit = skip >= 0;       /* the highlighted title: the only one with shadows (user) */
    if (skip < 0)                           /* the others: from the start, clipped (no fractional shrink) */
        skip = 0;
    avail = ((clip1 - x) << 16) / (scale * X_STRETCH);
    piece(x, y, scale, shade, t->u, t->tpage, 0, t->w, skip, avail);
    if (s->tag < ST_TAGS)
        piece(x, y, scale, shade, st_tag_u[s->tag], ST_TAG_TPAGE, t->w + TAG_GAP, st_tag_w[s->tag], skip, avail);
    over = ((strip_w(s) - skip) * scale * X_STRETCH >> 16) - (clip1 - x);     /* pixels of text past the edge */
    if (lit && over > 0)
        shadow(clip1, y, SHADOW_H, (over < SHADOW_W ? over : SHADOW_W) * SHADOW / SHADOW_W * shade >> 7, 0);
    over = skip * scale * X_STRETCH >> 16;                  /* scrolled: text cut at the left edge (user) */
    if (lit && over > 0)
        shadow(x, y, SHADOW_H, (over < SHADOW_W ? over : SHADOW_W) * SHADOW / SHADOW_W * shade >> 7, 1);
}

/* The card on this screen always holds the hovered entry's song list instead of the stats (user, 2026-11-18): dark
 * while browsing the grid, brightening over OPEN_FRAMES as the list is selected, dark again as it closes. Layout (user):
 * a menu drawn from the top of the card; the note (cursor) beside the focused title; the list scrolls smoothly only
 * when the focus leaves the view, and a bobbing yellow arrow (Controller Remap's P1/P2 arrow, turned) shows that more
 * titles lie above or below. BAR: room opens under the focused title, the bar draws in from left to right, then the note
 * jumps onto it at its value. Every title and the note are drawn texel for texel with the match's two-pass blending. */
static NOINLINE void draw(void)
{
    const TimSprite *f = CARD_SPRITE;
    int x = ACTIVE_SIDE * (0xBC - f->w) + 0xA3, top = CARD_Y, bottom = CARD_Y + f->h, k, lx, rx, gap, focus_y = 0;
    int vt = top + CAP, vh = f->h - 2 * CAP - ARROW_ROOM, target, scroll, grown, lit, a;   /* from the very top (user) */
    const StList *l = &st_lists[st.list];

    if (st.ui == GRID && st.shown < 0)
        return;                                              /* not selectable here: nothing at all (user, 2026-11-18) */
    card(x, top, bottom);                                    /* Profile_Draw draws no stats and no frame here */
    lit = st.ui == OPENING ? st.t : st.ui == CLOSING ? OPEN_FRAMES - st.t : st.ui == GRID ? 0 : OPEN_FRAMES;
    a = DIM + ((0x80 - DIM) * lit >> 3);                     /* the focused title's brightness */
    grown = st.ui == BAR ? st.bar_t : 0;                     /* frames since the bar opened */
    gap = BAR_ROOM * (grown > OPEN_FRAMES ? OPEN_FRAMES : grown) >> 3;
    target = st.pos >> 8;                                    /* scroll (pixels): keep the focus and its bar in view */
    k = st.focus * ROW_STEP;
    if (k < target)
        target = k;
    else if (k + ROW_STEP + gap > target + vh)
        target = k + ROW_STEP + gap - vh;
    k = l->count * ROW_STEP + gap - vh;                      /* never past the list's end; 0 when it all fits */
    if (target > k)
        target = k;
    if (target < 0)
        target = 0;
    st.pos += ((target << 8) - st.pos) >> 2;
    if ((unsigned)((target << 8) - st.pos + 0x100) < 0x200)
        st.pos = target << 8;
    scroll = st.pos >> 8;
    lx = x + INSET + NOTE_W + NOTE_GAP;
    rx = x + f->w - INSET - 2;
    window(OT(0x70), TWIN_OFF);                              /* linked first: runs after the titles */
    for (k = 0; k < l->count; k++) {
        const StSong *s = &st_songs[l->first + k];
        int y = vt + k * ROW_STEP + ROW_STEP / 2 - scroll + (k > st.focus ? gap : 0), skip = -1, w = strip_w(s);
        if (y - SONG_H / 2 < vt - 2 || y + SONG_H / 2 > vt + vh + 2)
            continue;                                        /* only whole rows inside the view */
        if (k == st.focus) {
            focus_y = y;
            skip = lit == OPEN_FRAMES ? 0 : -1;               /* highlighted: marquee and shadows */
            if (lit == OPEN_FRAMES && (w * TITLE_SCALE * X_STRETCH >> 16) > rx - lx) {   /* marquee while selected */
                if (st.marquee_wait < MARQUEE_REST)
                    st.marquee_wait++;
                else if (st.marquee < w - ((rx - lx) << 16) / (TITLE_SCALE * X_STRETCH))
                    st.marquee++;
                else if (++st.marquee_wait > MARQUEE_REST + MARQUEE_END)
                    st.marquee = st.marquee_wait = 0;
                skip = st.marquee;
            }
        }
        row(s, lx, y, TITLE_SCALE, k == st.focus ? a : a * ROW_DIM >> 7, skip, rx);
    }
    k = (XA_CLOCK >> 3) & 3;                                 /* the arrows bob 0 1 2 1 px */
    k = k == 3 ? 1 : k;
    if (scroll > 0)
        arrow(x + f->w / 2 - 6, top + 1 - k, 0);
    if (l->count * ROW_STEP + gap - scroll > vh)
        arrow(x + f->w / 2 - 6, bottom - CAP - 12 + k, 1);
    window(OT(0x70), TWIN_ROWS);                             /* linked last: runs before the titles */
    if (lit < OPEN_FRAMES || !focus_y)
        return;                                              /* no cursor while browsing */
    if (st.ui == LIST)                                       /* where the variant hint is (hidden while a list is open) */
        Soundtrack_Hint(480, HINT_ROW, st.preview == st_songs[l->first + st.focus].track);   /* STOP on the song playing */
    if (!(st.ui == BAR && bar(x + (f->w - BAR_W) / 2, focus_y + ROW_STEP / 2 + (gap - BAR_H) / 2 - 5, grown)))
        note(x + INSET, focus_y);                            /* beside the title until it jumps onto the drawn bar */
}

/* Before CharacterSelect_Update (the variant package's pool_frame). The ordering table is cleared by the frame routine
 * before the state's update (frame_display.c), so the panel's packets can be linked here as well. */
static void frame(void)
{
    update();
    draw();
}

__attribute__((section(".header"), used))
const SoundtrackPackage soundtrack_package = { SOUNDTRACK_MAGIC, frame, offered, 0, 0, { 0, 0 } };
