/*
 * shorty1_overlay.c -- BAG1 Shorty's character-overlay routines (Shorty (1G), roster character on BAG2 Shorty).
 *
 * NEW CE CODE: a C port of BAG1 Shorty's overlay (BAG1 USA PLAYER1E/P_SYOWA1.DFS, DBI_ child 3, body loaded
 * at 801DA778, 11660 bytes, bss 1226; P_SYOWB1 is the same code linked at 801DDF94). Listing and the BAG1
 * analysis: notes/shorty1_port/OVERLAY.md, notes/shorty1_port/research/usa_syow_p1.lst.
 *
 * Her overlay goes over BAG2 Shorty's (BAG2 id 5, archive rows 105 P1 / 106 P2; 177/178 hold the same DBI_),
 * so tools/shorty1_overlay.py compiles this file once per side and links each routine at BAG2 Shorty's
 * routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine              offset  exe table / caller (indexed [side][id])   BAG1 Shorty (P1), BAG1 table [5]
 *   shorty1_node_map     +0x2624 CharOverlay_Init     0x80054964            801DA8FC (80057EC4)
 *   shorty1_hand         +0x28E0 CharOverlay_Event    0x800565DC            801DAA9C (800593B4)
 *   shorty1_attack       +0x3198 CharOverlay_HandlerC 0x80056674            801DB00C (80059424)
 *   shorty1_hair_spring  +0x396C exe 8002C1EC (id-5 pose branch, direct)    801DC6F4 (exe 80031194, direct)
 *   shorty1_frame        +0x4430 CharOverlay_HandlerB 0x80052D78            801DCFA8 (80055924)
 *   shorty1_init         +0x4584 CharOverlay_Setup    0x800549FC            801DD2C0 (80057F34)
 *   shorty1_columbo_*    +0x282C / +0x4410: BAG2's direct calls for an id-12 (Columbo) second actor on side 0
 *                        (exe 800308D8, 8002C0D4); `jr ra` stubs (see below)
 *   (shorty1_attack.c, shorty1_hair.c helpers) +0x184.., the effect block
 * HandlerA (+0x4408, BAG2 Shorty's `jr ra`; BAG1 has no such table) stays BAG2 Shorty's.
 *
 * Not ported: BAG1 801DA9F0 is the node map of BAG1 id 12 (Columbo), which BAG1's executable calls directly
 * for an id-12 actor (800392B8); it lives in Shorty's overlay because Columbo is her second actor. He is not
 * created for a roster character (shorty1_attack.c), so his routines are not needed.
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not
 * runtime-tested.
 */
#include "shorty1_attack.h"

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
#define NODE_SIBLING    0x94    /* u8 *: next node drawn beside this one (BAG1 +0xE4) */
#define NODE_CHILD      0x98    /* u8 *: child node drawn at this node (BAG1 +0xE8) */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes of local transform at +0x00 (BAG1 copies +0x00..+0x27 and +0x28) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of her block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DA8FC: track -> node (Confirmed: immediates; = notes/frida_port_research/overlays/bag1_maps.json
 * "SYOW", both costumes). BAG1 writes roots 1/2 tracks 0..12 and 15..20 and root 3 tracks 0..13; 255 (no
 * node) is what BAG2's loader leaves in the others. Her model (BAG1 P_SYOWA2 child 0) has 41 nodes: 0..20
 * the body (12 the head, 13/14 her pigtails), 21..26 the body with Columbo on her (21/22 stand in for 1/8,
 * 25/26 for 9/10, 23/24 Columbo; shorty1_init), 27..40 a second set. Root-3 tracks 1 and 6 follow
 * Columbo's place (hand codes 0x10000/0x10001). */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 255, 255, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 1, 3, 2, 6, 4, 8, 18, 15, 11, 13, 14, 16, 19,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (the head, which other dancers' effects aim at), +0x80B = 8 (BAG1 801DA9DC/801DA9E0 write
 * +0x36F2 = 12, +0x36F3 = 8; Confirmed). +0x80C/+0x80D are BAG2-only (the executable compares those two
 * nodes' heights, 80028370): her feet, 7 and 5, the ends of the two leg chains under the root (2 -> 6 -> 7,
 * 3 -> 4 -> 5). BAG2 Shorty's own model has the same leg chains and her map writes 7, 5 (801CED20/801CED24;
 * Confirmed). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

/* Shared by her node map and Columbo's; linked into the effect block (the tool's `*shorty1_overlay.o(.text*)`),
 * so both entries stay at the start of their own blocks. */
__attribute__((noinline)) static void clip_aliases(u8 *chr);

/* CharOverlay_Init, BAG1 801DA8FC (+ the shared clip aliasing every BAG1 port applies here). */
void shorty1_node_map(u8 *chr)
{
    int i;

    clip_aliases(chr);
    for (i = 0; i < 60; i++)
        chr[CHAR_TRACKS + i] = track_map[i];
    for (i = 0; i < 4; i++)
        chr[CHAR_HANDS + i] = hand_nodes[i];
}

/* The shared clip aliasing of every BAG1 port, for one actor's clip tables. BAG2's loaders (main actor 80030A4C,
 * companion 80030704) both build the tables with Clip_* 800123E8 / 80012418 / 80012490, which leave an empty slot
 * of the clip block with a null clip, null event list and 0 frames. */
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

/* Hand codes 0x10000 / 0x10001 (BAG1 801DADC0 / 801DADD8): the root's child is node 21 (her body with
 * Columbo) or node 1 (without), root-3 tracks 1 and 6 and +0x80B follow (21, 22 / 1, 8). Only BAG1's own
 * code sends them (init, Columbo's jump); clip events are 16-bit. */
static void columbo_seat(u8 *chr, int on)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(nodes, NODE_CHILD, u8 *) = nodes + (on ? 21 : 1) * NODE_SIZE;
    chr[CHAR_ROOT3 + 1] = (u8)(on ? 21 : 1);
    chr[CHAR_ROOT3 + 6] = (u8)(on ? 22 : 8);
    chr[CHAR_HANDS + 1] = (u8)(on ? 22 : 8);
}

/* CharOverlay_Event, BAG1 801DAA9C (Confirmed; codes not listed return):
 *   0         face place A and B frame 0 (redrawn)
 *   101..103  face place A (her eyes) frame 0 / 1 / 2 (her blink A sends them)
 *   107..109  face place B frame 0 / 1 / 2 (blink B)
 *   1500      Columbo jumps off her (her clip 44 sends it; BAG1 801DAED0)
 *   0x10000 / 0x10001  Columbo on / off her body */
void shorty1_hand(u8 *chr, int code)
{
    switch (code) {
    case 0:                      /* BAG1 801DADF4 */
        shorty1_face(chr, 0, 0, 1);
        shorty1_face(chr, 1, 0, 1);
        return;
    case 101: case 102: case 103:
        shorty1_face(chr, 0, code - 101, 0);
        return;
    case 107: case 108: case 109:
        shorty1_face(chr, 1, code - 107, 0);
        return;
    case 1500:
        shorty1_columbo_release(chr);
        return;
    case 0x10000:
        columbo_seat(chr, 1);
        return;
    case 0x10001:
        columbo_seat(chr, 0);
        return;
    default:
        return;
    }
}

/* Copy node `from`'s local transform onto node `to` (BAG1 copies +0x00..+0x27, then +0x28). */
static void copy_transform(u8 *nodes, int from, int to)
{
    u32 *s = (u32 *)(nodes + from * NODE_SIZE);
    u32 *d = (u32 *)(nodes + to * NODE_SIZE);
    int i;

    for (i = 0; i < NODE_TRANSFORM_WORDS; i++)
        d[i] = s[i];
}

#define NODE(n) (nodes + (n) * NODE_SIZE)

/* CharOverlay_Setup, BAG1 801DD2C0 (Confirmed): the Columbo body (21..26) takes the plain body's transforms
 * and links (21 = 1 with child 22, 22 = 8 with child 23, 25 = 9 beside 26, 26 = 10), Columbo on (hand code
 * 0x10000), then the effect state (shorty1_effect_reset: Columbo's actor off, hand code 0, blinks, waves). */
void shorty1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(NODE(21), NODE_CHILD, u8 *) = NODE(22);
    AT(NODE(21), NODE_SIBLING, u8 *) = AT(NODE(1), NODE_SIBLING, u8 *);
    copy_transform(nodes, 1, 21);
    AT(NODE(22), NODE_CHILD, u8 *) = NODE(23);
    copy_transform(nodes, 8, 22);
    AT(NODE(25), NODE_SIBLING, u8 *) = NODE(26);
    AT(NODE(25), NODE_CHILD, u8 *) = AT(NODE(9), NODE_CHILD, u8 *);
    copy_transform(nodes, 9, 25);
    AT(NODE(26), NODE_CHILD, u8 *) = AT(NODE(10), NODE_CHILD, u8 *);
    AT(NODE(26), NODE_SIBLING, u8 *) = AT(NODE(10), NODE_SIBLING, u8 *);
    copy_transform(nodes, 10, 26);
    shorty1_hand(chr, 0x10000);
    shorty1_effect_reset(chr);
}

/* CharOverlay_HandlerB: BAG1 801DCFA8. GCC emits `j shorty1_effect_frame; nop`. */
void shorty1_frame(u8 *chr)
{
    shorty1_effect_frame(chr);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request (BAG1 801DB00C takes
 * them in the same registers). GCC emits the tail call `j shorty1_effect_attack; nop`. */
void shorty1_attack(u8 *chr, int value, int frames)
{
    shorty1_effect_attack(chr, value, frames);
}

/* BAG2's direct calls for an id-12 second actor on side 0 (Columbo: node map 801CED3C from exe 800308D8,
 * pose hook 801D0920 from 8002C0D4) land in this overlay. No such actor exists for a roster character; if
 * one ever did, these return instead of running into other code. NEW CE code (no BAG1 counterpart). */
/* BAG1 801DA9F0 (Columbo's node map; BAG1's executable calls it for id 12 at 800392B8, BAG2's companion loader
 * Actor_LoadCompanion 80030704 calls +0x282C directly). BAG1 +0x36B4 -> BAG2 +0x7CC, +0x36D2 -> +0x7EA,
 * +0x36F2/3 -> +0x80A/B; +0x80C/D (BAG2-only feet pair) = 7, 5: his legs 2->6->7 and 3->4->5, the nodes BAG2's own
 * Columbo map writes (801CED3C). Checked against the BAG1 bytes 801DA9F0..801DAA98 (notes/shorty1_port/TEMPLATE_BRANCHES.md s3).
 * Written without static tables: this block's room holds code only.
 * His actor shares her clip block and has its own clip tables, built by the same loader routines: the aliased slots
 * are empty in his tables too. Once he is released the executable repeats her clip requests on him (Actor_RequestClip
 * 800289D4), and a request for an empty slot divides by its frame count in 8002AA5C: `break` at 8002AB14, the game
 * stops (runtime 2026-11-10, her clip 12 at beat 144). So his tables take the same aliases here. */
void shorty1_columbo_map(u8 *chr)
{
    u8 *r1 = chr + 0x7CC, *r3 = chr + 0x7EA;
    int i;

    clip_aliases(chr);
    for (i = 0; i < 14; i++)
        r1[i] = (u8)i;                 /* root 1/2 tracks 0..13 */
    r1[14] = 16;
    r3[0] = 0; r3[1] = 2; r3[2] = 3; r3[3] = 12;
    r3[4] = 13; r3[5] = 14; r3[6] = 5; r3[7] = 7;
    chr[0x80A] = 12;                   /* BAG1 +0x36F2 */
    chr[0x80B] = 8;                    /* BAG1 +0x36F3 */
    chr[0x80C] = 7;
    chr[0x80D] = 5;
}

void shorty1_columbo_pose(u8 *chr)
{
    (void)chr;
}
