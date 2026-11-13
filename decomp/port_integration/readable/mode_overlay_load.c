/* Complete retail ModeOverlay_Load, 8002A6C0..8002A794 (54 instructions).
 * Analysis-only. Shared behavior with a single explicit CE frame-size delta.
 * Local frame offsets record the machine ABI, not a claim that a C compiler
 * reproduces the stack prologue or preserves its incidental register values.
 * mode is unsigned at the <5 test; there is no upper-bound/table check. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern int Archive_LoadEntry(int,void *);
extern int IsDbiMagic(void *);              /* 8001F884 */
extern int IsBpeMagic(void *);              /* 8001F89C */
extern void Bpe_Decompress(void *,void *,void *); /* 80035DC4 */
extern void Dbi_Install(void *,void *);     /* 8001F7E0 */
#ifndef BAG2CE_TRACK
#define BAG2CE_TRACK 0
#endif
#define MODE_FRAME_BYTES (BAG2CE_TRACK ? 0x19068 : 0x15068)
void ModeOverlay_Load(u32 mode)
{
    u32 frame[MODE_FRAME_BYTES/4];
    u8 *sp=(u8 *)frame;
    const u16 *rows=(const u16 *)0x80052CBC;
    if(mode<5) {
        do { Archive_LoadEntry(rows[mode],sp+0x10); }
        while(!IsDbiMagic(sp+0x10));
    } else {
        do { Archive_LoadEntry(rows[mode],sp+0xA830); }
        while(!IsBpeMagic(sp+0xA830));
        Bpe_Decompress(sp+0xA830,sp+0x10,sp+0x15050);
    }
    Dbi_Install(sp+0x10,*(void **)0x80010E50);
}

/* Complete retail DBI installer, 8001F7E0..8001F868. Confirmed operations;
 * final platform-call roles deliberately remain unresolved below.
 * Does not check magic or allocation bounds. Header +8 bytes ARE cleared for
 * every caller, including top-level modules, despite older documentation
 * leaving their third header word's meaning Unknown. */
extern void Memcpy_Fast(void *,const void *,u32); /* 8001F038 */
extern int DrawSync(int);                        /* 80047F88, Likely SDK */
extern void Platform_8004B6DC(void);
extern void Platform_8004B60C(void);
extern void Platform_8004B6EC(void);
void Dbi_Install(void *dbi,void *destination)
{
    u32 size=((u32 *)dbi)[1],zero_bytes=((u32 *)dbi)[2],i;
    u8 *end=(u8 *)destination+size;
    Memcpy_Fast(destination,(u8 *)dbi+12,size);
    for(i=0;i<zero_bytes;i++) end[i]=0;
    DrawSync(0);
    Platform_8004B6DC();
    Platform_8004B60C();
    Platform_8004B6EC();
}
int IsDbiMagic(void *p) { return *(u32 *)p==0x5F494244; }
