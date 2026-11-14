/*
 * capoeira1_overlay.c -- BAG1 Capoeira's character-overlay routines (Capoeira (1G), roster character on BAG2
 * Capoeira).
 *
 * NEW CE CODE: a C port of BAG1 Capoeira's overlay from the USA disc (BAG1 USA PLAYER1E/P_KAPOA1.DFS, DBI_ child
 * 3, body loaded at 801DA778, 2660 bytes; P_KAPOB1 is the same code linked at 801DDF94 reading the other side's
 * record, and the costume-2 files P_KAPOA3 / P_KAPOB3 hold byte-identical DBI_ children). Listing:
 * notes/capoeira1_port/overlay/usa_kapo_p1.lst.
 *
 * His overlay goes over BAG2 Capoeira's (BAG2 id 10, archive rows 89 P1 / 90 P2; costume-2 rows 161 / 162 hold
 * byte-identical DBI_s). BAG2 Capoeira's two sides share one layout (14756 bytes each, bss 1285, P2 = P1 relinked
 * by 0x7654), so every entry is at the same offset on both sides:
 *
 *   routine                 offset  exe caller (indexed [side][id])        BAG1 Capoeira (P1), BAG1 table [10]
 *   capoeira1_node_map     +0x283C  CharOverlay_Init     80054964           801DAE68 (80057EC4)
 *   capoeira1_hand         +0x294C  CharOverlay_Event    800565DC           801DAF60 (800593B4)
 *   capoeira1_attack       +0x2B54  CharOverlay_HandlerC 80056674           801DB030 (80059424)
 *   capoeira1_handler_a    +0x2B7C  CharOverlay_HandlerA 80052CE0           none (BAG2's palette cycle 801D626C)
 *   capoeira1_frame        +0x2B9C  CharOverlay_HandlerB 80052D78           801DB050 (80055924)
 *   capoeira1_init         +0x2BBC  CharOverlay_Setup    800549FC           801DB070 (80057F34)
 *   (capoeira1_beam.c)     +0x4..   the effect block
 * The executable makes no direct call into BAG2 Capoeira's code (tp.EXE_DIRECT_CALLS has no id 10). It READS two
 * bytes of his bss: +0x3EA7 / +0x3EA8 (P1 801D03B7/8, P2 801D7A0B/C, Main 80028E64..80028F28, raw id 10 only): the
 * hand nodes of his two arms, which the pair code copies onto the companion (the second alien). BAG1 does the same
 * from its overlay's 801DB230/1 (BAG1 exe 800306F0..80030744). capoeira1_hand writes them (capoeira1_pair_hands,
 * a linker symbol at +0x3EA7 of the side's window).
 *
 * BAG2 Capoeira descends from BAG1 Capoeira (Confirmed, listings notes/capoeira1_port/overlay/bag2_capo_p2.lst and
 * usa_kapo_p1.lst; readable C of the BAG2 routines: bag2_capoeira_readable.c): his node map 801D63A0 (P2) writes
 * BAG1's map plus the feet +0x80C/+0x80D = 7, 5; his Event 801D64B0 handles BAG1's hand codes 0..6 identically
 * (same nodes, same root-3 entries, the same two global bytes) and adds BAG2-only codes (0x385..0x387 to Game Flow,
 * 2000/2001 the palette cycle); his Setup 801D6720 makes BAG1's four node copies, then hand 0, but first turns the
 * actor on (+0, +1, +2 = 1: the companion is created off, Actor_LoadCompanion 80030704) and resets his own attack
 * (the UFO) and palette cycle. His attack (801D3CB8..: the spaceship abduction) is BAG2's own and is not ported.
 *
 * The companion (the second alien, model-package child 2) is an actor of id 10 built by Actor_LoadModelPackage
 * 80030EB8 for id 10 (a roster slot only with `template_branches`, BRANCH[slot] = 10), which then calls
 * CharOverlay_Setup[side][10] for it: the same address as this init, so this code also runs with the companion
 * (side + 2). The effect entries ignore the companion.
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not runtime-tested.
 */
#include "capoeira1_beam.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, docs/PORTING_BAG1.md s4) */
#define CHAR_ACTIVE     0       /* u8[3]: +0 active, +1, +2 (BAG2 Setup sets all three) */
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
#define TRACK_A         11      /* root-3 entry that animates arm A's hand (BAG1 +0x36DD, BAG2 +0x7F5) */
#define TRACK_B         13      /* root-3 entry that animates arm B's hand (BAG1 +0x36DF, BAG2 +0x7F7) */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define NODE(n) (nodes + (n) * NODE_SIZE)

/* +0x3EA7 / +0x3EA8 of the side's overlay window (linker symbol; BAG1 801DB230 / 801DB231): arm A's / arm B's hand
 * node, read by the executable's pair code for the companion. */
extern volatile u8 capoeira1_pair_hands[2];

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* BAG1 801DAE68: track -> node (Confirmed: immediates). Roots 1/2 tracks 0..18 = nodes 0..18; root 3 =
 * 0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 14, 15, 17, 18; 255 (no node) is what both loaders leave in the others. BAG2
 * Capoeira's own map 801D63A0 writes the same values. His model (BAG1 P_KAPOA2 child 0, both costumes) has 23
 * nodes: 14 -> 15 and 17 -> 18 the arms and hands, 19..22 the other hands (hand codes). */
static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 (BAG1 +0x36B4) */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 (BAG1 +0x36D2) */
    0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 14, 15, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

/* +0x80A = 12 (the head), +0x80B = 8 (the chest) (BAG1 801DAF48 / 801DAF4C write +0x36F2 = 12, +0x36F3 = 8;
 * Confirmed). +0x80C/+0x80D are BAG2-only: his feet, 7 and 5, the values BAG2 Capoeira's own map writes
 * (801D6494 / 801D648C; Confirmed). */
static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

__attribute__((noinline)) static void clip_aliases(u8 *chr);

/* CharOverlay_Init, BAG1 801DAE68 (+ the shared clip aliasing every BAG1 port applies here). */
void capoeira1_node_map(u8 *chr)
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

    if (!clips || !frames || !events)
        return;
    for (a = clip_alias; a->index != 0xFF; a++) {
        clips[a->index] = clips[a->source];
        events[a->index] = events[a->source];
        frames[a->index] = frames[a->source];
    }
}

/* One arm's hand: the arm node's child, the root-3 track that animates it, and the pair byte. */
static void use_hand(u8 *chr, int arm, int track, int n)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    AT(NODE(arm), NODE_CHILD, u8 *) = NODE(n);
    chr[CHAR_ROOT3 + track] = (u8)n;
    capoeira1_pair_hands[arm == ARM_B] = (u8)n;
}

/* CharOverlay_Event, BAG1 801DAF60 (Confirmed; a jump table 801DA77C of 7 entries, codes >= 7 return). His clips
 * send 4 and 5 (clip 62):
 *   0          hands 15 and 18
 *   1, 2, 3    arm A's hand 15 / 19 / 21
 *   4, 5, 6    arm B's hand 18 / 20 / 22
 * Written as arithmetic, not a switch (no jump table in relocated code). */
void capoeira1_hand(u8 *chr, int code)
{
    if (code == 0) {                              /* BAG1 801DAFF8 */
        use_hand(chr, ARM_A, TRACK_A, 15);
        use_hand(chr, ARM_B, TRACK_B, 18);
    } else if (code >= 1 && code <= 3) {          /* 801DAF90 / FAC / FB8: 15, 19, 21 */
        use_hand(chr, ARM_A, TRACK_A, code == 1 ? 15 : 15 + 2 * code);
    } else if (code >= 4 && code <= 6) {          /* 801DAFC4 / FE0 / FEC: 18, 20, 22 */
        use_hand(chr, ARM_B, TRACK_B, code == 4 ? 18 : 18 + 2 * (code - 4));
    }
}

/* CharOverlay_HandlerC: BAG1 801DB030 (chr, value, frames left) -> 801DA7C0 (chr, frames). */
void capoeira1_attack(u8 *chr, int value, int frames)
{
    capoeira1_effect_attack(chr, value, frames);
}

/* CharOverlay_HandlerA (8002C0A8, before the pose, main sides, not paused): BAG1's overlay has none (BAG2
 * Capoeira's is his palette cycle, 801D626C, not ported); BAG1's executable turns the main here for clip 0x4D
 * (capoeira1_pair.c). */
void capoeira1_handler_a(u8 *chr)
{
    capoeira1_pair_pre_pose(chr);
}

/* CharOverlay_HandlerB (8002C768, after the pose and draw, main sides, not paused): the companion (BAG1 exe
 * 8003055C..80030778, capoeira1_pair.c), then BAG1 801DB050 -> 801DA818. */
void capoeira1_frame(u8 *chr)
{
    capoeira1_frame_hook(chr);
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

/* CharOverlay_Setup, BAG1 801DB070 (Confirmed; BAG2 Capoeira's own Setup 801D6720 makes the same copies): the
 * other hands take the base hands' transforms (15 -> 19, 18 -> 20, 15 -> 21, 18 -> 22), hand code 0, every beam
 * off. CE adaptation (BAG2 801D673C..801D6744): the actor is turned on first, as BAG2's Setup does, because BAG2
 * creates the companion off and relies on this call to turn it on (BAG1's executable turned its own on). */
void capoeira1_init(u8 *chr)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);

    chr[CHAR_ACTIVE] = 1;
    chr[CHAR_ACTIVE + 1] = 1;
    chr[CHAR_ACTIVE + 2] = 1;
    copy_transform(nodes, 15, 19);
    copy_transform(nodes, 18, 20);
    copy_transform(nodes, 15, 21);
    copy_transform(nodes, 18, 22);
    capoeira1_hand(chr, 0);
    if (chr[5] <= 1)                              /* NEW CE: the companion's Setup leaves the beams alone */
        capoeira1_effect_reset(chr);
}
