/*
 * gaso_attack.h -- entry points of Gas-O's BAG1 effects (gaso_attack.c), called from his
 * overlay routines in gaso_overlay.c.
 */
#ifndef GASO_ATTACK_H
#define GASO_ATTACK_H

/* Attack wrapper (exe CharOverlay_HandlerC): a clip's type-0x10 event.
 * value 1 starts the glass-jar attack; frames = frames left in the request (BAG1 801DAAA4). */
void gas_attack(unsigned char *chr, int value, int frames);
/* Per-frame hook (exe CharOverlay_HandlerB): jar, gas burst, victim smoke, body puffs
 * (BAG1 801DAF54). */
void gas_frame(unsigned char *chr);
/* Hand code 0x76E: four jets of gas puffs from his node 8 (BAG1 801DA9C8). */
void gas_puffs_start(unsigned char *chr);
/* Init (exe CharOverlay_Setup), state part of BAG1 801DB078: nothing running. */
void gas_reset(void);

#endif
