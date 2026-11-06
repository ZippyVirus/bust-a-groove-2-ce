/* Original BAG2 excerpts, reconciled with Studio instructions 2026-11-03.
 * Actor_InitTransform 8002B40C, tail 8002B5A4..8002B620: Confirmed.
 * Actor_GetCameraTarget 80014068..800140E8: Confirmed.
 * These are readable original behavior, not the new CE stage scaling policy.
 * Model +18/+1C/+20 supply scaled XYZ reference offsets. Only the Y offset's
 * use as camera height is confirmed here; the other axes' purpose is unknown.
 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#define R(T,A) (*(T *)(A))

void Actor_InitTransform_ModelOffsets(u32 actor, unsigned short scale)
{
    u32 model = R(u32,actor+0x28);
    int axis;
    for (axis=0; axis<3; ++axis)
        R(s32,actor+0x1534+4*axis) =
            (R(s32,model+0x18+4*axis) * (s32)scale) / 4096;
    /* Native code uses mult/mflo and adds4095 before sra12 when negative. */
}

extern void Actor_GetWorldCenter(u32 actor, s32 *out);
void Actor_GetCameraTarget(u32 actor, s32 *out)
{
    unsigned bias;
    Actor_GetWorldCenter(actor,out);
    out[1] = (out[1]+R(s32,actor+0x1538)) >> 1;
    bias = R(u8,0x8004F310+R(u8,actor+4));
    if (bias) out[1] += (R(s32,actor+0x1538)*(s32)bias) >> 4;
}
