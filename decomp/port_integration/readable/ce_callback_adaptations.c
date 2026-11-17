/* CE adaptations reconstructed from pinned candidate bytes, analysis-only.
 * Existing binary/source writers retain ownership. These are not USA code. */
typedef unsigned char u8;
typedef unsigned short u16;
extern int Archive_StartRead(int,void *);

/* 80038D64..80038D88 plus 8004AA70..8004AA94, prelink addresses.
 * This precise installed predicate supersedes the historical generator text's
 * costume==2 form. No actor-id check exists at this point. The inherited table
 * and valid costume namespace constrain which actors reach these cases. */
int CE_FeverStartRead(unsigned costume,const u16 *native_row,void *destination)
{
    unsigned row;
    if(costume>=4) row=50; /* Hamm */
    else {
        row=*native_row;
        if(costume>=2 && row==20) row=42; /* Frida */
    }
    return Archive_StartRead(row,destination);
}

/* All eight port-stage DBIs have this exact 44-byte prelink routine at
 * 801E1780..801E17A8. Stage callback slot 80052F10 is installed by the stage
 * host/roster loader. This reconstruction is NEW CE, inspired by the native
 * stage callback's bonus request. It does not reconstruct the whole callback,
 * stage-event consumer, or prove naturally reachable activation. */
void CE_PortedStageBonusUpdate(void)
{
    /* NEW CE 2026-11-16 (word 2, the load-delay slot): g_StageEventCueChanged = 0, so Exe_FrameUpdateA (80013BE4)
     * never starts a stage-event camera shot (800180E4) from mode/slot bytes no ported stage fills. */
    *(u8 *)0x8005FB64=0;
    if(*(u8 *)0x8005FC91) {
        *(u8 *)0x8005FBC4=1;
        *(u8 *)0x8005FCA0=1;
    }
}

/* Hiro smoke already has a readable reconstruction in decomp/hiro/hiro_smoke.c.
 * This audit verifies that existing generator against all four installed DBIs;
 * it adds no duplicate Hiro C body and claims no new Hiro function coverage. */
