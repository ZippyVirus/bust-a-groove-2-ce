# Bust a Groove 2 – Function at 0x80035760: SPU Voice/Channel Allocation

## 1. C Pseudocode

```c
/*
 * SpuAllocateVoice – allocate and configure one SPU voice slot.
 *
 * slot_index : 0..31  – which of the 32 logical voice slots to claim
 * flags      : bit 0  – stored as a one-bit flag (probably "loop" or "stereo")
 *
 * Returns  0 on success, -1 on failure.
 */
int SpuAllocateVoice(int slot_index, int flags)
{
    /* ---- guard clauses (early return -1) ---- */
    if (slot_index >= 0x20)                          /* [Confirmed] */
        return -1;

    if (g_currentSlot != (short)-1)                  /* [Confirmed] */
        return -1;

    /* ---- reset the SPU subsystem ---- */
    SPU_Control(0x0B, /*param*/0, /*size*/0);        /* [Confirmed] */

    /* ---- set per-voice parameters ---- */
    uint8_t paramD[2] = { 1, (uint8_t)(slot_index & 7) };
    SPU_SetParam(0x0D, paramD, 0);                   /* [Confirmed] */
    g_subChannel = (uint8_t)(slot_index & 7);        /* 0x8008A35D [Confirmed] */

    uint8_t paramE = 0xC8;
    SPU_SetParam(0x0E, &paramE, 0);                  /* [Confirmed] */

    /* ---- allocate the voice (retry until the SPU grants it) ---- */
    int group = slot_index >> 3;                     /* 0..3 [Confirmed] */
    while (SPU_Allocate(0x1B, &g_voiceTable[group], 0) == 0)
        ;  /* [Confirmed] – busy-wait / retry */

    /* ---- finalise / key-off the transient allocation ---- */
    SPU_Control(0x0C, 0, 0);                         /* [Confirmed] */

    /* ---- record the result in globals ---- */
    g_currentSlot = (short)slot_index;               /* 0x8008A350 [Confirmed] */
    g_flagBit0    = (short)(flags & 1);              /* 0x8008A348 [Confirmed] */

    /* read the 32-bit entry the SPU wrote into the table */
    uint32_t raw = g_voiceTable[group];              /* 0x8008A338+group*4 */
    uint8_t b0 = raw        & 0xFF;
    uint8_t b1 = (raw >> 8) & 0xFF;
    uint8_t b2 = (raw >> 16)& 0xFF;
    uint32_t voice_handle = (b0 << 16) | (b1 << 8) | b2;  /* 24-bit [Confirmed] */

    g_voiceHandle = voice_handle;                    /* 0x8008A358 [Confirmed] */
    g_voiceID     = voice_handle;                    /* 0x8008A34C [Confirmed] */
    g_status      = 0;                               /* 0x8008A354 [Confirmed] */

    return 0;                                        /* [Confirmed] */
}
```

> **Note on the return value.** On the success path the last write to `v0` before the epilogue is `move v0, zero` at 0x80035880, so the function returns **0**. On both failure paths it returns **−1**. *(Confirmed)*

---

## 2. Global Variables Touched

| Resolved address | Type (inferred) | Probable meaning | Confidence |
|---|---|---|---|
| **0x8008A338** | `uint32_t[4]` (16 bytes) | SPU voice-allocation table – one 32-bit entry per group of 8 voices. The SPU hardware/SDK writes the granted voice handle here. | **Guess** (the code reads it as 4 × 32-bit words indexed by `slot>>3`; the "voice table" interpretation is inferred from context) |
| **0x8008A348** | `int16_t` | Stores `flags & 1` – a single-bit flag (loop / stereo / direction). | **Guess** (the code confirms it stores bit 0 of arg 1; the semantic meaning is inferred) |
| **0x8008A34C** | `uint32_t` | Copy of the 24-bit voice handle / ID returned by the SPU. Likely used by the playback path to address the voice. | **Guess** (code confirms the store; "voice handle" is inferred) |
| **0x8008A350** | `int16_t` | "Currently allocated slot" – initialised to −1 (none), set to `slot_index` on success. Acts as a mutex / re-entrancy guard. | **Confirmed** (the code reads it as a guard and writes `slot_index`) |
| **0x8008A354** | `uint32_t` | Status / error counter, zeroed on successful allocation. | **Guess** (code confirms it is zeroed; purpose inferred) |
| **0x8008A358** | `uint32_t` | Primary voice-handle register. Written twice: first with the lower 16 bits, then overwritten with the full 24-bit handle. | **Confirmed** (two stores are visible; "handle" is a **Guess**) |
| **0x8008A35D** | `uint8_t` | Sub-channel within the group (`slot_index & 7`, range 0-7). | **Confirmed** (code stores `s1 & 7`); semantic name is a **Guess** |

---

## 3. SDK Functions and Command Codes

### The two SDK entry points

| Address | Likely SDK name | Role |
|---|---|---|
| **0x80043F5C** | `SifExecCmdR` / `SpuExecCmd` (control variant) | Executes a **control** SPU command that takes no data buffer (always called with `a1 = 0`). Used for global operations: reset (0xB) and release (0xC). |
| **0x800441CC** | `SifExecCmd` / `SpuExecCmd` (data variant) | Executes a **parameter / allocation** SPU command that takes a pointer to a parameter buffer. Used for setting voice parameters (0xD, 0xE) and allocating a voice (0x1B). |

*(That they are two distinct functions is **Confirmed** – different addresses. The exact SDK symbol names are a **Guess**; the "control vs. data" split is inferred from the calling convention.)*

### Command codes

| Code | Hex | Called via | Parameters | Probable meaning | Confidence |
|---|---|---|---|---|---|
| **0x0B** | 11 | 0x80043F5C | none | **SPU reset / clear all voices.** Called first to put the SPU in a known state before allocation. | **Guess** (code confirms it's a no-param control command issued first) |
| **0x0C** | 12 | 0x80043F5C | none | **Release / key-off** the transient voice that was used for the allocation handshake. Called after the 0x1B loop succeeds. | **Guess** (no-param control command after allocation) |
| **0x0D** | 13 | 0x800441CC | `{1, slot&7}` (2 bytes) | **Set voice sub-channel / routing.** Byte 0 = `1` (enable), byte 1 = sub-channel 0-7. | **Guess** (code confirms the 2-byte buffer; semantic meaning inferred) |
| **0x0E** | 14 | 0x800441CC | `{0xC8}` (1 byte) | **Set default volume / gain** to 0xC8 (200 / 255 ≈ 78 %). | **Guess** (code confirms 1-byte buffer with value 0xC8; "volume" is inferred from the SPU context) |
| **0x1B** | 27 | 0x800441CC | `&g_voiceTable[group]` (4-byte pointer) | **Allocate / reserve a voice.** The SPU writes the granted handle into the pointed-to 32-bit slot. Returns 0 = "not yet available" (retry), non-zero = success. | **Guess** (code confirms the retry-loop semantics; "allocate" is inferred) |

### The value **0xC8**

0xC8 = **200** in decimal. In the PS1 SPU the per-voice volume register is 8 bits (0-255). 200/255 ≈ **78 %**, a sensible default gain for a newly allocated voice in a rhythm game where the final mix level is set elsewhere. *(Guess – the code confirms the literal 0xC8 is passed as a one-byte parameter to command 0xE; identifying it as "volume" is inferred from SPU architecture.)*

---

## 4. Plain-English Summary

**What it does:**
This function allocates one of 32 logical SPU voice slots for playback. It first validates the request, resets the SPU, configures the voice's sub-channel and default gain, then polls the SPU until a physical voice is granted. Finally it reads the 24-bit voice handle the SPU wrote into its internal table and caches it in several globals so the rest of the audio engine can play, modify, or release the voice later.

**Arguments:**

| Register | Name | Meaning |
|---|---|---|
| `a0` → `s1` | `slot_index` | Which of the 32 logical slots to claim (0-31). Maps to one of 4 SPU voice groups (0-3) × 8 sub-channels. |
| `a1` → `s0` | `flags` | Bit-field. Only bit 0 is used (stored as `g_flagBit0`). Probably selects a mode such as loop vs. one-shot, or left/right stereo. |

**Return value:**
- **0** – voice successfully allocated; globals updated.
- **-1** – request rejected (slot out of range, or a slot is already held).

*(Confirmed from the code paths.)*

---

## 5. The `bgez / addiu 7 / sra 3` Sequence (0x80035810 – 0x80035820)

```
80035810  bgez    s1, 0x8003581c   ; if (s1 >= 0) goto .Lskip
80035814  move    v0, s1           ;   (delay slot)
80035818  addiu   v0, s1, 7        ;   v0 = s1 + 7
8003581C  addiu   a0, zero, 0x1b   ;   (falls through here)
80035820  sra     v0, v0, 3        ;   v0 = v0 >> 3  (arithmetic)
```

**What it computes:** `group = slot_index / 8` (integer division, truncation toward zero).

**Why the compiler emits three instructions instead of a single `sra`:**

A bare arithmetic right-shift (`sra v0, s1, 3`) computes **floor division** – it rounds *toward negative infinity*. C integer division rounds *toward zero*. For non-negative operands the two are identical, but the compiler cannot assume `slot_index` is non-negative at this point: the earlier guard (`slti s1, 0x20`) only proves `s1 < 32`, which is also true for negative values (e.g. −5 < 32).

So the compiler emits the standard **"add the divisor-minus-one before shifting"** idiom:

```
if (s1 < 0)  s1 += 7;   // compensate so the arithmetic shift truncates toward zero
s1 >>= 3;               // divide by 8
```

For `s1 = −1`: (−1 + 7) >> 3 = 6 >> 3 = 0, which matches C's `−1 / 8 = 0`.
For `s1 =  5`:  5 >> 3 = 0, which matches C's `5 / 8 = 0`.

In practice the guard at the top of the function ensures `0 ≤ s1 ≤ 31`, so the `addiu 7` path is never taken at runtime. The compiler still emits it because it is generating correct code for the full signed range without a range-narrowing assumption. *(The code-level explanation is **Confirmed**; the "compiler is being conservative" interpretation is a **Guess** but is the standard explanation for this idiom.)*

---

## 6. Input Limitations

| Constraint | Source | Effect |
|---|---|---|
| `slot_index < 0x20` (i.e. 0-31) | `slti v0, s1, 0x20` + `beqz` at 0x80035774/0x8003578C | Values ≥ 32 (or any value ≥ 32 in signed comparison) → immediate return −1. **Confirmed.** |
| `g_currentSlot == −1` | `lh a0, 0x8008A350` + `beq a0, −1` at 0x80035798/0x800357A0 | If a slot is already allocated, the function refuses a second allocation. Acts as a **single-slot mutex**. **Confirmed.** |
| `slot_index` must be ≥ 0 at the division site | `bgez s1` at 0x80035810 | Negative values pass the first guard (−5 < 32) but hit the `addiu 7` compensation path. The function will not crash, but the resulting `group` index will be 0 (since (−1+7)>>3 = 0), silently mapping to group 0. **Confirmed** (the code path exists); **whether this is intended** is a **Guess**. |
| The 0x1B retry loop is **unbounded** | `beqz v0, 0x80035810` at 0x80035834 | If the SPU never grants a voice (e.g. all 24 physical voices are in use), this is an **infinite busy-wait** with no timeout. **Confirmed** (no counter or timeout in the loop). |
| Only bit 0 of `flags` is used | `andi s3, s0, 1` at 0x80035800 | Bits 1-31 of the second argument are silently discarded. **Confirmed.** |
| The 24-bit handle read assumes the SPU wrote exactly 3 meaningful bytes | `lbu` at offsets 0, 1, 2 of the table entry | Byte 3 (offset 3) of the 32-bit table entry is **never read**. If the SPU uses the full 32 bits, the top byte is lost. **Confirmed** (only 3 `lbu` instructions are present). |