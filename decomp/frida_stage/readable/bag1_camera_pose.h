/* Shared output boundary for imported BAG1 stage cameras. The solo splines
 * can put the eye below the stage's Y=0 floor after dancer-relative offsets.
 * Keep clearance at the rendered pose, leaving the spline and target intact.
 * Native attack/result cameras bypass this boundary. Requires R/u32/s32. */
#define BAG1_CAMERA_MIN_Y 128
static __inline__ __attribute__((always_inline))
void Bag1Camera_CopyPose(u32 eye, u32 target, u32 roll)
{
    int i;
    for (i=0; i<3; ++i) {
        R(s32,0x8005E538u+4*i) = R(s32,eye+4*i);
        R(s32,0x8005E4A8u+4*i) = R(s32,target+4*i);
    }
    if (R(s32,0x8005E53C) < BAG1_CAMERA_MIN_Y)
        R(s32,0x8005E53C) = BAG1_CAMERA_MIN_Y;
    R(s32,0x8005E560) = R(s32,roll);
}
