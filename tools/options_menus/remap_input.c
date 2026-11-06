/* Linked at a vacated character-table slot AFTER the global-data relink.
 * Nothing writes the original table in Studio. Both timing history rings retain
 * their 148-entry format; raw UI/pause input remains untouched. */
typedef unsigned short u16;
typedef unsigned char u8;
#include "remap_policy.h"
#define H(a) (*(volatile u16 *)(a))
#define W(a) (*(volatile int *)(a))
static const u16 masks[12]={0,0,8,2,0x1000,0x2000,0x4000,0x8000,16,32,64,128};
static u16 map(u16 raw,int side) {
    volatile u8 *p=(volatile u8 *)0x8005490B;
    unsigned cfg,out=raw&~15u,i;
    if(side && *(volatile u8 *)0x8005495D>=2)p=(volatile u8 *)0x8005495E;
    cfg=ce_remap_profile(p[0]|((unsigned)p[1]<<8));
    static const u8 bits[4]={4,1,8,2};
    for(i=0;i<4;i++) {
        unsigned id=(cfg>>(i*4))&15;
        if(raw&bits[i]) {
            unsigned m=id<12?masks[id]:0;
            if(!id)m=bits[i];
            if((id==2||id==3) && *(volatile u8 *)(0x8006105C+side)>=2)
                m=id==2?32:64; /* command mode: original FBBC + relink 14A0 */
            out|=m;
        }
    }
    return out;
}
void CE_RemapHistory(void) {
    int n=W(0x80061B98)+1,side,j;
    int state=W(0x8005FC54);
    int active=(state==15||state==19||state==23);
    if(n>=148)n=0;
    W(0x80061B98)=n;
    for(side=0;side<2;side++)for(j=0;j<3;j++) {
        u16 v=H(0x80061BA0+side*8+j*2);
        if(active)v=map(v,side);
        H(0x80061258+side*0x4A0+n*8+j*2)=v;
    }
}
