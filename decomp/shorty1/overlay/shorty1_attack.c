/*
 * shorty1_attack.c -- BAG1 Shorty's attack (falling candies), her two blinks, face frames and Columbo's jump,
 * ported to her BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Shorty's own effect code; no BAG2 Shorty effect code runs.
 *
 * What the attack looks like (read from the BAG1 code below): her attack clip (BAG1 clip 63) sends attack
 * event 1 on its first frame. The effect then waits until 24 frames before the attack request ends, and
 * candies start dropping out of the air over the opponent: each appears at a random point on a circle of
 * radius 256 around the opponent, 0x6C0 above the opponent's head node (and 0x200 towards -z), first one
 * every 4 frames, the gap widening to 14. A candy falls under gravity 6, and on reaching the floor it plays
 * her landing sound (0x1507 -> 0x2907), bounces off in a random horizontal direction at 0.6 of its falling
 * speed, spinning, fades out (additive) and bounces again at 0.7 of its speed each time, slowing
 * horizontally, until it has faded or bounced four times. Eight candies per wave; a candy that has gone
 * makes room for another until all eight are in the air at once. A candy is a 64x26 sprite from her
 * second model TIM (u/v of texture record 1, v + 0x38), in one of three palettes (CLUT rows 2, 6, 7 below
 * record 1's), drawn as a rotating screen-facing quad by BAG1's projected-sprite routine (exe 80036AE8, no
 * BAG2 twin: sprite() below is its decompilation). Three waves can run at once (a new attack takes the next
 * wave slot). Her effect never reads the attack's result: the victim's reaction (state 202, effect 1 = chicks,
 * BAG1 table 80054E78[5]) is the executable's.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): BAG2 attacks can be countered and native
 * effects then fly back (native Heat_CheckArrival 801CC860 / Heat_Relaunch 801CC7A4). On the judgement frame
 * after a counter a new wave starts over Shorty herself, timed like her own (candies move 24 frames before its
 * length runs out) so that the first candy lands at the native arrival time; a re-counter sends the next wave
 * back. Each wave keeps the side it rains on; the candies already falling on the parrier finish as they are.
 *
 * Source: BAG1 USA PLAYER1E/P_SYOWA1.DFS, DBI_ child, body loaded at 801DA778 (11660 bytes, bss 1226
 * from 801DD504; P2 copy P_SYOWB1 at 801DDF94). Function map (Confirmed, disassembly
 * notes/shorty1_port/research/usa_syow_p1.lst):
 *   shorty1_effect_attack   <- 801DB00C  attack event (BAG1 table 80059424[5]); a1 (the event value) unused
 *   candy_spawn             <- 801DB22C  (vector setter 801DB21C inlined)
 *   wave_draw_paused        <- 801DB16C  draw only, while paused (table 801DD4FC[1]; per candy 801DD4E0)
 *   wave_update             <- 801DB3E4  per-frame wave driver (table 801DD4FC[0]; per candy 801DD4EC)
 *   candy_fall              <- 801DB614  state 0: falling from above the head
 *   candy_bounce            <- 801DBA10  state 1: bouncing (draw through table 801DD4F4)
 *   candy_next              <- 801DBD88  next free candy of a wave
 *   candy_draw              <- 801DBE44  opaque draw (801DD4E0[0] / 801DD4F4[0])
 *   candy_fade              <- 801DBF7C  additive draw, fading (801DD4E0[1] / 801DD4F4[1])
 *   shorty1_blink           <- 801DC0F0 (place 0) and 801DC1F4 (place 1), through hand codes 101.. / 107..
 *   shorty1_effect_frame    <- 801DCFA8  per-frame hook (BAG1 table 80055924[5])
 *   shorty1_effect_reset    <- 801DD2C0  init, state part
 *   shorty1_face            <- hand handler 801DAA9C cases 0, 101..103, 107..109 (MoveImage of face frames)
 *   shorty1_columbo_release <- 801DAED0  hand code 1500 (and its part of 801DCFA8)
 *   sprite                  <- BAG1 exe 80036AE8 (projected, rotated sprite; no BAG2 twin, funcmap fuzzy 0.74)
 * BAG1's four static call tables (801DD4E0, 801DD4EC, 801DD4F4, 801DD4FC; the targets 801DB3E4, 801DB16C,
 * 801DB614, 801DBA10, 801DBE44, 801DBF7C are reached only through them) are branches here.
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines); Likely = strong
 * evidence, not yet seen in the running game. Full evidence: notes/shorty1_port/OVERLAY.md.
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/shorty1_overlay.py):
 *   character pointers  80069390 -> g_actor[side][object]        (Confirmed, every port)
 *   frame step / pause  800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   world->screen       800613B8 -> g_screen_mat, composed with her stage frame +0x14C4, as Pinky's cards
 *                       and Kelly (1G)'s sparkles (Likely here)
 *   ordering table      800774E4 -> g_ot; packets 80056D48 -> g_prim_next (Confirmed)
 *   sine table          80051B74 -> g_sin 8004F800 (Confirmed: byte-identical)
 *   SFX voice slots     80077540 -> g_voices (Likely, Pinky's mapping: 14 slots, BAG1 20)
 *   SFX pan             8008760E -> g_sfx_pan 80080676 (Confirmed: the clip-event player sets it the same
 *                       way before Sfx_Play, BAG1 80031C70 / BAG2 8002AE3C)
 *   texture records     80057E54[side][5] -> g_tex_slots[side][id] (Confirmed layout: 0x30-byte records;
 *                       record 0 = her first model TIM +0x28/+0x2A pixel x/y; record 1 = the second:
 *                       +0x3E u, +0x3F v, +0x44 CLUT, +0x46 tpage, +0x58/+0x5A pixel x/y)
 *   nodes               inline +0x14, stride 0x100 -> *(+0x28), stride 0xB0; world translation +0x40
 *   opponent head node  +0x36F2 -> +0x80A (Confirmed: the node maps of both games write it)
 *   position x / z      +0x36F4 / +0x36FC -> +0x810 / +0x818 (Confirmed)
 *   second object       80069390[side] +4 -> g_actor[side][1]; spawn y +0x43CC -> +0x1528
 *   actor pose frame    BAG1 +0x4388 (translation +0x439C/A0/A4) -> BAG2 +0x14A4 (translation +0x14B8/BC/C0)
 *                       (Confirmed 2026-11-10: it is the frame each game's pose branch passes to the pose, BAG1
 *                       80031040 `addiu a1, s3, 0x4388`, BAG2 8002BEB4 `addiu a1, s2, 0x14a4`, and BAG2 Shorty's own
 *                       Columbo jump 801CE6D0 / 801CE8D4 writes his +0x14B8/BC/C0). The earlier reading, +0x14C4
 *                       (+0x14D8..), is a different matrix: a jump written there left him hanging (runtime
 *                       2026-11-09, notes/shorty1_port/TEMPLATE_BRANCHES.md s5). +0x14C4 stays her drawing frame
 *                       for the candies (CHAR_FRAME below, runtime-checked).
 *   game type           80061560 -> 8005E6A4 (Confirmed: BAG2 Shorty's own release 801CE8D4 opens with the same
 *                       `== 4 -> return` test BAG1 801DAED0 has)
 *   sounds              0x1504 Columbo jumps, 0x1507 candy lands -> 0x2904 / 0x2907 (bank 0x15xx -> 0x29xx)
 *   Sfx_Play            800350E4 -> 8002D230 (Confirmed, Frida/Hamm); Sfx_PlayOnVoice 80034F40 -> 8002D050
 *                       (Likely, Pinky's mapping)
 *   SetRot/TransMatrix, RotTransPers, SetPolyFT4, SetSemiTrans, CompMatrix, Rand, MoveImage: as Kelly (1G)
 *
 * BAG1 world lengths are sized for her BAG1 actor scale 800558FC[5] = 122 (Confirmed). The candies are
 * simulated in BAG1 units exactly as BAG1 does (floor 0, gravity 6, radius 256, ...): the opponent's
 * position and head height go in through unlen() and every drawn point comes out through len(), BAG1 0 =
 * her spawn height +0x1528. The sprite size factor 0x100 is converted with len().
 *
 * Deviations from BAG1, all forced by BAG2 or defensive (OVERLAY.md s5):
 *   - Columbo (BAG1 id 12) is a second actor the executable creates for Shorty (BAG1 80030504.., BAG2
 *     likewise only for id 5); a roster character gets none, so g_actor[side][1] is checked (and must be an
 *     id-12 actor) before his jump runs. BAG1's game type condition (80061560 != 4) is kept (8005E6A4); its
 *     other one, the side record 80068758[side] +4 >= 7, has no known BAG2 twin and BAG2 Shorty's own release
 *     (801CE8D4) has no such test: not checked;
 *   - BAG1 divides Columbo's fall by 8 on stage 11 (800979D4 type 0xB); BAG2 stage numbers differ: 1 here;
 *   - a voice index past BAG2's 14 slots reads as "not this sound" (BAG1 reads unbounded);
 *   - divisions by 0 give 0 (GCC's R3000 code traps); no opponent object: the candies fall over her.
 *
 * Columbo (1G) build, -DPORT_COLUMBO1 (NEW CE, 2026-11-25; tools/columbo1_overlay.py, notes/columbo1_port/OVERLAY.md):
 * BAG1 Columbo's overlay (USA PLAYER1E/P_PET_A1.DFS, body at 801DA778) holds this same attack: his 801DAA1C..801DBB00
 * is word for word BAG1 Shorty's 801DB00C..801DC0F0 apart from the overlay addresses, the texture-record index (his
 * id 12) and two immediates: the landing sound 0x1C06 (his bank; -> 0x0F06, 0x2E06 until 2026-11-26) and the sprite size 0xA0 (hers 0x100;
 * 801DB18C / 801DB94C / 801DBAA8). His overlay has one blink (801DBB00, hand codes 101..103) drawing her face place B,
 * no Columbo second actor (no jump, no release), and his own actor scale 800558FC[12] = 34. The macros below select
 * exactly those differences; everything else is this one implementation. Default build: Shorty (1G), unchanged.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#include "shorty1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/shorty1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = BAG1 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = BAG1 8004B08C */
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);   /* 800460AC = BAG1 8004B47C */
extern void SetPolyFT4(POLY_FT4 *p);                                /* 8004AE6C = BAG1 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                     /* 8004AD9C = BAG1 8004FA0C */
extern int Rand(void);                                              /* 8004B5DC = BAG1 800500FC */
extern int MoveImage(RECT *r, int x, int y);                        /* 800482F4 = BAG1 8004D044 */
extern int Sfx_Play(int id, int a, int b, int c);                   /* 8002D230 = BAG1 800350E4 */
extern int Sfx_PlayOnVoice(int voice, int id, int a, int b, int c); /* 8002D050 ~ BAG1 80034F40 */

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern u8 *g_actor[2][2];                /* [side][object]: object 0 = the character, 1 = its second actor */
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table */
extern POLY_FT4 *g_prim_next;            /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], cos at [a + 0x400], a < 0x1000 */
extern volatile u16 g_voices[14][4];     /* SFX voice slots: [0] 0xFFFF = free, [3] = sound id */
extern volatile s16 g_game_type;         /* 8005E6A4 = BAG1 80061560: 4 = no Columbo jump (both games) */
extern volatile s16 g_sfx_pan;           /* pan of the next Sfx_Play: -1 left (P1), 1 right (P2) */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_HEAD_NODE   0x80A   /* BAG1 +0x36F2 */
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4  /* her drawing frame for the candies (not the pose frame +0x14A4) */
#define CHAR_BASE_SCALE  0x1514  /* BAG1 +0x43B8 */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
#define CHAR_POSE_X      0x14B8  /* BAG1 +0x439C: translation of the pose frame +0x14A4 (BAG1 +0x4388) */
#define CHAR_POSE_Y      0x14BC  /* BAG1 +0x43A0 */
#define CHAR_POSE_Z      0x14C0  /* BAG1 +0x43A4 */
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_POS         0x40    /* x, y, z: the world matrix's translation */
#define COLUMBO_SEAT     22      /* the node he sits on (BAG1 +0x1654 = node 22 +0x40) */
#define COLUMBO_ID       12      /* BAG1 id 12 (PET_), BAG2 id 12: Columbo */
/* texture records */
#define TEX0_X           0x28    /* record 0 (first model TIM) VRAM pixel x / y */
#define TEX0_Y           0x2A
#define TEX1_U           0x3E    /* record 1 (second model TIM): u, v, CLUT, tpage, pixel x / y */
#define TEX1_V           0x3F
#define TEX1_CLUT        0x44
#define TEX1_TPAGE       0x46
#define TEX1_X           0x58
#define TEX1_Y           0x5A

#ifdef PORT_COLUMBO1
/* Columbo (1G): BAG1 P_PET_A1 (Confirmed: tools/test_columbo1_overlay.py reads each value from the BAG1 bytes) */
#define BAG1_SHORTY_SCALE 34     /* BAG1 800558FC[12]: his actor scale (the name stays: one implementation) */
#define SFX_LAND         0x0F06  /* BAG1 0x1C06 (801DAE80 ..): his bank 0x1Cxx -> 0x0Fxx (0x2Exx until 2026-11-26) */
#define CANDY_SCALE      0xA0    /* BAG1 801DB18C `li v0, 0xa0` -> the sprite's size argument */
#define FACE_B_FORCE_X   0x31    /* hand code 0 (BAG1 801DA9F4) writes place B where the blink does */
#define BLINKS           1       /* one blink (801DBB00), hand codes 101..103 */
#else
#define BAG1_SHORTY_SCALE 122    /* BAG1 800558FC[5] */
#define SFX_JUMP         0x2904  /* BAG1 0x1504 */
#define SFX_LAND         0x2907  /* BAG1 0x1507 */
#define CANDY_SCALE      0x100
#define FACE_B_FORCE_X   0x32    /* BAG1 801DAEA4: one VRAM unit off the blink's +0x31 */
#define BLINKS           2       /* blink A (101..103) and blink B (107..109) */
#endif
#define VOICES           14
#define WAVES            3
#define CANDIES          8
#define CANDY_W          0x40    /* sprite half extents and texel size (BAG1 801DB740/801DB748) */
#define CANDY_H          0x1A
#define CANDY_V          0x38    /* below record 1's v */
#define GRAVITY          6

/* One candy, 0x28 bytes as in BAG1 (801DD5C4 + wave * 0x140 + candy * 0x28). */
typedef struct {
    s16 pos[3], pad06;     /* +0x00, BAG1 units, y up from the floor */
    s16 vel[3], pad0e;     /* +0x08: vel[1] is the falling speed in state 0, the rising speed in state 1 */
    s16 state;             /* +0x10: 0 falling, 1 bouncing */
    s16 hdiv;              /* +0x12: horizontal speed divisor, 0x100 + 0x80 per bounce */
    s16 pad14;             /* +0x14: 0x400 at spawn, 0 at every bounce, never read */
    s16 bounces;           /* +0x16 */
    s16 pad18;             /* +0x18: 0x40 at the first landing, never read */
    s16 rot;               /* +0x1A: sprite angle */
    s16 spin;              /* +0x1C: angle per frame */
    s16 dir;               /* +0x1E: 1 or -1 */
    s16 bright;            /* +0x20 */
    s16 pad22;
    u8 active;             /* +0x24 */
    u8 fading;             /* +0x25: draw 0 opaque, 1 additive and fading */
    u8 color;              /* +0x26: CLUT row 2, 6 or 7 */
    u8 pad27;
} Candy;
_Static_assert(sizeof(Candy) == 0x28, "BAG1 candy record");

/* One wave, 0x18 bytes as in BAG1 (801DD984 + wave * 0x18). */
typedef struct {
    u16 clock;             /* +0x00: frames since the last candy */
    s16 phase;             /* +0x02: widens the gap between candies, 0..0x400 */
    s16 full;              /* +0x04: no free candy was left */
    u16 voice;             /* +0x06: voice of the landing sound */
    u16 sound_t;           /* +0x08: frames since the last landing sound */
    u16 spacing;           /* +0x0A: landing-sound spacing phase, 0x400..0x800 */
    u8 sounding;           /* +0x0C */
    u8 landings;           /* +0x0D */
    u8 active;             /* +0x0E */
    u8 side;               /* +0x0F NEW CE (was padding): the side the candies rain on */
    s32 frames;            /* +0x10: the attack request's length */
    s32 clock2;            /* +0x14: frames since the attack event */
} Wave;
_Static_assert(sizeof(Wave) == 0x18, "BAG1 wave record");

/* BAG1 bss 801DD504..801DD9CE (the hair spring's part is in shorty1_hair.c). Zero-initialised data in the
 * overlay image (-fno-zero-initialized-in-bss), so every overlay load starts clean, as BAG1's bss does. */
static struct {
    Candy candy[WAVES][CANDIES];   /* 801DD5C4 */
    Wave wave[WAVES];              /* 801DD984 */
    u8 face[2];                    /* 801DD504 / 801DD505: frame shown at face place A / B */
    u8 blink_on[2];                /* 801DD506 / 801DD509 */
    u8 blink_t[2];                 /* 801DD507 / 801DD50A */
    u8 blink_phase[2];             /* 801DD508 / 801DD50B */
    u8 columbo_t;                  /* 801DD5B8: frames since Columbo jumped (wraps at 256, as BAG1; unused in
                                    * the Columbo (1G) build, whose BAG1 bss 801DBDEC.. has no such byte) */
    u8 running;                    /* 801DD9CC */
    u8 current;                    /* 801DD9CD: wave of the last attack */
    s32 base;                      /* BAG2 only: her base scale, for len() / unlen() */
    s32 floor;                     /* BAG2 only: her spawn height (BAG1's floor 0) */
    PortPair R;                    /* NEW CE: the attack's source/target (port_reflect.h) */
} S = {0};

static const u8 candy_colors[3] = {2, 6, 7};      /* 801DD4E8 */

/* A BAG1 world length at her current BAG2 size, and back. */
NOINLINE static s32 len(s32 v)
{
    if (S.base <= 0)
        return v;
    return v * S.base / BAG1_SHORTY_SCALE;
}

NOINLINE static s32 unlen(s32 v)
{
    if (S.base <= 0)
        return v;
    return v * BAG1_SHORTY_SCALE / S.base;
}

NOINLINE static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

NOINLINE static void measure(u8 *c)
{
    S.base = AT(c, CHAR_BASE_SCALE, s32);
    S.floor = AT(c, CHAR_SPAWN_Y, s32);
}

/* Is voice `v` playing her landing sound? (BAG1 801DB804 / 801DBC00 read only the id) */
NOINLINE static int voice_is_land(int v)
{
    return v < VOICES && g_voices[v][3] == SFX_LAND;
}

/* BAG1 exe 80036AE8: a w x h texel sprite at (u, v), rotated by `angle` and sized by `scale`, as a
 * screen-facing POLY_FT4 at `pos` (here: in her stage frame). abr 0 = opaque, else semi-transparency mode
 * abr - 1. Not drawn when otz - 0x60 is outside 0..0xFFF or the GTE flag is negative. */
NOINLINE static void sprite(u8 *c, int r, int g, int b, SVECTOR *pos, int u, int v, int clut, int w, int h,
                            int tpage, int scale, int angle, int abr)
{
    MATRIX m;
    POLY_FT4 *pk;
    u32 *ot;
    s32 sxy, depth, flag, otz, co, si, x0, y0, x1, y1, sx, sy;

    CompMatrix(&g_screen_mat, (MATRIX *)(c + CHAR_STAGE_MAT), &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    otz = RotTransPers(pos, &sxy, &depth, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    co = g_sin[(angle & 0xFFF) + 0x400];
    si = g_sin[angle & 0xFFF];
    w = (s16)w;
    h = (s16)h;
    x0 = ((((co * w - si * h) * scale) >> 12) << 5) / 5 / otz;   /* x: 32/5 for the PSX aspect */
    y0 = ((((si * w + co * h) * scale) >> 12) << 2) / otz;
    x1 = ((((co * -w - si * h) * scale) >> 12) << 5) / 5 / otz;
    y1 = ((((si * -w + co * h) * scale) >> 12) << 2) / otz;
    pk = g_prim_next;
    g_prim_next = pk + 1;
    SetPolyFT4(pk);
    if (abr) {
        SetSemiTrans(pk, 1);
        tpage |= (abr - 1) << 5;
    }
    pk->r0 = (u8)r;
    pk->g0 = (u8)g;
    pk->b0 = (u8)b;
    pk->u0 = pk->u2 = (u8)u;
    pk->v0 = pk->v1 = (u8)v;
    pk->clut = (u16)clut;
    pk->u1 = pk->u3 = (u8)(u + w - 1);
    pk->tpage = (u16)tpage;
    pk->v2 = pk->v3 = (u8)(v + h - 1);
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    pk->x0 = (s16)(sx - x0); pk->y0 = (s16)(sy - y0);
    pk->x1 = (s16)(sx - x1); pk->y1 = (s16)(sy - y1);
    pk->x2 = (s16)(sx + x1); pk->y2 = (s16)(sy + y1);
    pk->x3 = (s16)(sx + x0); pk->y3 = (s16)(sy + y0);
    ot = g_ot + (otz - 0x60);
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* One candy at brightness `bright` (801DB6D0 / 801DBE44 / 801DBFD4): BAG1 units in, BAG2 position out. */
NOINLINE static void candy_sprite(u8 *c, Candy *k, int bright, int abr)
{
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    SVECTOR p;

    p.vx = (s16)len(k->pos[0]);
    p.vy = (s16)(S.floor + len(k->pos[1]));
    p.vz = (s16)len(k->pos[2]);
    p.pad = 0;
    sprite(c, bright, bright, bright, &p, tex[TEX1_U], (tex[TEX1_V] + CANDY_V) & 0xFF,
           (u16)(AT(tex, TEX1_CLUT, u16) + k->color * 64), CANDY_W, CANDY_H, AT(tex, TEX1_TPAGE, u16),
           len(CANDY_SCALE), (u16)k->rot, abr);
}

/* 801DBE44: opaque, at the candy's brightness. */
NOINLINE static void candy_draw(u8 *c, Candy *k)
{
    candy_sprite(c, k, k->bright & 0xFF, 0);
}

/* 801DBF7C: additive, 4 levels darker per frame; gone at 0. */
NOINLINE static void candy_fade(u8 *c, Candy *k)
{
    k->bright = (s16)(k->bright - g_frame_step * 4);
    if (k->bright <= 0) {
        k->bright = 0;
        k->active = 0;
        return;
    }
    candy_sprite(c, k, k->bright & 0xFF, 2);
}

NOINLINE static void candy_paint(u8 *c, Candy *k)
{
    if (k->fading)
        candy_fade(c, k);
    else
        candy_draw(c, k);
}

/* 801DB22C: candy i of wave g at a random point of a circle (radius 256) around the opponent, 0x6C0 above his
 * head node and 0x200 towards -z, still. */
NOINLINE static void candy_spawn(int g, int i, u8 *c)
{
    Candy *k = &S.candy[g][i];
    u8 *o = g_actor[S.wave[g].side][0];     /* NEW CE: the wave's side (BAG1: c[CHAR_SIDE] ^ 1) */
    u8 *head;
    s32 a, ox, oz, hy;

    if (!o)
        o = c;
    a = Rand() & 0xFFF;          /* BAG1: rand() % 4096, rand() is never negative */
    head = AT(o, CHAR_NODES, u8 *) + o[CHAR_HEAD_NODE] * NODE_SIZE;
    ox = unlen(AT(o, CHAR_POS_X, s32));
    oz = unlen(AT(o, CHAR_POS_Z, s32));
    hy = unlen(AT(head, NODE_POS + 4, s32) - S.floor);
    k->pos[0] = (s16)(ox + (g_sin[a + 0x400] >> 4));
    k->pos[1] = (s16)(hy + 0x6C0);
    k->pos[2] = (s16)(oz + (g_sin[a] >> 4) - 0x200);
    k->vel[0] = k->vel[1] = k->vel[2] = 0;
    k->pad14 = 0x400;
    k->active = 0;
    k->hdiv = 0x100;
    k->bounces = 0;
    k->pad18 = 0;
    k->rot = 0;
    k->spin = 0;
    k->color = candy_colors[Rand() % 3];
    k->bright = 0x80;
    k->fading = 0;
    k->state = 0;
}

/* 801DBD88: the first free candy of wave g starts; none free: the wave is full. */
NOINLINE static void candy_next(int g, u8 *c)
{
    int i;

    for (i = 0; i < CANDIES; i++) {
        if (!S.candy[g][i].active) {
            candy_spawn(g, i, c);
            S.candy[g][i].active = 1;
            S.wave[g].full = 0;
            return;
        }
    }
    S.wave[g].full = 1;
}

/* Landing sound of wave g (801DB7D0 / 801DBB88): the first landing starts it; later ones restart it on the
 * same voice while it plays (Sfx_PlayOnVoice), else on a new one. */
NOINLINE static void land_sound(Wave *w)
{
    if (voice_is_land(w->voice))
        w->voice = (u16)Sfx_PlayOnVoice((s16)w->voice, SFX_LAND, -1, -1, -1);
    else
        w->voice = (u16)Sfx_Play(SFX_LAND, -1, -1, -1);
}

/* 801DB614: state 0, falling. On the floor: landing sound, then off in a random direction at 0.6 of the
 * falling speed, spinning (state 1). */
NOINLINE static void candy_fall(int g, int i, u8 *c)
{
    Candy *k = &S.candy[g][i];
    Wave *w = &S.wave[g];
    s32 step = g_frame_step, a = GRAVITY * step, r, dir;

    k->pos[1] = (s16)(k->pos[1] - (k->vel[1] * step + (step * a >> 1)));
    k->vel[1] = (s16)(k->vel[1] + a);
    if (k->pos[1] <= 0)
        k->pos[1] = 0;
    candy_draw(c, k);
    if (k->pos[1] > 0)
        return;
    if (!w->sounding) {
        w->voice = (u16)Sfx_Play(SFX_LAND, -1, -1, -1);
        w->sounding = 1;
    } else {
        land_sound(w);
    }
    w->landings++;
    w->sound_t = 0;
    r = Rand() & 0xFFF;
    k->vel[0] = g_sin[r + 0x400];
    k->vel[1] = (s16)(k->vel[1] * 6 / 10);
    k->vel[2] = g_sin[r];
    k->pad18 = 0x40;
    if (k->vel[0] == 0)
        dir = 1 - (Rand() % 2) * 2;
    else
        dir = k->vel[0] / (k->vel[0] < 0 ? -k->vel[0] : k->vel[0]);
    k->dir = (s16)dir;
    k->bounces++;
    k->spin = (s16)(dir << 7);
    k->active = (u8)((k->bounces / 4) ^ 1);
    k->state = 1;
}

/* 801DBA10: state 1, bouncing. On the floor: a landing sound when enough frames have passed since the last
 * (the spacing widens with the landings), then up again at 0.7 of its speed, slower sideways, spinning
 * less; from the first bounce on it fades. */
NOINLINE static void candy_bounce(int g, int i, u8 *c)
{
    Candy *k = &S.candy[g][i];
    Wave *w = &S.wave[g];
    s32 step = g_frame_step, a = GRAVITY * step, vy, thr;

    /* BAG1 adds the half-step term here (801DBA88), where state 0 subtracts it */
    k->pos[1] = (s16)(k->pos[1] + k->vel[1] * step + (step * a >> 1));
    k->vel[1] = (s16)(k->vel[1] - a);
    if (k->pos[1] < 0)
        k->pos[1] = 0;
    k->rot = (s16)(k->rot + k->spin * step);
    k->pos[0] = (s16)(k->pos[0] + quot(k->vel[0], k->hdiv) * step * 4);
    k->pos[2] = (s16)(k->pos[2] + quot(k->vel[2], k->hdiv) * step * 4);
    candy_paint(c, k);
    if (k->pos[1] > 0)
        return;
    if (!w->sounding) {
        w->voice = (u16)Sfx_Play(SFX_LAND, -1, -1, -1);
        w->sounding = 1;
        w->sound_t = 0;
    } else {
        thr = 0x1C - ((g_sin[w->spacing & 0xFFF] * 3) >> 9);
        if ((s32)w->sound_t >= thr) {
            land_sound(w);
            w->sound_t = 0;
            w->spacing = (u16)(w->spacing + ((w->landings >> 3) << 8));
            if (w->spacing >= 0x800)
                w->spacing = 0x800;
        }
    }
    k->spin = (s16)quot(k->dir << 6, k->bounces);
    vy = k->vel[1] < 0 ? -k->vel[1] : k->vel[1];
    k->vel[1] = (s16)(vy * 7 / 10);
    k->pad14 = 0;
    k->bounces++;
    k->hdiv = (s16)(k->hdiv + 0x80);
    k->active = (u8)(((k->bounces / 4) ^ 1) * k->active);
    if (k->bounces > 0)
        k->fading = 1;
}

/* 801DB3E4: one frame of wave g: its landing sound is forgotten once its voice plays something else; every
 * live candy moves; the next candy comes when the gap (4 frames, widening to 14) has passed; the wave ends
 * when it is full and no candy is left. */
NOINLINE static void wave_update(int g, u8 *c)
{
    Wave *w = &S.wave[g];
    s32 thr;
    int i, any = 0;

    w->sound_t = (u16)(w->sound_t + (u16)g_frame_step);
    if (w->sounding == 1) {
        int v = w->voice;
        if (v >= VOICES || g_voices[v][0] == 0xFFFF || g_voices[v][3] != SFX_LAND)
            w->sounding = 0;
    }
    for (i = 0; i < CANDIES; i++) {
        Candy *k = &S.candy[g][i];
        if (k->active != 1)
            continue;
        any = 1;
        if (k->state)
            candy_bounce(g, i, c);
        else
            candy_fall(g, i, c);
    }
    w->clock = (u16)(w->clock + (u16)g_frame_step);
    thr = (0xE000 - g_sin[(w->phase + 0x400) & 0xFFF] * 10) >> 12;
    if (w->full == 0 && (s16)w->clock >= thr) {
        candy_next(g, c);
        w->phase = (s16)(w->phase + 0x92);
        if (w->phase > 0x400)
            w->phase = 0x400;
        w->clock = 0;
    }
    if (w->full == 1 && !any)
        w->active = 0;
}

/* 801DB16C: paused: draw every live candy of wave g where it is. */
NOINLINE static void wave_draw_paused(int g, u8 *c)
{
    int i;

    for (i = 0; i < CANDIES; i++)
        if (S.candy[g][i].active == 1)
            candy_paint(c, &S.candy[g][i]);
}

/* 801DB00C: the attack event starts a wave (the next of three when one is running): its first candy at once,
 * timed against the request's length `frames`. BAG1 ignores the event value (her clip sends 1). */
NOINLINE static void wave_start(u8 *c, int side, int frames)
{
    Wave *w;
    int g, i;

    measure(c);
    g = (S.current + S.running) % WAVES;
    S.current = (u8)g;
    for (i = 0; i < CANDIES; i++)
        S.candy[g][i].active = 0;
    S.wave[g].side = (u8)side;   /* NEW CE */
    candy_spawn(g, 0, c);
    S.candy[g][0].active = 1;
    w = &S.wave[g];
    w->landings = 0;
    w->clock = 0;
    w->phase = 0;
    w->full = 0;
    w->voice = 0;
    w->spacing = 0x400;
    w->sounding = 1;             /* BAG1 801DB124: on, with voice 0 (forgotten on the next frame) */
    w->sound_t = 0;
    w->clock2 = 0;
    w->frames = frames;
    w->active = 1;
    S.running = 1;
}

void shorty1_effect_attack(u8 *c, int value, int frames)
{
    (void)value;
    port_pair_arm(&S.R, c);      /* NEW CE */
    wave_start(c, S.R.dst, frames);
}

/* Hand codes 101..103 / 107..109 and 0 (BAG1 801DAB54..801DAEB4): copy face frame `frame` from her second
 * model TIM (record 1's pixel origin) onto her first (record 0's): place 0 = 14 x 56 VRAM units, frames 14
 * apart, to (+0x32, +0x18); place 1 = 6 x 32 units from +0x2A, frames 6 apart, to (+0x31, +0x80) (code 0
 * writes place 1 at +0x32, as BAG1 801DAEA4 does). Columbo (1G) (BLINKS 1): place 1 only, code 0 at +0x31 too
 * (BAG1 801DA828; place 0's copy compiles away). */
void shorty1_face(u8 *c, int place, int frame, int force)
{
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    RECT r;

    if (!force && S.face[place] == frame)
        return;
    r.y = AT(tex, TEX1_Y, s16);
    if (place || BLINKS == 1) {
        r.x = AT(tex, TEX1_X, s16) + 0x2A + frame * 6;
        r.w = 6;
        r.h = 0x20;
        MoveImage(&r, AT(tex, TEX0_X, s16) + (force ? FACE_B_FORCE_X : 0x31), AT(tex, TEX0_Y, s16) + 0x80);
    } else {
        r.x = AT(tex, TEX1_X, s16) + frame * 0xE;
        r.w = 0xE;
        r.h = 0x38;
        MoveImage(&r, AT(tex, TEX0_X, s16) + 0x32, AT(tex, TEX0_Y, s16) + 0x18);
    }
    S.face[place] = (u8)frame;
}

/* 801DC0F0 (place 0) / 801DC1F4 (place 1): a blink runs 18 counts: half shut (6), shut (6), half shut (6),
 * open; request -1 resets, 1 starts one when none is running. */
NOINLINE static void shorty1_blink(u8 *c, int place, int request)
{
    u8 t;

    if (request == -1) {
        S.blink_on[place] = 0;
        S.blink_t[place] = 0;
        S.blink_phase[place] = 0;
        return;
    }
    if (request == 1 && !S.blink_on[place]) {
        S.blink_on[place] = 1;
        S.blink_t[place] = 0;
    }
    if (S.blink_on[place] != 1)
        return;
    t = S.blink_t[place];
    S.blink_phase[place] = t < 6 ? 1 : t < 12 ? 2 : t < 18 ? 1 : 0;
    shorty1_hand(c, (place ? 107 : 101) + S.blink_phase[place]);
    S.blink_t[place] += (u8)g_frame_step;
    if (!S.blink_phase[place])
        S.blink_on[place] = 0;
}

#ifndef PORT_COLUMBO1   /* Shorty only: Columbo as her second actor (BAG1 Columbo's own overlay has none of it) */
/* Her own second actor if it is Columbo (see the deviations above). */
NOINLINE static u8 *columbo(u8 *c)
{
    u8 *p = g_actor[c[CHAR_SIDE]][1];
    return p && p[CHAR_ID] == COLUMBO_ID ? p : 0;
}

/* 801DAED0, hand code 1500: Columbo jumps off. Once per overlay load (the counter stops when he lands): his actor comes on at the node he sat on,
 * her body goes back to the nodes without him (hand code 0x10001), and his jump sound plays on her side. */
/* 2026-11-10: he is placed through his pose frame's translation (+0x14B8.., the mapping above). The first version
 * wrote +0x14D8.. and was gated off after the runtime check; COLUMBO_RELEASE stays as the one switch. */
#define COLUMBO_RELEASE 1

void shorty1_columbo_release(u8 *c)
{
    u8 *p = columbo(c);
    u8 *seat;

    if (!COLUMBO_RELEASE || g_game_type == 4 || !p || S.columbo_t)
        return;
    S.columbo_t = 1;
    p[0] = 1;
    shorty1_hand(c, 0x10001);
    seat = AT(c, CHAR_NODES, u8 *) + COLUMBO_SEAT * NODE_SIZE;
    AT(p, CHAR_POSE_X, s32) = AT(seat, NODE_POS + 0, s32);
    AT(p, CHAR_POSE_Y, s32) = AT(seat, NODE_POS + 4, s32);
    AT(p, CHAR_POSE_Z, s32) = AT(seat, NODE_POS + 8, s32);
    g_sfx_pan = c[CHAR_SIDE] ? 1 : -1;
    Sfx_Play(SFX_JUMP, -1, -1, -1);
}

/* 801DD09C..801DD1EC: Columbo's jump while he is above his floor: up while the counter is under 24, then
 * down to the floor, drifting outwards 10 a frame (P1 to -x, P2 to +x); the counter only runs while he is
 * in the air (BAG1 skips it with the rest once he has landed, so he jumps once per overlay load). */
NOINLINE static void columbo_jump(u8 *c)
{
    u8 *p = columbo(c);
    s32 step = g_frame_step, y, floor;

    if (!p)
        return;
    y = AT(p, CHAR_POSE_Y, s32);
    floor = AT(p, CHAR_SPAWN_Y, s32);
    if (!(floor < y))
        return;
    y -= len((S.columbo_t - 24) * step);
    AT(p, CHAR_POSE_Y, s32) = y < floor ? floor : y;
    AT(p, CHAR_POSE_X, s32) += c[CHAR_SIDE] ? len(10 * step) : -len(10 * step);
    S.columbo_t = (u8)(S.columbo_t + step);
}
#endif

/* 801DCFA8: one blink chance per elapsed frame for each place (1 in 256, not while paused), Columbo's jump,
 * then every wave whose candies are due (24 frames before its request ends). Columbo (1G): BAG1 801DBC04, his one
 * blink, no jump, then the waves. */
void shorty1_effect_frame(u8 *c)
{
    u32 k;
    int g, live = 0;

    measure(c);
    for (k = 0; k < (u32)g_frame_step; k++)
        shorty1_blink(c, 0, !(Rand() & 0xFF) && !g_paused);
#if BLINKS == 2
    for (k = 0; k < (u32)g_frame_step; k++)
        shorty1_blink(c, 1, !(Rand() & 0xFF) && !g_paused);
#endif
#ifndef PORT_COLUMBO1
    if (S.columbo_t)
        columbo_jump(c);
#endif
    if (port_result(&S.R, c) == PORT_REFLECT)   /* NEW CE: a wave over the new target, landing at the */
        wave_start(c, S.R.dst, port_reflect_arrive(c));   /* native arrival time */
    if (S.running != 1)
        return;
    for (g = 0; g < WAVES; g++) {
        Wave *w = &S.wave[g];
        if (w->active == 1) {
            w->clock2 += g_frame_step;
            if (w->clock2 >= w->frames - 24) {
                if (g_paused)
                    wave_draw_paused(g, c);
                else
                    wave_update(g, c);
            }
        }
        live += w->active;
    }
    if (!live) {
        S.running = 0;
        S.current = 0;
    }
}

/* 801DD45C..801DD4CC (state part of init): Columbo's counter, his actor off, both blinks, every wave.
 * Columbo (1G): BAG1 801DBD64, all of his init: hand code 0, the blink reset, every wave. */
void shorty1_effect_reset(u8 *c)
{
#ifndef PORT_COLUMBO1
    u8 *p = columbo(c);
#endif
    int g;

    measure(c);
#ifndef PORT_COLUMBO1
    S.columbo_t = 0;
    if (p)
        p[0] = 0;
#endif
    shorty1_hand(c, 0);
    shorty1_blink(c, 0, -1);
#if BLINKS == 2
    shorty1_blink(c, 1, -1);
#endif
    S.running = 0;
    S.current = 0;
    for (g = 0; g < WAVES; g++)
        S.wave[g].active = 0;
    S.R.armed = 0;
}
