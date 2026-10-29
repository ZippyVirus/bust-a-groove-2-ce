/*
 * gaso_overlay.c -- Gas-O's character-overlay routines (native id 22, Bi-O base).
 *
 * Gas-O's overlay is Bi-O's (BAG2 id 9, archive rows 87/88, costume-2 rows 159/160 carry
 * byte-identical DBI_ children) with all six routines the executable enters replaced.
 * Bi-O's two sides are different builds: P2 (13480 B) is P1 (23988 B) without P1's extra
 * prefix code (+0x80..+0xBEC, unreachable) and with less data, so every P1 offset is the P2
 * offset + 0xB88. tools/gaso_overlay.py compiles this file once per side and links each
 * routine at Bi-O's routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine         P2 / P1 offset    exe table (indexed [side][id])        room
 *   gaso_node_map   +0x2150 / +0x2CD8 CharOverlay_Init     0x80054964        0x108
 *   gaso_hand       +0x2258 / +0x2DE0 CharOverlay_Event    0x800565DC        0x26C
 *   gaso_attack     +0x24C4 / +0x304C CharOverlay_HandlerC 0x80056674        0x28
 *   gaso_handler_a  +0x24EC / +0x3074 CharOverlay_HandlerA 0x80052CE0        0x20
 *   gaso_frame      +0x250C / +0x3094 CharOverlay_HandlerB 0x80052D78        0x20
 *   gaso_init       +0x252C / +0x30B4 CharOverlay_Setup    0x800549FC        0x1F4
 *   (gaso_attack.c) +0x64   / +0xBEC  reached from the routines above       0x20EC
 *
 * Bi-O's own versions (read from his overlay, Confirmed by disassembly): Init fills the
 * track map +0x7CC/+0x7EA and +0x80A..+0x80D from immediates; Event is his hand handler
 * (codes 0-6, 0x385-0x387, 0x76C-0x76E, 0x776-0x782, with his head-throw and mode calls
 * 800976AC..); HandlerC swaps its arguments into his head-throw attack (+0x498); HandlerA
 * runs his head/hair update (+0x178), HandlerB his per-frame effect (+0x934); Setup copies
 * node transforms, calls Event(0) and resets his effect state. With all six replaced, his
 * code +0x64..+0x2150 is unreachable; Gas-O's effect (gaso_attack.c) is linked there and
 * its state in the overlay bss. Proof: tools/gaso_overlay.py audit_dead_range(). HandlerA
 * has no BAG1 counterpart (BAG1 has five per-id tables) and returns at once.
 *
 * Data: BAG1 Gas-O's node map (BAG1 801DA7BC; notes/frida_port_research/overlays/bag1_maps.json
 * "GAS_"), his hand handler 801DA8B0 and init 801DB078 (node copies), and the clip aliases of
 * the shared ROLE map (tools/build_frida_model.py ALIAS).
 */
#include "gaso_attack.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area and dancer nodes (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4) */
#define CHAR_NODES      0x28    /* u8 *: node array */
#define CHAR_TRACKS     0x7CC   /* u8[30]: clip track -> node (roots 1/2), then u8[30] root 3 */
#define CHAR_ROOT3      0x7EA   /* BAG1 +0x36D2 */
#define CHAR_HANDS      0x80A   /* u8[4], BAG1 +0x36F2.. */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */
#define NODE_SIZE       0xB0
#define NODE_SIBLING    0x94    /* BAG1 +0xE4 */
#define NODE_CHILD      0x98    /* BAG1 +0xE8 */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes of local transform at +0x00 */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;
typedef struct { u8 source, dest; } NodeCopy;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices
 * borrow its pointers (sources come first, so nothing is overwritten). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DA7BC: track -> node. Root-1/2 track 12 and the tails are not written by BAG1;
 * 255 (no node) is what BAG2's loader leaves there. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 255, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2); entries 11 and 13 follow the hands (gaso_hand) */
    0, 1, 2, 3, 4, 6, 8, 17, 14, 11, 15, 16, 18, 19,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 13 (head: effects aimed at him), +0x80B = 8 (BAG1 +0x36F2/+0x36F3). +0x80C/+0x80D
 * are BAG2-only (the executable compares those two nodes' heights, 80028370): his feet 7 and
 * 5, as in the shared Frida/Hamm/Pinky map (his tracks 0-11 drive nodes 0-11 like theirs). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {13, 8, 7, 5};

/* BAG1 801DB078: alternative hands and head start from the default ones. */
static const NodeCopy node_copies[] __attribute__((section(".rodata.init"))) = {
    {16, 20}, {19, 23}, {16, 21}, {19, 24}, {19, 26}, {12, 25}, {16, 22}, {0, 0},
};

void gaso_hand(u8 *chr, int code);

void gaso_node_map(u8 *chr)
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

static void link_child(u8 *nodes, int parent, int node)
{
    AT(nodes + parent * NODE_SIZE, NODE_CHILD, u8 *) = nodes + node * NODE_SIZE;
}

/* BAG1 801DA8B0. Codes 0-3 / 0x76D pick node 15's child (one hand), 4-6 / 0x76C node 18's
 * (the other); the root-3 track that animates that hand is retargeted with it (BAG1
 * +0x36DD/+0x36DF = BAG2 +0x7F5/+0x7F7, as Bi-O's own handler does). 4-6 also restore the
 * head (node 11's sibling 12); 0x76C swaps it for node 25. 0x76E starts the gas jets. */
void gaso_hand(u8 *chr, int code)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    int a = -1, b = -1, head = -1;

    switch (code) {
    case 0: a = 16; b = 19; head = 12; break;
    case 1: a = 16; break;
    case 2: a = 20; break;
    case 3: a = 21; break;
    case 4: b = 19; head = 12; break;
    case 5: b = 23; head = 12; break;
    case 6: b = 24; head = 12; break;
    case 0x76C: b = 26; head = 25; break;
    case 0x76D: a = 22; break;
    case 0x76E: gas_puffs_start(chr); return;
    default: return;
    }
    if (a >= 0) {
        link_child(nodes, 15, a);
        chr[CHAR_ROOT3 + 11] = a;
    }
    if (b >= 0) {
        link_child(nodes, 18, b);
        chr[CHAR_ROOT3 + 13] = b;
    }
    if (head >= 0)
        AT(nodes + 11 * NODE_SIZE, NODE_SIBLING, u8 *) = nodes + head * NODE_SIZE;
}

/* Setup (exe CharOverlay_Setup), BAG1 801DB078. */
void gaso_init(u8 *chr)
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
    gaso_hand(chr, 0);
    gas_reset();
}

/* Per-frame hook (exe CharOverlay_HandlerB): BAG1 801DAF54. GCC emits `j gas_frame; nop`. */
void gaso_frame(u8 *chr)
{
    gas_frame(chr);
}

/* Attack wrapper (exe CharOverlay_HandlerC): a0 character, a1 event value, a2 frames left in
 * the request (Bi-O's wrapper swaps a1/a2 for his own routine; BAG1's takes value, frames). */
void gaso_attack(u8 *chr, int value, int frames)
{
    gas_attack(chr, value, frames);
}

/* CharOverlay_HandlerA: Bi-O's head/hair update; BAG1 Gas-O has none. */
void gaso_handler_a(u8 *chr)
{
    (void)chr;
}
