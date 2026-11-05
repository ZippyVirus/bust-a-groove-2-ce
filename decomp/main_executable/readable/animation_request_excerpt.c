/* Verified branch excerpt of original Actor_RequestClip (80027B10).
 * This is documentation, not an installed replacement or a full decompilation.
 * 80027C60..80027CAC: logical clip <43 indexes byte table 80052B84;
 * logical 0 maps to physical 0. 80027CB0..80027D18 retains Pander's
 * 0/1 alternation and the ten transition substitutions (not expanded here).
 * 80027D58..80027D78: logical 106 (0x6A, standing idle) installs slower
 * transition steps 0x200/0x40; table 80052B94[106] maps it to physical 71.
 * Mode zero advances the existing request/fallback state. It does NOT mean
 * "start logical clip zero". This distinction explains the zero-intro port
 * startup: Match_UpdateFrame's D2 selects commands but queues no clip; D6
 * normally queues logical 0 during the preceding native chart intro.
 * Match_UpdateFrame J (8009D398 onward) calls the stage camera before consuming
 * SideAnim.next_clip through mode 1. The new CE shared camera helper supplies
 * only this missing initial queue entry. Original transition, paired-dancer,
 * root rebase and distance-clamp code remain responsible for playback.
 */
typedef unsigned char u8;
typedef unsigned short u16;

/* Confirmed statements within the dispatch branch, with omitted branches
 * explicit. The complete 1374-instruction routine remains only Likely. */
static unsigned ordinary_clip_branch(unsigned logical, unsigned physical,
                                     u16 *blend_step, u16 *blend_limit)
{
    const u8 *clip_map=(const u8 *)0x80052B84;
    if (logical<2 && physical>1) {           /* 80027C6C..80027C98 */
        *blend_step=0x200;
        *blend_limit=0x40;
    }
    return clip_map[logical];               /* 80027CA0..80027CA8 */
    /* Caller still applies Pander/transition substitutions. */
}
