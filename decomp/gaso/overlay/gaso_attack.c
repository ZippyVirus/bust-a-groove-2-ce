/*
 * gaso_attack.c -- Gas-O's BAG1 attack and gas effects, ported to his BAG2 overlay.
 *
 * What the attack looks like (read from the BAG1 code below): a glass jar (his prop model)
 * drops from above onto the opponent, and onto both members of a pair such as Capoeira. On
 * landing a burst of gas (eight textured quads between a floor ring and an expanding top
 * ring, additive, fading) blows out of it, and 33 frames later grey smoke puffs rise from
 * the victim's head in a loop of four while a cough sound repeats. If the attack is dodged
 * the jar vanishes as soon as the attack is resolved; on a hit it stays until the victim gets
 * up. Inside it the victim chokes: BAG1's own victim pose (clip 70, lent to the victim, see
 * "Victim pose" below). Separately, dance clips fire hand code 0x76E: four jets of eight smoke
 * puffs blow out of his body (node 8, the gas tank) and fade.
 *
 * Hits, knock-down and score are resolved by the executable (Game Flow MatchSide), as for
 * Frida's wolf, Hamm's burger and Pinky's cards; the effect is visual and sound, plus the
 * victim pose clip it lends.
 *
 * Parry (NEW CE code, 2026-11-12, decomp/ports/port_reflect.h): the result is read as native BAG2
 * effects read it (Heat_CheckArrival 801CC860). When the opponent counters, the jar leaves the
 * parrier and drops onto Gas-O himself at the native arrival time, the pose is lent to him (the
 * exe plays HitReactionClip[Gas-O][0] = 0x6C on the original attacker when a reflected attack
 * lands) and a re-counter sends it back again. BAG1 only ever dropped the jar on side ^ 1.
 *
 * Source: BAG1 USA PLAYER1E/P_GAS_A1.DFS, DBI_ child, body loaded at 801DA778 (P2 copy
 * P_GAS_B1 at 801DDF94 is the same code apart from the prop pointer 80069388); full listing
 * notes/gaso_port/research/gas_overlay.asm.
 *   gas_attack      <- 801DAAA4  attack event (BAG1 exe table 80059424[side][9])
 *   smoke_spawn     <- 801DAC8C  four head-smoke puffs for a target
 *   gas_frame       <- 801DAF54  per-frame hook (BAG1 table 80055924[side][9])
 *   gas_reset       <- 801DB078  init, state part (801DB2BC..801DB2DC)
 *   hit_update      <- 801DB2E8  result state machine (sound 0x1806, end of the effect)
 *   jar_update      <- 801DB4B8  per target: fall / gas / smoke, then draw the jar
 *   jar_fall        <- 801DB5D8
 *   jar_draw        <- 801DB730
 *   gas_update      <- 801DBA2C
 *   gas_draw        <- 801DBBA8 + 801DC5F8 (one POLY_FT4 per quad)
 *   smoke_update    <- 801DBC2C
 *   smoke_draw      <- 801DBF8C  (+ cough sound 0x180A)
 *   gas_build       <- 801DC180  the 16 ring points and 8 quads
 *   puffs_emit      <- 801DC86C  (hand code 0x76E, BAG1 hand handler 801DA9C8)
 *   puffs_update    <- 801DCACC
 *
 * Labels: Confirmed = read from the code of both games (or byte-identical routines);
 * Likely = strong evidence, not yet seen in the running game. Evidence and the full table:
 * notes/gaso_port/OVERLAY.md.
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/gaso_overlay.py):
 *   character pointers  80069390 -> g_actor[side][object]   (Confirmed, docs/PORTING_BAG1.md 4)
 *   prop pointer        80069380 (P1 copy) / 80069388 (P2 copy) -> g_prop[side][0]; BAG1's
 *                       second jar is the prop node's +0xEC link -> +0x9C (Confirmed: both
 *                       loaders build two one-node copies linked there, BAG1 800398B4 for
 *                       id 9, BAG2 FUN_80030A4C for ids 7/15; id 22 needs the same, see notes)
 *   frame step / pause  800774E8 / 800674A4 -> g_frame_step / g_paused (Confirmed)
 *   world->screen       800613B8 -> g_screen_mat, composed with the dancer's stage frame
 *                       +0x14C4 as every BAG2 dancer effect (native 80019BA4 composes the
 *                       victim's, Hamm's burger and Pinky's cards their own) (Likely)
 *   ordering table      800774E4 -> g_ot; packets 80056D48 -> g_prim_next (Confirmed)
 *   texture records     80057E54[side][id] -> g_tex_slots[side][id]  (Confirmed layout)
 *   HUD/effect records  80058FF4 -> g_hud_tex (80055FCC): BAG2 native stage overlays draw the
 *                       same 16-frame smoke table with record 3's CLUT row 11 and record 0's
 *                       tpage (stage row 233, 801DBF0C..801DBFA0) (Confirmed)
 *   attack result       80068704 & 2 (BAG1 global) and 80068758+side*0x14 (+6 & 0x80 hit,
 *                       +0xA knock-down timer) -> g_match_side (attack_state +0x2C, hit_flag
 *                       +0x2D, recover_bars +0x22) exactly as Hamm's runtime-tested burger
 *   victim position     +0x36F4/+0x36FC -> +0x810/+0x818 (Confirmed)
 *   victim spawn Y      +0x43CC -> +0x1528 (Confirmed: BAG1 actor setup 80032190 and BAG2
 *                       8002B508 write position, spawn and anchor from the same word)
 *   base scale x/y/z    +0x43B8/+0x43BC/+0x43C0 -> +0x1514/+0x1518/+0x151C (Confirmed, same)
 *   target node         +0x36F2 -> +0x80A; nodes inline +0x14 stride 0x100 -> *(+0x28)
 *                       stride 0xB0; world matrix +0x2C, translation +0x40 (Confirmed)
 *   rsin / rcos         80049E1C / 80049EEC -> 80044FCC / 8004509C (Confirmed, identical
 *                       apart from the table address)
 *   billboard sprite    80035F10 (and 80035A30, the same with the world matrix set) ->
 *                       Sprite_Billboard 8002DDE4: same arguments, BAG2's size scales with
 *                       its projection distance (Likely; native stage 233 draws this smoke
 *                       through its matrix-setting twin 8002DB48)
 *   prop draw           80016988 / 8002DC18 -> PropMatrices 80013430 / PropDraw 80029D84,
 *                       with Hamm's BAG2 light set-up (Confirmed by Hamm at runtime)
 *   sounds              0x1806 -> 0x2406 (result), 0x180A -> 0x240A (cough)
 *   victim actor record 800693A8 (+0x34 root-travel radius, set to 0x7FFFFFFF while the jar
 *                       sits, restored from +0x38): no BAG2 per-actor radius exists; not ported
 *   victim clip tables  +0x370C frames / +0x3710 clips -> +0x828 / +0x824, events +0x82C
 *                       (Confirmed: BAG2 set-up 80030B20..80030B6C, 80012418, 80012490)
 *
 * BAG1 world lengths are sized for his BAG1 actor scale 800558FC[9] = 116; every BAG1
 * constant length (heights, speeds, gravity, offsets, jar scale offsets) is converted by
 * base/116 (own_len), as Pinky's bag1_len. Terms BAG1 derives from a dancer's own base scale
 * or node matrices already carry that dancer's BAG2 size.
 *
 * Deviations from BAG1, all defensive or forced by BAG2 having no equivalent:
 *   - no opponent (not seen in a match): nothing is targeted;
 *   - pair = the opponent's second object exists and is active (byte 0 == 1); BAG1 tested
 *     BAG1 ids 10 (always) and 5 (companion byte 0 == 1), BAG2 ids differ;
 *   - jar height per victim: BAG1's table is indexed by BAG1 ids; here by BAG2 ids, with the
 *     BAG1 value of the same character and 0x186 (BAG1's common value) for the others; BAG1's
 *     wider jar for BAG1 stage 11 / BAG1 id 13 has no BAG2 counterpart;
 *   - the gas quads' OT index (BAG1 otz - 0x60 - 500) is clamped at 0;
 *   - smoke frame u/v add the HUD record's u/v, as the BAG2 native users of the sheet do;
 *   - NEW CE 2026-11-17: the jar waits at JAR_HOVER over its target until the attack is
 *     judged a hit, for the forward attack and for a reflect alike (jar_fall);
 *   - NEW CE 2026-11-17: jar height and width for the BAG2 natives from their own models
 *     (jar_height);
 *   - the victim pose: BAG1 dancers carry it as their own clip 70, BAG2 dancers have none, so
 *     the overlay lends BAG1's to the victim while the attack runs (pose_lend); its root x/z
 *     are the victim's stance's, its hip height the stance's lowered as BAG1 lowers it.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#include "gaso_attack.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/gaso_overlay.py FUNCTIONS / GLOBALS) ---- */
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);     /* 8004588C = BAG1 8004ACCC */
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);                    /* 8004633C = BAG1 8004BA5C */
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);       /* 8004572C = BAG1 8004AB6C */
extern void SetRotMatrix(MATRIX *m);                                /* 80045F4C = BAG1 8004AFFC */
extern void SetTransMatrix(MATRIX *m);                              /* 80045FDC = BAG1 8004B08C */
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3,
                         s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3,
                         s32 *p, s32 *flag);                        /* 8004619C = BAG1 8004B56C */
extern void SetPolyFT4(POLY_FT4 *p);                                /* 8004AE6C = BAG1 8004FB0C */
extern void SetSemiTrans(POLY_FT4 *p, int abe);                     /* 8004AD9C = BAG1 8004FA0C */
extern int Rand(void);                                              /* 8004B5DC = BAG1 800500FC */
extern int rsin(int a);                                             /* 80044FCC = BAG1 80049E1C */
extern int rcos(int a);                                             /* 8004509C = BAG1 80049EEC */
extern int Sfx_Play(int id, int a, int b, int c);                   /* 8002D230 = BAG1 800350E4 */
extern void Sprite_Billboard(int r, int g, int b, SVECTOR *pos, int u, int v, int clut,
                             int w, int h, int tpage, int size, int semi,
                             u32 *ot);                              /* 8002DDE4 ~ BAG1 80035F10 */
extern void PropMatrices(u8 *prop, MATRIX *m, s32 *scale);          /* 80013430 = BAG1 80016988 */
extern void PropDraw(u8 *prop);                                     /* 80029D84 ~ BAG1 8002DC18 */
extern void SetColorMat(void *m);                                   /* 80045FAC (Hamm's prop draw) */
extern void SetBackColor(int r, int g, int b);                      /* 8004603C (Hamm's prop draw) */

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern u8 *g_actor[2][2];                /* [side][object]: object 0 = the character */
extern u8 *g_prop[2][2];                 /* [side][0]: prop model of the side's character */
extern u8 g_match_side[2][0x32];         /* MatchSide records (Game Flow) */
extern MATRIX g_screen_mat;
extern u8 *volatile g_light;             /* light matrix pointer native prop draws set */
extern u32 *g_ot;                        /* current ordering table */
extern POLY_FT4 *g_prim_next;            /* next free packet */
extern u8 *g_tex_slots[2][32];           /* [side][id] -> texture records (native table, capacity 32) */
extern u8 g_hud_tex[];                   /* HUD/effect texture records, 0x30 bytes each */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_ID          4
#define CHAR_SIDE        5
#define CHAR_NODES       0x28
#define CHAR_TARGET_NODE 0x80A   /* BAG1 +0x36F2 */
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4
#define CHAR_BASE_X      0x1514  /* BAG1 +0x43B8 */
#define CHAR_BASE_Y      0x1518  /* BAG1 +0x43BC */
#define CHAR_BASE_Z      0x151C  /* BAG1 +0x43C0 */
#define CHAR_SPAWN_Y     0x1528  /* BAG1 +0x43CC */
#define CHAR_LIGHT       0x155C  /* Hamm's prop draw: light, colour matrix, back colour */
#define CHAR_COLOR_MAT   0x157C
#define CHAR_BACK_COLOR  0x159C
/* dancer / prop node */
#define NODE_SIZE        0xB0
#define NODE_MATRIX      0x2C
#define NODE_POS         0x40
#define NODE_NEXT        0x9C    /* BAG1 +0xEC: the second jar */
#define GAS_NODE         8       /* BAG1 chr+0x814: the node the 0x76E jets leave from */
/* texture record (first record = his first model TIM) */
#define TEX_U            0x0E
#define TEX_V            0x0F
#define TEX_CLUT         0x14
#define TEX_TPAGE        0x16
#define HUD_SMOKE_CLUT   0xA4    /* record 3's CLUT (+0x90 + 0x14) */
/* Victim pose. BAG1 80022564 gives attacker 9 its own victim state 0x7B, which plays clip 70
 * (state table 800558B3): one pose shared by every BAG1 dancer (the same 19 joint angles in
 * 12 of the 14 BAG1 clip sets, Strike and Kitty-N bend one leg joint, track 5, differently;
 * two equal keys; only the root differs). The victim chokes: right arm
 * thrown up over the head, left hand at the mouth, knees bent in. BAG1 blends into it (0x400,
 * +0x100 a frame), holds it until the knock-down timer runs out and blends back into the basic
 * step (Confirmed at runtime, notes/gaso_port/runtime/bag1_jar/). No BAG2 dancer has this
 * clip (Heat's nearest of 101 is ~20 degrees off on average; pose_match.py there), so the
 * overlay lends it: from his attack until the jar goes, the victim's clip slot POSE_CLIP
 * points at a copy of BAG1's clip with the victim's own root, and HitReactionClip[22][0] =
 * state 0x6C (native_tables) plays that slot (state table 80052C00 = 70, the second pre-song
 * stance, requested only before a song; BAG2's default blend 0x400 / +0x100 as BAG1's 0x7B).
 * The exe requests, holds (recover_bars, 3 bars) and releases it as any hit reaction. */
#define CHAR_CLIP        0x154C  /* clip playing (u32) */
#define CHAR_CLIP_COUNT  0x820
#define CHAR_CLIP_PTRS   0x824   /* u8 *[count]: clip data, after its size word */
#define CHAR_CLIP_FRAMES 0x828   /* u16[count] */
#define CHAR_CLIP_EVENTS 0x82C   /* u8 *[count]: clip + o + *(clip + o), o = *(u32 *)clip */
#define POSE_CLIP        70
#define STANCE_CLIP      71      /* BAG2 role of BAG1 clip 60, the stance (build_frida_model) */
#define POSE_SIZE        348
#define POSE_TRACKS      7       /* track count and list, 20 bytes */
#define SIDE_RECOVER     0x22
#define SIDE_ATTACK      0x2C
#define SIDE_HIT         0x2D

#define SFX_RESULT       0x2406  /* BAG1 0x1806 */
#define SFX_COUGH        0x240A  /* BAG1 0x180A */
#define BAG1_GASO_SCALE  116     /* BAG1 800558FC[9] */

/* NEW CE: height above the target's floor (BAG1 units) where an unjudged jar waits. The drop
 * starts at 0x1000 (BAG1, 16 frames to the floor at own_len(32) a frame squared): the jar
 * falls about 10 frames to this height, waits, and after a hit falls the last 0xA00 in about
 * 13 frames. */
#define JAR_HOVER        0xA00

/* Jar falling onto a target (BAG1 801DD144 + i*0x30: +0 x, +4 y, +8 z, +0x14 vy, +0x28 timer). */
typedef struct { s32 x, y, z, vy, timer; } Jar;
/* Head smoke (801DD1A4 + i*0xC0 + k*0x30: +0/4/8 pos, +0x10 vx, +0x14 vy, +0x24 size, +0x28 timer). */
typedef struct { s32 x, y, z, vx, vy, size, timer; } Smoke;
/* Gas burst (801DD324 + i*0x300, ring point 0: +4 y, +0x14 vy, +0x20 bright, +0x28 timer)
 * and its quads (801DCF44 + i*0x100: 8 quads of four SVECTORs). The ring points themselves
 * are recomputed on every update, so only the quads are kept. */
typedef struct { s32 y, vy, bright, timer; SVECTOR quad[8][4]; } Gas;
/* Body puff (801DD924 + k*0x180 + n*0x30: +0/4/8 pos, +0x10/14/18 velocity <<12, +0x20 bright,
 * +0x24 size, +0x28 timer, +0x2C animation frame). */
typedef struct { s32 x, y, z, vx, vy, vz, bright, size, timer, frame; } Puff;

/* BAG1 bss 801DD144..801DDF94. Placed in the overlay's bss (NOLOAD, zeroed by the DBI loader
 * 8001F7E0 on every load); as in BAG1 every field is written before it is read, after
 * gas_reset clears the run flags. */
static struct {
    Jar jar[2];
    Smoke smoke[2][4];
    Gas gas[2];
    Puff puff[4][8];
    s32 first[6];        /* 801DDF34: first live record, [0..1] head smoke, [2..5] puff jets */
    s32 count[6];        /* 801DDF54: records released */
    s32 ring2[2];        /* 801DDF6C: top ring radius */
    s32 gas_v[2];        /* 801DDF74: texture rows of the gas (0x1F..0x3F) */
    s32 elapsed;         /* 801DDF7C */
    s8 pair;             /* 801DDF84: last target index (0, or 1 for a pair) */
    s8 hit;              /* 801DDF88: result state, -1 = attack not resolved yet */
    PortPair R;          /* NEW CE: who drops the jar on whom (BAG1 s32 pair/hit narrowed to make room:
                          * G may not grow, test_gaso_overlay's +0x3EA7 limit) */
    s32 cough_timer;     /* 801DDF90 */
    s16 start_at;        /* 801DDF80: frames left - 16 */
    s8 active;           /* 801DDF24 */
    u8 landed[2];        /* 801DDF26 */
    s8 puffs_on;         /* 801DDF28 */
    s8 cough_on;         /* 801DDF29 */
    /* BAG2 only: the victim pose lent to the targets (pose_lend) and what target i's slot held.
     * One copy: a pair's objects share their clip tables, or take the first object's root.
     * (Two would reach P2 +0x3EA7, the bytes the exe reads for Capoeira, test_gaso_overlay.) */
    u32 pose[POSE_SIZE / 4];
    struct { u8 *actor, *clip, *events; u16 frames; u8 seen; } lent[2];
} G __attribute__((section(".bss.gaso")));

static const MATRIX identity = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, 0, {0, 0, 0}};

/* Jar height per victim, BAG1 801DCECC[BAG1 id] (x4 = prop scale Y), here by BAG2 id:
 * Heat 0x19A, Strike 0x212, Kelly 0x1A4, Shorty 0x15E, Kitty-N 0x1B8, Hiro 0x1D6,
 * Capoeira/Robo-Z 0x186, Columbo 0x96, Frida/Hamm 0x186, Pinky 0x1CC, Gas-O 0x17C;
 * characters BAG1 does not have take 0x186, BAG1's common value.
 * NEW CE (2026-11-17, user: "too small for a character like Bi-O"): the BAG2 natives
 * (ids 0..17) are sized from their own BAG2 models, relative to Heat's 0x19A. The jar's
 * height does not follow the victim's actor scale (own_len is Gas-O's), so a native's
 * height = 0x19A x (its basic-step height x CharDrawParam) / (Heat's 44760 x 85), never
 * below the BAG1 value above. CharDrawParam (retail 80052C7C) is the actor scale (85 =
 * BAG1 128): Bi-O 98, Strike 98, H-Kong 98, Pander 92, Hiro 92. Model heights and
 * radii: lowest to highest vertex and largest horizontal distance of the retail model
 * (BUST2.BIN rows from 80056850) in its basic step, key 0 (clip_ground.py's posing;
 * notes/gaso_jar_timing_20261117/jar_sizes.txt). Bi-O: 48858 x 98, so 0x204 (was 0x186).
 * The top four bits widen the jar by n/16: the width already follows the victim's
 * actor scale (base x 12), but not the model's girth; n = ceil(16 x (radius / Heat's
 * 17683 - 1)). Bi-O's radius is 23083 (+5/16). */
#define JAR_WIDE(n)      ((n) << 12)
#define JAR_HEIGHT_MASK  0x0FFF
static const u16 jar_height[32] = {
    0x19A, 0x212|JAR_WIDE(1), 0x188|JAR_WIDE(1), 0x186, 0x1A4, 0x184, 0x1C6, 0x1B8|JAR_WIDE(4),   /* Heat Strike Comet Tsutomu Kelly Shorty Pander Kitty-N */
    0x1D6, 0x204|JAR_WIDE(5), 0x194, 0x1AD|JAR_WIDE(3), 0x096|JAR_WIDE(5), 0x186|JAR_WIDE(5), 0x186|JAR_WIDE(3), 0x1BF,   /* Hiro Bi-O Capoeira Robo-Z Columbo SushiBoy Chichi Doi */
    0x1BC|JAR_WIDE(6), 0x1EF, 0x186, 0x186, 0x186, 0x1CC, 0x17C, 0x186,   /* McLoad H-Kong 18 Frida Hamm Pinky Gas-O */
    0x186, 0x186, 0x186, 0x186, 0x186, 0x186, 0x186, 0x186,
};

/* 801DCF04..801DCF40: jet start offsets in node 8's frame, [down/back][left/right] */
static const VECTOR jet_offset[2][2] = {
    {{0x1A90, 0x2580, 0x1C20, 0}, {-0x1DB0, 0x2580, 0x1F40, 0}},
    {{0x640, -0x1DB0, -0xFA0, 0}, {-0x960, -0x1DB0, -0xFA0, 0}},
};
/* 801DA79C / 801DA7AC: jet directions */
static const VECTOR jet_dir[2] = {{0, -0x1000, 0, 0}, {0, 0, -0x1000, 0}};

/* 801DCE4C: 16 smoke frames on the HUD sheet {u, v, w, h} (the same table BAG2's native
 * stage overlays use) */
static const struct { u8 u, v; s16 w, h; } smoke_frame[16] = {
    {0x00, 2, 15, 11}, {0x10, 2, 15, 11}, {0x1F, 2, 16, 12}, {0x2F, 1, 17, 14},
    {0x41, 0, 21, 16}, {0x5A, 2, 27, 19}, {0x77, 1, 32, 24}, {0x98, 2, 40, 28},
    {0xC0, 2, 40, 29}, {0x00, 18, 40, 29}, {0x28, 18, 40, 29}, {0x50, 27, 40, 28},
    {0x78, 34, 40, 29}, {0xA0, 35, 40, 29}, {0xC8, 34, 40, 29}, {0x00, 47, 39, 25},
};

/* BAG1 victim pose: clip 70 of BAG1 Heat (PLAYER2/P_HEATA2.DFS; the BAG1 and BAG2 clip formats
 * and joint numbering are the same, tools/bag2anim.py). 2 frames, step 1, tracks 0..18, two
 * equal keys; root x/y/z start values 20 / 1443 / -17 (replaced per victim, pose_lend); no
 * events. */
static const u8 bag1_pose[POSE_SIZE] __attribute__((aligned(4))) = {
    0x1C,0x00,0x00,0x00,0x02,0x00,0x01,0x13,0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
    0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x10,0x11,0x12,0x00,0x30,0x01,0x00,0x00,
    0x05,0x00,0x14,0x00,0x00,0x05,0x00,0xA3,0x05,0x00,0x05,0x00,0xEF,0xFF,0x00,0x05,
    0x00,0xF1,0x0F,0x78,0x05,0x00,0xEF,0x00,0x78,0x05,0x00,0xA6,0x0F,0x78,0x05,0x00,
    0x09,0x00,0x78,0x05,0x00,0x64,0x0F,0x78,0x05,0x00,0xB8,0x0F,0x78,0x05,0x00,0x0E,
    0x0E,0x78,0x05,0x00,0xB2,0x0F,0x78,0x05,0x00,0xBC,0x00,0x78,0x05,0x00,0x6E,0x01,
    0x78,0x05,0x00,0x25,0x06,0x78,0x05,0x00,0xE7,0x0F,0x78,0x05,0x00,0x24,0x0C,0x78,
    0x05,0x00,0xF3,0x0F,0x78,0x05,0x00,0x0D,0x00,0x78,0x05,0x00,0xDE,0x0F,0x78,0x05,
    0x00,0x70,0x0F,0x78,0x05,0x00,0xB6,0x00,0x78,0x05,0x00,0x24,0x03,0x78,0x05,0x00,
    0x0C,0x00,0x78,0x05,0x00,0x09,0x00,0x78,0x05,0x00,0xC4,0x0F,0x78,0x05,0x00,0x55,
    0x0F,0x78,0x05,0x00,0x58,0x0F,0x78,0x05,0x00,0xFA,0x0F,0x78,0x05,0x00,0x42,0x0F,
    0x78,0x05,0x00,0xCE,0x0F,0x78,0x05,0x00,0xF8,0x0F,0x78,0x05,0x00,0x30,0x08,0x78,
    0x05,0x00,0x5D,0x0F,0x78,0x05,0x00,0xF8,0x0F,0x78,0x05,0x00,0x2F,0x00,0x78,0x05,
    0x00,0x48,0x00,0x78,0x05,0x00,0xB5,0x0F,0x78,0x05,0x00,0x5A,0x00,0x78,0x05,0x00,
    0x47,0x00,0x78,0x05,0x00,0x22,0x0F,0x78,0x05,0x00,0x21,0x00,0x78,0x05,0x00,0x4B,
    0x0F,0x78,0x05,0x00,0xB1,0x0E,0x78,0x05,0x00,0x32,0x00,0x78,0x05,0x00,0x64,0x01,
    0x78,0x05,0x00,0x4C,0x03,0x78,0x05,0x00,0xFB,0x09,0x78,0x05,0x00,0x90,0x06,0x78,
    0x05,0x00,0xAE,0x06,0x78,0x05,0x00,0x5D,0x07,0x78,0x05,0x00,0xE3,0x06,0x78,0x05,
    0x00,0x5A,0x0D,0x78,0x05,0x00,0x5D,0x09,0x78,0x05,0x00,0x3C,0x07,0x78,0x05,0x00,
    0xFD,0x02,0x78,0x05,0x00,0x03,0x01,0x78,0x05,0x00,0x99,0x0E,0x78,0x05,0x00,0xEF,
    0x01,0x78,0x05,0x00,0x3C,0x03,0x78,0x05,0x00,0x19,0x02,0x78,0x00,0x00,0x04,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

/* Hip height in the pose against the stance, x4096, by BAG2 id: BAG1 root Y of clip 70 / clip
 * 60 of the same character (Heat 1443/1571); characters BAG1 does not have take the median of
 * BAG1's 14 clip sets. The victim's pose root Y = its own stance (clip 71) root Y * this. */
static const u16 pose_hip[32] = {
    3762, 3852, 3808, 3808, 3760, 3857, 3808, 3815,   /* Heat Strike Comet Tsutomu Kelly Shorty Pander Kitty-N */
    3748, 3808, 3954, 3788, 3857, 3808, 3808, 3808,   /* Hiro Bi-O Capoeira Robo-Z Columbo SushiBoy Chichi Doi */
    3808, 3808, 3808, 3594, 4373, 3699, 3802, 3808,   /* McLoad H-Kong 18 Frida Hamm Pinky Gas-O */
    3808, 3808, 3808, 3808, 3808, 3808, 3808, 3808,
};

/* A BAG1 world length at his current BAG2 size. */
NOINLINE static s32 own_len(u8 *c, s32 v)
{
    s32 base = AT(c, CHAR_BASE_Y, s32);
    if (base <= 0)
        return v;
    return v * base / BAG1_GASO_SCALE;
}

/* NEW CE: the jar's current target side (BAG1: always c[CHAR_SIDE] ^ 1). */
NOINLINE static u8 *target(u8 *c, int i)
{
    (void)c;
    return g_actor[G.R.dst][i];
}

NOINLINE static u8 *own_tex(u8 *c)
{
    return g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
}

/* GTE rotation/translation = world->screen composed with this dancer's stage frame. */
NOINLINE static void gte_frame(u8 *o)
{
    MATRIX w;
    CompMatrix(&g_screen_mat, (MATRIX *)(o + CHAR_STAGE_MAT), &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
}

NOINLINE static void copy_matrix(MATRIX *to, const MATRIX *from)
{
    const u32 *s = (const u32 *)from;
    u32 *d = (u32 *)to;
    int i;
    for (i = 0; i < (int)(sizeof(MATRIX) / 4); i++)
        d[i] = s[i];
}

/* Victim i's head smoke start: node[+0x80A] translation plus its Y axis (801DAD7C..801DAF04). */
NOINLINE static void head_pos(u8 *o, Smoke *p)
{
    u8 *node = AT(o, CHAR_NODES, u8 *) + o[CHAR_TARGET_NODE] * NODE_SIZE;
    p->x = AT(node, NODE_POS + 0, s32) + AT(node, NODE_MATRIX + 0x02, s16);       /* m[0][1] */
    p->y = AT(node, NODE_POS + 4, s32) + 2 * AT(node, NODE_MATRIX + 0x08, s16);   /* m[1][1] */
    p->z = AT(node, NODE_POS + 8, s32) - 2 * AT(node, NODE_MATRIX + 0x0E, s16);   /* m[2][1] */
}

/* 801DAC8C: four head-smoke puffs for target j, the first one placed at its head. */
NOINLINE static void smoke_spawn(u8 *c, int j)
{
    u8 *o = target(c, j);
    Smoke *p = G.smoke[j];
    int k;

    for (k = 0; k < 4; k++) {
        s32 r = Rand();
        p[k].vy = own_len(c, 6);
        p[k].timer = 0;
        p[k].vx = own_len(c, 12 - (s16)(r % 25));
        p[k].size = (AT(o, CHAR_BASE_Y, s32) >> 1) + own_len(c, 20 - 5 * k);
    }
    head_pos(o, &p[0]);
    G.first[j] = 0;
    G.count[j] = 1;
}

/* 801DB5D8: the jar falls onto target i (it follows the target until it lands). */
NOINLINE static void jar_fall(u8 *c, int i)
{
    Jar *j = &G.jar[i];
    s32 dt, a, floor;
    int k;

    if (g_paused)
        return;
    dt = g_frame_step;
    a = own_len(c, dt << 5);
    j->vy += a;
    j->y -= dt * (j->vy + (a >> 1));
    floor = AT(target(c, i), CHAR_SPAWN_Y, s32);
    /* NEW CE (2026-11-17, user: the reflected jar "appears early whether or not the attack
     * landed"): the jar waits over the target until the attack is judged a hit (hit_update
     * state 2). BAG1 dropped it straight on, before the target's response was judged, so a
     * dodge or a re-counter still showed the jar landing, the gas and the cough first. */
    if (G.hit != 2 && j->y < floor + own_len(c, JAR_HOVER)) {
        j->y = floor + own_len(c, JAR_HOVER);
        j->vy = 0;
        return;
    }
    if (j->y >= floor)
        return;
    j->y = floor;
    /* BAG1 lifts the victim's root-travel radius here (800693A8 record +0x34); BAG2 has none. */
    G.landed[i] = 1;
    for (k = 0; k <= G.pair; k++)
        smoke_spawn(c, k);
}

/* 801DB730: the jar over target i (prop copy 0 for target 0, its second copy for target 1). */
NOINLINE static void jar_draw(u8 *c, int i)
{
    u8 *o = target(c, i), *prop = g_prop[c[CHAR_SIDE]][0];
    Jar *j = &G.jar[i];
    MATRIX m, saved;
    s32 scale[4];
    u32 h;

    if (!G.landed[i]) {
        j->x = AT(o, CHAR_POS_X, s32);
        j->z = AT(o, CHAR_POS_Z, s32);
    }
    if (prop && i)
        prop = AT(prop, NODE_NEXT, u8 *);
    if (!prop)
        return;
    copy_matrix(&m, &identity);
    m.t[0] = j->x;
    m.t[1] = j->y;
    m.t[2] = j->z;
    h = jar_height[o[CHAR_ID] & 31];
    scale[0] = AT(o, CHAR_BASE_X, s32) * 12 + own_len(c, 230);
    scale[0] += scale[0] * (h >> 12) >> 4;          /* NEW CE: the victim's girth */
    scale[1] = own_len(c, (h & JAR_HEIGHT_MASK) << 2);
    scale[2] = AT(o, CHAR_BASE_Z, s32) * 12 + own_len(c, 230);
    scale[2] += scale[2] * (h >> 12) >> 4;
    scale[3] = 0;
    /* BAG2 prop draw as Hamm's burger: the target's stage frame, the dancer's light */
    copy_matrix(&saved, &g_screen_mat);
    CompMatrix(&saved, (MATRIX *)(o + CHAR_STAGE_MAT), &g_screen_mat);
    g_light = c + CHAR_LIGHT;
    SetColorMat(c + CHAR_COLOR_MAT);
    SetBackColor(c[CHAR_BACK_COLOR], c[CHAR_BACK_COLOR + 1], c[CHAR_BACK_COLOR + 2]);
    PropMatrices(prop, &m, scale);
    PropDraw(prop);
    copy_matrix(&g_screen_mat, &saved);
}

/* 801DC180: ring points (8 at the floor ring, 8 at the expanding top ring) and the 8 quads. */
NOINLINE static void gas_build(u8 *c, int i)
{
    Gas *g = &G.gas[i];
    u8 *o = target(c, i);
    s32 ring[16][2], r1, ox, oz;
    s16 top, floor;
    int k;

    r1 = AT(o, CHAR_BASE_Y, s32) * 4 + own_len(c, 200);
    ox = AT(o, CHAR_POS_X, s32);
    oz = AT(o, CHAR_POS_Z, s32);
    for (k = 0; k < 16; k++) {
        s32 r = k < 8 ? r1 : G.ring2[i];
        int a = 0x200 * ((k & 7) + 1);
        ring[k][0] = ((rcos(a) * r) >> 12) + ox;
        ring[k][1] = ((rsin(a) * r) >> 12) + oz;
    }
    top = (s16)g->y;
    floor = AT(o, CHAR_SPAWN_Y, s16);
    for (k = 0; k < 8; k++) {
        SVECTOR *q = g->quad[k];
        int a = k + 8, b = k < 7 ? k + 9 : 8, d = k, e = k < 7 ? k + 1 : 0;
        q[0].vx = (s16)ring[a][0]; q[0].vy = top;   q[0].vz = (s16)ring[a][1];
        q[1].vx = (s16)ring[b][0]; q[1].vy = top;   q[1].vz = (s16)ring[b][1];
        q[2].vx = (s16)ring[d][0]; q[2].vy = floor; q[2].vz = (s16)ring[d][1];
        q[3].vx = (s16)ring[e][0]; q[3].vy = floor; q[3].vz = (s16)ring[e][1];
    }
}

/* 801DBA2C: the gas rises and spreads; from frame 6 it fades and its texture lengthens. */
NOINLINE static void gas_update(u8 *c, int i)
{
    Gas *g = &G.gas[i];
    s32 dt, dv, by;

    if (g_paused)
        return;
    dt = g_frame_step;
    by = AT(target(c, i), CHAR_BASE_Y, s32);
    g->timer += dt;
    dv = (by >> 3) * dt;
    g->vy -= dv;
    if (g->vy < 0)
        g->vy = 0;
    g->y += dt * (g->vy + (dv >> 1));
    G.ring2[i] += own_len(c, 0x64) + by * dt;
    if (g->timer >= 6) {
        g->bright -= dt << 4;
        if (g->bright < 0)
            g->bright = 0;
        G.gas_v[i] += dt << 2;
        if (G.gas_v[i] >= 0x40)
            G.gas_v[i] = 0x3F;
    }
    gas_build(c, i);
}

/* 801DC5F8: one gas quad, additive, from his first model TIM (u +0xAE..+0xCD, CLUT row 15). */
NOINLINE static void gas_quad(u8 *c, int i, SVECTOR *v)
{
    u8 *tex = own_tex(c);
    s32 xy[4], p, flag, otz, at;
    POLY_FT4 *pk;
    u32 *ot;
    u8 u, w;

    otz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], &xy[0], &xy[1], &xy[2], &xy[3], &p, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    pk = g_prim_next;
    g_prim_next = pk + 1;
    SetPolyFT4(pk);
    SetSemiTrans(pk, 1);
    pk->r0 = pk->g0 = pk->b0 = (u8)G.gas[i].bright;
    pk->x0 = (s16)xy[0]; pk->y0 = (s16)(xy[0] >> 16);
    pk->x1 = (s16)xy[1]; pk->y1 = (s16)(xy[1] >> 16);
    pk->x2 = (s16)xy[2]; pk->y2 = (s16)(xy[2] >> 16);
    pk->x3 = (s16)xy[3]; pk->y3 = (s16)(xy[3] >> 16);
    u = tex[TEX_U];
    w = tex[TEX_V];
    pk->u0 = pk->u2 = u + 0xAE;
    pk->u1 = pk->u3 = u + 0xCD;
    pk->v0 = pk->v1 = w;
    pk->v2 = pk->v3 = w + (u8)G.gas_v[i];
    pk->tpage = AT(tex, TEX_TPAGE, u16) + 0x20;
    pk->clut = AT(tex, TEX_CLUT, u16) + 0x3C0;
    /* addPrim(ot + otz - 0x60 - 500): BAG1 draws the gas 500 slots nearer */
    at = otz - 0x60 - 500;
    if (at < 0)
        at = 0;
    ot = g_ot + at;
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* 801DBBA8 */
NOINLINE static void gas_draw(u8 *c, int i)
{
    int k;

    gte_frame(target(c, i));
    for (k = 0; k < 8; k++)
        gas_quad(c, i, G.gas[i].quad[k]);
}

/* 801DBC2C: release one more puff every 9 updates (four at most), move them up for 17
 * updates (sideways for the first two), and start a new set when all four are spent. */
NOINLINE static void smoke_update(u8 *c, int i)
{
    Smoke *p = G.smoke[i];
    int n = G.count[i], k;

    if (g_paused)
        return;
    if (n < 4 && p[n - 1].timer >= 9) {
        head_pos(target(c, i), &p[n]);
        G.count[i] = n + 1;
    }
    for (k = G.first[i]; k < G.count[i]; k++) {
        if (p[k].timer < 0x11) {
            p[k].y += p[k].vy;
            if ((p[k].timer >> 1) == 0)
                p[k].x += p[k].vx;
        } else {
            G.first[i] = k + 1;
        }
        p[k].timer++;
    }
    if (G.first[i] == 4)
        smoke_spawn(c, i);
}

/* 801DBF8C: the cough sound (restarted after 33 frames or at random) and the head smoke
 * (32x32 at u +0xC2, v +0xA0 of his first model TIM, CLUT row 14, additive). */
NOINLINE static void smoke_draw(u8 *c, int i)
{
    u8 *tex = own_tex(c);
    Smoke *p = G.smoke[i];
    SVECTOR sv;
    int k;

    G.cough_timer += g_frame_step;
    if (!G.cough_on) {
        Sfx_Play(SFX_COUGH, -1, -1, -1);
        G.cough_on = 1;
    }
    if (G.cough_timer >= 0x21 || !(Rand() & 0x1F)) {
        G.cough_on = 0;
        G.cough_timer = 0;
    }
    gte_frame(target(c, i));
    for (k = G.first[i]; k < G.count[i]; k++) {
        sv.vx = (s16)p[k].x;
        sv.vy = (s16)p[k].y;
        sv.vz = (s16)p[k].z;
        sv.pad = 0;
        Sprite_Billboard(0x80, 0x80, 0x80, &sv, (tex[TEX_U] + 0xC2) & 0xFF, (tex[TEX_V] + 0xA0) & 0xFF,
                         (AT(tex, TEX_CLUT, u16) + 0x380) & 0xFFFF, 0x20, 0x20, AT(tex, TEX_TPAGE, u16),
                         p[k].size, 2, g_ot);
    }
}

/* 801DB4B8: per target: fall; once landed the gas burst and, after 0x21 frames, the smoke. */
NOINLINE static void jar_update(u8 *c)
{
    int i;

    for (i = 0; i <= G.pair; i++) {
        if (G.landed[i] != 1) {
            jar_fall(c, i);
        } else {
            G.jar[i].timer += g_frame_step;
            if (G.gas[i].bright > 0) {
                gas_update(c, i);
                gas_draw(c, i);
            }
            if (G.jar[i].timer >= 0x21) {
                smoke_update(c, i);
                smoke_draw(c, i);
            }
        }
        jar_draw(c, i);
    }
}

/* Start value of root stream k (0 x, 1 y, 2 z) of a clip: the streams start at its offset word
 * + 4, each {u16 size, s16 start, deltas} (bag2anim.py). Byte access: streams are unaligned. */
NOINLINE static u8 *root_start(u8 *clip, int k)
{
    u8 *p = clip + AT(clip, 0, u32) + 4;

    while (k-- > 0)
        p += p[0] | p[1] << 8;
    return p + 2;
}

/* BAG2 only (see "Victim pose"): from his attack on, the targets' clip slot POSE_CLIP plays a
 * copy of BAG1's pose with the first target's stance root (hips lowered by pose_hip). Only for a
 * skeleton with the pose's joints (all 18 BAG2 dancers' stances have tracks 0..18); a pair's
 * second object that shares the first one's tables is lent once. */
NOINLINE static void pose_lend(u8 *c)
{
    int i, k;

    for (i = 0; i <= G.pair; i++) {
        u8 *o = target(c, i), *pose = (u8 *)G.pose, *stance, **clips;
        s32 v;

        if (!o || G.lent[i].actor || AT(o, CHAR_CLIP_COUNT, u32) <= STANCE_CLIP)
            continue;
        clips = AT(o, CHAR_CLIP_PTRS, u8 **);
        if (i && clips == AT(target(c, 0), CHAR_CLIP_PTRS, u8 **))
            continue;
        stance = clips[STANCE_CLIP];
        if (!stance || !AT(stance, 0, u32))
            continue;
        for (k = 0; k < 20; k++)
            if (stance[POSE_TRACKS + k] != bag1_pose[POSE_TRACKS + k])
                break;
        if (k < 20)
            continue;
        if (!G.lent[0].actor) {              /* the first object lent fills the copy */
            for (k = 0; k < POSE_SIZE; k++)
                pose[k] = bag1_pose[k];
            for (k = 0; k < 3; k++) {
                u8 *from = root_start(stance, k), *to = root_start(pose, k);
                v = (s16)(from[0] | from[1] << 8);
                if (k == 1)
                    v = v * pose_hip[o[CHAR_ID] & 31] >> 12;
                to[0] = (u8)v;
                to[1] = (u8)(v >> 8);
            }
        }
        G.lent[i].actor = o;
        G.lent[i].clip = clips[POSE_CLIP];
        G.lent[i].frames = AT(o, CHAR_CLIP_FRAMES, u16 *)[POSE_CLIP];
        G.lent[i].events = AT(o, CHAR_CLIP_EVENTS, u8 **)[POSE_CLIP];
        k = AT(pose, 0, u32);
        AT(o, CHAR_CLIP_EVENTS, u8 **)[POSE_CLIP] = pose + k + AT(pose + k, 0, u32);
        AT(o, CHAR_CLIP_FRAMES, u16 *)[POSE_CLIP] = AT(pose, 4, u16);
        clips[POSE_CLIP] = pose;
    }
}

/* Gives target i's slot back (unless something else has rebuilt it since). */
NOINLINE static void pose_return(int i)
{
    u8 *o = G.lent[i].actor;

    if (!o)
        return;
    if (AT(o, CHAR_CLIP_PTRS, u8 **)[POSE_CLIP] == (u8 *)G.pose) {
        AT(o, CHAR_CLIP_PTRS, u8 **)[POSE_CLIP] = G.lent[i].clip;
        AT(o, CHAR_CLIP_FRAMES, u16 *)[POSE_CLIP] = G.lent[i].frames;
        AT(o, CHAR_CLIP_EVENTS, u8 **)[POSE_CLIP] = G.lent[i].events;
    }
    G.lent[i].actor = 0;
}

NOINLINE static void pose_return_all(void)
{
    pose_return(0);
    pose_return(1);
}

/* Every frame: seen 1 while a target plays the pose; when it then plays any other clip (it got
 * up, or the song ended while it was trapped) seen 2 and the slot goes back. */
NOINLINE static void pose_watch(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        u8 *o = G.lent[i].actor;
        if (!o)
            continue;
        if (AT(o, CHAR_CLIP, s32) == POSE_CLIP) {
            G.lent[i].seen = 1;
        } else if (G.lent[i].seen) {
            G.lent[i].seen = 2;
            pose_return(i);
        }
    }
}

/* 801DB2E8: result sound once the attack is resolved; a dodge ends the effect at once, a hit
 * when the victim gets up: BAG1 keeps the jar while the knock-down timer is above 0
 * (801DB3C8 lh +0xA; bgtz) and the victim gets up on the frame it runs out. BAG2's victim gets
 * up a bar after recover_bars reaches 0, so the jar stays while the victim plays the pose and
 * goes on the frame it leaves it (the slot goes back then too); without the pose (none lent)
 * while recover_bars is above 0. */
NOINLINE static void hit_update(u8 *c)
{
    u8 *opp = g_match_side[G.R.dst];          /* NEW CE: the target, Gas-O after a reflect */

    switch (G.hit) {
    case 0:
        G.hit = 1;
        break;
    case 1:
        Sfx_Play(SFX_RESULT, -1, -1, -1);
        G.hit = opp[SIDE_HIT] ? 2 : 3;
        break;
    case 2:
        if (G.lent[0].seen == 1 || (!G.lent[0].seen && AT(opp, SIDE_RECOVER, s16) > 0))
            break;
        pose_return_all();
        G.active = 0;
        break;
    case 3:
        pose_return_all();
        G.active = 0;
        break;
    }
}

/* 801DC86C: jet k (offset a2, direction/offset group a3) of eight puffs from node 8. */
NOINLINE static void puffs_emit(u8 *c, int k, int a2, int a3)
{
    u8 *node = AT(c, CHAR_NODES, u8 *) + GAS_NODE * NODE_SIZE;
    Puff *p = G.puff[k];
    VECTOR at, vel;
    SVECTOR r;
    MATRIX m;
    s32 speed, base = AT(c, CHAR_BASE_Y, s32);
    int n;

    ApplyMatrixLV((MATRIX *)(node + NODE_MATRIX), (VECTOR *)&jet_offset[a3][a2], &at);
    at.vx += AT(node, NODE_POS + 0, s32);
    at.vy += AT(node, NODE_POS + 4, s32);
    at.vz += AT(node, NODE_POS + 8, s32);
    for (n = 0; n < 8; n++, p++) {
        p->x = at.vx;
        p->y = at.vy;
        p->z = at.vz;
        p->bright = 0x80;
        p->size = base;
        speed = own_len(c, Rand() >> 10) + (base >> 1);
        r.vx = (s16)((0x4000 - Rand()) >> 7);
        r.vy = (s16)((0x4000 - Rand()) >> 7);
        r.vz = (s16)((0x4000 - Rand()) >> 7);
        r.pad = 0;
        RotMatrix(&r, &m);
        ApplyMatrixLV(&m, (VECTOR *)&jet_dir[a3 != 0], &vel);
        p->vx = vel.vx * speed;
        p->vy = vel.vy * speed;
        p->vz = vel.vz * speed;
        p->timer = 0;
        p->frame = 0;
    }
}

/* 801DCACC: move, slow, age and fade jet k's released puffs, release one more, draw them. */
NOINLINE static void puffs_update(u8 *c, int k)
{
    Puff *p = G.puff[k];
    s32 *first = &G.first[2 + k], *count = &G.count[2 + k];
    SVECTOR sv;
    int j;

    if (!g_paused) {
        for (j = *first; j < *count; j++) {
            Puff *q = &p[j];
            s32 half;
            q->x += q->vx >> 12;
            q->y += q->vy >> 12;
            q->z += q->vz >> 12;
            half = AT(c, CHAR_BASE_Y, s32) >> 1;
            q->vx = q->vx * (half - own_len(c, 6)) / half;
            q->vy = q->vy * (half - own_len(c, 6)) / half;
            q->vz = q->vz * (half - own_len(c, 6)) / half;
            q->timer += g_frame_step;
            q->frame = q->timer / 4;
            if (q->frame >= 16)
                q->frame = 15;
            q->bright -= g_frame_step << 1;
            /* BAG1: grow unless the dancer is BAG1-stage-11 small (base < 101) */
            if (AT(c, CHAR_BASE_Y, s32) >= own_len(c, 101))
                q->size += own_len(c, g_frame_step);
            if (q->bright < 0) {
                q->bright = 0;
                *first = j + 1;
            }
        }
        (*count)++;
    }
    if (*count >= 9)
        *count = 8;
    gte_frame(c);
    for (j = *first; j < *count; j++) {
        Puff *q = &p[j];
        int f = q->frame;
        sv.vx = (s16)q->x;
        sv.vy = (s16)q->y;
        sv.vz = (s16)q->z;
        sv.pad = 0;
        Sprite_Billboard(q->bright & 0xFF, q->bright & 0xFF, q->bright & 0xFF, &sv,
                         (g_hud_tex[TEX_U] + smoke_frame[f].u) & 0xFF,
                         (g_hud_tex[TEX_V] + smoke_frame[f].v) & 0xFF,
                         (AT(g_hud_tex, HUD_SMOKE_CLUT, u16) + 0x2C0) & 0xFFFF,
                         smoke_frame[f].w, smoke_frame[f].h, AT(g_hud_tex, TEX_TPAGE, u16),
                         q->size, 2, g_ot);
    }
    /* BAG1 bookkeeping, kept as is: once a jet has released all eight the flag cycles and
     * stays set, so the jets keep running (drawing nothing) until the next init or 0x76E. */
    if (*count == 8)
        G.puffs_on++;
    if (G.puffs_on == 4)
        G.puffs_on = 0;
}

/* Hand code 0x76E (BAG1 801DA9C8..801DAA64). */
void gas_puffs_start(u8 *c)
{
    int k;

    G.puffs_on = 1;
    for (k = 2; k < 6; k++) {
        G.count[k] = 1;
        G.first[k] = 0;
    }
    for (k = 0; k < 4; k++)
        puffs_emit(c, k, k & 1, k >> 1);
}

/* Opponent pair: its second object exists and is active (see the header). */
NOINLINE static int has_pair(u8 *c)
{
    u8 *o1 = target(c, 1);
    return o1 && o1[0] == 1;
}

/* 801DAAA4 (the reset part, shared by the attack event and the NEW CE reflect): the jar over
 * the current target, starting to fall start_at frames from now. */
NOINLINE static void gas_aim(u8 *c, int start_at)
{
    int i;

    pose_return_all();                   /* a new attack ends the last one's loan */
    G.lent[0].seen = 0;
    G.lent[1].seen = 0;
    G.start_at = (s16)start_at;
    G.pair = target(c, 0) ? has_pair(c) : -1;
    for (i = 0; i <= G.pair; i++) {
        u8 *o = target(c, i);
        Jar *j = &G.jar[i];
        Gas *g = &G.gas[i];
        j->vy = 0;
        j->timer = 0;
        j->y = AT(o, CHAR_SPAWN_Y, s32) + own_len(c, 0x1000);
        g->timer = 0;
        g->bright = 0x80;
        g->y = AT(o, CHAR_SPAWN_Y, s32);
        g->vy = AT(o, CHAR_BASE_Y, s32) << 1;
        G.ring2[i] = (AT(o, CHAR_BASE_Y, s32) << 2) + own_len(c, 0x64);
        G.gas_v[i] = 0x1F;
        G.landed[i] = 0;
    }
    G.elapsed = 0;
    G.hit = -1;
    G.cough_on = 0;
    G.cough_timer = 0;
}

/* 801DAAA4: every attack event resets the effect; value 1 starts it. The jar starts falling
 * 16 frames before the request ends. The victim pose is lent from here, a bar or more before
 * the exe requests the hit reaction (BAG2 only). */
void gas_attack(u8 *c, int value, int frames)
{
    port_pair_arm(&G.R, c);              /* NEW CE: aimed at the opponent */
    gas_aim(c, frames - 0x10);
    if (value == 1) {
        G.active = 1;
        pose_lend(c);
    }
}

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): the parrier sends the jar back.
 * It vanishes from the parrier (the loan goes back) and drops onto the new target so that it
 * lands at the native arrival time (the fall takes 16 frames, as at his own attack); the pose
 * is lent to the new target before the next judgement can request it. */
NOINLINE static void gas_reflect(u8 *c)
{
    gas_aim(c, port_reflect_arrive(c) - 0x10);
    pose_lend(c);
}

/* 801DAF54 (+ BAG2's pose_watch) */
void gas_frame(u8 *c)
{
    int k;

    pose_watch();
    if (G.active == 1) {
        switch (port_result(&G.R, c)) {  /* NEW CE: BAG1 had no reflect; read on the judgement */
        case PORT_HIT: case PORT_DODGED: G.hit = 0; break;
        case PORT_REFLECT: gas_reflect(c); break;
        }
        G.elapsed += g_frame_step;
        if (G.start_at < G.elapsed) {
            jar_update(c);
            hit_update(c);
        }
    }
    if (G.puffs_on == 1)
        for (k = 0; k < 4; k++)
            puffs_update(c, k);
}

void gas_reset(void)
{
    G.active = 0;
    G.puffs_on = 0;
    G.landed[0] = 0;
    G.landed[1] = 0;
    /* init (new actors, their clip tables built afresh): nothing is on loan, nothing to give
     * back into tables that may no longer exist */
    G.lent[0].actor = 0;
    G.lent[1].actor = 0;
    G.R.armed = 0;
}
