/* Top-align Rivals while retaining logical rows 1/2/3 and native handlers.
 * The wrappers are resident only with the Title/Options overlay. */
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
    NativeText(r,g,b,x,y-(PAGE==5?28:0),font,a,scale,s);
}
void CE_RivalsCursor(int kind)
{
    u8 row=ROW;
    if(PAGE==5)ROW=row-1;
    NativeCursor(kind);
    ROW=row;
}
