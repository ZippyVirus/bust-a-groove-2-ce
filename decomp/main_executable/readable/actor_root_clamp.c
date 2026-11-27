/*
 * actor_root_clamp.c -- Actor_ClampRootTravel (Main Executable 8002A858..8002A937): compilable C, the vanilla
 * routine plus the CE guard as `#if BAG2CE`.
 *
 * DECOMPILED from the USA bytes (every instruction), PROVEN 2026-11-27 by tools/prove_exe.py
 * (tools/proof_units/exe_x3.py, unit Actor_ClampRootTravel) beside the USA executable, the CE prelink executable and
 * the disc's executable. Earlier analysis: notes/gameplay_fixes_20261103/native_clamp_listing.txt.
 *
 * Retail: the dancer's root (world position, actor + 0x810) may travel at most `limit` from `origin` in the x/z
 * plane; past it the anchor (actor + 0x14B8) is pulled back along the travel direction by the excess. Returns the
 * new anchor x (or 0 when inside the limit: v0 is the sltu result there).
 *
 * CE (prelink, tools/bag1_movement.py): the first two words became `j 8002DA20` / the frame push; the guard at
 * 8002DA20 keeps BAG2's clamp only for a native dancer (id < 19, costume < 2) on a native-framed stage (the word at
 * 80013E18 still the retail `jal 80017A50`, i.e. no BAG1 camera installed); anything else pops the frame and tail-
 * jumps to 800403E0, where the final link installs Bag1Actor_SoftClamp (tools/bag1_soft_clamp.py,
 * readable/bag1_soft_clamp.c). In the prelink image 800403E0 still holds other CE code (the retired Hamm stage
 * load); the proof stubs 800403E0 in all three images and records the call, so the guard is what is proven here.
 */
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct { s32 x, y, z, pad; } Vec32;

extern u32 IntegerSqrt(u32 value);                       /* 800452DC (PsyQ SquareRoot0) */
extern void NormalizeVector12(Vec32 *in, Vec32 *out);    /* 8004540C (PsyQ VectorNormalS-like, 12-bit) */
#if BAG2CE
/* NEW CE: the guard's inputs and target */
extern u32 g_CameraHookWord;                             /* 80013E18: 0x0C005E94 (jal 80017A50) unless a BAG1 camera is installed */
extern s32 Bag1Actor_SoftClamp(const Vec32 *origin, const Vec32 *world, u32 limit, Vec32 *anchor);   /* 800403E0 */
#define RETAIL_CAMERA_CALL 0x0C005E94u
#endif

s32 Actor_ClampRootTravel(const Vec32 *origin, const Vec32 *world, u32 limit, Vec32 *anchor)
{
    s32 dx, dz;
    u32 distance;
    Vec32 direction;

#if BAG2CE
    {   /* NEW CE guard 8002DA20: world = actor + 0x810 */
        const u8 *actor = (const u8 *)world - 0x810;
        if (!((actor[4] < 19) & (actor[6] < 2) & (g_CameraHookWord == RETAIL_CAMERA_CALL)))
            return Bag1Actor_SoftClamp(origin, world, limit, anchor);
    }
#endif
    dx = world->x - origin->x;
    dz = world->z - origin->z;
    distance = IntegerSqrt((u32)(dx * dx) + (u32)(dz * dz));
    if (!(limit < distance))
        return 0;
    direction.x = dx;
    direction.y = 0;
    direction.z = dz;
    NormalizeVector12(&direction, &direction);
    /* mult/mflo: the low 32 bits, then an arithmetic shift */
    anchor->x -= (s32)((u32)direction.x * (distance - limit)) >> 12;
    anchor->z -= (s32)((u32)direction.z * (distance - limit)) >> 12;
    return anchor->x;
}
