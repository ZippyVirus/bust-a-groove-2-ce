/* port_reflect.h -- NEW CE CODE (2026-11-12), not original BAG1 or BAG2.
 *
 * Shared by every BAG1 port's attack effect: the result check native BAG2 attack effects make
 * when their attack arrives, and the source/target pair they swap when the attack is parried.
 *
 * Reconstructed from native Heat (costume 1, P1), decomp/heat/readable/heat_attack_result.c:
 *   Heat_CheckArrival 801CC860   on a g_JudgeTick frame:
 *                                  MatchSide[target].hit_flag_a (+0x2D) == 1   -> hit
 *                                  MatchSide[own side].attack_state (+0x2C) == 2 -> swap, relaunch
 *                                  otherwise                                    -> dodged
 *   Heat_SwapPair     801CC590   source <-> target
 *   Heat_Relaunch     801CC7A4   from the new source: wait timer_0x24/5*3, then fly timer_0x24/5,
 *                                  so the reflected attack arrives just before the next judgement.
 * Game Flow D6c (decomp/game_flow/readable/game_flow/match_update_frame.c) is the other half: a
 * counter sets the LAUNCHER's attack_state 2 (it stays with the side that launched, through every
 * re-counter), a landed hit sets the DEFENDER's hit_flag_a; a counter in the last bar before a
 * section end is cancelled (attack_state 0), which reads as a dodge here as in the native code.
 *
 * BAG1 never had a reflect (its effects only ever fly to side ^ 1), so a port must:
 *   - arm the pair at its attack event (port_pair_arm),
 *   - call port_result() exactly once per frame from its per-frame hook (an edge latch makes a
 *     repeated call on the same judgement, or a pause on that frame, harmless),
 *   - aim its travelling/impact stages at port_target(), never at c[CHAR_SIDE] ^ 1,
 *   - on PORT_REFLECT replay its travel from port_source() to port_target(), arriving
 *     port_reflect_arrive() frames later (the native wait + flight).
 * tools/check_port_compatibility.py check_attacks fails a port build whose effect code has no
 * attack_state == 2 comparison; tools/test_port_reflect.py runs this logic in unicorn.
 *
 * The includer provides u8 and s16 and links g_match_side (8005FC18) and g_judge_tick (8005FBC8)
 * as linker symbols, so the global-data relink moves them like every other resident global.
 */
#ifndef PORT_REFLECT_H
#define PORT_REFLECT_H

extern u8 g_match_side[2][0x32];         /* MatchSide, Studio 8005FC18 */
extern volatile u8 g_judge_tick;         /* g_JudgeTick, Studio 8005FBC8 */

#define PORT_SIDE_BAR        0x24        /* s16 timer_0x24: one bar of frames while an attack is out */
#define PORT_SIDE_ATTACK     0x2C        /* u8 attack_state: 2 = countered (the launcher's record) */
#define PORT_SIDE_HIT        0x2D        /* u8 hit_flag_a: landed on this side this bar */
#define PORT_CHAR_SIDE       5           /* actor +5: side */

enum { PORT_PENDING = 0, PORT_HIT = 1, PORT_REFLECT = 2, PORT_DODGED = 3 };

/* Sides, not actor pointers: the actor table holds both objects of a pair per side. */
typedef struct {
    u8 armed;            /* an attack is out and not yet resolved */
    u8 src, dst;         /* side the attack leaves from / flies to */
    u8 seen;             /* edge latch: this judgement frame was already read */
} PortPair;

/* At the attack event: from the dancer to the opponent (Heat_LoadPair). */
static inline void port_pair_arm(PortPair *p, const u8 *c)
{
    p->armed = 1;
    p->src = c[PORT_CHAR_SIDE];
    p->dst = c[PORT_CHAR_SIDE] ^ 1;
    p->seen = 0;
}

/* Heat_SwapPair */
static inline void port_pair_swap(PortPair *p)
{
    u8 t = p->src;
    p->src = p->dst;
    p->dst = t;
}

/* Heat_CheckArrival. c is the overlay's own dancer (the launcher). */
static inline int port_result(PortPair *p, const u8 *c)
{
    if (!g_judge_tick) {
        p->seen = 0;
        return PORT_PENDING;
    }
    if (p->seen || !p->armed)
        return PORT_PENDING;
    p->seen = 1;
    if (g_match_side[p->dst][PORT_SIDE_HIT] == 1) {
        p->armed = 0;
        return PORT_HIT;
    }
    if (g_match_side[c[PORT_CHAR_SIDE]][PORT_SIDE_ATTACK] == 2) {
        port_pair_swap(p);
        return PORT_REFLECT;
    }
    p->armed = 0;
    return PORT_DODGED;
}

/* Heat_Relaunch's timing, from the launcher's timer_0x24 (one bar). */
static inline int port_reflect_wait(const u8 *c)
{
    return *(s16 *)(g_match_side[c[PORT_CHAR_SIDE]] + PORT_SIDE_BAR) / 5 * 3;
}

static inline int port_reflect_flight(const u8 *c)
{
    return *(s16 *)(g_match_side[c[PORT_CHAR_SIDE]] + PORT_SIDE_BAR) / 5;
}

/* wait + flight: frames from the reflect to the arrival at the new target. */
static inline int port_reflect_arrive(const u8 *c)
{
    return port_reflect_wait(c) + port_reflect_flight(c);
}

#endif
