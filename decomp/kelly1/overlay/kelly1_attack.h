/* kelly1_attack.h -- BAG1 Kelly's effect code (kelly1_attack.c), entered from the overlay routines in
 * kelly1_overlay.c. New CE code (a C port of BAG1 P_KERYA1's overlay); see kelly1_attack.c. */
#ifndef KELLY1_ATTACK_H
#define KELLY1_ATTACK_H

/* BAG1 801DBD28: attack events (0 = six sparkles gather at her left hand, 2 = they fly to the opponent,
 * arriving after `frames`, the request's length). */
void kelly1_effect_attack(unsigned char *c, int value, int frames);
/* BAG1 801DCDEC: per-frame hook (eye blink, then the sparkles while any is alive). */
void kelly1_effect_frame(unsigned char *c);
/* BAG1 801DCEC8 (state part): blink reset, effect driver on. */
void kelly1_effect_reset(unsigned char *c);
/* BAG1 hand codes 101..106 and 0: show face frame `frame` (0..2) at face place `place` (0 = codes
 * 101..103, 1 = codes 104..106, the blink's); `force` redraws it. */
void kelly1_face(unsigned char *c, int place, int frame, int force);
/* kelly1_overlay.c: the hand handler (the blink drives the face through it, as BAG1 does). */
void kelly1_hand(unsigned char *c, int code);

#endif
