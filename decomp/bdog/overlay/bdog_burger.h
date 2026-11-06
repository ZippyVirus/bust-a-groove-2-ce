/* bdog_burger.h -- BAG1 Burger Dog's effect code (bdog_burger.c), entered from the overlay routines in
 * bdog_overlay.c. New CE code (a C port of BAG1 P_SHOPA1's overlay); see bdog_burger.c. */
#ifndef BDOG_BURGER_H
#define BDOG_BURGER_H

/* BAG1 801DAAE4: attack events (1 = take the burger out, 2 = throw it; frames = the request's length). */
void burger_attack(unsigned char *c, int value, int frames);
/* BAG1 801DAD48: per-frame hook (eye blink, hot-dog sprites, burger and the victim's flattening). */
void bdog_effect_frame(unsigned char *c);
/* BAG1 801DB064 (state part): forget the burger, the hits and the blink. */
void bdog_effect_reset(unsigned char *c);
/* BAG1 hand codes 0x65..0x67: show eye frame `frame` (0 open, 1 half, 2 shut); `force` redraws it. */
void bdog_eye(unsigned char *c, int frame, int force);
/* BAG1 hand codes 0x514..0x517 and 0: the hot-dog sprite in hand `hand` (0 left, 1 right) off / on. */
void bdog_hot_dog(int hand, int on);
/* bdog_overlay.c: the hand handler (the blink drives the eye through it, as BAG1 does). */
void bdog_hand(unsigned char *c, int code);

#endif
