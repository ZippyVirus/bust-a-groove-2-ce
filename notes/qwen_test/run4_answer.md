# Analysis of `0x80035760` — XA Music Play Function

## 1. C Pseudocode

```c
/*
 * xa_music_play(track, flag)
 *
 * Starts playback of an XA music track on the CD.
 * Returns 0 on success, -1 on failure.
 */
int xa_music_play(int track, int flag)
{
    /* --- input validation --- */
    if (track >= 32)                          return -1;   /* Confirmed */
    if (g_current_track != -1)                return -1;   /* Confirmed */

    /* --- mute, configure, seek, unmute --- */

    /* Mute CD audio so we don't hear a glitch during switching */
    cd_control(0x0B /*Mute*/, NULL, NULL);

    /* Set XA filter: file = 1, channel = track & 7 */
    CdlFILTER filter;
    filter.file     = 1;
    filter.channel  = track & 7;
    cd_control_param(0x0D /*Setfilter*/, &filter, NULL);
    g_current_channel = track & 7;            /* 0x8008A35D */

    /* Set mode: double-speed + XA audio + XA filter */
    unsigned char mode = 0xC8;
    cd_control_param(0x0E /*Setmode*/, &mode, NULL);

    /* Remember bit 0 of the flag for the update/stop logic */
    g_play_flag_bit0 = flag & 1;              /* 0x8008A348 */

    /* Compute which of the 4 XA files this track belongs to */
    int file_index = track / 8;               /* 0..3 */

    /* Seek to the track's start position (retry on failure) */
    CdlLOC *loc = &g_xa_file_positions[file_index];  /* 0x8008A338 + file_index*4 */
    while (cd_control_param(0x1B /*ReadS*/, loc, NULL) == 0)
        ;  /* spin until the drive reports success */

    /* Unmute — audio is now flowing */
    cd_control(0x0C /*Demute*/, NULL, NULL);

    /* --- record state for the per-frame update function --- */
    g_current_track = track;                  /* 0x8008A350 */

    /* Pack the start position (minute, second, sector) for elapsed-time tracking */
    unsigned int packed = ((unsigned)loc->minute << 16)
                        | ((unsigned)loc->second << 8)
                        |  (unsigned)loc->sector;
    g_start_position   = packed;              /* 0x8008A358 */
    g_start_position2  = packed;              /* 0x8008A34C */
    g_elapsed_counter  = 0;                   /* 0x8008A354 */

    return 0;
}
```

> **Note on the two SDK call sites:** I've named them `cd_control` (for `0x80043F5C`, used for Mute/Demute) and `cd_control_param` (for `0x800441CC`, used for Setfilter/Setmode/ReadS). The reference notes state the exact PsyQ symbol names are **Unknown**; both are almost certainly variants of `CdControl` / `CdControlB`. *(Guess)*

---

## 2. Global Variables Touched

| Address | Name (suggested) | What it holds | Status |
|---|---|---|---|
| `0x8008A350` | `g_current_track` | Halfword. Track number currently playing, or **−1** if none. Written with the new track on success; read at entry to reject re-entry. | **Confirmed** (code reads/writes it; −1 sentinel is explicit in the branch) |
| `0x8008A35D` | `g_current_channel` | Byte. `track & 7` — the XA channel currently selected. | **Confirmed** (code writes `track & 7` here) |
| `0x8008A348` | `g_play_flag_bit0` | Halfword. Bit 0 of the caller's `flag` argument, stored for the update/stop function. | **Confirmed** (code writes `flag & 1` here); purpose **Guess** (likely a loop-once vs. loop-forever selector) |
| `0x8008A338` | `g_xa_file_positions` | Array of 4 × `CdlLOC` (4 bytes each). Disc positions of the 4 XA music files, filled at startup by `0x8003564C`. Indexed by `track / 8`. | **Confirmed** (code indexes into it with `file_index * 4`) |
| `0x8008A358` | `g_start_position` | Word. Packed start position: `minute<<16 \| second<<8 \| sector`. Used by the update function to compute elapsed time. | **Confirmed** (code packs and stores it) |
| `0x8008A34C` | `g_start_position2` | Word. Same packed value, stored redundantly. Possibly used by a different code path (e.g., the stop function). | **Confirmed** (code stores the same value); reason for duplication **Guess** |
| `0x8008A354` | `g_elapsed_counter` | Word. Elapsed-time counter (in sector or frame units), cleared to 0 on play. Incremented by the update function `0x80035AA8`. | **Confirmed** (code writes 0 here) |

---

## 3. SDK Functions and Command Codes

### The two call targets

| Address | Likely PsyQ name | Used for | Status |
|---|---|---|---|
| `0x80043F5C` | `CdControl` or `CdControlB` (blocking) | Mute (0x0B), Demute (0x0C) — simple no-parameter commands | **Guess** (reference notes say "Unknown") |
| `0x800441CC` | `CdControl` or `CdControlB` (blocking, retried on failure) | Setfilter (0x0D), Setmode (0x0E), ReadS (0x1B) — parameterised commands | **Guess** (reference notes say "Unknown"; the retry loop confirms it returns 0 on failure) |

Both take the same three-argument signature: `(u8 command, u8 *param, u8 *result)`. *(Confirmed from the calling convention in the code.)*

### Command codes

| Code | Name | Meaning in this function | Status |
|---|---|---|---|
| `0x0B` | **Mute** | Silences CD audio output before reconfiguring, so the user doesn't hear a click or the wrong channel. | **Confirmed** (standard Cdl command number) |
| `0x0D` | **Setfilter** | Programs the XA decoder's file/channel filter. Here: file = 1, channel = `track & 7`. | **Confirmed** |
| `0x0E` | **Setmode** | Sets the CD-ROM controller mode. Here: `0xC8`. | **Confirmed** |
| `0x1B` | **ReadS** | "Read Sector" — seeks the CD to the position in the `CdlLOC` and begins reading. Used here to jump to the track's start sector. Retried in a loop until the drive reports success. | **Confirmed** (retry loop is explicit in the code) |
| `0x0C` | **Demute** | Re-enables CD audio after the seek is complete. | **Confirmed** |

### Mode value `0xC8`

| Bit | Value | Meaning |
|---|---|---|
| `0x80` | set | **Double-speed** reading |
| `0x40` | set | **XA-ADPCM** real-time audio playback |
| `0x08` | set | **XA filter on** (only play the file/channel set by Setfilter) |
| `0x20` | clear | (whole 2340-byte sectors — not needed for XA) |
| `0x04` | clear | (CD-DA audio interrupt reporting — not needed) |
| `0x02` | clear | (auto-pause at end of track — the game handles stopping itself) |
| `0x01` | clear | (CD-DA audio — this is XA, not CD-DA) |

So `0xC8` = double-speed + XA audio + XA filter. This is the standard XA music playback setup. *(Confirmed from the bit definitions in the reference notes.)*

---

## 4. Plain-English Summary

**What it does:** Starts playback of one of 32 XA music tracks on the PS1 CD. It mutes the audio, tells the XA decoder which channel to output, configures the drive for double-speed XA reading, seeks the disc to the track's starting sector (retrying until the drive is ready), unmutes, and records all the state the per-frame update function needs to track elapsed time and stop the track when it ends.

**Arguments:**

| Arg | Register | Meaning |
|---|---|---|
| `track` | `a0` → `s1` | Track number, 0–31. Determines which of the 4 XA files (`track / 8`) and which channel within that file (`track & 7`) to play. |
| `flag` | `a1` → `s0` | A control flag. Only bit 0 is used (stored in `g_play_flag_bit0`). Its purpose is **Guess**: likely selects between "play once" and "loop" behaviour in the update function. |

**Return value:** `0` on success, `−1` on failure (track out of range, or another track already playing). *(Confirmed)*

---

## 5. The `bgez` / `addiu 7` / `sra 3` Sequence (0x80035810–0x80035820)

```
80035810  bgez    s1, 0x8003581c    ; if track >= 0, skip the bias
80035814  move    v0, s1            ; (delay slot — always executes)
80035818  addiu   v0, s1, 7         ; v0 = track + 7   (only if track < 0)
8003581C  addiu   a0, zero, 0x1b    ; (delay slot of bgez — always executes)
80035820  sra     v0, v0, 3         ; v0 = v0 / 8  (arithmetic shift)
```

**What it computes:** `file_index = track / 8` (integer division, rounded toward −∞).

**Why the compiler emits this pattern:**

MIPS R3000 has no fast integer-division instruction for the compiler to use for a constant divisor. Dividing by 8 is a shift, but a *logical* right shift (`srl`) would give wrong results for negative operands. The standard idiom is:

1. **If the value is negative**, add `divisor − 1` (i.e. 7) before shifting. This biases the result so that the arithmetic shift (`sra`, which preserves the sign bit) produces the correct floor-division result.
2. **If the value is non-negative**, skip the bias — a plain arithmetic shift already gives the correct result.

The `bgez` is the sign test. The `move` in the delay slot ensures `v0 = track` in the non-negative path (so the `sra` operates on the right value). The `addiu 7` only executes in the negative path. The `sra` then performs the actual division by 8.

In practice, the game only ever passes track values 0–31, so the negative path is dead code — but the compiler generated it because it doesn't know the caller's range. *(Confirmed that the code is present; Guess that it's dead in practice.)*

---

## 6. Input Limitations

| Limitation | How it's enforced | Status |
|---|---|---|
| **track must be 0–31** | `slti v0, s1, 0x20` → if `track ≥ 32`, return −1. | **Confirmed** |
| **No track may already be playing** | Reads `g_current_track` (0x8008A350); if ≠ −1, return −1. The caller must call the stop function (`0x800358C8`) first. | **Confirmed** |
| **track must be ≥ 0 for correct file indexing** | The negative-track path (`bgez` not taken) computes `file_index = 0` for track ∈ {−1…−7}, which would silently play the wrong file. For track ≤ −8, `file_index` goes negative and the pointer arithmetic at `0x8008A338 + file_index*4` produces an out-of-bounds address → **crash or data corruption**. | **Confirmed** (the code path exists); **Guess** (that the game never actually passes negative values) |
| **`g_xa_file_positions` must be initialised** | The code dereferences `0x8008A338 + file_index*4` without a null/validity check. If the startup function (`0x8003564C`) hasn't run, the CdlLOC values are garbage and ReadS will fail or seek to a random disc position. | **Confirmed** (no guard in the code) |
| **The CD must be present and spinning** | ReadS is retried indefinitely (`beqz v0, loop`). If the disc is absent or the drive is faulty, this becomes an **infinite loop** (the CPU hangs). | **Confirmed** (the retry loop has no timeout) |
| **XA file 1 must exist on the disc** | The filter is hardcoded to file = 1. If the disc's XA file numbering is different, the XA decoder will have nothing to play. | **Guess** (the file number is a constant in the code; whether it matches the disc layout is a disc-content question) |