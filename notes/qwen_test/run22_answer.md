# Reverse Engineering of `0x80035760` — XA Audio Track Start

## 1. C Pseudocode

```c
/*
 * 0x80035760
 * Starts XA-ADPCM audio playback for a given track/channel.
 *
 * track_channel : 0-31.  Bits 3-4 select the track (index into CdlLOC table),
 *                   bits 0-2 select the XA channel.
 * flag          : only bit 0 is meaningful (stored as a state flag).
 *
 * Returns 0 on success, -1 on failure.
 */
int XA_StartTrack(int track_channel, int flag)
{
    short  *pSlot     = (short  *)0x8008A350;   /* "in-use" slot */
    CdlLOC *pLocTable = (CdlLOC *)0x8008A338;   /* 4-entry LSN table */

    /* --- guard: track_channel must be < 32 --- */
    if (track_channel >= 32)
        return -1;

    /* --- guard: slot must be free (== -1) --- */
    if (*pSlot != -1)
        return -1;

    /* --- mute CD-DA audio (non-blocking) --- */
    CdControl(0x0B /* Mute */, 0, 0);

    /* --- set XA filter: file = 1, channel = track_channel & 7 --- */
    CdlFILTER filter;
    filter.file    = 1;
    filter.channel = (u_char)(track_channel & 7);
    filter.pad[0]  = 0;
    filter.pad[1]  = 0;
    CdControlB(0x0D /* Setfilter */, &filter, 0);

    /* record the active channel */
    *(u_char *)0x8008A35D = (u_char)(track_channel & 7);

    /* --- set mode: 0xC8 = double-speed | XA-ADPCM real-time | XA filter on --- */
    u_char mode = 0xC8;
    CdControlB(0x0E /* Setmode */, &mode, 0);

    /* --- compute byte offset into the CdlLOC table ---
     *   index = (track_channel / 8) * 4   (i.e. track_channel / 2 bytes)
     */
    int locIndex = (track_channel / 8) * 4;
    CdlLOC *pLoc = &pLocTable[locIndex / 4];

    /* --- issue ReadS, retrying until the drive accepts it --- */
    while (CdControlB(0x1B /* ReadS */, pLoc, 0) == 0)
        ;

    /* --- demute (non-blocking) --- */
    CdControl(0x0C /* Demute */, 0, 0);

    /* --- write game state --- */
    *pSlot          = (short)track_channel;       /* 0x8008A350 */
    *(short *)0x8008A348 = (short)(flag & 1);

    /* --- pack the LSN (minute, second, sector) into a 24-bit word --- */
    u_char minute = pLoc->minute;
    u_char second = pLoc->second;
    u_char sector = pLoc->sector;

    *(u32 *)0x8008A354 = 0;                       /* clear adjacent field */

    u32 packedLSN = ((u32)minute << 16) | ((u32)second << 8) | (u32)sector;
    *(u32 *)0x8008A358 = packedLSN;
    *(u32 *)0x8008A34C = packedLSN;

    return 0;
}
```

## 2. Globals Touched

| Address | Size | What it holds (Guess unless noted) |
|---|---|---|
| `0x8008A338` | 16 B (4 × CdlLOC) | **Confirmed** – array of 4 `CdlLOC` entries (minute, second, sector, track) used as the LSN targets for `ReadS`. Index = `track_channel / 8`. |
| `0x8008A348` | 2 B | **Guess** – a one-bit flag from the caller (`flag & 1`), probably "loop" or "stereo-mono" select. |
| `0x8008A34C` | 4 B | **Guess** – packed LSN `(min<<16)\|(sec<<8)\|sector`; likely read by a polling/timer routine to know where playback is. |
| `0x8008A350` | 2 B | **Confirmed** – "slot in use" indicator. `-1` means free; otherwise holds the `track_channel` value. Checked on entry, written on success. |
| `0x8008A354` | 4 B | **Guess** – zeroed alongside the LSN write; possibly a "track number" or "interrupt pending" field that the game reads. |
| `0x8008A358` | 4 B | **Guess** – same packed LSN as `0x8008A34C`; a second copy for a different consumer (e.g. the SPU interrupt handler). |
| `0x8008A35D` | 1 B | **Guess** – the active XA channel (`track_channel & 7`), stored for later `Getparam` or channel-mixing logic. |

## 3. SDK Functions and Command Codes

| Address | Identity (Guess) | Rationale |
|---|---|---|
| `0x80043F5C` | **`CdControl`** (non-blocking) | Called for Mute/Demute where you don't need to wait; returns immediately. |
| `0x800441CC` | **`CdControlB`** (blocking) | Called for Setfilter, Setmode, ReadS where completion must be guaranteed before the next step. |

| Command | Name | Meaning in this function |
|---|---|---|
| `0x0B` | **Mute** | Silence CD-DA audio before reconfiguring to XA. |
| `0x0C` | **Demute** | Re-enable audio after XA stream is running. |
| `0x0D` | **Setfilter** | Select XA file 1, channel `track_channel & 7`. |
| `0x0E` | **Setmode** | `0xC8` = `0x80` (double speed) + `0x40` (XA-ADPCM real-time) + `0x08` (XA filter on). Confirmed by the bit definitions. |
| `0x1B` | **ReadS** | Start XA streaming read at the LSN in the `CdlLOC` pointer; "S" = no retry, used for streaming. |

**Value `0xC8`:** Confirmed – the three Setmode bits `0x80 | 0x40 | 0x08` mean "play at double speed, decode XA-ADPCM in real time, and route only the filtered XA file/channel to the SPU."

## 4. Plain-English Summary

**What it does (Confirmed):** This function starts XA-ADPCM audio streaming from the CD. It mutes the disc, configures the CD-ROM controller for XA playback (file 1, the requested channel, double-speed, real-time decode), issues a `ReadS` at the track's LSN (retrying until the drive accepts it), then unmutes. It records the active track/channel and the starting LSN in a small state block at `0x8008A338`–`0x8008A35D`.

**Arguments (Guess):**
- `a0` (`track_channel`, 0–31): upper bits pick which of the four pre-stored LSNs to play; lower 3 bits pick the XA channel (0–7).
- `a1` (`flag`): a mode bit (only bit 0 is read), probably "loop" or "stereo" for the game's audio mixer.

**Return value (Confirmed):** `0` on success, `-1` if the track number is out of range (≥ 32) or the slot is already in use.

## 5. The `bgez / addiu 7 / sra 3` Sequence (0x80035810–0x80035820)

```
80035810  bgez    s1, 0x8003581c   ; if s1 >= 0, skip the correction
80035814  move    v0, s1           ; delay slot: v0 = s1  (always)
80035818  addiu   v0, s1, 7        ; only when s1 < 0: v0 = s1 + 7
8003581C  addiu   a0, zero, 0x1b   ; (unconditional)
80035820  sra     v0, v0, 3        ; v0 = v0 >> 3  (arithmetic)
```

**What it computes (Confirmed):** `v0 = s1 / 8` with truncation toward zero, for **all** signed 32-bit values of `s1`.

- If `s1 ≥ 0`: the `bgez` is taken, `v0 = s1`, then `sra` gives `s1 >> 3 = s1/8`. ✓
- If `s1 < 0`: the `bgez` is not taken, `v0 = s1 + 7`, then `sra` gives `(s1+7) >> 3`. Because `sra` rounds toward −∞, adding 7 before shifting compensates so the result rounds toward zero. Example: `s1 = −1` → `(−1+7) >> 3 = 0`; `s1 = −9` → `(−9+7) >> 3 = −1`. ✓

**Why the compiler emits it (Guess):** The R3000 has `div`/`divu`, but for a power-of-two divisor a shift is faster (1 cycle vs. a multi-cycle pipeline). The `+7` correction is the standard C-compiler idiom (GCC, SGI MIPSPro) to implement C's "divide truncates toward zero" semantics with an arithmetic shift, avoiding the hardware divider entirely.

## 6. Input Limitations

| Limitation | Source | Type |
|---|---|---|
| `track_channel` must be **< 32** | `slti v0, s1, 0x20` / `beqz` at 0x8003578C | **Confirmed** – explicit check, returns −1. |
| `track_channel` must be **≥ 0** in practice | The `/8` idiom handles negatives mathematically, but `s1 & 7` for the channel would yield 0–7 and the LSN index would be 0, silently using track 0. No explicit guard. | **Guess** – negative values are not explicitly rejected but are almost certainly unintended. |
| Slot `0x8008A350` must be **−1** (free) | `lh` / `beq` at 0x80035798–A0 | **Confirmed** – returns −1 if already in use. |
| `ReadS` must **eventually succeed** | `beqz v0, 0x80035810` loop at 0x80035834 | **Confirmed** – if the drive never accepts the command, this is an **infinite loop** (no timeout, no abort). |
| Only **4 tracks** are addressable | `s1 < 32` → `s1/8` ∈ {0,1,2,3} → 4 `CdlLOC` entries | **Confirmed** by the 32-value range and the 4-entry table. |
| XA **file is hard-coded to 1** | `sb v0(=1), 0x10(sp)` at 0x800357D4 | **Confirmed** – no parameter to select a different XA file. |