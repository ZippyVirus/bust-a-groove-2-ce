/*
 * capoeira1_beam.c -- BAG1 Capoeira's attack effect (a shimmering column of light on the victim), ported to his
 * BAG2 overlay.
 *
 * NEW CE CODE: a C port of BAG1 Capoeira's own effect code (USA disc); no BAG2 Capoeira effect code (the UFO
 * abduction of 801D3CB8.., with the spaceship prop, model child 3) runs.
 *
 * What it does (read from the BAG1 code; not yet seen in either game):
 *   - Attack (BAG1 clip 63 sends attack event 0 on frame 1; the value is ignored, a2 = the frames left in the clip
 *     request times the beam): a free one of three beam records starts (801DA7C0). Every frame (801DA818) a live
 *     record follows the victim's position (BAG1 +0x36F4/F8/FC of the opponent's main object), counts the frame
 *     steps (not while paused) and turns its wobble phase by 128 a step; it is drawn once the count passes
 *     frames * 11 / 12 and dies once it passes frames * 3 / 2. On its first drawn frame sound 0x1A05 plays
 *     (renumbered 0x2C05 with his bank, docs/PORTING_BAG1.md s3).
 *   - Drawing: the victim's position is projected with the screen matrix. 112 screen rows (y 0, 2, .. 222) each get
 *     a DR_MOVE that copies a 2-row strip of the frame buffer (width w, centred on the victim's screen x) sideways
 *     by sin(phase + 0xA0 * row) / 256 pixels (a heat-haze ripple) and over it a semi-transparent gray line
 *     (colour 255 - y, code 0x42) of length w + sin(2 * phase + 0x190 * row) * 48 / 4096, centred on the same x;
 *     w = (min(y, 240 - y) * width / 4096) * 2 + 16, so the column is widest at mid-screen. A DR_TPAGE (abr 3) goes
 *     first; all of it in ordering-table slot otz - 0xA0. The frame-buffer row of the strip adds 0x100 on the
 *     second buffer (BAG1 800674A8 -> BAG2 g_FrameParity 8005E7C8).
 *   - Result: the record waits for the attack's judgement (state 0; BAG1 flag word 80068704 bit 1 = BAG1's attack
 *     resolution frame, the gate of the hit code at BAG1 80022504), then reads the victim's side record (BAG1
 *     80068758 + side * 0x14 + 6, bit 0x80 = knocked down; P1's copy reads side 1's 80068772, P2's side 0's
 *     8006875E) one frame later: a hit keeps the column open (state 2), anything else closes it (state 3: width
 *     -= 136 a step down to 1).
 *     BAG2 (NEW CE, decomp/ports/port_reflect.h): the judgement is port_result() on the g_JudgeTick frame (the
 *     native Heat_CheckArrival reading); PORT_HIT = BAG1's knocked-down bit, PORT_DODGED closes it.
 *     Parry (NEW CE): PORT_REFLECT moves every waiting column onto the attacker (the pair's new target) and times
 *     it on port_reflect_arrive() (the native wait + flight), so it opens on him just before the next judgement,
 *     which decides it again; a re-counter sends it back the same way.
 *
 * Source: BAG1 USA PLAYER1E/P_KAPOA1.DFS, DBI_ child 3, body loaded at 801DA778 (2660 bytes); P2 copy P_KAPOB1
 * at 801DDF94 (differs in the base and the side record it reads); costume 2 P_KAPOA3 / B3 hold byte-identical
 * DBI_ children. Map (Confirmed, disassembly notes/capoeira1_port/overlay/usa_kapo_p1.lst):
 *   capoeira1_effect_reset  <- 801DA798 (records off; called by init 801DB070)
 *   capoeira1_effect_attack <- 801DA7C0 (via the attack entry 801DB030, BAG1 table 80059424[10])
 *   capoeira1_effect_frame  <- 801DA818 (via the frame entry 801DB050, BAG1 table 80055924[10])
 *
 * BAG1 -> BAG2 (each resident address is a linker symbol, tools/capoeira1_overlay.py; BAG1 USA -> BAG2):
 *   frame step / pause / parity  800774E8 / 800674A4 / 800674A8 -> g_frame_step / g_paused / g_frame_parity
 *   actors               80069390 -> g_actor (main object [side][0])
 *   position             +0x36F4 / +0x36F8 / +0x36FC -> +0x810 / +0x814 / +0x818, in that dancer's frame +0x14C4
 *   screen matrix        800613B8 -> g_screen_mat (composed with the victim's frame, NEW CE: BAG1 has one world)
 *   ordering table       800774E4 -> g_ot; packets 80056D48 -> g_prim_next
 *   sine table           80051B74 -> g_sin 8004F800 (byte-identical)
 *   functions            Sfx_Play 800350E4 -> 8002D230, SetRotMatrix 8004AFFC -> 80045F4C, SetTransMatrix
 *                        8004B08C -> 80045FDC, RotTransPers 8004B47C -> 800460AC, SetDrawMove 8004FC1C -> 8004AF9C,
 *                        SetDrawTPage 8004FBEC -> 8004AF6C (tools/test_capoeira1_overlay.py checks the twins)
 *
 * Deviations: no victim object -> no draw (BAG1 dereferenced it); the victim's frame is composed into the screen
 * matrix (equal to BAG1 with an identity frame). Lengths are screen pixels (no BAG1 world length to convert).
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct {                  /* libgpu DR_MOVE, 0x18 bytes */
    u32 tag;
    u32 code[5];
} DR_MOVE;

typedef struct {                  /* LINE_F2 as BAG1 writes it: length 3, code 0x42 (semi-transparent) */
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0, x1, y1;
} LINE;

typedef struct {                  /* libgpu DR_TPAGE, 8 bytes */
    u32 tag;
    u32 code[1];
} DR_TPAGE;

_Static_assert(sizeof(DR_MOVE) == 0x18, "DR_MOVE");
_Static_assert(sizeof(LINE) == 0x10, "LINE");
_Static_assert(sizeof(DR_TPAGE) == 8, "DR_TPAGE");

#include "capoeira1_beam.h"
#include "../../ports/port_reflect.h"

/* ---- resident BAG2 executable (tools/capoeira1_overlay.py FUNCTIONS / GLOBALS) ---- */
extern int Sfx_Play(int id, int a, int b, int c);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void SetDrawMove(DR_MOVE *p, RECT *r, int x, int y);
extern void SetDrawTPage(void *p, int dfe, int dtd, int tpage);

extern volatile s32 g_frame_step;        /* frames since the last update (1 at 60 fps) */
extern volatile u8 g_paused;
extern volatile s32 g_frame_parity;      /* 8005E7C8, the double-buffer index */
extern MATRIX g_screen_mat;
extern u32 *g_ot;                        /* current ordering table (0x1001 entries) */
extern u8 *g_prim_next;                  /* next free packet */
extern const s16 g_sin[];                /* 5120 entries: sin at [a], a < 0x1000 */
extern u8 *g_actor[2][2];                /* [side][object] */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NOINLINE __attribute__((noinline))

/* character work area */
#define CHAR_SIDE        5
#define CHAR_POS_X       0x810   /* BAG1 +0x36F4 */
#define CHAR_POS_Y       0x814   /* BAG1 +0x36F8 */
#define CHAR_POS_Z       0x818   /* BAG1 +0x36FC */
#define CHAR_STAGE_MAT   0x14C4  /* drawing frame */

#define BEAMS            3
#define SFX_BEAM         0x2C05  /* BAG1 0x1A05 (801DAA98), in his renumbered bank */
#define ROWS_END         0xE0    /* rows 0, 2, .. 0xDE */
#define SCREEN_LAST_X    0x1FF
#define OT_BACK          0xA0    /* slot otz - 0xA0 (BAG1: fp = otz - 0x40, then -0x180 bytes) */

enum { WAIT = 0, JUDGED = 1, OPEN = 2, CLOSE = 3 };

/* BAG1 801DB1DC, three records of 0x1C bytes (kept in this order; dst and hit are NEW CE). Zero-initialised data
 * in the overlay image (-fno-zero-initialized-in-bss), so every overlay load starts clean. */
typedef struct {
    u8 active;             /* +0x00 */
    u8 state;              /* +0x01: WAIT, JUDGED, OPEN, CLOSE */
    s16 sounded;           /* +0x02: the beam sound has played */
    s32 frames;            /* +0x04: the attack's frames */
    s32 elapsed;           /* +0x08: frame steps since the start */
    s32 phase;             /* +0x0C: wobble phase, 0..0xFFF */
    s32 width;             /* +0x10: 0x1000 open .. 1 closed */
    s16 pos[3];            /* +0x14: the victim's position (low halves, as BAG1's lhu/sh) */
    u8 dst;                /* NEW CE: the victim's side (BAG1: always side ^ 1) */
    u8 hit;                /* NEW CE: the judgement read in WAIT, used in JUDGED (BAG1 reads its bit there) */
} Beam;

static struct {
    Beam beam[BEAMS];
    PortPair R;            /* NEW CE: the attack's source/target (port_reflect.h) */
} S = {{{0}}};

static void add_prim(u32 *ot, void *pk)
{
    u32 *tag = (u32 *)pk;

    *tag = (*tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)pk & 0x00FFFFFF);
}

/* x % 0x1000 & 0xFFF the way BAG1 computes a table index (`bgez; addiu 0xFFF; sra 12; sll 12; subu; andi`). */
static inline int index4096(s32 x)
{
    return (x - (((x < 0 ? x + 0xFFF : x) >> 12) << 12)) & 0xFFF;
}

/* a >> n rounding toward zero, as BAG1's `bgez; addiu (1 << n) - 1; sra n`. */
static inline s32 trunc_shift(s32 a, int n)
{
    return (a < 0 ? a + (1 << n) - 1 : a) >> n;
}

/* 801DA798 */
void capoeira1_effect_reset(u8 *c)
{
    int i;

    (void)c;
    for (i = 0; i < BEAMS; i++)
        S.beam[i].active = 0;
    S.R.armed = 0;
}

/* 801DA7C0 (a1 = the frames; BAG1 801DB030 passes the attack's a2). The first free record starts; none free:
 * nothing. */
void capoeira1_effect_attack(u8 *c, int value, int frames)
{
    Beam *b;
    int i;

    (void)value;
    if (c[CHAR_SIDE] > 1)                         /* NEW CE: only the main dancer launches (not the companion) */
        return;
    port_pair_arm(&S.R, c);                       /* NEW CE: R.dst = his side ^ 1, BAG1's opponent */
    for (i = 0; i < BEAMS; i++) {
        b = &S.beam[i];
        if (b->active)
            continue;
        b->active = 1;
        b->state = WAIT;
        b->sounded = 0;
        b->frames = frames;
        b->elapsed = 0;
        b->phase = 0;
        b->width = 0x1000;
        b->dst = S.R.dst;
        b->hit = 0;
        return;
    }
}

/* NEW CE (port_reflect.h): a waiting column moves to the pair's new target and opens there just before the next
 * judgement. */
static void beam_reflect(u8 *c)
{
    s32 frames = port_reflect_arrive(c);
    int i;

    for (i = 0; i < BEAMS; i++) {
        Beam *b = &S.beam[i];
        if (!b->active || b->state != WAIT)
            continue;
        b->dst = S.R.dst;
        b->frames = frames > 0 ? frames : 1;
        b->elapsed = 0;
        b->sounded = 0;
        b->width = 0x1000;
    }
}

/* 801DAAB0..801DAE1C: the column, drawn in ordering-table slot otz - 0xA0. */
NOINLINE static void beam_draw(Beam *b, u8 *victim)
{
    MATRIX m;
    SVECTOR v;
    s32 sxy, p, flag, otz, slot, row, wob, wob2, w, lim, prod, len, half;
    s16 x, dx;
    u16 sx;
    RECT r;
    DR_MOVE *mv;
    LINE *ln;
    DR_TPAGE *tp;
    u32 *ot;

    if (!b->sounded) {                            /* 801DAA88 */
        Sfx_Play(SFX_BEAM, -1, -1, -1);
        b->sounded = 1;
    }
    v.vx = b->pos[0];
    v.vy = b->pos[1];
    v.vz = b->pos[2];
    CompMatrix(&g_screen_mat, (MATRIX *)(victim + CHAR_STAGE_MAT), &m);   /* NEW CE: the victim's frame */
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    otz = RotTransPers(&v, &sxy, &p, &flag);
    slot = otz - 0x40 - 0x60;
    if ((u32)slot >= 0x1000 || flag < 0)
        return;
    ot = g_ot + slot;
    sx = (u16)sxy;
    wob = 0;
    wob2 = 0;
    for (row = 0; row < ROWS_END; row += 2) {
        r.y = (s16)(g_frame_parity ? row + 0x100 : row);
        r.h = 2;
        prod = (row < 0x78 ? row : 0xF0 - row) * b->width;
        w = (prod ? trunc_shift(prod, 12) << 1 : 0) + 0x10;
        r.w = (s16)w;
        x = (s16)(sx - ((s16)w >> 1));
        if (x < 0)
            x = 0;
        lim = SCREEN_LAST_X - (s16)w;
        if (lim < x)
            x = (s16)(SCREEN_LAST_X - w);
        r.x = x;
        dx = (s16)(x + trunc_shift(g_sin[index4096(b->phase + wob)], 8));
        if (dx < 0)
            dx = 0;
        if (!(dx < lim))
            dx = (s16)lim;
        mv = (DR_MOVE *)g_prim_next;
        g_prim_next += sizeof(DR_MOVE);
        SetDrawMove(mv, &r, dx, r.y);
        ln = (LINE *)g_prim_next;
        g_prim_next += sizeof(LINE);
        ((u8 *)&ln->tag)[3] = 3;
        ln->code = 0x42;
        ln->r = ln->g = ln->b = (u8)~row;
        len = (s16)w + trunc_shift(g_sin[index4096((b->phase << 1) + wob2)] * 48, 12);
        half = (len + ((u32)len >> 31)) >> 1;
        ln->x0 = (s16)(sx - half);
        ln->y0 = (s16)row;
        ln->x1 = (s16)(sx - half + len);
        ln->y1 = (s16)row;
        add_prim(ot, ln);
        add_prim(ot, mv);
        wob += 0xA0;
        wob2 += 0x190;
    }
    tp = (DR_TPAGE *)g_prim_next;
    g_prim_next += sizeof(DR_TPAGE);
    SetDrawTPage(tp, 1, 1, 0x60);
    add_prim(ot, tp);
}

/* 801DA818 */
void capoeira1_effect_frame(u8 *c)
{
    int res, i;
    s32 step;

    if (c[CHAR_SIDE] > 1)                         /* NEW CE: the companion shares the overlay; one update a frame */
        return;
    res = port_result(&S.R, c);                   /* NEW CE: once a frame, BAG2's judgement */
    if (res == PORT_REFLECT)
        beam_reflect(c);
    for (i = 0; i < BEAMS; i++) {
        Beam *b = &S.beam[i];
        u8 *victim;

        if (!b->active)
            continue;
        victim = g_actor[b->dst][0];
        if (victim) {                             /* 801DA878..801DA910 */
            b->pos[0] = AT(victim, CHAR_POS_X, s16);
            b->pos[1] = AT(victim, CHAR_POS_Y, s16);
            b->pos[2] = AT(victim, CHAR_POS_Z, s16);
        }
        step = g_frame_step;
        if (!g_paused && step) {                  /* 801DA90C..801DA970 */
            b->elapsed += step;
            if ((b->frames * 3 + ((u32)(b->frames * 3) >> 31)) >> 1 < b->elapsed)
                b->active = 0;
            b->phase = (b->phase + (g_frame_step << 7)) & 0xFFF;
        }
        switch (b->state) {                       /* 801DA974..801DAA38 */
        case WAIT:
            if (res == PORT_HIT || res == PORT_DODGED) {
                b->hit = res == PORT_HIT;
                b->state = JUDGED;
            }
            break;
        case JUDGED:
            b->state = b->hit ? OPEN : CLOSE;
            break;
        case CLOSE:
            step = g_frame_step;
            if (!g_paused && step) {
                b->width -= step * 136;
                if (b->width <= 0)
                    b->width = 1;
            }
            break;
        default:
            break;
        }
        if (b->active && victim && b->frames * 11 / 12 < b->elapsed)   /* 801DAA3C..801DAA80 */
            beam_draw(b, victim);
    }
}
