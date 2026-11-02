/* heat1_attack.h -- BAG1 Heat's effect code (heat1_attack.c), entered from the overlay routines
 * in heat1_overlay.c. New CE code (a C port of BAG1 P_HEATA1's overlay); see heat1_attack.c. */
#ifndef HEAT1_ATTACK_H
#define HEAT1_ATTACK_H

/* BAG1 801DAA10: launch a fire column (attack event; frames = the request's length). */
void fire_launch(unsigned char *c, int frames);
/* BAG1 801DC7EC: per-frame hook (eye blink, then fire update and draw). */
void fire_frame(unsigned char *c);
/* BAG1 801DA940: forget every fire, burst ring and spark (init). */
void fire_reset(void);
/* BAG1 801DC6C8: eye blink driver; request -1 = reset, 1 = start a blink, 0 = run. */
void heat1_blink(unsigned char *c, int request);
/* BAG1 hand codes 0 and 101..106: copy eye frame `frame` (0 open, 1 half, 2 shut) over eye
 * `eye` (0 / 1) of his face texture; `force` redraws it even if it is already shown. */
void heat1_eye(unsigned char *c, int eye, int frame, int force);
/* heat1_overlay.c: the hand handler (the blink drives the eyes through it, as BAG1 does). */
void heat1_hand(unsigned char *c, int code);

#endif
