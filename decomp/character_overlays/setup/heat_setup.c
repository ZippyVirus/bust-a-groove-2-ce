/* Heat's overlay Setup (CharOverlay_Setup[side][0], ovl+0x3C80; P1 801D0190, P2 801D77E4), USA BAG2.
 *
 * DECOMPILED 2026-11-26 from the retail bytes, every instruction (283 words; P1 and P2, costume 1 and 2: the same
 * code relocated). Run by the executable on every overlay load and RETRY (Match_ReplayReset 80031E70).
 * What it does (docs/MODEL_FORMAT.md, Hand swaps 3 and 7): picks the node numbers of Heat's hands and their
 * alternates by the costume flag (actor +6; the second costume's skeleton numbers every node one lower), copies the
 * default hands' 40-byte transform and the word after it into the alternates, then runs four overlay routines.
 * CE: the combat effect-module registration (fx_register.h, the stub tools/combat/fx_modules.py installs; proven on
 * its own by tools/prove_fx_setup.py) comes first; the body is unchanged in prelink and on the disc.
 * Proof: python tools/prove_exe.py --units Heat_Setup_C1_P1,... (tools/proof_units/character_setups_a.py).
 */
/* 2026-11-27: the callee Setup sends event 0 is the character's CharOverlay_Event handler (exe table 800565DC; decomp/character_overlays/final_link): named <Char>_Event. */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

typedef struct { unsigned int w[10]; } NodeXform;  /* node +0x00: the 40-byte transform of the model file */
typedef struct ModelNode {                        /* 0xB0 bytes (animation_request.c) */
    NodeXform xf;                                 /* +0x00 */
    void *matrix;                                 /* +0x28 copied with the transform (Tsutomu: RotMatrix's MATRIX *) */
    unsigned char opaque2C[0x84];
} ModelNode;
typedef struct Actor {
    unsigned char opaque0[6];
    unsigned char costume;                        /* +0x06 0 = first costume, else second (lbu) */
    unsigned char opaque7[0x21];
    ModelNode *nodes;                             /* +0x28 node list */
} Actor;

/* an alternate hand sits exactly where the default hand sits: the word at +0x28 first, then the transform; both
 * node numbers are read again for the second copy (retail reloads them after the word store) */
#define COPY_HAND(n, dst, src) ((n)[dst].matrix = (n)[src].matrix, (n)[dst].xf = (n)[src].xf)

/* node numbers (BSS past the payload). Read here: [1]/[5] = default hands, [2],[3] / [6],[7] = their alternates;
 * [0], [4], [8]..[10] are only set here (used by the overlay's event code). */
extern unsigned char Heat_HandNode[11];          /* ovl+0x4E49 */

void Heat_Event(Actor *actor, int arg);        /* ovl+0x2FDC writes the hand state bytes ovl+0x4E40.. */
void Heat_Ovl38FC(Actor *actor, int arg);        /* ovl+0x38FC */
void Heat_Ovl00A4(void);                         /* ovl+0xA4 (the same slot Columbo's Setup calls) */
void Heat_Ovl2778(Actor *actor);                 /* ovl+0x2778 */

void Heat_Setup(Actor *actor)
{
    ModelNode *n;
#if BAG2CE
    FX_REGISTER();
#endif
    if (actor->costume == 0) {
        Heat_HandNode[0] = 0x0F; Heat_HandNode[1] = 0x10; Heat_HandNode[2] = 0x14; Heat_HandNode[3] = 0x15;
        Heat_HandNode[4] = 0x12; Heat_HandNode[5] = 0x13; Heat_HandNode[6] = 0x16; Heat_HandNode[7] = 0x17;
        Heat_HandNode[8] = 0x18; Heat_HandNode[9] = 0x21; Heat_HandNode[10] = 0x23;
    } else {
        Heat_HandNode[0] = 0x0E; Heat_HandNode[1] = 0x0F; Heat_HandNode[2] = 0x13; Heat_HandNode[3] = 0x14;
        Heat_HandNode[4] = 0x11; Heat_HandNode[5] = 0x12; Heat_HandNode[6] = 0x15; Heat_HandNode[7] = 0x16;
        Heat_HandNode[8] = 0x17; Heat_HandNode[9] = 0x20; Heat_HandNode[10] = 0x22;
    }
    n = actor->nodes;                            /* loaded once */
    COPY_HAND(n, Heat_HandNode[2], Heat_HandNode[1]);
    COPY_HAND(n, Heat_HandNode[6], Heat_HandNode[5]);
    COPY_HAND(n, Heat_HandNode[3], Heat_HandNode[1]);
    COPY_HAND(n, Heat_HandNode[7], Heat_HandNode[5]);
    Heat_Event(actor, 0);
    Heat_Ovl38FC(actor, -1);
    Heat_Ovl00A4();
    Heat_Ovl2778(actor);
}
