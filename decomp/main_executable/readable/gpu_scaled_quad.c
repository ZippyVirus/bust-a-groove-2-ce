/* Original Main Executable 8002D68C..8002D867, Confirmed.
 * Reconciled with the current Studio listing on 2026-11-04. This is readable
 * original logic, not the new CE hint policy. The command tag/OT high bytes are
 * retained. Width/height are multiplied before division, so odd glyph sizes
 * remain exact at unit scale. Scale is a full 32-bit o32 stack argument.
 */
#include "../../game_flow/readable/bag2_game_flow_types.h"
extern u32 *g_PrimNext;
extern void SetPolyFT4(void *),SetSemiTrans(void *,int);

void PolyFT4_DrawScaledCentered_Exe(u8 r,u8 g,u8 b,s16 cx,s16 cy,
    u8 u,u8 v,u16 clut,s16 w,s16 h,u16 tpage,int scale,int semi,u32 *ot)
{
    u32 *p=g_PrimNext;
    int product_x=scale*w,product_y=scale*h;
    int width=product_x>>12,height=product_y>>12;
    s16 left=cx-((width-(product_x>>31))>>1);
    s16 top=cy-((height-(product_y>>31))>>1);
    s16 right=left+width,bottom=top+height;
    g_PrimNext=p+10;
    SetPolyFT4(p);
    if(semi) {SetSemiTrans(p,1);tpage|=(semi-1)*0x20;}
    ((u8 *)p)[4]=r;((u8 *)p)[5]=g;((u8 *)p)[6]=b;
    *(s16 *)(p+2)=*(s16 *)(p+6)=left;
    *(s16 *)(p+4)=*(s16 *)(p+8)=right;
    *(s16 *)((u8 *)p+10)=*(s16 *)((u8 *)p+18)=top;
    *(s16 *)((u8 *)p+26)=*(s16 *)((u8 *)p+34)=bottom;
    p[3]=u|((u32)v<<8)|((u32)clut<<16);
    p[5]=(u8)(u+w)|((u32)v<<8)|((u32)tpage<<16);
    *(u16 *)(p+7)=u|((u16)(u8)(v+h)<<8);
    *(u16 *)(p+9)=(u8)(u+w)|((u16)(u8)(v+h)<<8);
    *p=(*p&0xFF000000u)|(*ot&0xFFFFFF);
    *ot=(*ot&0xFF000000u)|((u32)p&0xFFFFFF);
}
