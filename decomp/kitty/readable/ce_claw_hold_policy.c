/* NEW CE policy, not decompiled original. Reference for the guarded instruction
 * block emitted by tools/kitty_claw_visibility.py. The original anchor writes,
 * speed and native control timer stay outside/unchanged by this replacement.
 * Both costumes/sides have their own private claw records and flag offsets.
 */
static short CE_ClawHoldY(short y,short speed,unsigned stage,unsigned camera_call)
{
    short next=(short)(y+speed*2);
    int ceiling=stage==11?7000:3000;
    if(next>ceiling)
        next=(stage==11 || camera_call!=0x0C005E94u)?7000:3000;
    return next;
}
/* Reaching the native ceiling parks the claw at the native stage11 offscreen
 * height immediately on ported stages. It does not extend the attack or add
 * a longer ascent. Companion Y retains the original pre-clamp sum. The next
 * native hold update copies the primary pose into both victims' anchors.
 * All release-side flag/phase writes retain original behavior.
 */
