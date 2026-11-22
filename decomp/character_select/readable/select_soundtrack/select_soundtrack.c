/*
 * select_soundtrack.c -- NEW CE CODE (not a decompilation), 2026-11-18: Options > SOUND OPTION > SOUNDTRACK (CE marker
 * 5). User request and design: notes/soundtrack_menu_20261118/PLAN.md s1, s4.5-4.7; on the stage select since
 * 2026-11-19 (user: the VERSUS stage select with only the blue around it, the stages with more than one song, and the
 * song box forming as the difficulty box does).
 *
 * The screen is loaded as the CHARACTER POOL editor's select (CE_Pool_SelectUpdate treats marker 5 as the editor: pad
 * ownership, exit to Options; CharacterSelect_LoadUnlocks gives it the main select's unlocks), then:
 *   - it goes straight to the stage select (state 3, enter()) in the one-player game type, so the state draws the
 *     stage preview, its name, the heading and the blue, and no dancers, names or VS emblem (select_flow.c); the
 *     stages offered are those with two or more songs (tools/soundtrack_songs.json groups) that the main select has
 *     unlocked; RANDOM is never offered;
 *   - Cross/Circle on a stage: the preview shakes as a decided stage does and the song box opens where the difficulty
 *     box opens (the left panel), full width and growing from its middle over 8 frames (PlayerPanel_DrawCommandMode,
 *     80095070: height h * frame / 8); the stage's song titles appear as a list: the arcade titles of the match intro
 *     HUD (VRAM bands of HUD pack children 11/12, uploaded by Soundtrack_SelectPreload before row 212 loads,
 *     tools/select_soundtrack.py), the others darker, Up/Down scroll smoothly; a title wider than the card scrolls
 *     sideways after a rest;
 *   - the arcade music note is the cursor and bounces on the beat of the music playing (the select music, or the song
 *     Square previews; Square again on that song stops it; the confirm sound first, the track a few frames later);
 *   - Cross opens the bar under the focused title: a bar whose fill (0..100) is the version's weight, moved freely
 *     with Left/Right (no snapping); Cross or Triangle closes it; Triangle (or Circle) closes the list, the box
 *     closing the way it opened;
 *   - leaving the screen (Triangle on the stage select) saves to the memory card at the dark frame of the exit fade
 *     when a weight changed (MemCard_ProbeRetry / MemCard_SaveRetry, as Controller Remap's commit).
 * Weights live in the save tail (Song_Ram + 4, decomp/main_executable/c_build/soundtrack_pick.c): byte [1 + slot],
 * bit 7 set = a weight in bits 0..6, else the registry default.
 *
 * Built by tools/select_soundtrack.py into the select extras row at SOUNDTRACK_PACKAGE_ADDR; linked addresses come from
 * the generator (this package is outside the relinked modules).
 */
#include "../bag2_select_types.h"
#include "../select_variants/select_variants.h"
#include "select_soundtrack.h"

typedef struct { s8 stage, pad; u8 first, count; } StList;          /* one per song group, by stage id (2026-11-19) */
typedef struct { u8 track, slot, title, tag, deflt, beat; } StSong;   /* beat: st_beats index (6 bytes since 2026-11-19) */
typedef struct { u16 first, len; } StBeat;                           /* XA ticks, 8.8 */
typedef struct { u8 width, u, tpage, w; } StTitle;
#include "soundtrack_data.h"                /* generated: st_lists, st_songs, st_titles, tag/label strings */

/* ===== Editable controls =============================================== */
/* Layout (user, 2026-11-19 round 5): the stage select moved up (the preview's top at STAGE_Y; StagePanel_DrawName's
 * name and arrows follow it, tools/select_soundtrack.py layout edits) and the song box opens BELOW it, as wide as the
 * stage preview (186), four titles tall; it grows downward by the bar's room when the bar opens, so a list of four
 * with its bar still fits (no scroll arrows unless a stage has more than four songs). Until 2026-11-19 the box sat
 * left of the preview, the 128-wide card at y 0x4B. */
/* STAGE_Y, the preview's top (retail 79; 37 since round 5, just under the heading band, rows 12..34), comes from
 * tools/select_soundtrack.py (soundtrack_data.h), which also moves the native name and arrows with it. */
#define BOX_Y           116      /* the box's top: under the stage name and its arrows (rows 102..114 since round 8: the name
                                    sits 5 rows under the preview as in retail VERSUS; 112 under rows 98..110 before) */
#define BOX_ROWS        4        /* titles the box shows (user) */
#define BOX_TOP         7        /* box top to the first row */
#define BOX_BOTTOM      6        /* last row to the box bottom (closed: 112..213; with the bar open: ..231, the last line) */
/* The card's tint, modulating the retail light-blue card (~#ACD8E8) to a deep violet (~#3C2366): opposite the yellow note,
 * clear under the cyan titles and both bar greens (user, 2026-11-18; restored by the user 2026-11-19 after the blue
 * violet of the portrait backdrop, #6477C0, modulation 0x4A/0x46/0x6A; deep blue and lavender before). */
#define CARD_R          0x2C
#define CARD_G          0x15
#define CARD_B          0x38
#define OPEN_FRAMES     8        /* the native panel animation length */
#define CAP             10       /* card frame texels kept unscaled at each edge (nine slices since 2026-11-19) */
#define INSET           6        /* card border to content */
#define NOTE_GAP        5
#define ROW_STEP        22       /* list rows, centre to centre (16-row titles, 6 rows between) */
#define TITLE_SCALE     0x100    /* 8.8: the focused title's size: as in the match (user, 2026-11-18: same size and resolution
                                    as the match intro; 0.7 was unreadable, 1.5 blurry and pixely) */
#define X_STRETCH       0x100    /* 8.8 width per size unit. Texel for texel, as the match intro draws it: measured on the
                                    emulator output, a select dot is ~5 % wider than a match dot (1.96 vs 1.87 px), and any
                                    fractional scale blurs the arcade lettering (1.25 / 1.5 / 0.84 all did) */
#define ROW_DIM         0x68     /* 8.8 of the focus's brightness for the other rows (darker, not smaller) */
#define ARROW_W         19       /* the scroll arrow: the stage name's 12x12 arrow turned a quarter (user: the same size as */
#define ARROW_H         8        /* those). Pixels are 0.625 as wide as tall, so 12 rows across = 19 dots, 12 dots = 8 rows */
#define SHADOW          0x50     /* right-edge shadow of a cut-off title: subtractive strength at the edge (of 0xFF) */
#define SHADOW_H        6        /* half its height: 12 rows on the lettering's ink, thinner than the 16-row strip (user) */
#define SHADOW_W        14       /* its width; it weakens as the text end nears the edge, gone once it is inside */
#define TAG_GAP         3        /* texels between a title and its US / JP / KR tag in the scrolling strip */
#define NOTE_SCALE      0x100    /* 8.8: the music note cursor's size: native 26 x 16, as in the match */
#define NOTE_W          (SONG_NOTE_W * NOTE_SCALE >> 8)
#define NOTE_H          (SONG_NOTE_H * NOTE_SCALE >> 8)
#define MARQUEE_REST    120      /* frames on a too-wide title before it scrolls */
#define MARQUEE_END     60       /* frames at its end before it scrolls back (user, 2026-11-19: no jump to the start) */
#define BAR_W           86       /* the bar's track (100 until 2026-11-19 round 6, one unit per pixel: RARELY / OFTEN now
                                    sit beside it, user); the 0..100 weight maps onto the thumb's travel */
#define BAR_H           6        /* thin, rounded ends (user, 2026-11-18): the note on it is the cursor */
#define BAR_ROOM        18       /* rows the opened bar and its labels add under the focused title (28 until 2026-11-19) */
#define BAR_SPEED       0x200    /* 8.8 weight units per frame held: constant, no acceleration (user, 2026-11-19) */
#define BAR_DELAY       4        /* frames the room takes to open before the bar draws in */
#define BAR_GROW        10       /* frames the bar takes to draw in from left to right; then the note jumps onto it */
#define HINT_RIGHT      488      /* the Square PLAY / STOP hint's right end and top: the screen's bottom right corner (user,
                                    2026-11-21: "move the square Play and stop button hint up a few pixels as its touching
                                    the very bottom of the screen, and position it to the bottom corner of the screen when
                                    it appears"; 2 rows under the box's bottom right since round 8, its icon to row 232;
                                    500 touched the screen's right edge at runtime) */
#define HINT_TOP        214      /* icon rows 214..227: 4 rows above the last line shown (231) */
#define VS_HINT_ABOVE   19       /* VERSUS: "Select TRACKS" above the stage preview: its top this many rows above the
                                  * preview's top, the 14-row icon ending 5 rows above it (57..70 at rest), in the free
                                  * band under the heading (user 2026-11-21: "Move the tracks button hint to be above the
                                  * stage image preview"; under the stage name before, rows 153.. at rest) */
#define VS_HINT_END     (256 + 51)   /* VERSUS: the hint's right end, "Select TRACKS" (102 wide) centred under the stage */
#define LABEL_GAP       4        /* dots between the bar's ends and RARELY / OFTEN beside them (round 6, user: at the very
                                    edge of the bar; they were under it) */
#define LABEL_LEFT_W    43       /* RARELY and OFTEN at 3/4 of font 2 (58 and 49 texels, runtime 2026-11-19): the group */
#define LABEL_RIGHT_W   36       /* label, bar, label is centred in the box */
#define START_DELAY     12       /* frames from the confirm sound to the preview's start, so it is heard whole (user) */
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
#define ARROW_SPRITE     ((const TimSprite *)0x800968E0)       /* SelectUiSprites[4]: the stage name's arrow, pointing left */
#define PREVIEW_SPRITE   ((const TimSprite *)0x800964F0)       /* StagePreviewSprites[0]: the stage preview, 186 x 60 */
#define GROUP            ((SelectIconGroup *)0x80097000)       /* g_SelectIconGroup */
#define PANELS           ((SelectMotion *)0x80096F5C)          /* g_PanelSlot: [0] P1, [1] P2, [2] the stage panel */
#define RING             ((s8 *)ST_RING)                       /* StageRing_StageIds (tools/stage_ring.py) */
#define NO_STAGE         31       /* RANDOM's ring entry on this screen: a stage bit never offered */
#define SELECT_CHOOSING  1        /* SelectScreenState.state: SelectState_Choosing */
#define SELECT_STAGE     3        /* SelectState_StageSelect */
#define PRIM_NEXT        RAM(u32 *, 0x80052E10)
#define OT(off)          ((u32 *)((u8 *)RAM(u32 *, LINKED_ORDERING_TABLE) + (off)))
#define PAD_HELD(s)      RAM(u16, LINKED_PAD + (s) * 8)
#define PAD_PRESSED(s)   RAM(u16, LINKED_PAD + 2 + (s) * 8)
#define ACTIVE_SIDE      RAM(s8, LINKED_ACTIVE_SIDE)
#define CE_MARKER        RAM(u8, LINKED_CE_MARKER)
#define XA_TRACK         RAM(s16, LINKED_XA_TRACK)
#define XA_CLOCK         RAM(s32, LINKED_XA_CLOCK)
#define VERSUS_CPU_NOW   RAM(u8, LINKED_VERSUS_CPU)          /* select_variants.h VERSUS_CPU[0]: P2 is the VERSUS CPU */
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
int  SelectState_EnterStageSelect(void);              /* 80090670: state 3 and the preview upload */
void Xa_RequestFade(int v);                           /* 80035A80 */

enum { STAGE, OPENING, LIST, BAR, CLOSING };

#define NOINLINE __attribute__((noinline))
#define GAP(name) __attribute__((noinline, section(".text.gap." name)))   /* placed in a small row-212 gap */

static struct {
    int ui, t, list, inited, saved, bar_t, start_t, repeat, hold;   /* start_t: frames until `preview` starts, 0 none */
    int focus, preview;            /* preview: the track Square plays, -1 none */
    int pos;                       /* list position, 8.8 rows, eases toward focus */
    int marquee, marquee_wait, marquee_back;   /* back: scrolling back to the start */
    int value;                     /* the bar, 8.8 weight units */
    u8  snapshot[SONG_TAIL_SIZE];  /* the tail on entry: save only when it changed */
    int entered;                   /* the stage select has been entered (enter()) */
    int rest;                      /* VERSUS: the preview's y when the list opened (round 8), where it returns */
} st;

/* The list of a stage, or -1. */
static GAP("i") int list_of(int stage)     /* gap: 2026-11-19, the songs' tempos */
{
    int k;
    for (k = 0; k < ST_LISTS; k++)
        if (st_lists[k].stage == stage)
            return k;
    return -1;
}

/* The variant package's L1/R1 question (select_variants.c offers a variant on this screen only when this says so):
 * no character's variants on the stage select (2026-11-19). */
static GAP("d") int offered(int object, int identity)
{
    return 0;
}

/* The stages this screen offers: those with two or more songs (ST_STAGES, generated) that the main select has unlocked
 * (stage n < 12 is object n's, Pander's and Robo-Z's included; the added stages are always there). */
static GAP("d") u32 offered_stages(void)
{
    return ST_STAGES & (SCREEN.unlocked_mask | 0xFFFFF000u);
}

static GAP("b") void sfx(int id)     /* gap: 2026-11-19 */
{
    Sfx_Play(id, -1, -1, -1);
}

/* A song's weight as the picker reads it (soundtrack_pick.c): bit 7 = explicit, else the registry default; a default
 * with bit 7 (after_stage_clear, the arcade songs) is 0 until its stage is completed in the one-player game, which
 * writes it into the tail (GameFlow_FinishMatch, 2026-11-19). */
static GAP("e") int weight(const StSong *s)      /* gap: 2026-11-18, the arcade songs' data */
{
    int b = TAIL[1 + s->slot];
    return b & 0x80 ? b & 0x7F : s->deflt & 0x80 ? 0 : s->deflt;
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
    st.ui = STAGE;
    if (SCREEN.fade_timer >= 16 && !st.saved) {
        st.saved = 1;
        for (k = 0; k < SONG_TAIL_SIZE; k++)
            if (st.snapshot[k] != TAIL[k]) {
                save();
                break;
            }
    }
}

/* Straight to the stage select (state 3) once the select has set itself up (state 1): the grid origin centred as in
 * VERSUS (the heading and the stage panel follow it), the blue across the whole screen (PanelBackground_Draw spans
 * panel 0's x + 152 to panel 1's x), the icons parked below the screen (state 3 stops them there), the stage panel at
 * its place, RANDOM's slot never offered (it stands for every stage), the stage cursor on the first offered stage.
 * StageSelect_Open (80090358) is not used: it scatters the icons, slides the panel and uploads both dancers' portraits,
 * one of them the idle P2 cursor's. The one-player game type stays, so state 3 draws no dancers, names or VS. */
static GAP("b") void enter(void)
{
    SelectCursor *c = &CURSORS[2];
    u32 mask = offered_stages();
    int k;
    GROUP->origin.x = 256;
    PANELS[0].x = PANELS[0].home_x = -152;
    PANELS[1].x = PANELS[1].home_x = 512;
    PANELS[2].x = PANELS[2].home_x = 256 - 93;            /* as StageSelect_Open: the grid origin - 93 */
    PANELS[2].y = PANELS[2].home_y = STAGE_Y;
    for (k = 0; k < 24; k++) {
        ICONS[k].pos.y = 300;
        ICONS[k].pos.vy = 0;
    }
    RING[ST_RING_SLOTS - 1] = NO_STAGE;                    /* the overlay is reloaded with every select */
    for (k = 0; !(mask >> RING[k] & 1); k++)
        ;                                                  /* Heat's stage is always offered */
    c->index = c->prev_index = k;
    c->stage_id = RING[k];
    c->state = CURSOR_CHOOSING;
    c->anim_timer = 99;                                    /* no decide shake */
    c->repeat_timer[0] = 0;
    c->repeat_step[0] = 1;
    SCREEN.stage_mask = mask;
    SelectState_EnterStageSelect();
}

/* Open stage list k (or nothing, k < 0): the preview shakes as a decided stage does, the box opens. */
static GAP("r") void open_list(int k)
{
    if (k < 0)
        return;
    st.list = k;
    st.rest = PANELS[2].y;
    st.focus = st.pos = st.marquee = st.marquee_wait = st.marquee_back = 0;
    CURSORS[2].anim_timer = 0;
    set_ui(OPENING);
}

/* VERSUS: the list of the stage under the stage cursor, or -1. RANDOM (the ring's last slot) has none: the native stage
 * select cycles the cursor's stage id there every frame (runtime 2026-11-19: 4, 2, 13, 17, 22, 7), which would offer a
 * different stage's songs from frame to frame. */
static GAP("r") int vs_list(void)
{
    SelectCursor *c = &CURSORS[2];
    return c->index == ST_RING_SLOTS - 1 ? -1 : list_of(c->stage_id);
}

/* The stage select. SOUNDTRACK: Left/Right are the native ring (StageCursor_Input); Cross opens the stage's songs
 * instead of deciding it; Triangle or Circle leaves for Options as the select's own exit does (CharacterSelect_Update:
 * fade, exit state 6 and mode 4, which CE_Pool_SelectUpdate turns into Options). VERSUS (2026-11-19, user): the native
 * stage select stays (Cross decides, the song then rolled by the SOUNDTRACK weights; RANDOM a random stage and song);
 * Select on a stage with two or more songs opens them; Circle steps back to the dancers as Triangle does (user: Circle
 * is back, not a second confirm, in these menus). */
static GAP("r") void stage(int side, int pressed, int vs)
{
    SelectCursor *c = &CURSORS[2];
    int k;
    if (vs) {
        if (c->state == CURSOR_CHOOSING) {
            if (pressed & PAD_SELECT)
                open_list(vs_list());
            for (k = 0; k < 2; k++)
                if (PAD_PRESSED(k) & PAD_CIRCLE)
                    PAD_PRESSED(k) |= PAD_TRIANGLE;
        }
        strip(0, ~(PAD_CIRCLE | PAD_SELECT));
        strip(1, ~(PAD_CIRCLE | PAD_SELECT));
        return;
    }
    if (!st.entered && SCREEN.state == SELECT_CHOOSING) {
        st.entered = 1;
        enter();
    }
    SCREEN.stage_mask = offered_stages();                  /* every frame: nothing else may add a stage */
    if (SCREEN.state == SELECT_STAGE && c->state == CURSOR_CHOOSING) {
        if (pressed & PAD_CROSS) {
            open_list(list_of(c->stage_id));
        } else if ((pressed & (PAD_TRIANGLE | PAD_CIRCLE)) && !SCREEN.exiting) {
            Xa_RequestFade(15);
            SCREEN.exiting = 1;
            SCREEN.fade_timer = 0;
            SCREEN.exit_state = 6;
            SCREEN.exit_mode = 4;
        }
    }
    strip(side, PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);  /* the native decide, cancel, exit and variant keys */
}

/* VERSUS: the focused song is the match's (2026-11-19, user): Song_Ram[3] = its group's key + 1 and Song_Ram[2] = the
 * track, which the match's scene start turns into that scene's roll (soundtrack_pick.c Song_SceneEntry), and the stage
 * is decided as Cross decides it (StageCursor_Input: anim_timer 0, state DECIDED, the confirm sound). */
static GAP("r") void choose(const StList *l)
{
    SelectCursor *c = &CURSORS[2];
    ((u8 *)SONG_RAM)[2] = st_songs[l->first + st.focus].track;
    ((u8 *)SONG_RAM)[3] = st_songs[l->first].track + 1;
    c->anim_timer = 0;
    c->state = CURSOR_DECIDED;
    st.ui = STAGE;
    sfx(SFX_OK);
}

/* BAR: free movement, no fixed steps (gap d since round 8: the main part's room). */
static GAP("d") void bar_update(const StList *l, int held, int pressed)
{
    int k = held & PAD_LEFT ? -1 : held & PAD_RIGHT ? 1 : 0;
    if (st.bar_t < BAR_DELAY + BAR_GROW)    /* the room opens, the bar draws in, the note jumps (draw) */
        st.bar_t++;
    if (k) {
        st.value += k * BAR_SPEED;          /* constant (user, 2026-11-19: it started slow and sped up while held) */
        if (st.value < 0)
            st.value = 0;
        if (st.value > 100 << 8)
            st.value = 100 << 8;
        TAIL[1 + st_songs[l->first + st.focus].slot] = 0x80 | ((st.value + 0x80) >> 8);   /* no shake (user) */
    }
    if (pressed & (PAD_CROSS | PAD_TRIANGLE | PAD_CIRCLE)) {   /* Circle too (user, 2026-11-19: Circle is back) */
        st.ui = LIST;
        sfx(SFX_OK);
    }
}

static void update(void)
{
    SelectScreenState *s = &SCREEN;
    int vs = CE_MARKER != SOUNDTRACK_MARKER, side = ACTIVE_SIDE, k, pressed, held;
    const StList *l = &st_lists[st.list];

    if (!st.inited) {
        for (k = 0; k < SONG_TAIL_SIZE; k++)
            st.snapshot[k] = TAIL[k];
        st.preview = -1;
        ((u8 *)SONG_RAM)[3] = 0;                /* no chosen song left from an earlier select */
        st.inited = 1;
    }
    if (vs) {                                   /* VERSUS (pool_frame calls this package there): the stage select only */
        if (s->state != SELECT_STAGE || s->exiting) {
            st.ui = STAGE;
            return;
        }
        pressed = PAD_PRESSED(0) | PAD_PRESSED(1);   /* either player steers, as the native stage select */
        held = PAD_HELD(0) | PAD_HELD(1);
    } else {
        PAD_PRESSED(side ^ 1) = 0;
        PAD_HELD(side ^ 1) = 0;
        pressed = PAD_PRESSED(side);
        held = PAD_HELD(side);
    }
    /* A preview that ends (or, on the SOUNDTRACK screen, the select music): the select music again, before
     * CharacterSelect_Update reads -1 as "leave". */
    if (XA_TRACK == -1 && !s->exiting && (!vs || st.preview >= 0)) {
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
    if (st.ui == STAGE) {
        stage(side, pressed, vs);
        SOUNDTRACK->open = 0;
        return;
    }
    strip(side, 0);                 /* the stage ring and the native exit do not react while the box is up */
    if (vs)
        strip(side ^ 1, 0);
    SOUNDTRACK->open = 1;
    if (st.ui == OPENING || st.ui == CLOSING) {
        k = ++st.t;
        if (k >= OPEN_FRAMES) {
            st.t = OPEN_FRAMES;
            st.ui = st.ui == CLOSING ? STAGE : LIST;
            if (st.ui == STAGE)
                PANELS[2].y = st.rest;          /* VERSUS: the preview back where it was (SOUNDTRACK: unchanged) */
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
            st.marquee = st.marquee_wait = st.marquee_back = 0;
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
            if (vs) {                                       /* VERSUS: this song for the match, no weights (user) */
                choose(l);
            } else {
                st.value = weight(&st_songs[l->first + st.focus]) << 8;
                set_ui(BAR);
            }
        } else if (pressed & (PAD_TRIANGLE | PAD_CIRCLE)) { /* Triangle closes the list as before PLAY/STOP; Circle too */
            stop_preview();
            set_ui(CLOSING);
        }
        return;
    }
    bar_update(l, held, pressed);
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

/* The card frame stretched to x..x + w and rows top..bottom in nine slices: the corners unscaled, the edges and the middle
 * stretched (2026-11-19: the box is the preview's width, 186, the card texture 128); shorter than its two caps (the box
 * opening or closing) the caps shrink with it, as the difficulty box's scaled frames do. */
static GAP("r") void card(int x, int top, int bottom, int w)   /* gap r since 2026-11-19 (nine slices) */
{
    const TimSprite *f = CARD_SPRITE;
    int part, col, y0, y1, v, h, cap = (bottom - top) >> 1;
    if (cap > CAP)
        cap = CAP;
    for (part = 0; part < 3; part++) {
        y0 = part == 0 ? top : part == 1 ? top + cap : bottom - cap;
        y1 = part == 0 ? top + cap : part == 1 ? bottom - cap : bottom;
        v = part == 0 ? 0 : part == 1 ? CAP : f->h - CAP;
        h = part == 1 ? f->h - 2 * CAP : CAP;
        for (col = 0; col < 3; col++) {
            int x0 = col == 0 ? x : col == 1 ? x + CAP : x + w - CAP, u = col == 0 ? 0 : col == 1 ? CAP : f->w - CAP;
            PolyFT4_DrawRect(CARD_R, CARD_G, CARD_B, x0, y0, col == 0 ? x + CAP : col == 1 ? x + w - CAP : x + w, y1,
                             f->u + u, f->v + v, f->clut, col == 1 ? f->w - 2 * CAP : CAP, h, f->tpage, 0, OT(0x78));
        }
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

/* The scroll arrow (2026-11-19, user: the same size as the arrows beside the stage name): that arrow (SelectUiSprites[4],
 * 12x12, pointing left) turned a quarter by the polygon's texture coordinates, its 12 rows across ARROW_W dots and its 12
 * dots down ARROW_H rows (the screen's pixel aspect); flip points it down. Until round 5 Controller Remap's 12x12 arrow,
 * turned at build time and drawn 12x12 (which looked twice as tall). Its own slot (0x74) with the texture window off
 * (linked after it: runs first), outside the titles' TWIN_ROWS window. */
static GAP("r") void arrow(int x, int y, int flip)   /* gap r since 2026-11-19 */
{
    const TimSprite *a = ARROW_SPRITE;
    u32 *p = prim(9, OT(0x74)), tip = flip ? a->u + 12 : a->u, base = flip ? a->u : a->u + 12, v0 = a->v, v1 = a->v + 12;
    p[1] = 0x2C808080u;
    p[2] = (u32)(u16)x | (u32)y << 16;
    p[3] = tip | v0 << 8 | (u32)a->clut << 16;                  /* top left: the tip's side, the art's top */
    p[4] = (u32)(u16)(x + ARROW_W) | (u32)y << 16;
    p[5] = tip | v1 << 8 | (u32)a->tpage << 16;
    p[6] = (u32)(u16)x | (u32)(y + ARROW_H) << 16;
    p[7] = base | v0 << 8;
    p[8] = (u32)(u16)(x + ARROW_W) | (u32)(y + ARROW_H) << 16;
    p[9] = base | v1 << 8;
    window(OT(0x74), TWIN_OFF);
}

/* A bar with rounded ends: three stacked rectangles (full height inset 2, two rows less inset 1, four less flush), for
 * h >= 5 and x1 - x0 >= 4. */
static NOINLINE void pill(int x0, int y0, int x1, int h, u32 bgr)   /* main part since round 6 (gap e full) */
{
    flat_rect(x0 + 2, y0, x1 - 2, y0 + h, bgr, OT(0x6C));
    flat_rect(x0 + 1, y0 + 1, x1 - 1, y0 + h - 1, bgr, OT(0x6C));
    flat_rect(x0, y0 + 2, x1, y0 + h - 2, bgr, OT(0x6C));
}

/* Small text in the stats lettering at 3/4 size in the variant hint's palette (font 2, the narrower 10-row cut of the stats
 * font: font 1 at 3/4 needs 68 + 58 px for RARELY / OFTEN, the card is 109 wide; font 2 needs 44 + 37, runtime
 * 2026-11-18), as the variant package draws CHANGE VARIANT: L1/R1 (select_variants.c draw_small_text); right = 1 aligns
 * its end at x. Capitals and spaces (font 1 has no space glyph). Used by the bar for RARELY / OFTEN (user, 2026-11-18).
 * In the resident part since 2026-11-19 (it was in soundtrack_preload.c). */
typedef struct { char *name; s16 a, b, c, d, e; u8 u, v; s16 w, h; unsigned short clut, tpage; } FontSheet;   /* TimSprite */
#define LABEL_PALETTE 5                                    /* select_variants.c HINT_PALETTE */
/* The song titles' colour (user, 2026-11-19 round 6): the label ramp's top, #D8D8D8 in palette 5, modulated to the title
 * CLUT's full cyan 73A0 (#00E8E0); the dark outline (#585058) becomes a dark teal like the titles' glow. Grey at 0x80 before
 * (0xE0 and 0xB0 too bright, 0x60 too dark). */
#define LABEL_R       0x00
#define LABEL_G       0x89
#define LABEL_B       0x84
#include "soundtrack_preload_data.h"                       /* generated: the hint pieces (tools/select_soundtrack.py) */

static GAP("r") void small_text(const char *text, int x, int y, int right)
{
    const u8 *table = *(const u8 * volatile *)(LINKED_FONT_TABLES + 8), *g;   /* font 2: the stats lettering, narrower */
    const FontSheet *sheet = (const FontSheet *)LINKED_FONT_SHEETS;
    const char *p;
    int w = 0, a = 0;
    for (p = text; *p; p++)
        w += *p == ' ' ? 9 : table[4 + 3 * (*p - 32) + 2];
    if (right)                      /* the ink's end at x: each glyph's width ends with one spacing column */
        x -= (w - 1) * 3 / 4;
    for (p = text; *p; p++) {
        if (*p == ' ') {
            a += 9;
            continue;
        }
        g = table + 4 + 3 * (*p - 32);
        PolyFT4_DrawRect(LABEL_R, LABEL_G, LABEL_B, x + a * 3 / 4, y, x + (a + g[2]) * 3 / 4,
                         y + table[2] * 3 / 4, sheet->u + g[0], sheet->v + g[1], sheet->clut + LABEL_PALETTE * 0x40, g[2],
                         table[2], sheet->tpage, 0, OT(0x6C));   /* the bar's slot: under the note (0x68), user */
        a += g[2];
    }
}

/* The controller hint in the Options screen's own prompt art (tools/soundtrack_hint_art.py), texel for texel, the icon 14
 * rows from y, its word centred on it 3 texels after; x is the hint's end. mode 0 "Square PLAY", 1 "Square STOP" (user,
 * 2026-11-18: Square alone plays and stops), 2 "Select TRACKS" (the VERSUS stage select, 2026-11-19, a Select button drawn
 * for it; "SONGS" until round 8, user). In the resident part since 2026-11-19 (it was in soundtrack_preload.c). */
static GAP("r") void Soundtrack_Hint(int x, int y, int mode)
{
    const short *p;
    int k, sel = mode >> 1;                                 /* pieces: 0 Square, 1 PLAY, 2 STOP, 3 Select, 4 TRACKS */
    x -= HINT_W + sel * (HINT_SEL_W - HINT_W);
    for (k = 0; k < 2; k++) {
        p = hint_piece[k ? mode + 1 + sel : 3 * sel];      /* the icon, then its word */
        PolyFT4_DrawRect(0x80, 0x80, 0x80, x + p[5], y + p[6], x + p[5] + p[2], y + p[6] + p[3], p[0], p[1], p[4], p[2],
                         p[3], HINT_TPAGE, 0, *(u32 * volatile *)LINKED_FONT_OT_TOP);
    }
}

/* The bar under the focused title: a thin rounded bar, dark green surround, light green fill from the left to the note,
 * and the music note riding on it as its cursor (user, 2026-11-18: a bar instead of the planned wedge, so the note can be
 * the indicator, with rounded ends). The note is the bar's thumb: its centre travels NOTE_W / 2 .. BAR_W - NOTE_W / 2 for
 * the weight 0..100, so it never covers RARELY / OFTEN beside the bar's ends (round 6; it was centred on the value, one
 * unit per pixel). `grown` frames after it opened it draws in from left to right over BAR_GROW frames (after BAR_DELAY),
 * and only then the note jumps onto it (user). It holds still while the value moves (user, 2026-11-18: the shake is
 * gone). Returns 1 once the note is on the bar. */
static GAP("e") int bar(int x0, int y0, int grown)
{
    int v = NOTE_W / 2 + (st.value >> 8) * (BAR_W - NOTE_W) / 100, w;   /* the thumb's centre */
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
    /* beside the bar's ends, centred on its line (user, round 6: at the very edge of the bar; under it before) */
    small_text(ST_LEFT_LABEL, x0 - LABEL_GAP, y0 + BAR_H / 2 - 4, 1);             /* the ink ends LABEL_GAP before it */
    small_text(ST_RIGHT_LABEL, x0 + BAR_W + LABEL_GAP - 1, y0 + BAR_H / 2 - 4, 0);   /* -1: the glyphs' blank first column */
    note(x0 + v - NOTE_W / 2, y0 + BAR_H / 2);           /* the thumb */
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
static GAP("r") void shadow(int x1, int y, int h, int k, int left)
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

/* The song box (user, 2026-11-19): nothing on the stage select; once a stage is chosen it opens as the difficulty box
 * does, its height growing from its middle over OPEN_FRAMES (closing the same way), and the list shows once it is open.
 * Round 5 (user, 2026-11-19): under the stage select, the preview's x and width, BOX_ROWS titles tall, growing downward by
 * the bar's room while the bar is open. Layout (user, 2026-11-18): a menu drawn from the top of the card; the note
 * (cursor) beside the focused title; the list scrolls smoothly only when the focus leaves the view, and a bobbing arrow
 * (the stage name's arrow, turned) shows that more titles lie above or below. BAR: room opens under the focused title,
 * the bar draws in from left to right, then the note jumps onto it at its value. Every title and the note are drawn texel
 * for texel with the match's two-pass blending. */
static NOINLINE void draw(void)
{
    int x = PANELS[2].x, w = PREVIEW_SPRITE->w, top = BOX_Y, h, bottom, k, lx, rx, gap, focus_y = 0;
    int vt = top + BOX_TOP, vh, target, scroll, grown, lit, a = 0x80;   /* from the top (user) */
    int vs = CE_MARKER != SOUNDTRACK_MARKER;
    const StList *l = &st_lists[st.list];

    if (st.ui == STAGE) {                                    /* VERSUS: "Select TRACKS" above a stage that has songs */
        if (vs && SCREEN.state == SELECT_STAGE && CURSORS[2].state == CURSOR_CHOOSING && vs_list() >= 0)
            Soundtrack_Hint(VS_HINT_END, PANELS[2].y - VS_HINT_ABOVE, 2);
        return;
    }
    grown = st.ui == BAR ? st.bar_t : 0;                     /* frames since the bar opened */
    gap = BAR_ROOM * (grown > OPEN_FRAMES ? OPEN_FRAMES : grown) >> 3;
    vh = BOX_ROWS * ROW_STEP + gap;                          /* the view grows with the bar's room */
    h = BOX_TOP + vh + BOX_BOTTOM;
    bottom = top + h;
    lit = st.ui == OPENING ? st.t : st.ui == CLOSING ? OPEN_FRAMES - st.t : OPEN_FRAMES;
    k = h * lit / OPEN_FRAMES;                               /* the open height */
    /* VERSUS (round 8, user): the stage select stays at its retail place until the tracks are listed; then the box grows
     * up from its bottom and pushes the preview (and the name and arrows, which follow it) up to STAGE_Y, and back down
     * as it closes. SOUNDTRACK: the box grows from its middle (the difficulty box's way) under the raised stage. */
    if (vs) {
        PANELS[2].y = st.rest + (STAGE_Y - st.rest) * lit / OPEN_FRAMES;
        card(x, bottom - k, bottom, w);
    } else {
        card(x, top + (h - k) / 2, top + (h + k) / 2, w);
    }
    if (lit < OPEN_FRAMES)
        return;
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
    rx = x + w - INSET - 2;
    window(OT(0x70), TWIN_OFF);                              /* linked first: runs after the titles */
    for (k = 0; k < l->count; k++) {
        const StSong *s = &st_songs[l->first + k];
        int y = vt + k * ROW_STEP + ROW_STEP / 2 - scroll + (k > st.focus ? gap : 0), skip = -1, sw = strip_w(s);
        if (y - SONG_H / 2 < vt - 2 || y + SONG_H / 2 > vt + vh + 2)
            continue;                                        /* only whole rows inside the view */
        if (k == st.focus) {
            focus_y = y;
            skip = 0;                                         /* highlighted: marquee and shadows */
            if ((sw * TITLE_SCALE * X_STRETCH >> 16) > rx - lx) {  /* marquee while selected: out to the end, a rest, */
                int end = sw - ((rx - lx) << 16) / (TITLE_SCALE * X_STRETCH);   /* back to the start, a rest (user, */
                if (st.marquee_wait < (st.marquee_back ? MARQUEE_END : MARQUEE_REST))   /* 2026-11-19: it jumped back) */
                    st.marquee_wait++;
                else if (!st.marquee_back ? st.marquee < end : st.marquee > 0)
                    st.marquee += st.marquee_back ? -1 : 1;
                else
                    st.marquee_back ^= 1, st.marquee_wait = 0;
                skip = st.marquee;
            }
        }
        row(s, lx, y, TITLE_SCALE, k == st.focus ? a : a * ROW_DIM >> 7, skip, rx);
    }
    k = (XA_CLOCK >> 3) & 3;                                 /* the arrows bob 0 1 2 1 px */
    k = k == 3 ? 1 : k;
    if (scroll > 0)                                          /* clear of the box's top edge (user) */
        arrow(x + (w - ARROW_W) / 2, top + 4 - k, 0);
    if (l->count * ROW_STEP + gap - scroll > vh)
        arrow(x + (w - ARROW_W) / 2, bottom - 4 - ARROW_H + k, 1);
    window(OT(0x70), TWIN_ROWS);                             /* linked last: runs before the titles */
    if (!focus_y)
        return;
    if (st.ui == LIST)                                       /* the screen's bottom right corner, both screens (2026-11-21) */
        Soundtrack_Hint(HINT_RIGHT, HINT_TOP, st.preview == st_songs[l->first + st.focus].track);   /* STOP: playing */
    /* the bar 14 rows under the focused title's centre, 8 under its lettering (user, 2026-11-19: 2 more than round 5;
     * the labels still end 4 rows above the next title's lettering) */
    if (!(st.ui == BAR && bar(x + (w - LABEL_LEFT_W - LABEL_RIGHT_W - BAR_W - 2 * LABEL_GAP) / 2 + LABEL_LEFT_W + LABEL_GAP,
                              focus_y + ROW_STEP / 2 + (gap - BAR_H) / 2 - 3, grown)))
        note(x + INSET, focus_y);                            /* beside the title until it jumps onto the drawn bar */
}

/* VERSUS stage select (round 8, user: the VS emblem is not drawn while the tracks are listed): SelectState_StageSelect's
 * call of CenterEmblem_Draw (80090814) is redirected here (tools/select_soundtrack.py EMBLEM_CALL). That state draws the
 * emblem only in VERSUS, where this package (and its resident gap r) is loaded. First in gap r (its own section, linked
 * first): the redirect is a fixed jal, and compile_package checks the address. */
int CenterEmblem_Draw(int scale, int angle);              /* 80093D04, Character Select */
__attribute__((noinline, section(".text.gap.r.first"))) int Soundtrack_Emblem(int scale, int angle)
{
    if (st.ui == STAGE)
        CenterEmblem_Draw(scale, angle);
    return 1;
}

/* The 2P tags' blue (round 8, user: grey behind both 2P tags while P2 is the CPU, blue once a controller is in, as the
 * grid cursor, select_grid.c). Both tags are 4-bit sprites whose blue CLUT entries no 1P tag, cursor frame or other
 * select sprite uses (runtime/tag_clut_probe.py, 2026-11-19): the portrait tags (SelectUiSprites[1], CLUT 512,481)
 * entries 4 and 9, the grid tags (SelectUiSprites[6], CLUT 528,485) entries 3, 4 and 6. Every VERSUS frame two GPU
 * image loads (GP0 A0, PsyQ's DR_LOAD) in the portraits' slot 0x190 write those entries, grey or the sheet's own blue,
 * before the tags (slot 0x28) are drawn; the words between them are the sheet's own colours. Each ends with GP0 01 (clear
 * the texture cache, which also drops the cached CLUT): without it the grid tags kept the cached blue while VRAM held the
 * grey (runtime 2026-11-19). Slot 0x1B8 (PlayerPanel_Draw's backdrop) is past the drawn part of the table: a load linked
 * there never ran. Grey keeps each blue's
 * brightness order (portrait 9 / 16 of 31, grid 19 / 14 / 27). The blue words are the select UI sheet's CLUT as the
 * disc has it: a change to that sheet's palette must update them. */
static const u32 tag_words[2][5] __attribute__((section(".rodata.gap.b"))) = {   /* blue, grey */
    { 0x397A48C0u, 0x2D6B0C17u, 0x7520101Fu, 0x6D2C69D2u, 0x7B5A28B6u },
    { 0x397A2529u, 0x2D6B0C17u, 0x4210101Fu, 0x39CE4E73u, 0x6F7B28B6u } };

static GAP("c") void tag_colours(int grey)
{
    const u32 *w = tag_words[grey];
    u32 *p = prim(7, OT(0x190));
    p[1] = 0xA0000000u;
    p[2] = 481u << 16 | 516;                          /* portrait tag CLUT entries 4..9: 4 blue/grey, 5, 6..8 (1P), */
    p[3] = 1u << 16 | 6;                              /* 9 blue/grey */
    p[4] = w[0];
    p[5] = w[1];
    p[6] = w[2];
    p[7] = 0x01000000u;                               /* GP0 01: clear the cache */
    p = prim(6, OT(0x190));
    p[1] = 0xA0000000u;
    p[2] = 485u << 16 | 531;                          /* grid tag CLUT entries 3..6: 3, 4 blue/grey, 5 (1P), 6 */
    p[3] = 1u << 16 | 4;
    p[4] = w[3];
    p[5] = w[4];
    p[6] = 0x01000000u;
}

/* Before CharacterSelect_Update (the variant package's pool_frame). The ordering table is cleared by the frame routine
 * before the state's update (frame_display.c), so the panel's packets can be linked here as well. */
static void frame(void)
{
    update();
    draw();
    if (CE_MARKER != SOUNDTRACK_MARKER)
        tag_colours(VERSUS_CPU_NOW != 0);
}

__attribute__((section(".header"), used))
const SoundtrackPackage soundtrack_package = { SOUNDTRACK_MAGIC, frame, offered, 0, 0, { 0, 0 } };
