/* Original excerpt of Exe_FrameUpdateA (8001361C), analysis only.
 * Reconciled 2026-11-03 with current Studio instructions and the original
 * snapshot under notes/gameplay_fixes_20261103/studio_reads/frame_*.
 * This is the final block 80013D64..80013E4F, not the complete director.
 * The actor/attack/solo selection preceding it is not represented here.
 * Unknown helper meanings retain their addresses. No enabled replacement.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
#define RAM(t,a) (*(volatile t *)(a))
extern void Camera_PlayPath(int,int,const void *); /* 8001467C */
extern void FUN_80014628(void);
extern void FUN_80014A6C(int,int);
extern void FUN_80014F54(int,int,int);
extern void FUN_800185AC(void);
extern void FUN_8001510C(void);
extern void Camera_BuildView(void);                /* 80017A50 */

/* The original final stage-camera callback is at 80013E18. Ported stages
 * replace that call with their shared wrapper. Native camera modes above
 * have therefore already changed the rendered eye/target when it runs.
 */
void Excerpt_Exe_FrameUpdateA_FinalCameraBlock(void)
{
    RAM(s32,0x8005E4BC)=-1;
    if(RAM(s32,0x8005E520)==1)
        Camera_PlayPath(0,0,(const void *)0x80052020);
    else if(RAM(s32,0x8005E520)==0)
        FUN_80014628();
    else if(RAM(s32,0x8005E520)==2)
        FUN_80014A6C(0,0);
    else if(RAM(s32,0x8005E520)==4)
        FUN_80014F54(0,0,0);
    FUN_800185AC();
    if(RAM(s32,0x8005E4C8)>0)FUN_8001510C();
    if(RAM(s32,0x8006EE84)<1)RAM(s32,0x8006EE84)=1;
    Camera_BuildView();
}
