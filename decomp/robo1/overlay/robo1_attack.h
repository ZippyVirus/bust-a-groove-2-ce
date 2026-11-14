/* robo1_attack.h -- BAG1 Robo-Z's effect code (robo1_attack.c), entered from the overlay routines in
 * robo1_overlay.c. NEW CE code (a C port of BAG1 USA P_ROBOA1's overlay, 2026-11-14); see the sources and
 * notes/robo1_port/OVERLAY.md. */
#ifndef ROBO1_ATTACK_H
#define ROBO1_ATTACK_H

/* BAG1 801DA9A4: the attack event (value 0 starts the effect; every event re-arms it while it runs; `frames` =
 * frames left in the clip request): eight rings leave his head, an energy cylinder rises round the victim, then
 * electric sparks. */
void robo1_effect_attack(unsigned char *c, int value, int frames);
/* BAG1 801DACB8: per-frame hook (result state, then the phase's update and draw). */
void robo1_effect_frame(unsigned char *c);
/* BAG1 801DAD24 (state part after the node copies and hand code 0): effect off, phase 0, event count 0. */
void robo1_effect_reset(unsigned char *c);
/* BAG1 hand handler 801DA8B8, code 2100 (0x834): camera shake for 24 frames. */
void robo1_camera_shake(void);
/* Stage-11 hook (OVERLAY.md "stage-11 hooks"): nonzero when BAG1's stage-11 branches apply (BAG1 tested the
 * stage id, *(800979D4) == 11; here: the match runs on Robo-Z (1G)'s own stage). */
int robo1_bag1_stage11(void);

#endif
