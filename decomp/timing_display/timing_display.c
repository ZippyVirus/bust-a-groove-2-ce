/* Game Flow timing feedback. Original timing/judgement routines remain authoritative.
 * Imported into the existing Studio program by tools/timing_display.py.
 * Addresses here are PRELINK, and are processed by the normal CE relinker.
 */
#include "../game_flow/readable/bag2_game_flow_types.h"
#include "../game_flow/readable/game_flow_globals.h"
#include "../game_flow/readable/bag2_game_flow_externals.h"
#include "../../tools/options_menus/remap_policy.h"
#include "../game_flow/match_judge/bag2ce.h"   /* BAG2CE 0: the vanilla routines (tools/prove_game_flow.py, 2026-11-27) */

/* The per-function optimization attributes below retain the existing reviewed
 * HUD reservations (10480/10484 bytes). Native packet/state comparisons cover
 * the unchanged score/stock paths. No overlay or packet allocation grows.
 */

/* Separate linker symbols prevent GCC from sharing a LUI across globals
 * that the CE RAM relinker moves to different upper halves. */
#undef g_SideAnim
extern SideAnim g_SideAnim[2]; /* @0x8005E2E8 */
#undef g_MatchSide
extern MatchSide g_MatchSide[2]; /* @0x8005FC18 */
#undef g_GameType
extern s16 g_GameType; /* @0x8005E6A4 */
#undef g_FrameStep
extern s32 g_FrameStep; /* @0x8006EE8C */
#undef g_OrderingTableTop
extern void * g_OrderingTableTop; /* @0x8006EE74 */
#undef g_BeatIndex
extern s16 g_BeatIndex; /* @0x8005F7C0 */
#undef g_SectionTurn
extern s8 g_SectionTurn; /* @0x8005FB4A */
#undef g_CommandsStarted
extern u8 g_CommandsStarted; /* @0x8005FC06 */
#undef g_FramesSinceBar
extern s16 g_FramesSinceBar; /* @0x8005FB54 */
#undef g_FramesSinceBeat
extern s16 g_FramesSinceBeat; /* @0x8005FB5E */
#undef g_XaClock
extern s32 g_XaClock; /* @0x8008A354 */
#undef g_BarStartFrame
extern s16 g_BarStartFrame; /* @0x8005FC0E */
#undef g_BarFrames
extern s16 g_BarFrames; /* @0x8005FC04 */
#undef g_BarBeat
extern s16 g_BarBeat; /* @0x8005FB74 */
#undef g_BeatTimes
extern s16 g_BeatTimes[]; /* @0x8005F7E0 */
#undef g_ChartScoringBeats
extern s16 g_ChartScoringBeats; /* @0x8005F7D8 */
#undef CE_PadHead
extern s32 CE_PadHead; /* @0x800606F8 */
#undef CE_PadHistory
extern u8 CE_PadHistory[]; /* @0x8005FDB8 */
#undef g_PlayerCommandMode
extern u8 g_PlayerCommandMode[2]; /* @0x8005FBBC */
/* The native gauge's timestamp is updated only by the final-input mask at
 * 4EDAC. 4EDB4 also includes command-entry arrows and must not drive a cursor. */
extern u16 CE_TimingFinalMasks[3]; /* @0x8004EDAC */
/* Native command tables, [character][mode][actor side] -> sequence pointers by
 * command id (the long table by id-50). Sequences are stored final-first and
 * zero-terminated (pad_input.c, PadJudge_ReadBar/CountCommandSteps). */
extern const u16 **CE_CommandTableShort[]; /* @0x8004EDCC */
extern const u16 **CE_CommandTableLong[]; /* @0x8004F00C */
extern u8 *CE_ActorSlots[4]; /* @0x80060E30 */
#undef g_FlowStep
extern s32 g_FlowStep; /* @0x8005E7BC */
#undef g_SectionBeatsLeft
extern s16 g_SectionBeatsLeft; /* @0x8005FB48 */
#undef g_NextSectionType
extern u8 g_NextSectionType; /* @0x8005FC0D */
#undef g_BeatAheadIndex
extern s16 g_BeatAheadIndex; /* @0x8005FBDA */
#undef g_BarJudged
extern u8 g_BarJudged; /* @0x8005FC01 */
extern u8 CE_StockTables[28]; /* @0x8009EC28 */
#undef g_MatchTimer
extern s32 g_MatchTimer; /* @0x8006EE78 */
#undef g_ScorePanelPulse
extern u8 g_ScorePanelPulse[2]; /* @0x8005FB42 */
#undef g_ScoreFlashRequest
extern u8 g_ScoreFlashRequest[2]; /* @0x8005FBC6 */
#undef g_ScoreShakeRequest
extern u8 g_ScoreShakeRequest[2]; /* @0x8005FC12 */
#undef g_ScorePanelFx
extern ScorePanelFx g_ScorePanelFx[2]; /* @0x8009EE10 */
#undef g_AttackStockAnim
extern AttackStockAnim g_AttackStockAnim[2]; /* @0x8009EE40 */

extern u32 TimingGauge_TimeToX(int t);
extern void Command_SelectNext(void);
extern void TimingGauge_ScaleToPixels(int centre);
extern void PolyFT4_DrawScaledCentered_Exe(u8,u8,u8,s16,s16,u8,u8,u16,s16,s16,u16,int,int,void*);
extern void Meter_HintLabel(int side,int word,int button,int alpha,int scale); /* meter_hud.c */
extern Rgb4 ButtonGlowColor[8];
extern s16 ButtonPopup_X[2];

typedef struct { s16 x; u8 age, kind; } Marker;
typedef struct { Marker input, award; s32 last_clock; s16 judged_time; u8 pending, human; s16 input_time; } Feedback;
_Static_assert(sizeof(Marker)==4 && sizeof(Feedback)==20,"Fixed timing state layout");
_Static_assert(sizeof(SideAnim)==36 && sizeof(MatchSide)==50,"Native input ABI");
_Static_assert(sizeof(TimSprite)==48 && sizeof(SPRT)==20,"Native GPU ABI");
/* Small initialized, writable allocation inside the reclaimed HUD routine space.
 * No runtime heap or unallocated BSS. OFF bypasses pad/history/effect processing.
 * Practice defaults to the same feedback plus its native pink phase cursor.
 */
u8 CE_TimingMode = 1;                /* 0 OFF, 1 PARTIAL (default), 2 FULL */
u8 CE_PracticeTimingMode = 2;
Feedback CE_TimingState[2] = {0};
enum { JUST_BUTTON_Y=0x79 };

static __attribute__((noinline)) void rect(int x,int y,int w,int h,u32 rgb)
{
    s16 r[4] = {x,y,w,h};
    if(rgb!=0x007040) rgb|=0xFF000000u;
    Tile_AddRect(r,(const u8*)&rgb,OT_TOP_SLOT(3));
}

static const u16 button_masks[8]={0x20,0x40,0x10,0x80,0x2000,0x8000,0x1000,0x4000};

static const u8 command_icons[8][4]={
    {0xd8,0x40,3,0},{0x80,0x4d,3,0},{0xb6,0x4d,4,14},{0xcc,0x4d,4,14},
    {0x80,0x40,9,3},{0x96,0x40,9,2},{0xac,0x40,9,0},{0xc2,0x40,9,1}
};

/* New CE hints. The original attack-state/power parity (Match_UpdateFrame D6a)
 * determines the recipient, including a reflected attack. One preferred binding
 * per hint keeps the display compact; explicit remaps remain authoritative. */
/* fade[0] Dodge, fade[1] Attack/Parry (word): each its own 0..128 brightness. */
typedef struct { s16 beat; u8 power,word,fade[2]; } ActionHint;
_Static_assert(sizeof(ActionHint)==6,"Hint state keeps its reviewed size");
ActionHint CE_ActionHints[2]={0};
/* Song title intro (new CE, see the end of this file): ticks since it appeared, 0..128 fade. */
#include "song_title_data.h"
typedef struct { s16 timer; u8 alpha,pad; } SongTitle;
SongTitle CE_SongTitle={0};
#if BAG2CE   /* NEW CE: the action hints (used only by Hud_DrawButtonPopup's CE call) */
static __attribute__((noinline)) u8 *hint_save(void)
{
    /* Opaque return keeps expanded-save offsets out of the native-field relink,
     * exactly as select_pool.c's established pool_block helper. */
    return (u8 *)g_SaveUnlockFlags-0x17;
}
#endif
/* Shared native SPRT packet construction. Callers supply packed GPU words;
 * texture page and OT semantics are identical to the original score/stock.
 * slot = top-OT entry | g_HudSprites index << 4 for the texture page (score,
 * stock and command icons use sheet 0; the result banners sheets 2 and 8). */
__attribute__((noinline)) void hud_sprite(u32 xy,u32 uvclut,u32 wh,u32 rgb,int slot)
{
    u32 *p=g_PrimNext,*ot=(u32*)g_OrderingTableTop+(slot&15);g_PrimNext=p+7;
    p[0]=0x01000000|((u32)(p+2)&0xffffff);p[1]=0xE1000600|g_HudSprites[slot>>4].tpage;
    p[2]=0x04000000|(*ot&0xffffff);p[3]=0x64000000|rgb;p[4]=xy;p[5]=uvclut;p[6]=wh;
    *ot=(*ot&0xff000000u)|((u32)p&0xffffff);
}
#define XY(x,y) ((u16)(x)|((u32)(u16)(y)<<16))
#define UVC(u,v,c) ((u8)(u)|((u32)(u8)(v)<<8)|((u32)(u16)(c)<<16))
/* The hint words' sheet rectangles and colours (tools/hud_hints.py) moved to meter_hud.c with the drawing,
 * 2026-11-22. */
enum { FILL_FLASH=0xF8, BEAT_FX_TICKS=8, FILL_STEP=56 };
static const s16 guidance_scale[BEAT_FX_TICKS]={4608,5120,4864,4352,4096,3968,4032,4096};
#if BAG2CE   /* NEW CE: action_label, hint_word, fade_step, action_hints */
static __attribute__((noinline)) __attribute__((optimize("no-tree-ter"))) void action_label(int side,int word,u8 alpha,int bounce)
{
    u8 *save=hint_save(); unsigned at=side && save[0x91]>=2?0x92:0x3F;
    unsigned profile=ce_remap_profile(save[at]|((unsigned)save[at+1]<<8)),mode=g_PlayerCommandMode[side];
    int dodge=word==7; unsigned priorities=dodge?0x9C:0xC6; /* low two bits first: L1/R2/L2/R1 or R1/L2/L1/R2 */
    int i,row=-1,button,age,scale=3072,action=2+dodge;

    for(i=4;i--;priorities>>=2) {
        unsigned r=priorities&3,id=(profile>>(r*4))&15;
        if(!id && r==2 && mode<2)id=2;
        if(id==(unsigned)action || (mode>=2 && id==(unsigned)action+7)) {row=r;break;}
    }
    if(row<0 && mode<2)return;
    button=row<0?action+2:row;
    /* The JUST button popup's pop (Hud_DrawButtonPopup, 12 ticks of half a sine):
     * on the fourth beat the binding grows from its 0.75x rest to 1.75x, about
     * the popup's own on-screen size, and settles back (user, 2026-11-05). */
    age=g_XaClock-g_BeatTimes[g_BarBeat+3];
    if(bounce && (unsigned)age<12)scale+=g_SinTable[(age<<11)/12];
    /* The word and its binding: meter_hud.c Meter_HintLabel (moved there 2026-11-22 with the glow it gained, as
     * this unit's slots were full). */
    Meter_HintLabel(side,word,button,alpha,scale);
}
/* Which hints are available this frame: the Attack/Parry word (6/8, 0 none)
 * plus 16 while Dodge is. Early returns keep one shared fade tail below. */
extern u8 CE_CombatBytes[32] __asm__("CE_Combat");   /* combat.c CombatSide[2], read as bytes here */
static __attribute__((noinline)) __attribute__((optimize("no-thread-jumps"))) int hint_word(int side,ActionHint *h)
{
    MatchSide *m=&g_MatchSide[side],*other=&g_MatchSide[side^1],*source=0;
    int end,dodge=0,power;
    if(other->attack_state && (other->attack_power&1)) source=other;
    else if(m->attack_state && !(m->attack_power&1)) source=m;
    power=source?source->attack_power:0;
    if(h->power!=power)h->beat=g_BeatIndex;
    h->power=power;
    /* Native D6b/D6c rejects responses during these unavoidable victim holds. */
    if(!g_CommandsStarted || g_FlowStep!=3 || g_GameType>=3 || g_SectionTurn!=3 ||
       m->recover_bars>0 || !m->command_id ||
       (m->last_attacker&~1)==6 || m->last_attacker==15)return 0;
    /* Ahead-beat index at which this section ends (D2: BeatsLeft counts down
     * as the ahead index advances, so the sum is constant in a section). */
    end=g_BeatAheadIndex+g_SectionBeatsLeft;
    if(source) {
        /* Parry and Dodge both span the whole response bar: the launch is
         * judged just after the previous fourth beat (offset 0), the response
         * beats are offsets 1..4. Dodge showed only on beats 3/4 until
         * 2026-11-17 (user: "throughout the 4 beats"). Tracking power also
         * starts a new response window for a reflected attack. */
        dodge=((unsigned)(g_BeatIndex-h->beat)<5)<<4;
        /* D6c (match_update_frame.c): a counter judged with fewer than four
         * section beats left only cancels the attack, never reflects it. The
         * response bar is the next unjudged one, and its judge runs with the
         * ahead index at its start + 4. So Parry is absent for the whole last
         * bar before a solo or the song's end (user, 2026-11-05). Dodge still
         * works there and stays. Counters need no attack stock (D6c never reads
         * +0x1B; only D6d's launch does), so Parry shows with an empty stock. */
        if(end-g_BarBeat-(g_BarJudged?4:0)<8)return dodge;
        power=8;
    } else if(m->attack_state || !m->attack_stock || CE_CombatBytes[16*(side^1)+9])return 0;
    else power=6;   /* NEW CE 2026-11-24 (user: the JAMMER hint "should be gone when no attacks are available"): not while
                     * the opponent is knocked down (CombatSide.kd_bars, +9), where D6d refuses a launch (match_judge.c);
                     * 0 under CLASSIC, which never sets it */
    /* The section clock leads by four ticks; use the actual chart timestamp.
     * Eight fade ticks plus four for the native buffered display. D6d launches
     * only while g_SectionBeatsLeft > 3 at the bar judge, so an attack entered
     * in the last bar before a solo is refused (result cleared, clip 0x7B).
     * BeatTimes[end-1] is the solo's first beat (runtime: the 2-beat boundary
     * end-3 was 3416, solo 3476), so end-5 is four beats before it: the whole
     * dead bar. Was end-3 (two beats) until 2026-11-12; the user asked for 4. */
    if((unsigned)(g_NextSectionType-1)<2 && end>=5 && g_XaClock>=g_BeatTimes[end-5]-12)return dodge;
    return dodge|power;
}
static __attribute__((noinline)) u8 fade_step(u8 alpha)
{
    int step=g_FrameStep*16;
    return alpha>step?alpha-step:0;
}
static __attribute__((noinline)) void action_hints(int side)
{
    ActionHint *h=&CE_ActionHints[side]; int w=hint_word(side,h);
    /* Dodge, then Attack/Parry: each holds full brightness while available and
     * fades over 8 game ticks when not (Dodge cut off abruptly until 2026-11-05). */
    h->fade[0]=w&16?128:fade_step(h->fade[0]);
    if(w&15) {h->fade[1]=128;h->word=w&15;} else h->fade[1]=fade_step(h->fade[1]);
    if(h->fade[0])action_label(side,7,h->fade[0],w&16);
    if(h->fade[1])action_label(side,h->word,h->fade[1],w&15);
}
#endif

/* Result banners: compact equivalents of the five retail constructors
 * (hud_words_banners_panels.c: Result_DrawLose1P 80092FB8, Win1P 800931E0,
 * P1Wins 80093404, P2Wins 80093620, Draw 80093840). Each wrote its one or two
 * sprites out in full (2460 bytes); one table and the shared packet writer
 * give the same packets, buffer order and OT links (test_timing_display.py
 * compares them with retail), and their ranges fund the 2026-11-05 hint and
 * burst changes. Records: x, y, sheet, u/v offsets, CLUT row, w, h. */
typedef struct { s16 x,y; u8 sheet; s8 du,dv; u8 row,w,h; } Banner;
static const Banner banners[11]={
    {0x83,0x67,2,0,-0x21,11,0x6B,0x21},{0xF5,0x6B,2,0x74,-0x1C,11,0x87,0x1A}, /* lose (1P) */
    {0x99,0x67,2,0,-0x21,10,0x6B,0x21},{0x10B,0x6A,2,0,-0x68,10,0x5C,0x1B},  /* win (1P) */
    {0x59,0x66,8,0,0,0,0xEB,0x24},{0x14B,0x6A,2,0,-0x68,10,0x5C,0x1B},       /* 1P wins */
    {0x5C,0x67,8,0,0x24,0,0xE5,0x21},{0x148,0x6A,2,0,-0x68,10,0x5C,0x1B},    /* 2P wins */
    {0xAE,0x68,2,0,0x70,0,0xA4,0x1F},                                       /* draw */
    /* 2026-11-12: the two intro banners (hud_words_banners_panels.c 80092A10 READY,
     * 80092B28 GO; one caller each, Match_UpdateFrame section F). Same packets. */
    {0x9D,0x67,2,0,-0x43,13,0xC5,0x22},{0xCB,0x68,2,0x5C,-0x68,13,0x69,0x20}};
/* which = first record | count << 4, so every native entry is one j + li. */
static __attribute__((noinline)) void banner(int which)
{
    const Banner *b=banners+(which&15); const TimSprite *t;
    for(which>>=4;which--;b++) {
        t=&g_HudSprites[b->sheet];
        hud_sprite(XY(b->x,b->y),UVC(t->u+b->du,t->v+b->dv,t->clut+b->row*0x40),
            XY(b->w,b->h),0x808080,1|b->sheet<<4);
    }
}
void Result_DrawLose1P(void){banner(0x20);}
void Result_DrawWin1P(void){banner(0x22);}
void Result_DrawP1Wins(void){banner(0x24);}
void Result_DrawP2Wins(void){banner(0x26);}
void Result_DrawDraw(void){banner(0x18);}
void Hud_DrawReady(void){banner(0x19);}
void Hud_DrawGo(void){banner(0x1A);}

/* 800916F8 HudPopup_DrawMissText (hud_lamp_meter_and_popups.c), rebuilt here
 * 2026-11-17. Retail: Font_DrawText(0x80,0x80,0x80, text_x, text_y, palette 13
 * (the yellow), 0, font 2, first string of g_ChallengerTextSets[g_TextSetIndex]
 * = "MISS"), then the 3/4-bar timer; a text-only pop-up frees its slot at the end.
 * NEW CE (user, 2026-11-17): a miss whose final press fell outside the Good
 * window says EARLY or LATE instead, in the same font, palette and place as MISS.
 * The word comes from the side's timing_offset (press - 4th beat, written only
 * by PadJudge_FinishBar at the bar judge, so it holds for the text's 3/4 bar;
 * D6b's miss test is |offset| > Good), judged against the nearest 4th beat: the
 * window opens 5 ticks after the previous judge, so a press more than half a bar
 * (g_BarFrames / 2) before this bar's 4th beat came after the previous one: LATE. A wrong command inside the window, and
 * every CPU miss (CPU offsets are only ever the Good or Just window), keeps MISS. NEW CE 2026-11-25: a miss caused by
 * a Just attack piercing the side's Guard, Counter or combo finisher says PIERCED (combat.c CE_Pierced). */
#undef g_HudPopups
extern HudPopupSide g_HudPopups[2]; /* @0x8009EF70 */
#undef g_ChallengerTextSets
extern char **g_ChallengerTextSets[]; /* @0x80052B40 */
#undef g_TextSetIndex
extern u8 g_TextSetIndex; /* @0x8005E6A6 */
#undef g_JudgeWindowGood
extern s8 g_JudgeWindowGood; /* @0x8005FBF1 */
/* Drawn from MISS's left edge (font 2 advances, retail glyph table 800524A0:
 * MISS 38, EARLY 48, LATE 39 pixels). */
#if BAG2CE
static const char miss_words[3][8]={"EARLY","LATE","PIERCED"};
#endif
extern u8 CE_Pierced[2];   /* combat.c: the defence was pierced (NEW CE 2026-11-25) */
void HudPopup_DrawMissText(HudPopup *p)
{
    const char *text=*g_ChallengerTextSets[g_TextSetIndex];
#if BAG2CE   /* NEW CE 2026-11-17 / 2026-11-25: EARLY, LATE, PIERCED */
    int good=g_JudgeWindowGood,w=0,
        off=g_SideAnim[p>=g_HudPopups[1].popup].timing_offset;
    /* A press after the judge (beat 4 + Good) belongs to the next bar's window and
     * reads as more than half a bar early: it was late for the beat before. */
    if(off+(g_BarFrames>>1)<0||off>good) w=2;
    else if(off+good<0) w=1;
    if(CE_Pierced[p>=g_HudPopups[1].popup]) w=3;   /* a pierced Guard / Counter / finisher (user, 2026-11-25) */
    if(w) text=miss_words[w-1];
#else
    int w;                                         /* retail: the text set's first string (MISS) */
#endif
    Font_DrawText(0x80,0x80,0x80,p->text_x,p->text_y,13,0,2,text);
#if BAG2CE
    /* int sum: the s16 timer never nears 32767 (duration 3/4 bar) */
    if((p->text_timer=w=p->text_timer+g_FrameStep),w>=p->text_duration) {
#else
    if((p->text_timer=w=(s16)(p->text_timer+g_FrameStep)),w>=p->text_duration) {   /* retail: the s16 sum */
#endif
        p->text_timer=p->text_duration=0;
#if BAG2CE
        CE_Pierced[p>=g_HudPopups[1].popup]=0;
#endif
        if(p->type<0) p->state=0;
    }
}

/* Preserve the original 12-vblank sine-envelope button animation. */
void Hud_DrawButtonPopup(u8 side)
{
    ButtonPopup *b=&g_ButtonPopup[side]; MatchSide *m=&g_MatchSide[side];
    int angle,scale,s,icon=-1; u16 mask; const u8 *d;
#if BAG2CE
    action_hints(side);                            /* NEW CE: the JAMMER / PARRY / DODGE hints */
#endif
    if (g_JudgeTick && m->perfect==1 && m->result_kind) {
        mask=m->result_kind==1?g_SideAnim[side].first_mask:m->first_mask;
        for(icon=0;icon<8;icon++) if(mask==button_masks[icon]) break;
        if(icon==8) icon=-1;
        if(icon>=0) {
            b->icon=icon; b->timer=0; b->active=1;
            d=command_icons[icon];
            b->clut=g_HudSprites[d[2]].clut+d[3]*0x40;
        }
    }
    if(b->active!=1) return;
    b->timer+=g_FrameStep;
    if(b->timer>11) { b->timer=12; b->active=0; }
    angle=(b->timer<<10)/12+0x200;
    s=g_SinTable[angle&0xfff]; scale=(s>>1)+0x800;
    PolyFT4_DrawScaledCentered_Exe(0x80,0x80,0x80,ButtonPopup_X[side],JUST_BUTTON_Y,
        b->icon<4?g_HudSprites[0].u-0x38:g_HudSprites[0].u+(b->icon-4)*22-0x80,
        b->icon<4?g_HudSprites[0].v+b->icon*24+0x60:g_HudSprites[0].v+0x40,
        b->clut,b->icon<4?40:21,b->icon<4?24:12,g_HudSprites[0].tpage,
        b->icon<4?scale:scale*2,0,OT_TOP_SLOT(1));
    if(angle<=0x400)
        PolyFT4_DrawScaledCentered_Exe((ButtonGlowColor[b->icon].r*s)>>12,
            (ButtonGlowColor[b->icon].g*s)>>12,(ButtonGlowColor[b->icon].b*s)>>12,
            ButtonPopup_X[side],JUST_BUTTON_Y,g_HudSprites[0].u-0x38,g_HudSprites[0].v-0x40,
            g_HudSprites[1].clut+0x100,55,32,g_HudSprites[0].tpage,(scale*15)/10,2,OT_TOP_SLOT(2));
}

/* CE code (new, not decompiled original). No independent animation clock: the
 * green section shows its progress only while a beat flashes: one third on native
 * beat 1, two on beat 2, all on beat 3, returning to the native dark row between
 * flashes. The red box answers at the exact beat-4 judge centre.
 * guidance is side+1, zero for the native entry/Mix mode, or -1 for an
 * unavailable command. The latter suppresses both native and CE beat effects.
 * Native CLUT rows at runtime: 67 = normal green (0,0x40,0), 66 = the game's own
 * flash green (0x50,0xD8,0), 69/68 = red and red flash. Rows share silhouette
 * indices, so filled pixels switch to row 66 with no new texture or palette. */
static __attribute__((noinline)) void command_frame(int x,int y,int guidance)
{
    int i,mid=0,end=0,fill=0,age=BEAT_FX_TICKS,shade,u,v,lit=0; u16 clut;
    u32 *mode; SPRT *s;
    int animate=guidance>=0;
    if(!animate) guidance=0;
    if(animate && g_CommandsStarted && g_FramesSinceAheadBeat<5) {
        if((g_BeatAheadIndex&3)==0) end=-1; else mid=-1;
    }
    /* Guided rows never use the native whole-row lead flash, including the one
     * before the first beat: zero beats looks exactly like between beats. */
    if(guidance) mid=0;
    if(guidance && g_CommandsStarted && g_BeatIndex>0) {
        age=g_XaClock-g_BeatTimes[g_BarBeat+3];
        /* Beats 1,2,3 each add a segment. The flash is all or nothing: full brightness
         * for its whole length, then the native dark row with no fade or remnant. */
        for(i=0;i<3;i++) {
            int beat=g_XaClock-g_BeatTimes[g_BarBeat+i];
            if(beat>=0) {
                fill+=FILL_STEP;
                if(beat<BEAT_FX_TICKS) lit=FILL_FLASH;
            }
        }
    } else guidance=0;
    if(guidance) {
        /* Native red flash leads by four ticks; hold it through the bounce. */
        if((unsigned)age<BEAT_FX_TICKS) end=-1;
    }
    for(i=0;i<7;i++) {
        if(i==6) x++;
        clut=g_HudSprites[3].clut+(i==6?end+5:mid+3)*0x40;
        u=g_HudSprites[0].u+((i==0||i==6)?0x96:i==5?0xa8:0x88);
        v=g_HudSprites[0].v+((i==0||i==6)?0x4d:0x70);
        if(i==6 && (unsigned)age<BEAT_FX_TICKS && !g_ButtonPopup[guidance-1].active) {
            PolyFT4_DrawScaledCentered_Exe(0x7f,0x7f,0x7f,x+14,y+8,
                u,v,clut,28,17,g_HudSprites[0].tpage,guidance_scale[age],1,OT_TOP_SLOT(3));
            continue;
        }
        /* Steps land on piece boundaries, so a piece is wholly lit or wholly
         * native. All lit pieces share one brightness, independent of arrow entry. */
        shade=0x7f;
        if(i<6 && lit && fill>i*28) { shade=lit; clut-=0x40; }
        mode=(u32*)g_PrimNext; s=(SPRT*)(mode+2); g_PrimNext=mode+7;
        s->tag=0x04000000; s->code=0x66;
        s->r0=s->g0=s->b0=shade;
        s->x0=x; s->y0=y; s->w=28; s->h=17;
        s->clut=clut; s->u0=u; s->v0=v;
        mode[0]=0x01000000; mode[1]=0xE1000600|g_HudSprites[0].tpage;
        OT_LINK(OT_TOP_SLOT(3),s); OT_LINK(OT_TOP_SLOT(3),mode);
        x+=28;
    }
}

/* Retain the public native ABI, including its packet-equivalent Mix flash. */
void Hud_DrawCommandFrame(s16 x,s16 y) { command_frame(x,y,0); }

/* Packet-equivalent native draw-mode reset; keeps its original entry point. */
void Hud_AddResetDrawMode(void)
{
    u32 *p=g_PrimNext;
    g_PrimNext=p+2; p[0]=0x01000000; p[1]=0xE1000600;
    OT_LINK(OT_TOP_SLOT(3),p);
}

/* Both visible modes use the revamped feedback. FULL adds the native pink
 * phase cursor; OFF skips cosmetic input/history work entirely. */
static inline int feedback_enabled(void)
{
    return CE_TimingMode && (g_GameType!=3 || CE_PracticeTimingMode);
}

/* Called at the existing ordinary o32 next-command call, after final native
 * judgement and BEFORE it clears input_time/entered_cmd. Never judges input.
 */
void CE_TimingNext(void)
{
    int s,t;
    if(feedback_enabled()) for(s=0;s<2;s++) {
        Feedback *f=&CE_TimingState[s]; SideAnim *j=&g_SideAnim[s]; MatchSide *m=&g_MatchSide[s];
        if(j->input_time>=0 && m->result_kind) {
            /* CPUs have no pad timestamp: retail writes input_time=0 and
             * chooses a signed timing_offset at judgement. Plot that native
             * error relative to the native fourth-beat centre, never time 0. */
            t=f->human?j->input_time:((u8*)g_GaugeTime)[3]+j->timing_offset;
            f->award.x=TimingGauge_TimeToX(t);
            f->award.age=0; f->award.kind=m->perfect?3:2;
            f->judged_time=t; f->pending=1;
        }
    }
    Command_SelectNext();
}

extern void Cpu_AdvanceCommandInput(MatchSide *cmd,SideAnim *ctl);
void CE_TimingCpu(MatchSide *cmd,SideAnim *ctl)
{
    /* Native routing, including DEBUG CPU overrides, owns this distinction. */
    CE_TimingState[ctl!=g_SideAnim].human=0;
    Cpu_AdvanceCommandInput(cmd,ctl);
}

void CE_TimingScale(int centre)
{
    int s;
    for(s=0;s<2;s++) { Feedback *f=&CE_TimingState[s];
        f->input.kind=f->award.kind=f->pending=f->human=0; f->last_clock=-1;
        CE_ActionHints[s].power=CE_ActionHints[s].fade[0]=CE_ActionHints[s].fade[1]=0;
    }
    CE_SongTitle.timer=CE_SongTitle.alpha=0;
    TimingGauge_ScaleToPixels(centre);
}

#if BAG2CE   /* NEW CE: gradient, rainbow_hues, marker (the CE timing feedback below) */
/* Emitted after the command panel in slot 3: reverse OT playback draws this
 * behind that panel and the popups. The native top OT has only four entries.
 * Fixed RGB throughout the effect; disappearance is a geometry/coverage fade. */
static __attribute__((noinline)) void gradient(int x,int y,int h,u32 top,u32 bottom)
{
    /* Native 36-byte POLY_G4: tag, then four {colour, packed s16 XY} pairs.
     * Packing explicitly avoids redundant signed-halfword assignment chains. */
    u32 *p=g_PrimNext,lo=(u16)x,hi=(u16)(x+2),ty=(u32)y<<16,by=(u32)(y+h)<<16;
    g_PrimNext=p+9; p[0]=0x08000000;
    p[1]=top|0x38000000; p[3]=top; p[5]=p[7]=bottom;
    p[2]=lo|ty; p[4]=hi|ty; p[6]=lo|by; p[8]=hi|by;
    OT_LINK(OT_TOP_SLOT(3),p);
}

static const u32 rainbow_hues[7]={0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff,0x7f7fff};

/* Six bright hue transitions and six rounded dots in an outward spiral burst.
 * Every dot starts at the centre. Radius and rotation follow the award age;
 * positions are computed, not accumulated, so retriggers cannot leak particles.
 * The marker's X never moves. A damped native-sine bounce settles over 24
 * clock ticks, then contracts. Particle colour never darkens with age.
 */
static __attribute__((noinline)) __attribute__((optimize("O2"))) void marker(int x,int y,Marker *m,int burst)
{
    int age=m->age,i,a,r,size,phase; unsigned h=6,n,p=0; u32 color;
    if(!m->kind || age>=48) return;
    if(m->kind<3) {
        /* Hold the entire mark, then fade RGB without clipping its height. */
        if(age<24 && !burst) {
            color=age<9?255:(24-age)<<4;
            if(m->kind==2) color|=color<<8;
            rect(x+m->x,y,2,3,color);
        }
        return;
    }
    if(age<24) h+=(g_SinTable[(age*0x80)&0xfff]*(24-age)+8192)>>14;
    else h=(50-age)>>2;
    phase=age<32?age:32;
    r=(phase*phase*(48-phase))>>9;
    for(i=0;i<6;i++) {
        color=rainbow_hues[i];
        if(!burst) {
            n=h*(i+1)/6;
            gradient(x+m->x,y+1-h/2+p,n-p,color,rainbow_hues[i+1]); p=n;
            continue;
        }
        /* The JUST burst (burst=1, x/y = the fourth command box's centre). It is
         * emitted after the whole timing row, so reverse slot-3 playback draws it
         * behind the bar, markers and command panel (user, 2026-11-05: it drew
         * over the timing bar). The centre is the point the box's native bounce
         * scales about (command_frame: row x+183, y+8 = 213/468); ButtonPopup_X
         * 214/470 sat 1-2 px right of it. A full-size dot is a rounded 6x5
         * (26 px): smaller than the doubled 8x6 (32 px), larger than the first
         * 4x3. Native-clock orbit, colours, staggered shrink and lifetime stay. */
        size=(39+2*i-age)>>2; if(size>3) size=3;
        if(size<=0) continue;
        a=age*0x40+i*0x2aa;
        n=x+((r*g_SinTable[a&0xfff])>>12);
        a=y+((r*g_SinTable[(a+0x400)&0xfff])>>13);
        if(size==3) { rect(n-2,a-2,4,5,color); rect(n-3,a-1,6,3,color); }
        else rect(n-size,a-size,size*2,size*2,color);
    }
}
#endif

static __attribute__((noinline)) void tick(Feedback *f)
{
    int n,delta=g_XaClock-f->last_clock;
    if(delta<0 || delta>48) delta=48;
    n=f->input.age+delta; f->input.age=n>24?24:n;
    if(!f->pending) { n=f->award.age+delta; f->award.age=n>48?48:n; }
    f->last_clock=g_XaClock;
}

/* New CE display gate (user, 2026-11-10); the native matcher and judgement are
 * untouched. Returns the buttons that may raise a timing marker in this batch.
 * Mix is command mode 1 (native final mask 0x00FA); 2 is Easy. Some Mix
 * commands hold face buttons among their entry steps (Heat 39: Left Right Up
 * Triangle Up, then Triangle), and the native final mask cannot tell such an
 * entry from the final press. A face press therefore raises no marker while a
 * face-button entry step is still unentered. Progress is the native matcher's
 * count: the larger of the count before this batch and one less than the count
 * after it, so a batch that enters the last face step and the final together
 * shows its final. A failed command (-1) counts as nothing entered. Sequences
 * are stored final-first: unentered entry steps are sequence[1..len-1-entered].
 * Table selection and id ranges are PadJudge_ReadBar's. Shoulder buttons stay
 * ungated. The 2026-11-04 gate tested mode 2, so it never ran in Mix and hid
 * Easy's Circle/Cross markers instead. */
static __attribute__((noinline)) int marker_mask(int side,int command,int entered)
{
    int mode=g_PlayerCommandMode[side],mask=CE_TimingFinalMasks[mode],i;
    const u8 *actor=CE_ActorSlots[side*2];
    unsigned at=actor[4]*8+2+actor[5];
    const u16 *sequence;
    if(mode!=1) return mask;
    if((unsigned)(command-1)<42) sequence=CE_CommandTableShort[at][command];
    else if((unsigned)(command-50)<31) sequence=CE_CommandTableLong[at][command-50];
    else return mask;
    if(entered<g_SideAnim[side].steps_entered-1) entered=g_SideAnim[side].steps_entered-1;
    entered=g_MatchSide[side].command_len-1-entered;
    for(i=1;i<=entered && sequence[i];i++)
        if(sequence[i]&0xF0) return mask&~0xF0;
    return mask;
}

/* Called only at the two native human-input call sites. The original pad
 * reader still runs first and is the only command evaluator. */
extern void PadJudge_ReadBar(int side,int command,int judge_time);
void CE_TimingRead(int side,int command,int judge_time)
{
    Feedback *f=&CE_TimingState[side]; int i,n,head,t,mask;
    int entered=g_SideAnim[side].steps_entered;
    PadJudge_ReadBar(side,command,judge_time);
    if(!feedback_enabled()) return;
    tick(f); f->human=1;
    mask=marker_mask(side,command,entered);
    n=g_FrameStep; if(n>148) n=148;
    head=CE_PadHead;
    for(i=0;i<n;i++) {
        if((*(u16*)(CE_PadHistory+2+side*0x4A0+head*8))&mask) {
            t=g_XaClock-i-g_BarStartFrame;
            if(t<0 && g_BarBeat>=4) t=g_XaClock-i-g_BeatTimes[g_BarBeat-4];
            f->input_time=t; f->input.x=TimingGauge_TimeToX(t);
            f->input.kind=1; f->input.age=0;
            /* A new event owns the display immediately. Do not leave the
             * previous result bouncing/flashing alongside the next input. */
            f->award.kind=f->pending=0;
            break;
        }
        if(--head<0) head=147;
    }
}

#if BAG2CE   /* NEW CE: the timing row replaces retail TimingGauge_Draw 80098000 (Practice only in retail) */
static const u32 flash_colors[6]={0xA0F0FA,0x88E3D2,0x70D6AA,0x58C982,0x40BC5A,0x28AF32};

void TimingGauge_Draw(s16 x,s16 y,int side,int full)
{
    Feedback *f=&CE_TimingState[side]; int n;
    tick(f);
    if(!g_CommandsStarted) f->input.kind=f->award.kind=0;
    if(f->pending) { f->pending=0; if(f->input_time==f->judged_time) f->input.kind=0; }
    marker(x,y,&f->input,0); marker(x,y,&f->award,0);
    /* Slot 3 is prepended: emit the cursor after markers, before the target,
     * so the target draws behind it and coloured input feedback stays in front. */
    if(full && g_BeatIndex>0 && g_SectionTurn) {
        n=TimingGauge_TimeToX(g_FramesSinceBar);
        if(n<197) rect(x+n,y,2,3,0xff80ff);
    }
    n=f->award.age;
    rect(x+g_GaugeX[1],y,g_GaugeX[5]-g_GaugeX[1]+1,3,
        f->award.kind==3 && n<6?flash_colors[n]:0x14a00a);
    /* The 188x3 base (x-2), then the JUST burst last of all this row. */
    rect(x-2,y,188,3,0x007040);
    marker(x+181,y-11,&f->award,1);
}
#else
/* 80098000 TimingGauge_Draw (retail; game_flow_retail TimingGauge_Draw): the Practice gauge. Past beat 0 on a section
 * turn the time marker (2x3) at the bar tick's x; once commands run the side's input marker, a fresh input tick
 * (>= 0) converted and cached at +0xA, else the cached x (unsigned < 197); then the judge window from mark 1 to mark 5,
 * red while flash > 0. All in top-OT entry 3. Retail colours (8009ED10..8009ED1F): rect() writes the same bytes. */
void TimingGauge_Draw(int x,int y,int side,int flash)
{
    int px;
    if(g_GameType==3 && g_BeatIndex>0 && g_SectionTurn) {
        px=TimingGauge_TimeToX(g_FramesSinceBar);
        if(px<0xC5) rect(x+px,y,2,3,0xFF80FF);
    }
    if(g_CommandsStarted) {
        SideAnim *sa=&g_SideAnim[side];
        if(sa->input_time>=0) sa->input_gauge_x=px=TimingGauge_TimeToX(sa->input_time);
        else px=sa->input_gauge_x;
        if((unsigned)px<0xC5) rect(x+px,y,2,3,0xFFFFFF);
    }
    rect(x+g_GaugeX[1],y,g_GaugeX[5]-g_GaugeX[1]+1,3,flash>0?0x140AA0:0x14A00A);
}
#endif

static __attribute__((always_inline)) inline void CE_TimingRow(s16 x,s16 y,int side)
{
    int mode=CE_TimingMode;
    if(mode && g_GameType==3) mode=CE_PracticeTimingMode;
    if(!mode) return;
    TimingGauge_Draw(x+2,y+19,side,mode==2);
}

void Hud_DrawCommandRow(int x,int y,s16 *buttons,int side)
{
#if BAG2CE
    int count=0,i,k,px=x+0xad,shade; const u8 *d;
    while(buttons[count]) count++;
    for(i=0;i<count;i++) {
        for(k=0;k<8;k++) if((u16)buttons[i]==button_masks[k]) break;
        if(k==8) continue;
        d=command_icons[k];
        shade=g_SideAnim[side].steps_entered<0?0:
            count-i<=g_SideAnim[side].steps_entered && i>0?0x40:0x80;
        hud_sprite(XY(px,y+2),UVC(d[0]+((k==2||k==3)?0:g_HudSprites[0].u),
            d[1]+((k==2||k==3)?0:g_HudSprites[0].v),g_HudSprites[d[2]].clut+d[3]*0x40),
            XY(21,13),shade*0x010101u,3);
        px-=i==0?30:28;
    }
    /* Native Command_SelectNext (80099280) offers command zero while a dancer
     * sits out a finisher/hit. Recovery also covers the transition frame before
     * that selection. Preserve judgment and the dark frame, without a beat cue. */
    command_frame(x,y,!g_MatchSide[side].command_id || g_MatchSide[side].recover_bars>0
        ?-1:g_PlayerCommandMode[side]==1?0:side+1);
    CE_TimingRow(x,y,side);
#else
    /* 800981D4 (retail): the buttons right to left from x + 0xAD (30 px after the first, 28 after the others), 21x13 at
     * y + 2 in top-OT entry 3; shade 0 while the side's progress is negative, 0x40 for entered steps but the first,
     * else 0x80. An unknown button draws with the previous button's u/v (0, 0 for the first) and sheet 3's CLUT row 0
     * (retail quirk). Then the command frame and, in Practice, the timing gauge (flash held 60 frames while +0xE is
     * set and commands run) and its 188x3 base. */
    int n=0,i,k,px=x+0xad,u=0,v=0,clut,shade; s8 progress; const u8 *d;
    while(buttons[n]) n++;
    for(i=0;i<n;i++) {
        clut=g_HudSprites[3].clut;
        for(k=0;k<8;k++) if((u16)buttons[i]==button_masks[k]) break;
        if(k<8) {
            d=command_icons[k];
            u=d[0]+((k==2||k==3)?0:g_HudSprites[0].u);
            v=d[1]+((k==2||k==3)?0:g_HudSprites[0].v);
            clut=g_HudSprites[d[2]].clut+d[3]*0x40;
        }
        progress=g_SideAnim[side].steps_entered;
        shade=progress<0?0:progress<n-i||i<=0?0x80:0x40;
        hud_sprite(XY(px,y+2),UVC(u,v,clut),XY(21,13),shade*0x010101u,3);
        px-=i==0?30:28;
    }
    Hud_DrawCommandFrame(x,y);
    if(g_GameType==3) {
        SideAnim *sa=&g_SideAnim[side];
        if(sa->gauge_flash_req && g_CommandsStarted) sa->gauge_flash_timer=0x3C;
        TimingGauge_Draw(x+2,y+0x13,side,sa->gauge_flash_timer);
        rect(x,y+0x13,0xBC,3,0x007040);
    }
#endif
}

/* These two HUD routines contain repeated per-colour/per-digit blocks in the
 * retail binary. Sharing their loops makes room for feedback without growing
 * the overlay or taking RAM from models, GPU packets, or the persistent save.
 */
extern Rgb4 ScoreColor_Left[5],ScoreColor_Right[5];
static const s16 score_thresholds[5]={0,4500,9300,14100,18900};
__attribute__((optimize("no-tree-dominator-opts"))) void Hud_ScoreColorForScore(int score,Rgb4 *left,Rgb4 *right)
{
    s16 th[5]; int i,k,span,blend,lead,d,side,c; u8 *out,*lo,*hi;
    for(k=0;k<5;k++) th[k]=g_ChartScoringBeats*score_thresholds[k]/256;
    i=4;while(i && score<th[i])i--;
    span=(s16)(th[i==4?4:i+1]-th[i]); blend=span/2; lead=span/10; d=(s16)(score-th[i]);
    for(side=0;side<2;side++) {
        out=(u8*)(side?right:left); lo=(u8*)ScoreColor_Left+side*20+i*4;
        hi=lo+4;
        if(i<4 && d>=lead) {
            if(d>lead+blend)lo=hi;
            else {for(c=0;c<3;c++)out[c]=lo[c]+(hi[c]-lo[c])*(d-lead)/blend;continue;}
        }
        for(c=0;c<4;c++)out[c]=lo[c];
    }
}

__attribute__((noinline)) void hud_shake(int side,s16 *dx,s16 *dy);
__attribute__((optimize("no-tree-fre"))) void Hud_DrawScore(s16 x,s16 y,int target,ScoreCounter *c,int side)
{
    s16 dx,dy; int v,digit;
    hud_shake(side,&dx,&dy);dx*=side*2-1;dy*=side*2-1;
    if(c->last_target!=target) c->step=((target-c->shown)/100)*10;
    if(c->shown!=target) {
        c->shown+=c->step*g_FrameStep;
        if((c->step>0 && c->shown>target)||(c->step<0 && c->shown<target)||!c->step) {
            c->shown=target; c->step=0;
        }
    }
    c->last_target=target; v=c->shown;
#if BAG2CE
    do {
        digit=v%10; digit+=digit>0?-1:9;
        hud_sprite(XY(x+dx,y+dy),UVC(g_HudSprites[0].u+digit*16,
            g_HudSprites[0].v-0x70,g_HudSprites[4].clut),XY(16,5),0x808080,0);
        x-=15; v/=10;
    } while(v>0);
#else
    /* retail 80094B44: the last (most significant) digit is the value itself once it is below 10, so a counter
     * below -9 draws one cell (v + 9) % 10, left of the sheet; the CE loop above draws cell v % 10 + 9 (the same for
     * every counter >= -9, i.e. every score play makes) */
    for(;;) {
        int last=v<10;
        digit=last?v:v%10;
        if(!last) v/=10;
        hud_sprite(XY(x+dx,y+dy),UVC(g_HudSprites[0].u+((digit+9)%10)*16,
            g_HudSprites[0].v-0x70,g_HudSprites[4].clut),XY(16,5),0x808080,0);
        x-=15;
        if(last) break;
    }
#endif
}

/* The two native score-panel constructors differ only in horizontal UV/colour
 * order. Share their packet writer to reclaim code, retaining both native ABIs.
 * Preserve the untouched RGB/UV padding bytes exactly as the original does. */
#define PANEL_PARAMS(U) u32 c0,u32 c1,u32 c2,u32 c3,s16 x,s16 y,U,u8 v,u16 clut,s16 w,s16 h,u16 tp,int abr,u32 *ot
#define PANEL_ARGS PANEL_PARAMS(u8 u)
#define PANEL_PASS c0,c1,c2,c3,x,y,u,v,clut,w,h,tp,abr,ot
/* Internal U packs the mirror bit above its original byte. Keeping fourteen
 * arguments permits o32 tail calls without extra argument-copy stack frames. */
static __attribute__((noinline)) void score_panel(PANEL_PARAMS(unsigned packed_u))
{
    u32 colors[4]={c0,c1,c2,c3},*p=g_PrimNext,*q; int i,u=packed_u&255,mirror=packed_u>>8;
    g_PrimNext=p+13; p[0]=0x0c000000;
    for(i=0;i<4;i++) {
        q=p+1+i*3;
        ((u8*)q)[0]=colors[i^mirror];
        ((u8*)q)[1]=colors[i^mirror]>>8;
        ((u8*)q)[2]=colors[i^mirror]>>16;
        ((s16*)q)[2]=x+((i&1)?w:0);
        ((s16*)q)[3]=y+((i&2)?h:0);
        ((u8*)q)[8]=u+(((i&1)^mirror)?w-mirror:0);
        ((u8*)q)[9]=v+((i&2)?h:0);
    }
    ((u8*)p)[7]=abr?0x3e:0x3c;
    ((u16*)p)[7]=clut;
    ((u16*)p)[13]=tp|(abr?(abr-1)<<5:0);
    OT_LINK(ot,p);
}
void PolyGT4_DrawGradientRect(PANEL_ARGS) { score_panel(PANEL_PASS); }
void PolyGT4_DrawGradientRectMirrored(PANEL_ARGS)
{ score_panel(c0,c1,c2,c3,x,y,u+256,v,clut,w,h,tp,abr,ot); }

/* Compact equivalents of the native stock/panel constructors, reconciled with
 * hud_score_and_match_setup.c and hud_words_banners_panels.c. Their shared
 * arithmetic frees the bounded space used by the new hints above. */
extern void Hud_UpdateScorePanelColors(int side,Rgb4 *left,Rgb4 *right);
__attribute__((noinline)) void hud_shake(int side,s16 *dx,s16 *dy)
{
    ScorePanelFx *fx=&g_ScorePanelFx[side];int a,left;
    *dx=*dy=0;
    if(fx->effect!=2)return;
    left=96-fx->timer;a=(fx->timer&7)*0x200;
    *dx=((left>>3)*g_SinTable[a])>>12;
    *dy=((left>>4)*g_SinTable[a+0x400])>>12;
}
/* attack_stock(), Hud_DrawAttackStockP1/P2 and Hud_AnimateAttackStock moved 2026-11-18 to
 * decomp/game_flow/match_judge/meter_hud.c with the combat meter display (packet-identical under
 * Classic rules: tools/test_timing_display.py). */
static __attribute__((noinline)) __attribute__((optimize("O2"))) void hud_panel(int side)
{
    s16 dx,dy;ScorePanelFx *fx=&g_ScorePanelFx[side];u32 left,right;
    hud_shake(side,&dx,&dy);
    Hud_UpdateScorePanelColors(side,&fx->out_left,&fx->out_right);
    left=*(u32*)&fx->out_left;right=*(u32*)&fx->out_right;
    score_panel(left,right,left,right,side?294+dx:18-dx,side?202+dy:202-dy,
        g_HudSprites[0].u+side*256,g_HudSprites[0].v-104,
        g_HudSprites[4].clut+0x40,200,20,g_HudSprites[0].tpage,0,OT_TOP_SLOT(1));
}
void Hud_DrawScorePanelP1(void){hud_panel(0);}
void Hud_DrawScorePanelP2(void){hud_panel(1);}
void Hud_UpdateScorePanelColors(int side,Rgb4 *left,Rgb4 *right)
{
    ScorePanelFx *fx=&g_ScorePanelFx[side];int s,t,i,a;u8 *out,*current;
    Hud_ScoreColorForScore(g_Score[side],left,right);
    if(g_ScoreFlashRequest[side]) {fx->effect=1;fx->timer=0;g_ScoreFlashRequest[side]=0;}
    /* NEW CE (2026-11-23): request 2 is a slight shake, the same shake begun 64 of its 96 frames in (about 4 px for
     * 32 frames instead of 12 px for 96), for a guard chip, a Counter's cost or a trap penalty; retail only asks 1 */
#if BAG2CE
    if(g_ScoreShakeRequest[side]) {fx->effect=2;fx->timer=(g_ScoreShakeRequest[side]-1)*64;g_ScoreShakeRequest[side]=0;}
#else
    if(g_ScoreShakeRequest[side]) {fx->effect=2;fx->timer=0;g_ScoreShakeRequest[side]=0;}   /* retail: any request */
#endif
    if(fx->effect==1) {
        s=g_SinTable[(fx->timer*165)&4095];t=s+4096;
        left->g=right->g=(t*16)>>13;
        left->r=right->r=left->g+(((4096-s)*127)>>13);
        left->b=right->b=(t*15)>>11;
    } else if(!fx->effect) {
        for(i=0;i<8;i++) {
            if((i&3)==3)continue;
            out=(u8*)(i<4?left:right)+(i&3);
            current=(u8*)&fx->cur_left+i;
            if(*out!=*current) {*current+=1-(((int)*out-*current)>>6&2);*out=*current;}
        }
    }
    fx->timer+=g_FrameStep;if(fx->timer>96)fx->effect=0;
    if(g_ScorePanelPulse[side]==1) {
        a=(g_MatchTimer&63)*64;s=g_SinTable[a];t=g_SinTable[a+1024];
        right->r=128-(u8)((s*127)>>12);right->g=128-(u8)((t*-127)>>12);
        right->b=128-(u8)((s*-127)>>12);left->r=right->g;left->g=right->b;
        left->b=128-(u8)((t*127)>>12);
    }
}

/* ======================================================================== */
/* Song title (NEW CE feature, user request 2026-11-12; not retail console code).
 *
 * While the one-player "STAGE n" label shows, the playing song's name fades in at
 * the top right and the arcade game's music note rolls in from the left edge,
 * stops upright beside the name and then bounces on every beat. When READY
 * appears all three fade out together. Assets and the VRAM layout come from
 * tools/song_title.py (song_title_data.h); a track without a title shows neither.
 *
 * Original logic this replaces or calls, all decompiled and checked first:
 * - Match_UpdateFrame section F banner choice, 8009CCEC..8009CD78
 *   (game_flow/match_update_frame.c): t <= 0 nothing; first beat not reached or
 *   more than four intro beats left -> "STAGE n" when game type 1 and 14 < t < 600;
 *   fewer than two beats left -> GO; otherwise READY. CE_IntroHud keeps that
 *   choice and is called from 8009CCEC in its place.
 * - Hud_DrawStageNumber 80092C44 (hud_words_banners_panels.c): "STAGE " at
 *   (0x38,0x18), font 1 palette 8, number centred in the width of "10".
 * - Font_DrawText 8001F970 (main_executable/font_text.c): glyph records and the
 *   nine-pixel advance of a missing glyph, reproduced by glyphs() so the label
 *   can use the fade CLUT rows; at full strength the pixels equal retail's.
 * - SharedArchive_LoadEntry8 8003227C via Match_LoadSharedArchive 8001DFAC: the
 *   whole HUD pack stays in the scratch buffer after its ten sprite records are
 *   uploaded (TimTable_LoadCore decompresses onto its own stack).
 */
#undef g_StageId
extern s16 g_StageId; /* @0x8005FB56 */
#undef g_StagesCleared
extern u8 g_StagesCleared; /* @0x8005FB61 */
#undef g_FontGlyphTables
extern const u8 *g_FontGlyphTables[3]; /* @0x8005F7A8 */
#undef g_XaWaitStart
extern s32 g_XaWaitStart; /* @0x8005F7C4 */
extern void Match_LoadSharedArchive(void *buffer,void *scratch);
extern int Archive_GetChild(void *archive,int index,void *child);
extern void DrawSync(int mode);
#undef g_XaTrackPlaying
extern s16 g_XaTrackPlaying; /* @0x8008A350 */
#undef g_StageId
extern s16 g_StageId; /* @0x8005FB56 */
extern u8 CE_StageMarker; /* @0x8002ED49 */

enum { SONG_RIGHT=456,        /* right edge of the name: mirrors STAGE's x 0x38 */
       SONG_TOP=21,           /* block top; its ink centre meets the label's (y 29) */
       NOTE_Y=29, NOTE_GAP=8, /* centre line; pixels between the note and the name */
       NOTE_DROP=1,           /* the note sits 1 px below the line (user, 2026-11-13) */
       ROLL_TICKS=128, ROLL_RATE=32, /* roll-in length (slowed 2026-11-12); sine units per pixel */
       PULSE_TICKS=16, GROW_AT=4096+600,
       BOX_SIDE=5, BOX_H=23,          /* box margin left/right of the name; rows 18..40: its ink (24..34) centred */
       BOX_DARK=0x28,                 /* subtracted at full strength: a light see-through tint (user) */
       TWIN_ROWS=0xE20F03C0   /* texture window: v wraps inside rows 240..255 */ };

/* Called in place of Match_LoadSharedArchive, with the same arguments, from the
 * 1P, VS and Practice match setups (Game Flow 800964EC, 80099C14, 8009D8D4: the
 * HUD pack is loaded there, runtime-checked 2026-11-12) and from FUN_8001DFE8
 * (Main Executable 8001E244, which also calls Game Flow 80093954/8009999C).
 * Every title goes to VRAM now, while the pack is in the scratch buffer: which song
 * plays is only known once it plays (added stages share host stage 0). Child 11 is
 * band A (y 240), child 12 band B (y 496); song_titles[] (song_title_data.h) says
 * where each title's pieces sit. */
void CE_SongTitle_Load(void *buffer,u8 *scratch)
{
    /* Children 11 (band A: pieces and the static block), 12 (band B) and 14 (the stage slot, NEW CE 2026-11-19).
     * Every stage has one Korean arcade song; the slot gets its title for the stage being loaded: the Debug Stage
     * Select marker (0x80 | stage, 13 -> 0, as CE_SelectedStage reads it in Match_Prepare) or g_StageId, which the 1P
     * route, VS and Practice set before this call. The slot child holds an 8-byte head per stage id (that title's
     * record and 0, 0; the hidden characters' 12..17 as the stage they play on, the rest zero) and an image per stage
     * id every SONG_SLOT_STRIDE bytes; the record goes into song_titles[SONG_SLOT_ENTRY] (the overlay's RAM; a
     * 4-aligned spare entry, track 0 when empty: Heat's own record comes first, so it never matches), where
     * CE_IntroHud's scan finds it. A wrong stage only leaves the Korean title out: the record names its own track. One
     * loop for the three uploads keeps the timing HUD inside its slots. */
    static const s16 rect[3][4]={SONG_BAND_A,SONG_BAND_B,SONG_SLOT};
    u32 *child,*slot=(u32 *)&song_titles[SONG_SLOT_ENTRY]; unsigned k,s;
    Match_LoadSharedArchive(buffer,scratch);
    slot[0]=0;                                             /* track 0: no slot title */
    for(k=0;k<3;k++) {
        if(*(u32*)(scratch+4)<=SONG_STATIC_CHILD+k+(k>>1)) return;    /* 11, 12, 14; a pack without them: done */
        Archive_GetChild(scratch,SONG_STATIC_CHILD+k+(k>>1),&child);
        if(k==2) {
            s=(u8)g_StageId;
            if(CE_StageMarker&0x80) { s=CE_StageMarker&0x7F; if(s==13) s=0; }
            if(s>=SONG_SLOT_STAGES || !(u8)child[2*s]) return;
            slot[0]=child[2*s]; ((u16 *)slot)[2]=(u16)child[2*s+1];
            child+=(SONG_SLOT_HEAD+s*SONG_SLOT_STRIDE)/4;
        }
        LoadImage(rect[k],child); DrawSync(0);
    }
}

/* A packet of `words` words after its tag, linked at the front of top-table
 * entry 0 (the entry Font_DrawText uses). The table plays back in reverse, so
 * what is linked later draws earlier. */
static __attribute__((noinline)) u32 *prim(int words)
{
    u32 *p=g_PrimNext,*ot=OT_TOP_SLOT(0); g_PrimNext=p+words+1;
    p[0]=(u32)words<<24|(*ot&0xffffff); *ot=(*ot&0xff000000u)|((u32)p&0xffffff);
    return p;
}

/* A sprite that can be faded against the picture: the coverage mask (CLUT row
 * below the colour row) is subtracted, then the colour is added, both scaled by
 * alpha. 128 gives exactly the opaque sprite, 0 leaves the picture untouched.
 * The additive colour pass is linked first, so the mask draws first. */
static __attribute__((noinline)) void fade_sprite(u32 xy,u32 uv,u32 wh,int clut,int tpage,int alpha)
{
    int blend; u32 *p;
    for(blend=0x20;blend<=0x40;blend+=0x20,clut+=0x40) {
        p=prim(4); p[1]=0x66000000|alpha*0x010101u; p[2]=xy; p[3]=uv|(u32)clut<<16; p[4]=wh;
        prim(1)[1]=0xE1000600|tpage|blend;
    }
}

/* Sixteen texture rows of a note as a rotated, scaled quad about (cx,cy). The
 * picture is 512 wide on a 4:3 screen, so a pixel is 5/8 as wide as it is
 * tall: the rotation is done in square units (the 8/5 of Character Select's
 * rotated quad, 80095B24, here as 13/8). Two passes as fade_sprite. Needs the
 * TWIN_ROWS texture window: rows 240..255 end at the page edge, where a
 * polygon's v cannot reach 256. */
typedef struct { s8 x,y; u8 w,u; } NotePiece;   /* top-left from the centre, width, texel column */
static const NotePiece note_pieces[3]={{-SONG_NOTE_W/2,-8,SONG_NOTE_W,SONG_U_NOTE},
    {-SONG_GROWN_W/2,-16,SONG_GROWN_W,SONG_U_GROWN_TOP},{-SONG_GROWN_W/2,0,SONG_GROWN_W,SONG_U_GROWN_BOTTOM}};
static __attribute__((noinline)) void note_quad(int cx,int cy,const NotePiece *piece,int angle,int scale,int alpha)
{
    int c=(g_SinTable[(angle+0x400)&0xfff]*scale)>>12,s=(g_SinTable[angle&0xfff]*scale)>>12;
    int wide=(s*13)>>3,tall=(s*5)>>3,blend,i,clut=SONG_CLUT_NOTE; u32 *p;
    for(blend=0x20;blend<=0x40;blend+=0x20,clut+=0x40) {
        p=prim(9); p[1]=0x2E000000|alpha*0x010101u;
        for(i=0;i<4;i++) {
            int w=(i&1)?piece->w:0,x=piece->x+w,y=piece->y+((i&2)?16:0);
            p[2+i*2]=XY(cx+((x*c-y*wide)>>12),cy+((x*tall+y*c)>>12));
            p[3+i*2]=(u8)(piece->u+w)|((i&2)?16<<8:0);
        }
        p[3]|=(u32)clut<<16; p[5]|=(u32)(SONG_TPAGE_NOTE|blend)<<16;
    }
}

/* The note: rolls in from beyond the left edge with a sine ease-out, turning
 * as far as it travels so it arrives upright; afterwards each beat makes it
 * grow and hop. Past GROW_AT the arcade's own larger drawing takes over. */
static __attribute__((noinline)) void song_note(int home,int timer,int alpha)
{
    int x=home,y=NOTE_Y+NOTE_DROP,angle=0,size=4096,age=g_FramesSinceBeat,beat;
    if(timer<ROLL_TICKS) {
        beat=((home+SONG_NOTE_W)*(4096-g_SinTable[timer*(0x400/ROLL_TICKS)]))>>12;   /* distance left */
        x-=beat; angle=-beat*ROLL_RATE;
    } else {
        /* g_FramesSinceBeat counts from the last beat once the chart's first beat
         * has passed. Before it the song is already playing: count back from
         * that beat in the chart's own beat length. */
        if(g_BeatIndex<1) {
            beat=g_BeatTimes[1]-g_BeatTimes[0]; age=PULSE_TICKS;
            if(beat>0) {age=(g_XaClock-g_BeatTimes[0])%beat; if(age<0) age+=beat;}
        }
        if((unsigned)age<PULSE_TICKS) {
            beat=g_SinTable[0x400+age*(0x400/PULSE_TICKS)];   /* 4096 on the beat, easing to 0 */
            size+=(beat*5)>>4; y-=(beat*2)>>12;   /* peak 1.31x, 2 px hop (user, 2026-11-12) */
        }
    }
    prim(1)[1]=0xE2000000;
    if(size>=GROW_AT) {
        size=(size*(SONG_NOTE_W*256/SONG_GROWN_W))>>8;
        note_quad(x,y,note_pieces+1,angle,size,alpha);
        note_quad(x,y,note_pieces+2,angle,size,alpha);
    } else note_quad(x,y,note_pieces,angle,size,alpha);
    prim(1)[1]=TWIN_ROWS;
}

/* Font 1 text in the STAGE label's colours; returns the pen position. */
static __attribute__((noinline)) int glyphs(int x,const char *text,int alpha)
{
    const u8 *table=g_FontGlyphTables[1],*g; unsigned c;
    for(;(c=(u8)*text);text++) {
        g=table+4+(c-0x20)*3;
        if(c-0x21>=0x5F || g[0]==0xFF) {x+=9;continue;}
        fade_sprite(XY(x,0x18),g[0]|g[1]<<8,XY(g[2],table[2]),SONG_CLUT_STAGE,g_FontSheets[0].tpage,alpha);
        x+=g[2];
    }
    return x;
}
static __attribute__((noinline)) void stage_number(int stage,int alpha)
{
    char number[3]="0"; const char *digits=number+1; int x;
    for(;stage>=10;stage-=10) {number[0]++; digits=number;}
    number[1]=stage+'0'; number[2]=0;
    x=glyphs(0x38,"STAGE ",alpha);
    glyphs(x+(Font_TextWidth("10",1)-Font_TextWidth(digits,1))/2,digits,alpha);
}
/* The darkened box behind the name (user request 2026-11-12): flat tiles in
 * subtractive mode, so it fades with the name; corners rounded by two rows of
 * inset 2 and 1 px. Linked after the name and note, so it draws beneath them. */
static __attribute__((noinline)) void title_box(const SongTitleRec *t,int x,int alpha)
{
    /* BOX_SIDE either side of the name only; the note stays outside, to its left
     * (user, 2026-11-13). BOX_H rows centred on the name's ink (rows 24..34). */
    u32 c=0x62000000|((BOX_DARK*alpha)>>7)*0x010101u,*p;
    int i,in,rows,y=NOTE_Y-BOX_H/2,w=t->width+2*BOX_SIDE;   /* 6 rows above and below the ink */
    x-=BOX_SIDE;
    for(i=0;i<5;i++,y+=rows) {
        in=i<3?2-i:i-2; rows=i==2?BOX_H-4:1;
        p=prim(3); p[1]=c; p[2]=XY(x+in,y); p[3]=XY(w-2*in,rows);
    }
    prim(1)[1]=0xE1000640;                             /* subtractive blending */
}
/* Native entry kept; its only retail caller is the block CE_IntroHud replaces. */
#if BAG2CE
void Hud_DrawStageNumber(u8 stage){stage_number(stage,128);}
#else
/* 80092C44 (retail): "STAGE " in font 1, palette 8 at (0x38, 0x18), then the number through Font_DrawNumber, centred in
 * the width of "10". Font_DrawText's return value (the drawn width) places the number. */
extern int Font_DrawTextWidth(u8 r,u8 g,u8 b,s16 x,s16 y,u16 palette,int semi,s16 font,const char *text)
    __asm__("Font_DrawText");                      /* 8001F970: returns the drawn width */
void Hud_DrawStageNumber(u8 stage)
{
    char num[3]; s16 x;
    x=Font_DrawTextWidth(0x80,0x80,0x80,0x38,0x18,8,0,1,"STAGE ")+0x38;
    if(stage<10) {num[0]=stage+'0';num[1]=0;}
    else {num[2]=0;num[0]=stage/10+'0';num[1]=stage%10+'0';}
    x=x+(Font_TextWidth("10",1)-Font_TextWidth(num,1))/2;
    Font_DrawNumber(0x80,0x80,0x80,x,0x18,8,0,1,stage);
}
#endif

/* t = frames until the intro section ends (Match_UpdateFrame's s2). */
void CE_IntroHud(int t)
{
    SongTitle *st=&CE_SongTitle; int shown=0,alpha;
    if(t>0) {
        if(g_BeatIndex<1 || g_SectionBeatsLeft>4) shown=t>14 && t<600;
        else if(g_SectionBeatsLeft<2) Hud_DrawGo();
        else Hud_DrawReady();
    }
    /* In over 32 ticks while the label's window is open, out over 16 after it. */
    alpha=st->alpha+(shown?g_FrameStep*4:-g_FrameStep*8);
    if(alpha>128) alpha=128;
    if(alpha<=0) {st->alpha=0; if(!shown) st->timer=0; return;}
    st->alpha=alpha;
    if(shown && st->timer<0x4000) st->timer+=g_FrameStep;
    /* Retail shows the label at once and only in the one-player game. */
    if(g_GameType==1) stage_number(g_StagesCleared+1,shown?128:alpha);
    /* The name of the track actually playing: SOUNDTRACK US/JP and the port tracks
     * all end up in g_XaTrackPlaying. A track without a title shows no name or note. */
    /* The name of the track actually playing: SOUNDTRACK US/JP and the port tracks all
     * end up in g_XaTrackPlaying. A track without a title shows neither name nor note.
     * Name pieces, note, then the box, linked last so it draws first, beneath them. */
    {
        const SongTitleRec *t=song_titles; int i,x;      /* the last entry is the stage slot's (2026-11-19) */
        for(i=0;i<SONG_TITLE_COUNT;i++,t++) if(t->track==g_XaTrackPlaying) {
            x=SONG_RIGHT-t->width;
            fade_sprite(XY(x,SONG_TOP+t->dy),t->u|SONG_Y<<8,XY(t->w,SONG_H),SONG_CLUT_TITLE,t->tpage,alpha);
            /* One line per title since 2026-11-18 (compact records; two-line titles had none). */
            song_note(x-NOTE_GAP-SONG_NOTE_W/2,st->timer,alpha);
            title_box(t,x,alpha);
            break;
        }
    }
}

/* ======================================================================== */
/* Compact rewrites of four native HUD routines (CE 2026-11-13). Not new
 * behaviour: each builds exactly the retail packets (test_song_title.py runs
 * retail and rebuilt Game Flow side by side). They exist to give the reviewed
 * slots room for the song title. Decompiled from the instructions listed with
 * each (game_flow/readable hud_words_banners_panels.c, hud_score_and_match_setup.c);
 * every native entry keeps its address. */

/* 80092E78..80092FB4 Continue_DrawGameOver: the whole GAME OVER image (HUD
 * sprite 7) centred on the 512x240 screen, top-OT entry 1. */
void Continue_DrawGameOver(void)
{
    const TimSprite *t=&g_HudSprites[7];
    hud_sprite(XY((0x200-t->w)/2,(0xF0-t->h)/2),UVC(t->u,t->v,t->clut),XY(t->w,t->h),0x808080,1|7<<4);
}

/* 80092818..80092A0C Hud_DrawJitterWord: the nine letters of a pop-up word
 * (glyphs 8009EAD4, x adjustments 8009EB0C), each nudged by rand() in x then y
 * then scale, through the executable's scaled quad, top-OT entry 1. */
#undef JitterWord_Glyphs
extern const PopupGlyphDef JitterWord_Glyphs[9]; /* @0x8009EAD4 */
#undef JitterWord_XAdjust
extern const s8 JitterWord_XAdjust[9]; /* @0x8009EB0C */
void Hud_DrawJitterWord(void)
{
    const PopupGlyphDef *g=JitterWord_Glyphs; const TimSprite *t=&g_HudSprites[2];
    int i; s16 pen=0,x,y,scale;
    for(i=0;i<9;i++,g++) {
        x=(s16)(JitterWord_XAdjust[i]+pen+0x86+rand()%5);
        y=(s16)(rand()%5+0x66);
        scale=(s16)((rand()%16)*0x40+0xE00);
        PolyFT4_DrawScaledCentered_Exe(0x80,0x80,0x80,x,y,t->u+g->u,t->v+g->v,t->clut+g->clut_row*0x40,
            g->w,g->h,t->tpage,scale,0,OT_TOP_SLOT(1));
        pen=(s16)(pen+g->w+JitterWord_XAdjust[i]);
    }
}

/* 800919F8..80091BFC PolyFT4_DrawScaledCenteredY85: the executable's scaled quad
 * (8002D68C, same halving, stores and OT link; pad halves untouched) with the
 * size already scaled, 85% as tall, and UVs ending at u+w-1 / v+h-1 instead of
 * u+w / v+h. With scale 0x1000 the executable's (s*w)>>12 is w itself and its
 * halving sign is the sign of that product, as in the original. */
typedef struct { u32 tag; u8 r0,g0,b0,code; s16 x0,y0; u8 u0,v0; u16 clut; s16 x1,y1;
    u8 u1,v1; u16 tpage; s16 x2,y2; u8 u2,v2; u16 pad1; s16 x3,y3; u8 u3,v3; u16 pad2; } FT4;
void PolyFT4_DrawScaledCenteredY85(u8 r,u8 g,u8 b,s16 cx,s16 cy,u8 u,u8 v,u16 clut,
    s16 w,s16 h,u16 tpage,int scale,int semi,u32 *ot)
{
    FT4 *p=(FT4*)g_PrimNext;
    PolyFT4_DrawScaledCentered_Exe(r,g,b,cx,cy,u,v,clut,(scale*w)>>12,((scale*h*0x55)/100)>>12,
        tpage,0x1000,semi,ot);
    p->u1=p->u3=u+w-1; p->v2=p->v3=v+h-1;
}

/* 80095F90..800962E8 RetryMenu_Draw: RETRY / QUIT (palettes 8009EC68 by
 * selection) and, with no pad, "CONTROLLER REMOVED" over a dark panel, else the
 * cyan selection bar. "CONTROLLER" is centred on 528 by the width of the
 * misspelt "CONTOROLLER", as retail does. */
#undef RetryMenu_Palette
extern const u8 RetryMenu_Palette[2]; /* @0x8009EC68 */
#undef Str_RETRY
extern const char Str_RETRY[]; /* @0x8008F774 */
#undef Str_QUIT
extern const char Str_QUIT[]; /* @0x8008F77C */
#undef Str_CONTOROLLER
extern const char Str_CONTOROLLER[]; /* @0x8008F784 */
#undef Str_CONTROLLER
extern const char Str_CONTROLLER[]; /* @0x8008F790 */
#undef Str_REMOVED
extern const char Str_REMOVED[]; /* @0x8008F79C */
extern int Pad_ReadPressedCheckConnected(u32 *pressed);
/* Font 1 text centred on span/2 by the width of `measure`, as each retail line is. */
static __attribute__((noinline)) void centred_text(const char *measure,const char *text,int span,int y,int palette)
{
    Font_DrawText(0x80,0x80,0x80,(span-Font_TextWidth(measure,1))/2,y,palette,0,1,text);
}
void RetryMenu_Draw(u8 selection)
{
    u32 pressed; int ok=Pad_ReadPressedCheckConnected(&pressed);
    const TimSprite *t=g_HudSprites;
    centred_text(Str_RETRY,Str_RETRY,0x200,0x6B,RetryMenu_Palette[selection^1]);
    centred_text(Str_QUIT,Str_QUIT,0x200,0x7B,RetryMenu_Palette[selection]);
    if(!ok) {
        centred_text(Str_CONTOROLLER,Str_CONTROLLER,0x210,0x8E,6);
        centred_text(Str_REMOVED,Str_REMOVED,0x200,0x9A,6);
        PolyFT4_DrawScaledCentered_Exe(0x00,0x14,0x8F,0x100,0x87,t[0].u,t[0].v+0xC0,t[4].clut+0x80,
            0x58,0x20,t[0].tpage,0x1F80,1,OT_TOP_SLOT(1));
    } else hud_sprite(XY(0xD4,0x68),UVC(t[0].u,t[0].v+0xC0,t[4].clut+0x80),XY(0x58,0x20),0x02AFA800,1);
}

/* ---- The groove-bar draw's odds and prize (NEW CE 2026-11-25) ------------------------------------------------------
 * Logically combat.c / lamp_meter.c code (the REBALANCE groove bar); compiled in this unit only for pool space: in
 * the 2026-11-25 fair-lottery round the match units' slots were full while this unit's own slots had room.
 *
 * Groove_OddsP1 (lamp_meter.c groove_draw; user: "the lottery system should be way more even in terms of odds ... the
 * rich shouldnt get richer, and the poor shouldnt get poorer"): P1's chance of the draw in 256. Even, CB_GROOVE_LAMP_Q8
 * per lamp of difference, and tilted toward the trailing side by up to CB_GROOVE_CATCHUP_Q8 (reached at an 8,192-point
 * deficit; a shift, not combat.c's song-scaled lead_q8, for pool space); clamped so each side keeps at least
 * CB_GROOVE_MIN_Q8. */
#include "../game_flow/match_judge/combat_tuning.h"
extern int Combat_Classic(void);     /* combat.c */
extern u8 CE_LevelUp[2];             /* combat.c */
int Groove_OddsP1(int lamps1,int lamps2)
{
    int f=(g_Score[1]-g_Score[0])>>5,q;          /* P2's lead in 32-point steps: the full tilt at 8,192 points */
    if(f>256) f=256; else if(f<-256) f=-256;
    q=128+CB_GROOVE_LAMP_Q8*(lamps1-lamps2)+(CB_GROOVE_CATCHUP_Q8*f>>8);
    return q<CB_GROOVE_MIN_Q8?CB_GROOVE_MIN_Q8:q>256-CB_GROOVE_MIN_Q8?256-CB_GROOVE_MIN_Q8:q;
}

/* Groove_Latch: the x2 bonus latch's prize (match_frame.c section C, once per song). Retail (and CLASSIC): 8 double
 * bars for each matched side. Under REBALANCE (user decision 2026-11-25: a level boost): the draw's one winner gets
 * CB_GROOVE_PRIZE_BARS double bars (was 8) and one command level, to at most L4, its chain restarting there
 * (CE_LevelUp, Command_SelectNext). */
void Groove_Latch(int matched)
{
    int w;
    if(Combat_Classic()) {
        for(w=0;w<2;w++) if(matched>>w&1) g_BonusBars[w]=8;
        return;
    }
    w=matched>>1&1;
    g_BonusBars[w]=CB_GROOVE_PRIZE_BARS;
    CE_LevelUp[w]=1;
    {MatchSide *S=g_MatchSide+w; S->level+=S->level<4;}
}
