/*
 * bag2_select_types.h -- shared data layouts for the BAG2 CE character-select
 * subsystem (Character Select overlay + Select Extension).
 *
 * MANUALLY MAINTAINED. This file is also the type source imported into Ghidra
 * by ghidra/scripts/BAG2CE_ApplyAnnotations.java, so it must stay plain C that
 * Ghidra's C parser accepts: typedefs, structs and enums only (no macros, no
 * prototypes, no initializers).
 *
 * Confidence words used in comments:
 *   Confirmed - read directly from instructions/data in the current workspace.
 *   Likely    - consistent with all observed uses, not runtime-verified.
 *   Unknown   - field exists but its meaning has not been established.
 * Offsets are hex. "CE" marks layouts that exist only because of CE patches.
 */
#ifndef BAG2_SELECT_TYPES_H
#define BAG2_SELECT_TYPES_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
typedef int            s32;

/* Position / velocity / target triple used by the icon group header, every
 * icon object and the three panel slots. The movement helpers
 * Motion_EaseToward (8009602C), Motion_AccelToward (80095FC0) and
 * Motion_DecayVelocity (8009606C) operate on these fields. Confirmed. */
typedef struct SelectMotion {
    s16 x;          /* +00 current X (screen or group-relative) */
    s16 y;          /* +02 current Y */
    s16 vx;         /* +04 velocity X (scatter / slide animations) */
    s16 vy;         /* +06 velocity Y */
    s16 home_x;     /* +08 saved/target X */
    s16 home_y;     /* +0A saved/target Y */
} SelectMotion;

/* One icon cell, 0x1C bytes. 24 of them follow the 0xC-byte group header at
 * 0x80097000 (runtime RAM, cleared and rebuilt each time the screen opens).
 * Retail had 18 at 0x80096CF8; CE relocated and enlarged the group. Confirmed. */
typedef struct SelectIcon {
    SelectMotion pos;   /* +00 x/y relative to the group origin; vx/vy; home */
    u8  u;              /* +0C source U in the icon texture page */
    u8  v;              /* +0D source V */
    u8  w;              /* +0E width  (44 for every current entry) */
    u8  h;              /* +0F height (28 for every current entry) */
    u16 tpage;          /* +10 GPU texture page; CE init forces 15 (VRAM 960,0) */
    u16 clut;           /* +12 GPU CLUT id */
    s8  link_up;        /* +14 neighbour object id + 1; 0 = none.        */
    s8  link_down;      /* +15 Negative while being built = "locked, keep */
    s8  link_left;      /* +16 walking in this direction"; resolved to a  */
    s8  link_right;     /* +17 positive id before the screen runs.        */
    u8  shade;          /* +18 RGB brightness used when drawing (0x80 normal) */
    u8  cursor_bits;    /* +19 bit0 = P1 cursor here, bit1 = P2 cursor here;
                                cleared every frame by IconGrid_ClearCursorBits */
    s8  object_id;      /* +1A this cell's object index = character id (0-23) */
    u8  unk_1B;         /* +1B not written by any routine found. Unknown */
} SelectIcon;

/* Header + 24 icons at 0x80097000..0x800972AB (CE size). Confirmed. */
typedef struct SelectIconGroup {
    SelectMotion origin;    /* +00 group origin (x=256 centre, y=44 CE) */
    SelectIcon   icon[24];  /* +0C object 0..23 */
} SelectIconGroup;

/* Per-player cursor / decision record, 0x20 bytes. Three exist:
 * 0x80096EFC (P1), 0x80096F1C (P2), 0x80096F3C (stage-select cursor).
 * Runtime RAM only. Field meanings Confirmed from CharacterCursor_Init
 * (80092228) and the input routines unless noted. */
typedef struct SelectCursor {
    SelectIconGroup *group;     /* +00 icon group (always 0x80097000) */
    SelectMotion    *panel;     /* +04 this player's panel slot (0x80096F5C + side*0xC) */
    u8  repeat_timer[8];        /* +08 auto-repeat counters, one per direction */
    u8  repeat_step[8];         /* +10 auto-repeat speed, 1..3, one per direction */
    s8  anim_timer;             /* +18 frames since last move/decision; 99 at init */
    s8  side;                   /* +19 player index 0/1 (pad and panel select) */
    s8  index;                  /* +1A selected object id (or stage ring slot) */
    s8  prev_index;             /* +1B previous index (colour cross-fade, sounds) */
    u8  costume;                /* +1C costume chosen with the confirm button */
    s8  stage_id;               /* +1D stage cursor only: stage id at ring slot */
    s8  state;                  /* +1E CursorState */
    s8  command_mode;           /* +1F 0..2, copied to 0x8005FBBC[side]. The
                                   on-screen meaning (EASY/NORMAL/MIX order) is
                                   Likely, not verified per value. */
} SelectCursor;

/* Screen controller at 0x80096CBC (inside the Character Select program, zero
 * on disc, written at run time). 0x28 bytes. */
typedef struct SelectScreenState {
    s32 state;              /* +00 SelectScreenStateId; indexes table 0x80096A78 */
    s32 timer;              /* +04 frame counter for transitions */
    s32 fade_timer;         /* +08 exit fade counter (ScreenFade_Update) */
    u32 stage_mask;         /* +0C bit n = stage id n selectable in VS stage select */
    u32 unlocked_mask;      /* +10 bit n = object n unlocked: real icon (not the
                                   locked tile) and reachable by the cursor */
    u32 selectable_mask;    /* +14 bit n = object n may be confirmed; equals
                                   unlocked_mask except in game type 4, where it
                                   comes from the Dance View completion flags */
    s32 decide_time[2];     /* +18 frame counter value when each side confirmed */
    s16 exit_state;         /* +20 copied to 0x80060CC0 when the fade ends */
    s16 exit_mode;          /* +22 copied to 0x80060CC4 when the fade ends */
    u8  sound_handle;       /* +24 returned by 0x8002CDF4 at load, freed on exit. Likely */
    u8  exiting;            /* +25 non-zero once an exit fade has started */
    u8  stage_owner;        /* +26 side that opened stage select; +4 if both pressed back */
    u8  pad_27;             /* +27 */
} SelectScreenState;

/* 0x30-byte image record. On disc only +00..+0D are set; the resident loaders
 * TimTable_DecompressUpload (800302CC, uploads now: UI and label sheets) and
 * TimTable_Resolve (80030310, records pointers only: portraits and stage
 * previews) fill the rest from the archive's TIM children. Each table ends
 * with a record whose name is "" (0x8008F6C4). Confirmed from 80030310. */
typedef struct TimSprite {
    char *name;             /* +00 marker string: " " = entry, "" = end of table */
    s16  unk_04;            /* +04 not read by TimTable_Resolve. Unknown */
    s16  vram_clut_x;       /* +06 CLUT position override, -1 = keep the TIM's */
    s16  vram_clut_y;       /* +08 */
    s16  vram_pixel_x;      /* +0A pixel position override, -1 = keep the TIM's */
    s16  vram_pixel_y;      /* +0C */
    u8   u;                 /* +0E texture U of the image */
    u8   v;                 /* +0F texture V */
    s16  w;                 /* +10 width in pixels */
    s16  h;                 /* +12 height */
    u16  clut;              /* +14 GPU CLUT id */
    u16  tpage;             /* +16 GPU texture page */
    void *clut_data;        /* +18 CLUT data pointer (palette) */
    void *pixel_data;       /* +1C pixel data pointer */
    s16  clut_rect[4];      /* +20 VRAM rect for the CLUT upload {x,y,w,h} */
    s16  pixel_rect[4];     /* +28 VRAM rect for the pixel upload {x,y,w,h} */
} TimSprite;

/* Icon source rectangle (retail 0x80096A30[18], CE 0x800A2840[24]). The
 * Studio program already defines a matching type named IconUV. */
typedef struct SelectIconUV {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} SelectIconUV;

/* Name label rectangle (retail 0x80096B00[18], CE 0x800A2F00[24]), 8 bytes.
 * Drawn by NameLabel_Draw (800932B0). */
typedef struct SelectNameLabel {
    u8 u;                   /* +0 U inside the label sheet */
    u8 v;                   /* +1 V */
    u8 w;                   /* +2 width */
    u8 h;                   /* +3 height */
    s8 sheet;               /* +4 index into the label TimSprite table 0x80096760 */
    u8 pad[3];              /* +5 zero for every entry */
} SelectNameLabel;

/* Profile card values (retail 0x80096BC4[18], CE 0x800A3000[24]), 12 bytes.
 * Labels come from the strings "AGE","HGT","WGT","B","W","H" at 0x8008F754.. */
typedef struct SelectProfile {
    s8  sex;                /* +0 0 = "MALE", 1 = "FEMALE", -1 = blank */
    s8  age;                /* +1 */
    s16 height;             /* +2 */
    s16 weight_x10;         /* +4 printed with one decimal place */
    s16 bust;               /* +6 '?' text suppresses right-alignment */
    s16 waist;              /* +8 */
    s16 hip;                /* +A */
} SelectProfile;

/* Panel tint colour (retail 0x80096118[18], CE 0x800A2E80[24]). */
typedef struct SelectColor {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} SelectColor;

typedef enum SelectScreenStateId {
    SELECT_STATE_SETUP_CURSORS      = 0,    /* SelectState_Setup        8008FCE4 */
    SELECT_STATE_CHOOSING           = 1,    /* SelectState_Choosing     800900D4 */
    SELECT_STATE_TO_STAGE_SELECT    = 2,    /* SelectState_IconsFlyOut  80090500 */
    SELECT_STATE_STAGE_SELECT       = 3,    /* SelectState_StageSelect  800906A0 */
    SELECT_STATE_BACK_TO_CHARACTERS = 4,    /* SelectState_IconsReturn  800908D0 */
    SELECT_STATE_EXIT_FADE          = 5,    /* SelectState_ExitFade     80090B50 */
    SELECT_STATE_CHALLENGER_SLIDE   = 6     /* SelectState_Challenger   80090E6C */
} SelectScreenStateId;

typedef enum SelectCursorState {
    CURSOR_INACTIVE     = 0,
    CURSOR_CHOOSING     = 1,    /* moving over the grid */
    CURSOR_COMMAND_MODE = 2,    /* picking command mode after confirming */
    CURSOR_DECIDED      = 3     /* locked in (also stage cursor "decided") */
} SelectCursorState;

/* Bits of the pad words at 0x8005FD60 (+side*8 held) and 0x8005FD62
 * (+side*8 newly pressed). Values are the PsyQ pad layout; the direction
 * bits are Confirmed by the diagonal table at 0x80096AF0, the face-button
 * names are Likely (consistent with FRIDA_ALT_COSTUME.md Cross/Circle tests). */
typedef enum SelectPadBit {
    PAD_TRIANGLE = 0x0010,
    PAD_CIRCLE   = 0x0020,
    PAD_CROSS    = 0x0040,
    PAD_SELECT   = 0x0100,
    PAD_START    = 0x0800,
    PAD_UP       = 0x1000,
    PAD_RIGHT    = 0x2000,
    PAD_DOWN     = 0x4000,
    PAD_LEFT     = 0x8000
} SelectPadBit;

#endif
