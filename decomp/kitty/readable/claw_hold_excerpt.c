/* Original BAG2, Kitty-N normal/P1, excerpt of 801CE068, NOT enabled CE code.
 * Only phase6 at801CE5E4..801CE75F is reconstructed here. Other phases and
 * the stage11 tail callback remain outside this excerpt. Current Studio and
 * overlay_99_1 instructions are the evidence. Full-function confidence stays
 * Likely; the anchor writes and 3000/7000 height limits below are Confirmed.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
#define F(t,p,o) (*(t *)((u8 *)(p)+(o)))
extern void *g_DancerObjects[4];         /* 80060E30 */
extern u8 *g_StageObject;               /* 8008A2C8 */
extern u8 g_SideControls[2][0x98];       /* 80060CC8 */
extern s16 g_ClawTargetYOffset;         /* 801D2CAE */
extern u8 g_ClawStage11Done;            /* 801D2CA6 */
extern u8 g_ClawStage11Arg;             /* 801D2CA7 */
extern u8 g_KittyClaw[0x48];            /* 801D2974 */
extern void Kitty_ClawDrawPose(void *attacker); /* 801CEA18, Likely name */

void Kitty_ClawHeldPhase_Excerpt(void *attacker)
{
    unsigned opponent=F(u8,attacker,5)^1;
    void *target=g_DancerObjects[opponent*2];
    void *companion=g_DancerObjects[opponent*2+1];
    u8 *c=g_KittyClaw;
    Kitty_ClawDrawPose(attacker);        /* native call precedes anchor update */
    if(F(s32,g_SideControls[F(u8,target,5)],0x44)>0) {
        F(s32,target,0x14B8)=F(s16,c,8);
        F(s32,target,0x14BC)=F(s16,c,10)-g_ClawTargetYOffset;
        F(s32,target,0x14C0)=F(s16,c,12);
        if(companion && F(u8,companion,0)) {
            F(s32,companion,0x14B8)=F(s16,c,16);
            F(s32,companion,0x14BC)=F(s16,c,10)-g_ClawTargetYOffset;
            F(s32,companion,0x14C0)=F(s16,c,20);
        }
        /* Native computes/stores both short Ys before clamping only primary Y.
         * It adds speed*2, independent of the frame-step value in this phase.
         * These are physical anchors, so raising the limit changes movement,
         * not just draw visibility. */
        F(s16,c,18)=F(s16,c,10)+F(s16,c,0x1A)*2;
        F(s16,c,10)=F(s16,c,18);
        if(*g_StageObject==11) {
            if(F(s16,c,10)>7000)F(s16,c,10)=7000;
        } else if(F(s16,c,10)>3000)F(s16,c,10)=3000;
    } else if(*g_StageObject==11) {
        F(s16,c,0x40)=7;
        g_ClawStage11Arg=1;
    } else {
        F(u8,c,0x44)=0;
    }
    g_ClawStage11Done=0;
}
