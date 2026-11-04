/* BAG1's soft root-travel limit for ported BAG1 dancers (Frida, Hamm, Pinky) and, since
 * 2026-11-02, for any dancer on a BAG1-framed stage. The guard now identifies
 * those stages by their installed camera; native ending origins can differ
 * from spawn deliberately and must not select this spawn-centred policy.
 *
 * BAG1 80031574 folds each clip's end-of-clip root motion into the anchor at a clip
 * change (the same as BAG2's rebase 8002A7DC, which ported dancers now run again), and
 * BAG1 8003161C then pulls the anchor back while the dancer is outside radius 480 of
 * spawn: anchor -= (position - spawn) >> 5 per update. BAG2's clamp 8002A858 is hard
 * (radius 440) and, on BAG1-framed stages, centred on the unframed spawn, so ported
 * dancers either drifted (both native paths) or snapped back at every clip change
 * (both skipped). Evidence: notes/pinky_port/PORTING_LOG.md 2026-10-29.
 *
 * Entered from the clamp guard 8002DA20 (tools/bag1_movement.py) with BAG2's clamp
 * arguments: a0 = origin, a1 = actor + 0x810 (world position). Installed at link
 * time into the retired Hamm_Stage_Load slot (tools/bag1_soft_clamp.py).
 */
typedef int s32;
typedef unsigned int u32;
/* Fields relative to the position pointer (actor + 0x810); plain loads, nothing else
 * runs during the call. */
#define F(type, offset) (*(type *)(position + (offset) - 0x810))

void Bag1Actor_SoftClamp(const void *origin, unsigned char *position)
{
    s32 dx = F(s32, 0x810) - F(s32, 0x1524);         /* from spawn (framed) */
    s32 dz = F(s32, 0x818) - F(s32, 0x152C);
    /* radius 480 at BAG1's actor scale 132, scaled to this actor's base scale */
    u32 limit = (u32)F(s32, 0x1514) * 40;            /* 480 * base / 132 = base * 40 / 11 */
    (void)origin;
    /* dist^2 * 121 > (base * 40)^2; no overflow below ~5900 units (BAG1 roots stay under ~2400).
     * x * 121 = (x << 7) - (x << 3) + x: one multiply (and its hazard padding) fewer. */
    u32 d2 = (u32)(dx * dx + dz * dz);
    if ((d2 << 7) - (d2 << 3) + d2 > limit * limit) {
        F(s32, 0x14B8) -= dx >> 5;
        F(s32, 0x14C0) -= dz >> 5;
    }
}
