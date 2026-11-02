/*
 * heat1_overlay.c -- BAG1 Heat's character-overlay routines (native id 23, BAG2 Heat base).
 *
 * NEW CE CODE: a C port of BAG1 Heat's overlay (BAG1 USA PLAYER1E/P_HEATA1.DFS, DBI_ child,
 * body loaded at 801DA778; P_HEATB1 is the same code linked at 801DDF94). BAG1 Heat's code is
 * what runs; nothing here is BAG2 Heat's.
 *
 * BAG1 Heat's overlay goes over BAG2 Heat's (BAG2 id 0, archive rows 93 P1 / 94 P2; costume-2
 * rows 165 / 166 carry byte-identical DBI_ children). Both of BAG2 Heat's sides are builds of
 * the same layout (20032-byte body, bss 5630, every routine at the same offset), so
 * tools/heat1_overlay.py compiles this file once per side and links each routine at BAG2
 * Heat's routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine          offset   exe table (indexed [side][id])        room   BAG1 Heat (P1)
 *   heat1_node_map   +0x2DE0  CharOverlay_Init     0x80054964       0x1FC  801DC1A8 (80057EC4[0])
 *   heat1_hand       +0x2FDC  CharOverlay_Event    0x800565DC       0x8F8  801DC29C (800593B4[0])
 *   heat1_attack     +0x38D4  CharOverlay_HandlerC 0x80056674       0x28   801DC6A8 (80059424[0])
 *   heat1_handler_a  +0x3B80  CharOverlay_HandlerA 0x80052CE0       0x8    none (BAG1 has 5 tables)
 *   heat1_frame      +0x3B88  CharOverlay_HandlerB 0x80052D78       0xF8   801DC7EC (80055924[0])
 *   heat1_init       +0x3C80  CharOverlay_Setup    0x800549FC       0x46C  801DC894 (80057F34[0])
 *   (heat1_attack.c) +0x4     reached from the routines above       0x2DDC
 *
 * BAG2 Heat's own versions (read from his overlay, Confirmed by disassembly): Init (+0x2DE0)
 * fills the track map +0x7CC/+0x7EA and +0x80A..; Event (+0x2FDC) is his hand handler (codes
 * 0-6, 0x65-0x6A blink, 0xC9/0xCA, 0x12D-0x130, 0x385-0x387, 0x3E8/0x3E9); HandlerC (+0x38D4)
 * swaps a1/a2 into his fire attack (+0x18C); HandlerA (+0x3B80) is already `jr ra`; HandlerB
 * (+0x3B88) runs his hair-flicker hand codes, his blink (+0x38FC) and his fire/hair effects
 * (+0x624, +0x27EC); Setup (+0x3C80) copies node transforms per costume, calls Event(0), the
 * blink reset and his effect resets (+0xA4, +0x2778). With all six replaced, BAG2 Heat's code
 * +0x4..+0x40EC and the eight data bytes only it reads (+0x40EC..+0x40FC) are unreachable;
 * tools/heat1_overlay.py audit_dead_range() proves it on the bytes being patched and install()
 * clears it before placing this code. His data from +0x40FC (the command lists the exe's
 * CommandTableShort/Long rows for id 0 point at, +0x4AC8..+0x4DC4) is left as it is.
 *
 * Data: BAG1 Heat's node map 801DC1A8 (notes/frida_port_research/overlays/bag1_maps.json
 * "HEAT"), hand handler 801DC29C and init 801DC894 (node copies), and the clip aliases of the
 * shared ROLE map (tools/build_frida_model.py ALIAS, frozen ABI).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not
 * runtime-tested. Evidence and open items: notes/heat1_port/OVERLAY.md.
 */
#include "heat1_attack.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area and dancer nodes (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, Gas-O) */
#define CHAR_NODES      0x28    /* u8 *: node array (BAG1: inline at +0x14) */
#define CHAR_TRACKS     0x7CC   /* u8[30] roots 1/2 (BAG1 +0x36B4), then u8[30] root 3 */
#define CHAR_ROOT3      0x7EA   /* BAG1 +0x36D2 */
#define CHAR_HANDS      0x80A   /* u8[4], BAG1 +0x36F2.. */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */
#define NODE_SIZE       0xB0    /* BAG1 0x100 */
#define NODE_CHILD      0x98    /* BAG1 +0xE8 */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes of local transform at +0x00 (BAG1 the same) */
#define LEFT_ARM        15      /* BAG1 +0x14 + 0xF00: child = the hand in use (16/20/21) */
#define RIGHT_ARM       18      /* BAG1 +0x14 + 0x1200: child = the hand in use (19/22/23) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;
typedef struct { u8 source, dest; } NodeCopy;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices borrow
 * its pointers (sources come first, so nothing is overwritten). build_frida_model.ALIAS. */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DC1A8: track -> node (immediates written to +0x36B4 / +0x36D2). Root-1/2 track 13
 * and the tails are not written by BAG1; 255 (no node) is what BAG2's loader leaves there. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 255, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2); entries 11 and 13 follow the hands (heat1_hand) */
    0, 1, 2, 3, 4, 6, 8, 17, 14, 11, 15, 16, 18, 19,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (head: effects aimed at him), +0x80B = 8 (BAG1 801DC288/801DC28C write +0x36F2 =
 * 12, +0x36F3 = 8). +0x80C/+0x80D are BAG2-only (the executable compares those two nodes'
 * heights, 80028370): his feet 7 and 5, as the shared Frida/Hamm/Pinky/Gas-O map (Likely). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

/* BAG1 801DC894: the alternative hands start from the default ones (16 -> 20, 19 -> 22,
 * 16 -> 21, 19 -> 23; 0x2C bytes each). */
static const NodeCopy node_copies[] __attribute__((section(".rodata.init"))) = {
    {16, 20}, {19, 22}, {16, 21}, {19, 23}, {0, 0},
};

/* CharOverlay_Init, BAG1 801DC1A8 (+ the shared clip aliasing every BAG1 port applies here). */
void heat1_node_map(u8 *chr)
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

/* CharOverlay_Event, BAG1 801DC29C (jump table 801DA794, 107 entries; any other code returns).
 * Codes 1-3 pick node 15's child (left hand 16/20/21), 4-6 node 18's (right hand 19/22/23); the
 * root-3 track that animates that hand is retargeted with it (BAG1 +0x36DD / +0x36DF = BAG2
 * +0x7F5 / +0x7F7). Code 0 restores both hands and opens both eyes. Codes 101-103 / 104-106 show
 * eye frame 0/1/2 of the left / right eye (sent by his blink, heat1_blink). */
void heat1_hand(u8 *chr, int code)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    int a = -1, b = -1;

    switch (code) {
    case 0:
        a = 16;
        b = 19;
        break;
    case 1: a = 16; break;
    case 2: a = 20; break;
    case 3: a = 21; break;
    case 4: b = 19; break;
    case 5: b = 22; break;
    case 6: b = 23; break;
    case 101: case 102: case 103:
        heat1_eye(chr, 0, code - 101, 0);
        return;
    case 104: case 105: case 106:
        heat1_eye(chr, 1, code - 104, 0);
        return;
    default:
        return;
    }
    if (a >= 0) {
        AT(nodes + LEFT_ARM * NODE_SIZE, NODE_CHILD, u8 *) = nodes + a * NODE_SIZE;
        chr[CHAR_ROOT3 + 11] = a;
    }
    if (b >= 0) {
        AT(nodes + RIGHT_ARM * NODE_SIZE, NODE_CHILD, u8 *) = nodes + b * NODE_SIZE;
        chr[CHAR_ROOT3 + 13] = b;
    }
    if (code == 0) {             /* BAG1 801DC5B4..801DC688: both eyes open, unconditionally */
        heat1_eye(chr, 0, 0, 1);
        heat1_eye(chr, 1, 0, 1);
    }
}

/* CharOverlay_Setup, BAG1 801DC894: node copies, hand code 0, blink reset, effect reset. */
void heat1_init(u8 *chr)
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
    heat1_hand(chr, 0);
    heat1_blink(chr, -1);
    fire_reset();
}

/* CharOverlay_HandlerB: BAG1 801DC7EC. GCC emits `j fire_frame; nop`. */
void heat1_frame(u8 *chr)
{
    fire_frame(chr);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request. BAG1's
 * wrapper 801DC6A8 drops the value and passes the frames (`jal 801DAA10; move a1, a2`): every
 * attack event launches a fire column, whatever its value (his clip 63 has one, value 1). */
void heat1_attack(u8 *chr, int value, int frames)
{
    (void)value;
    fire_launch(chr, frames);
}

/* CharOverlay_HandlerA: BAG2 Heat's is already an empty return; BAG1 has no such table. */
void heat1_handler_a(u8 *chr)
{
    (void)chr;
}
