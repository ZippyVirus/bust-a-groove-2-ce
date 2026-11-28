/* Shared output boundary for imported BAG1 stage cameras: the director's pose (eye, target, roll) copied to BAG2's
 * camera as BAG1's view-matrix code reads it (BAG1 80016C1C / 80016CD4).
 * 2026-11-27 (user: "Implement the bag1 camera system and rendering to all 1st Groove stages"): no eye clamp. BAG1
 * clamps nothing; its solo splines take the eye below the Y = 0 floor, and its floor routines (and the dancers'
 * floor shadows) then skip the whole floor, which the ported floor code still does (it reads this rendered eye Y,
 * 8005E53C). The 128 clamp of 2026-10-29 kept the eye just above the floor, where BAG1's one-corner tile test drops
 * rows of tiles (notes/bag1_floor_analysis_20261127/BAG1_STAGE_DRAW.md, BAG1_CAMERA.md; runtime A/B on Gas-O's stage,
 * runtime/camera_ab.py). Native attack/result cameras do not pass through here. Requires R/u32/s32. */
static __inline__ __attribute__((always_inline))
void Bag1Camera_CopyPose(u32 eye, u32 target, u32 roll)
{
    int i;
    for (i=0; i<3; ++i) {
        R(s32,0x8005E538u+4*i) = R(s32,eye+4*i);
        R(s32,0x8005E4A8u+4*i) = R(s32,target+4*i);
    }
    R(s32,0x8005E560) = R(s32,roll);
}
