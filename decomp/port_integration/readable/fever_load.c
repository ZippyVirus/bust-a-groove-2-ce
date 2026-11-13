/* Retail reconstruction, analysis only. Every instruction in USA
 * 800313EC..800316E8 reviewed 2026-11-13. Not a source replacement.
 * The unchanged algorithm is represented once; CE differences are table rows,
 * resident relocations, the Archive_StartRead implementation, and the costume
 * dispatch call at 8003147C. CE_FeverStartRead records that adaptation separately.
 * Address macros intentionally preserve original widths and physical layout.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define R(T,A) (*(T *)(A))
#define FIELD(T,P,O) (*(T *)((u8 *)(P)+(O)))
extern int Archive_StartRead(int row, void *dest); /* 8001F5E8 */
extern int Archive_PollRead(void);               /* 8001F69C */
extern int IsDfsMagic(void *p);                  /* 8001F86C */
extern int Archive_GetChild(void *,int,void **); /* 8001F8CC */
extern void *Memcpy_Bios(void *,const void *,u32); /* 8004B5BC */
extern u32 ClipList_Append(void *,u32 *);         /* 800123E8, role Likely */
extern void ClipList_BuildLengths(void *);        /* 80012418, role Likely */
extern void ClipList_BuildEvents(u32 *,u32 *,u32); /* 80012490, role Likely */
extern u32 CameraList_Append(void *,u32 *);       /* 800140EC, role Likely */

int Fever_LoadStep_Retail(int poll)
{
    u8 *actor, *cursor;
    void *clips, *cameras;
    u32 old_count, pad, added, total, i;
    void *shared;
    if (!poll) {
        R(u8,0x8008A2D0)=0;
        R(u8 *,0x8008A2D4)=R(u8 *,0x8008A30C)+0x5BC;
    }
    if (R(u8,0x8008A2D0)==0) {
        actor=R(u8 *,0x8008A31C);
        Archive_StartRead(R(u16,0x80056704+FIELD(u8,actor,4)*4+
                           (R(u8,0x8005FBB0)-1)*2),R(void *,0x8008A2D4));
        R(u8,0x8008A2D0)=1;
        return 1;
    }
    if (R(u8,0x8008A2D0)!=1) return 1;
    {
        int left=Archive_PollRead();
        /* Only -1 retries. Other negative values take the nonzero/busy path. */
        if (left==-1) { R(u8,0x8008A2D0)=0; return 1; }
        if (left) return 1;
    }
    if (!IsDfsMagic(R(void *,0x8008A2D4))) {
        R(u8,0x8008A2D0)=0;
        return 1;
    }
    Archive_GetChild(R(void *,0x8008A2D4),0,&clips);
    cursor=R(u8 *,0x8008A30C);
    Archive_GetChild(R(void *,0x8008A2D4),1,&cameras);
    actor=R(u8 *,0x8008A31C);
    old_count=FIELD(u32,actor,0x820);
    pad=R(u8,0x8005FBB0)==2 ? 126-old_count : 0;
    Memcpy_Bios(cursor,FIELD(void *,actor,0x824),old_count*4);
    FIELD(void *,actor,0x824)=cursor;
    /* Unsigned comparison and subtraction match the original. No validation
     * of count <=126 is invented here. Validity is a caller/package contract. */
    for(i=old_count;i<old_count+pad;i++)
        FIELD(u32 *,actor,0x824)[i]=FIELD(u32 *,actor,0x824)[0];
    added=ClipList_Append(clips,FIELD(u32 *,actor,0x824)+old_count+pad);
    total=old_count+pad+added;
    cursor+=total*4;
    FIELD(void *,actor,0x828)=cursor;
    cursor=(u8 *)(((unsigned long)(cursor+total*2)+3)&~3ul);
    FIELD(void *,actor,0x82C)=cursor;
    cursor+=total*4;
    FIELD(u32,actor,0x820)=total;
    ClipList_BuildLengths(actor);
    ClipList_BuildEvents(FIELD(u32 *,actor,0x824),FIELD(u32 *,actor,0x82C),total);
    {
        void *companion=R(void *,0x80060E34+FIELD(u8,actor,5)*8);
        if(companion) {
            FIELD(void *,companion,0x824)=FIELD(void *,actor,0x824);
            FIELD(void *,companion,0x828)=FIELD(void *,actor,0x828);
            FIELD(void *,companion,0x82C)=FIELD(void *,actor,0x82C);
            FIELD(u32,companion,0x820)=FIELD(u32,actor,0x820);
        }
    }
    shared=R(void *,0x8005E668);
    Memcpy_Bios(cursor,FIELD(void *,shared,4),FIELD(u32,shared,0)*4);
    shared=R(void *,0x8005E668);
    old_count=FIELD(u32,shared,0);
    FIELD(void *,shared,4)=cursor;
    added=CameraList_Append(cameras,(u32 *)cursor+old_count);
    /* Original reloads the shared pointer after the call. */
    shared=R(void *,0x8005E668);
    FIELD(u32,shared,0)+=added;
    return 0;
}
