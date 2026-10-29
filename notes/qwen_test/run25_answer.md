# Reverse Engineering: `0x80035760` – XA Audio Track Start

## 1. C Pseudocode

```c
/*
 * Start XA-ADPCM audio playback from a track-table entry.
 *
 *   track_channel  – encodes both the table index (>>3) and the XA channel (&7).
 *                    Valid range 0..31 (4 tracks × 8 channels).
 *   flag           – bit 0 is latched into a global status word.
 *
 * Returns 0 on success, -1 if the preconditions are not met.
 */
int start_xa_track(int track_channel, int flag)
{
    /* ---- precondition checks (early-out, return -1) ---- */
    if (track_channel >= 0x20)                          /* Confirmed: slti s1,0x20 */
        return -1;

    if (*(volatile short *)0x8008A350 != (short)-1)     /* Confirmed: lh + beq */
        return -1;                                       /* "already playing" guard */

    /* ---- mute CD-DA so the old audio stops immediately ---- */
    CdControl(0x0B, NULL, NULL);                         /* Mute              */

    /* ---- select the XA file / channel we want to hear ---- */
    unsigned char xa_file     = 1;                        /* Confirmed: sb v0(=1) */
    unsigned char xa_channel  = (unsigned char)(track_channel & 7);
    CdControlB(0x0D, &xa_file, NULL);                     /* Setfilter         */
    *(volatile unsigned char *)0x8008A35D = xa_channel;  /* stash channel     */

    /* ---- enable double-speed + XA-ADPCM + XA filter ---- */
    unsigned char mode = 0xC8;                            /* 80|40|08          */
    CdControlB(0x0E, &mode, NULL);                        /* Setmode           */

    /* ---- remember flag bit 0 ---- */
    int flag_bit = flag & 1;                              /* Confirmed: andi s3,s0,1 */

    /* ---- compute table index = track_channel / 8 (trunc toward zero) ---- */
    int idx;
    if (track_channel >= 0)
        idx = track_channel >> 3;
    else
        idx = (track_channel + 7) >> 3;                   /* Confirmed: bgez/addiu/sra */

    CdlLOC *loc = (CdlLOC *)0x8008A338 + idx;            /* 4-byte entries   */

    /* ---- issue ReadS (read-without-retry) and spin until it succeeds ---- */
    while (CdControlB(0x1B, loc, NULL) == 0)             /* Confirmed: beqz loop */
        ;                                                /* (busy-wait)        */

    /* ---- unmute so the new XA stream is audible ---- */
    CdControl(0x0C, NULL, NULL);                         /* Demute            */

    /* ---- update global state ---- */
    *(volatile short *)0x8008A350 = (short)track_channel;
    *(volatile short *)0x8008A348 = (short)flag_bit;
    *(volatile int   *)0x8008A354 = 0;

    /* ---- pack CdlLOC (minute|second|sector) into one 24-bit word ---- */
    unsigned int packed =
        (unsigned)loc->minute                            /* byte 0 */
      | ((unsigned)loc->second << 8)                     /* byte 1 */
      | ((unsigned)loc->sector << 16);                   /* byte 2 */

    *(volatile int *)0x8008A358 = packed;
    *(volatile int *)0x8008A34C = packed;

    return 0;                                            /* Confirmed: v0=0 at 0x80035880, never overwritten */
}
```

## 2. Globals Touched

| Address | Width | Role (Guess) |
|---|---|---|
| `0x8008A338` | 4 × N bytes | **Track table** – array of `CdlLOC` entries; entry *i* is the disc position of XA track *i*. (Confirmed: used as base for `lw`/`lbu` with index × 4) |
| `0x8008A348` | 2 bytes | **Flag bit** – stores `flag & 1`; probably a "loop" or "interrupt" enable for the SPU mixer. (Guess) |
| `0x8008A34C` | 4 bytes | **Packed position (copy 1)** – `minute \| second<<8 \| sector<<16`; likely read by the audio-mixing code to know where in the track we are. (Guess) |
| `0x8008A350` | 2 bytes | **"Currently playing" sentinel** – `-1` means idle; set to `track_channel` once playback starts. Acts as a re-entrancy guard. (Confirmed: checked for −1 on entry, written on success) |
| `0x8008A354` | 4 bytes | **Status / counter** – cleared to 0 before the packed position is latched. Possibly a "ready" flag or a sector counter reset. (Guess) |
| `0x8008A358` | 4 bytes | **Packed position (copy 2)** – same 24-bit value as `0x8008A34C`; the second copy may be for the GTE or a different consumer. (Guess) |
| `0x8008A35D` | 1 byte | **XA channel number** – `track_channel & 7`; used by the SPU or a mixer to select which of the 8 XA channels to route. (Confirmed: `sb v1` with `v1 = s1 & 7`) |

## 3. SDK Functions and Command Codes

| Call site | Function (Confirmed) | Command | Meaning (Confirmed – SDK table) |
|---|---|---|---|
| `0x80043F5C` | **`CdControl`** (non-blocking) | `0x0B` | **Mute** – silence CD-DA audio |
| `0x800441CC` | **`CdControlB`** (blocking / wait-for-completion) | `0x0D` | **Setfilter** – select XA file & channel to pass through |
| `0x800441CC` | **`CdControlB`** | `0x0E` | **Setmode** – set CD drive mode bits |
| `0x800441CC` | **`CdControlB`** | `0x1B` | **ReadS** – read a sector without automatic retry (used for streaming / XA) |
| `0x80043F5C` | **`CdControl`** | `0x0C` | **Demute** – re-enable CD-DA audio |

### Value `0xC8` (Setmode)

| Bit | Value | Meaning |
|---|---|---|
| 7 | `0x80` | Double speed (2×) |
| 6 | `0x40` | XA-ADPCM real-time audio playback |
| 3 | `0x08` | XA filter on (only the file/channel set by Setfilter is played) |

All three together tell the CD-ROM controller: "read at 2×, decode XA-ADPCM in real time, and pass only the selected channel to the SPU." *(Confirmed – bit definitions from the SDK reference.)*

## 4. Plain-English Summary

The function **starts playback of one XA-ADPCM audio track** from a small lookup table in RAM.

* **`track_channel` (a0):** packs two pieces of information into one small integer (0–31). The upper bits (`>> 3`, giving 0–3) select *which track* (i.e., which `CdlLOC` entry in the table at `0x8008A338`). The lower three bits (`& 7`, giving 0–7) select *which XA channel* of that track to route to the SPU.

* **`flag` (a1):** only bit 0 is meaningful; it is latched into a global byte and presumably controls a secondary behaviour of the audio mixer (looping, interrupt, etc.). *(Guess on exact semantics.)*

* **Return value:** `0` on success, `-1` if the track index is out of range (≥ 32) or if another track is already playing (the sentinel at `0x8008A350` is not −1). *(Confirmed.)*

The sequence of hardware operations is:

1. Mute the old audio.
2. Point the XA filter at the desired file/channel.
3. Switch the CD drive to 2× + XA-ADPCM + filtered mode.
4. Issue a `ReadS` for the track's start position (spinning in a tight loop until the drive acknowledges).
5. Unmute so the new XA stream is audible.
6. Record the track number, flag, and packed disc position in the global state block so the rest of the game (mixer, interrupt handler) can track what is playing.

## 5. The `bgez / addiu 7 / sra 3` Idiom (0x80035810–0x80035820)

```asm
80035810  bgez    s1, 0x8003581c      # if s1 >= 0, skip the correction
80035814  move    v0, s1             # delay slot: v0 = s1
80035818  addiu   v0, s1, 7          # v0 = s1 + 7   (executed only when s1 < 0)
80035820  sra     v0, v0, 3          # v0 = v0 >> 3  (arithmetic)
```

This is the **standard MIPS compiler pattern for signed division by 2³ = 8 with truncation toward zero**.

* For **non-negative** `s1`, the `bgez` is taken and `v0 = s1` (from the delay slot). The arithmetic right-shift by 3 then gives `⌊s1/8⌋`, which equals `s1/8` for non-negative values.

* For **negative** `s1`, the `bgez` is *not* taken, so `v0 = s1 + 7` is computed. Adding `2³ − 1 = 7` before the arithmetic right-shift compensates for the fact that `sra` rounds toward −∞. The result is `⌈s1/8⌉`, which for negative operands equals truncation toward zero.

| s1 | path | v0 after addiu | v0 after sra | true s1/8 |
|---|---|---|---|---|
| 5 | bgez taken | 5 | 0 | 0 |
| −1 | bgez not taken | 6 | 0 | 0 |
| −8 | bgez not taken | −1 | −1 | −1 |
| −9 | bgez not taken | −2 | −1 | −1 |

The compiler emits this because the R3000 has no integer-division instruction; dividing by a power of two is done with a conditional add + arithmetic shift. *(Confirmed – this is the well-known GCC/PSY-Q code-generation pattern.)*

## 6. Input Restrictions

| Restriction | Source | Consequence |
|---|---|---|
| `track_channel` must be **< 0x20** (32) | `slti v0, s1, 0x20` + `beqz` → early return −1 | Values ≥ 32 are rejected. *(Confirmed)* |
| `track_channel` must be **≥ 0** in practice | No explicit check; negative values pass the `< 0x20` test (signed compare) and produce a **negative index**, causing the `ReadS` call to use an address **below** `0x8008A338` (e.g., `0x8008A334` for index −1). This is an **out-of-bounds read**. | Negative inputs are **not guarded** and will corrupt or crash. *(Confirmed by code; the bug is an inference.)* |
| `*(short*)0x8008A350` must be **−1** | `lh` + `beq a0, v1(=−1)` → early return −1 | Calling the function twice without resetting the sentinel will fail. The game must set it back to −1 (presumably in an "end of track" interrupt handler) before starting a new track. *(Confirmed by code; the reset mechanism is a Guess.)* |
| `flag` – only bit 0 is used | `andi s3, s0, 1` | Upper bits are silently ignored. *(Confirmed)* |
| The retry loop at `0x80035810` is **unbounded** | `beqz v0, 0x80035810` with no counter | If the CD drive never acknowledges `ReadS` (e.g., no disc), the CPU spins forever. *(Confirmed by code; the "no disc" scenario is a Guess.)* |