/* MANUALLY MAINTAINED readable C. The clip start's per-character prop reset (Main Executable 8002B018..8002B168),
 * decompiled 2026-11-27 from the Studio bytes and checked against BAG1 USA 80031D90..80031E40 (the same code with
 * BAG1's character ids). Retail parts are BAG2's; the NEW CE part is marked.
 *
 * Context: the routine that starts a clip on an actor (it stores the clip at +0x154C, then this block). `s3` is the
 * actor's clip state (+0xA/+0xB cleared, +0x1C/+0x20 = the start frame), +0xD a hold flag.
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"

extern void Actor_SendEvent(u8 *actor, int code);   /* 80030600: g_ActorEventHandlers[actor side & 1][id](actor, code) */
extern void *g_PropResetCase[17];                    /* 80010CE0: jump table, ids 0..16 */

static void ClipStart_ResetProps(u8 *actor /* s0 */, const u8 *clip_state /* s3 */)
{
    if (actor[5] >= 2 || clip_state[0xD])           /* companions and held clips keep their props */
        return;
    Actor_SendEvent(actor, 1);                      /* left hand back to its default */
    Actor_SendEvent(actor, 4);                      /* right hand back to its default */
    Actor_SendEvent(actor, 0x12D);
    switch (actor[4]) {                             /* retail: `sltiu 17` then the jump table */
    case 1:                                         /* Strike: both guns out of his hands, palettes back */
    strike:
        Actor_SendEvent(actor, 0x44D);
        Actor_SendEvent(actor, 0x44F);
        Actor_SendEvent(actor, 0x457);
        Actor_SendEvent(actor, 0x459);
        break;
    /* the other cases send their own codes: 0x3E9; 0x51F; 0x583; 0x779 + 0x782; 0x7D1; 0x967 + 0x971; 0xA29
     * (8002B0C8..8002B160, by id through g_PropResetCase) */
    default:
        /* NEW CE (tools/port_clip_reset.py, beta report 2026-11-27): ids >= 17 branch to the stub 8002DA08, which
         * sends Strike (1G) (native id 24) to Strike's case. BAG1's own clip start resets BAG1 Strike the same way
         * (80031DF4), and his clips 43/46/50/56/63/77 draw the guns without dropping them. Before, nothing put
         * them away and they stayed in his hands for the rest of the stage. */
        if (actor[4] == 24)
            goto strike;
        break;
    }
}
