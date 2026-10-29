/* CE submenu lifecycle and drawing. The existing Studio controller retains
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
extern void Loader(void), NativeMain(void), DrawCursor(int), DrawPanel(void);
extern void DrawScaled(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,void *);
extern void TransitionStart(void);
extern int TransitionPeak(void);
extern void Effect(int,int,int,int);
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void LoadImage(const s16 *,const void *);
extern void SetSprt(void *), SetDrawTPage(void *,int,int,int);
extern void RetailPopup(void), PopupAnimateOpen(void);
extern void PopupFrame(int,int,s16,int,int,int,int,int);
/* Generated descriptors: pointer to immutable TIM, pixel width and height. */
typedef struct { const u8 *tim; u16 width, height; } Logo;
extern const Logo Logos[6];
static volatile int pending, pending_row, uploaded;
static volatile int popup_open, popup_ready;

/* Keep logical row IDs/settings intact while removing the vacant title row. */
static int row_y(int row) { return 62 + (row - (STATE[0] == 2))*28; }

void CE_MenuText(const char *text,int x,int y,int font)
{
    if (STATE[0] == 2) y -= 28;
    Text(128,128,128,x,y,font,0,1,text);
}
int CE_MenuPopupReady(void) { return STATE[1] && popup_ready; }

void CE_MenuPopupHook(void)
{
    RetailPopup();
    if (!STATE[1]) { popup_open = popup_ready = 0; return; }
    if (!popup_open) {
        U32(0x80191ABC) = 304;
        U32(0x80191AC0) = row_y(ROW);
        U32(0x80191AC4) = U32(0x80191AC8) = 0;
        U32(0x80191ACC) = 42; U32(0x80191AD0) = 10;
        U8(0x80191AD4) = 0;
        U32(0x80191AF0) = 1; U32(0x80191AF4) = 0;
        U32(0x80191AF8) = 8; U32(0x80191AFC) = 2;
        popup_open = 1;
    }
    popup_ready = U32(0x80191AC4) == 42 && U32(0x80191AC8) == 10;
    if (popup_ready)
        PopupFrame(304,row_y(ROW),42,10,128,128,128,0);
    else
        PopupAnimateOpen();
}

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
    if (ACTIVE || pending || (STATE[1] && !popup_ready)) {
        U16(0x8005FD60)=0; U16(0x8005FD62)=0;
        U16(0x8005FD68)=0; U16(0x8005FD6A)=0;
    }
    Loader();
    /* The packed controller appends its value column after the retail frame.
     * Dispatch temporarily exposes zero for that compatibility check only. */
    if (STATE[0]) SUB = submenu(STATE[0]);
}
static void heading(int page)
{
    const Logo *logo = &Logos[page];
    const u8 *tim = logo->tim;
    int width = logo->width;
    int reload = uploaded != page;
    if (reload) {
        LoadImage((const s16 *)(tim+12),tim+20);
        LoadImage((const s16 *)(tim+56),tim+64);
        uploaded = page;
    }
    /* Rasterized at the retail OPTION MODE scale, including its 25px box. */
    DrawScaled(128,128,128,48,27,0,0,(511<<6)|(960>>4),
        logo->width,logo->height,width,25,0x1F,0,0,*(void **)0x8006EE88);
    if (reload) {
        /* Queue GP0(01h) before the quad. A return from character select can
         * retain cached texture/CLUT data despite the fresh VRAM upload. */
        u32 *p = *(u32 **)0x80052E10;
        u32 *ot = *(u32 **)0x8006EE88;
        *(u32 **)0x80052E10 = p+2;
        p[0] = 0x01000000 | (*ot & 0xFFFFFF);
        p[1] = 0x01000000;
        *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    }
}
static void help_sprite(int x,int y,int w,int h,unsigned sprite,int dv,int dc)
{
    DrawScaled(128,128,128,x,y,U8(sprite+6),U8(sprite+7)+dv,U16(sprite+12)+dc,
        w,h,w,h,U16(sprite+14),0,0,*(void **)0x8006EE88);
}
void CE_MenuDispatch(void (*native)(void))
{
    int page = STATE[0], row;
    const char *const *labels;
    if (!page) { native(); return; }
    SUB = submenu(page);
    heading(page);
    row = ROW;
    if (page==2) ROW = row-1;
    DrawCursor(0);
    ROW = row;
    labels = (const char *const *)(0x8009E5AC + page*20);
    for (row=0;row<3;row++) {
        int shade = 128;
        if (!row && (page==2 || page==5)) continue;
        /* Rivals row 2 is Repeat Rivals; packed row 3 is Character Pool. */
        Text(shade,shade,shade,94,row_y(row),ROW==row?6:5,0,1,labels[row]);
    }
    DrawPanel();
    /* Retain the native X OK / Triangle EXIT control legend. */
    help_sprite(282,205,20,14,0x8009BF30,0,0);
    help_sprite(306,209,44,8,0x8009BF60,0,0);
    help_sprite(358,205,20,14,0x8009BF30,28,128);
    help_sprite(382,209,92,8,0x8009C0E0,0,0);
    SUB = 0;
}
