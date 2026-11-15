/* bdog_burger.c -- BAG1 Burger Dog's effects on the BAG2 engine: the burger attack and the victim's
 * flattening, his eye blink and his hot-dog sprite.
 *
 * NEW CE CODE: a C port of BAG1 USA P_SHOPA1.DFS's overlay (P1 base 801DA778), decompiled in
 * notes/bdog_port/bag1_bdog_overlay.c and compared routine by routine with Hamm's in
 * notes/bdog_port/OVERLAY_DIFF.md. His attack, burger motion, draw and the victim's flattening are the
 * same instructions as Hamm's (Confirmed, address-normalised), so this follows decomp/hamm/hamm_burger.c,
 * Hamm's BAG2 port of them, with Burger Dog's data:
 *   - the burger is always in node 10 (no hand swaps), at (0, -8800, 0) from it (Hamm (0, -7200, 0));
 *   - it rises sin * 25 >> 6 (peak 1600; Hamm sin * 5 >> 5, peak 640). BAG1's stage-11 branch
 *     (sin * 5 >> 4; byte *800979D4 == 11, Likely BAG1's Robo-Z stage) has no BAG2 counterpart: BAG1 only
 *     sends him to Hamm's stage (3), and that is the only stage he has in CE too;
 *   - the landing sound is his 0x1D04 (the same sample as Hamm's 0x1306), renumbered 0x2704.
 * Function correspondence (BAG1 P1):
 *   burger_attack  <- 801DAAE4   attack events 1 = take the burger out, 2 = throw it
 *   bdog_effect_frame <- 801DAD48 per-frame hook: blink, hot dogs, burger
 *   hit_update     <- 801DB0B0   victim hit / flatten state machine
 *   burger_hold/rise/fall/wobble/end, burger_draw <- 801DB4CC.. (as Hamm's 801DB7D0..)
 *   bdog_blink     <- 801DAC44   (Hamm's 801DAD74, byte-identical logic)
 *   bdog_eye       <- hand handler 801DA84C cases 0, 0x65..0x67
 *   bdog_effect_reset <- 801DB064 (state part)
 *
 * BAG1 -> BAG2 mappings: decomp/hamm/hamm_burger.c and docs/PORTING_BAG1.md s4. Resident symbols are
 * linker symbols at their relinked runtime addresses (tools/bdog_overlay.py resident()).
 */
#include "bdog_burger.h"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;

#include "../../ports/port_reflect.h"   /* NEW CE: native result check and reflect (2026-11-12) */
#include "../../ports/port_rider.h"     /* NEW CE: BAG1 stage-11 size for a rider / tiny dancer (2026-11-15) */

typedef struct { s16 x, y, z, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct {                  /* libgpu POLY_FT4, 0x28 bytes */
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;

#define U8(a)  (*(volatile u8 *)(a))
#define S16(a) (*(volatile s16 *)(a))
#define S32(a) (*(volatile s32 *)(a))
#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

extern volatile s32 g_frame_step;            /* 8006EE8C */
extern volatile u8 g_paused;                 /* 8005E7C4 */
extern const s16 g_sin[];                    /* 8004F800 */
extern u8 *g_actor[2][2];                    /* 80060E30: [side][object] */
extern u8 *g_prop[2][2];                     /* 80060E20: [side][0] */
extern u8 g_match_side[2][0x32];             /* 8005FC18 */
extern MATRIX g_screen_mat;                  /* 8005E4D0 */
extern u8 *volatile g_light;                 /* 80060CB8 */
extern volatile s16 g_sfx_side;              /* 80080676 */
extern const MATRIX g_identity;              /* 80052000: identity, as in native prop draws */
extern u8 *g_tex_slots[2][32];               /* [side][id] -> texture records (native table, capacity 32) */

extern void ApplyMatrixSV(void *m, const SVECTOR *v, SVECTOR *out);
extern void RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *CompMatrix(MATRIX *a, void *b, MATRIX *out);
extern void Copy32Bytes(void *d, const void *s);
extern void SetColorMat(void *m);
extern void SetBackColor(int r, int g, int b);
extern void PropMatrices(void *prop, MATRIX *m, s32 *scale);
extern void PropDraw(void *prop);
extern int Sfx_Play(int id, int a, int b, int c);
extern int Rand(void);
extern int MoveImage(RECT *r, int x, int y);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void SetPolyFT4(POLY_FT4 *p);
extern u32 *g_ot;                            /* current ordering table */
extern POLY_FT4 *g_prim_next;                /* next free packet */

#define FRAME_STEP   g_frame_step
#define PAUSED       g_paused
#define SIN(x)       (g_sin[(x) & 0xFFF])
#define ACTOR(s)     (g_actor[s][0])
#define ACTOR2(s)    (g_actor[s][1])
#define PROP(s)      (g_prop[s][0])
#define SIDE(s)      (g_match_side[s])

#define CHAR_ID       4
#define CHAR_SIDE     5
#define CHAR_NODES    0x28
#define NODE_SIZE     0xB0
#define BURGER_NODE   10              /* his right hand (BAG1 right_node, never changed) */
#define SFX_LAND      0x2704          /* BAG1 0x1D04, renumbered by bdog_assets.sound_bank */
#define BAG1_SCALE    128             /* the victim's ordinary BAG1 scale, for the thin depth (Hamm's rule) */
#define BAG1_BDOG_SCALE 88            /* BAG1 800558FC[13]: the lengths below are sized for it */
#define CHAR_BASE_Y   0x1518          /* BAG1 +0x43BC */
/* texture records (0x30-byte TimSprite records of his model TIMs; record 0 = BAG1 P_SHOPA1 child 4) */
#define TEX_FACE_X    0x28            /* record 0 VRAM x / y (VRAM units) */
#define TEX_FACE_Y    0x2A
#define TEX_U         0x0E            /* record 0 u / v of its image in the page, clut, tpage */
#define TEX_V         0x0F
#define TEX_CLUT      0x14
#define TEX_TPAGE     0x16
#define CHAR_STAGE_MAT 0x14C4
#define CHAR_BASE_X   0x1514          /* BAG1 +0x43B8 */

#define NOINLINE __attribute__((noinline))

/* Effect state (BAG1 bss 801DBCF4..801DBD54). Placed in the overlay's bss (NOLOAD, zeroed by the DBI
 * loader on every load); init clears the run flags, as BAG1 does. */
static struct {
    s32 pos[3], start[3], scale[3];
    s32 spin, phase, spin_speed, phase_speed;
    s32 hit, wobbles;
    s32 base;                         /* BAG2 only: his base scale this frame, for len() */
    u8  motion, active, flip, hits;
    u8  eye, blink_on, blink_t, blink_phase;
    u8  hot_dog[2];                   /* left (node 9) / right (node 10) hand */
    s32 lift;                         /* NEW CE: hand height at the throw, where a reflected burger starts */
    PortPair R;                       /* NEW CE: who throws / who receives (port_reflect.h) */
} B __attribute__((section(".bss.bdog")));

static const SVECTOR hand_offset = { 0, -8800, 0, 0 };   /* BAG1 801DBCD4 / 801DBCEC (Hamm -7200) */

/* A BAG1 world length at his current BAG2 size (as decomp/pinky/overlay/pinky_tarot.c bag1_len). */
NOINLINE static s32 len(s32 v)
{
    if (B.base <= 0)
        return v;
    return v * B.base / BAG1_BDOG_SCALE;
}

NOINLINE static u8 *node(u8 *c, int n) { return *(u8 **)(c + CHAR_NODES) + n * NODE_SIZE; }

/* NEW CE: the burger's current target (BAG1: always the opponent, ACTOR(c[CHAR_SIDE] ^ 1)). */
NOINLINE static u8 *target(void) { return ACTOR(B.R.dst); }

NOINLINE static void hand_position(u8 *c)
{
    u8 *hand = node(c, BURGER_NODE);
    SVECTOR v;
    ApplyMatrixSV(hand + 0x2C, &hand_offset, &v);
    B.pos[0] = (s16)(v.x + *(s16 *)(hand + 0x40));
    B.pos[1] = (s16)(v.y + *(s16 *)(hand + 0x44));
    B.pos[2] = (s16)(v.z + *(s16 *)(hand + 0x48));
}

NOINLINE static void target_opponent(void)
{
    u8 *o = target();
    B.pos[0] = S32(o + 0x810);
    B.pos[2] = S32(o + 0x818);
    if (o[CHAR_ID] == 10)             /* Capoeira's pair: aim between the two (as Hamm's port) */
        B.pos[0] += o[CHAR_SIDE] ? 0x100 : -0x100;
}

/* 801DAAE4 */
void burger_attack(u8 *c, int value, int duration)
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
        B.phase_speed = 0x400 / (frames > 0 ? frames : 1);   /* BAG1 divides unchecked */
        B.hit = -1;
        B.wobbles = 0;
        B.motion = 2;
        B.lift = B.start[1];
    }
}

NOINLINE static void squash(u8 *o, int y)
{
    S16(o + 0x1544) = y;
    if (ACTOR2(o[CHAR_SIDE])) S16(ACTOR2(o[CHAR_SIDE]) + 0x1544) = y;
}

NOINLINE static void thin_depth(u8 *o)
{
    u8 *a[2]; int i;
    a[0] = o; a[1] = ACTOR2(o[CHAR_SIDE]);
    for (i = 0; i < 2; i++)
        if (a[i]) S32(a[i] + 0x14EC) = (S32(a[i] + 0x151C) * 24 + 64) / BAG1_SCALE;
}

/* Returns 1 once the main object is back at its base depth. */
NOINLINE static int inflate(u8 *o)
{
    u8 *a[2]; int i, done = 1;
    a[0] = o; a[1] = ACTOR2(o[CHAR_SIDE]);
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

/* 801DB0B0 (Hamm 801DB2F8; BAG2 judgement as hamm_burger.c: MatchSide hit_flag_a +0x2D, recover_bars +0x22) */
NOINLINE static void hit_update(u8 *c)
{
    int os = B.R.dst;                 /* NEW CE: the target, Burger Dog himself after a reflect */
    u8 *o = ACTOR(os);
    switch (B.hit) {
    case 0:
        B.hit = 1;
        break;
    case 1:
        g_sfx_side = c[CHAR_SIDE] ? 1 : -1;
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

/* 801DB588: held in the hand, spinning */
NOINLINE static void burger_hold(u8 *c)
{
    hand_position(c);
    B.spin += B.spin_speed * FRAME_STEP;
    if (B.spin > 0xFFF) B.spin -= 0x1000;
}

/* thrown up out of the hand: BAG1 start.y + sin * 25 >> 6, peak 1600 (at his BAG1 size 88) */
NOINLINE static void burger_rise(u8 *c)
{
    B.phase += B.phase_speed * FRAME_STEP;
    if (B.phase > 0x3FF) B.phase = 0x400;
    B.pos[1] = B.start[1] + len(SIN(B.phase) * 25 >> 6);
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

/* drops onto the opponent, growing */
NOINLINE static void burger_fall(void)
{
    B.phase += FRAME_STEP * 0x40;
    if (B.phase > 0x7FF) B.phase = 0x800;
    B.pos[1] = SIN(B.phase) * B.start[1] >> 12;
    target_opponent();
    if (B.phase == 0x800) B.motion = 4;
    B.scale[0] = B.scale[1] = B.scale[2] = 0x180;
}

/* squash-and-stretch wobble, five half cycles */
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

/* NEW CE (port_reflect.h, after native Heat_Relaunch 801CC7A4): the parrier knocks the burger back
 * up from where it stands and it drops onto Burger Dog at the native arrival time (wait + flight,
 * four fifths of a bar); the rise takes all but the 16-frame fall, as at his own throw. */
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

NOINLINE static void burger_draw(u8 *c)
{
    MATRIX m, saved;
    SVECTOR r;
    s32 scale[3];
    u8 *prop = PROP(c[CHAR_SIDE]);
    if (!prop) return;
    Copy32Bytes(&m, &g_identity);
    m.t[0] = B.pos[0]; m.t[1] = B.pos[1]; m.t[2] = B.pos[2];
    scale[0] = port_rider(c, B.scale[0] << 2);       /* NEW CE: a rider's burger (BAG1 stage 11's / 8) */
    scale[1] = port_rider(c, B.scale[1] << 2);
    scale[2] = port_rider(c, B.scale[2] << 2);
    if (B.motion == 1 || B.motion == 2) {
        r.x = 0x100; r.y = B.spin; r.z = 0;
        RotMatrix(&r, &m);
    }
    /* Same frame as his own nodes (the model draw composes char+0x14C4). */
    Copy32Bytes(&saved, &g_screen_mat);
    CompMatrix(&g_screen_mat, c + 0x14C4, &g_screen_mat);
    g_light = c + 0x155C;
    SetColorMat(c + 0x157C);
    SetBackColor(c[0x159C], c[0x159D], c[0x159E]);
    PropMatrices(prop, &m, scale);
    PropDraw(prop);
    Copy32Bytes(&g_screen_mat, &saved);
}

/* hand handler cases 0x65..0x67 (801DA8D0..801DA9A4) and 0: copy eye frame `frame` (10 x 80 VRAM units
 * of record 0 at (+0x1E, +0xA0), (+0x14, +0x50), (+0x14, +0xA0)) over his live eye at (+0x14, 0), unless
 * it is already shown. Confirmed in BAG1; the frames are in his first model TIM (BAG1 P_SHOPA1 child 4). */
void bdog_eye(u8 *c, int frame, int force)
{
    static const u8 from[3][2] = {{0x1E, 0xA0}, {0x14, 0x50}, {0x14, 0xA0}};
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    RECT r;

    if (!force && B.eye == frame)
        return;
    r.x = AT(tex, TEX_FACE_X, s16) + from[frame][0];
    r.y = AT(tex, TEX_FACE_Y, s16) + from[frame][1];
    r.w = 0xA;
    r.h = 0x50;
    MoveImage(&r, AT(tex, TEX_FACE_X, s16) + 0x14, AT(tex, TEX_FACE_Y, s16));
    B.eye = frame;
}

void bdog_hot_dog(int hand, int on)
{
    B.hot_dog[hand] = (u8)on;
}

/* 801DAC44: a blink runs 18 counts: half shut (6), shut (6), half shut (6), open (Hamm's logic). */
NOINLINE static void bdog_blink(u8 *c, int request)
{
    u8 t;

    if (request == -1) {
        B.blink_on = 0;
        B.blink_t = 0;
        B.blink_phase = 0;
        return;
    }
    if (request == 1 && !B.blink_on) {
        B.blink_on = 1;
        B.blink_t = 0;
    }
    if (B.blink_on != 1)
        return;
    t = B.blink_t;
    B.blink_phase = t < 6 ? 1 : t < 12 ? 2 : t < 18 ? 1 : 0;
    bdog_hand(c, 0x65 + B.blink_phase);
    B.blink_t += (u8)g_frame_step;
    if (!B.blink_phase)
        B.blink_on = 0;
}

/* The hot dog in a hand (BAG1 801DADCC / 801DAEE0 -> billboard 80035A30, decompiled in
 * notes/bdog_port/bag1_billboard.c). BAG1: position = the hand node's world matrix applied to
 * (-2000, -10000, 3200) plus its translation (left node 9, right node 10); projected with the camera;
 * half-width ((w * size) << 5) / 5 / otz, half-height ((h * size) << 2) / otz around the projected point,
 * size = base X scale * 64 / 88; opaque POLY_FT4 (code 0x2C, grey 0x80), u 0, v 0x6D, 64 x 47 of his first
 * model TIM (page origin) with CLUT row 5 (+0x140), linked at ot[otz - 0x60]; not drawn when
 * otz - 0x60 is outside 0..0xFFF or the GTE flag is negative.
 * BAG2: node matrices are in the dancer's stage frame, so the GTE takes world->screen composed with
 * char+0x14C4 (as the model draw and heat1_attack.c gte_frame do); his record 0's u/v are added
 * because CE places his TIM where BAG2 Heat's first TIM goes (bdog_assets, with_position). */
NOINLINE static void hot_dog_draw(u8 *c, int hand)
{
    static const SVECTOR offset = { -2000, -10000, 3200, 0 };   /* BAG1 801DBCDC / 801DBCE4 */
    u8 *n = node(c, hand ? BURGER_NODE : BURGER_NODE - 1);
    u8 *tex = g_tex_slots[c[CHAR_SIDE]][c[CHAR_ID] & 31];
    SVECTOR p;
    MATRIX w;
    POLY_FT4 *pk;
    u32 *ot;
    s32 sxy, z, flag, otz, size, hw, hh, sx, sy;
    u8 u, v;

    ApplyMatrixSV(n + 0x2C, &offset, &p);
    p.x += *(s16 *)(n + 0x40);
    p.y += *(s16 *)(n + 0x44);
    p.z += *(s16 *)(n + 0x48);
    p.pad = 0;
    CompMatrix(&g_screen_mat, c + CHAR_STAGE_MAT, &w);
    SetRotMatrix(&w);
    SetTransMatrix(&w);
    otz = RotTransPers(&p, &sxy, &z, &flag);
    if ((u32)(otz - 0x60) >= 0x1000 || flag < 0)
        return;
    size = AT(c, CHAR_BASE_X, s32) * 64 / BAG1_BDOG_SCALE;
    hw = ((0x40 * size) << 5) / 5 / otz;
    hh = ((0x2F * size) << 2) / otz;
    sx = (s16)sxy;
    sy = (s16)(sxy >> 16);
    pk = g_prim_next;
    g_prim_next = pk + 1;
    SetPolyFT4(pk);
    pk->r0 = pk->g0 = pk->b0 = 0x80;
    pk->x0 = pk->x2 = (s16)(sx - hw);
    pk->x1 = pk->x3 = (s16)(sx + hw);
    pk->y0 = pk->y1 = (s16)(sy - hh);
    pk->y2 = pk->y3 = (s16)(sy + hh);
    u = tex[TEX_U];
    v = tex[TEX_V] + 0x6D;
    pk->u0 = pk->u2 = u;
    pk->u1 = pk->u3 = u + 0x3F;
    pk->v0 = pk->v1 = v;
    pk->v2 = pk->v3 = v + 0x2E;
    pk->clut = AT(tex, TEX_CLUT, u16) + 0x140;
    pk->tpage = AT(tex, TEX_TPAGE, u16);
    ot = g_ot + (otz - 0x60);
    pk->tag = (pk->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* 801DAD48: one blink chance per elapsed frame (1 in 256, not while paused), the hot dogs, then the
 * burger (BAG1 runs hit_update every frame while active, paused too; the motion only when not paused). */
void bdog_effect_frame(u8 *c)
{
    u32 k;

    B.base = AT(c, CHAR_BASE_Y, s32);
    for (k = 0; k < (u32)g_frame_step; k++)
        bdog_blink(c, !(Rand() & 0xFF) && !g_paused);
    if (B.hot_dog[0]) hot_dog_draw(c, 0);
    if (B.hot_dog[1]) hot_dog_draw(c, 1);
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
        case 5:                               /* burger gone, pancake pops up */
            if (S16(target() + 0x1544) == 0) { squash(target(), 0x1000); thin_depth(target()); }
            B.motion = 6;
            break;
        }
    }
    if (B.motion >= 1 && B.motion <= 4) burger_draw(c);
}

/* 801DB064 (state part): the blink and the burger; called again when a match is replayed. */
void bdog_effect_reset(u8 *c)
{
    (void)c;
    bdog_blink(c, -1);
    B.active = 0; B.motion = 0; B.hits = 0; B.hit = -2;
    B.R.armed = 0;
}
