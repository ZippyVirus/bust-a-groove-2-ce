/*
 * robo1_overlay.c -- BAG1 Robo-Z's character-overlay routines (Robo-Z (1G), roster character on BAG2 Robo-Z Gold).
 *
 * NEW CE CODE: a C port of BAG1 Robo-Z's overlay from the USA disc (BAG1 USA PLAYER1E/P_ROBOA1.DFS, DBI_ child 3,
 * body loaded at 801DA778, 8646 bytes, bss 0x68D; P_ROBOB1 is the same code linked at 801DDF94, and the costume-2
 * file P_ROBOA3 holds a byte-identical DBI_ child). Listing: notes/robo1_port/overlay/usa_robo_p1.lst.
 *
 * His overlay goes over BAG2 Robo-Z Gold's (BAG2 id 11, archive rows 103 P1 / 104 P2; costume-2 rows 175/176 hold
 * the same DBI_s), so tools/robo1_overlay.py compiles this file once per side and links each routine at BAG2
 * Robo-Z Gold's routine address. Both sides share one layout (23152 bytes, bss 7138; one compile):
 *
 *   routine           offset   exe caller (indexed [side][id])        BAG1 Robo-Z (P1), BAG1 table [11]
 *   robo1_node_map    +0x4698  CharOverlay_Init     80054964           801DA7C0 (80057EC4)
 *   robo1_hand        +0x47B0  CharOverlay_Event    800565DC           801DA8B8 (800593B4)
 *   robo1_attack      +0x4A48  CharOverlay_HandlerC 80056674           801DA9A4 (80059424)
 *   robo1_handler_a   +0x4A70  CharOverlay_HandlerA 80052CE0           none (BAG2 Robo-Z Gold's runs his own code)
 *   robo1_frame       +0x4A90  CharOverlay_HandlerB 80052D78           801DACB8 (80055924)
 *   robo1_init        +0x4ABC  CharOverlay_Setup    800549FC           801DAD24 (80057F34)
 *   (robo1_attack.c)  +0x4..   the effect block
 * Neither game calls his overlay directly from the executable (no id-11 pose branch: tools/test_pinky_overlay
 * EXE_DIRECT_CALLS has no id 11; BAG1 has no direct call into 801DA778.. either), so no template branch is needed.
 *
 * BAG2 Robo-Z Gold does not descend from BAG1 Robo-Z's overlay (notes/robo1_port/overlay/fdiff.py: best function
 * matches 0.11..0.47; a different model with hands 16/19 and copies 20..23). Only two things carry over: his feet
 * +0x80C/+0x80D = 7, 5 (BAG2 Robo-Z Gold's map writes the same; they end BAG1's leg chains 2 -> 6 -> 7 and
 * 3 -> 4 -> 5) and hand code 0x834 (2100) = camera shake 0x18 (BAG2 801D0ED0 writes 8005E4C8, BAG1 800613AC).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not runtime-tested.
 */
#include "robo1_attack.h"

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
#define ARM_A           14      /* BAG1 +0x14 + 0xE00: child = hand 15 / 19 / 21 (codes 1, 2, 3) */
#define ARM_B           17      /* BAG1 +0x14 + 0x1100: child = hand 18 / 20 / 22 (codes 4, 5, 6) */
#define TRACK_A         11      /* root-3 entry that animates arm A's hand (BAG1 +0x36DD) */
#define TRACK_B         13      /* root-3 entry that animates arm B's hand (BAG1 +0x36DF) */
#define CODE_SHAKE      0x834   /* 2100: BAG1 clip 84 (his rise, 0x54) frame 44 */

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

/* BAG1 801DA7C0: track -> node (Confirmed: immediates; = notes/frida_port_research/overlays/bag1_maps.json "ROBO",
 * both costumes). BAG1 writes roots 1/2 tracks 0..18 and root-3 tracks 0..13; 255 (no node) is what both loaders
 * leave in the others. His model (BAG1 P_ROBOA2 child 0; P_ROBOA4 the same tree) has 37 nodes: 0 the hips,
 * legs 2 -> 6 -> 7 and 3 -> 4 -> 5, 1 -> 8 the chest, 11 -> 12 the head (the rings' node), arms 10 -> 13 -> 14
 * -> 15 and 9 -> 16 -> 17 -> 18 with hands 15 / 18, the other hands 19..22 (hand codes), 23..36 a second set. */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 14, 15, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (the head: the rings leave it), +0x80B = 8 (the chest; the opponent's effects aim at it) (BAG1
 * 801DA8A0 / 801DA8A4 write +0x36F2 = 12, +0x36F3 = 8; Confirmed). +0x80C/+0x80D are BAG2-only: his feet, 7 and 5,
 * the ends of the leg chains 2 -> 6 -> 7 and 3 -> 4 -> 5 of the BAG1 model; BAG2 Robo-Z Gold's own map writes
 * 7, 5 (801D0CA0 / 801D0C98; Confirmed). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

__attribute__((noinline)) static void clip_aliases(u8 *chr);

/* CharOverlay_Init, BAG1 801DA7C0 (+ the shared clip aliasing every BAG1 port applies here). */
void robo1_node_map(u8 *chr)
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

/* CharOverlay_Event, BAG1 801DA8B8 (Confirmed; a compare tree, no jump table). His clips send 1, 3, 4, 6 (clips 44,
 * 46, 54, 55) and 2100 (clip 84 frame 44):
 *   0          hands 15 and 18
 *   1, 2, 3    arm A's hand 15 / 19 / 21
 *   4, 5, 6    arm B's hand 18 / 20 / 22
 *   2100       camera shake: 0x18 frames (robo1_attack.c)
 *   others     nothing
 * Written as arithmetic (no table in relocated code). */
void robo1_hand(u8 *chr, int code)
{
    if (code == 0) {                              /* 801DA8E0 / 801DA988 */
        use_hand(chr, ARM_A, TRACK_A, 15);
        use_hand(chr, ARM_B, TRACK_B, 18);
    } else if (code >= 1 && code <= 3) {          /* 801DA918 / 92C / 940 */
        use_hand(chr, ARM_A, TRACK_A, code == 1 ? 15 : 15 + 2 * code);
    } else if (code >= 4 && code <= 6) {          /* 801DA994 / 954 / 968 */
        use_hand(chr, ARM_B, TRACK_B, 18 + 2 * (code - 4));
    } else if (code == CODE_SHAKE) {              /* 801DA97C */
        robo1_camera_shake();
    }
}

/* CharOverlay_HandlerC: BAG1 801DA9A4 itself (BAG1 calls it with the same arguments: chr, value, frames left). */
void robo1_attack(u8 *chr, int value, int frames)
{
    robo1_effect_attack(chr, value, frames);
}

/* CharOverlay_HandlerA: BAG1 has none (BAG2 Robo-Z Gold's runs his own effect code, which is gone). */
void robo1_handler_a(u8 *chr)
{
    (void)chr;
}

/* CharOverlay_HandlerB: BAG1 801DACB8. */
void robo1_frame(u8 *chr)
{
    robo1_effect_frame(chr);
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

/* CharOverlay_Setup, BAG1 801DAD24 (Confirmed): the other hands take the base hands' transforms (15 -> 19,
 * 18 -> 20, 15 -> 21, 18 -> 22), hand code 0, then the effect state (robo1_effect_reset: effect off, phase 0,
 * event count 0). */
void robo1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    copy_transform(nodes, 15, 19);
    copy_transform(nodes, 18, 20);
    copy_transform(nodes, 15, 21);
    copy_transform(nodes, 18, 22);
    robo1_hand(chr, 0);
    robo1_effect_reset(chr);
}
