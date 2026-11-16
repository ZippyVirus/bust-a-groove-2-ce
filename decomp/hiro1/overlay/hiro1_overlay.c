/*
 * hiro1_overlay.c -- BAG1 Hiro's character-overlay routines (Hiro (1G), roster character on BAG2 Hiro).
 *
 * NEW CE CODE: a C port of BAG1 Hiro's overlay from the Japanese disc (BAG1 JP PLAYER1/P_HIROA1.DFS, DBI_ child 3,
 * body loaded at 801D5888, 7926 bytes, bss 494; P_HIROB1 is the same code linked at 801D9340). The USA overlay is
 * another compile of the same source (notes/hiro1_port/OVERLAY.md s2). Listing: notes/hiro1_port/overlay/
 * jpn_hiro_p1.lst.
 *
 * His overlay goes over BAG2 Hiro's (BAG2 id 8, archive rows 95 P1 / 96 P2; 167/168 hold the same DBI_), so
 * tools/hiro1_overlay.py compiles this file once per side and links each routine at BAG2 Hiro's routine address
 * (overlay body base 801CC510 / 801D3B64; both sides share one layout):
 *
 *   routine            offset  exe table (indexed [side][id])          BAG1 Hiro JP (P1), BAG1 table [8]
 *   hiro1_node_map     +0x3544 CharOverlay_Init     80054964            801D6458 (80053BDC; USA 80057EC4)
 *   hiro1_hand         +0x3654 CharOverlay_Event    800565DC            801D6544 (8005509C; USA 800593B4)
 *   hiro1_attack       +0x3D28 CharOverlay_HandlerC 80056674            801D6B58 (8005510C; USA 80059424)
 *   hiro1_handler_a    +0x3FD4 CharOverlay_HandlerA 80052CE0            none (BAG1 has no such table): `jr ra`
 *   hiro1_frame        +0x3FF4 CharOverlay_HandlerB 80052D78            801D6D68 (80051700; USA 80055924)
 *   hiro1_init         +0x40C0 CharOverlay_Setup    800549FC            801D6E88 (80053C4C; USA 80057F34)
 *   (hiro1_attack.c)   +0x58.., the effect block
 * BAG2 calls no Hiro routine directly (the executable's direct overlay calls are for ids 2..7, 12, 14 only:
 * test_pinky_overlay.EXE_DIRECT_CALLS), and BAG1 has no direct exe call into his overlay either, so his record
 * needs no template branches. BAG2 Hiro's HandlerA was his cigarette posing and smoke (801CC9DC); BAG1 Hiro's
 * smoke is the frame hook's (hiro1_attack.c), so HandlerA returns.
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not runtime-tested.
 */
#include "hiro1_attack.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, docs/PORTING_BAG1.md s4) */
#define CHAR_NODES      0x28    /* u8 *: node array (BAG1: inline at +0x14, stride 0x100) */
#define CHAR_TRACKS     0x7CC   /* u8[30] roots 1/2 (BAG1 +0x36B4), then u8[30] root 3 (BAG1 +0x36D2) */
#define CHAR_ROOT3      0x7EA   /* BAG1 +0x36D2 */
#define CHAR_HANDS      0x80A   /* u8[4], BAG1 +0x36F2.. */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */
#define NODE_SIZE       0xB0
#define NODE_CHILD      0x98    /* u8 *: child node drawn at this node (BAG1 +0xE8) */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes: the local transform, as BAG1 copies +0x00..+0x2B */
#define RIGHT_ARM       14      /* BAG1 +0x14 + 0xE00: child = the right hand in use (15/19/21/23) */
#define LEFT_ARM        17      /* BAG1 +0x14 + 0x1100: child = the left hand in use (18/20/22/24) */
#define RIGHT_TRACK     11      /* root-3 entry that animates the right hand (BAG1 +0x36DD) */
#define LEFT_TRACK      13      /* root-3 entry that animates the left hand (BAG1 +0x36DF) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NODE(n) (nodes + (n) * NODE_SIZE)

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 JP 801D6458: track -> node (Confirmed: immediates; BAG2 Hiro's own map 801CFA54 writes the same values).
 * Roots 1/2 tracks 0..18 = nodes 0..18; root 3 tracks 0..13; 255 (no node) is what BAG2's loader leaves in
 * the others. His model (BAG1 P_HIROA2 child 0) has 39 nodes: 0..18 the body (12 the head, 14 / 17 the arms,
 * 15 / 18 the hands), 19..24 the other hands (right 19/21/23, left 20/22/24; hand codes), 25..38 a second set. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 14, 15, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (the head), +0x80B = 8 (BAG1 801D652C/801D6530 write +0x36F2 = 12, +0x36F3 = 8; Confirmed).
 * +0x80C/+0x80D are BAG2-only: his feet, 7 and 5, the ends of the leg chains 2 -> 6 -> 7 and 3 -> 4 -> 5 of the
 * BAG1 model; BAG2 Hiro's own map writes 7, 5 (801CFB48 / 801CFB40; Confirmed). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

__attribute__((noinline)) static void clip_aliases(u8 *chr);

/* CharOverlay_Init, BAG1 JP 801D6458 (+ the shared clip aliasing every BAG1 port applies here). */
void hiro1_node_map(u8 *chr)
{
    int i;

    clip_aliases(chr);
    for (i = 0; i < 60; i++)
        chr[CHAR_TRACKS + i] = track_map[i];
    for (i = 0; i < 4; i++)
        chr[CHAR_HANDS + i] = hand_nodes[i];
}

/* The shared clip aliasing of every BAG1 port. BAG2's loader (80030A4C) builds the tables with Clip_* 800123E8 /
 * 80012418 / 80012490, which leave an empty slot of the clip block with a null clip, null event list and 0
 * frames. */
static void clip_aliases(u8 *chr)
{
    void **clips = AT(chr, CHAR_CLIPS, void **);
    u16 *frames = AT(chr, CHAR_FRAMES, u16 *);
    void **events = AT(chr, CHAR_EVENTS, void **);
    const ClipAlias *a;

    for (a = clip_alias; a->index != 0xFF; a++) {
        clips[a->index] = clips[a->source];
        events[a->index] = events[a->source];
        frames[a->index] = frames[a->source];
    }
}

/* One arm's hand: the arm node's child, the root-3 track that animates it, and the effect's note of it. */
static void use_hand(u8 *chr, int left, int n)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(NODE(left ? LEFT_ARM : RIGHT_ARM), NODE_CHILD, u8 *) = NODE(n);
    chr[CHAR_ROOT3 + (left ? LEFT_TRACK : RIGHT_TRACK)] = (u8)n;
    hiro1_set_hand(left, n);
}

/* CharOverlay_Event, BAG1 JP 801D6544 (Confirmed; codes not listed return). His clips send 1..6, 1800, 1801:
 *   0          hands 15 and 18, both face places frame 0 (redrawn; costume 0)
 *   1, 2, 3    right hand 15 / 19 / 21          1800  right hand 23
 *   4, 5, 6    left hand 18 / 20 / 22           1801  left hand 24
 *   101..103   face place 0 frame 0 / 1 / 2     104..106  face place 1 frame 0 / 1 / 2 (his blink sends them) */
void hiro1_hand(u8 *chr, int code)
{
    switch (code) {
    case 0:                       /* BAG1 801D6A40 */
        use_hand(chr, 0, 15);
        use_hand(chr, 1, 18);
        hiro1_face(chr, 0, 0, 1);
        hiro1_face(chr, 1, 0, 1);
        return;
    case 1: use_hand(chr, 0, 15); return;
    case 2: use_hand(chr, 0, 19); return;
    case 3: use_hand(chr, 0, 21); return;
    case 1800: use_hand(chr, 0, 23); return;
    case 4: use_hand(chr, 1, 18); return;
    case 5: use_hand(chr, 1, 20); return;
    case 6: use_hand(chr, 1, 22); return;
    case 1801: use_hand(chr, 1, 24); return;
    case 101: case 102: case 103:
        hiro1_face(chr, 0, code - 101, 0);
        return;
    case 104: case 105: case 106:
        hiro1_face(chr, 1, code - 104, 0);
        return;
    default:
        return;
    }
}

/* CharOverlay_HandlerC: BAG1 JP 801D6B58, a wrapper of 801D58CC(chr, value). BAG2 passes (chr, value, length). */
void hiro1_attack(u8 *chr, int value, int frames)
{
    (void)frames;
    hiro1_effect_attack(chr, value);
}

/* CharOverlay_HandlerA: BAG1 has none. */
void hiro1_handler_a(u8 *chr)
{
    (void)chr;
}

/* CharOverlay_HandlerB: BAG1 JP 801D6D68. */
void hiro1_frame(u8 *chr)
{
    hiro1_effect_frame(chr);
}

/* Copy node `from`'s local transform onto node `to`. */
static void copy_transform(u8 *nodes, int from, int to)
{
    u32 *s = (u32 *)NODE(from);
    u32 *d = (u32 *)NODE(to);
    int i;

    for (i = 0; i < NODE_TRANSFORM_WORDS; i++)
        d[i] = s[i];
}

/* CharOverlay_Setup, BAG1 JP 801D6E88 (Confirmed; BAG2 Hiro's own Setup 801D05D0 does the same copies): the other
 * hands take the base hands' transforms (right 15 -> 19, 21, 23; left 18 -> 20, 22, 24), then the effect state
 * (hiro1_effect_reset: hand code 0, blink, smoke and cards off). */
void hiro1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    copy_transform(nodes, 15, 19);
    copy_transform(nodes, 18, 20);
    copy_transform(nodes, 15, 21);
    copy_transform(nodes, 18, 22);
    copy_transform(nodes, 15, 23);
    copy_transform(nodes, 18, 24);
    hiro1_effect_reset(chr);
}
