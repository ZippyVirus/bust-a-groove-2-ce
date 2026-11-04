/* Original BAG2 8002A858..8002A937. Analysis only, not a CE replacement.
 * Reconciled with original executable bytes and the unchanged body from
 * 8002A860 in CE. The first two CE words enter a separate CE policy guard.
 * Evidence: notes/gameplay_fixes_20261103/native_clamp_listing.txt.
 */
typedef int s32;
typedef unsigned int u32;
typedef struct { s32 x,y,z,pad; } Vec32;
extern u32 IntegerSqrt(u32 value);          /* 800452DC */
extern void NormalizeVector12(Vec32 *,Vec32 *); /* 8004540C, 12-bit direction */

s32 Actor_ClampRootTravel(const Vec32 *origin,const Vec32 *world,u32 limit,Vec32 *anchor)
{
    s32 dx=world->x-origin->x,dz=world->z-origin->z;
    u32 distance=IntegerSqrt((u32)dx*(u32)dx+(u32)dz*(u32)dz);
    Vec32 direction;
    if(distance<=limit)return 0;
    direction.x=dx;direction.y=0;direction.z=dz;
    NormalizeVector12(&direction,&direction);
    /* MIPS mult/mflo keeps the low32 bits before the arithmetic shift. */
    anchor->x-=(s32)((u32)direction.x*(distance-limit))>>12;
    anchor->z-=(s32)((u32)direction.z*(distance-limit))>>12;
    return anchor->x;
}
