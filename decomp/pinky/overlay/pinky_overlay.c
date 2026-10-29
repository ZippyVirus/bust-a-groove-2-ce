/*
 * pinky_overlay.c -- Pinky's character-overlay routines (native id 21, Kelly base).
 *
 * Pinky's overlay is Kelly's (BAG2 id 4, archive rows 97/98) with five routines
 * replaced. tools/pinky_overlay.py compiles this file once per side and links
 * each routine at Kelly's routine address (overlay body base 801CC510 / 801D3B64):
 *
 *   routine            Kelly offset  exe table (indexed [side][id])   room
 *   pinky_node_map     +0x3DBC       CharOverlay_Init  0x80054964     0x228
 *   pinky_hand         +0x3FE4       CharOverlay_Event 0x800565DC     0xA8C
 *   pinky_frame        +0x4D24       CharOverlay_HandlerB 0x80052D78  0xF4
 *   pinky_init         +0x4E1C       CharOverlay_Setup 0x800549FC     0xF0
 *   pinky_attack       +0x4A70       CharOverlay_HandlerC 0x80056674  8
 *   (pinky_tarot.c)    +0x1E4        reached from the three above     0x3BD8
 *
 * Kelly's own versions (read from her overlay, Confirmed by disassembly):
 * the node map fills the same character fields (+0x7CC slot -> track, +0x7EA
 * root-3 list, +0x80A..+0x80D) from immediates, per costume (char+6); the hand
 * handler takes codes 0xC9/0xCA from her per-frame hook; the per-frame hook
 * also runs her hair update (801D0FA8) and attack effect (801CCEA0/801CEE3C),
 * which read state her init sets up. With those replaced, Kelly's attack and
 * effect code (+0x1E4..+0x3DBC) is unreachable; Pinky's tarot-card effect
 * (pinky_tarot.c) is linked there, entered from the per-frame hook, the attack
 * wrapper and init below (hits, knockdown and score are executable-side).
 * Proof of the dead range: tools/pinky_overlay.py audit_dead_range().
 *
 * Data: BAG1 Pinky's node map (notes/frida_port_research/overlays/bag1_maps.json
 * "PINK"), her hand links and transform copies (BAG1 overlay 801DAA20 and init
 * 801DC394, the same layout as Hamm's), and the clip aliases of the shared
 * ROLE map (tools/build_frida_model.py ALIAS).
 */
#include "pinky_tarot.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Character work area and dancer nodes (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4) */
#define CHAR_NODES      0x28    /* u8 *: node array */
#define CHAR_TRACKS     0x7CC   /* u8[30]: clip track -> node (roots 1/2), then u8[30] root 3 */
#define CHAR_HANDS      0x80A   /* u8[4] */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */
#define NODE_SIZE       0xB0
#define NODE_CHILD      0x98    /* u8 *: child node drawn at this node */
#define NODE_TRANSFORM_WORDS 11 /* 0x2C bytes of local transform at +0x00 */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;
typedef struct { u16 code, from, to; } HandLink;
typedef struct { u8 source, dest; } NodeCopy;

/* Each clip of her block sits at the first BAG2 index that uses it; the other
 * indices borrow its pointers (sources come first, so nothing is overwritten). */
static const ClipAlias clip_alias[] __attribute__((section(".rodata.map"))) = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

static const u8 track_map[60] __attribute__((section(".rodata.map"))) = {
    /* roots 1 and 2 */
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    /* root 3 */
    0, 1, 2, 3, 4, 6, 8, 16, 13, 11, 17, 18, 14, 15,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

static const u8 hand_nodes[4] __attribute__((section(".rodata.map"))) = {12, 8, 7, 5};

/* Hand codes from her clips: 0 resets both hands, 1-3 pick node 14's child,
 * 4-6 node 17's. */
static const HandLink hand_links[] __attribute__((section(".rodata.hand"))) = {
    {0, 14, 15}, {0, 17, 18},
    {1, 14, 15}, {2, 14, 19}, {3, 14, 21},
    {4, 17, 18}, {5, 17, 20}, {6, 17, 22},
    {0xFFFF, 0, 0},
};

/* The alternative hand shapes start where the default ones are. */
static const NodeCopy node_copies[] __attribute__((section(".rodata.init"))) = {
    {15, 19}, {15, 21}, {18, 20}, {18, 22}, {0, 0},
};

void pinky_hand(u8 *chr, int code);

void pinky_node_map(u8 *chr)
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

void pinky_hand(u8 *chr, int code)
{
    u8 *nodes = AT(chr, CHAR_NODES, u8 *);
    const HandLink *l;

    for (l = hand_links; l->code != 0xFFFF; l++)
        if (l->code == code)
            AT(nodes + l->from * NODE_SIZE, NODE_CHILD, u8 *) = nodes + l->to * NODE_SIZE;
}

void pinky_init(u8 *chr)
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
    pinky_hand(chr, 0);
    tarot_reset();                  /* BAG1 init 801DC394 clears the cards too */
}

/* Per-frame hook (exe CharOverlay_HandlerB). Kelly's hair update is not used;
 * BAG1 blinking (hand codes 101-106) is not ported. */
void pinky_frame(u8 *chr)
{
    tarot_frame(chr);
}

/* Attack wrapper (exe CharOverlay_HandlerC): a0 character, a1 event value, a2 frames
 * left in the request. 8 bytes of room: GCC emits the tail call `j tarot_attack; nop`. */
void pinky_attack(u8 *chr, int value, int frames)
{
    tarot_attack(chr, value, frames);
}
