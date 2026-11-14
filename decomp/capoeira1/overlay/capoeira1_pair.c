/*
 * capoeira1_pair.c -- the second alien (Capoeira's companion) following the first, BAG1's way, driven by his
 * overlay.
 *
 * NEW CE CODE: a C port of BAG1's executable code for id 10's companion (BAG1 USA SCUS_942.63, inside the
 * per-frame animation update 80030090: 800303B0..800303E0, 80030460..800304B4 and 8003055C..80030778), moved into
 * his overlay because BAG2 drives a companion only for raw actor id 10 (Actor_RequestClip 80028C84.., the pair
 * code) and a roster slot is id 25/26.
 *
 * BAG1 (Confirmed: disassembly; runs after the main actor's clip request/tick, every frame):
 *   s7 = side ? +0x200 : -0x200 (world x), >> 3 on stage kind 11 (*(800979D4)[0] == 0xB);
 *   while the main plays clip 0x4D (77, a result pose; also when it is requested), fp = side ? -0x400 : +0x400:
 *     the main is posed with its pose frame +0x4388 turned by RotMatrixY(-fp) (restored after the pose), and the
 *     companion gets the main's unturned frame turned by RotMatrixY(+fp) with translation x + s7, the main's x + s7
 *     / z, scales (+0x43A8) and squash (+0x43E8), and is posed with the main's clip and frame (800318D0);
 *   otherwise, if the companion is on (+0) and the main's +6 is set: companion x = main x + s7, y, z; the main's 23
 *     node world matrices (+0x2C) and second matrices (+0x4C) copied, world x + s7; arm 14's / 17's child and
 *     root-3 entries 11 / 13 from his overlay's pair bytes (801DB230 / 801DB231, P2 801DEA4C / D); then the node
 *     screen matrices (80030030), colour matrix (+0x4420), back colour (+0x4440) and the node draw (8002DC18).
 *
 * BAG2 (CE adaptation, every step a BAG2 twin; BAG2's own raw-id-10 pair code 80028D0C..80029054 does the same
 * copy and draw, Confirmed):
 *   - the hook: CharOverlay_HandlerB, called from 8002C768 inside the main actor's update 8002BEB4 after its pose
 *     and draw (main sides only, not while paused); the turn: CharOverlay_HandlerA, called from 8002C0A8 before
 *     the pose (main sides only, not while paused), restored in HandlerB;
 *   - spaces: BAG2 node matrices are in the dancer's stage space (drawn through +0x14C4); BAG1's world x offset
 *     goes on the node translation x as in both games' copy code; its size is a BAG1 world length converted by
 *     base scale +0x1514 / 124 (docs/PORTING_BAG1.md s4; 512 at BAG1 size, 338 on a native stage at base 82, BAG2's
 *     own pair offset is 0x154 = 340);
 *   - the turned branch is derived from the main's turned pose: both aliens play the same clip and frame, so with
 *     RotMatrixY premultiplying the frame, companion = RotY(2 fp) * (main - frame t) + frame t, and 2 fp = 0x800
 *     (180 degrees) negates rows 0 and 2 (exact apart from the floor of the pose's products, at most 1);
 *   - the companion is never posed or drawn by the executable for a roster slot (no 8002ABA8 on its controller
 *     80060D14 / 80060DAC: S4 mirrors only ids 5/6, the pair code only raw id 10), so its clip tables are never read
 *     (no request reaches 101..117) and its frame, scales and lights are never computed: copied from the main here;
 *   - draw as BAG2's pair code: screen matrix composed with the frame for the node screen matrices (80027AB0, twin
 *     of BAG1 80030030), colour/back colour, the node draw 80029D4C (twin of 8002DC18), and BAG2's shadow 8002BBB8
 *     when shadows are on (8005E53C > 0; BAG1 drew none for the companion: the BAG2 main has one).
 * Not while paused (HandlerA/B are not called then): the second alien is not drawn on paused frames.
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

#include "capoeira1_beam.h"

extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern MATRIX *RotMatrixY(s32 r, MATRIX *m);
extern void Copy32Bytes(void *d, const void *s);
extern void SetColorMat(void *m);
extern void SetBackColor(int r, int g, int b);
extern void NodeScreenMatrices(u8 *node);   /* 80027AB0 */
extern void DrawNodes(u8 *node);            /* 80029D4C */
extern void DrawShadow(u8 *actor, VECTOR *scale, MATRIX *m);   /* 8002BBB8 */

extern MATRIX g_screen_mat;
extern u8 *g_actor[2][2];
extern u8 *volatile g_stage;                /* 8008A2C8: the stage object (byte 0 = stage kind) */
extern volatile s32 g_shadow_on;            /* 8005E53C */
extern volatile u8 capoeira1_pair_hands[2];

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

#define CHAR_ON          0
#define CHAR_SIDE        5
#define CHAR_SHOWN       8       /* BAG1 +6 */
#define CHAR_NODES       0x28
#define CHAR_ROOT3       0x7EA
#define CHAR_POS         0x810   /* x, y, z (BAG1 +0x36F4) */
#define CHAR_CLIP        0x154C  /* physical clip (BAG1 +0x43F0) */
#define CHAR_POSE_MAT    0x14A4  /* pose frame (BAG1 +0x4388), translation +0x14B8 */
#define CHAR_STAGE_MAT   0x14C4  /* drawing frame */
#define CHAR_SCALES      0x14E4  /* current / attack / third scale vectors, 0x30 bytes (BAG1 +0x43A8..) */
#define CHAR_SCALE_X     0x1514  /* base scale */
#define CHAR_LIGHTS      0x155C  /* light matrix, colour matrix +0x157C, back colour +0x159C: 0x44 bytes */
#define CHAR_COLOR       0x157C
#define CHAR_BACK        0x159C
#define NODE_SIZE        0xB0
#define NODE_MAT         0x2C    /* world matrix; +0x4C the second matrix (both games copy both) */
#define NODE_CHILD       0x98

#define PAIR_NODES       23      /* BAG1 80030698..800306D8, BAG2 80028DDC..80028E4C */
#define PAIR_OFFSET      0x200   /* BAG1 s7 */
#define BAG1_SCALE       124     /* 800558FC[10] */
#define TURN_CLIP        95      /* BAG1 clip 0x4D (77) in his BAG2 block (bag1_animation_policy RESULT_CLIPS) */
#define TURN             0x400   /* BAG1 fp */
#define STAGE_KIND_SMALL 0xB
#define ARM_A            14
#define ARM_B            17
#define TRACK_A          11
#define TRACK_B          13

static struct {
    s16 saved[10];         /* the main's pose-frame rotation (0x14 bytes, as BAG1 8001E018 restores) */
    u8 turned;             /* HandlerA turned the main for clip 0x4D */
    u8 side;
} P = {{0}};

static s32 quot(s32 a, s32 b)
{
    return b ? a / b : 0;
}

/* BAG1 s7 at the main's current size. */
NOINLINE static s32 pair_offset(u8 *c)
{
    s32 base = AT(c, CHAR_SCALE_X, s32);
    s32 d = c[CHAR_SIDE] ? PAIR_OFFSET : -PAIR_OFFSET;
    u8 *stage = g_stage;

    if (base > 0)
        d = quot(d * base, BAG1_SCALE);
    if (stage && stage[0] == STAGE_KIND_SMALL)    /* BAG1 800303D8: sra 3 */
        d >>= 3;
    return d;
}

static void copy_bytes(u8 *d, const u8 *s, int n)
{
    int i;

    for (i = 0; i < n; i += 4)
        *(u32 *)(d + i) = *(const u32 *)(s + i);
}

/* CharOverlay_HandlerA (before the pose): BAG1 80030460..80030488, the main turned by -fp during clip 0x4D. */
void capoeira1_pair_pre_pose(u8 *c)
{
    MATRIX *f = (MATRIX *)(c + CHAR_POSE_MAT);
    int i;

    P.turned = 0;
    if (c[CHAR_SIDE] > 1 || AT(c, CHAR_CLIP, s32) != TURN_CLIP)
        return;
    for (i = 0; i < 10; i++)
        P.saved[i] = ((s16 *)f)[i];
    RotMatrixY(c[CHAR_SIDE] ? TURN : -TURN, f);   /* -fp, fp = side ? -0x400 : +0x400 */
    P.turned = 1;
}

/* Rows 0 and 2 negated: RotY(0x800) * m (the turned companion). */
static void turn_half(s16 *m)
{
    int j;

    for (j = 0; j < 3; j++) {
        m[j] = (s16)-m[j];
        m[6 + j] = (s16)-m[6 + j];
    }
}

/* CharOverlay_HandlerB (after the main's pose and draw): BAG1 8003055C..80030778. */
void capoeira1_pair_follow(u8 *c)
{
    MATRIX *pose = (MATRIX *)(c + CHAR_POSE_MAT);
    u8 *k, *src, *dst, *knodes;
    s32 d, tx, tz;
    int i, turned = P.turned;
    MATRIX saved, m;
    VECTOR scale;

    if (c[CHAR_SIDE] > 1)
        return;
    if (turned) {                                 /* BAG1 800304A8: the main's frame back */
        for (i = 0; i < 10; i++)
            ((s16 *)pose)[i] = P.saved[i];
        P.turned = 0;
    }
    k = g_actor[c[CHAR_SIDE]][1];
    if (!k || k == c || !k[CHAR_ON] || !c[CHAR_SHOWN] || !AT(k, CHAR_NODES, u8 *) || !AT(c, CHAR_NODES, u8 *))
        return;
    d = pair_offset(c);
    copy_bytes(k + CHAR_STAGE_MAT, c + CHAR_STAGE_MAT, 0x20);
    copy_bytes(k + CHAR_SCALES, c + CHAR_SCALES, 0x30);
    copy_bytes(k + CHAR_LIGHTS, c + CHAR_LIGHTS, 0x44);
    AT(k, CHAR_POS, s32) = AT(c, CHAR_POS, s32) + d;
    AT(k, CHAR_POS + 4, s32) = AT(c, CHAR_POS + 4, s32);
    AT(k, CHAR_POS + 8, s32) = AT(c, CHAR_POS + 8, s32);
    tx = pose->t[0];
    tz = pose->t[2];
    src = AT(c, CHAR_NODES, u8 *);
    knodes = AT(k, CHAR_NODES, u8 *);
    for (i = 0; i < PAIR_NODES; i++) {
        MATRIX *w;

        dst = knodes + i * NODE_SIZE;
        copy_bytes(dst + NODE_MAT, src + i * NODE_SIZE + NODE_MAT, 0x40);
        w = (MATRIX *)(dst + NODE_MAT);
        if (turned) {
            turn_half(&w->m[0][0]);
            turn_half(&((MATRIX *)(dst + NODE_MAT + 0x20))->m[0][0]);
            w->t[0] = 2 * tx - w->t[0];
            w->t[2] = 2 * tz - w->t[2];
        }
        w->t[0] += d;
    }
    AT(knodes + ARM_A * NODE_SIZE, NODE_CHILD, u8 *) = knodes + capoeira1_pair_hands[0] * NODE_SIZE;
    k[CHAR_ROOT3 + TRACK_A] = capoeira1_pair_hands[0];
    AT(knodes + ARM_B * NODE_SIZE, NODE_CHILD, u8 *) = knodes + capoeira1_pair_hands[1] * NODE_SIZE;
    k[CHAR_ROOT3 + TRACK_B] = capoeira1_pair_hands[1];
    /* the draw: BAG2 80028F2C..80029054 */
    Copy32Bytes(&saved, &g_screen_mat);
    CompMatrix(&g_screen_mat, (MATRIX *)(k + CHAR_STAGE_MAT), &m);
    Copy32Bytes(&g_screen_mat, &m);
    NodeScreenMatrices(knodes);
    Copy32Bytes(&g_screen_mat, &saved);
    SetColorMat(k + CHAR_COLOR);
    SetBackColor(k[CHAR_BACK], k[CHAR_BACK + 1], k[CHAR_BACK + 2]);
    DrawNodes(knodes);
    if (g_shadow_on > 0) {
        scale.vx = (((AT(k, 0x14E4, s32) * AT(k, 0x14F4, s32)) >> 12) * AT(k, 0x1504, s32)) >> 12;
        scale.vy = (((AT(k, 0x14E8, s32) * AT(k, 0x14F8, s32)) >> 12) * AT(k, 0x1508, s32)) >> 12;
        scale.vz = (((AT(k, 0x14EC, s32) * AT(k, 0x14FC, s32)) >> 12) * AT(k, 0x150C, s32)) >> 12;
        CompMatrix(&g_screen_mat, (MATRIX *)(k + CHAR_STAGE_MAT), &m);
        DrawShadow(k, &scale, &m);
    }
}

/* CharOverlay_HandlerB's body: the companion first (it draws), then BAG1's effect frame (801DB050). */
void capoeira1_frame_hook(u8 *c)
{
    capoeira1_pair_follow(c);
    capoeira1_effect_frame(c);
}
