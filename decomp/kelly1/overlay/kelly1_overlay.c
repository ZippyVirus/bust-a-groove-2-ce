/*
 * kelly1_overlay.c -- BAG1 Kelly's character-overlay routines (Kelly (1G), roster character on BAG2 Kelly).
 *
 * NEW CE CODE: a C port of BAG1 Kelly's overlay (BAG1 USA PLAYER1E/P_KERYA1.DFS, DBI_ child 3, body
 * loaded at 801DA778, 10472 bytes, bss 412; P_KERYB1 is the same code linked at 801DDF94). Listing and
 * the BAG1 analysis: notes/kelly1_port/OVERLAY.md, notes/kelly1_port/overlay/usa_kery_p1.lst. The JP
 * overlay (extracted/BAG1_JPN/PLAYER1/P_KERYA1.DFS, body at 801D5888, 11788 bytes) has the same routines
 * and constants with different code generation (OVERLAY.md s1); USA is the source used here.
 *
 * Her overlay goes over BAG2 Kelly's (BAG2 id 4, archive rows 97 P1 / 98 P2), as Pinky's does
 * (decomp/pinky/overlay/pinky_overlay.c), so tools/kelly1_overlay.py compiles this file once per side and
 * links each routine at BAG2 Kelly's routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine            Kelly offset  exe table (indexed [side][id])   room   BAG1 Kelly (P1), BAG1 table [4]
 *   kelly1_node_map    +0x3DBC       CharOverlay_Init     0x80054964  0x228  801DB7F8 (80057EC4)
 *   kelly1_hand        +0x3FE4       CharOverlay_Event    0x800565DC  0xA8C  801DB8EC (800593B4)
 *   kelly1_frame       +0x4D24       CharOverlay_HandlerB 0x80052D78  0xF4   801DCDEC (80055924)
 *   kelly1_init        +0x4E1C       CharOverlay_Setup    0x800549FC  0xF0   801DCEC8 (80057F34)
 *   kelly1_attack      +0x4A70       CharOverlay_HandlerC 0x80056674  8      801DBD28 (80059424)
 *   (kelly1_attack.c)  +0x1E4        reached from the routines above  0x3BD8
 * HandlerA (+0x4D1C, BAG2 Kelly's `jr ra`; BAG1 has no such table) stays BAG2 Kelly's.
 *
 * Kelly (1G) is a roster character: when she binds to slot 25 (P1) / 26 (P2) her record copies BAG2 Kelly's
 * (template 4) rows of those tables, so the executable calls these at BAG2 Kelly's entry points inside
 * her own archive rows. BAG2 Kelly's attack/effect code +0x1E4..+0x3DBC is unreachable once these five are
 * replaced (proved on the bytes being patched by pinky_overlay.audit_dead_range, which tools/kelly1_overlay.py
 * reuses: same retail overlay).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not
 * runtime-tested.
 */
#include "kelly1_attack.h"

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
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes of local transform at +0x00 (BAG1 copies the same 0x2C) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;
typedef struct { u8 source, dest; } NodeCopy;

/* Each clip of her block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DB7F8: track -> node (Confirmed: immediates; = notes/frida_port_research/overlays/bag1_maps.json
 * "KERY", both costumes). BAG1 writes roots 1/2 tracks 0..23 and root 3 tracks 0..13; 255 (no node) is
 * what BAG2's loader leaves in the others (BAG1 itself writes 255 to none of them: tracks 4 and 14..17 of
 * roots 1/2 and 14.. of root 3 keep the loader's value, which is 255 in both games). Her model (BAG1
 * P_KERYA2 child 0) has 42 nodes: 0..23 the body, 24..27 her alternative hand shapes, 28..41 a second
 * set (type 4). */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 255, 4, 5, 6, 7, 8, 9, 10, 11, 12, 255, 255, 255, 255, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2); entries 11 and 13 follow her hand shapes (kelly1_hand) */
    0, 1, 2, 3, 5, 7, 9, 21, 18, 12, 19, 20, 22, 23,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 13, +0x80B = 9 (BAG1 801DB8E0/801DB8E8 write +0x36F2 = 13, +0x36F3 = 9; Confirmed).
 * +0x80C/+0x80D are BAG2-only (the executable compares those two nodes' heights, 80028370): her feet,
 * 8 and 6, the ends of the two leg chains under the root (2 -> 7 -> 8, 3 -> 5 -> 6), in the order BAG2
 * Kelly's own map uses for her legs (2 -> 6 -> 7 gives 7, 3 -> 4 -> 5 gives 5; BAG2 Kelly writes 7, 5 at
 * 801D03E4/801D03EC). Likely: from both models' link tables (OVERLAY.md s3). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {13, 9, 8, 6};

/* BAG1 init 801DCEC8: the alternative hand shapes start where the default ones are (Confirmed). */
static const NodeCopy node_copies[] __attribute__((section(".rodata.init"))) = {
    {20, 24}, {23, 25}, {20, 26}, {23, 27}, {0, 0},
};

/* CharOverlay_Init, BAG1 801DB7F8 (+ the shared clip aliasing every BAG1 port applies here). */
void kelly1_node_map(u8 *chr)
{
    void **clips = AT(chr, CHAR_CLIPS, void **);
    u16 *frames = AT(chr, CHAR_FRAMES, u16 *);
    void **events = AT(chr, CHAR_EVENTS, void **);
    const ClipAlias *a;
    int i;

    for (a = clip_alias; a->index != 0xFF; a++) {
        clips[a->index] = clips[a->source];
        events[a->index] = events[a->source];
        frames[a->index] = frames[a->source];
    }
    for (i = 0; i < 60; i++)
        chr[CHAR_TRACKS + i] = track_map[i];
    for (i = 0; i < 4; i++)
        chr[CHAR_HANDS + i] = hand_nodes[i];
}

/* Node `from` draws node `to` at its end, and root-3 track `track` animates `to` (BAG1 stores both:
 * child +0xE8 and +0x36D2 + track). */
static void hand_shape(u8 *chr, int from, int to, int track)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(nodes + from * NODE_SIZE, NODE_CHILD, u8 *) = nodes + to * NODE_SIZE;
    chr[CHAR_ROOT3 + track] = (u8)to;
}

/* CharOverlay_Event, BAG1 801DB8EC (Confirmed; jump table 801DA8FC, codes 0..0x6A, others return):
 *   1..3     left hand (node 19's child, root-3 track 11) = node 20 / 24 / 26 (BAG1 also keeps the node in
 *            801DD0A6, which her attack reads; here the attack reads node 19's child itself)
 *   4..6     right hand (node 22's child, root-3 track 13) = node 23 / 25 / 27
 *   101..103 face frame 0 / 1 / 2 at face place A, 104..106 at place B (her blink sends 104..106)
 *   0        both default hands, both face places frame 0 */
void kelly1_hand(u8 *chr, int code)
{
    switch (code) {
    case 1: hand_shape(chr, 19, 20, 11); return;
    case 2: hand_shape(chr, 19, 24, 11); return;
    case 3: hand_shape(chr, 19, 26, 11); return;
    case 4: hand_shape(chr, 22, 23, 13); return;
    case 5: hand_shape(chr, 22, 25, 13); return;
    case 6: hand_shape(chr, 22, 27, 13); return;
    case 101: case 102: case 103:
        kelly1_face(chr, 0, code - 101, 0);
        return;
    case 104: case 105: case 106:
        kelly1_face(chr, 1, code - 104, 0);
        return;
    case 0:                      /* BAG1 801DBC2C */
        hand_shape(chr, 19, 20, 11);
        hand_shape(chr, 22, 23, 13);
        kelly1_face(chr, 0, 0, 1);
        kelly1_face(chr, 1, 0, 1);
        return;
    default:
        return;
    }
}

/* CharOverlay_Setup, BAG1 801DCEC8 (Confirmed): node copies, hand code 0, blink reset, effect on. */
void kelly1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    const NodeCopy *c;
    int i;

    for (c = node_copies; c->source; c++) {
        u32 *from = (u32 *)(nodes + c->source * NODE_SIZE);
        u32 *to = (u32 *)(nodes + c->dest * NODE_SIZE);
        for (i = 0; i < NODE_TRANSFORM_WORDS; i++)
            to[i] = from[i];
    }
    kelly1_hand(chr, 0);
    kelly1_effect_reset(chr);
}

/* CharOverlay_HandlerB: BAG1 801DCDEC. GCC emits `j kelly1_effect_frame; nop`. */
void kelly1_frame(u8 *chr)
{
    kelly1_effect_frame(chr);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request (BAG1 801DBD28 takes
 * them in the same registers). 8 bytes of room: GCC emits the tail call `j kelly1_effect_attack; nop`. */
void kelly1_attack(u8 *chr, int value, int frames)
{
    kelly1_effect_attack(chr, value, frames);
}
