# Reverse Engineering: XA Audio Track Player (0x80035760)

## 1. C Pseudocode

```c
/*
 * XA_PlayTrack(int track_id, int flags)
 *
 * Starts XA-ADPCM audio playback for the given track/channel.
 * track_id : 0–31.  track_id / 8 = track number (0–3),
 *               track_id & 7 = XA channel within that track (0–7).
 * flags    : bit 0 is stored as a per-track state flag.
 * Returns  0 on success, -1 on failure.
 */

int XA_PlayTrack(int track_id, int flags)
{
    /* ---- early-exit guards ---- */
    if (track_id >= 32)                        /* Confirmed: slti v0,s1,0x20 */
        return -1;

    if (*(short *)0x8008A350 != -1)           /* Confirmed: lh + beq -1 */
        return -1;                             /* a track is already active */

    /* ---- mute CD-DA so the XA stream is clean ---- */
    CdControlB(0x0B, 0, 0);                   /* Mute */

    /* ---- set the XA filter (file = 1, channel = track_id & 7) ---- */
    unsigned char filter[4];
    filter[0] = 1;                            /* file number */
    filter[1] = (unsigned char)(track_id & 7);/* channel */
    /* store channel into global state (delay slot of the jal) */
    *(unsigned char *)0x8008A35D = filter[1]; /* Confirmed: sb in delay slot */
    CdControlB(0x0D, filter, 0);              /* Setfilter */

    /* ---- set CD mode for XA-ADPCM @ 2× speed with filter ---- */
    unsigned char mode = 0xC8;                /* 0x80|0x40|0x08 */
    *(unsigned char *)(sp + 0x18) = mode;     /* delay-slot store */
    CdControlB(0x0E, &mode, 0);               /* Setmode */

    /* ---- compute the table index (signed div by 8) ---- */
    int index;
    if (track_id >= 0)
        index = track_id >> 3;
    else
        index = (track_id + 7) >> 3;          /* Confirmed: bgez/addiu/sra */

    unsigned char *entry = (unsigned char *)(0x8008A338 + (unsigned)index * 4);

    /* ---- start the XA read (retry until the drive accepts it) ---- */
    while (CdControlB(0x1B, entry, 0) == 0)   /* ReadS – retry loop */
        ; /* same arguments every iteration */

    /* ---- demute so the XA audio is audible ---- */
    CdControlB(0x0C, 0, 0);                   /* Demute */

    /* ---- record the active track / flag / position ---- */
    *(short *)0x8008A350 = (short)track_id;   /* active track ID */
    *(short *)0x8008A348 = (short)(flags & 1);/* per-track flag   */

    /* build 24-bit LBA from three table bytes */
    unsigned int lba = (unsigned)entry[0] << 16
                     | (unsigned)entry[1] << 8
                     |  (unsigned)entry[2];

    *(unsigned int *)0x8008A354 = 0;          /* reset counter/flag */
    *(unsigned int *)0x8008A358 = lba;        /* current disc pos   */
    *(unsigned int *)0x8008A34C = lba;        /* duplicate / mirror */

    return 0;                                 /* Confirmed: v0=zero before epilogue */
}
```

> **Note on store order.** The compiler emits a *temporary* 16-bit store to `0x8008A358` (bytes 1–2 only) at 0x80035874, then overwrites it with the full 24-bit value at 0x80035898. The C above collapses this into the single final store, which is what the hardware ultimately sees.

---

## 2. Global Variables Touched

| Address | Size | What the code does | Probable meaning |
|---|---|---|---|
| `0x8008A350` | 2 B (sh) | Read at entry (must be −1); written with `track_id` after success | **Active XA track ID** (0–31, or −1 = none playing). *Confirmed* read/write; *Guess* semantics. |
| `0x8008A348` | 2 B (sh) | Written with `flags & 1` | **Per-track state flag** (e.g. "loop" or "mute-after" bit). *Confirmed* write; *Guess* meaning. |
| `0x8008A35D` | 1 B (sb) | Written with `track_id & 7` | **Active XA channel** within the current track. *Confirmed* write; *Guess* semantics. |
| `0x8008A358` | 4 B (sw) | Written twice (16-bit temp, then 24-bit LBA) | **Current disc position (LBA)** for the XA stream. *Confirmed* write; *Guess* that it is LBA. |
| `0x8008A354` | 4 B (sw) | Written with 0 | **XA playback counter or interrupt flag**, reset before each new track. *Confirmed* write; *Guess* meaning. |
| `0x8008A34C` | 4 B (sw) | Written with the same 24-bit LBA | **Mirror / backup of the disc position**, possibly read by the SPU interrupt handler. *Confirmed* write; *Guess* purpose. |
| `0x8008A338` | 4 B × N (lbu) | Read as a table of 4-byte entries, indexed by `track_id / 8` | **XA track location table** – one 4-byte entry per track (0–3), holding the disc LBA (bytes 0–2) and a pad byte (byte 3). *Confirmed* read pattern; *Guess* that byte 3 is unused. |

---

## 3. SDK Functions and Command Codes

### The two call targets

| Address | Likely SDK name | Evidence |
|---|---|---|
| `0x80043F5C` | **CdControlB** (blocking) | Called for Mute (0x0B) and Demute (0x0C) – simple state changes that must complete before the next step. *Guess* (name); *Confirmed* (addresses). |
| `0x800441CC` | **CdControlB** (blocking) | Called for Setfilter, Setmode, and ReadS – commands with parameter buffers. The ReadS call is in a retry loop testing the return value, consistent with CdControlB returning 1/0. *Guess* (name); *Confirmed* (addresses). |

> Both may in fact be the same underlying routine with different wrappers; the two addresses simply differ in the PsyQ library layout.

### Command codes (all *Confirmed* as Cdl numbers from the SDK table)

| Code | Name | Where used | Meaning |
|---|---|---|---|
| `0x0B` | **Mute** | 0x800357B0 | Silences CD-DA audio so it doesn't interfere with the XA stream. |
| `0x0D` | **Setfilter** | 0x800357C0 | Selects the XA file (=1) and channel (=track_id & 7) that the XA decoder will play. |
| `0x0E` | **Setmode** | 0x800357F8 | Configures the CD-ROM controller for XA-ADPCM real-time playback. |
| `0x1B` | **ReadS** | 0x8003581C | "Read without retry" – starts a single-sector (or multi-sector) XA read at the LBA in the table. |
| `0x0C` | **Demute** | 0x80035838 | Re-enables audio output after the XA read has been accepted. |

### Value 0xC8 (Setmode parameter)

```
0xC8 = 0b1100_1000
     = 0x80  Double speed
     + 0x40  XA-ADPCM real-time audio playback
     + 0x08  XA filter ON (only the file/channel set by Setfilter is decoded)
```

*Confirmed* (bit decomposition from the SDK table). This is the standard mode for playing game music XA tracks at 2× CD speed.

---

## 4. Plain-English Summary

**What it does.** This function starts (or "arms") playback of one XA-ADPCM music track from the CD. It mutes the CD-DA channel, tells the XA decoder which channel to listen to, configures the drive for double-speed XA streaming, issues the actual read command (retrying until the drive accepts it), unmutes, and records the track ID, channel, and disc position in a small block of global state that the SPU interrupt handler presumably polls every frame.

**Arguments.**
- `track_id` (a0, s1): 0–31. The upper 2 bits (`track_id / 8`) select one of up to four tracks in the location table; the lower 3 bits (`track_id & 7`) select the XA sub-channel. *Confirmed* (code); *Guess* (that "track" = "music cue").
- `flags` (a1, s0): Only bit 0 is used. It is stored in `0x8008A348`. *Confirmed* (code); *Guess* (purpose – likely a "loop" or "play-once" flag read by the SPU IRQ handler).

**Return value.** `0` on success, `−1` on failure (invalid track ID, or a track is already active). *Confirmed* (traced v0 to `jr ra` on every path).

---

## 5. The bgez / addiu 7 / sra 3 Idiom (0x80035810–0x80035820)

```asm
bgez  s1, 0x8003581c      ; if s1 >= 0, skip the correction
move  v0, s1              ; delay slot: v0 = s1
addiu v0, s1, 7           ; (only if s1 < 0) v0 = s1 + 7
...
sra   v0, v0, 3           ; v0 = v0 >> 3  (arithmetic shift = signed ÷ 8)
```

**What it computes.** `track_id / 8` with truncation toward zero (C integer-division semantics).

**Why the compiler emits it.** The R3000 has no signed-division-by-constant instruction. For a power-of-two divisor the compiler uses an arithmetic right shift, but `sra` rounds *toward −∞*, while C requires rounding *toward zero*. For negative operands the difference is 1, so the compiler adds `2ⁿ − 1` (= 7) before the shift to compensate:

| s1 | s1+7 | (s1+7)>>3 | s1>>3 | C result |
|----|------|-----------|-------|----------|
| −1 | 6 | 0 | −1 | 0 ✓ |
| −7 | 0 | 0 | −1 | 0 ✓ |
| −8 | −1 | −1 | −1 | −1 ✓ |
| −9 | −2 | −1 | −2 | −1 ✓ |

The `bgez` lets the compiler skip the `+7` when the value is already non-negative (the common case, since track IDs are 0–31). *Confirmed* (instruction semantics); *Confirmed* (this is the standard GCC/PSX-SDK idiom for signed division by a power of two).

In practice `track_id` is always 0–31 (the `slti` guard at the top rejects ≥ 32, and the game presumably never passes a negative value), so the negative path is dead code that the compiler still emits because it cannot prove `s1 ≥ 0` at that point. *Guess* (that the game never passes a negative ID).

---

## 6. Input Limitations

| Constraint | Where | Effect |
|---|---|---|
| `track_id < 32` | `slti v0, s1, 0x20` at 0x80035774 | Values ≥ 32 (or negative, since `slti` is signed) cause an immediate return of −1. In practice only 0–31 are valid. *Confirmed* |
| `*(short*)0x8008A350 == −1` | `lh` + `beq` at 0x80035798–0x800357A0 | If a track is already "active" (the global is not −1), the function refuses to start another one. You must stop the current track first (presumably by writing −1 back to `0x8008A350` via a "stop" function). *Confirmed* (code); *Guess* (that a separate stop function exists). |
| `track_id / 8` must index the table | `sll s0, v0, 2` + `addu a1, s0, s2` | The table at `0x8008A338` must have at least `track_id/8 + 1` entries. With track_id ≤ 31, the maximum index is 3, so the table needs ≥ 4 entries (16 bytes). If the table is shorter, the ReadS call will read a garbage LBA and the drive will reject it (the retry loop will spin forever). *Confirmed* (code); *Guess* (table size). |
| `flags` is masked to bit 0 | `andi s3, s0, 1` | Only bit 0 of the second argument is meaningful; all other bits are ignored. *Confirmed* |
| No explicit upper bound on `flags` | — | The function does not validate `flags` beyond the `& 1` mask. *Confirmed* |
| The retry loop is unbounded | `beqz v0, 0x80035810` | If the CD drive never accepts the ReadS (e.g. disc not in the tray, LBA out of range), the loop spins forever. There is no timeout or iteration limit. *Confirmed* (code); *Guess* (that the game relies on the disc being present). |