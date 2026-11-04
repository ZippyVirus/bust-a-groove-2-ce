/* Original BAG2 animation status, manually reconciled 2026-11-03.
 * Readable analysis only, not an enabled replacement. The original executable
 * bytes and current prelink bytes match at 8002A938..8002A9CB. Context:
 * Actor_GetAnimStatus calls this from 80027A80 after its request wait reaches0;
 * MatchEnd_WaitIdleAndBranch waits on bit0 for both dancers before exit.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#define R(T,a) (*(T *)(a))
typedef struct {
    u32 actor;u8 opaque04[12];u32 fraction;s32 rate;
    u8 opaque18[44];s32 request_wait;u8 opaque48[80];
} NativeAnimCtrl;
_Static_assert(sizeof(NativeAnimCtrl)==0x98,"native controller stride");
_Static_assert(__builtin_offsetof(NativeAnimCtrl,request_wait)==0x44,"native request wait");
extern s32 g_FrameStep; /* prelink8006EE8C */

/* 8002A938..8002A9CB, Confirmed. Bit0 predicts end on the next animation
 * update; bit1 reports nonzero clip-descriptor byte5 (meaning unknown). All arithmetic wraps as u32. */
u32 Anim_PeekEndFlags(NativeAnimCtrl *ctrl)
{
    u32 actor=ctrl->actor,advance,clip,frame,table,flags;
    if (!actor || R(u8,actor+4)==255)return 0;
    advance=(ctrl->fraction+((u32)ctrl->rate*(u32)g_FrameStep<<1))>>28;
    frame=R(u32,actor+0x1554)+advance;
    clip=R(u32,actor+0x154C);
    table=R(u32,actor+0x828);
    flags=frame>=R(u16,table+2*clip);
    table=R(u32,actor+0x82C);
    if (R(u8,R(u32,table+4*clip)+5))flags|=2;
    return flags;
}
/* 80027A80, original gate already read in the actor_clip Studio export.
 * This does not declare the rest of Actor_RequestClip as verified. */
u32 Actor_GetAnimStatus(NativeAnimCtrl *ctrl)
{
    return ctrl->request_wait<1?Anim_PeekEndFlags(ctrl):0;
}
