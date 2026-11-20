/*
 * robo1_stage.c -- NEW CE code (2026-11-14) for the stage of Robo-Z (1G) (roster id 38, roster stage 25): BAG1's
 * stage-11 rules (Bust A Groove 1, USA, ST_ROBO, the night city) on BAG2, compiled into the private gap of the stage
 * package by tools/robo1_stage.py together with the shared camera (decomp/frida_stage/readable/camera.c, built with
 * -DBAG1_PRESENTATION_EXTERNAL). Evidence and the BAG1 sites: notes/robo1_port/research/STAGE11_BAG1.md,
 * notes/robo1_port/STAGE.md.
 *
 * BAG1 (SCUS_942.63) decides everything on stage 11 by GIANT(actor) = "id 11 with the CPU flag", so a boss exists only
 * in a 1-player match against Robo-Z; versus has none. CE first reproduced that (2026-11-14 port); the user then asked
 * (2026-11-14) for Robo-Z to be a giant whenever he dances on this stage, on either side, in 1P, VS and Debug Stage
 * Select alike. ONE predicate, Robo1_GiantMask(): game type 1 or 2 -> every side holding a Robo-Z (BAG2 Robo-Z Gold,
 * native id 11, or Robo-Z (1G), bound slot SLOT_FIRST + side with g_Roster[side] == ROBO_ROSTER) is a giant; Debug
 * Practice, Dance View and the rest keep the VS layout. The camera's boss (BAG1's single GIANT) is side 1 whenever it
 * is a giant, else side 0 (BAG1's own mirrored case); two giants keep BAG1's unmirrored boss camera, side 0's giant
 * stands where the left building was (hidden for that match) and both get BAG1's boss solo shots.
 * Its result is cached once per frame (and at stage INIT) in ROBO_STATE; everything else reads the cache:
 *   - placement and scale (Bag1Stage_ApplyFraming, which this file supplies in place of the shared one): BAG1 800307AC;
 *   - the BAG1 director's GIANT/HUMAN tests (tools/robo1_stage.py replaces each by a call to a trampoline that compares
 *     the actor with ROBO_GIANT) and its stage-11 tables (a fake stage object whose byte 0 is 11 and whose +0x68 is the
 *     ST_ROBO path table ROBO_PATHS, filled here every frame);
 *   - the mirrored intro (BAG1 800197B4) when the boss is side 0;
 *   - ST_ROBO's INIT light preset and flash side (a trampoline returning "the boss is side 0");
 *   - ST_ROBO's crowd (Robo1_GiantQuery replaces its giant search 801E3030..801E3137).
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
#define R(type,addr) (*(type volatile *)(addr))

/* Private state (tools/robo1_stage.py passes the addresses; the package bytes give the static parts). */
#ifndef ROBO_STATE
#error "ROBO_STATE must come from tools/robo1_stage.py"
#endif
#define ROBO_BOSS    (ROBO_STATE + 0x0)     /* u8: the camera's boss side 0/1 (side 1 when both are giants), 2 = none */
#define ROBO_GIANTS  (ROBO_STATE + 0x1)     /* u8: giant sides, bit 0 = side 0, bit 1 = side 1 (NEW CE 2026-11-14) */
#define ROBO_DEPTHED (ROBO_STATE + 0x2)     /* u8: the stage's node depth biases were pushed back (once per load) */
#define ROBO_LANDED  (ROBO_STATE + 0x3)     /* u8: giant sides whose landing events fired (NEW CE 2026-11-19) */
#ifndef ROBO_SHAKE_SEEN
#error "ROBO_SHAKE_SEEN must come from tools/robo1_stage.py"
#endif
/* ROBO_SHAKE_SEEN (s32): g_CameraShake as this stage frame left it (NEW CE 2026-11-19, Robo1_ReapplyShake). */

/* BAG1 800379D8 (stage 11, every match): the stage nodes are drawn with the OT base 800774E4 + 0x90, i.e. sorted 0x24
 * OT entries deeper, so the 1/8-size dancers on the rooftops are not hidden behind the large roof polygons (whose OT
 * slot is the average depth of two corners, often nearer the camera than the tiny dancer's feet). BAG2 gives every
 * stage node its own s16 OT bias (g_StageObject+0x10, one per node in draw order; Stage_DrawNode 80029E7C..80029EB0
 * adds bias*4 to the OT pointer 8006EE88 around Mesh_Draw), so the same rule is "every bias + 0x24", applied once
 * per stage load (the flag is zero in the package; Retry re-runs INIT but keeps the package). */
#define BAG1_STAGE_DEPTH 0x24

/* BAG2's stage-11 rider rules for tiny dancers' attacks (NEW CE 2026-11-15, tools/stage11_view.py): every BAG2
 * attack/effect kind-11 test reads the kind from stage object +3 and its stage scale from +6 (the loader leaves both
 * 0), and compares a dancer's side (+5 & 1) with g_Stage11Side, the giant side (a dancer on the other side is the
 * 1/14 "rider"). Here: +3 = 11 whenever a tiny dancer exists, +6 = the scale that keeps BAG2's rider proportions
 * (stage 11: stage scale 820, rider 19; here tiny 16: 820 * 16 / 19 = 690), and g_Stage11Side = the giant side, or
 * 2 for "both tiny" (no side equals it; the two tests that index actor[g_Stage11Side], Comet's and Sushi Boy's, keep
 * the real kind and are never reached). g_Stage11Side is BAG2's stage-11 overlay byte 801EA08C; this package ends at
 * 801E8C68, so the byte is free here (BAG2's own stage 11 owns it in every mode). */
#define VIEW_KIND  3
#define VIEW_SCALE 6
#define RIDER_SCALE 690
#define STAGE11_SIDE 0x801EA08Cu
#define ROBO_GIANT   (ROBO_STATE + 0x4)     /* u32: the boss actor, 0 = none (the director trampolines read it) */
#define ROBO_GIANT_Y (ROBO_STATE + 0x8)     /* s32: BAG1 giant +0x43A0 as the crowd reads it */
#ifndef ROBO_GIANT2
#error "ROBO_GIANT2 must come from tools/robo1_stage.py"
#endif
/* ROBO_GIANT2 (u32): the other giant actor when both sides are giants, else 0 (the solo/attack trampolines read it). */

/* Two giants (NEW CE 2026-11-14, user request "Robo-Z giant on either side"): side 1 keeps BAG1's spot at the origin,
 * side 0 stands where the left building was (stage nodes LEFT_BUILDING.., hidden for that match). The building's
 * world footprint is x -2949..-1090, z -2994..-1135 (node 37, model translation (-4063, 1784, -4423) * 1536 >> 12). */
#define LEFT_BUILDING       37              /* node 37 and its children 38..40 (tools/robo1_stage.py LEFT_BUILDING) */
#define LEFT_BUILDING_NODES 4
#ifndef GIANT2_X
#define GIANT2_X (-1462)                    /* under the left rooftop point (node 12 point 0) */
#endif
#ifndef GIANT2_Z
#define GIANT2_Z (-1506)
#endif
#define ROBO_PATH_TABLE ROBO_PATHS          /* 17 words: BAG1 stage+0x68 table (ST_ROBO paths 0..16) */
/* u8[4] indexed by actor +5 (0/1 dancers, 2/3 companions): 1 = a tiny dancer. BAG1 80015EC4 divides a tiny dancer's root-motion offset
 * by 8; BAG2's own twin (Clip_RootOffset 800128CC, 80012980..800129C4) does it only for stage byte 0 == 11 and a human
 * (+7 == 0). The executable cannot see this stage's rule without a guarded edit there that also reads these flags
 * (open item for the main session, notes/robo1_port/STAGE.md "Root motion"). */
#ifndef ROBO_TINY
#error "ROBO_TINY must come from tools/robo1_stage.py"
#endif

/* BAG2 globals at their Studio (pre-relink) addresses; the global relink retargets them (native_tables.CODE_ROWS). */
#define GAME_TYPE      R(s16,0x8005E6A4)    /* g_GameType: 1 = 1P, 2 = VS, 3 Debug Practice, 4 Dance View */
#define ACTIVE_SIDE    R(u8,0x8005FBB8)     /* g_ActiveSide: the human side in 1P */
#define PLAYER_CHAR(s) R(s32,0x8005FB90u+(s)*4)   /* g_PlayerCharacter: the slot id after Roster_Bind */
#define DEBUG_ROUTE    R(u8,0x8002ED48)     /* g_CE_DebugRoute[0]: 3 = Debug Stage Select match (code area, not moved) */
#define ACTOR(i)       R(u32,0x80060E30u+(i)*4)   /* 0 side-0 dancer, 1 its companion, 2 side-1 dancer, 3 companion */
#define STAGE_OBJECT   R(u8 *,0x8008A2C8)
#define XA_CLOCK       R(s32,0x8008A354)
#define BEAT_TIME(i)   R(s16,0x8005F7E0u+(i)*2)    /* BAG1 80068458 */
#define SONG_START     R(s16,0x8005FB5A)
#define CAMERA_SHAKE   R(s32,0x8005E4C8)    /* g_CameraShake: frames of shake left (BAG1 800613AC) */
#define FRAME_STEP     R(s32,0x8006EE8C)    /* g_FrameStep: vsyncs since the last frame */
#define EYE_AT         0x8005E538u          /* BAG2 camera eye (s32[3]) and target, Camera_LookAt's inputs */
#define TARGET_AT      0x8005E4A8u
#define FEVER_STARTED  R(u8,0x8005FC81)
#define RESULT_POSES   R(u8,0x8005FBCA)
#define SIN(a)         R(s16,0x8004F800u+((a)&0xFFF)*2)   /* g_SinTable (BAG1 80051B74, byte-identical) */

/* Actor fields (BAG2): base scale, current scale, model offsets, permanent anchor, current, spawn. */
#define A_BASE   0x1514
#define A_SCALE  0x14E4
#define A_MODEL  0x1534
#define A_ANCHOR 0x1524
#define A_CUR    0x14B8
#define A_SPAWN  0x810
#define A_LENGTH 0x38                       /* Actor_BindData param_1[0xe] = BAG1 +0x34 (divided by 8 too) */

#define TINY 8                              /* BAG1 800307AC: divisor 8 for every non-giant dancer */
#define HIDDEN_Y 0x1000                     /* BAG1 80030A6C: the giant's +0x43A0 until motion 0x69 */

extern int Robo1_RosterOf(void);            /* asm (tools/robo1_stage.py): g_Roster[0] | g_Roster[1] << 8 */
extern int Math_SquareRoot(int);            /* BAG1 8004A48C -> BAG2 800452DC */
extern void FridaCamera_Update(void), FridaCamera_Angle(void), Camera_BuildMatrix(void);
extern void Camera_LookAt(const void *target);  /* 80017998: angles from eye EYE_AT to target TARGET_AT */
extern int Sfx_Play(int id, int left, int right, int pitch);   /* 8002D230 (BAG1 800350E4) */
extern void Bag1Stage_ApplyActorScale(u32 actor);

#define ROBO_GOLD 11                        /* BAG2 Robo-Z Gold's native character id */

/* One side holds a Robo-Z: BAG2's Robo-Z Gold (native id) or Robo-Z (1G) (a bound roster slot). Only bound slots
 * carry roster ids, so the slot id is checked first: g_Roster keeps the last character a slot held. */
static int Robo1_IsRobo(int side)
{
    int slot = PLAYER_CHAR(side);
    if (slot == ROBO_GOLD)
        return 1;
    return slot == SLOT_FIRST + side && ((Robo1_RosterOf() >> (side * 8)) & 0xFF) == ROBO_ROSTER;
}

/* The single predicate. NEW CE rule (user request 2026-11-14, replacing BAG1's "the CPU Robo-Z in a 1P match"):
 * every side holding a Robo-Z is a giant, in 1P (campaign and Debug Stage Select) and VS alike; Debug Practice,
 * Dance View and the other game types keep the VS layout. Returns the giant mask (bit = side). */
static __attribute__((noinline)) int Robo1_GiantMask(void)
{
    int side, mask = 0;
    if (GAME_TYPE != 1 && GAME_TYPE != 2)
        return 0;
    for (side = 0; side < 2; ++side)
        if (Robo1_IsRobo(side))
            mask |= 1 << side;
    return mask;
}

/* The camera's boss (BAG1's single giant): side 1 whenever it is a giant, so two giants keep BAG1's unmirrored boss
 * camera; side 0 alone is BAG1's own mirrored case (the CPU Robo-Z on side 0). */
static int Robo1_BossOf(int mask)
{
    return mask & 2 ? 1 : mask & 1 ? 0 : 2;
}

/* BAG1 8002445C: every dancer's pre-song motion 0x69 is requested when the XA clock reaches 2*T0 - T1 - 0x1DB; for
 * the giant 80030090 plays the rise clip 0x54 (4 beats) and zeroes +0x43A0. */
static int Robo1_RiseTick(void)
{
    return 2 * BEAT_TIME(0) - BEAT_TIME(1) - 0x1DB;
}

/* Stage INIT (before BAG1's INIT): the cache for INIT's light preset. Actors may not exist yet. */
void Robo1Stage_InitState(void)
{
    int mask = Robo1_GiantMask();
    R(u8,ROBO_BOSS) = (u8)Robo1_BossOf(mask);
    R(u8,ROBO_GIANTS) = (u8)mask;
    R(u32,ROBO_GIANT) = 0;
    R(u32,ROBO_GIANT2) = 0;
    R(s32,ROBO_GIANT_Y) = 0x7FFFFFFF;
}

/* Shift one axis of an actor's anchor, current and spawn position together (ApplyActorScale's rule for Y). */
static void Robo1_Move(u32 actor, int axis, int to)
{
    int delta = to - R(s32,actor+A_ANCHOR+axis*4);
    R(s32,actor+A_ANCHOR+axis*4) = to;
    R(s32,actor+A_CUR+axis*4) += delta;
    R(s32,actor+A_SPAWN+axis*4) += delta;
}

/* BAG1 800307AC..80030A4C, stage 11. Runs once per bind: the frame the shared framing scale (132/85) is applied. */
static void Robo1_Place(u32 actor, int side, int giant, int rel_x, int rel_z)
{
    int axis, y, point[3];
    if (giant) {                            /* the origin at his full (framed) scale; side 0 of two giants: GIANT2 */
        int both = R(u8,ROBO_GIANTS) == 3 && side == 0;
        Robo1_Move(actor, 0, (both ? GIANT2_X : 0) + rel_x);
        Robo1_Move(actor, 2, (both ? GIANT2_Z : 0) + rel_z);
        return;
    }
    /* node-12 point [side] of the stage model, BAG1 `*3*512>>12` (stage scale 1536, rounding toward zero) */
    {
        const u8 *node = R(const u8 *,STAGE_OBJECT+0x20) + 12 * 0xB0;
        const s16 *p = (const s16 *)(R(const u8 *,R(u32,node+0x8C)+4) + side * 8);
        for (axis = 0; axis < 3; ++axis) {
            int v = p[axis] * 1536;
            point[axis] = (v < 0 ? v + 0xFFF : v) >> 12;
        }
    }
    for (axis = 0; axis < 3; ++axis) {
        R(s32,actor+A_BASE+axis*4) /= TINY;
        R(s32,actor+A_SCALE+axis*4) /= TINY;
        R(s32,actor+A_MODEL+axis*4) /= TINY;
    }
    R(s32,actor+A_LENGTH) /= TINY;
    /* BAG1 drops its id-based Y offsets here; BAG2's compensate a model's origin, so they shrink with the model. */
    y = R(s32,actor+A_ANCHOR+4) / TINY;
    Robo1_Move(actor, 0, point[0] + rel_x);
    Robo1_Move(actor, 1, point[1] + y);
    Robo1_Move(actor, 2, point[2] + rel_z);
}

/* Replaces the shared Bag1Stage_ApplyFraming in this stage (camera.c calls it first every frame). The shared scale
 * helper is the once-only guard: it changes the base scale only on the frame after a bind, and only then is the
 * actor placed. Match_ReplayReset (Retry) does not rebind: it restores current values from the base and anchors
 * set here. A companion keeps its offset from its dancer, BAG1-sized (784/520 framing, then /8 for tiny actors):
 * BAG1's own companion and id-10 rules are that offset /8 (0x280 -> 0x50, 0x100 -> 0x20). */
void Bag1Stage_ApplyFraming(void)
{
    int side, k, mask = R(u8,ROBO_GIANTS);
    for (side = 0; side < 2; ++side) {
        u32 main = ACTOR(side * 2);
        int giant = mask >> side & 1, mx = main ? R(s32,main+A_ANCHOR) : 0, mz = main ? R(s32,main+A_ANCHOR+8) : 0;
        for (k = 1; k >= 0; --k) {          /* the companion first, while its dancer is still at the native anchor */
            u32 actor = ACTOR(side * 2 + k);
            int base, rel_x = 0, rel_z = 0;
            if (!actor)
                continue;
            base = R(s32,actor+A_BASE);
            Bag1Stage_ApplyActorScale(actor);
            if (R(s32,actor+A_BASE) == base)
                continue;                   /* not a fresh bind */
            if (k) {
                rel_x = (R(s32,actor+A_ANCHOR) - mx) * 784 / 520;
                rel_z = (R(s32,actor+A_ANCHOR+8) - mz) * 784 / 520;
                if (!giant) {
                    rel_x /= TINY;
                    rel_z /= TINY;
                }
            }
            Robo1_Place(actor, side, giant, rel_x, rel_z);
        }
    }
}

/* BAG1 clip 84 (0x54, the rise clip; decomp/robo1/assets/robo1_rise.c) frame 44 carries two events: sound 0x2D04
 * (BAG1 0x1B04, his crash; robo1_assets renumbers 0x1B00.. to 0x2D00..) and hand code 2100, which his hand handler
 * (BAG1 801DA8B8 case 2100 = robo1_overlay.c robo1_hand -> robo1_camera_shake) turns into 0x18 frames of camera
 * shake. The clip is not played here (STAGE.md section 8), so the landing at the end of the stand-in descent fires
 * the same two events (NEW CE 2026-11-19, user report: "the crashing sound and screen-shake effect ... are not
 * implemented when he lands"). The crash is in Robo-Z (1G)'s own bank only; a Robo-Z Gold giant (whose bank has
 * no such sound) gets the shake. */
#define LAND_SOUND   0x2D04
#define LAND_SHAKE   0x18
static void Robo1_Land(int side)
{
    CAMERA_SHAKE = LAND_SHAKE;
    if (PLAYER_CHAR(side) != ROBO_GOLD)
        Sfx_Play(LAND_SOUND, -1, -1, -1);
}

/* The giant hidden above the street until the rise tick (his current Y = anchor + 0x1000; Y is up in these
 * coordinates, so the stand-in for the rise clip is a descent), then down over the rise clip's 4 beats, landing at
 * its end (Robo1_Land, once per descent: a Retry restarts the XA clock, so the descent and the landing replay).
 * BAG1 hides him at +0x1000 and the clip itself carries the motion (an approximation: the clip is not played here,
 * see STAGE.md). Absolute writes. */
static void Robo1_Rise(u32 giant, int side)
{
    int t = XA_CLOCK - Robo1_RiseTick(), length = 4 * (BEAT_TIME(1) - BEAT_TIME(0)), off, bit = 1 << side;
    if (length <= 0)
        length = 1;
    if (t < length)
        R(u8,ROBO_LANDED) &= ~bit;
    else if (!(R(u8,ROBO_LANDED) & bit)) {
        R(u8,ROBO_LANDED) |= bit;
        Robo1_Land(side);
    }
    if (t >= length + 2)
        return;                             /* risen: the engine owns his Y again */
    off = t < 0 ? HIDDEN_Y : t >= length ? 0 : HIDDEN_Y - HIDDEN_Y * t / length;
    R(s32,giant+A_CUR+4) = R(s32,giant+A_ANCHOR+4) + off;
}

/* BAG2's camera shake, decompiled (Main 8001510C, retail; Exe_FrameUpdateA 80013DE4..80013DFC calls it while
 * g_CameraShake > 0, just before the 80013E18 call this stage takes over):
 *     n = g_CameraShake;
 *     dx = sin[(n * 481) & 0xFFF] * n / 3072;  dy = sin[(n * 333) & 0xFFF] * n / 1536;
 *     dz = sin[(n * 249) & 0xFFF] * n / 3072;          (mult-hi by 0x2AAAAAAB, >> 9 / >> 8: C division)
 *     eye += (dx, dy, dz); target += (dx, dy, dz); g_CameraShake = n - g_FrameStep;
 * The BAG1 director then rebuilds eye and target from its own state (FridaCamera_Angle copies the BAG1 pose over
 * them), so on this stage every shake (his landing, Robo-Z Gold's hand code 0x834) vanished. NEW CE 2026-11-19:
 * when the director replaced the pose this frame and the count moved since this frame last ran (the native call
 * ran with n = now + g_FrameStep), the same offsets go onto the final pose. Paths that keep BAG2's own pose
 * (Fever, results) already carry the native shake and are left alone. Returns 1 when the pose changed. */
static int Robo1_ReapplyShake(int replaced)
{
    int now = CAMERA_SHAKE, n = now + FRAME_STEP, d[3], i;
    int moved = now != R(s32,ROBO_SHAKE_SEEN);
    R(s32,ROBO_SHAKE_SEEN) = now;
    if (!replaced || !moved || n <= 0)
        return 0;
    d[0] = SIN(n * 481) * n / 3072;
    d[1] = SIN(n * 333) * n / 1536;
    d[2] = SIN(n * 249) * n / 3072;
    for (i = 0; i < 3; ++i) {
        R(s32,EYE_AT+4*i) += d[i];
        R(s32,TARGET_AT+4*i) += d[i];
    }
    return 1;
}

/* NEW CE 2026-11-19 (user report: "the camera on Robo-Z's 1st groove stage needs to be higher when two small
 * players are fighting"): with no giant (VS layout, both dancers 1/8 on the rooftops) the BAG1 director's dancer
 * shots and wide stage shots sit near rooftop height, behind the street-side buildings. During the dance (song
 * started, not Fever or the results) the eye goes up by a quarter of its horizontal distance from the target, a
 * constant extra elevation (about 14 degrees) at every shot distance, so close-ups do not turn into top-down views.
 * The director's own state is not touched (the lift is applied to the rendered pose each frame). */
#define LIFT_DEN 4
static int Robo1_LiftSmallCamera(int mask, int replaced)
{
    int dx, dz;
    if (mask || !replaced || XA_CLOCK < SONG_START || FEVER_STARTED || RESULT_POSES)
        return 0;
    dx = R(s32,EYE_AT) - R(s32,TARGET_AT);
    dz = R(s32,EYE_AT+8) - R(s32,TARGET_AT+8);
    R(s32,EYE_AT+4) += Math_SquareRoot(dx * dx + dz * dz) / LIFT_DEN;
    return 1;
}

/* Per-frame entry (Main 80013E18 calls it in place of Camera_BuildMatrix on this stage). */
void Robo1Stage_Frame(void)
{
    int mask = Robo1_GiantMask(), boss = Robo1_BossOf(mask), i, replaced;
    u32 giant = boss < 2 ? ACTOR(boss * 2) : 0, giant2 = mask == 3 ? ACTOR(0) : 0;
    const u32 *paths = R(const u32 *,STAGE_OBJECT+0xA4);
    if (!R(u8,ROBO_DEPTHED)) {
        int n = 0, objects = STAGE_OBJECT[1];
        const u8 *counts = R(const u8 *,STAGE_OBJECT+0x08);
        s16 *bias = R(s16 *,STAGE_OBJECT+0x10);
        for (i = 0; i < objects; ++i)
            n += counts[i];
        for (i = 0; i < n; ++i)
            bias[i] += BAG1_STAGE_DEPTH;
        R(u8,ROBO_DEPTHED) = 1;
    }
    STAGE_OBJECT[VIEW_KIND] = mask == 3 ? 0 : 11;           /* two giants: no rider */
    R(s16,STAGE_OBJECT+VIEW_SCALE) = RIDER_SCALE;
    R(u8,STAGE11_SIDE) = mask == 1 ? 0 : mask == 2 ? 1 : 2;
    R(u8,ROBO_BOSS) = (u8)boss;
    R(u8,ROBO_GIANTS) = (u8)mask;
    R(u32,ROBO_GIANT) = giant;
    R(u32,ROBO_GIANT2) = giant2;
    R(s32,ROBO_GIANT_Y) = giant ? (XA_CLOCK < Robo1_RiseTick() ? HIDDEN_Y : 0) : 0x7FFFFFFF;
    /* Indexed by the actor's own +5 byte (0/1 dancers, 2/3 companions, side = bit 0), the index the executable's
     * Clip_RootOffset edit reads (tools/robo1_studio.py root_motion_edits). */
    for (i = 0; i < 4; ++i)
        R(u8,ROBO_TINY+i) = 0;
    for (i = 0; i < 4; ++i)
        if (ACTOR(i))
            R(u8,ROBO_TINY+(R(u8,ACTOR(i)+5) & 3)) = !(mask >> (i >> 1) & 1);
    /* Two giants: the left building (where side 0's tiny dancer would stand) is hidden so side 0's giant has room.
     * Node +0xA0 is the draw type the stage's own hooks write (0 = hidden; BAG1 +0xF0). */
    if (mask == 3) {
        u8 *nodes = R(u8 *,STAGE_OBJECT+0x20);
        for (i = 0; i < LEFT_BUILDING_NODES; ++i)
            R(u32,nodes+(LEFT_BUILDING+i)*0xB0+0xA0) = 0;
    }
    /* BAG1 stage+0x68: [0] intro, [1] boss spline, [2..6] boss solo shots, [7..11] dancer solo shots, [12..16]
     * Fever-sequence shots. The package's path list holds ST_ROBO's paths 1..16 after the 28 ported ones. */
    /* ST_ROBO's paths 1..ROBO_HEAP_PATHS follow the 28-entry list's terminator in the same child, in the same
     * [size][data] encoding (the loader 800140EC builds pointers in place and stops at the terminator, so the 28-slot
     * camera ABI with the native result paths at 22..27 is unchanged; check_port_compatibility.py). Path 11 is path 8
     * (byte-identical); paths 12..16 are in the stage window (ROBO_DBI_PATHS: 5 pointers). tools/robo1_stage.py
     * explains the memory budget. */
    R(u32,ROBO_PATH_TABLE) = paths[0];
    {
        const u8 *q = (const u8 *)paths[ROBO_PATHS_AT-1];
        q += (((const u32 *)q)[-1] & ~3u) + 4;          /* past path 27 and the list terminator */
        for (i = 1; i <= ROBO_HEAP_PATHS; ++i) {
            u32 n = *(const u32 *)q & ~3u;
            if (!n) {                                   /* no (more) stage paths in the child: the intro path */
                R(u32,ROBO_PATH_TABLE+4*i) = paths[0];
                continue;
            }
            R(u32,ROBO_PATH_TABLE+4*i) = (u32)(q + 4);
            q += 4 + n;
        }
    }
    R(u32,ROBO_PATH_TABLE+4*11) = R(u32,ROBO_PATH_TABLE+4*8);
    for (i = 12; i < 17; ++i)
        R(u32,ROBO_PATH_TABLE+4*i) = R(u32,ROBO_DBI_PATHS+4*(i-12));
    FridaCamera_Update();
    /* The director's pose is on screen when BAG2's target is the BAG1 state's (Bag1Camera_CopyPose copies it
     * exactly; the native Fever/result paths keep BAG2's own pose, which carries the native shake). */
    replaced = R(s32,TARGET_AT) == R(s32,ROBO_TARGET) && R(s32,TARGET_AT+4) == R(s32,ROBO_TARGET+4)
        && R(s32,TARGET_AT+8) == R(s32,ROBO_TARGET+8);
    if (giant)
        Robo1_Rise(giant, boss);
    if (giant2)
        Robo1_Rise(giant2, 0);
    /* BAG1 800197B4: with the giant on side 0 the intro shot is mirrored (focus flag 4 negates eye and target X). */
    if (boss == 0 && XA_CLOCK < SONG_START) {
        R(s32,ROBO_EYE) = -R(s32,ROBO_EYE);
        R(s32,ROBO_TARGET) = -R(s32,ROBO_TARGET);
        FridaCamera_Angle();
        Camera_BuildMatrix();
    }
    /* NEW CE 2026-11-19: the small-dancer lift and BAG2's camera shake on the final pose, then the matrix again. */
    if (Robo1_LiftSmallCamera(mask, replaced) | Robo1_ReapplyShake(replaced)) {
        Camera_LookAt((const void *)TARGET_AT);
        Camera_BuildMatrix();
    }
}

/* ST_ROBO 801E3030..801E3134 (crowd object updater 801E3000): s1 = XZ distance from the giant to the object
 * (BAG1 +0x36F4 / +0x36FC = BAG2 spawn +0x810 / +0x818), s0 = his +0x43A0; both 0x7FFFFFFF with no giant. */
static int Robo1_Distance(u32 giant, const u8 *object)
{
    int dx = R(s32,giant+A_SPAWN) - *(const s32 *)(object + 0x18);
    int dz = R(s32,giant+A_SPAWN+8) - *(const s32 *)(object + 0x20);
    return Math_SquareRoot(dx * dx + dz * dz);
}

/* With two giants (NEW CE) the crowd reacts to the nearer one. */
int Robo1_GiantQuery(const u8 *object)
{
    u32 giant = R(u32,ROBO_GIANT), giant2 = R(u32,ROBO_GIANT2);
    int d, d2;
    if (!giant)
        return 0x7FFFFFFF;
    d = Robo1_Distance(giant, object);
    if (giant2 && (d2 = Robo1_Distance(giant2, object)) < d)
        d = d2;
    return d;
}

/* The shared presentation helpers this file links against (camera.c is built with BAG1_PRESENTATION_EXTERNAL):
 * the one implementation in bag1_presentation.h, its framing renamed out of the way (unused here). */
extern void Hud_DrawBanner_80092A10(void);
extern void Hud_DrawBanner_80092B28(void);
#define BAG1_PRESENTATION_LINKAGE
#define Bag1Stage_ApplyFraming Bag1Stage_ApplyFraming_Shared
#include "../../frida_stage/readable/bag1_presentation.h"
#undef Bag1Stage_ApplyFraming
