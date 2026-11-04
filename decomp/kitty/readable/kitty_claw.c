/* Original BAG2 Kitty-N P1 overlay, analysis only, not a CE replacement.
 * Reconciled with overlay_99_1.bin instructions and Studio on 2026-11-03.
 * P2/costume copies have not yet been reconciled. Confidence and evidence are
 * in ../annotations.json. Opaque actors retain their verified native offsets.
 */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define AT(t,p,o) (*(t *)((u8 *)(p)+(o)))

typedef struct { s16 x,y,z,pad; } ShortPose;
typedef struct {
    ShortPose origin,primary,companion; /* +00,+08,+10 */
    s16 traveled,speed;               /* +18,+1A */
    s32 aperture;                    /* +1C */
    s16 aperture_speed,target_x,target_y,target_z; /* +20..+26 */
    s32 unknown_28,wait,down,hold,close,after;     /* +28..+3C */
    s16 phase,pad42;
    u8 active,rebound,pad46,pad47;
} Claw;
typedef struct {
    void *owner,*owner_companion,*target,*target_companion;
    s16 attack_generation,duration;
} ClawOwner;
_Static_assert(sizeof(Claw)==0x48,"Native claw state");
_Static_assert(sizeof(ClawOwner)==0x14,"Native owner record (32-bit target)");

extern Claw g_KittyClaw;             /* 801D2974 */
extern ClawOwner g_KittyClawOwner;    /* 801D29C4 */
extern void *g_DancerObjects[4];     /* 80060E30 */
extern s16 g_BeatIndex;              /* 8005F7C0 */
extern u8 *g_StageObject;            /* 8008A2C8 */
extern signed char g_ClawInhibit;    /* 801D2CA8 */
extern s16 g_ClawLastBeat;           /* 801D2CAA */
extern s16 g_ClawSoundSlot;          /* 801D2CAC */
extern s16 g_ClawTargetYOffset;      /* 801D2CAE */
extern s16 g_ClawCounter;            /* 801D2CA4 */
extern signed char g_ClawStage11Done;/* 801D2CA6 */
extern u8 g_ClawStage11Arg;          /* 801D2CA7 */
extern u16 g_SoundSlots[][4];        /* 8006EEE8 */
extern void Kitty_ClawInitTargetEffects(void *attacker); /* 801CEE68 */
extern void Stage11_ClawEvent(int event);               /* 801E3C1C */
extern int Sfx_Play(int id,int,int,int);                /* 8002D230 */
extern void Sfx_StopSlot(int slot);                    /* 8002D2DC */

/* 801CD988..801CDA03, exact four-pointer initialization. */
void Kitty_ClawInitOwner(void *attacker,ClawOwner *record)
{
    unsigned side=AT(u8,attacker,5);
    record->owner=g_DancerObjects[side*2];
    record->owner_companion=g_DancerObjects[side*2+1];
    record->target=g_DancerObjects[(side^1)*2];
    record->target_companion=g_DancerObjects[(side^1)*2+1];
}

/* 801CDAD8..801CDDA7. Original attack creation, including native stage 11
 * special case. No general exclusion for ported stages occurs in this body.
 * That observation does not establish that the resource/draw paths work.
 */
void Kitty_ClawStart(void *attacker,u32 duration)
{
    Claw *c=&g_KittyClaw;
    void *target,*companion;
    s32 quarter,remaining;
    if(g_ClawLastBeat<g_BeatIndex) {
        if(g_BeatIndex-g_ClawLastBeat>=5)g_ClawInhibit=0;
        g_ClawLastBeat=g_BeatIndex;
    }
    if(g_ClawInhibit)return;
    Kitty_ClawInitOwner(attacker,&g_KittyClawOwner);
    g_KittyClawOwner.duration=(s16)duration;
    target=g_DancerObjects[(AT(u8,attacker,5)^1)*2];
    c->target_x=AT(s16,target,0x810);
    c->target_y=AT(s16,target,0x814);
    c->target_z=AT(s16,target,0x818);
    c->origin.x=c->primary.x=c->target_x;
    c->origin.y=c->primary.y=c->target_y+1500;
    c->origin.z=c->primary.z=c->target_z;
    c->traveled=0;
    if(*g_StageObject==11 && AT(u8,target,4)==11)
        c->origin.y=c->primary.y=c->target_y+3000;
    companion=g_DancerObjects[(AT(u8,attacker,5)^1)*2+1];
    if(companion && AT(u8,companion,0)) {
        c->target_x=AT(s16,companion,0x810);
        c->target_y=AT(s16,companion,0x814);
        c->target_z=AT(s16,companion,0x818);
        c->companion.x=c->target_x;
        c->companion.y=c->target_y+1500;
        c->companion.z=c->target_z;
    }
    quarter=duration>>2;
    c->wait=quarter*3;
    remaining=(s32)(duration-quarter*3);
    /* Native signed divide-by-four sequence rounds toward zero. */
    quarter=remaining/4;
    c->aperture=395;
    c->down=quarter+13;c->after=quarter-7;
    c->hold=quarter-15;c->close=quarter+15;
    c->speed=(c->origin.y-(c->target_y+g_ClawTargetYOffset))/c->down;
    c->aperture_speed=395/c->close;
    c->phase=0;c->rebound=-1;
    g_KittyClawOwner.attack_generation=0;
    g_ClawCounter=0;c->active=1;
    Kitty_ClawInitTargetEffects(attacker);
    if(*g_StageObject==11) {
        Stage11_ClawEvent(2);g_ClawStage11Done=-1;g_ClawStage11Arg=0;
    }
    Sfx_Play(0x170A,-1,-1,-1);
    if(g_SoundSlots[g_ClawSoundSlot][0]!=0xFFFF &&
       g_SoundSlots[g_ClawSoundSlot][3]==0x170C)
        Sfx_StopSlot(g_ClawSoundSlot);
}

/* 801CFAF0..801CFB17. Callback ABI: actor, event value, frames remaining.
 * Native Kitty does not use the event value. */
void Kitty_AttackEvent(void *actor,int event,u32 frames_remaining)
{
    Kitty_ClawStart(actor,frames_remaining);
}
