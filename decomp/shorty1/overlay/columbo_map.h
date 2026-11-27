/* columbo_map.h -- BAG1 Columbo's node map, shared by Shorty (1G) and Columbo (1G). NEW CE code (2026-11-25: moved
 * here unchanged from shorty1_overlay.c's shorty1_columbo_map so that both ports use one implementation).
 *
 * BAG1 Columbo's node map is the same routine in both BAG1 files that carry it (Confirmed, word for word apart from
 * its own address: notes/columbo1_port/research/cmp_shorty.py, tools/test_columbo1_overlay.py):
 *   P_SYOWA1 801DA9F0  Columbo as Shorty's second actor (BAG1 exe 800392B8 calls it for id 12, side 0);
 *   P_PET_A1 801DA77C  Columbo as a dancer (BAG1 table 80057EC4[12]).
 * BAG1 +0x36B4 -> BAG2 +0x7CC, +0x36D2 -> +0x7EA, +0x36F2/3 -> +0x80A/B; +0x80C/D (BAG2-only feet pair) = 7, 5: his
 * legs 2->6->7 and 3->4->5 (the model, BAG1 P_PET_A2 child 0 = P_SYOWA2 child 2, 24 nodes), the nodes BAG2's own
 * Columbo maps write too (BAG2 Shorty's file 801CED3C, BAG2 Columbo's +0x113C). Written without static tables: in
 * Shorty (1G) the block's room holds code only. */
#ifndef COLUMBO_MAP_H
#define COLUMBO_MAP_H

static inline __attribute__((always_inline)) void columbo_track_map(unsigned char *chr)
{
    unsigned char *r1 = chr + 0x7CC, *r3 = chr + 0x7EA;
    int i;

    for (i = 0; i < 14; i++)
        r1[i] = (unsigned char)i;      /* root 1/2 tracks 0..13 */
    r1[14] = 16;
    r3[0] = 0; r3[1] = 2; r3[2] = 3; r3[3] = 12;
    r3[4] = 13; r3[5] = 14; r3[6] = 5; r3[7] = 7;
    chr[0x80A] = 12;                   /* BAG1 +0x36F2 */
    chr[0x80B] = 8;                    /* BAG1 +0x36F3 */
    chr[0x80C] = 7;
    chr[0x80D] = 5;
}

#endif
