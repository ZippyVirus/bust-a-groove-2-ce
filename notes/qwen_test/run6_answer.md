# Reverse Engineering: XA Audio Channel Initialiser (0x80035760)

## 1. C Pseudocode

```c
/*
 * XA_Audio_InitChannel
 *
 * arg0 (a0) : channel_id   – 0..31, selects one of 32 XA stream slots
 * arg1 (a1) : flags        – bit 0 saved as a per-channel flag
 *
 * Returns 0 on success, -1 on failure.
 */
int XA_Audio_InitChannel(int channel_id, int flags)
{
    /* ---- early-out guards ---- */
    if (channel_id >= 32)                        /* slti s1,0x20 / beqz */
        return -1;

    if (*(short *)g_xa_channel_state != -1)     /* lh 0x8008A350, beq -1 */
        return -1;

    /* ---- mute CD-DA so the XA filter can be re-programmed ---- */
    CdControl(0x0B, NULL, NULL);                 /* Mute */

    /* ---- CdlFILTER: file = 1, channel = channel_id & 7 ---- */
    unsigned char filter[4];
    filter[0] = 1;                               /* file  */
    filter[1] = (unsigned char)(channel_id & 7); /* XA ch */

    CdControlF(0x0D, filter, NULL);              /* Setfilter */

    /* also record the active XA channel byte */
    g_xa_active_channel = filter[1];             /* sb → 0x8008A35D */

    /* ---- Setmode: 0xC8 = double-speed | XA-ADPCM real-time | XA filter on ---- */
    unsigned char mode = 0xC8;
    CdControlF(0x0E, &mode, NULL);               /* Setmode */

    /* ---- read one XA sector (retry until accepted) ---- */
    int buf_index = channel_id / 8;              /* 0..3, signed-div-by-8 idiom */
    unsigned char *buf = &g_xa_sector_buf[buf_index * 4];

    while (CdControlF(0x1B, buf, NULL) == 0)     /* ReadS – busy-wait */
        ;

    /* ---- demute ---- */
    CdControl(0x0C, NULL, NULL);                 /* Demute */

    /* ---- commit state ---- */
    g_xa_channel_state = (short)channel_id;      /* sh → 0x8008A350 */
    g_xa_flag          = (short)(flags & 1);     /* sh → 0x8008A348 */

    /* ---- extract XA sub-header (bytes 0-2 of the sector) ---- */
    unsigned int sample_count = (unsigned short)(buf[1] | (buf[2] << 8));
    unsigned int sub_type     = buf[0];          /* 0x00 = audio, 0x10 = data */

    g_xa_status = 0;                             /* sw 0 → 0x8008A354 */

    unsigned int header_val = sample_count | (sub_type << 16);
    g_xa_header_copy = header_val;               /* sw → 0x8008A358 */
    g_xa_header      = header_val;               /* sw → 0x8008A34C */

    return 0;
}
```

## 2. Globals Touched

| Address | Width | Pseudocode name | Probable meaning |
|---|---|---|---|
| `0x8008A338` | 16 B (4 × 4) | `g_xa_sector_buf[4]` | Per-slot XA sector-header buffers (4 bytes each). **Guess** – the code indexes by `channel_id/8` and reads the first 4 bytes of a ReadS sector, which is the XA sub-header. |
| `0x8008A348` | 2 B | `g_xa_flag` | Stores bit 0 of the `flags` argument. **Guess** – likely a "loop" or "repeat" indicator for the XA stream. |
| `0x8008A34C` | 4 B | `g_xa_header` | XA sub-header value: bits 0-15 = sample count, bit 16 = sub-header type. **Confirmed** by the byte-extraction code. |
| `0x8008A350` | 2 B | `g_xa_channel_state` | −1 means "no XA channel active / ready to init"; otherwise holds the last initialised `channel_id`. **Confirmed** – the function checks for −1 before proceeding and writes `channel_id` on success. |
| `0x8008A354` | 4 B | `g_xa_status` | Cleared to 0 on successful init. **Guess** – likely a remaining-sample counter or interrupt status word used by the playback ISR. |
| `0x8008A358` | 4 B | `g_xa_header_copy` | Second copy of the XA header value (same value as `g_xa_header`). **Confirmed** – both stores receive the identical `a0` register. |
| `0x8008A35D` | 1 B | `g_xa_active_channel` | The XA channel number (0-7) that was set via Setfilter. **Confirmed** – written as `channel_id & 7`. |

## 3. SDK Functions and Command Codes

| Address | Function | Evidence |
|---|---|---|
| `0x80043F5C` | **CdControl** (blocking) | Called with Mute/Demute; the delay-slot pattern (`jal` / `move a2, zero`) matches the 3-arg PsyQ signature. **Guess** on the exact name (CdControl vs CdControlB – both block). |
| `0x800441CC` | **CdControlF** (non-blocking / fire-and-forget) | Called for Setfilter, Setmode, ReadS; the ReadS call sits in a retry loop, consistent with a non-blocking variant that returns immediately. **Guess** on the exact name. |

| Code | Name (from SDK table) | Meaning in this function |
|---|---|---|
| `0x0B` | **Mute** | Silence CD-DA audio before re-programming the filter. |
| `0x0C` | **Demute** | Restore audio after the filter/mode are set. |
| `0x0D` | **Setfilter** | Tell the CD-ROM controller to pass only file 1, XA channel `channel_id & 7` to the DMA. |
| `0x0E` | **Setmode** | Set operating mode to `0xC8`. |
| `0x1B` | **ReadS** | Read one sector without retry (streaming read). The retry loop is in the game code, not the drive. |

**`0xC8`** (Setmode value) = `0x80 | 0x40 | 0x08`:

| Bit | Meaning |
|---|---|
| `0x80` | Double-speed read |
| `0x40` | XA-ADPCM real-time audio playback |
| `0x08` | XA filter on (only the file/channel set by Setfilter is delivered) |

**Confirmed** – the bit meanings come from the SDK Setmode table; the fact that this is an XA-streaming setup is **confirmed** by the surrounding Setfilter + ReadS sequence.

## 4. Plain-English Summary

The function initialises one of 32 XA audio stream slots.

* **Argument 0 – `channel_id` (0-31):** identifies which slot the caller wants. The low 3 bits (`channel_id & 7`) select the physical XA channel on the CD; the high bits (`channel_id / 8`) select one of four 4-byte header buffers. **Guess** – the 32-slot layout is inferred from the `< 32` guard and the `/8` indexing.
* **Argument 1 – `flags`:** only bit 0 is used; it is stored in `g_xa_flag`. **Guess** – probably a "loop this track" flag read by the playback interrupt handler.

**What it does, step by step:**

1. Rejects the call if the slot number is out of range or another slot is already active (`g_xa_channel_state ≠ −1`).
2. Mutes CD-DA, sets the XA filter to the chosen file/channel, and sets the drive to double-speed XA-ADPCM mode with the filter enabled.
3. Issues a `ReadS` (streaming sector read) into the slot's 4-byte buffer, retrying in a tight loop until the drive accepts the command.
4. Demutes, records the channel state, flag, and the XA sub-header (sample count + sub-header type) in the global state block.
5. Returns **0** on success, **−1** on failure. **Confirmed** by tracing `v0` to `jr ra`.

## 5. The Signed-Divide-by-8 Idiom (0x80035810 – 0x80035820)

```asm
80035810  bgez    s1, 0x8003581c   # if s1 >= 0, skip the +7
80035814  move    v0, s1           # delay slot (always executes)
80035818  addiu   v0, s1, 7        # only reached when s1 < 0
8003581C  addiu   a0, zero, 0x1b   # (a0 = 0x1B, unrelated)
80035820  sra     v0, v0, 3        # arithmetic shift right 3
```

**What it computes:** `v0 = s1 / 8` with **rounding toward zero** (C integer-division semantics).

* If `s1 ≥ 0`: the `bgez` is taken, the `+7` is skipped, and `sra` gives `s1 >> 3 = s1/8`. ✓
* If `s1 < 0`: the `+7` executes first, so the shift computes `(s1+7) >> 3`, which equals `floor(s1/8)` rounded toward zero (e.g. −1 → 0, −8 → −1, −9 → −1). ✓

**Why the compiler emits it:** The R3000 has no signed-division-by-constant instruction. The `div`/`divu` hardware unit is slow (multi-cycle) and the compiler avoids it when the divisor is a compile-time power of two. The `bgez / addiu +(2ⁿ−1) / sra` sequence is the standard GCC/PSX-compiler idiom for signed division by 2ⁿ that matches C's "truncate toward zero" rule. **Confirmed** – the pattern is unambiguous in the instruction stream.

## 6. Input Restrictions

| Restriction | Where | Effect |
|---|---|---|
| `channel_id` must be **0 – 31** | `slti v0, s1, 0x20` at 0x80035774 | Values ≥ 32 cause an immediate `return −1`. **Confirmed** |
| `channel_id` must be **non-negative** in practice | the signed-div-by-8 at 0x80035810 handles negatives, but a negative `channel_id` would index the buffer array at a negative offset from `0x8008A338`, writing outside the intended 16-byte region. **Guess** – the code does not guard against this; it would corrupt adjacent globals. |
| Only **one slot** may be active at a time | `lh` + `beq −1` at 0x80035798-0x800357A0 | If `g_xa_channel_state ≠ −1`, the function returns −1 without touching the drive. There is no "release" path visible in this function; the caller must reset `g_xa_channel_state` to −1 before calling again. **Confirmed** (the check) / **Guess** (the caller's responsibility). |
| `flags` – only **bit 0** is read | `andi s3, s0, 1` at 0x80035800 | All other bits are ignored. **Confirmed** |
| The XA file number is **hard-coded to 1** | `sb v0, 0x10(sp)` with `v0 = 1` at 0x800357CC-0x800357D4 | The caller cannot select a different XA file; this function is specific to file 1 on the disc. **Confirmed** |