/* capoeira1_beam.h -- BAG1 Capoeira's attack effect (capoeira1_beam.c), entered from the overlay routines in
 * capoeira1_overlay.c. NEW CE code (a C port of BAG1 USA P_KAPOA1's overlay); see the sources and
 * notes/capoeira1_port/OVERLAY.md. */
#ifndef CAPOEIRA1_BEAM_H
#define CAPOEIRA1_BEAM_H

/* BAG1 801DB030 -> 801DA7C0: the attack event (value ignored, as BAG1): a beam record times itself on `frames`,
 * the frames left in the attack clip's request. */
void capoeira1_effect_attack(unsigned char *c, int value, int frames);
/* BAG1 801DB050 -> 801DA818: per-frame hook (every live beam: follow the target, time, result, draw). */
void capoeira1_effect_frame(unsigned char *c);
/* BAG1 801DB1C4 -> 801DA798: every beam off. */
void capoeira1_effect_reset(unsigned char *c);

/* capoeira1_pair.c: the companion (the second alien), BAG1 80030460..80030488 / 8003055C..80030778. */
void capoeira1_pair_pre_pose(unsigned char *c);
void capoeira1_pair_follow(unsigned char *c);
void capoeira1_frame_hook(unsigned char *c);

#endif
