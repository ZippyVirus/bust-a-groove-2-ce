/* hiro1_attack.h -- BAG1 Hiro's effect code (hiro1_attack.c), entered from the overlay routines in
 * hiro1_overlay.c. New CE code (a C port of BAG1 JP P_HIROA1's overlay); see hiro1_attack.c and
 * notes/hiro1_port/OVERLAY.md. */
#ifndef HIRO1_ATTACK_H
#define HIRO1_ATTACK_H

/* BAG1 JP 801D6B58 -> 801D58CC: attack event `value` (0 = a card appears in his left hand, else every card
 * he holds is thrown). */
void hiro1_effect_attack(unsigned char *c, int value);
/* BAG1 JP 801D6D68: per-frame hook (blink, the sparkle and its palette, the cards). */
void hiro1_effect_frame(unsigned char *c);
/* BAG1 JP 801D6E88 (state part after the node copies): hand code 0, blink reset, sparkle off, cards off. */
void hiro1_effect_reset(unsigned char *c);
/* BAG1 JP hand handler 801D6544, codes 101..106: face frame `frame` (0..2) at face place `place` (0 = codes
 * 101..103, 1 = codes 104..106); `force` redraws it (hand code 0). Only for costume 0, as BAG1. */
void hiro1_face(unsigned char *c, int place, int frame, int force);
/* hiro1_overlay.c: the hand handler (the blink drives it, as BAG1 does). */
void hiro1_hand(unsigned char *c, int code);
/* hiro1_attack.c: remember the hand node a hand code chose (BAG1 801D77B0 right / 801D77B4 left; the card
 * appears at the left one). */
void hiro1_set_hand(int left, int node);

#endif
