/* Additional Studio allocation. Original menu code and frozen baseline remain intact. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "remap_policy.h"
#define B(a) (*(volatile u8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define PAGE B(0x8009E58C)
#define ROW B(0x80191AD5)
#define POPUP_HEIGHT 56 /* Native frame adds an eight-pixel border on each side. */
/* TWEAKS row of CONTROLLER REMAP: 1 since 2026-11-18 (TWEAKS > SOUNDTRACK removed, rows below moved up; was 2). */
#define REMAP_ROW 1
/* A pointer word is intentional: the relinker moves the save base, while +63
 * addresses the two reserved bytes in the expanded save, before route flags. */
extern u8 * volatile save;
extern u8 * volatile work;
static int pending, opened, choice, ready, player, saving, status, header_reload;
static u16 draft[2];
extern void PreviousUpdate(void), PreviousDispatch(void (*)(void)), PreviousPopup(void);
extern void RetailUpdate(void), DrawPanel(void), DrawCursor(int);
extern void TransitionStart(void), PopupAnimateOpen(void);
extern int TransitionPeak(void);
extern void PopupFrame(int,int,short,int,int,int,int,int);
extern void Text(int,int,int,int,int,int,int,int,const char *);
extern void Effect(int,int,int,int);
extern void LoadImage(const short *,const void *);
extern int MemCard_ProbeRetry(int), MemCard_SaveRetry(int);
extern void DrawScaled(int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,void *);
extern void NativeHelpSprite(int,int,int,int,unsigned,int,int);
const char CE_RemapLabel[] = "CONTROLLER REMAP";
static const char *const names[12] = {"","UNUSED","JAMMER","DODGE",
    "UP","RIGHT","DOWN","LEFT","TRIANGLE","CIRCLE","CROSS","SQUARE"};
static const char *const shoulders[4] = {"L1","L2","R1","R2"};
static int popup_y(void) { return 34+ROW*18; }
static int choice_column(int id) { return id<4?0:id<8?1:2; }
static int choice_row(int id) { return id-(id<4?1:id<8?4:8); }
/* Inset the entire choice group beyond the native frame's eight-pixel edge. */
static int choice_x(int id) { return id<4?256:id<8?372:436; }
static void sound(int id) { Effect(id,-1,-1,-1); }
static u16 stored(int p) {
    int at=p && save[0x91]>=2?0x92:0x3F;
    return save[at]|((u16)save[at+1]<<8);
}
static void put(int row,int v) {
    draft[player]=(draft[player]&~(15u<<(row*4)))|(v<<(row*4));status=0;
}
static int shown(int row) {
    return ce_remap_shown(draft[player],row,B(0x8005FBBC+player));
}
static int changed(void) { return draft[0]!=stored(0)||draft[1]!=stored(1); }
static void commit(void) {
    u8 old[7];int i,result;
    static const u8 offsets[7]={0x3F,0x40,0x92,0x93,0x91,0x10,0x12};
    u16 old_bgm=*(u16 *)(save+0x12),old_se=*(u16 *)(save+0x14);
    saving=0;
    if(MemCard_ProbeRetry(0)!=0) {status=2;return;}
    for(i=0;i<7;i++)old[i]=save[offsets[i]];
    save[0x3F]=draft[0];save[0x40]=draft[0]>>8;
    save[0x92]=draft[1];save[0x93]=draft[1]>>8;
    if((save[0x91]&3)!=3)save[0x91]=2; /* Preserve extended rival-pool flags. */
    save[0x10]=B(0x8005E6B8);
    *(u16 *)(save+0x12)=B(0x8008A332);
    *(u16 *)(save+0x14)=H(0x8006EFA8);
    result=MemCard_SaveRetry(0);
    if(result) {
        for(i=0;i<7;i++)save[offsets[i]]=old[i];
        *(u16 *)(save+0x12)=old_bgm;*(u16 *)(save+0x14)=old_se;
        status=3;return;
    }
    work[0x3F]=save[0x3F];work[0x40]=save[0x40];
    work[0x92]=save[0x92];work[0x93]=save[0x93];work[0x91]=save[0x91];
    status=1;
}
static void block(void) {
    H(0x8005FD60)=H(0x8005FD62)=H(0x8005FD68)=H(0x8005FD6A)=0;
}
static void transition(int to) { pending=to; TransitionStart(); sound(0x201); }
static void text(const char *s,int x,int y,int selected) {
    Text(128,128,128,x,y,selected?6:5,0,1,s);
}
static void dot(int x,int y) {
    /* Complete TimSprite at BFE8: U/V +0E/F, CLUT +14, tpage +16. */
    DrawScaled(128,128,128,x,y,B(0x8009BFF6),B(0x8009BFF7),H(0x8009BFFC),
        16,16,16,16,H(0x8009BFFE),0,0,*(void **)0x8006EE74);
}
static void value(int v,int x,int y,int selected) {
    if (v<4 || v>11) { text(names[v<12?v:1],x,y,selected); return; }
    /* Exact retail command-row crops, uploaded by this page because the match
     * sprite bank is not resident in Options. Each icon retains its own CLUT. */
    DrawScaled(128,128,128,x,y,(v-4)*21,32,
        ((496+(v==10?5:v==11?4:v-4))<<6)|60,21,13,21,13,
        31,0,0,*(void **)0x8006EE74);
}
static void selector_arrow(int x,int right) {
    /* Native Japanese character-select arrow, 12x12; right is reflected. */
    DrawScaled(128,128,128,x,62,right?12:0,48,(502<<6)|60,
        12,12,12,12,31,0,0,*(void **)0x8006EE74);
}
void CE_RemapUpdate(void) {
    u16 keys=H(0x8005FD62)|H(0x8005FD6A);
    if (PAGE==1 && ROW==REMAP_ROW && !W(0x80191BE4) && (keys&0x840) && !pending) {
        transition(6); block();
    }
    if (pending && TransitionPeak()) {
        const u8 *tim;
        if(pending==6) {
            static const short clut[4]={960,511,16,1},pixels[4]={960,256,63,25};
            tim=(const u8 *)0x800A1000;
            LoadImage(clut,tim+20);LoadImage(pixels,tim+64);
            tim=(const u8 *)0x800A7AC0;
            LoadImage((const short *)(tim+12),tim+20);
            LoadImage((const short *)(tim+216),tim+224);
            tim=(const u8 *)0x800A3600;
            LoadImage((const short *)(tim+12),tim+20);
            LoadImage((const short *)(tim+56),tim+64);
            draft[0]=stored(0);draft[1]=stored(1);player=0;
            opened=ready=saving=status=0;header_reload=1;
        } else {
            /* Restore the Tweaks logo in the shared upload slot. */
            tim=*(const u8 **)0x800A3F08;
            LoadImage((const short *)(tim+12),tim+20);
            LoadImage((const short *)(tim+56),tim+64);
        }
        PAGE=pending; ROW=pending==6?0:REMAP_ROW; pending=0;
        B(0x80191AB8)=3; W(0x80191B50)=2; W(0x80191B54)=0;
    }
    if (PAGE!=6) { if(pending)block(); PreviousUpdate(); return; }
    if(saving==2) {
        commit();
        if(status==1)transition(1);
        keys=0;
    }
    if (!pending && !saving && !W(0x80191BE4)) {
        if (!opened) {
            if(keys&0x10) {
                if(changed()) {saving=1;status=0;}
                else transition(1);
            }
            else if(keys&0x1000) { ROW=ROW?ROW-1:5; sound(0x200); }
            else if(keys&0x4000) { ROW=ROW<5?ROW+1:0; sound(0x200); }
            else if(!ROW && (keys&0xA840)) {player^=1;status=0;sound(0x200);}
            else if((keys&0x840) && ROW==5) {draft[player]=0;status=4;sound(0x201);}
            else if((keys&0x840) && ROW>=1 && ROW<=4) {
                choice=shown(ROW-1);
                opened=1; ready=0;
                W(0x80191ABC)=228;W(0x80191AC0)=popup_y();
                W(0x80191AC4)=W(0x80191AC8)=0;
                W(0x80191ACC)=240;W(0x80191AD0)=POPUP_HEIGHT;
                B(0x80191AD4)=0;W(0x80191AF0)=1;W(0x80191AF4)=0;
                W(0x80191AF8)=16;W(0x80191AFC)=8;sound(0x201);
            }
        } else if (ready) {
            if(keys&0x10) { opened=0;sound(0x201); }
            else if(keys&0x840) { put(ROW-1,choice);opened=0;sound(0x201); }
            else if(keys&0x1000) { choice=choice==1?11:choice-1;sound(0x200); }
            else if(keys&0x4000) { choice=choice==11?1:choice+1;sound(0x200); }
            else if(keys&0xA000) {
                int col=(choice_column(choice)+(keys&0x2000?1:2))%3;
                int row=choice_row(choice);
                if(!col && row>2)row=2;
                choice=(col==0?1:col==1?4:8)+row;sound(0x200);
            }
        }
    }
    block(); B(0x80191AB8)=3; RetailUpdate();
    if(saving==1)saving=2; /* Render SAVING before the synchronous card call. */
}
void CE_RemapPopup(void) {
    if(PAGE!=6) {PreviousPopup();return;}
    if(!opened)return;
    ready=W(0x80191AC4)==240 && W(0x80191AC8)==POPUP_HEIGHT;
    if(ready)PopupFrame(228,popup_y(),240,POPUP_HEIGHT,128,128,128,0);
    else PopupAnimateOpen();
}
void CE_RemapDispatch(void (*native)(void)) {
    int i;
    if(PAGE!=6) {PreviousDispatch(native);return;}
    DrawScaled(128,128,128,48,27,0,0,(511<<6)|60,252,25,252,25,
        31,0,0,*(void **)0x8006EE88);
    if(header_reload) {
        u32 *p=*(u32 **)0x80052E10,*ot=*(u32 **)0x8006EE88;
        *(u32 **)0x80052E10=p+2;p[0]=0x01000000|(*ot&0xFFFFFF);p[1]=0x01000000;
        *ot=(*ot&0xFF000000)|((u32)p&0xFFFFFF);header_reload=0;
    }
    dot(72,ROW==5?180:60+ROW*20);
    text("PLAYER",94,62,!ROW);
    if(!opened) {
        /* The P1/P2 arrows only while the PLAYER row is selected. */
        if(!ROW){selector_arrow(288,0);selector_arrow(350,1);}
        text(player?"P2":"P1",312,62,!ROW);
    }
    for(i=0;i<4;i++) {
        text(shoulders[i],94,82+i*20,ROW==i+1);
        if(!opened)value(shown(i),312,82+i*20,ROW==i+1);
    }
    text("RESET TO DEFAULT",94,182,ROW==5);
    if(opened && ready) {
        dot(choice_x(choice)-18,popup_y()+5+choice_row(choice)*14);
        for(i=1;i<12;i++) {
            value(i,choice_x(i),popup_y()+6+choice_row(i)*14,i==choice);
        }
    }
    DrawPanel();
    if(!opened) {
        if(saving)text("SAVING...",94,162,0);
        else if(status==2)text("NO MEMORY CARD",94,162,0);
        else if(status==3)text("SAVE FAILED",94,162,0);
    }
    NativeHelpSprite(282,205,20,14,0x8009BF30,0,0);
    NativeHelpSprite(306,209,44,8,0x8009BF60,0,0);
    NativeHelpSprite(358,205,20,14,0x8009BF30,28,128);
    NativeHelpSprite(382,209,92,8,0x8009C0E0,0,0);
    B(0x80191AB8)=0;
}
