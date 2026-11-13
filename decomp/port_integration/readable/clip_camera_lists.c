/* USA retail helper bodies, instruction-reviewed against the listings captured
 * by ports_capture.py. Analysis-only, no byte matching/source ownership claim.
 * Names describe the demonstrated operation; byte-level format validity remains
 * the caller's contract. No bounds checks exist in the original. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(T,P,O) (*(T *)((u8 *)(P)+(O)))

/* 800123E8..80012414: size-prefixed records, pointers address their payload. */
u32 ClipList_Append(void *source, u32 *out)
{
    u8 *p=source;
    u32 count=0,size;
    while((size=F(u32,p,0))!=0) {
        p+=4;
        *out++=(u32)(unsigned long)p;
        p+=size;
        count++;
    }
    return count;
}

/* 80012418..8001248C: zero first word means an empty clip; otherwise +4
 * supplies its unsigned halfword length. The zero case does not read +4. */
void ClipList_BuildLengths(void *actor)
{
    u32 i;
    for(i=0;i<F(u32,actor,0x820);i++) {
        void *clip=F(void **,actor,0x824)[i];
        F(u16 *,actor,0x828)[i]=F(u32,clip,0) ? F(u16,clip,4) : 0;
    }
}

/* 80012490..800124E0: clip first word points to another relative offset,
 * itself relative to that offset field. Null clips yield null event pointers. */
void ClipList_BuildEvents(u32 *clips,u32 *events,u32 count)
{
    u32 i;
    for(i=0;i<count;i++) {
        u8 *clip=(u8 *)(unsigned long)clips[i];
        u32 off=F(u32,clip,0);
        events[i]=off ? (u32)(unsigned long)(clip+off+F(u32,clip,off)) : 0;
    }
}

/* 800140EC..80014120: unlike clips, round size DOWN to a word boundary. */
u32 CameraList_Append(void *source,u32 *out)
{
    u8 *p=source;
    u32 count=0,size;
    while((size=F(u32,p,0))!=0) {
        p+=4;
        *out++=(u32)(unsigned long)p;
        p+=size&~3u;
        count++;
    }
    return count;
}
