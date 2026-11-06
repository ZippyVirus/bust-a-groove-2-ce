/*
 * bdog_overlay.c -- BAG1 Burger Dog's character-overlay routines (roster id 32, BAG2 Heat base).
 *
 * NEW CE CODE: a C port of BAG1 Burger Dog's overlay (BAG1 USA PLAYER1E/P_SHOPA1.DFS, DBI_ child, body
 * loaded at 801DA778; P_SHOPB1 is the same code linked at 801DDF94). Decompilation and the comparison
 * with Hamm's overlay: notes/bdog_port/bag1_bdog_overlay.c, notes/bdog_port/OVERLAY_DIFF.md.
 *
 * His overlay goes over BAG2 Heat's (BAG2 id 0, archive rows 93 P1 / 94 P2), whose two sides share
 * one layout, so tools/bdog_overlay.py compiles this file once per side and links each routine at
 * BAG2 Heat's routine address (bases 801CC510 / 801D3B64), as tools/heat1_overlay.py does:
 *
 *   routine          offset   exe table (indexed [side][id])        room   BAG1 Burger Dog (P1)
 *   bdog_node_map    +0x2DE0  CharOverlay_Init     0x80054964       0x1FC  801DA7C8 (80057EC4[13])
 *   bdog_hand        +0x2FDC  CharOverlay_Event    0x800565DC       0x8F8  801DA84C (800593B4[13])
 *   bdog_attack      +0x38D4  CharOverlay_HandlerC 0x80056674       0x28   801DAAE4 (80059424[13])
 *   bdog_handler_a   +0x3B80  CharOverlay_HandlerA 0x80052CE0       0x8    none (BAG1 has 5 tables)
 *   bdog_frame       +0x3B88  CharOverlay_HandlerB 0x80052D78       0xF8   801DAD48 (80055924[13])
 *   bdog_init        +0x3C80  CharOverlay_Setup    0x800549FC       0x46C  801DB064 (80057F34[13])
 *   (bdog_burger.c)  +0x4     reached from the routines above       0x2DDC
 *
 * His slot (id 25 for P1, 26 for P2) copies BAG2 Heat's rows of those tables (template 0), so the
 * executable calls these at Heat's entry points. BAG2 Heat's own code there and below is dead once
 * all six are replaced (heat1_overlay.audit_dead_range proves it on the bytes being patched).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not
 * runtime-tested.
 */
#include "bdog_burger.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, decomp/heat1/overlay/heat1_overlay.c) */
#define CHAR_TRACKS     0x7CC   /* u8[30] roots 1/2 (BAG1 +0x36B4), then u8[30] root 3 (BAG1 +0x36D2) */
#define CHAR_HANDS      0x80A   /* u8[4], BAG1 +0x36F2.. */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DA7C8: track -> node (Confirmed). His model has 18 nodes, his clips 19 tracks. BAG1 writes
 * only roots 1/2 tracks 0..10 and root 3 tracks 0..5; 255 (no node) is what BAG2's loader leaves in
 * the others, as in heat1_overlay.c. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 8, 9, 10, 11, 12, 13, 16, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 2, 3, 10, 9, 8, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 8 (his head: effects aimed at him), +0x80B = 4 (BAG1 801DA7C8 writes +0x36F2 = 8, +0x36F3
 * = 4). +0x80C/+0x80D are BAG2-only (the executable compares those two nodes' heights, 80028370):
 * his feet, nodes 2 and 3, the two leaves under the root (Likely: the model's link table, node 0 ->
 * 1, 2, 3; 1 -> 4 -> 5, 6, 7 carry the head and hands; notes/bdog_port/bag1_bdog_overlay.c). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {8, 4, 2, 3};

/* CharOverlay_Init, BAG1 801DA7C8 (+ the shared clip aliasing every BAG1 port applies here). */
void bdog_node_map(u8 *chr)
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

/* CharOverlay_Event, BAG1 801DA84C (Confirmed). No hand swaps (no codes 1..6): the burger is always in
 * node 10, the other hand is node 9. 0x65..0x67 show eye frame 0/1/2 (sent by his blink); 0x514/0x515
 * hide / show the hot dog in his left hand (node 9), 0x516/0x517 in his right (node 10; his clips
 * send only 0x515/0x514, clip 62). Code 0 opens the eye and hides both hot dogs. Any other code
 * returns. */
void bdog_hand(u8 *chr, int code)
{
    switch (code) {
    case 0x65: case 0x66: case 0x67:
        bdog_eye(chr, code - 0x65, 0);
        return;
    case 0x514: case 0x515:
        bdog_hot_dog(0, code - 0x514);
        return;
    case 0x516: case 0x517:
        bdog_hot_dog(1, code - 0x516);
        return;
    case 0:                      /* BAG1 801DAA4C: unconditional, frame 0 */
        bdog_eye(chr, 0, 1);
        bdog_hot_dog(0, 0);
        bdog_hot_dog(1, 0);
        return;
    default:
        return;
    }
}

/* CharOverlay_Setup, BAG1 801DB064 (Confirmed): hand code 0, blink reset, burger reset. No node copies
 * (Hamm copies 15->19, 18->20, 15->21, 18->22 here, for his hand swaps). */
void bdog_init(u8 *chr)
{
    bdog_hand(chr, 0);
    bdog_effect_reset(chr);
}

/* CharOverlay_HandlerB: BAG1 801DAD48. GCC emits `j bdog_effect_frame; nop`. */
void bdog_frame(u8 *chr)
{
    bdog_effect_frame(chr);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request (BAG1 801DAAE4
 * takes them in the same registers, the same instructions as Hamm's 801DAC14). */
void bdog_attack(u8 *chr, int value, int frames)
{
    burger_attack(chr, value, frames);
}

/* CharOverlay_HandlerA: BAG2 Heat's is already an empty return; BAG1 has no such table. */
void bdog_handler_a(u8 *chr)
{
    (void)chr;
}
