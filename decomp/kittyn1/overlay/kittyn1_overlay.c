/*
 * kittyn1_overlay.c -- BAG1 Kitty-N's character-overlay routines (Kitty-N (1G), roster character on BAG2 Kitty-N).
 *
 * NEW CE CODE: a C port of BAG1 Kitty-N's overlay from the USA disc (BAG1 USA PLAYER1E/P_KITYA1.DFS, DBI_ child 3,
 * body loaded at 801DA778, 8156 bytes, bss 524; P_KITYB1 is the same code linked at 801DDF94, and the costume-2
 * files P_KITYA3 / P_KITYB3 hold byte-identical DBI_ children). Listing: notes/kittyn1_port/overlay/
 * usa_kitty_p1.lst.
 *
 * Her overlay goes over BAG2 Kitty-N's (BAG2 id 7, archive rows 99 P1 / 100 P2; 171/172 hold the same DBI_s), so
 * tools/kittyn1_overlay.py compiles this file once per side and links each routine at BAG2 Kitty-N's routine
 * address. BAG2 Kitty-N's two sides do NOT share a layout (P1 25556 bytes, P2 16340: P1 has two blocks of its own),
 * so every entry is per side (P1 offset = P2 offset + 0x838 for all seven):
 *
 *   routine              P1      P2      exe caller (indexed [side][id])        BAG1 Kitty-N (P1), BAG1 table [7]
 *   kittyn1_pose        +0x1224 +0x09EC  pose selector id-7 branch 8002C20C      801DB2FC (direct: 80031208 / 80031230)
 *   kittyn1_node_map    +0x2DAC +0x2574  CharOverlay_Init     80054964           801DB554 (80057EC4)
 *   kittyn1_hand        +0x2ED4 +0x269C  CharOverlay_Event    800565DC           801DB65C (800593B4)
 *   kittyn1_attack      +0x35E0 +0x2DA8  CharOverlay_HandlerC 80056674           801DBA84 (80059424)
 *   kittyn1_handler_a   +0x388C +0x3054  CharOverlay_HandlerA 80052CE0           none (BAG2 Kitty-N's is a `jr ra` too)
 *   kittyn1_frame       +0x3894 +0x305C  CharOverlay_HandlerB 80052D78           801DC4E4 (80055924)
 *   kittyn1_init        +0x3984 +0x314C  CharOverlay_Setup    800549FC           801DC5C0 (80057F34)
 *   (kittyn1_attack.c)  +0x4..          the effect block
 * kittyn1_pose (kittyn1_hair.c) is called by the executable directly: BAG1's per-dancer pose 80031040 sends id 7
 * to 800311DC (dancer into 80069384, then 801DB2FC / P2 801DEB18 instead of the generic pose 8001602C), and BAG2's
 * pose selector 8002C0EC does the same for id 7 at 8002C20C (dancer into 80060E24, then BAG2 Kitty-N's +0x1224 /
 * +0x9EC). A roster slot (id 25/26) reaches that branch only with the registry's `template_branches`
 * (tools/roster_template_branches.py, BRANCH[slot] = 7).
 *
 * BAG2 Kitty-N descends from BAG1 Kitty-N (Confirmed: notes/kittyn1_port/overlay/fdiff.py and the listings):
 * her node map 801D60D8 (P2) writes BAG1's map plus the feet +0x80C/+0x80D = 14, 12; her Setup 801D6CB0 makes
 * BAG1's four node copies; her pose 801D4550 / node posing 801D4334 / hair segment 801D4020 are BAG1's routines
 * (visits 5..10, the same drift, divisor 3k + 4 and floor 0) at BAG2's node layout; her 1/sqrt table,
 * orthonormalisation and normalisation (801D3B68.., 801D3D2C, 801D3E3C) are byte-identical apart from addresses.
 * Her attack (the claw, decomp/kitty) and her blink/face code are BAG2's own and are not ported.
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not runtime-tested.
 */
#include "kittyn1_attack.h"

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
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes: the local transform and its matrix pointer (+0x28), as BAG1 copies */
#define ARM_A           21      /* BAG1 +0x14 + 0x1500: child = hand 22 / 26 / 28 (codes 1, 2, 3) */
#define ARM_B           24      /* BAG1 +0x14 + 0x1800: child = hand 25 / 27 / 29 (codes 4, 5, 6) */
#define TRACK_A         14      /* root-3 entry that animates arm A's hand (BAG1 +0x36E0) */
#define TRACK_B         16      /* root-3 entry that animates arm B's hand (BAG1 +0x36E2) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NODE(n) (nodes + (n) * NODE_SIZE)

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of her block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DB554: track -> node (Confirmed: immediates; = notes/frida_port_research/overlays/bag1_maps.json "KITY",
 * both costumes; BAG2 Kitty-N's own map 801D60D8 writes the same values). BAG1 writes roots 1/2 tracks 0..3 and
 * 11..25 and root-3 tracks 0..16; 255 (no node) is what both loaders leave in the others. Her model (BAG1 P_KITYA2
 * child 0) has 47 nodes: 0 the hips, 1..4 its children, 4 -> 5 -> .. -> 10 her ponytail (the spring,
 * kittyn1_hair.c), 15 the chest, 18 -> 19 the head, 17 -> 20 -> 21 -> 22 and 16 -> 23 -> 24 -> 25 the arms
 * and hands, 2 -> 13 -> 14 and 3 -> 11 -> 12 the legs, 26..29 the other hands (hand codes), 30..46 a second set. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 255, 255, 255, 255, 255, 255, 255, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 1, 2, 3, 6, 7, 9, 11, 13, 15, 23, 20, 18, 21, 22, 24, 25,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 19 (the head), +0x80B = 15 (the chest; the boomerang flies at the opponent's +0x80B node) (BAG1
 * 801DB650 / 801DB658 write +0x36F2 = 19, +0x36F3 = 15; Confirmed). +0x80C/+0x80D are BAG2-only: her feet, 14 and
 * 12, the ends of the leg chains 2 -> 13 -> 14 and 3 -> 11 -> 12 of the BAG1 model; BAG2 Kitty-N's own map writes
 * 14, 12 (801D61F0 / 801D61F4; Confirmed). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {19, 15, 14, 12};

__attribute__((noinline)) static void clip_aliases(u8 *chr);

/* CharOverlay_Init, BAG1 801DB554 (+ the shared clip aliasing every BAG1 port applies here). */
void kittyn1_node_map(u8 *chr)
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

/* One arm's hand: the arm node's child and the root-3 track that animates it. */
static void use_hand(u8 *chr, int arm, int track, int n)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(NODE(arm), NODE_CHILD, u8 *) = NODE(n);
    chr[CHAR_ROOT3 + track] = (u8)n;
}

/* CharOverlay_Event, BAG1 801DB65C (Confirmed; a jump table 801DA8FC of 107 entries, codes 7..100 and >= 107
 * return). Her clips send 1..6 (clips 49, 56, 58, 62, 77, 80, 83):
 *   0          hands 22 and 25, both face places frame 0 (redrawn); the boomerang's hand node is NOT reset
 *   1, 2, 3    arm A's hand 22 / 26 / 28
 *   4, 5, 6    arm B's hand 25 / 27 / 29, and the boomerang's hand node (BAG1 801DC8E8) = that node
 *   101..103   face place 0 frame 0 / 1 / 2     104..106  face place 1 frame 0 / 1 / 2 (her blink sends them)
 * Written as arithmetic, not a switch (no jump table in relocated code). */
void kittyn1_hand(u8 *chr, int code)
{
    if (code == 0) {                              /* BAG1 801DB994 */
        use_hand(chr, ARM_A, TRACK_A, 22);
        use_hand(chr, ARM_B, TRACK_B, 25);
        kittyn1_face(chr, 0, 0, 1);
        kittyn1_face(chr, 1, 0, 1);
    } else if (code >= 1 && code <= 3) {          /* 801DB6A4 / 6B8 / 6CC: 22, 26, 28 */
        use_hand(chr, ARM_A, TRACK_A, code == 1 ? 22 : 22 + 2 * code);
    } else if (code >= 4 && code <= 6) {          /* 801DB6E0 / 6EC / 6F8: 25, 27, 29 */
        int n = 25 + 2 * (code - 4);
        use_hand(chr, ARM_B, TRACK_B, n);
        kittyn1_set_hand(n);
    } else if (code >= 101 && code <= 106) {      /* 801DB714 .. 801DB920 */
        int place = code >= 104;
        kittyn1_face(chr, place, code - 101 - 3 * place, 0);
    }
}

/* CharOverlay_HandlerC: BAG1 801DBA84 itself (BAG1 calls it with the same arguments: chr, value, frames left). */
void kittyn1_attack(u8 *chr, int value, int frames)
{
    kittyn1_effect_attack(chr, value, frames);
}

/* CharOverlay_HandlerA: BAG1 has none (BAG2 Kitty-N's is a `jr ra` as well). */
void kittyn1_handler_a(u8 *chr)
{
    (void)chr;
}

/* CharOverlay_HandlerB: BAG1 801DC4E4. */
void kittyn1_frame(u8 *chr)
{
    kittyn1_effect_frame(chr);
}

/* Copy node `from`'s local transform (and its matrix pointer +0x28) onto node `to`. */
static void copy_transform(u8 *nodes, int from, int to)
{
    u32 *s = (u32 *)NODE(from);
    u32 *d = (u32 *)NODE(to);
    int i;

    for (i = 0; i < NODE_TRANSFORM_WORDS; i++)
        d[i] = s[i];
}

/* CharOverlay_Setup, BAG1 801DC5C0 (Confirmed; BAG2 Kitty-N's own Setup 801D6CB0 makes the same copies): the other
 * hands take the base hands' transforms (22 -> 26, 25 -> 27, 22 -> 28, 25 -> 29), then the effect state
 * (kittyn1_effect_reset: hand code 0, blink reset, boomerang off). */
void kittyn1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    copy_transform(nodes, 22, 26);
    copy_transform(nodes, 25, 27);
    copy_transform(nodes, 22, 28);
    copy_transform(nodes, 25, 29);
    kittyn1_effect_reset(chr);
}
