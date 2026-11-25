/* Hamm's BAG1 burger attack and flattening effect, ported to the BAG2 engine.
 *
 * Source: BAG1 USA P_HAM_A1.DFS overlay (P1 base 801DA778), decompiled in
 * notes/hamm_port/bag1_overlays.c. Function correspondence:
 *   hamm_attack   <- 801DAC14  attack clip events (1 = take burger, 2 = throw)
 *   hamm_frame    <- 801DAE80  per-frame tail (burger part only)
 *   hit_update    <- 801DB2F8  opponent hit / flatten state machine
 *   burger_*      <- 801DB7D0, 801DB8AC, 801DBA40, 801DBB9C, 801DBCFC
 *   burger_draw   <- 801DBDA8
 *   hamm_reset    <- 801DB164  (state part)
 *
 * Built by tools/hamm_burger.py for each Hamm overlay base and installed as
 * guarded Studio edits over Heat's projectile code (+0x18C, 2104 bytes), which
 * Hamm no longer uses. Entry points are reached from three one-instruction
 * jumps in the same overlay: attack wrapper +0x38D4, post-draw hook +0x3B88,
 * init +0x3C80.
 *
 * BAG1 -> BAG2 mappings (Ghidra, both executables):
 *   character id/side      +2/+3       -> +4/+5
 *   node array             char+0x14   -> *(char+0x28), stride 0x100 -> 0xB0
 *   node child link        +0xE8       -> +0x98; world matrix +0x2C unchanged
 *   position x/z           +0x36F4/FC  -> +0x810/+0x818
 *   Y squash (draw <0x1000) +0x43E8    -> +0x1544 (FUN_8002BEB4 -> FUN_8002BB14)
 *   current / base scale   +0x43A8/B8  -> +0x14E4/+0x1514 (Z: +0x14EC/+0x151C)
 *   character pointers     80069390    -> 80060E30 (+side*8; second object +4)
 *   prop model per side    80069380/88 -> 80060E20/28 (loader FUN_80030A4C)
 *   frame step             800774E8    -> 8006EE8C
 *   pause flag             800674A4    -> 8005E7C4
 *   sin table              80051B74    -> 8004F800 (identical bytes)
 *   ApplyMatrixSV 8004AE2C -> 80045D7C, RotMatrix 8004BCEC -> 800465CC,
 *   prop matrices 80016988 -> 80013430, prop draw 8002DC18 -> 80029D84
 *
 * BAG1 judged the attack through its own per-side record (80068758,
 * +6 & 0x80 = hit, +0xA = knock-down timer). BAG2 resolves attacks in Game
 * Flow (decomp/game_flow/.../match_update_frame.c) into MatchSide 8005FC18 +
 * side*0x32: attack_state +0x2C leaves 1 when the attack is resolved,
 * hit_flag_a +0x2D marks a landed hit for that bar, recover_bars +0x22 is set
 * to 3 on a hit and counts down once per bar (2 for the bar after the hit).
 * The result is read as native BAG2 effects read it (decomp/ports/port_reflect.h, NEW CE code,
 * reconstructing Heat_CheckArrival 801CC860): on the judgement frame a hit on the target squashes
 * it, a counter (Hamm's attack_state 2) sends the burger back from the parrier to Hamm, and
 * anything else is a dodge. The reflect, the target side and every "follow the target" use below
 * are new CE code (2026-11-12); BAG1 only ever threw at side ^ 1.
 *
 * The flattening is the Y squash: 0 (a pancake on the floor) for the bar after
 * the hit, then 0x1000. BAG1 also writes the opponent's depth scale back to
 * 0x18 when it pops up. Ordinary BAG1 actors use their table scale (roughly
 * 128), so 24
 * is thin. Only stage 11's special branch divides the scale by eight.
 * Preserve the 24/128 depth ratio. The first hit regrows to the actual base;
 * second and later hits retain the thin depth, as in BAG1 and native Shorty.
 * Actor_BindData restores the base scales on the next match/replay.
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;

#include "../ports/port_reflect.h"
#include "../ports/port_rider.h"   /* NEW CE: BAG1 stage-11 size for a rider / tiny Hamm (2026-11-15) */

typedef struct { s16 x, y, z, pad; } SVECTOR;

#define U8(a)  (*(volatile u8 *)(a))
#define S16(a) (*(volatile s16 *)(a))
#define S32(a) (*(volatile s32 *)(a))

/* Game globals are linker symbols (tools/hamm_burger.py GLOBALS), as in a
 * linked build: every access then carries its own %hi/%lo pair, so the
 * global-data relink (tools/relayout.py) can move each one independently. */
extern volatile s32 g_frame_step;            /* 8006EE8C */
extern volatile u8 g_paused;                 /* 8005E7C4 */
extern const s16 g_sin[];                    /* 8004F800 */
extern u8 *g_actor[2][2];                    /* 80060E30: [side][object] */
extern u8 *g_prop[2][2];                     /* 80060E20: [side][0] */
extern u8 g_match_side[2][0x32];             /* 8005FC18 */
extern MATRIX g_screen_mat;                  /* 8005E4D0 */
extern u8 *volatile g_light;                 /* 80060CB8 */
extern volatile s16 g_sfx_side;              /* 80080676 */

#define FRAME_STEP   g_frame_step
#define PAUSED       g_paused
#define SIN(x)       (g_sin[(x) & 0xFFF])
#define ACTOR(s)     (g_actor[s][0])
#define ACTOR2(s)    (g_actor[s][1])
#define PROP(s)      (g_prop[s][0])
#define SIDE(s)      (g_match_side[s])
#define SCREEN_MAT   (&g_screen_mat)
#define LIGHT_PTR    g_light
#define SFX_SIDE     g_sfx_side

#define ApplyMatrixSV ((void (*)(void *, SVECTOR *, SVECTOR *))0x80045D7C)
#define RotMatrix     ((void (*)(SVECTOR *, MATRIX *))0x800465CC)
#define MulMatrix0    ((void (*)(MATRIX *, void *, MATRIX *))0x8004572C)
#define Copy32Bytes   ((void (*)(void *, void *))0x8001F0C8)
#define SetColorMat   ((void (*)(void *))0x80045FAC)
#define SetBackColor  ((void (*)(int, int, int))0x8004603C)
#define PropMatrices  ((void (*)(void *, MATRIX *, s32 *))0x80013430)
#define PropDraw      ((void (*)(void *))0x80029D84)
#define Sfx_Play      ((void (*)(int, int, int, int))0x8002D230)

#define HAND_PARENT   17              /* Hamm's right forearm; its child is the hand mesh in use */
#define SFX_LAND      0x2F06          /* BAG1 0x1306, renumbered by hamm_assets.sound_bank (0x1D06 until 2026-11-24) */
#define BAG1_SCALE    128             /* ordinary BAG1 scale, not stage 11's /8 */

/* Zero-initialised data inside the overlay image: reset on every overlay load. */
static struct {
    s32 pos[3], start[3], scale[3];
    s32 spin, phase, spin_speed, phase_speed;
    s32 hit, wobbles;
    u8  motion, active, flip, hits;
    s32 lift;                     /* NEW CE: hand height at the throw, where a reflected burger starts */
    PortPair R;                   /* NEW CE: who throws / who receives (port_reflect.h) */
} B __attribute__((section(".data")));

/* Small helpers stay out of line so tools/hamm_burger.py can split the code
 * between the two free overlay blocks. */
#define NOINLINE __attribute__((noinline))

static const SVECTOR hand_offset = { 0, -7200, 0, 0 };   /* BAG1 801DBEA8 / 801DBEC0 */

/* NEW CE: the burger's current target (BAG1: always the opponent, ACTOR(c[5] ^ 1)). */
NOINLINE static u8 *target(void) { return ACTOR(B.R.dst); }

NOINLINE static void hand_position(u8 *c)
{
    u8 *parent = *(u8 **)(c + 0x28) + HAND_PARENT * 0xB0;
    u8 *hand = *(u8 **)(parent + 0x98);
    SVECTOR v;
    if (!hand) hand = parent;
    ApplyMatrixSV(hand + 0x2C, (SVECTOR *)&hand_offset, &v);
    B.pos[0] = (s16)(v.x + *(s16 *)(hand + 0x40));
    B.pos[1] = (s16)(v.y + *(s16 *)(hand + 0x44));
    B.pos[2] = (s16)(v.z + *(s16 *)(hand + 0x48));
}

NOINLINE static void target_opponent(void)
{
    u8 *o = target();
    B.pos[0] = S32(o + 0x810);
    B.pos[2] = S32(o + 0x818);
    if (o[4] == 10)                   /* Capoeira's pair: aim between the two */
        B.pos[0] += o[5] ? 0x100 : -0x100;
}

/* 801DAC14 */
void hamm_attack(u8 *c, int value, int duration)
{
    B.active = 1;
    hand_position(c);
    B.start[0] = B.pos[0]; B.start[1] = B.pos[1]; B.start[2] = B.pos[2];
    port_pair_arm(&B.R, c);           /* NEW CE: armed at the throw (value 2) */
    if (value == 1) {
        B.R.armed = 0;
        B.scale[0] = 0x60; B.scale[1] = 0x40; B.scale[2] = 0x60;
        B.spin_speed = 0xA0;
        B.flip = 0; B.spin = 0; B.phase = 0;
        B.hit = -2;
        B.motion = 1;
    } else if (value == 2) {
        int frames = (s16)(duration - 16);
        B.phase_speed = 0x400 / (frames > 0 ? frames : 1);
        B.hit = -1;
        B.wobbles = 0;
        B.motion = 2;
        B.lift = B.start[1];
    }
}

NOINLINE static void squash(u8 *o, int y)
{
    S16(o + 0x1544) = y;
    if (ACTOR2(o[5])) S16(ACTOR2(o[5]) + 0x1544) = y;
}

NOINLINE static void thin_depth(u8 *o)
{
    u8 *a[2]; int i;
    a[0] = o; a[1] = ACTOR2(o[5]);
    for (i = 0; i < 2; i++)
        if (a[i]) S32(a[i] + 0x14EC) = (S32(a[i] + 0x151C) * 24 + 64) / BAG1_SCALE;
}

/* Returns 1 once the main object is back at its base depth. */
NOINLINE static int inflate(u8 *o)
{
    u8 *a[2]; int i, done = 1;
    a[0] = o; a[1] = ACTOR2(o[5]);
    for (i = 0; i < 2; i++) {
        s32 base, z;
        if (!a[i]) continue;
        base = S32(a[i] + 0x151C);
        z = S32(a[i] + 0x14EC) + (base * FRAME_STEP + 127) / BAG1_SCALE;
        if (z >= base) z = base;
        else if (i == 0) done = 0;
        S32(a[i] + 0x14EC) = z;
    }
    return done;
}

/* 801DB2F8 */
NOINLINE static void hit_update(u8 *c)
{
    int os = B.R.dst;                 /* NEW CE: the target, Hamm himself after a reflect */
    u8 *o = ACTOR(os);
    switch (B.hit) {
    case 0:
        B.hit = 1;
        break;
    case 1:
        SFX_SIDE = c[5] ? 1 : -1;
        Sfx_Play(SFX_LAND, -1, -1, -1);
        if (!SIDE(os)[0x2D]) {
            B.hit = 3;                /* dodged or countered */
        } else {
            B.hit = 2;
            B.hits++;
            squash(o, 0);             /* pancake for the knock-down bar */
        }
        break;
    case 2:
        if (*(s16 *)(SIDE(os) + 0x22) >= 2) return;
        B.hit = 4;
        if (S16(o + 0x1544) != 0) return;
        squash(o, 0x1000);            /* pops back up */
        thin_depth(o);
        break;
    case 3:
    restore:
        if (inflate(o)) B.active = 0;
        break;
    case 4:
        if (B.hits < 2) goto restore;
        B.active = 0;                /* BAG1 repeat hit: retain thin depth */
        break;
    }
}

/* 801DB7D0: held in the hand, spinning */
NOINLINE static void burger_hold(u8 *c)
{
    hand_position(c);
    B.spin += B.spin_speed * FRAME_STEP;
    if (B.spin > 0xFFF) B.spin -= 0x1000;
}

/* 801DB8AC: thrown up out of the hand */
NOINLINE static void burger_rise(u8 *c)
{
    B.phase += B.phase_speed * FRAME_STEP;
    if (B.phase > 0x3FF) B.phase = 0x400;
    B.pos[1] = B.start[1] + port_rider(c, SIN(B.phase) * 5 >> 5);   /* NEW CE: rider rise (BAG1 stage 11) */
    B.spin += B.spin_speed * FRAME_STEP;
    if (B.spin > 0xFFF) B.spin -= 0x1000;
    B.spin_speed -= 10;
    if (B.spin_speed < 0) B.spin_speed = 0;
    if (B.phase == 0x400) {
        B.motion = 3;
        B.spin = 0;
        B.start[1] = B.pos[1];
        target_opponent();
    }
}

/* 801DBA40: drops onto the opponent, growing */
NOINLINE static void burger_fall(void)
{
    B.phase += FRAME_STEP * 0x40;
    if (B.phase > 0x7FF) B.phase = 0x800;
    B.pos[1] = SIN(B.phase) * B.start[1] >> 12;
    target_opponent();
    if (B.phase == 0x800) B.motion = 4;
    B.scale[0] = B.scale[1] = B.scale[2] = 0x180;
}

/* 801DBB9C: squash-and-stretch wobble, four half cycles */
NOINLINE static void burger_wobble(void)
{
    s32 s, up, down;
    B.spin += FRAME_STEP * 0x40;
    if (B.spin > 0x7FF) {
        B.spin = 0;
        B.flip ^= 1;
        if (B.wobbles++ > 3) B.motion = 5;
    }
    s = SIN(B.spin);
    up = (s * 0x60 + 0x182000) >> 12;
    down = (s * -0x60 + 0x182000) >> 12;
    if (!B.flip) { B.scale[0] = B.scale[2] = up; B.scale[1] = down; }
    else         { B.scale[0] = B.scale[2] = down; B.scale[1] = up; }
}

/* NEW CE (port_reflect.h, after Heat_Relaunch 801CC7A4): the parrier knocks the burger back up from
 * where it stands, and it drops onto Hamm at the native arrival time (wait + flight, four fifths
 * of a bar). The rise takes everything but the 16-frame fall, as at Hamm's own throw. */
NOINLINE static void burger_reflect(u8 *c)
{
    u8 *s = ACTOR(B.R.src);
    int frames = port_reflect_arrive(c) - 16;
    B.pos[0] = S32(s + 0x810);
    B.pos[2] = S32(s + 0x818);
    B.pos[1] = B.start[1] = B.lift;
    B.scale[0] = 0x60; B.scale[1] = 0x40; B.scale[2] = 0x60;
    B.spin = 0; B.phase = 0; B.flip = 0; B.wobbles = 0;
    B.spin_speed = 0xA0;
    B.phase_speed = 0x400 / (frames > 0 ? frames : 1);
    B.motion = 2;
}

/* 801DBDA8 */
NOINLINE static void burger_draw(u8 *c)
{
    MATRIX m, saved;
    SVECTOR r;
    s32 scale[3];
    u8 *prop = PROP(c[5]);
    if (!prop) return;
    Copy32Bytes(&m, (void *)0x80052000);      /* identity, as in native prop draws */
    m.t[0] = B.pos[0]; m.t[1] = B.pos[1]; m.t[2] = B.pos[2];
    scale[0] = port_rider(c, B.scale[0] << 2);       /* NEW CE: a rider's burger, BAG1 stage 11's / 8 */
    scale[1] = port_rider(c, B.scale[1] << 2);
    scale[2] = port_rider(c, B.scale[2] << 2);
    if (B.motion == 1 || B.motion == 2) {
        r.x = 0x100; r.y = B.spin; r.z = 0;
        RotMatrix(&r, &m);
    }
    /* Same frame as Hamm's own nodes (FUN_8002BEB4 composes char+0x14C4). */
    Copy32Bytes(&saved, SCREEN_MAT);
    MulMatrix0(SCREEN_MAT, c + 0x14C4, SCREEN_MAT);
    LIGHT_PTR = c + 0x155C;
    SetColorMat(c + 0x157C);
    SetBackColor(c[0x159C], c[0x159D], c[0x159E]);
    PropMatrices(prop, &m, scale);
    PropDraw(prop);
    Copy32Bytes(SCREEN_MAT, &saved);
}

/* 801DAE80 (burger part). Post-draw hook. */
void hamm_frame(u8 *c)
{
    if (!B.active) return;
    switch (port_result(&B.R, c)) {          /* NEW CE: BAG1 had no reflect */
    case PORT_HIT: case PORT_DODGED: B.hit = 0; break;   /* resolved: hit_update reads the target */
    case PORT_REFLECT: burger_reflect(c); break;
    }
    hit_update(c);
    if (!B.active) return;
    if (!PAUSED) {
        switch (B.motion) {
        case 1: burger_hold(c); break;
        case 2: burger_rise(c); break;
        case 3: burger_fall(); break;
        case 4: burger_wobble(); break;
        case 5:                               /* 801DBCFC: burger gone, pancake pops up */
            if (S16(target() + 0x1544) == 0) { squash(target(), 0x1000); thin_depth(target()); }
            B.motion = 6;
            break;
        }
    }
    if (B.motion >= 1 && B.motion <= 4) burger_draw(c);
}

/* 801DB164 (state part). Called again when a match is replayed. */
void hamm_reset(void)
{
    B.active = 0; B.motion = 0; B.hits = 0; B.hit = -2;
    B.R.armed = 0;
}
