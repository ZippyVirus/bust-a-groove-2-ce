/* shorty1_attack.h -- BAG1 Shorty's effect code (shorty1_attack.c) and hair spring (shorty1_hair.c), entered
 * from the overlay routines in shorty1_overlay.c. New CE code (a C port of BAG1 P_SYOWA1's overlay); see
 * shorty1_attack.c and notes/shorty1_port/OVERLAY.md. */
#ifndef SHORTY1_ATTACK_H
#define SHORTY1_ATTACK_H

/* BAG1 801DB00C: the attack (falling candies over the opponent; `frames` = the request's length). */
void shorty1_effect_attack(unsigned char *c, int value, int frames);
/* BAG1 801DCFA8: per-frame hook (two blinks, Columbo's jump, the candies). */
void shorty1_effect_frame(unsigned char *c);
/* BAG1 801DD2C0 (state part): Columbo back on her, blinks reset, candies off. */
void shorty1_effect_reset(unsigned char *c);
/* BAG1 hand codes 0, 101..103, 107..109: face frame `frame` (0..2) at face place `place`
 * (0 = her eyes, codes 101..103; 1 = the small place B, codes 107..109); `force` redraws it. */
void shorty1_face(unsigned char *c, int place, int frame, int force);
/* BAG1 hand code 1500 (801DAED0): Columbo jumps off her shoulder (needs his second actor). */
void shorty1_columbo_release(unsigned char *c);
/* BAG1 801DC6F4: the pigtail spring on nodes 13 and 14 (shorty1_hair.c). */
void shorty1_hair_spring(unsigned char *c);
/* shorty1_overlay.c: the hand handler (blinks and the Columbo jump drive it, as BAG1 does). */
void shorty1_hand(unsigned char *c, int code);

#endif
