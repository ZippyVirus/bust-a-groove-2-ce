/* port_rider.h -- NEW CE CODE (2026-11-15), not original BAG1 or BAG2.
 *
 * BAG2's stage-11 "rider" size for a BAG1 port's attack effects (user request 2026-11-15: "ensure 1st groove
 * characters attacks work properly on robo z gold's second groove stage", and on Robo-Z (1G)'s stage).
 *
 * BAG2's own characters shrink a rider's effects in their kind-11 branches (sizes / 14 or / 10, tools/stage11_view.py,
 * notes/robo_giant_20261114/STAGE11_SITES.md); BAG1 shrank a tiny dancer's on its stage 11 (e.g. Hamm's burger: "only
 * stage 11's special branch divides the scale by eight", decomp/hamm/hamm_burger.c). Most ports already size their
 * effects by the dancer's base scale (heat1_attack.c len(), Pinky's bag1_len, Gas-O's own_len), which shrinks with
 * the dancer; effects with fixed BAG1 sizes (Hamm's and Burger Dog's burger) use port_rider() instead.
 *
 * A dancer is a rider when the stage object's rider view says so (tools/stage11_view.py): byte +3 == 11 (BAG2's stage
 * 11 INIT and Robo-Z (1G)'s stage set it; every other stage loads it as 0) and its side (+5 & 1) differs from
 * g_Stage11Side (801EA08C, the giant side; 2 = both tiny on Robo-Z (1G)'s stage). The factor is BAG2's 1/14 on its own
 * stage (real kind byte 0 == 11, the helicopter rider) and BAG1's 1/8 on Robo-Z (1G)'s (its tiny rooftop dancers).
 *
 * The includer provides u8, s8 and s32 and links g_stage (8008A2C8, the stage object pointer) and g_stage11_side
 * (801EA08C) as linker symbols, so the global-data relink moves g_stage like every other resident global.
 */
#ifndef PORT_RIDER_H
#define PORT_RIDER_H

extern u8 *volatile g_stage;
extern volatile s8 g_stage11_side;

static __attribute__((noinline)) s32 port_rider(const u8 *actor, s32 v)
{
    const u8 *so = g_stage;
    if (!so || so[3] != 11 || (actor[5] & 1) == g_stage11_side)
        return v;
    return so[0] == 11 ? v / 14 : v / 8;
}

#endif
