/* kittyn1_attack.h -- BAG1 Kitty-N's effect code (kittyn1_attack.c) and posing with her ponytail spring
 * (kittyn1_hair.c), entered from the overlay routines in kittyn1_overlay.c. NEW CE code (a C port of BAG1 USA
 * P_KITYA1's overlay); see the sources and notes/kittyn1_port/OVERLAY.md. */
#ifndef KITTYN1_ATTACK_H
#define KITTYN1_ATTACK_H

/* BAG1 801DBA84: the attack event (value ignored, as BAG1): the boomerang leaves the hand node her hand codes
 * last chose and flies to the opponent and back in 2 x `frames` frames. */
void kittyn1_effect_attack(unsigned char *c, int value, int frames);
/* BAG1 801DC4E4: per-frame hook (blink, then the boomerang: update + draw, or draw only while paused). */
void kittyn1_effect_frame(unsigned char *c);
/* BAG1 801DC5C0 (state part after the node copies): hand code 0, blink reset, boomerang off. */
void kittyn1_effect_reset(unsigned char *c);
/* BAG1 hand handler 801DB65C, codes 0 and 101..106: face frame `frame` (0..2) at face place `place` (0 = codes
 * 101..103, 1 = codes 104..106); `force` redraws it (hand code 0). */
void kittyn1_face(unsigned char *c, int place, int frame, int force);
/* kittyn1_overlay.c: the hand handler (the blink drives it, as BAG1 does). */
void kittyn1_hand(unsigned char *c, int code);
/* kittyn1_attack.c: the node her hand codes 4..6 last chose (BAG1 801DC8E8; the boomerang leaves from it). */
void kittyn1_set_hand(int node);

#endif
