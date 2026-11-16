/* Native BAG2 Tsutomu (P1 overlay, base 801CC510): the camera that frames his attack on the victim.
 *
 * ORIGINAL BAG2 CODE, decompiled 2026-11-13 from "Tsutomu - Costume 1 - P1" (BUST2.BIN row 109 child 1; the
 * P2 overlay, row 110 child 0 at base 801D3B64, is the same code 0x408 bytes earlier with its own data at
 * +0x597C; costume 2, rows 181/182, is byte-identical) and reconciled instruction by instruction with the
 * listing. Names and confidence: decomp/tsutomu/annotations.json. Not compiled: the CE change is a link-time
 * re-layout of these words (tools/victim_framing.py), differential-tested against these routines under the R3000
 * interpreter for victim ids 0..26 (tools/test_victim_framing.py).
 *
 * Addresses of executable globals are retail (Studio); the relink moves them by 0x14A0.
 *   g_Actor[2][2]   80060E30  [side][object] actor pointers (object 1 = companion)
 *   g_MatchSide     8005FC18  per-side judge record, 0x32 bytes (+0x1E a bar length, +0x26 flags)
 *   g_Game          8008A2C8  pointer: +0 game type (11 = a type whose stage overlay takes part), +4 a speed (s16)
 *   g_StageFocus    801EA08C  a stage-overlay byte compared with the victim's side (type 11 only)
 *   Stage_Event     801E3C1C  stage overlay entry, called with 4 when the attack starts (type 11 only)
 *
 * Actor fields: +0 active (u8), +4 character id (u8), +5 side (u8), +0x810 x (s32), +0x818 z (s32).
 */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {               /* 801D2284 */
    u8 *self, *self2;          /* +0 / +4: Tsutomu and his companion slot */
    u8 *victim, *victim2;      /* +8 / +C: the opponent and its companion (Capoeira's pair, Columbo, ...) */
} TsutomuActors;

typedef struct {               /* 801D2294 (eye) and 801D22C4 (target), 0x30 bytes each; Likely */
    s32 x, y, z;               /* +0 / +4 / +8 */
    s32 pad0;
    s32 dist_a, dist_b, dist_c;/* +0x10 = 3h, +0x14 = 0, +0x18 = 4h */
    s32 pad1;
    s16 x16;                   /* +0x20 eye: (s16)x; target: 1 */
    s16 swing;                 /* +0x22 3h */
    s16 swing_step;            /* +0x24 3h / steps */
    s16 speed;                 /* +0x26 (1.5h * g_Game->speed) >> 8 */
    s16 speed_step;            /* +0x28 speed / steps */
    s16 steps;                 /* +0x2A frames / 4 */
    s16 on;                    /* +0x2C 1 */
    s16 angle;                 /* +0x2E 0 or 0x800 */
} AttackCam;

extern u8 *g_Actor[2][2];              /* 80060E30 */
extern u8 g_MatchSide[2][0x32];        /* 8005FC18 */
extern u8 *g_Game;                     /* 8008A2C8 */
extern s8 g_StageFocus;                /* 801EA08C */
extern void Stage_Event(int code);     /* 801E3C1C */

/* 801D14BC (P2 801D6E38): attack-camera distance per victim id, 18 rows. Short dancers (Tsutomu, Columbo,
 * Sushi Boy, Chichi & Sally) 300, McLoad 460, Hustle Kong 480. */
static const s16 Tsutomu_Framing[18] = {
    380, 420, 380, 300, 380, 380, 400, 380, 400, 420, 380, 380, 300, 300, 300, 400, 460, 480,
};

extern TsutomuActors g_TsutomuActors;  /* 801D2284 */
extern AttackCam g_TsutomuEye;         /* 801D2294 */
extern AttackCam g_TsutomuTarget;      /* 801D22C4 */
extern u8 g_TsutomuCamFlags[4];        /* 801D227C: [0] start, [1] 0, [2] on, [3] victim companion active; 801D227E set by the reframe */
extern s16 g_TsutomuSteps;             /* 801D2654 */
extern u8 g_TsutomuCamByte[2];         /* 801D2656 / 801D2657 */
extern s16 g_TsutomuBar;               /* 801D2658 */
extern s16 g_TsutomuPartA[], g_TsutomuPartB[]; /* 801D22F4 +0x48 / +0x94: cleared */

/* Retail: every use below is Tsutomu_Framing[victim[4]], re-read each time. */
#define H(victim) Tsutomu_Framing[(victim)[4]]

/* 801CC92C: out = {g_Actor[side][0..1], g_Actor[side ^ 1][0..1]} of chr. Only caller: the attack start. */
void Tsutomu_GetActors(u8 *chr, TsutomuActors *out)
{
    out->self = g_Actor[chr[5]][0];
    out->self2 = g_Actor[chr[5]][1];
    out->victim = g_Actor[chr[5] ^ 1][0];
    out->victim2 = g_Actor[chr[5] ^ 1][1];
}

/* x between the victim and its active companion. */
static s32 victim_x(void)
{
    u8 *v = g_TsutomuActors.victim, *p = g_TsutomuActors.victim2;
    s32 x = *(s32 *)(v + 0x810);
    if (p != 0 && p[0] == 1)
        x = (x + *(s32 *)(p + 0x810)) >> 1;
    return x;
}

/* 801CCA74: attack start (from CharOverlay_HandlerC 801CF59C; a1 = the attack request's frames). */
void Tsutomu_AttackCamera_Start(u8 *chr, u32 frames)
{
    u8 *v;
    s32 h, steps = (u16)(frames >> 2);

    Tsutomu_GetActors(chr, &g_TsutomuActors);
    g_TsutomuCamFlags[0] = 1;
    g_TsutomuCamFlags[3] = 0;
    if (g_TsutomuActors.victim2 != 0 && g_TsutomuActors.victim2[0] == 1)
        g_TsutomuCamFlags[3] = 1;
    g_TsutomuCamFlags[2] = 1;
    g_TsutomuCamFlags[1] = 0;
    g_TsutomuEye.on = 1;
    v = g_TsutomuActors.victim;
    g_TsutomuSteps = steps;
    g_TsutomuEye.x = victim_x();
    g_TsutomuEye.y = 0;
    g_TsutomuEye.z = *(s32 *)(v + 0x818) + H(v);
    g_TsutomuEye.x16 = (s16)g_TsutomuEye.x;
    g_TsutomuEye.dist_b = 0;
    g_TsutomuEye.dist_a = H(v) * 3;
    g_TsutomuEye.dist_c = H(v) << 2;
    g_TsutomuEye.swing = H(v) * 3;
    g_TsutomuEye.swing_step = (s16)(H(v) * 3) / steps;               /* break 7 when steps == 0 */
    g_TsutomuEye.speed = ((H(v) * 3 >> 1) * *(s16 *)(g_Game + 4)) >> 8;
    g_TsutomuEye.steps = steps;
    g_TsutomuEye.speed_step = g_TsutomuEye.speed / steps;
    g_TsutomuEye.angle = 0;
    g_TsutomuTarget.x16 = 1;
    g_TsutomuTarget.x = g_TsutomuEye.x;
    g_TsutomuTarget.y = g_TsutomuEye.y;
    g_TsutomuTarget.z = g_TsutomuEye.z + (H(v) >> 2);
    g_TsutomuTarget.dist_b = 0;
    g_TsutomuTarget.dist_a = H(v) * 3;
    g_TsutomuPartA[0x48 / 2] = 0;
    g_TsutomuPartA[0x94 / 2] = 0;
    g_TsutomuCamByte[1] = 0;
    g_TsutomuCamByte[0] = 0;
    g_TsutomuTarget.dist_c = H(v) << 2;
    g_TsutomuBar = (*(s16 *)(g_MatchSide[chr[5]] + 0x1E) >> 3) * 6;
    if (g_Game[0] == 11)
        Stage_Event(4);
}

/* 801CCF44 (leaf): reframe on the same victim (from 801CE308, the per-frame update). */
void Tsutomu_AttackCamera_Reframe(u8 *chr)
{
    u8 *v = g_TsutomuActors.victim;
    s32 z;

    g_TsutomuCamFlags[2] = 1;              /* 801D227E */
    g_TsutomuEye.y = 0;
    g_TsutomuEye.x = victim_x();
    g_TsutomuEye.x16 = (s16)g_TsutomuEye.x;
    g_TsutomuTarget.x = g_TsutomuEye.x;
    g_TsutomuTarget.y = g_TsutomuEye.y;
    g_TsutomuEye.angle = (*(u16 *)(g_MatchSide[chr[5]] + 0x26) & 1) ? 0 : 0x800;
    z = *(s32 *)(v + 0x818) + (H(v) << 1);
    g_TsutomuEye.z = z;
    g_TsutomuEye.dist_b = 0;
    g_TsutomuEye.dist_a = H(v) * 3;
    g_TsutomuEye.dist_c = H(v) << 2;
    g_TsutomuEye.speed = (H(v) * 3) >> 1;
    g_TsutomuEye.swing = H(v) * 3;
    g_TsutomuTarget.z = z + (H(v) >> 2);
    g_TsutomuTarget.dist_b = 0;
    g_TsutomuTarget.dist_a = H(v) * 3;
    g_TsutomuTarget.dist_c = H(v) << 2;
    if (g_Game[0] != 11)
        return;
    if (v[5] != g_StageFocus) {
        /* 801CD168: closer, scaled by 1/14 (multiply by 0x92492493) */
        z = *(s32 *)(v + 0x818) + (H(v) * 2) / 14;
        g_TsutomuEye.z = z;
        g_TsutomuEye.speed = (H(v) * 8 >> 1) / 14;
        g_TsutomuTarget.z = z + (s16)(H(v) >> 2) / 14;
        return;
    }
    /* 801CD238 */
    g_TsutomuEye.speed = ((H(v) * 3 >> 1) * *(s16 *)(g_Game + 4)) >> 8;
    z = *(s32 *)(v + 0x818) + H(v);
    g_TsutomuEye.z = z;
    g_TsutomuTarget.z = z + (H(v) >> 2);
}

/* ---- CE CHANGE (NEW, 2026-11-13; tools/victim_framing.py) ----------------------------------------------
 * Retail H(victim) reads row victim[4] of an 18-row table: ids 18..26 (ports 19..24, roster slots 25/26) read the
 * overlay's next data (slot 25 -> -32768, slot 26 -> 0), so the camera framed nothing and Tsutomu's attack was not
 * on screen against Shorty (1G) and the other ports. Tsutomu_GetActors is compacted (it read chr[5] four times)
 * and, in the words it frees, computes the distance once for the victim it stores; every H(v) read becomes a load
 * of that halfword, placed after the overlay's bss (DBI_ bss 0x3F8 -> 0x3FC). BaseCharacter (retail 80052684,
 * relinked by tools/native_tables.py) holds the template of every added id; roster records write the slots' rows.
 */
extern u8 BaseCharacter[27];
s16 g_FramingH;                        /* NEW: 801D265C (P2 801D7FD8) */

void Tsutomu_GetActors_CE(u8 *chr, TsutomuActors *out)
{
    u8 **mine = g_Actor[chr[5]], **theirs = g_Actor[chr[5] ^ 1];
    u32 id;

    out->self = mine[0];
    out->self2 = mine[1];
    out->victim = theirs[0];
    out->victim2 = theirs[1];
    id = out->victim[4];
    if (id >= 18)
        id = BaseCharacter[id];        /* an added id is framed like its template */
    g_FramingH = Tsutomu_Framing[id];
}
#undef H
#define H(victim) g_FramingH           /* CE: both routines read the stored distance */
