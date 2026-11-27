/* Shorty's overlay Setup (CharOverlay_Setup[side][5], ovl+0x4584; P1 801D0A94, P2 801D80E8), USA BAG2.
 *
 * DECOMPILED 2026-11-26 from the retail bytes, every instruction (53 words; P1 and P2, costume 1 and 2: the same
 * code relocated). Run by the executable on every overlay load and RETRY (Match_ReplayReset 80031E70).
 * Sets five node numbers by the costume flag (actor +6; docs/MODEL_FORMAT.md, Hand swaps 7) and runs five overlay
 * routines. Unlike Heat and Strike it copies no hand transform itself.
 * CE: the combat effect-module registration (fx_register.h; proven by tools/prove_fx_setup.py) comes first; the
 * body is unchanged in prelink and on the disc.
 * Proof: python tools/prove_exe.py --units Shorty_Setup_C1_P1,... (tools/proof_units/character_setups_a.py).
 */
/* 2026-11-27: the callee Setup sends event 0 is the character's CharOverlay_Event handler (exe table 800565DC; decomp/character_overlays/final_link): named <Char>_Event. */
#include "../../game_flow/match_judge/bag2ce.h"
#include "../../combat_fx/fx_register.h"

typedef struct Actor {
    unsigned char opaque0[6];
    unsigned char costume;                        /* +0x06 0 = first costume, else second (lbu) */
} Actor;

/* BSS past the payload (ovl+0x52DC); only set here (read by the overlay's other routines) */
extern unsigned char Shorty_Node[5];             /* ovl+0x5391 */

void Shorty_Event(Actor *actor, int arg);      /* ovl+0x28E0 */
void Shorty_Ovl31C0(Actor *actor, int arg);      /* ovl+0x31C0 */
void Shorty_Ovl3444(Actor *actor, int arg);      /* ovl+0x3444 */
void Shorty_Ovl0224(void);                       /* ovl+0x224 */
void Shorty_Ovl2168(Actor *actor);               /* ovl+0x2168 */

void Shorty_Setup(Actor *actor)
{
#if BAG2CE
    FX_REGISTER();
#endif
    if (actor->costume == 0) {
        Shorty_Node[0] = 0x12; Shorty_Node[1] = 0x15; Shorty_Node[2] = 0x0E; Shorty_Node[3] = 0x0D;
        Shorty_Node[4] = 0x0C;
    } else {                                     /* not a uniform shift: +1, +1, +1, +3, +2 */
        Shorty_Node[0] = 0x13; Shorty_Node[1] = 0x16; Shorty_Node[2] = 0x0F; Shorty_Node[3] = 0x10;
        Shorty_Node[4] = 0x0E;
    }
    Shorty_Event(actor, 0);
    Shorty_Ovl31C0(actor, -1);
    Shorty_Ovl3444(actor, -1);
    Shorty_Ovl0224();
    Shorty_Ovl2168(actor);
}
