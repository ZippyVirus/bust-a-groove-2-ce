/*
 * columbo1_overlay.c -- BAG1 Columbo's character-overlay routines (Columbo (1G), roster character on BAG2 Columbo).
 *
 * NEW CE CODE (2026-11-25): a C port of BAG1 Columbo's overlay (BAG1 USA PLAYER1E/P_PET_A1.DFS, DBI_ child 3, body
 * loaded at 801DA778, 5748 bytes, bss 0x41A; P_PET_B1 is the same code linked for P2). Listing and the BAG1 analysis:
 * notes/columbo1_port/OVERLAY.md, notes/columbo1_port/research/pet_a1.lst.
 *
 * BAG1 Columbo's overlay is BAG1 Shorty's without her pigtails, her blink A and the Columbo jump (Confirmed, word
 * for word: tools/test_columbo1_overlay.py). So:
 *   - the attack, the waves, the candies, the blink and the face frames are BAG1 Shorty's, already ported in
 *     decomp/shorty1/overlay/shorty1_attack.c: tools/columbo1_overlay.py compiles that file again with
 *     -DPORT_COLUMBO1, which exports columbo1_effect_attack / _frame / _reset and columbo1_face and selects his
 *     differences (actor scale 34, landing sound 0x0F06, sprite size 0xA0, one blink, no second actor);
 *   - his node map is the Columbo map Shorty (1G) already carries for her companion (columbo_map.h);
 *   - this file holds his own entries: the hand handler (his own case list) and the three tail calls.
 *
 * His overlay goes over BAG2 Columbo's (BAG2 id 12, archive rows 113 P1 / 114 P2; costume-2 rows 185 / 186 hold
 * byte-identical DBI_s; 9288-byte body, bss 173, bases 801CC510 / 801D3B64, the same layout on both sides). The
 * roster slot copies BAG2 Columbo's per-[side][id] table rows, so each routine is linked at BAG2 Columbo's entry:
 *
 *   routine            offset  exe table (indexed [side][id])       BAG1 Columbo (P1), BAG1 table [12]
 *   columbo1_node_map  +0x113C CharOverlay_Init     0x80054964      801DA77C (80057EC4)
 *   columbo1_hand      +0x11F0 CharOverlay_Event    0x800565DC      801DA828 (800593B4)
 *   columbo1_attack    +0x154C CharOverlay_HandlerC 0x80056674      801DAA1C (80059424)
 *   (HandlerA)         +0x1698 CharOverlay_HandlerA 0x80052CE0      none: BAG2 Columbo's `jr ra`, kept
 *   columbo1_frame     +0x16A0 CharOverlay_HandlerB 0x80052D78      801DBC04 (80055924)
 *   columbo1_init      +0x1748 CharOverlay_Setup    0x800549FC      801DBD64 (80057F34)
 * The rest of the effect code fills the dead range around them (tools/columbo1_overlay.py packs it); its state is
 * in the overlay bss, which the DBI loader 8001F7E0 zeroes at every load (BAG1 kept it in bss too).
 * The executable makes no direct call into BAG2 Columbo's overlay body (its id-12 calls 8002C0D4/E4 and
 * 800308D8/E8 land at +0x4410 / +0x282C, past his 9288 bytes: they are Shorty's file's companion entries, and
 * only an actor of raw id 12 reaches them; the roster slot is 25/26).
 *
 * Labels in comments: Confirmed = read in the code of both games; Likely = strong evidence, not runtime-tested.
 */
#include "shorty1_attack.h"   /* with -DPORT_COLUMBO1: the columbo1_* names of the shared effect */
#include "columbo_map.h"

typedef unsigned char u8;
typedef unsigned short u16;

/* Character work area (Confirmed: notes/FRIDA_PORT_RESEARCH.md 4, docs/PORTING_BAG1.md s4) */
#define CHAR_CLIPS      0x824   /* void **: clip per BAG2 clip index */
#define CHAR_FRAMES     0x828   /* u16 *: frame count per clip index */
#define CHAR_EVENTS     0x82C   /* void **: event list per clip index */

#define AT(p, off, type) (*(type *)((u8 *)(p) + (off)))

typedef struct { u8 index, source; } ClipAlias;

/* Each clip of his block sits at the first BAG2 index that uses it; the other indices borrow its
 * pointers (build_frida_model.ALIAS, the frozen ABI every BAG1 port shares). */
static const ClipAlias clip_alias[] = {
    {1, 0}, {4, 3}, {8, 7}, {12, 11}, {16, 15}, {50, 49}, {60, 57},
    {61, 58}, {62, 59}, {66, 65}, {70, 69}, {71, 69}, {73, 72}, {97, 0},
    {0xFF, 0},
};

/* The shared clip aliasing of every BAG1 port (BAG2's loader 80030A4C leaves an empty slot of the clip block with a
 * null clip, null event list and 0 frames). */
__attribute__((noinline)) static void clip_aliases(u8 *chr)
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

/* CharOverlay_Init, BAG1 801DA77C (= the Columbo map of BAG1 Shorty's file, 801DA9F0; columbo_map.h), plus the
 * clip aliasing. */
void columbo1_node_map(u8 *chr)
{
    clip_aliases(chr);
    columbo_track_map(chr);
}

/* CharOverlay_Event, BAG1 801DA828 (Confirmed; other codes return). His only face place is BAG1 Shorty's place B
 * (6 x 32 VRAM units from texture record 1 x +0x2A / +0x30 / +0x36 to record 0 (+0x31, +0x80); his TIMs are
 * hers, P_PET_A1 children 4/5 = P_SYOWA1 4/5):
 *   0         frame 0, always redrawn (BAG1 801DA9A0; at +0x31, where Shorty's code 0 writes +0x32)
 *   101..103  frame 0 / 1 / 2 unless already shown (801DA874 / 801DA8E8 / 801DA92C; his blink sends them) */
void columbo1_hand(u8 *chr, int code)
{
    if (code == 0)
        columbo1_face(chr, 1, 0, 1);
    else if (code >= 101 && code <= 103)
        columbo1_face(chr, 1, code - 101, 0);
}

/* CharOverlay_HandlerC: a0 character, a1 event value, a2 frames left in the request (BAG1 801DAA1C, BAG1 Shorty's
 * 801DB00C). GCC emits the tail call `j columbo1_effect_attack; nop`. */
void columbo1_attack(u8 *chr, int value, int frames)
{
    columbo1_effect_attack(chr, value, frames);
}

/* CharOverlay_HandlerB: BAG1 801DBC04 (one blink per frame step, then the candy waves). */
void columbo1_frame(u8 *chr)
{
    columbo1_effect_frame(chr);
}

/* CharOverlay_Setup: BAG1 801DBD64 (hand code 0, blink reset, waves off: all of it is the effect's reset). */
void columbo1_init(u8 *chr)
{
    columbo1_effect_reset(chr);
}
