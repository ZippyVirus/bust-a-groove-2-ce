/*
 * robo1_attack.c -- BAG1 Robo-Z's attack (rings, energy cylinder, electric sparks), his camera shake and the
 * stage-11 hook, ported to his BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Robo-Z's own effect code (USA disc); no BAG2 Robo-Z Gold effect code runs.
 *
 * What it does (read from the BAG1 code below; not yet seen in either game):
 *   - Attack (BAG1 clip 63 sends attack event 0 on frame 43; `frames` = the frames left in the clip request):
 *     phase 1, the rings: eight additive rings (texture record 1 at (0, 0), 32 x 32, CLUT row 0, a 128 x 128
 *     quad) leave a point 200 up / 320 forward of his head node (+0x80A, BAG1 +0x36F2 = 12), one every 4 frames,
 *     and fly in a straight line to the opponent's root position (+0x810.., BAG1 +0x36F4..), each in `frames`
 *     frames, facing along their flight and growing (scale 0x960 + 400 per frame); at the target each fades out
 *     in 4 frames (alpha 0x80, -32 per frame). Sound 0x1B02 (here 0x2D02) with the first.
 *     Phase 2, the cylinder (when the eighth ring has faded): round the victim (and the second dancer of a pair
 *     such as Capoeira) an open eight-sided cylinder of radius victim base scale y * 4 + 200, textured with
 *     record 1's wave band ((0, 32), 33 x 48, CLUT row 3, additive), grows from the victim's spawn height up by
 *     sin(angle) * 15/16 (angle + 32 per frame, up to 0x400 = 3840 units) and fades after 6 frames (-4 per frame).
 *     Sound 0x1B03 (0x2D03) at volume 0x6E, faded out by 6 per frame once the angle reaches 0x300.
 *     Phase 3, the sparks (when the angle reaches 0x400): an additive 64 x 64 billboard of record 1's lightning
 *     frames ((0x20 | 0x60 | 0xA0, 0x18), size 0xC0) at five places round the victim (centre, +x+y, -x-y,
 *     -x+y, +x-y, 0x80 apart), 9 frames each, frames 0, 1, 2, (3 = none), 0, the CLUT row cycling 4..12 every
 *     frame. Sound 0x1B0A (0x2D0A). Then phase 4 (nothing drawn).
 *     Result (BAG1 801DAE9C): on the frame the attack is resolved the state goes 0 -> 1, the frame after it reads
 *     the victim's hit flag: a dodge ends the effect at once (and stops 0x1B02), a hit keeps it until the
 *     victim's knock-down timer runs out (then all three sounds stop).
 *     BAG1's victim reaction (state 200, effect 255 = none; BAG1 table 80054E78[11]) is the executable's.
 *     Parry (NEW CE code, decomp/ports/port_reflect.h): when the opponent counters, on the judgement frame the
 *     volley starts again from the parrier's +0x80B node at Robo-Z, the last ring arriving
 *     port_reflect_arrive() frames later; the cylinder and sparks then land on him. A re-counter swaps again.
 *   - Hand code 2100 (0x834; BAG1 clip 84 = 0x54, his rise, frame 44): camera shake for 24 frames.
 *
 * Source: BAG1 USA PLAYER1E/P_ROBOA1.DFS, DBI_ child 3, body loaded at 801DA778 (8646 bytes, bss 0x68D from
 * 801DC93E; P2 copy P_ROBOB1 at 801DDF94 differs only in its base; costume 2 P_ROBOA3 holds the same DBI_). Map
 * (Confirmed, disassembly notes/robo1_port/overlay/usa_robo_p1.lst):
 *   robo1_effect_attack  <- 801DA9A4 (BAG1 table 80059424[11])
 *   robo1_effect_frame   <- 801DACB8 (BAG1 table 80055924[11])
 *   robo1_effect_reset   <- 801DAD24, state part (BAG1 table 80057F34[11])
 *   result_update        <- 801DAE9C
 *   ring_spawn           <- 801DB0D8
 *   update_draw          <- 801DB2E4
 *   rings                <- 801DB564
 *   ring_draw            <- 801DB924
 *   cyl_update           <- 801DBBF0
 *   cyl_draw             <- 801DBD04
 *   cyl_points           <- 801DBD88
 *   quad_draw            <- 801DC104
 *   sparks               <- 801DC358 (+ its five-way jump table 801DA7AC, written as a switch)
 *   billboard            <- BAG1 exe 80035A30 (no BAG2 twin; notes/bdog_port/bag1_billboard.c, as Kelly (1G))
 *   robo1_camera_shake   <- hand handler 801DA8B8 case 2100
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/robo1_overlay.py; BAG1 USA -> BAG2):
 *   frame step / pause   800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   actors               80069390 -> g_actor[side][object] (Confirmed)
 *   ordering table       800774E4 -> g_ot; packets 80056D48 -> g_prim_next; camera 800613B8 -> g_screen_mat
 *   sine table           80051B74 -> g_sin 8004F800 (byte-identical)
 *   texture records      80057E54[side][11] -> g_tex_slots[side][id] (0x30-byte records; record 1 = BAG1 child 5:
 *                        u/v +0x3E/+0x3F, CLUT +0x44, tpage +0x46)
 *   SFX slots            80077540 -> g_voices (Pinky's mapping: [0] 0xFFFF = free, [3] = sound id)
 *   camera shake         800613AC -> g_camera_shake 8005E4C8 (Confirmed: BAG2 Robo-Z Gold's own hand handler
 *                        801D0ED0 writes 0x18 there for code 0x834; BAG2 8001510C is BAG1 80017CBC's shake)
 *   attack result        80068704 & 2 / 80068758[opp] +6 & 0x80 / +0xA -> port_result() (judgement), the
 *                        target's MatchSide recover_bars +0x22 (as Gas-O, decomp/gaso/overlay/gaso_attack.c)
 *   stage id             *(800979D4) == 11 -> robo1_bag1_stage11() (g_stage_id == his own stage)
 *   actor                +2 / +3 -> +4 / +5; +0x36F2 -> +0x80A; +0x36F4/F8/FC -> +0x810/814/818; +0x43BC (base
 *                        scale y) -> +0x1518; +0x43CC (spawn y) -> +0x1528; nodes inline +0x14 / 0x100 ->
 *                        *(+0x28) / 0xB0 (world matrix +0x2C, translation +0x40 in both)
 *   functions            Sfx_Play 800350E4 -> 8002D230; slot stop 80035198 -> 8002D2DC; slot volume 80035290 ->
 *                        8002D3C0 (Sfx_SetSlotVolume); the GTE/libgpu twins in tools/robo1_overlay.py FUNCTIONS
 *
 * BAG2 frames (NEW CE, Likely; Kitty-N (1G)'s rule): the rings are drawn in his frame (+0x14C4), the opponent's
 * position carried into it; the cylinder and sparks are drawn in the victim's frame, where its position is.
 *
 * BAG1 lengths (docs/PORTING_BAG1.md s4): the ring scale, the cylinder's +200 and its 3840 height, the sparks' size
 * and offsets are BAG1 world lengths for his BAG1 actor scale 128 (800558FC[11]) and are converted by his base
 * scale +0x1514 / 128 (bag1_len) where they are used; the head offset goes through his node matrix and the
 * radius term base scale y * 4 is the victim's own BAG2 size.
 *
 * Deviations: divisions by 0 give 0; no texture records: nothing drawn (the state still runs); a missing target
 * object: his own; the pair test is BAG2's (second object present and active, Gas-O's) for BAG1's ids 10 / 5; spark
 * frame u/v add record 1's u/v (BAG1's record 1 is page-aligned, u = v = 0); CLUT rows >= 12 (one past the TIM's
 * twelve rows, BAG1 VRAM (976, 12)) are not drawn; SFX slot numbers outside 0..13 read as free.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

typedef struct {                  /* libgpu POLY_GT4, 0x34 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2; u8 u2, v2; u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3; u8 u3, v3; u16 pad3;
} POLY_GT4;

_Static_assert(sizeof(POLY_FT4) == 0x28, "POLY_FT4");
_Static_assert(sizeof(POLY_GT4) == 0x34, "POLY_GT4");

#include "robo1_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/robo1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 a);
extern s32 rcos(s32 a);
extern s32 rsin(s32 a);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *t);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *s);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2,
                         s32 *sxy3, s32 *p, s32 *flag);
extern void SetPolyFT4(void *p);
extern void SetPolyGT4(void *p);
extern void SetSemiTrans(void *p, int abe);
extern int Sfx_Play(int id, int a, int b, int c);
extern void Sfx_StopSlot(int slot);
extern void Sfx_SetSlotVolume(int slot, int left, int right);

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table (0x1001 entries) */
extern u8 *g_prim_next;                  /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], cos at [a + 0x400], a < 0x1000 */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */
extern u8 *g_actor[2][2];                /* [side][object] */
extern volatile u16 g_voices[14][4];     /* SFX slots: [0] 0xFFFF = free, [3] = sound id */
extern volatile s32 g_camera_shake;      /* 8005E4C8: frames of camera shake left */
extern volatile s16 g_stage_id;          /* 8005FB56 g_StageId */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))
#define DRAW __attribute__((noipa))           /* keeps BAG1's arguments (the tests stub the draws by name) */

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_HEAD_NODE   0x80A   /* BAG1 +0x36F2: the rings' node (12, his head) */
#define CHAR_TARGET_NODE 0x80B   /* BAG1 +0x36F3: every dancer's chest-type node */
#define CHAR_POS         0x810   /* x, y, z: BAG1 +0x36F4 / +0x36F8 / +0x36FC */
#define CHAR_STAGE_MAT   0x14C4  /* drawing frame */
#define CHAR_SCALE_X     0x1514  /* base scale x, BAG1 +0x43B8 */
#define CHAR_SCALE_Y     0x1518  /* base scale y, BAG1 +0x43BC */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
/* dancer node */
#define NODE_SIZE        0xB0
#define NODE_MAT         0x2C    /* world matrix (both games), translation at +0x40 */
/* texture record 1 (BAG1 P_ROBOA1 child 5) */
#define REC1_U           0x3E
#define REC1_V           0x3F
#define REC1_CLUT        0x44
#define REC1_TPAGE       0x46
#define CLUT_ROWS        12      /* the TIM's CLUT rows */
/* MatchSide */
#define SIDE_RECOVER     0x22    /* s16 recover_bars (BAG1 80068758[side] +0xA, the knock-down timer) */

#define BAG1_SCALE       128     /* BAG1 800558FC[11]: his BAG1 lengths are sized for it */
#define ROBO1_STAGE      25      /* his stage id (roster id 38: stage ids 19..31 = roster ids 32..44) */
#define RINGS            8
#define LAUNCH_GAP       4       /* frames between two rings (801DB664: the last ring's timer >= 4) */
#define VOICES           14

/* Sounds: BAG1 0x1Bxx renumbered 0x2Dxx (the port's bank, docs/PORTING_BAG1.md s7) */
#define SFX_RINGS        0x2D02  /* BAG1 0x1B02 */
#define SFX_CYLINDER     0x2D03  /* BAG1 0x1B03 */
#define SFX_SPARKS       0x2D0A  /* BAG1 0x1B0A */

/* ---- BAG1 bss 801DC944..801DCFCB, in BAG1's layout (the tests compare it byte for byte) ---- */
typedef struct {                  /* 801DCB44 + i * 0x4C: one ring */
    s32 pos[3];                   /* +0x00 */
    s32 pad0c;
    s32 vel[3];                   /* +0x10: per frame */
    s32 pad1c;
    s32 alpha;                    /* +0x20: 0x80, fades after the flight */
    s32 timer;                    /* +0x24: frames since its launch */
    SVECTOR rot;                  /* +0x28: pitch, heading, 0 */
    VECTOR scale;                 /* +0x30: 0x960 + 400 per frame */
    s32 delta[3];                 /* +0x40: target - start */
} Ring;

typedef struct {                  /* 801DCDA4 + t * 0xE0 + k * 0x1C: cylinder point k (y..angle: k = 0 only) */
    s32 x, y, z, pad;
    s32 bright;                   /* +0x10 */
    s32 count;                    /* +0x14: frames since the cylinder started */
    s32 angle;                    /* +0x18: 0..0x400 */
} CylPoint;

typedef struct {                  /* 801DCF64 + t * 0x20 */
    s32 pad[4];
    s32 bright;                   /* +0x10: 0x80 */
    s32 size;                     /* +0x14: billboard size 0xC0 (stage 11: 0x80) */
    s16 frame;                    /* +0x18: lightning frame 0..3 (3 = none) */
    s16 row;                      /* +0x1A: CLUT row 4..12 */
    s32 step;                     /* +0x1C: place 0..4, 5 = done */
} Spark;

typedef struct {
    SVECTOR quad[2][8][4];        /* 801DC944: cylinder walls */
    Ring ring[RINGS];             /* 801DCB44 */
    CylPoint cyl[2][8];           /* 801DCDA4 */
    Spark spark[2];               /* 801DCF64 */
    s8 active;                    /* 801DCFA4 */
    u8 pad_a5[3];
    u8 snd[3];                    /* 801DCFA8: rings / cylinder / sparks sound started */
    s8 phase;                     /* 801DCFAB: 1 rings, 2 cylinder, 3 sparks, 4 done */
    s32 first;                    /* 801DCFAC: first ring not yet faded */
    s32 launched;                 /* 801DCFB0 */
    s32 frames;                   /* 801DCFB4: a ring's flight */
    s32 pad_b8;
    s16 voice[3];                 /* 801DCFBC: SFX slots of the three sounds */
    s16 volume;                   /* 801DCFC2: the cylinder sound's volume */
    s32 result;                   /* 801DCFC4: -1 pending, 0/1 resolved, 2 hit, 3 dodged */
    s16 calls;                    /* 801DCFC8: attack events since init */
    s8 pair;                      /* 801DCFCA: last target object (0, or 1 for a pair) */
    u8 pad_cb;                    /* 801DCFCB: end of BAG1's bss */
    /* NEW CE */
    u8 hit;                       /* the judgement's outcome (port_result) */
    u8 reflected;                 /* the volley comes from the parrier */
    PortPair R;                   /* the attack's source/target (port_reflect.h) */
} RoboState;

_Static_assert(__builtin_offsetof(RoboState, ring) == 0x801DCB44 - 0x801DC944, "rings");
_Static_assert(__builtin_offsetof(RoboState, cyl) == 0x801DCDA4 - 0x801DC944, "cylinder");
_Static_assert(__builtin_offsetof(RoboState, spark) == 0x801DCF64 - 0x801DC944, "sparks");
_Static_assert(__builtin_offsetof(RoboState, active) == 0x801DCFA4 - 0x801DC944, "active");
_Static_assert(__builtin_offsetof(RoboState, phase) == 0x801DCFAB - 0x801DC944, "phase");
_Static_assert(__builtin_offsetof(RoboState, voice) == 0x801DCFBC - 0x801DC944, "voices");
_Static_assert(__builtin_offsetof(RoboState, result) == 0x801DCFC4 - 0x801DC944, "result");
_Static_assert(__builtin_offsetof(RoboState, pad_cb) == 0x801DCFCB - 0x801DC944, "end of BAG1's bss");
_Static_assert(sizeof(Ring) == 0x4C && sizeof(CylPoint) == 0x1C && sizeof(Spark) == 0x20, "records");

/* Zero-initialised data in the overlay image (-fno-zero-initialized-in-bss), so every overlay load starts clean. */
static RoboState S = {{{{{0}}}}};

/* BAG1 data */
static const SVECTOR quad_verts[4] = {                /* 801DA77C: the ring's 128 x 128 quad */
    {-64, 64, 0, 0}, {64, 64, 0, 0}, {-64, -64, 0, 0}, {64, -64, 0, 0}};
static const u8 spark_uv[3][4] = {                    /* 801DA79C: u, -, v, - of lightning frames 0..2 */
    {0x20, 0, 0x18, 0}, {0x60, 0, 0x18, 0}, {0xA0, 0, 0x18, 0}};
static const VECTOR head_offset = {0, 200, 320, 0};   /* 801DC934 (z: the body's last two bytes, 0x140) */
static const u16 sound_ids[3] = {SFX_RINGS, SFX_CYLINDER, SFX_SPARKS};

NOINLINE static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

/* 32-bit wrapping product, as the R3000's mflo. */
static inline s32 mul(s32 a, s32 b)
{
    return (s32)((u32)a * (u32)b);
}

/* A BAG1 world length at his current BAG2 size (decomp/pinky/overlay/pinky_tarot.c bag1_len). */
NOINLINE static s32 bag1_len(u8 *c, s32 v)
{
    s32 base = AT(c, CHAR_SCALE_X, s32);

    return base > 0 ? quot(v * base, BAG1_SCALE) : v;
}

static inline u8 *records(u8 *c)
{
    return g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
}

static inline MATRIX *node_mat(u8 *a, int n)
{
    return (MATRIX *)(AT(a, CHAR_NODES, u8 *) + n * NODE_SIZE + NODE_MAT);
}

/* Object t of the side the attack flies at (BAG1: 80069390[side ^ 1][t]; NEW CE: the pair's target side). */
NOINLINE static u8 *target(u8 *c, int t)
{
    u8 *o = g_actor[S.R.dst][t];

    return o ? o : c;
}

/* BAG1 801DA9C8..801DAA34: a pair (both objects of the side are dancers). BAG1: id 10, or id 5 with its second
 * object's byte 0 == 1; BAG2's ids differ, so: the second object exists and is active (Gas-O's has_pair). */
NOINLINE static s8 pair_of(int side)
{
    u8 *o1 = g_actor[side][1];

    return (g_actor[side][0] && o1 && o1[0] == 1) ? 1 : 0;
}

/* NEW CE: point p of dancer a's frame carried into dancer c's frame (+0x14C4: world = R p + t, R orthonormal, so
 * p' = R_c^T (R_a p + t_a - t_c)); with equal frames that is p. */
NOINLINE static void to_frame(u8 *c, u8 *a, const s32 *p, s32 *out)
{
    MATRIX *fa = (MATRIX *)(a + CHAR_STAGE_MAT), *fc = (MATRIX *)(c + CHAR_STAGE_MAT);
    s32 w[3];
    int i;

    if (a == c) {
        for (i = 0; i < 3; i++)
            out[i] = p[i];
        return;
    }
    for (i = 0; i < 3; i++)
        w[i] = ((fa->m[i][0] * p[0] + fa->m[i][1] * p[1] + fa->m[i][2] * p[2]) >> 12) + fa->t[i] - fc->t[i];
    for (i = 0; i < 3; i++)
        out[i] = (fc->m[0][i] * w[0] + fc->m[1][i] * w[1] + fc->m[2][i] * w[2]) >> 12;
}

/* GTE rotation/translation = world -> screen composed with dancer o's frame (BAG1: the camera 800613B8). */
NOINLINE static void gte_frame(u8 *o, MATRIX *out)
{
    CompMatrix(&g_screen_mat, (MATRIX *)(o + CHAR_STAGE_MAT), out);
}

static void add_prim(u32 *ot, void *pk)
{
    u32 *tag = (u32 *)pk;

    *tag = (*tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

static inline int slot_id(int h)
{
    return (u32)h < VOICES ? g_voices[h][3] : -1;
}

static inline int slot_busy(int h)
{
    return (u32)h < VOICES && g_voices[h][0] != 0xFFFF;
}

/* BAG1 801DAB94..801DAC88 (and 801DAF88..801DB070): stop each of the three sounds still playing in its slot. */
NOINLINE static void stop_sounds(void)
{
    int k;

    for (k = 0; k < 3; k++)
        if (slot_busy(S.voice[k]) && slot_id(S.voice[k]) == sound_ids[k])
            Sfx_StopSlot(S.voice[k]);
}

/* ---- stage-11 hook ------------------------------------------------------------------------------------------ */

/* NEW CE (Likely): BAG1's overlay branches on the stage, *(800979D4)->id == 11 (Robo-Z's stage, 1P and VS alike;
 * it never reads the CPU flag +5). The port's counterpart is his own stage. The one place to change if the stage
 * work wants another rule (notes/robo1_port/OVERLAY.md "stage-11 hooks"). */
NOINLINE int robo1_bag1_stage11(void)
{
    return g_stage_id == ROBO1_STAGE;
}

/* ---- phase 1: the rings ------------------------------------------------------------------------------------- */

/* Where the volley leaves from, in his frame: BAG1 801DB0FC..801DB18C, his head node's matrix applied to
 * (0, 200, 320) plus its translation; NEW CE reflect: the parrier's +0x80B node. */
NOINLINE static void volley_source(u8 *c, s32 *out)
{
    u8 *src;
    MATRIX *m;
    VECTOR v;

    if (!S.reflected) {
        m = node_mat(c, c[CHAR_HEAD_NODE]);
        ApplyMatrixLV(m, (VECTOR *)&head_offset, &v);
        out[0] = v.vx + m->t[0];
        out[1] = v.vy + m->t[1];
        out[2] = v.vz + m->t[2];
        return;
    }
    src = g_actor[S.R.src][0];
    if (!src)
        src = c;
    to_frame(c, src, node_mat(src, src[CHAR_TARGET_NODE])->t, out);
}

/* 801DB0D8: ring i from the volley's source, aimed at the target's root position (BAG1 +0x36F4..). */
NOINLINE static void ring_spawn(u8 *c, int i)
{
    Ring *r = &S.ring[i];
    u8 *o = target(c, 0);
    s32 at[3], d, a;
    int k;

    volley_source(c, r->pos);
    to_frame(c, o, &AT(o, CHAR_POS, s32), at);
    for (k = 0; k < 3; k++) {
        r->delta[k] = at[k] - r->pos[k];
        r->vel[k] = quot(r->delta[k], S.frames);
    }
    d = SquareRoot0(mul(r->delta[0], r->delta[0]) + mul(r->delta[2], r->delta[2]));
    a = ratan2(r->delta[2], r->delta[0]);
    r->rot.vy = (s16)(0x400 - a);
    r->rot.vx = (s16)-ratan2(r->delta[1], d);
    r->rot.vz = 0;
}

/* 801DB924: one ring, an additive POLY_GT4 of record 1's (0, 0) 32 x 32, all four colours = its alpha. */
DRAW static void ring_draw(u8 *c, SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, VECTOR *pos,
                               SVECTOR *rot, VECTOR *scale, int i)
{
    u8 *rec = records(c);
    MATRIX m, f, w;
    VECTOR s;
    POLY_GT4 *pk;
    s32 xy[4], p, flag, otz;
    u8 a, u, v;

    if (!rec)
        return;
    RotMatrix(rot, &m);
    TransMatrix(&m, pos);
    s.vx = bag1_len(c, scale->vx);
    s.vy = bag1_len(c, scale->vy);
    s.vz = bag1_len(c, scale->vz);
    s.pad = 0;
    ScaleMatrix(&m, &s);
    gte_frame(c, &f);
    CompMatrix(&f, &m, &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    otz = RotTransPers4(v0, v1, v2, v3, &xy[0], &xy[1], &xy[2], &xy[3], &p, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    pk = (POLY_GT4 *)g_prim_next;
    g_prim_next += sizeof(POLY_GT4);
    SetPolyGT4(pk);
    SetSemiTrans(pk, 1);
    a = (u8)S.ring[i].alpha;
    pk->r0 = pk->r1 = pk->r2 = pk->r3 = a;
    pk->g0 = pk->g1 = pk->g2 = pk->g3 = a;
    pk->b0 = pk->b1 = pk->b2 = pk->b3 = a;
    pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
    pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
    pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
    pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
    u = rec[REC1_U];
    v = rec[REC1_V];
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = (u8)(u + 0x1F);
    pk->v0 = pk->v1 = v;
    pk->v2 = pk->v3 = (u8)(v + 0x1F);
    pk->clut = AT(rec, REC1_CLUT, u16);
    pk->tpage = (u16)(AT(rec, REC1_TPAGE, u16) + 0x20);
    add_prim(g_ot + (otz - 0x60), pk);
}

/* 801DB564: launch the next ring 4 frames after the last, move and fade them, draw them; phase 2 when all eight
 * have faded. */
NOINLINE static void rings(u8 *c)
{
    SVECTOR v[4];
    Ring *r;
    s32 fs, n;
    int i;

    for (i = 0; i < 4; i++)
        v[i] = quad_verts[i];
    if (S.launched > 0 && S.launched < RINGS && S.ring[S.launched - 1].timer >= LAUNCH_GAP) {
        ring_spawn(c, S.launched);
        S.launched++;
    }
    if (!g_paused) {
        if (!S.snd[0]) {
            S.voice[0] = (s16)Sfx_Play(SFX_RINGS, -1, -1, -1);
            S.snd[0] = 1;
        }
        n = S.launched;
        fs = g_frame_step;
        for (i = S.first; i < n; i++) {
            r = &S.ring[i];
            r->timer += fs;
            if (S.frames < r->timer) {
                r->alpha -= fs << 5;
                if (r->alpha < 0) {
                    r->alpha = 0;
                    S.first = i + 1;
                }
            } else {
                r->scale.vx += fs * 400;
                r->scale.vy += fs * 400;
                r->scale.vz += fs * 400;
                r->pos[0] += mul(r->vel[0], fs);
                r->pos[1] += mul(r->vel[1], fs);
                r->pos[2] += mul(r->vel[2], fs);
            }
        }
    }
    for (i = S.first; i < S.launched; i++) {
        r = &S.ring[i];
        ring_draw(c, &v[0], &v[1], &v[2], &v[3], (VECTOR *)r->pos, &r->rot, &r->scale, i);
    }
    if (S.first == RINGS) {
        S.phase = 2;
        if (slot_busy(S.voice[0]) && slot_id(S.voice[0]) == SFX_RINGS)
            Sfx_StopSlot(S.voice[0]);
    }
}

/* ---- phase 2: the cylinder ---------------------------------------------------------------------------------- */

/* 801DBD88: the eight points round target t (radius base scale y * 4 + 200, angles 0x200 * (k + 1)) and the
 * eight wall quads from the cylinder's height (point 0's y) down to the target's spawn height. */
NOINLINE static void cyl_points(u8 *c, int t)
{
    CylPoint *p = S.cyl[t];
    u8 *o;
    s32 r, a;
    s16 top, floor;
    int k, n;

    if (g_paused)
        return;
    o = target(c, t);
    r = (AT(o, CHAR_SCALE_Y, s32) << 2) + bag1_len(c, 200);
    for (k = 0, a = 0x200; k < 8; k++, a += 0x200) {
        p[k].x = (mul(rcos(a), r) >> 12) + AT(o, CHAR_POS + 0, s32);
        p[k].z = (mul(rsin(a), r) >> 12) + AT(o, CHAR_POS + 8, s32);
    }
    top = (s16)p[0].y;
    floor = (s16)AT(o, CHAR_SPAWN_Y, s32);
    for (k = 0; k < 8; k++) {
        SVECTOR *q = S.quad[t][k];
        n = (k + 1) & 7;
        q[0].vx = (s16)p[k].x; q[0].vy = top;   q[0].vz = (s16)p[k].z;
        q[1].vx = (s16)p[n].x; q[1].vy = top;   q[1].vz = (s16)p[n].z;
        q[2].vx = (s16)p[k].x; q[2].vy = floor; q[2].vz = (s16)p[k].z;
        q[3].vx = (s16)p[n].x; q[3].vy = floor; q[3].vz = (s16)p[n].z;
    }
}

/* 801DBBF0: grow (angle + 32 per frame; 0x400 starts phase 3), height = spawn y + sin * 15/16, fade after 6
 * frames; then the points. */
NOINLINE static void cyl_update(u8 *c, int t)
{
    CylPoint *p = &S.cyl[t][0];
    s32 fs;

    if (g_paused)
        return;
    fs = g_frame_step;
    p->count += fs;
    p->angle += fs << 5;
    if (p->angle >= 0x400) {
        p->angle = 0x400;
        S.phase = 3;
    }
    p->y = AT(target(c, t), CHAR_SPAWN_Y, s32) + bag1_len(c, (g_sin[p->angle & 0xFFF] * 15) >> 4);
    if (p->count >= 6) {
        p->bright -= fs << 2;
        if (p->bright < 0)
            p->bright = 0;
    }
    cyl_points(c, t);
}

/* 801DC104: one wall, an additive POLY_FT4 of record 1's wave band ((0, 32), 33 x 48, CLUT row 3), in the
 * target's frame. */
DRAW static void quad_draw(u8 *c, SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, int t)
{
    u8 *rec = records(c);
    MATRIX w;
    POLY_FT4 *pk;
    s32 xy[4], p, flag, otz;
    u8 b, u, v;

    if (!rec)
        return;
    gte_frame(target(c, t), &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    otz = RotTransPers4(v0, v1, v2, v3, &xy[0], &xy[1], &xy[2], &xy[3], &p, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    pk = (POLY_FT4 *)g_prim_next;
    g_prim_next += sizeof(POLY_FT4);
    SetPolyFT4(pk);
    SetSemiTrans(pk, 1);
    b = (u8)S.cyl[t][0].bright;
    pk->r0 = pk->g0 = pk->b0 = b;
    pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
    pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
    pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
    pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
    u = rec[REC1_U];
    v = rec[REC1_V];
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = (u8)(u + 0x20);
    pk->v0 = pk->v1 = (u8)(v + 0x20);
    pk->v2 = pk->v3 = (u8)(v + 0x50);
    pk->clut = (u16)(AT(rec, REC1_CLUT, u16) + 0xC0);
    pk->tpage = (u16)(AT(rec, REC1_TPAGE, u16) + 0x20);
    add_prim(g_ot + (otz - 0x60), pk);
}

/* 801DBD04 */
NOINLINE static void cyl_draw(u8 *c, int t)
{
    int k;

    for (k = 0; k < 8; k++)
        quad_draw(c, &S.quad[t][k][0], &S.quad[t][k][1], &S.quad[t][k][2], &S.quad[t][k][3], t);
}

/* ---- phase 3: the sparks ------------------------------------------------------------------------------------ */

/* BAG1 exe 80035A30 (notes/bdog_port/bag1_billboard.c), in dancer o's frame (NEW CE): a camera-facing POLY_FT4,
 * half size ((w * size) << 5) / 5 / otz by ((h * size) << 2) / otz; semi n = ABR n - 1. */
DRAW static void billboard(int r, int g, int b, SVECTOR *pos, int u, int v, int clut, int w, int h, int tpage,
                               int size, int semi, u32 *ot, u8 *o)
{
    MATRIX m;
    POLY_FT4 *q;
    s32 sxy, p, flag, otz, hw, hh;
    s16 sx, sy;

    gte_frame(o, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    otz = RotTransPers(pos, &sxy, &p, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    hw = ((((s16)w * size) << 5) / 5) / otz;
    hh = (((s16)h * size) << 2) / otz;
    q = (POLY_FT4 *)g_prim_next;
    g_prim_next += sizeof(POLY_FT4);
    SetPolyFT4(q);
    if (semi) {
        SetSemiTrans(q, 1);
        tpage |= (semi - 1) << 5;
    }
    q->r0 = (u8)r;
    q->g0 = (u8)g;
    q->b0 = (u8)b;
    q->u0 = (u8)u;           q->v0 = (u8)v;
    q->u1 = (u8)(u + w - 1); q->v1 = (u8)v;
    q->u2 = (u8)u;           q->v2 = (u8)(v + h - 1);
    q->u3 = (u8)(u + w - 1); q->v3 = (u8)(v + h - 1);
    q->clut = (u16)clut;
    q->tpage = (u16)tpage;
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    q->x0 = (s16)(sx - hw); q->y0 = (s16)(sy - hh);
    q->x1 = (s16)(sx + hw); q->y1 = (s16)(sy - hh);
    q->x2 = (s16)(sx - hw); q->y2 = (s16)(sy + hh);
    q->x3 = (s16)(sx + hw); q->y3 = (s16)(sy + hh);
    add_prim(ot + (otz - 0x60), q);
}

/* 801DC358: one frame of target t's sparks. */
NOINLINE static void sparks(u8 *c, int t)
{
    Spark *s = &S.spark[t];
    u8 *rec = records(c), *o = target(c, t);
    SVECTOR at;
    s32 dx, dy, dh;
    int f;

    if (!S.snd[2]) {
        S.voice[2] = (s16)Sfx_Play(SFX_SPARKS, -1, -1, -1);
        S.snd[2] = 1;
    }
    s->row++;
    if (s->row == 13) {
        s->frame++;
        if (s->frame == 4)
            s->frame = 0;
        s->row = 4;
        s->step++;
    }
    if (s->step == 5) {
        S.phase = 4;
        if (slot_busy(S.voice[2]) && slot_id(S.voice[2]) == SFX_SPARKS)
            Sfx_StopSlot(S.voice[2]);
    }
    switch ((u32)s->step) {                       /* 801DA7AC; steps >= 5 take case 0's place (801DC4F0) */
    case 1:  dx = 0x80;  dy = 0x80;  dh = 0xC0;  break;   /* 801DC514 */
    case 2:  dx = -0x80; dy = -0x80; dh = -0x40; break;   /* 801DC5B8 */
    case 3:  dx = -0x80; dy = 0x80;  dh = 0xC0;  break;   /* 801DC65C */
    case 4:  dx = 0x80;  dy = -0x80; dh = -0x40; break;   /* 801DC700 */
    default: dx = 0;     dy = 0;     dh = 0x40;  break;   /* 801DC7A4 */
    }
    at.vx = (s16)(AT(o, CHAR_POS + 0, s32) + bag1_len(c, dx));
    if (robo1_bag1_stage11())                     /* stage 11: from the victim's spawn height */
        at.vy = (s16)(AT(o, CHAR_SPAWN_Y, s32) + bag1_len(c, dh));
    else
        at.vy = (s16)(AT(o, CHAR_POS + 4, s32) + bag1_len(c, dy));
    at.vz = (s16)AT(o, CHAR_POS + 8, s32);
    at.pad = 0;
    f = s->frame;
    if (f >= 3 || !rec || s->row >= CLUT_ROWS)
        return;
    billboard((u8)s->bright, (u8)s->bright, (u8)s->bright, &at, rec[REC1_U] + spark_uv[f][0],
              rec[REC1_V] + spark_uv[f][2], (u16)(AT(rec, REC1_CLUT, u16) + (s->row << 6)), 0x40, 0x40,
              AT(rec, REC1_TPAGE, u16), bag1_len(c, s->size), 2, g_ot, o);
}

/* ---- the attack ------------------------------------------------------------------------------------------- */

/* 801DAA4C..801DAB90: rings reset, the first ring launched, the cylinder and sparks of each target reset. */
NOINLINE static void volley_start(u8 *c, int frames)
{
    Ring *r;
    int i;

    for (i = 0; i < RINGS; i++) {
        r = &S.ring[i];
        r->timer = 0;
        r->scale.vx = r->scale.vy = r->scale.vz = 0x960;
        r->alpha = 0x80;
    }
    S.frames = frames;
    S.first = 0;
    S.launched = 1;
    S.snd[0] = S.snd[1] = S.snd[2] = 0;
    S.volume = 0x6E;
    S.phase = 1;
    S.result = -1;
    ring_spawn(c, 0);
    for (i = 0; i < S.pair + 1; i++) {
        S.cyl[i][0].count = 0;
        S.cyl[i][0].bright = 0x80;
        S.cyl[i][0].y = AT(target(c, i), CHAR_SPAWN_Y, s32);
        S.cyl[i][0].angle = 0;
        S.spark[i].bright = 0x80;
        S.spark[i].frame = 0;
        S.spark[i].row = 4;
        S.spark[i].step = 0;
        S.spark[i].size = robo1_bag1_stage11() ? 0x80 : 0xC0;
    }
}

/* 801DA9A4: CharOverlay_HandlerC (chr, value, frames left in the clip request). Value 0 starts the effect; any
 * event while it runs starts it again; the sounds of an earlier event are stopped. */
void robo1_effect_attack(u8 *c, int value, int frames)
{
    if (value == 0)
        S.active = 1;
    S.pair = pair_of(c[CHAR_SIDE] ^ 1);
    if (S.active == 1) {
        port_pair_arm(&S.R, c);                   /* NEW CE: R.dst = his side ^ 1, BAG1's opponent */
        S.reflected = 0;
        S.hit = 0;
        volley_start(c, frames);
    }
    if (S.calls > 0)
        stop_sounds();
    S.calls++;
}

/* NEW CE (port_reflect.h): the parrier sends the volley back: eight rings from the parrier's +0x80B node at him,
 * the last arriving port_reflect_arrive() frames from now (LAUNCH_GAP * 7 frames after the first); then the
 * cylinder and sparks on him, as at his own attack. */
NOINLINE static void volley_reflect(u8 *c)
{
    s32 frames = port_reflect_arrive(c) - LAUNCH_GAP * (RINGS - 1);

    stop_sounds();
    S.reflected = 1;
    S.hit = 0;
    S.active = 1;
    S.pair = pair_of(S.R.dst);
    volley_start(c, frames > 0 ? frames : 1);
}

/* 801DAE9C: 0 -> 1 on the resolving frame; the frame after, a hit waits for the victim's recovery, a dodge ends the
 * effect at once. */
NOINLINE static void result_update(void)
{
    switch (S.result) {
    case 0:
        S.result = 1;
        break;
    case 1:                                       /* BAG1 80068758[opp] +6 & 0x80: the hit flag */
        S.result = S.hit ? 2 : 3;
        break;
    case 2:                                       /* BAG1 +0xA (knock-down timer) > 0: keep */
        if (AT(g_match_side[S.R.dst], SIDE_RECOVER, s16) > 0)
            break;
        S.active = 0;
        stop_sounds();
        break;
    case 3:
        S.active = 0;
        /* BAG1 (801DAF88) stops only the rings: its dodge always falls in phase 1. NEW CE 2026-11-16 (user report
         * "When an opponent parries Robo Z's 1st groove attack, the sound effect continues playing over and over"):
         * a reflected volley is judged a bar after the parry, in phase 2 or 3, when the looping cylinder hum
         * (SFX_CYLINDER) or sparks crackle (SFX_SPARKS) already plays, and update_draw (their only stops) never runs
         * again once inactive. stop_sounds() stops each slot only while it still holds that sound, so BAG1's
         * phase-1 dodge stops the same one slot as before. */
        stop_sounds();
        break;
    }
}

/* 801DB2E4: the phase's update and draw, then the cylinder sound's fade. */
NOINLINE static void update_draw(u8 *c)
{
    int t;

    switch (S.phase) {
    case 1:
        rings(c);
        break;
    case 2:
        if (robo1_bag1_stage11()) {
            cyl_update(c, 0);
            cyl_draw(c, 0);
        } else {
            for (t = 0; t < S.pair + 1; t++) {
                cyl_update(c, t);
                cyl_draw(c, t);
            }
        }
        if (!S.snd[1]) {
            S.voice[1] = (s16)Sfx_Play(SFX_CYLINDER, 0x6E, 0x6E, -1);
            S.snd[1] = 1;
        }
        break;
    case 3:
        if (robo1_bag1_stage11()) {
            sparks(c, 0);
        } else {
            for (t = 0; t < S.pair + 1; t++)
                sparks(c, t);
        }
        break;
    }
    if (S.phase < 2)
        return;
    if (S.cyl[0][0].angle >= 0x300) {
        S.volume = (s16)(S.volume - g_frame_step * 6);
        if (S.volume < 0)
            S.volume = 0;
    }
    if (slot_id(S.voice[1]) == SFX_CYLINDER)
        Sfx_SetSlotVolume(S.voice[1], S.volume, S.volume);
    if (S.volume == 0 && slot_id(S.voice[1]) == SFX_CYLINDER)
        Sfx_StopSlot(S.voice[1]);
}

/* NEW CE: the judgement read (port_result, alone in its function so that tools/port_reflect_check.py finds its one
 * attack_state test in straight-line code). */
NOINLINE static int judge(u8 *c)
{
    return port_result(&S.R, c);
}

/* 801DACB8: CharOverlay_HandlerB. */
void robo1_effect_frame(u8 *c)
{
    int r = judge(c);                             /* NEW CE: BAG1's 80068704 & 2, read on the judgement */

    if (r == PORT_REFLECT) {
        volley_reflect(c);
    } else if (r != PORT_PENDING) {               /* hit or dodge: resolved */
        S.hit = r == PORT_HIT;
        if (S.result == -1)
            S.result = 0;
    }
    if (S.active != 1)
        return;
    result_update();
    update_draw(c);
}

/* Hand handler 801DA8B8, code 2100 (BAG1: 800613AC = 0x18; BAG2 Robo-Z Gold's handler 801D0ED0 the same). */
void robo1_camera_shake(void)
{
    g_camera_shake = 0x18;
}

/* 801DAD24, after the node copies and hand code 0 */
void robo1_effect_reset(u8 *c)
{
    (void)c;
    S.active = 0;
    S.phase = 0;
    S.calls = 0;
    S.reflected = 0;
    S.R.armed = 0;
    stop_sounds();                                /* NEW CE 2026-11-16: no looping sound outlives the effect */
}
