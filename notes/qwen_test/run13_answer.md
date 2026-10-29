# Corrected Reverse Engineering: XA Audio Channel Initialiser (0x80035760)

## 1. C Pseudocode

```c
/*
 * XA_Audio_InitChannel
 *
 * arg0 (a0) : channel_id  – 0..31, selects one of 32 XA stream slots
 * arg1 (a1) : flags       – bit 0 saved as a per-channel flag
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

    g_xa_active_channel = filter[1];             /* sb → 0x8008A35D (delay slot) */

    CdControlF(0x0D, filter, NULL);              /* Setfilter */

    /* ---- Setmode: 0xC8 = double-speed | XA-ADPCM real-time | XA filter on ---- */
    unsigned char mode = 0xC8;
    CdControlF(0x0E, &mode, NULL);               /* Setmode (byte written in delay slot) */

    /* ---- read one XA sector (infinite retry until accepted) ---- */
    int byte_off = (channel_id / 8) * 4;         /* signed-div-by-8 idiom, ×4 */
    unsigned char *buf = (unsigned char *)g_xa_sector_buf + byte_off;

    while (CdControlF(0x1B, buf, NULL) == 0)     /* ReadS – no iteration limit */
        ;

    /* ---- demute ---- */
    CdControl(0x0C, NULL, NULL);                 /* Demute */

    /* ---- commit state ---- */
    g_xa_channel_state = (short)channel_id;      /* sh → 0x8008A350 */
    g_xa_flag          = (short)(flags & 1);     /* sh → 0x8008A348 */

    /* ---- extract XA sub-header (bytes 0-2 of the sector) ---- */
    unsigned int sample_count = (unsigned short)(buf[1] | (buf[2] << 8));
    unsigned int full_value   = sample_count | ((unsigned int)buf[0] << 16);

    g_xa_header_copy = sample_count;   /* sw → 0x8008A358  [fixed] first (dead) store */
    g_xa_status      = 0;              /* sw → 0x8008A354 */
    g_xa_header_copy = full_value;     /* sw → 0x8008A358  [fixed] second (final) store */
    g_xa_header      = full_value;     /* sw → 0x8008A34C */

    return 0;
}
```

## 2. Globals Touched (stores in execution order)

| # | Address | Width | Name | Value stored | Note |
|---|---|---|---|---|---|
| 1 | `0x8008A35D` | 1 B | `g_xa_active_channel` | `channel_id & 7` | **Confirmed** – `sb v1` in delay slot of Setfilter call |
| 2 | `0x8008A350` | 2 B | `g_xa_channel_state` | `channel_id` | **Confirmed** – `sh s1`; −1 means "ready to init" |
| 3 | `0x8008A348` | 2 B | `g_xa_flag` | `flags & 1` | **Confirmed** – `sh s3`; **Guess** on purpose (loop/repeat?) |
| 4 | `0x8008A358` | 4 B | `g_xa_header_copy` | `buf[2] \| buf[1]<<8` | **Confirmed** – first `sw a1`; immediately overwritten by row 6 |
| 5 | `0x8008A354` | 4 B | `g_xa_status` | `0` | **Confirmed** – `sw zero`; **Guess** on purpose (ISR counter?) |
| 6 | `0x8008A358` | 4 B | `g_xa_header_copy` | `buf[2]\|buf[1]<<8\|buf[0]<<16` | **Confirmed** – second `sw a0`; final value |
| 7 | `0x8008A34C` | 4 B | `g_xa_header` | same 24-bit value | **Confirmed** – `sw a0` |

Stack-local (not global): `filter[2]` at `sp+0x10`, `mode` byte at `sp+0x18`.

## 3. SDK Functions and Command Codes

| Address | Function | Evidence |
|---|---|---|
| `0x80043F5C` | **CdControl** (blocking) | **Guess** on exact name (CdControl vs CdControlB – both block). Called for Mute/Demute. |
| `0x800441CC` | **CdControlF** (non-blocking) | **Guess** on exact name. Called for Setfilter, Setmode, ReadS; ReadS sits in a retry loop. |

| Code | Name | Meaning here |
|---|---|---|
| `0x0B` | **Mute** | Silence CD-DA before re-programming the filter. |
| `0x0C` | **Demute** | Restore audio after filter/mode are set. |
| `0x0D` | **Setfilter** | Select file 1, XA channel `channel_id & 7`. |
| `0x0E` | **Setmode** | Set operating mode to `0xC8`. |
| `0x1B` | **ReadS** | Streaming sector read (no drive-level retry). |

**`0xC8`** bit-by-bit:

| Bit | Hex | Set? | Meaning |
|---|---|---|---|
| 7 | `0x80` | **1** | Double-speed read |
| 6 | `0x40` | **1** | XA-ADPCM real-time audio playback |
| 5 | `0x20` | 0 | (whole 2340-byte sectors – not set) |
| 4 | `0x10` | 0 | – |
| 3 | `0x08` | **1** | XA filter on (only the Setfilter file/channel is delivered) |
| 2 | `0x04` | 0 | – |
| 1 | `0x02` | 0 | – |
| 0 | `0x01` | 0 | – |

`0xC8 = 0x80 | 0x40 | 0x08`. **Confirmed** by the bit table.

## 4. Plain-English Summary

The function initialises one of 32 XA audio stream slots for real-time CD-DA/ADPCM playback.

* **`channel_id` (0–31):** Low 3 bits select the physical XA channel (0-7) on the disc; the upper bits select one of four 4-byte header buffers at `0x8008A338 + (id/8)*4`. **Guess** on the 32-slot layout – inferred from the `< 32` guard and the `/8` indexing.
* **`flags`:** Only bit 0 is read and stored. **Guess** – probably a "loop this track" flag consumed by a playback ISR.

**Sequence:** guard checks → Mute → Setfilter(file 1, ch) → Setmode(0xC8) → ReadS retry loop → Demute → commit state and XA sub-header → return 0.

## 5. Signed-Divide-by-8 Idiom (0x80035810 – 0x80035820)

```asm
80035810  bgez    s1, 0x8003581c   # if s1 >= 0, skip the +7
80035814  move    v0, s1           # delay slot (always executes)
80035818  addiu   v0, s1, 7        # only reached when s1 < 0
8003581C  addiu   a0, zero, 0x1b   # (a0 = 0x1B, set up for the call)
80035820  sra     v0, v0, 3        # arithmetic shift right 3
```

Computes `s1 / 8` with **rounding toward zero** (C semantics):

* `s1 ≥ 0`: `bgez` taken → `v0 = s1` → `sra` → `s1 >> 3 = s1/8`. ✓
* `s1 < 0`: `bgez` not taken → `v0 = s1 + 7` → `sra` → `(s1+7) >> 3`, which equals truncation toward zero (e.g. −1→0, −8→−1, −9→−1). ✓

**Why the compiler emits it:** The R3000 has `div`/`divu` hardware, but the compiler avoids the multi-cycle divide unit when the divisor is a compile-time power of two. The `bgez / addiu +(2ⁿ−1) / sra` sequence is the standard GCC/PSX idiom for signed division by 2ⁿ matching C's "truncate toward zero" rule. **Confirmed** – the pattern is unambiguous in the instruction stream.

## 6. Input Restrictions

| Restriction | Where | Effect |
|---|---|---|
| `channel_id` must be **0 – 31** | `slti v0, s1, 0x20` at 0x80035774 | Values ≥ 32 → immediate `return −1`. **Confirmed** |
| `channel_id` should be **≥ 0** in practice | signed-div-by-8 at 0x80035810 handles negatives arithmetically, but a negative `channel_id` would index the buffer array at a negative offset from `0x8008A338`, corrupting adjacent globals. No guard exists. **Guess** – the code does not check for this. |
| Only **one slot** may be active at a time | `lh` + `beq −1` at 0x80035798–0x800357A0 | If `g_xa_channel_state ≠ −1`, the function returns −1. There is no "release" path in this function; the caller must reset the state to −1 before re-calling. **Confirmed** (the check) / **Guess** (caller's duty). |
| `flags` – only **bit 0** is read | `andi s3, s0, 1` at 0x80035800 | All other bits are silently ignored. **Confirmed** |
| XA file number is **hard-coded to 1** | `sb v0, 0x10(sp)` with `v0 = 1` at 0x800357CC–0x800357D4 | The caller cannot select a different disc file. **Confirmed** |
| ReadS retry loop has **no iteration limit or timeout** | `beqz v0, 0x80035810` at 0x80035834 | If `CdControlF` perpetually returns 0, the CPU spins forever. **Confirmed** |

## 7. Verification Checklist

### 7a. Stores in execution order (globals only, excluding stack saves)

| Order | PC | Instruction | Address | Width | Value |
|---|---|---|---|---|---|
| 1 | 0x800357D4 | `sb v0, 0x10(sp)` | `sp+0x10` | 1 B | 1 (filter file) |
| 2 | 0x800357DC | `sb v1, 0x11(sp)` | `sp+0x11` | 1 B | `s1 & 7` (filter ch) |
| 3 | 0x800357E4 | `sb v1, -0x5ca3(v0)` | `0x8008A35D` | 1 B | `s1 & 7` |
| 4 | 0x800357FC | `sb v0, 0x18(sp)` | `sp+0x18` | 1 B | `0xC8` (mode) |
| 5 | 0x80035850 | `sh s1, -0x5cb0(s6)` | `0x8008A350` | 2 B | `channel_id` |
| 6 | 0x80035854 | `sh s3, -0x5cb8(v0)` | `0x8008A348` | 2 B | `flags & 1` |
| 7 | 0x80035874 | `sw a1, -0x5ca8(s5)` | `0x8008A358` | 4 B | `buf[2]\|buf[1]<<8` |
| 8 | 0x80035888 | `sw zero, -0x5cac(v1)` | `0x8008A354` | 4 B | `0` |
| 9 | 0x80035898 | `sw a0, -0x5ca8(s5)` | `0x8008A358` | 4 B | `buf[2]\|buf[1]<<8\|buf[0]<<16` |
| 10 | 0x8003589C | `sw a0, -0x5cb4(v1)` | `0x8008A34C` | 4 B | same 24-bit value |

The C shows all ten. Store 7 is immediately overwritten by store 9 (dead store, but present in the binary). **Confirmed** – every `sb`/`sh`/`sw` to a non-stack address is accounted for.

### 7b. Loop

```
80035810  bgez    s1, 0x8003581c       # LOOP TOP
...
8003582C  jal     0x800441cc           # CdControlF(0x1B, buf, NULL)
80035830  move    a2, zero             # delay slot
80035834  beqz    v0, 0x80035810       # if return == 0, retry
80035838  addiu   a0, zero, 0xc        # delay slot: a0 = 0x0C
```

* **No counter.** This is a pure retry loop. `s1` (channel_id) is never modified inside the loop.
* **Exit test:** `beqz v0` – exits when `CdControlF` returns non-zero (≠ 0).
* **Iterations:** unbounded. If `CdControlF` always returns 0, the loop is infinite.
* Each iteration recomputes the same buffer pointer (v0 and s0 are overwritten by the `sra`/`sll` at 0x80035820–0x80035824), then re-calls with the same arguments.

### 7c. Branch conditions

| PC | Instruction | Taken when | Not-taken when |
|---|---|---|---|
| 0x8003578C | `beqz v0, 0x800357a8` | `v0 == 0` → `channel_id ≥ 32` → **return −1** | `v0 == 1` → `channel_id < 32` → continue |
| 0x800357A0 | `beq a0, v1, 0x800357b0` | `a0 == −1` (state is −1) → **continue** | `a0 ≠ −1` (state already set) → **return −1** |
| 0x80035810 | `bgez s1, 0x8003581c` | `s1 ≥ 0` → skip +7 | `s1 < 0` → add 7 before shift |
| 0x80035834 | `beqz v0, 0x80035810` | `v0 == 0` (CdControlF failed) → **retry** | `v0 ≠ 0` (CdControlF succeeded) → **exit loop** |

All four confirmed by direct reading of the instructions.

### 7d. Return value trace

**Path A – `channel_id ≥ 32`:**
```
0x80035774  slti  v0, s1, 0x20     → v0 = 0
0x8003578C  beqz  v0, 0x800357a8   → taken
0x800357A8  j     0x800358a0
0x800357AC  addiu v0, zero, -1     → v0 = -1   (delay slot)
0x800358C0  jr    ra               → returns -1
```

**Path B – `channel_id < 32`, state ≠ −1:**
```
0x800357A0  beq   a0, v1, 0x800357b0  → not taken
0x800357A4  move  s6, v0              (delay slot)
0x800357A8  j     0x800358a0
0x800357AC  addiu v0, zero, -1        → v0 = -1   (delay slot)
0x800358C0  jr    ra                  → returns -1
```

**Path C – success:**
```
0x80035880  move  v0, zero            → v0 = 0
  (no further writes to v0 before epilogue)
0x800358C0  jr    ra                  → returns 0
```

All three paths confirmed.

### 7e. Constants re-decoded

* **`0x0B`** = Mute (CD-DA). **Confirmed** by SDK table.
* **`0x0C`** = Demute. **Confirmed**.
* **`0x0D`** = Setfilter. **Confirmed**.
* **`0x0E`** = Setmode. **Confirmed**.
* **`0x1B`** = ReadS. **Confirmed**.
* **`0xC8`** = `0x80|0x40|0x08` = double-speed + XA-ADPCM real-time + XA filter on. **Confirmed** by bit table.
* **`0x20`** (32) = upper bound for `channel_id`. **Confirmed** by `slti`.
* **`7`** = mask for XA channel (3 bits, 8 channels). **Confirmed** by `andi`.
* **`3`** = shift for divide-by-8. **Confirmed** by `sra`.
* **`2`** = shift for multiply-by-4 (byte offset). **Confirmed** by `sll`.
* **`0x10`** (16) = shift for `buf[0] << 16`. **Confirmed** by `sll a0, a0, 0x10`.

### 7f. Call arguments (including delay slots)

| Call | PC | a0 | a1 | a2 | Set where |
|---|---|---|---|---|---|
| Mute | 0x800357B8 | `0x0B` | `0` (NULL) | `0` (NULL) | a0@B0, a1@B4, a2@BC (delay) |
| Setfilter | 0x800357E0 | `0x0D` | `sp+0x10` | `0` (NULL) | a0@C0, a1@C4, a2@C8 |
| Setmode | 0x800357F8 | `0x0E` | `sp+0x18` | `0` (NULL) | a0@E8, a1@EC, a2@F0 |
| ReadS | 0x8003582C | `0x1B` | `0x8008A338+off` | `0` (NULL) | a0@1C, a1@28, a2@30 (delay) |
| Demute | 0x80035840 | `0x0C` | `0` (NULL) | `0` (NULL) | a0@38 (delay of beqz), a1@3C, a2@44 (delay) |

All six arguments per call confirmed.

### 7g. Corrections from original answer

| Item | Original | Correction |
|---|---|---|
| Store to `0x8008A358` | Shown once (final 24-bit value) | **[fixed]** Shown twice: first the 16-bit `sample_count` (0x80035874), then the 24-bit `full_value` (0x80035898). The first is a dead store immediately overwritten. |
| Loop description | "retry until accepted" | **[fixed]** Explicitly noted: **no iteration limit, no timeout** – infinite spin if `CdControlF` never returns non-zero. |
| `s6` register | Not discussed | **[fixed]** `s6 = 0x80090000` is set in the delay slot of `beq` at 0x800357A4, which **always executes** (whether or not the branch is taken). It is used as the base register for the `sh` at 0x80035850. |
| Return value | "Returns 0 on success" | **Confirmed** – was already correct. `v0 = 0` set at 0x80035880, never modified before `jr ra`. |
| `g_xa_header_copy` naming | Implied single store | **[fixed]** Now explicitly shows two stores to the same address, matching the binary. |