/* FROZEN COMPONENT BASELINE. Current reviewed source is menus.c; its changes
 * live in Ghidra. Do not change this file to bypass baseline verification.
 * CE submenu lifecycle and drawing. The existing Studio controller retains
 * settings, popup input, debug launches and CHARACTER POOL integration.
 * Linked into a separately mapped extension of the Title/Options overlay. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
#define U8(a) (*(volatile u8 *)(a))
#define U16(a) (*(volatile u16 *)(a))
#define U32(a) (*(volatile u32 *)(a))
#define STATE ((volatile u8 *)0x8009E58C)
#define SUB U8(0x80191AB8)
#define ROW U8(0x80191AD5)
#define ACTIVE U32(0x80191BE4)
extern void Loader(void), NativeMain(void), DrawCursor(int);
extern void TransitionStart(void);
extern int TransitionPeak(void);
extern void Effect(int,int,int,int);
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void LoadImage(const s16 *,const void *);
extern void SetSprt(void *), SetDrawTPage(void *,int,int,int);
/* Generated descriptors: pointer to immutable TIM, pixel width and height. */
typedef struct { const u8 *tim; u16 width, height; } Logo;
extern const Logo Logos[6];
static volatile int pending, pending_row, uploaded;

static int submenu(int page)
{
    return page == 1 ? 3 : page == 2 ? 4 : page == 3 ? 5 : 6;
}
static void request(int page,int row)
{
    pending = page + 1;
    pending_row = row;
    TransitionStart();
    Effect(0x201,-1,-1,-1);
}
void CE_MenuEnter(int page)
{
    request(page, ((volatile u8 *)0x8009E624)[page*2]);
}
void CE_MenuBack(void)
{
    int old = STATE[0];
    int page = ((volatile u8 *)0x8009E630)[old];
    int row = page ? ((volatile u8 *)0x8009E636)[old] : STATE[2];
    request(page,row);
}
void CE_MenuUpdate(void)
{
    if (pending && TransitionPeak()) {
        STATE[0] = pending - 1;
        ROW = pending_row;
        SUB = STATE[0] ? submenu(STATE[0]) : 0;
        U32(0x80191B50) = 2;
        U32(0x80191B54) = 0;
        pending = 0;
    }
    if (ACTIVE || pending) {
        U16(0x8005FD60)=0; U16(0x8005FD62)=0;
        U16(0x8005FD68)=0; U16(0x8005FD6A)=0;
    }
    Loader();
    /* The packed controller appends its value column after the retail frame.
     * Dispatch temporarily exposes zero for that compatibility check only. */
    if (STATE[0]) SUB = submenu(STATE[0]);
}
static void link_primitive(u32 *ot,u32 *prim)
{
    *prim = (*prim & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)prim & 0xFFFFFF);
}
static void heading(int page)
{
    const Logo *logo = &Logos[page];
    const u8 *tim = logo->tim;
    u32 *p, *ot;
    if (uploaded != page) {
        LoadImage((const s16 *)(tim+12),tim+20);
        LoadImage((const s16 *)(tim+56),tim+64);
        uploaded = page;
    }
    p = *(u32 **)0x80052E10;
    *(u32 **)0x80052E10 = p+7;
    SetSprt(p+2);
    p[3] = (p[3] & 0xFF000000) | 0x808080;
    ((s16 *)p)[8] = 256-logo->width/2;
    ((s16 *)p)[9] = 6;
    ((u8 *)p)[20] = 0; ((u8 *)p)[21] = 0;
    ((u16 *)p)[11] = (511<<6) | (960>>4);
    ((u16 *)p)[12] = logo->width;
    ((u16 *)p)[13] = logo->height;
    SetDrawTPage(p,1,1,0x1F); /* 4bpp texture page at (960,256). */
    ot = *(u32 **)0x8006EE88;
    link_primitive(ot,p+2);
    link_primitive(ot,p);
}
void CE_MenuDispatch(void (*native)(void))
{
    int page = STATE[0], row;
    const char *const *labels;
    if (!page) { native(); return; }
    SUB = submenu(page);
    heading(page);
    DrawCursor(0);
    labels = (const char *const *)(0x8009E5AC + page*20);
    for (row=0;row<3;row++) {
        int shade = 128;
        if (!row && (page==2 || page==5)) continue;
        /* The packed controller supplies its own dimmed CHARACTER POOL row. */
        if (page==5 && row==2 && !(U8(0x8004F687)&16)) continue;
        Text(shade,shade,shade,94,62+row*28,ROW==row?6:5,0,1,labels[row]);
    }
    SUB = 0;
}
