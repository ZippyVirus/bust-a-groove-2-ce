# Analysis of `0x80035760` – XA Audio Track Start

## 1. C Pseudocode

```c
/* Globals (resolved addresses) */
static unsigned char g_xa_start_table[16];  /* 0x8008A338 – 4 entries × 4 bytes: starting LSN per stream */
static short         g_xa_flag;             /* 0x8008A348 – bit-0 of caller's 2nd arg */
static int           g_xa_pos_lo;           /* 0x8008A34C – 24-bit starting position */
static short         g_xa_track;            /* 0x8008A350 – currently playing track (−1 = idle) */
static int           g_xa_state;            /* 0x8008A354 – cleared on start; used by other code */
static int           g_xa_pos_hi;           /* 0x8008A358 – 24-bit starting position (copy) */
static unsigned char g_xa_channel;          /* 0x8008A35D – channel (track & 7) */

/*
 * play_xa_track(track_number, flags)
 *
 * track_number : 0 – 31  (stream = track/8, channel = track&7)
 * flags        : bit 0 is stored in g_xa_flag for the caller's own bookkeeping
 *
 * returns 0 on success (or on invalid track number – no-op),
 *         1 if a track is already playing (request rejected).
 */
int play_xa_track(int track_number, int flags)
{
    /* --- guard: track number must be < 32 --- */
    if (track_number >= 0x20)
        return 0;                          /* Confirmed: slti / beqz path */

    /* --- guard: nothing may already be playing --- */
    if (g_xa_track != -1)
        return 1;                          /* Confirmed: lh / beq path */

    /* --- mute the CD --- */
    CdControl(0x0B, 0, 0);                 /* CdlMute  */

    /* --- set XA filter (file = 1, channel = track & 7) --- */
    unsigned char filter[4];
    filter[0] = 1;                         /* file number            */
    filter[1] = track_number & 7;          /* channel                */
    /* filter[2..3] = stack padding (uninitialised but unused)       */
    CdControlB(0x0D, filter, 0);           /* CdlSetfilter */

    g_xa_channel = track_number & 7;       /* Confirmed: sb to 0x8008A35D */

    /* --- set mode: double-speed XA-ADPCM --- */
    unsigned char mode = 0xC8;
    CdControlB(0x0E, &mode, 0);            /* CdlSetmode   */

    /* --- read the first sector (retry until success) --- */
    int  idx    = (track_number / 8) * 4;  /* byte offset into table */
    unsigned char *entry = &g_xa_start_table[idx];

    while (!CdControlB(0x1B, entry, 0))    /* CdlReadS – blocking read */
        ;                                   /* retry */

    /* --- unmute --- */
    CdControl(0x0C, 0, 0);                 /* CdlDemute  */

    /* --- record state --- */
    g_xa_track   = track_number;           /* sh  → 0x8008A350 */
    g_xa_flag    = flags & 1;             /* sh  → 0x8008A348 */

    /* --- extract 24-bit starting position from the table entry --- */
    int pos = (entry[0] << 16) | (entry[1] << 8) | entry[2];

    g_xa_state  = 0;                       /* sw  → 0x8008A354 */
    g_xa_pos_hi = pos;                     /* sw  → 0x8008A358 (overwritten with full 24-bit) */
    g_xa_pos_lo = pos;                     /* sw  → 0x8008A34C */

    return 0;                              /* Confirmed: v0 = 0 at 0x80035880 */
}
```

## 2. Globals Touched

| Address | Name (mine) | Size | Probable role | Evidence |
|---|---|---|---|---|
| `0x8008A338` | `g_xa_start_table` | 16 B (4 × 4 B) | Starting LSN / sector position for each of 4 XA streams | **Confirmed** – used as `a1` to `CdlReadS`; read byte-wise to build a 24-bit position. Other functions (`FUN_8003564C` writes a word here; `FUN_80035930` reads) treat it as a data table. |
| `0x8008A348` | `g_xa_flag` | 2 B | Caller's bit-0 flag, stored for later use | **Confirmed** – `sh s3` (which is `a1 & 1`). `FUN_800356F8` writes, `FUN_80035A80`/`FUN_80035AA8` read. |
| `0x8008A34C` | `g_xa_pos_lo` | 4 B | 24-bit starting position (low copy) | **Confirmed** – `sw a0` after building the 24-bit value. `FUN_800359F8` writes. |
| `0x8008A350` | `g_xa_track` | 2 B | Currently playing track number; **−1 = idle** | **Confirmed** – read as `lh`, compared to −1, written with `sh`. Many other functions read/write it, consistent with a "current track" global. |
| `0x8008A354` | `g_xa_state` | 4 B | Stream state word; zeroed on start | **Guess** – cleared to 0 here; read by `FUN_80010000`, `FUN_80011C3C`, etc. Probably a "bytes remaining" or "stream active" counter. |
| `0x8008A358` | `g_xa_pos_hi` | 4 B | 24-bit starting position (high / working copy) | **Confirmed** – written twice (first 16-bit, then full 24-bit). `FUN_800356F8` writes. |
| `0x8008A35D` | `g_xa_channel` | 1 B | XA channel number (`track & 7`) | **Confirmed** – `sb v1` where `v1 = s1 & 7`. `FUN_800356F8` writes a byte here. |

## 3. SDK Functions & Command Codes

| Address | Identity | Evidence |
|---|---|---|
| `0x80043F5C` | **`CdControl`** (non-blocking) | **Guess** – used for Mute/Demute which are fire-and-forget; `a2` (result) is always NULL. |
| `0x800441CC` | **`CdControlB`** (blocking) | **Guess** – used for Setfilter, Setmode, ReadS where completion must be waited on before the next step. |

| Code | Name | Meaning in this function |
|---|---|---|
| `0x0B` | **CdlMute** | Silence CD audio before reconfiguring the XA path. |
| `0x0C` | **CdlDemute** | Restore audio after the first sector has been read and the stream is armed. |
| `0x0D` | **CdlSetfilter** | Select XA file = 1, channel = `track & 7` so only that channel is decoded. |
| `0x0E` | **CdlSetmode** | Set mode byte `0xC8`. |
| `0x1B` | **CdlReadS** | Read one 2352-byte sector at the table's starting position *without* the CD-ROM controller's built-in retry (essential for real-time streaming). |

### Value `0xC8` (mode byte)

| Bit | Value | Set? | Meaning |
|---|---|---|---|
| 7 | `0x80` | ✔ | **Double speed** – read at 2× to keep up with real-time playback |
| 6 | `0x40` | ✔ | **XA-ADPCM real-time audio** – the SPU decodes ADPCM on the fly |
| 5 | `0x20` | ✘ | Whole 2340-byte sectors |
| 3 | `0x08` | ✘ | XA filter on (redundant here; Setfilter already selects the channel) |
| 2 | `0x04` | ✘ | IRQ during CD-DA playback |
| 1 | `0x02` | ✘ | Auto-pause at end of track |
| 0 | `0x01` | ✘ | CD-DA audio on |

So `0xC8` = **double-speed, XA-ADPCM real-time streaming**. **Confirmed** (bits decode directly from the reference table).

## 4. Plain-English Summary

This function **starts real-time XA (eXtended Audio) ADPCM streaming** for a given track. **Guess** (based on the command sequence and globals).

* **Argument 0 (`track_number`):** 0 – 31. The upper bits (`track / 8`, range 0 – 3) select *which* of the four pre-recorded audio streams to play; the lower three bits (`track & 7`) select the *channel* within that stream.
* **Argument 1 (`flags`):** A bitmask; only bit 0 is used and is stashed in `g_xa_flag` for the caller's own bookkeeping (e.g. "loop" or "one-shot"). **Guess** on the semantic meaning of the bit.
* **Return:** `0` = success (or no-op because the track number was out of range); `1` = rejected because another track is already playing. **Confirmed** by tracing `v0`.

The sequence is: **Mute → Setfilter → Setmode → ReadS (retry loop) → Demute → record state**. This is the canonical PS1 XA start-up sequence. **Confirmed** (matches the SDK documentation order).

## 5. The `bgez / addiu 7 / sra 3` Idiom (0x80035810 – 0x80035820)

```asm
80035810  bgez    s1, 0x8003581c   # if s1 ≥ 0, skip correction
80035814  move    v0, s1           #  delay slot: v0 = s1
80035818  addiu   v0, s1, 7        #  v0 = s1 + 7   (correction for negatives)
8003581C  addiu   a0, zero, 0x1b   #  a0 = 0x1B     (delay slot of bgez)
80035820  sra     v0, v0, 3        #  v0 = v0 ÷ 8  (arithmetic right shift)
```

This is the standard **compiler-generated integer division by 8 that rounds toward zero**. **Confirmed** (the instruction pattern is unambiguous).

* **When `s1 ≥ 0`:** the branch is taken, `v0` was loaded with `s1` in the delay slot, and `sra v0, v0, 3` computes `s1 / 8`.
* **When `s1 < 0`:** the branch is *not* taken; `v0 = s1 + 7` is computed, then `sra` gives `(s1 + 7) / 8`. Because `sra` is an *arithmetic* (sign-extending) shift, adding 7 before shifting by 3 makes the result round toward zero instead of toward −∞. Example: `s1 = −1 → (−1+7)>>3 = 6>>3 = 0`; `s1 = −9 → (−9+7)>>3 = −2>>3 = −1`. **Confirmed** (standard MIPS idiom).

The compiler emits this instead of `div`/`divu` because dividing by a power of two is faster as a shift, and the R3000's `div`/`divu` unit has high latency. **Guess** (performance motivation; the code pattern is confirmed).

## 6. Input Limitations

| Limitation | Source | Mark |
|---|---|---|
| `track_number` must be **< 32** (0 – 31) | `slti v0, s1, 0x20` at 0x80035774; otherwise the function returns 0 without doing anything | **Confirmed** |
| `track_number` must be **≥ 0** in practice | The `bgez`/`+7`/`sra` division handles negatives syntactically, but a negative index would read `g_xa_start_table` at a negative offset (out-of-bounds). No explicit check exists. | **Confirmed** (no guard) / **Guess** (caller presumably never passes negatives) |
| Only **4 distinct starting positions** exist (table has 4 × 4-byte entries) | `track / 8` yields 0 – 3; the table at `0x8008A338` is 16 bytes | **Confirmed** |
| Only **8 channels per stream** (0 – 7) | `andi v1, s1, 7` → channel; XA hardware supports 8 channels | **Confirmed** |
| The function is **single-instance**: it refuses to start if `g_xa_track ≠ −1` | `lh` / `beq` at 0x80035798–0x800357A0 | **Confirmed** |
| `CdlReadS` must **succeed** (return non-zero) before the function proceeds; otherwise it loops forever | `beqz v0, 0x80035810` retry loop | **Confirmed** (infinite loop on persistent failure) |
| The XA **file number is hard-coded to 1** | `addiu v0, zero, 1` → `sb` to `filter[0]` | **Confirmed** |