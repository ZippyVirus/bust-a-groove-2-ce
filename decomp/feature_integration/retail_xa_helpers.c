/* USA Main Executable, 800358C8..80035AA7, resident for every mode.
 * Retail reconstruction, analysis/differential-test source only. Not installed.
 * Checked against untouched USA bytes; see gameplay_xa_verification.json.
 * Native SDK-facing calls remain external. CE adaptations change only global
 * placement and the expanded XA-file position table base, via the two macros.
 * Function return values are not claimed: callers/ABI beyond side effects remain open.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
#ifndef XA_BSS_SHIFT
#define XA_BSS_SHIFT 0
#endif
#ifndef XA_FILE_POS_BASE
#define XA_FILE_POS_BASE 0x8008A338u
#endif
#define V(t,a) (*(volatile t *)((a) + XA_BSS_SHIFT))

/* Symbol names identify calls, not independently reconstructed SDK bodies. */
extern int CdControl(unsigned command, const void *parameters, void *result); /* 80043F5C */
extern int CdControlB(unsigned command, const void *parameters, void *result); /* 800441CC */
extern int CdMix(const void *volume); /* 8004431C */

/* 800359A0..800359F7. Config byte 8005E6B8 selects channel routing.
 * Its role as stereo/mono is Likely, not established by this body alone.
 * The four bytes are in native CdlATV order. Narrow BEFORE halving.
 */
void Retail_Xa_ApplyCdMixVolume(unsigned volume)
{
    u8 routing[4];
    u8 level = (u8)volume;
    if (V(u8,0x8005E6B8) == 0) {
        routing[0] = level; routing[1] = 0;
        routing[2] = level; routing[3] = 0;
    } else {
        level >>= 1;
        routing[0] = level; routing[1] = level;
        routing[2] = level; routing[3] = level;
    }
    CdMix(routing);
}

/* 800358C8..8003592F. The initial mute is issued once; only pause retries.
 * The applied volume is read before any playing-state reset.
 */
void Retail_Xa_StopNow(void)
{
    u8 applied;
    CdControl(0x0B, 0, 0);
    while (!CdControlB(9, 0, 0)) {}
    applied = V(u8,0x8008A35C);
    V(s16,0x8008A350) = -1;
    V(u32,0x8008A354) = 0;
    V(u16,0x8008A348) = 0;
    Retail_Xa_ApplyCdMixVolume(applied);
}

/* 80035930..8003599F. Original uses signed division truncated toward zero,
 * including negative requests, and has no bounds check. Preserve that fact.
 * Each XA file position occupies four bytes at 8008A338 + 4*(track/8).
 */
void Retail_Xa_SeekFile(int track)
{
    if (V(s16,0x8008A350) == -1)
        while (!CdControlB(0x15, (const void *)(XA_FILE_POS_BASE + (u32)(track / 8) * 4), 0)) {}
}

/* 800359F8..80035A7F. Confirmed packed raw position query, NOT an elapsed
 * counter update. The bytes are combined unchanged; no BCD conversion or
 * subtraction occurs. The CD call's return value is ignored. A negative
 * signed second byte suppresses the write; an idle track writes 0xFFFFFFFF.
 */
void Retail_Xa_QueryPackedReadPosition(void)
{
    volatile u8 *reply = (volatile u8 *)(0x8008A328u + XA_BSS_SHIFT);
    if (V(s16,0x8008A350) == -1) {
        V(u32,0x8008A34C) = 0xFFFFFFFFu;
        return;
    }
    CdControlB(0x10, 0, (void *)reply);
    if ((s8)reply[1] >= 0)
        V(u32,0x8008A34C) = ((u32)reply[0] << 16) + ((u32)reply[1] << 8) + reply[2];
}

/* 80035A80..80035AA7. Byte narrowing and existing flag preservation matter.
 * Zero is accepted here; safety of a later zero-duration fade is not claimed.
 */
void Retail_Xa_RequestFade(unsigned duration)
{
    V(u8,0x8008A330) = (u8)duration;
    V(u8,0x8008A331) = (u8)duration;
    V(u16,0x8008A348) = V(u16,0x8008A348) | 2;
}
