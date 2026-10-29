/*
 * pinky_tarot.h -- entry points of Pinky's tarot-card attack effect (pinky_tarot.c),
 * called from her overlay routines in pinky_overlay.c.
 */
#ifndef PINKY_TAROT_H
#define PINKY_TAROT_H

/* Attack wrapper (exe CharOverlay_HandlerC): a clip's type-0x10 event.
 * value 0 = deal a card into her hand, 2 = throw; frames = frames left in the request. */
void tarot_attack(unsigned char *chr, int value, int frames);
/* Per-frame hook (exe CharOverlay_HandlerB): update and draw the cards. */
void tarot_frame(unsigned char *chr);
/* Init (exe CharOverlay_Setup): no cards in flight. */
void tarot_reset(void);

#endif
