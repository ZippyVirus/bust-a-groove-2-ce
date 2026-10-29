# Function at 0x80035760 – XA Audio Track Start

## 1. C Pseudocode

```c
/*
 * Globals (addresses resolved from the disassembly):
 *   0x8008A338  CdlLOC  track_table[]      // array of 4-byte CdlLOC entries
 *   0x8008A348  short   audio_flag_bit0    // bit-0 of the "flags" argument
 *   0x8008A34C  int     audio_pos_lo       // packed M/S/F position (low copy)
 *   0x8008A350  short   current_track      // -1 (0xFFFF) = no track playing
 *   0x8008A354  int     audio_reserved     // cleared to 0 before position store
 *   0x8008A358  int     audio_pos_hi       // packed M/S/F position (high copy)
 *   0x8008A35D  u8      current_channel    // XA channel (track & 7)
 */

int start_xa_track(int track_channel, int flags)
{
    /* ---- guard: track index must be < 32 ---- */
    if (track_channel >= 0x20)          /* slti v0,s1,0x20 / beqz */
        return -1;

    /* ---- guard: no track may already be active ---- */
    if (current_track != -1)           /* lh a0, 0x8008A350 / beq a0,-1 */
        return -1;

    /* ---- 1. Mute CD audio ---- */
    CdControl(0x0B, NULL, NULL);       // Cdl Mute

    /* ---- 2. Set XA filter (file 1, channel = track & 7) ---- */
    CdlFILTER filter;
    filter.file     = 1;
    filter.channel  = (unsigned char)(track_channel & 7);
    filter.pad0     = 0;
    filter.pad1     = 0;
    CdControlB(0x0D, &filter, NULL);   // Cdl Setfilter
    current_channel = (unsigned char)(track_channel & 7);   // 0x8008A35D

    /* ---- 3. Set CD mode: double-speed + XA-ADPCM + XA filter ---- */
    unsigned char mode = 0xC8;
    CdControlB(0x0E, &mode, NULL);     // Cdl Setmode

    /* ---- 4. Read the LSN for this track (retry until success) ---- */
    int idx = track_channel / 8;        // signed div-by-8 (bgez/addiu/sra idiom)
    CdlLOC *loc = &track_table[idx];    // 0x8008A338 + idx*4
    while (CdControlB(0x1B, loc, NULL) == 0)   // Cdl ReadS – retry loop
        ;

    /* ---- 5. Demute ---- */
    CdControl(0x0C, NULL, NULL);       // Cdl Demute

    /* ---- 6. Record state in globals ---- */
    current_track = track_channel;      // sh  → 0x8008A350
    audio_flag_bit0 = flags & 1;       // sh  → 0x8008A348

    int msf = (loc->minute << 16) | (loc->second << 8) | loc->sector;
    audio_reserved = 0;                // sw zero → 0x8008A354
    audio_pos_lo   = msf;              // sw  → 0x8008A34C
    audio_pos_hi   = msf;              // sw  → 0x8008A358

    return 0;
}
```

> **Note on the double store to 0x8008A358.** The code first writes the 16-bit value `(second<<8)|sector` at 0x80035874, then immediately overwrites it with the full 24-bit `(minute<<16)|(second<<8)|sector` at 0x80035898. The C above shows only the final (effective) value. **Confirmed** – both `sw` instructions target the same resolved address `0x8008A358`.

---

## 2. Globals Touched

| Address | Size | Name (guessed) | Probable meaning |
|---|---|---|---|
| `0x8008A338` | 4 × N | `track_table[]` | Array of `CdlLOC` (M/S/F/track) entries, one per XA track group. Indexed by `track_channel / 8`. **Guess** (purpose inferred from use as `CdlLOC*` in ReadS). |
| `0x8008A348` | 2 | `audio_flag_bit0` | Bit 0 of the `flags` argument, stored for later use by the audio-update code. **Guess** (only bit 0 is extracted and stored). |
| `0x8008A34C` | 4 | `audio_pos_lo` | Packed 24-bit M/S/F position (low copy). **Guess** (duplicated at 0x8008A358). |
| `0x8008A350` | 2 | `current_track` | Currently active track/channel number; `0xFFFF` (−1) means "none". Read as guard, written on success. **Confirmed** (read as `lh`, compared to −1, written with `sh`). |
| `0x8008A354` | 4 | `audio_reserved` | Cleared to zero just before the position store. **Guess** (possibly padding or a status word the rest of the audio code reads). |
| `0x8008A358` | 4 | `audio_pos_hi` | Packed 24-bit M/S/F position (high copy). **Guess** (same value as 0x8008A34C). |
| `0x8008A35D` | 1 | `current_channel` | XA channel number (`track_channel & 7`). **Guess** (stored in the same `Setfilter` path). |

All addresses are **Confirmed** (resolved by the script in the input). The *names* and *interpretations* are **Guess**.

---

## 3. SDK Calls and Command Codes

### SDK functions

| Address | Name (Guess) | Evidence |
|---|---|---|
| `0x80043F5C` | `CdControl` (non-blocking) | Called for Mute/Demute with `a2 = NULL`; no retry loop. **Guess** (consistent with PsyQ `CdControl` signature). |
| `0x800441CC` | `CdControlB` (blocking) | Used for Setfilter, Setmode, and ReadS; ReadS is wrapped in a `beqz` retry loop, which is the standard pattern for a blocking call that can return 0 on failure. **Guess**. |

### Command codes (all **Confirmed** from the Cdl table in the reference)

| Code | Cdl name | Where used | Meaning |
|---|---|---|---|
| `0x0B` | **Mute** | 0x800357B0 | Silence CD-DA / XA audio output. |
| `0x0C` | **Demute** | 0x80035838 | Re-enable audio output after the track is positioned. |
| `0x0D` | **Setfilter** | 0x800357C0 | Select the XA file (1) and channel (`track & 7`) to decode. |
| `0x0E` | **Setmode** | 0x800357E8 | Set the CD read mode. |
| `0x1B` | **ReadS** | 0x8003581C | "Read sector without retry" – used for streaming / XA. Returns the `CdlLOC` for the requested track. |

### Value `0xC8` (Setmode) – **Confirmed** from the bit table

| Bit | Hex | Meaning |
|---|---|---|
| 7 | `0x80` | Double-speed read |
| 6 | `0x40` | XA-ADPCM real-time audio |
| 3 | `0x08` | XA filter on (only play the file/channel set by Setfilter) |

So `0xC8 = 0x80 | 0x40 | 0x08`: **double-speed XA-ADPCM playback with the XA filter enabled**. No CD-DA, no auto-pause, no interrupt reporting.

---

## 4. Plain-English Summary

**What it does (Guess, supported by Confirmed code):**
This function starts playback of one XA-ADPCM audio track from the CD. It:

1. **Validates** the track/channel number (must be 0–31) and that no track is already active (`current_track == -1`).
2. **Mutes** the CD audio.
3. **Configures the XA filter** to select file 1 and the channel encoded in the low 3 bits of the track number.
4. **Sets the CD mode** to double-speed XA-ADPCM with the filter on.
5. **Reads the LSN** (logical sector number) for the track from a pre-populated `CdlLOC` table, retrying until the drive reports success.
6. **Demutes** the audio (the drive is now positioned and the SPU will receive XA data).
7. **Records** the track number, channel, a flag bit, and the packed M/S/F position in a block of globals (0x8008A348–0x8008A35D) so the per-frame audio-update code can track progress.

**Arguments (Guess):**
- `a0` / `track_channel` (0–31): encodes both the XA track group (`a0 / 8`, indexes into the `CdlLOC` table) and the channel within that group (`a0 % 8`, the SPU channel).
- `a1` / `flags`: bit 0 is stored for later use (possibly "loop" or "seamless" flag). **Guess**.

**Return value (Confirmed):**
- `0` on success (v0 is set to zero at 0x80035880 and never modified before `jr ra`).
- `-1` (0xFFFFFFFF) on either guard failure (track number out of range, or a track already active).

---

## 5. The `bgez / addiu 7 / sra 3` Idiom (0x80035810–0x80035820)

```
80035810  bgez    s1, 0x8003581c      ; if s1 >= 0, skip the +7
80035814  move    v0, s1              ; [delay slot] v0 = s1
80035818  addiu   v0, s1, 7           ; v0 = s1 + 7  (only for s1 < 0)
8003581C  addiu   a0, zero, 0x1b      ; [delay slot of bgez] a0 = 0x1B
80035820  sra     v0, v0, 3           ; v0 = v0 >> 3  (arithmetic)
```

This is the **standard MIPS compiler pattern for signed integer division by a power of two that rounds toward zero** (i.e., C semantics for `x / 8`).

* **s1 ≥ 0:** `bgez` is taken; `v0 = s1`; `sra v0, v0, 3` gives `s1 / 8`. No correction needed.
* **s1 < 0:** `bgez` is not taken; `v0 = s1 + 7`; `sra v0, v0, 3` gives `(s1 + 7) / 8`. The `+7` (= `2³ − 1`) correction shifts the bias so that the arithmetic right-shift rounds toward zero instead of toward −∞.

**Examples (Confirmed arithmetic):**

| s1 | Path | v0 before sra | sra result | s1/8 (C) |
|---|---|---|---|---|
| 0 | bgez taken | 0 | 0 | 0 |
| 7 | bgez taken | 7 | 0 | 0 |
| 8 | bgez taken | 8 | 1 | 1 |
| −1 | bgez not taken | 6 | 0 | 0 |
| −8 | bgez not taken | −1 | −1 | −1 |
| −9 | bgez not taken | −2 | −1 | −1 |

A compiler emits this because the R3000 has no signed divide-by-constant instruction; `sra` is an arithmetic (sign-extending) shift that rounds toward −∞, so the `+ (2ⁿ−1)` correction is needed to match C's round-toward-zero semantics. **Confirmed** (the instruction sequence is the well-known MIPS idiom; the R3000 does have `div`/`divu` but compilers still use shifts for power-of-two divisors).

---

## 6. Input Limitations

| Limitation | Evidence | Verdict |
|---|---|---|
| `track_channel` must be **0 – 31** (inclusive). | `slti v0, s1, 0x20` → if ≥ 0x20, return −1. | **Confirmed** |
| `current_track` (0x8008A350) must be **0xFFFF (−1)** before the call. | `lh a0, 0x8008A350` / `beq a0, -1` → otherwise return −1. | **Confirmed** |
| `track_channel / 8` must be a **valid index** into the `CdlLOC` table at 0x8008A338. The table must have at least 4 entries (indices 0–3) for the full 0–31 range. | `sll s0, v0, 2` / `addu a1, s0, s2` → pointer arithmetic; no bounds check beyond the 0–31 gate. | **Confirmed** (no further check); **Guess** (table size is not visible in this function). |
| The `CdlLOC` entries must be **pre-populated** with valid M/S/F positions before this function is called. | The function only *reads* the table (via ReadS and the byte extraction); it never writes to it. | **Confirmed** (no store to 0x8008A338+range). |
| `flags` (second argument) is only used as `flags & 1`; all other bits are **ignored**. | `andi s3, s0, 1` is the only use of `s0`. | **Confirmed** |
| The function is **not re-entrant / not thread-safe**: it mutates shared globals (0x8008A348–0x8008A35D) without any locking. | No lock/flag beyond the `current_track == −1` check. | **Confirmed** (no lock code); **Guess** (PS1 is single-threaded, so this is by design). |