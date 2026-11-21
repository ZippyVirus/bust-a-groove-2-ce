/*
 * memcard_save.c -- readable reconstruction of the save-file write, read and load retry (Main Executable),
 * analysis only (not built). Decompiled 2026-11-18 with Options > SOUNDTRACK (PLAN.md s5): its weights travel in a
 * tail after the save record. Evidence: MIPS listing of the current Studio bytes (patches/ghidra/edits.json
 * workspace image) for 800239CC..80023C47, 80023C90..80023D8F and 80023E90..80023EE3; earlier Ghidra C in
 * decomp/controller_remapping/raw/800239CC_MemCard_Save.c; layout notes in notes/native_ids/SAVE_BLOCK.md.
 *
 * The Studio bytes are retail here except where noted; the final link (tools/relayout.py) then
 *   - moves g_Save (8004F650 -> 800548CC) and its two backups and grows the record copy from 0x84 to 0x94 bytes
 *     (tools/save_block.py, cleared[32]);
 *   - NEW CE 2026-11-18 (tools/soundtrack_pick.py): MemCard_Save 80023A64 `move v0, a1` -> `jal Song_TailPack`
 *     (copies the 52-byte SOUNDTRACK tail to both records at +0x94, inside the checksummed 0xFC bytes, and clears the
 *     merge flag); MemCard_Load's record copy at 80023D34 -> the save block load that also unpacks the tail into
 *     Song_Ram; the two merge callers of MemCard_LoadRetry (8002436C AUTO SAVE ON, 80025040 state 32) -> jal
 *     Song_LoadMerge (sets the merge flag, so a merge keeps the tail in RAM instead of the card's).
 */
typedef unsigned char u8;
typedef unsigned int u32;

int  open(const char *name, int mode);                  /* 8004B6FC LIBAPI */
int  lseek(int fd, int offset, int whence);             /* 8004B70C */
int  read(int fd, void *buf, int n);                    /* 8004B71C */
int  write(int fd, void *buf, int n);                   /* 8004B72C */
int  close(int fd);                                     /* 8004B73C */
int  MemCard_Ready(int port);                           /* 800238C0, Likely: 0 when the card answers */
int  MemCard_Probe(int port);                           /* 80023814 */
int  MemCard_FileExists(int port);                      /* 80023978, Likely */
int  SaveRecord_Bad(const u8 *record);                  /* 80023C48, Likely: 0 when the checksum matches */

#define SAVE_NAME     ((const char *)0x80052848)        /* "bu00:BASLUS-01159..." file name */
#define SAVE_HEADER   ((const u8 *)0x8005285C)          /* 512-byte card header and icon; byte 3 = block count */
#define g_Save        ((u8 *)0x8004F650)                /* retail; relinked to 800548CC */
#define RECORD_BYTES  0x84                              /* retail copy (32 words + 1); CE relink: 0x94 */

/* 800239CC, Confirmed: write header + two identical records (+0x200, +0x300) and read it back to verify. 0 / -1. */
int MemCard_Save(int port)
{
    u8 buf[1024], check[1024];
    u32 sum = 0;
    int fd, n, k;

    if (MemCard_Ready(port))
        return -1;
    for (k = 0; k < 1024; k++)
        buf[k] = 0;
    for (k = 0; k < 512; k++)
        buf[k] = SAVE_HEADER[k];
    for (k = 0; k < RECORD_BYTES; k++) {
        buf[0x200 + k] = g_Save[k];
        buf[0x300 + k] = g_Save[k];
    }
    /* 80023A64: CE jal Song_TailPack here (tail into buf+0x294 and buf+0x394) */
    for (k = 0; k < 63; k++)
        sum ^= ((u32 *)(buf + 0x200))[k];
    *(u32 *)(buf + 0x2FC) = sum;
    *(u32 *)(buf + 0x3FC) = sum;
    if (MemCard_Probe(port))
        return -1;
    if (!MemCard_FileExists(port)) {                    /* create with the header's block count */
        fd = open(SAVE_NAME, ((signed char)SAVE_HEADER[3] << 16) | 0x200);
        if (fd == -1)
            return 1;
        close(fd);
    }
    fd = open(SAVE_NAME, 2);
    if (fd == -1)
        return -1;
    n = write(fd, buf, 1024);
    close(fd);
    if (n != 1024)
        return -1;
    fd = open(SAVE_NAME, 1);
    if (fd == -1)
        return -1;
    n = read(fd, check, 1024);
    close(fd);
    if (n != 1024)
        return -1;
    for (k = 0; k < 1024; k++)
        if (buf[k] != check[k])
            return -1;
    return 0;
}

/* 80023C90, Confirmed: read the two records (file offset 512) and load the first valid one into g_Save. */
int MemCard_Load(int port)
{
    u8 rec[512];
    const u8 *use;
    int fd, n, k;

    if (MemCard_Ready(port))
        return -1;
    fd = open(SAVE_NAME, 1);
    if (fd == -1 || lseek(fd, 512, 0) == -1)
        return -1;
    n = read(fd, rec, 512);
    close(fd);
    if (n != 512)
        return -1;
    use = rec;
    if (SaveRecord_Bad(use)) {
        use = rec + 256;
        if (SaveRecord_Bad(use))
            return -1;
    }
    for (k = 0; k < RECORD_BYTES; k++)                  /* 80023D34: CE save block load + Song_Ram tail unpack */
        g_Save[k] = use[k];
    return 0;
}

/* 80023E90, Confirmed: MemCard_Load up to six times; 0 on success, -1 otherwise. Callers: the merges 8002436C
 * (AUTO SAVE switched on) and 80025040 (state 32), the plain loads 80024C40 and 80025AD4. */
int MemCard_LoadRetry(int port)
{
    int tries;
    for (tries = 1; ; tries++) {
        if (!MemCard_Load(port))
            return 0;
        if (tries >= 6)
            return -1;
    }
}
