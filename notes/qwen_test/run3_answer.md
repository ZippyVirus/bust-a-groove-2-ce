# Decompilation of `0x80035760` — XA Music Play

## 1. C Pseudocode

```c
/*
 * XA music playback.
 *   track  – 0..31;  file = track / 8,  channel = track & 7
 *   flag   – bit 0 is latched into a global halfword
 * Returns  0 on success, -1 if the request is refused.
 */
int xa_play_music(int track, int flag)
{
    /* ---- early-out: track out of range or a track is already playing ---- */
    if (track >= 32)            return -1;          /* Confirmed */
    if (g_track_playing != -1)  return -1;          /* Confirmed */

    /* ---- 1. Mute the SPU so the old track can't bleed through ---- */
    CdControlB(0x0B /*Mute*/, NULL, NULL);         /* Confirmed */

    /* ---- 2. Select the XA file & channel (CdlFILTER) ---- */
    CdlFILTER filter;
    filter.file     = 1;                            /* Confirmed */
    filter.channel  = (unsigned char)(track & 7);   /* Confirmed */
    g_current_channel = (unsigned char)(track & 7); /* Confirmed */
    CdControl(0x0D /*Setfilter*/, &filter, NULL);   /* Confirmed */

    /* ---- 3. Set CD mode: double-speed + XA-ADPCM + XA filter ---- */
    unsigned char mode = 0xC8;                      /* Confirmed */
    CdControl(0x0E /*Setmode*/, &mode, NULL);       /* Confirmed */

    /* ---- 4. Latch bit 0 of the caller's flag ---- */
    g_flag_bit0 = flag & 1;                         /* Confirmed */

    /* ---- 5. Read the sector (ReadS) – retry until it succeeds ---- */
    int file_idx = track / 8;                       /* Confirmed */
    CdlLOC *ploc = &g_xa_files[file_idx];           /* Confirmed */
    for (;;) {
        int ok = CdControl(0x1B /*ReadS*/, ploc, NULL);
        if (ok) break;                              /* Confirmed */
        /* otherwise: infinite retry                Confirmed  */
    }

    /* ---- 6. Un-mute so the new track is audible ---- */
    CdControlB(0x0C /*Demute*/, NULL, NULL);        /* Confirmed */

    /* ---- 7. Record state for the per-frame update routine ---- */
    g_track_playing = track;                        /* Confirmed */

    /* pack CdlLOC {minute, second, sector} into one 32-bit word */
    unsigned int packed =
        ((unsigned int)ploc->minute  << 16) |
        ((unsigned int)ploc->second  <<  8) |
         (unsigned int)ploc->sector;
    g_start_pos = packed;                           /* 0x8008A358  Confirmed */
    g_play_pos  = packed;                           /* 0x8008A34C  Confirmed */
    g_elapsed   = 0;                                /* 0x8008A354  Confirmed */

    return 0;                                       /* Confirmed */
}
```

> **Naming note.** The two SDK entry points are labelled `CdControlB` and `CdControl` below, but the project notes explicitly mark the mapping as **Unknown**. The only thing the code proves is that `0x80043F5C` is called for Mute/Demute (no retry) and `0x800441CC` is called for Setfilter/Setmode/ReadS (ReadS is retried). *Guess.*

---

## 2. Global Variables Touched

| Address | Name used above | Probable contents | Status |
|---|---|---|---|
| `0x8008A350` | `g_track_playing` | Halfword. Track currently playing; **−1** means "none". Read at entry (refusal check), written on success. | Confirmed (code) / purpose from notes |
| `0x8008A35D` | `g_current_channel` | Byte. XA channel = `track & 7`, written after Setfilter. | Confirmed (code) |
| `0x8008A348` | `g_flag_bit0` | Halfword. Bit 0 of the caller's second argument. | Confirmed (code) / purpose **Unknown** |
| `0x8008A338` | `g_xa_files[4]` | Array of 4 × `CdlLOC` (4 bytes each). Disc positions of the four XA music files, filled at startup by `0x8003564C`. Indexed by `track / 8`. | Confirmed (code) / purpose from notes |
| `0x8008A358` | `g_start_pos` | Word. Packed start position `minute<<16 \| second<<8 \| sector`. | Confirmed (code) / purpose from notes |
| `0x8008A34C` | `g_play_pos` | Word. Same packed position, written at the same time as `g_start_pos`. Probably the "current" position that the update routine advances. | Confirmed (code) / purpose from notes |
| `0x8008A354` | `g_elapsed` | Word. Elapsed-time counter (≈ seconds), cleared to 0 on every play. | Confirmed (code) / purpose from notes |

---

## 3. SDK Functions and Command Codes

### The two call targets

| Address | Called with | Probable PsyQ name | Status |
|---|---|---|---|
| `0x80043F5C` | Mute (`0x0B`), Demute (`0x0C`) — **no retry** | `CdControlB` (blocking) | **Guess** – notes say mapping Unknown |
| `0x800441CC` | Setfilter (`0x0D`), Setmode (`0x0E`), ReadS (`0x1B`) — **ReadS retried** | `CdControl` (returns 0 on failure) | **Guess** – notes say mapping Unknown |

The retry-on-zero pattern on `0x800441CC` matches the documented behaviour of `CdControl` ("returns 1 on success and 0 on failure, so games retry in a loop"). *Guess.*

### Command codes (first argument, `u_char com`)

| Code | Name | Meaning in this function | Status |
|---|---|---|---|
| `0x0B` | **Mute** | Silence the SPU before switching tracks so the old audio doesn't overlap. | Confirmed (code + reference table) |
| `0x0C` | **Demute** | Un-silence the SPU after the new track is loaded. | Confirmed (code + reference table) |
| `0x0D` | **Setfilter** | Tell the CD controller which XA **file** (=1) and **channel** (`track & 7`) to pass through. Parameter is a 4-byte `CdlFILTER`. | Confirmed (code + reference table) |
| `0x0E` | **Setmode** | Set CD read mode. Parameter byte = `0xC8` (see below). | Confirmed (code + reference table) |
| `0x1B` | **ReadS** | "Read Sector" – start reading the sector at the `CdlLOC` position **without retry** (the game does its own retry loop). Used for XA streaming. | Confirmed (code + reference table) |

### The value `0xC8`

`0xC8` = `0x80 | 0x40 | 0x08`:

| Bit | Meaning |
|---|---|
| `0x80` | Double-speed CD read |
| `0x40` | XA-ADPCM real-time audio playback |
| `0x08` | XA filter on (only the file/channel set by Setfilter is played) |

This is the standard XA music setup described in the reference notes. **Confirmed** (code + reference table).

---

## 4. Plain-English Summary

**What it does.** This function starts (or re-starts) one of 32 XA music tracks on the PS1. It mutes the sound chip, tells the CD controller which of the four XA files and which of the eight channels inside that file to decode, switches the drive into double-speed XA-ADPCM mode, issues a "read this sector" command (retried until the drive acknowledges), then unmutes. It finally records the track number, the start sector, and resets an elapsed-time counter so that a separate per-frame update routine (`0x80035AA8`) can later stop the track when it reaches its length.

**Arguments.**

| Arg | Meaning |
|---|---|
| `track` (a0) | 0 – 31. Selects file `track / 8` (0-3) and channel `track & 7` (0-7). |
| `flag` (a1) | Only bit 0 is used; it is latched into `0x8008A348`. Purpose is **Unknown** (possibly a "loop" or "fade" hint for the update routine). |

**Return value.** `0` = track started successfully. `-1` = request refused (track ≥ 32, or a track is already playing). **Confirmed.**

---

## 5. The `bgez / addiu 7 / sra 3` Idiom (0x80035810 – 0x80035820)

```asm
80035810  bgez    s1, 0x8003581c      # if track >= 0, skip the bias
80035814  move    v0, s1              # delay-slot: v0 = track
80035818  addiu   v0, s1, 7           # v0 = track + 7  (bias)
8003581C  addiu   a0, zero, 0x1b      # a0 = 0x1B (ReadS)
80035820  sra     v0, v0, 3           # v0 = v0 >> 3  (arithmetic)
```

**What it computes:** `file_index = track / 8` (signed integer division, truncation toward zero).

**Why the compiler emits this instead of a single `sra`:**

* The R3000 has no "divide-by-constant" instruction, and the hardware `div` is slow (many cycles). For a power-of-two divisor the compiler uses a shift.
* However, `sra` (arithmetic shift right) implements **floor** division: `-1 >> 3 = -1`, whereas C requires `-1 / 8 = 0` (truncation toward zero).
* The fix: for negative `x`, compute `(x + (2ⁿ−1)) >> n` before the shift. Here `n = 3`, so the bias is `7`.
* `bgez` takes the fast path (no bias) when `track ≥ 0`; the fall-through adds the bias when `track < 0`.

In practice the earlier `slti …, 0x20` check means `track` is 0-31, so the negative path is never taken at runtime. The compiler still emits the general idiom because it is a mechanical lowering of `/ 8` on a signed `int`. **Confirmed** (the code) / **Guess** (that the source was C `track / 8` rather than `track >> 3`; the two are identical for 0-31).

---

## 6. Input Restrictions / Limitations

| Limitation | Detail | Status |
|---|---|---|
| **track must be 0 – 31** | `slti v0, s1, 0x20` rejects `track ≥ 32`. Negative values *pass* this signed comparison but would produce a negative `file_index` after the division, leading to an out-of-bounds read of `g_xa_files[]`. The code does **not** explicitly reject `track < 0`. | Confirmed (code) |
| **Only one track at a time** | If `g_track_playing ≠ -1`, the function returns −1 immediately. You must call the stop routine (`0x800358C8`) before starting a new track. | Confirmed |
| **Infinite retry on ReadS failure** | The `beqz v0, 0x80035810` loop has no timeout or maximum-retry count. If the drive never acknowledges (e.g. the `CdlLOC` was never filled because `CdSearchFile` failed at startup), the CPU hangs in this loop. | Confirmed |
| **File index is hard-coded to 1 in Setfilter** | `filter.file = 1` is a constant, not `track / 8 + 1` or similar. This means the XA filter is always set to file 1 regardless of which of the four files is selected. Whether this is correct depends on how the four XA files are laid out on the disc (they may all be "file 1" in the XA sense, with the channel doing the multiplexing). | Confirmed (code) / interpretation **Guess** |
| **`flag` is mostly ignored** | Only bit 0 is stored; bits 1-31 are discarded. The caller cannot influence volume, looping, or fade through this function. | Confirmed |
| **No volume setting here** | Volume is set by a separate function at `0x80035BE0` (per the notes). This function does not touch the SPU volume register. | Confirmed (code) / address from notes |