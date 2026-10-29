# Function at 0x8003564C – Bust a Groove 2

## 1. C Pseudocode

```c
/*
 * FUN_8003564C – CD-ROM initialisation and data fetch
 *
 * Confirmed:  zero-argument function, returns 0.
 * Guess:      initialises the CD-ROM drive, then reads four 32-bit
 *             results (one per entry in the parameter table at
 *             0x80056B78) into the buffer at 0x8008A338, calls two
 *             game helpers, and sets a status byte to 0x7F.
 */
int FUN_8003564C(void)
{
    uint32_t  result_buf[1];          /* sp+0x10 – 4-byte scratch (Confirmed) */
    uint32_t *dest       = (uint32_t *)0x8008A338;  /* s2  (Confirmed) */
    uint32_t *param_tbl  = (uint32_t *)0x80056B78;  /* s1  (Confirmed) */
    int       remaining  = 3;         /* s0  – 4 iterations total (Confirmed) */

    /* ---- SDK call #1: wait until the CD-ROM is ready (Confirmed pattern) ---- */
    while (PsyQ_80040DFC() == 0)     /* Guess: CdlInit / CdInit */
        ; /* retry – no visible limit (Confirmed) */

    /* ---- 4-iteration data-read loop (Confirmed) ---- */
    do {
        uint32_t param = *param_tbl;  /* Confirmed: lw a1, 0(s1) */

        /* SDK call #2: retry until non-zero (Confirmed pattern) */
        while (PsyQ_80040FCC((void *)result_buf, (void *)param) == 0)
            ; /* retry – no visible limit (Confirmed) */

        /* Copy the 4-byte result to the destination (Confirmed) */
        *dest = *result_buf;          /* via lwl/lwr/swl/swr (see §4) */

        dest++;                       /* s2 += 4   (Confirmed) */
        remaining--;                  /* s0 -= 1   (Confirmed) */
        param_tbl++;                  /* s1 += 4   (Confirmed, delay slot) */
    } while (remaining >= 0);         /* 4 iterations: 3,2,1,0 (Confirmed) */

    /* ---- Post-processing (Confirmed) ---- */
    FUN_800356F8();                   /* game helper #1 (Confirmed) */
    FUN_800359A0(0x7F);              /* game helper #2, arg = 0x7F (Confirmed) */

    *(uint8_t *)0x8008A332 = 0x7F;   /* status / flag byte (Confirmed) */

    return 0;                         /* v0 = 0 (Confirmed) */
}
```

---

## 2. Globals Touched

| Resolved address | R/W | Probable meaning | Certainty |
|---|---|---|---|
| `0x80056B78` | **Read** (4 × 4 bytes, via `lw a1,0(s1)`) | Array of four 32-bit parameters (likely pointers to `CdlLOC` or similar structs) passed one-by-one to SDK call #2 | Guess |
| `0x8008A338` | **Write** (4 × 4 bytes, via `swl`/`swr`) | Destination buffer for the four 32-bit results returned by SDK call #2 (e.g. track numbers, durations, or sector counts) | Guess |
| `0x8008A332` | **Write** (1 byte, `sb`) | Status / ready flag set to `0x7F` after the CD data has been fetched | Guess |

No other globals are read or written. The only other memory accesses are to the stack frame (`sp+0x10` buffer, saved registers) and the two SDK / game-function code addresses.

---

## 3. The Two SDK Functions and Their Loops

### SDK call #1 – `0x80040DFC` (Guess: `CdlInit` / `CdInit`)

```
80035660  jal   0x80040dfc
80035664  nop
80035668  beqz  v0, 0x80035660      ; retry while v0 == 0
8003566C  lui   v0, 0x8009          ; delay slot (clobbers v0, harmless)
```

* **What it waits for:** the CD-ROM controller to report "ready". PsyQ's `CdlInit`/`CdInit` returns **0** while the drive is still spinning up or the controller is not yet responsive, and **1** when it is ready. *(Guess)*
* **How many times:** unbounded – the loop simply retries until a non-zero return. *(Confirmed: no counter is involved.)*
* **Retry condition:** `beqz v0` – taken when the function returned 0. *(Confirmed.)*
* The delay-slot `lui v0,0x8009` executes on every pass (both taken and not-taken) but is immediately overwritten by the next `jal`'s return value, so it has no lasting effect. *(Confirmed.)*

### SDK call #2 – `0x80040FCC` (Guess: a CD-ROM query / read routine)

```
80035680  lw    a1, 0(s1)           ; a1 = param table entry
80035684  jal   0x80040fcc
80035688  addiu a0, sp, 0x10        ; delay slot: a0 = result buffer
8003568C  addiu v0, v0, 1
80035690  sltiu v0, v0, 2           ; v0 = (retval+1 < 2) → (retval == 0)
80035694  bnez  v0, 0x80035680      ; retry while retval == 0
```

* **Arguments:** `a0` = 4-byte result buffer on the stack (`sp+0x10`); `a1` = a 32-bit value loaded from the parameter table at `0x80056B78` (advanced by 4 each outer iteration). *(Confirmed.)*
* **Retry condition:** `sltiu v0, v0, 2` after `v0 = retval + 1` is equivalent to `retval == 0`. The loop retries while the function returns 0. *(Confirmed.)*
* **How many times (inner):** unbounded per parameter entry. *(Confirmed: no counter.)*
* **How many times (outer):** exactly **4** iterations (`s0` = 3 → 2 → 1 → 0, then `bgez` fails at −1). Each iteration uses the next 4-byte entry from the parameter table and writes the next 4-byte slot of the destination. *(Confirmed.)*
* **Likely purpose:** reading one piece of CD information (track number, track duration, sector count, or a small data sector) for each of four disc locations. *(Guess.)*

---

## 4. The `lwl` / `lwr` / `swl` / `swr` at 0x8003569C–0x800356AC

```
8003569C  lwl   v0, 0x13(sp)       ; load low  bytes of the 32-bit value at sp+0x10
800356A0  lwr   v0, 0x10(sp)       ; load high bytes of the 32-bit value at sp+0x10
800356A4  nop
800356A8  swl   v0, 0x3(s2)        ; store low  bytes to s2 (0x8008A338)
800356AC  swr   v0, 0x0(s2)        ; store high bytes to s2
```

**What they do (Confirmed):** perform a **32-bit copy** of the word at `sp+0x10` into the word at `s2` (initially `0x8008A338`). The `lwl`/`lwr` pair is the standard MIPS idiom for loading a 32-bit value from an address that *may* be unaligned; the `swl`/`swr` pair is the matching store idiom.

**Why the compiler used this instead of `lw`/`sw` (Guess):** the compiler cannot prove at compile time that the SDK function wrote a full aligned word to `sp+0x10`, or it simply emits the generic unaligned-access sequence. In practice both `sp+0x10` and `0x8008A338` are 4-byte-aligned (sp is 8-byte-aligned by the ABI, and `0x338` is a multiple of 4), so the sequence is functionally identical to `lw v0,0x10(sp); sw v0,0(s2)`. *(Confirmed: both addresses are aligned. Guess: the reason for the unaligned form.)*

---

## 5. Plain-English Summary

**What the function does (Guess, supported by Confirmed code structure):**

1. **Initialises the CD-ROM drive** by calling a PsyQ SDK initialisation routine in a tight retry loop until the drive reports it is ready.
2. **Reads four 32-bit values from the disc** (or from the CD-ROM controller's internal state), one per entry in a four-element parameter table at `0x80056B78`. Each read is retried until it succeeds. The four results are written consecutively into the buffer at `0x8008A338`.
3. **Calls two game-specific helpers** (`0x800356F8` and `0x800359A0(0x7F)`) – probably to validate the data just read and to configure the game's CD/audio state.
4. **Sets a status byte** at `0x8008A332` to `0x7F`, likely flagging "CD data is ready / valid".
5. **Returns 0** (success).

**When it probably runs (Guess):** during the game's boot / title-screen sequence, right after the CD-ROM hardware has been brought up but before the first track of game data or audio is needed. The four reads could be fetching the TOC track numbers/durations for the first few tracks, or reading the first sector of a game-data file.

**Return value (Confirmed):** always 0 (`v0` is set to `zero` at 0x800356EC before `jr ra`). The function never returns a non-zero value on any path.