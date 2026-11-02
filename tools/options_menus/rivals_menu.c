/* Top-align Rivals while retaining logical rows 1/2/3 and native handlers.
 * The wrappers are resident only with the Title/Options overlay. */
#include "options_style.h"
typedef unsigned char u8;
#define PAGE (*(volatile u8 *)0x8009E58C)
#define ROW (*(volatile u8 *)0x80191AD5)
#define TWEAK (*(volatile u8 *)0x8004F687)
const char CE_RepeatRivalsLabel[]="REPEAT RIVALS";
extern void NativeFrame(int,int,short,int,int,int,int,int);
extern void NativeCursor(int);
extern void NativeText(int,int,int,int,int,int,int,int,const char *);

/* Fixed entry 800A0A00: the compiled native popup animator calls this. */
__attribute__((section(".text.rivals_frame")))
void CE_RivalsFrame(int x,int y,short w,int h,int r,int g,int b,int mode)
{
    NativeFrame(x,y-(PAGE==5?28:0),w,h,r,g,b,mode);
}
void CE_RivalsText(int r,int g,int b,int x,int y,int font,int a,int scale,const char *s)
{
    if(PAGE==5 && y==146 && r==128 && !(TWEAK&16)) return;
    /* Packed boolean choices remain indexed by saved bit (OFF=0, ON=1).
     * Move only their popup rows to Vibration's ON-above-OFF visual order. */
    if(*(volatile u8 *)0x8009E58D && x==OPTIONS_VALUE_X && PAGE==2) {
        /* CE_MenuText already top-aligns Soundtrack. Keep US above JP,
         * with the same lower baseline as native Vibration. */
        int bottom=62+(ROW-1)*28+OPTIONS_LEGACY_CHOICE_BOTTOM;
        if(y==bottom) y-=OPTIONS_LEGACY_CHOICE_BOTTOM-OPTIONS_CHOICE_BOTTOM;
    }
    if(PAGE==5 && *(volatile u8 *)0x8009E58D && x==OPTIONS_VALUE_X) {
        int top=62+ROW*28+OPTIONS_CHOICE_TOP;
        if(y==top) y+=OPTIONS_CHOICE_BOTTOM-OPTIONS_CHOICE_TOP;
        else if(y==top+OPTIONS_LEGACY_CHOICE_BOTTOM-OPTIONS_CHOICE_TOP)
            y-=OPTIONS_LEGACY_CHOICE_BOTTOM-OPTIONS_CHOICE_TOP;
    }
    NativeText(r,g,b,x,y-(PAGE==5?28:0),font,a,scale,s);
}
void CE_RivalsCursor(int kind)
{
    u8 row=ROW;
    if(PAGE==5)ROW=row-1;
    NativeCursor(kind);
    ROW=row;
}
