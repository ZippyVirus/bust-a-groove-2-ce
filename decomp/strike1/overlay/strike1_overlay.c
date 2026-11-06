/*
 * strike1_overlay.c -- BAG1 Strike's character-overlay routines (native id 24, BAG2 Strike base).
 *
 * NEW CE CODE: a C port of BAG1 Strike's overlay from the **Japanese** disc (SLPS_012.32,
 * PLAYER1/P_STRIA1.DFS DBI_ child, body 0x1532 bytes loaded at 801D5888; P_STRIB1 is the same
 * code linked at 801D9340). BAG1 Strike's code is what runs; nothing here is BAG2 Strike's. The
 * USA overlay (801DA778, body 0x1522) is another compile of the same source: same routines,
 * constants, hand codes and data (notes/strike1_port/OVERLAY.md 3); the JP-only difference the
 * user asked for lives in the model (node 28, the prop of hand code 1104), not in this code.
 *
 * BAG1 Strike's overlay goes over BAG2 Strike's (BAG2 id 1, archive rows 107 P1 / 108 P2;
 * costume-2 rows 179 / 180 carry byte-identical DBI_ children). Both of BAG2 Strike's sides are
 * builds of the same layout (15894-byte body, bss 3157, every routine at the same offset), so
 * tools/strike1_overlay.py compiles this file once per side and links each routine at BAG2
 * Strike's routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine            offset   exe table (indexed [side][id])        room   BAG1 Strike (JP P1)
 *   strike1_node_map   +0x1A78  CharOverlay_Init     0x80054964       0x428  801D6414 (80053BDC[1])
 *   strike1_hand       +0x1EA0  CharOverlay_Event    0x800565DC       0x9A0  801D66D0 (8005509C[1])
 *   strike1_attack     +0x2840  CharOverlay_HandlerC 0x80056674       0x28   801D6A2C (8005510C[1])
 *   strike1_handler_a  +0x2868  CharOverlay_HandlerA 0x80052CE0       0x8    none (BAG1 has 5 tables)
 *   strike1_frame      +0x2870  CharOverlay_HandlerB 0x80052D78       0xE8   801D6A4C (80051700[1])
 *   strike1_init       +0x2958  CharOverlay_Setup    0x800549FC       0x774  801D6B20 (80053C4C[1])
 *   (strike1_attack.c) +0x10    reached from the routines above       0x1A68
 * (USA BAG1 tables: 80057EC4, 800593B4, 80059424, 80055924, 80057F34, all at [1].)
 *
 * BAG2 Strike's own versions (read from his overlay, Confirmed by disassembly): Init (+0x1A78)
 * fills the track map +0x7CC/+0x7EA per costume and +0x80A..+0x80D (12, 8, 7, 5); Event (+0x1EA0)
 * is his hand handler (it calls his palette swaps +0x1D40/+0x1DF0, gun-point spins +0x1C80/
 * +0x1CE4 and MoveImage); HandlerC (+0x2840) swaps a1/a2 into his attack (+0x128, which calls the
 * BAG2 stage-11 hook 801E3C1C); HandlerA (+0x2868) is already `jr ra`; HandlerB (+0x2870) sends
 * hand code 0xC9/0xCA alternating every 120 frames (8006EE78), runs his gun spins and his effect
 * frame (+0x210, function-pointer table +0x30DC, stage hook 801E3C78); Setup (+0x2958) picks his
 * per-costume node numbers. With all six replaced, BAG2 Strike's code +0x10..+0x30CC, the data
 * only it reads (+0x30CC..+0x30F8, incl. that pointer table, and +0x3E10..+0x3E16) are
 * unreachable; tools/strike1_overlay.py audit_dead_range() proves it on the bytes being patched
 * and install() clears them before placing this code. His command lists and their pointer tables
 * (+0x30F8..+0x3E10, the exe's CommandTableShort/Long rows for id 1) are left as they are.
 *
 * Data: BAG1 Strike's node map 801D6414 (identical to notes/frida_port_research/overlays/
 * bag1_maps.json "STRI", read from the USA overlay), hand handler 801D66D0 and init 801D6B20
 * (node copies), and the clip aliases of the shared ROLE map (tools/build_frida_model.py ALIAS,
 * frozen ABI).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not
 * runtime-tested. Evidence and open items: notes/strike1_port/OVERLAY.md.
 */
#include "strike1_attack.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area and dancer nodes (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, Heat (BAG1)) */
#define CHAR_NODES      0x28    /* u8 *: node array (BAG1: inline at +0x14) */
#define CHAR_TRACKS     0x7CC   /* u8[30] roots 1/2 (BAG1 +0x36B4), then u8[30] root 3 */
#define CHAR_ROOT3      0x7EA   /* BAG1 +0x36D2 */
#define CHAR_HANDS      0x80A   /* u8[4], BAG1 +0x36F2.. */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */
#define NODE_SIZE       0xB0    /* BAG1 0x100 */
#define NODE_CHILD      0x98    /* BAG1 +0xE8 */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes: 40-byte local transform + the +0x28 matrix pointer */
#define LEFT_ARM        15      /* BAG1 +0x14 + 0xF00: child = the left hand in use (16/22/24) */
#define RIGHT_ARM       19      /* BAG1 +0x14 + 0x1300: child = the right hand in use (20/23/25) */
#define LEFT_TRACK      12      /* root-3 entry that animates the left hand (BAG1 +0x36DE) */
#define RIGHT_TRACK     14      /* root-3 entry that animates the right hand (BAG1 +0x36E0) */
#define GUN_LEFT        26      /* props, hung from every hand of one side by hand codes */
#define GUN_RIGHT       27
#define PROP_RIGHT      28      /* hand code 1104 (BAG1 intro dance, clip 62): the JP model's flask */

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

/* JP 801D6414: track -> node (immediates written to +0x36B4 / +0x36D2). Root-1/2 tracks 13 and
 * 17 and the tails are not written by BAG1; 255 (no node) is what BAG2's loader leaves there. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 255, 13, 14, 15, 255, 16, 17,
    18, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2); entries 12 and 14 follow the hands (strike1_hand) */
    0, 1, 2, 3, 4, 6, 8, 18, 14, 11, 13, 15, 16, 19, 20,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (head), +0x80B = 8 (JP 801D64EC/801D64F4 write +0x36F2 = 12, +0x36F3 = 8).
 * +0x80C/+0x80D are BAG2-only (the executable compares those two nodes' heights, 80028370): his
 * feet 7 and 5, the values BAG2 Strike's own Init writes (801CE16C) (Confirmed for this skeleton:
 * BAG1 and BAG2 Strike share nodes 0..21). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

/* JP 801D6B20: the alternative hands start from the default ones (16 -> 22, 20 -> 23, 16 -> 24,
 * 20 -> 25) and the props from the gun points (17 -> 26, 21 -> 27, 21 -> 28); 0x2C bytes each,
 * so a prop shares its gun point's +0x28 rotation matrix (the spins turn it). */
static const NodeCopy node_copies[] __attribute__((section(".rodata.init"))) = {
    {16, 22}, {20, 23}, {16, 24}, {20, 25}, {17, 26}, {21, 27}, {21, 28}, {0, 0},
};

/* The three hands of each side (the one in use is the arm's child), in hand-code order. */
static const u8 hands[2][3] __attribute__((section(".rodata.map"))) = {{16, 22, 24}, {20, 23, 25}};

/* CharOverlay_Init, JP 801D6414 (+ the shared clip aliasing every BAG1 port applies here). */
void strike1_node_map(u8 *chr)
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

/* Hand codes 1-3 / 4-6: hand k of side `right` becomes the arm's child, and the root-3 track
 * that animates the hand is retargeted with it (JP 801D6814..801D6880). */
static inline __attribute__((always_inline)) void hand_pick(u8 *chr, int right, int k)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    int node = hands[right][k];

    AT(nodes + (LEFT_ARM + 4 * right) * NODE_SIZE, NODE_CHILD, u8 *) = nodes + node * NODE_SIZE;
    chr[CHAR_ROOT3 + LEFT_TRACK + 2 * right] = (u8)node;
}

/* Hand codes 1100-1104: every hand of one side holds `prop` (a gun or the flask), or nothing
 * (prop 0) (JP 801D6884..801D68C8). */
static inline __attribute__((always_inline)) void hand_hold(u8 *chr, int right, int prop)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    int k;

    for (k = 0; k < 3; k++)
        AT(nodes + hands[right][k] * NODE_SIZE, NODE_CHILD, u8 *) = prop ? nodes + prop * NODE_SIZE : 0;
}

/* CharOverlay_Event, JP 801D66D0 (a compare tree; any other code returns). Codes 0-6 pick the
 * hands, 1100-1104 hang the props, 1110-1113 swap the palettes on CLUT rows 8 / 9, 1114-1117
 * start / stop the gun spins, 1120 / 1121 fire one gun without impact. Code 0 puts everything
 * back. */
void strike1_hand(u8 *chr, int code)
{
    switch (code) {
    case 0:                              /* JP 801D699C */
        hand_pick(chr, 0, 0);
        hand_pick(chr, 1, 0);
        hand_hold(chr, 0, 0);
        hand_hold(chr, 1, 0);
        strike1_palette(chr, 0, 0);
        strike1_palette(chr, 1, 0);
        strike1_spin(chr, 0, 0);
        strike1_spin(chr, 1, 0);
        return;
    case 1: case 2: case 3:
        hand_pick(chr, 0, code - 1);
        return;
    case 4: case 5: case 6:
        hand_pick(chr, 1, code - 4);
        return;
    case 1100:                           /* 0x44C: guns in the left hands */
        hand_hold(chr, 0, GUN_LEFT);
        return;
    case 1101:                           /* 0x44D */
        hand_hold(chr, 0, 0);
        return;
    case 1102:                           /* 0x44E: guns in the right hands */
        hand_hold(chr, 1, GUN_RIGHT);
        return;
    case 1103:                           /* 0x44F */
        hand_hold(chr, 1, 0);
        return;
    case 1104:                           /* 0x450: the flask in the right hands (JP model) */
        hand_hold(chr, 1, PROP_RIGHT);
        return;
    case 1110: case 1111:                /* 0x456 / 0x457: row 10 / 11 over CLUT row 8 */
        strike1_palette(chr, 0, 1111 - code);
        return;
    case 1112: case 1113:                /* 0x458 / 0x459: row 10 / 12 over CLUT row 9 */
        strike1_palette(chr, 1, 1113 - code);
        return;
    case 1114: case 1115:                /* 0x45A / 0x45B: spin gun point 17 on / off */
        strike1_spin(chr, 0, 1115 - code);
        return;
    case 1116: case 1117:                /* 0x45C / 0x45D: spin gun point 21 on / off */
        strike1_spin(chr, 1, 1117 - code);
        return;
    case 1120: case 1121:                /* 0x460 / 0x461: one shot, gun 1 / gun 0 */
        shot_one(chr, 1121 - code);
        return;
    default:
        return;
    }
}

/* CharOverlay_Setup, JP 801D6B20: palettes to redraw, node copies, hand code 0, shots reset. */
void strike1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    const NodeCopy *c;
    int i;

    strike1_palette_reset();
    for (c = node_copies; c->source; c++) {
        u32 *from = (u32 *)(nodes + c->source * NODE_SIZE);
        u32 *to = (u32 *)(nodes + c->dest * NODE_SIZE);
        for (i = 0; i < NODE_TRANSFORM_WORDS; i++)
            to[i] = from[i];
    }
    strike1_hand(chr, 0);
    shot_reset();
}

/* CharOverlay_HandlerB: JP 801D6A4C. GCC emits `j strike1_tick; nop`. */
void strike1_frame(u8 *chr)
{
    strike1_tick(chr);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request. BAG1's
 * wrapper 801D6A2C passes the frames (`jal 801D5B8C; move a1, a2`) to a routine that reads
 * neither: every attack event fires both guns (his clip 63 has five, value 1). */
void strike1_attack(u8 *chr, int value, int frames)
{
    (void)value;
    (void)frames;
    shots_both(chr);
}

/* CharOverlay_HandlerA: BAG2 Strike's is already an empty return; BAG1 has no such table. */
void strike1_handler_a(u8 *chr)
{
    (void)chr;
}
