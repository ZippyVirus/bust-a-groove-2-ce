/* strike1_attack.h -- BAG1 Strike's effect code (strike1_attack.c), entered from the overlay
 * routines in strike1_overlay.c. New CE code (a C port of the BAG1 JP P_STRIA1 overlay); see
 * strike1_attack.c. */
#ifndef STRIKE1_ATTACK_H
#define STRIKE1_ATTACK_H

/* JP 801D5B3C: forget every shot and spark (init). */
void shot_reset(void);
/* JP 801D5B8C: the attack: one shot from each gun, each with an impact at the opponent. */
void shots_both(unsigned char *c);
/* JP 801D5C10: one shot from gun `gun` (1 = left, node 26; 0 = right, node 27), no impact
 * (hand codes 1120 / 1121). */
void shot_one(unsigned char *c, int gun);
/* JP 801D6A4C: per-frame hook: gun spins, then every shot and spark. */
void strike1_tick(unsigned char *c);
/* JP 801D6588 / 801D662C: CLUT row 8 (+which) of his first model TIM shows row `n` of the
 * palette table (hand codes 0, 1110..1113). */
void strike1_palette(unsigned char *c, int which, int n);
/* JP 801D6B4C: the palettes are redrawn at the next request (init). */
void strike1_palette_reset(void);
/* Hand codes 1114..1117 (JP 801D6914..801D696C) and 0: start (angle 0) / stop the spin of
 * gun point `which` (0 = node 17, left; 1 = node 21, right); stopping puts it back to angle 0. */
void strike1_spin(unsigned char *c, int which, int on);

#endif
