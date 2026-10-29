# Reverse Engineering: `FUN_8003564C` (Bust a Groove 2)

## 1. C Pseudocode

```c
/* 0x8003564C – Reads four 32-byte-aligned values from the CD-ROM
 *              (retrying each read until the SDK reports completion),
 *              stores them into a global table, then notifies two
 *              game subsystems.  Returns 0. */

int FUN_8003564C(void)
{
    /* ---- Wait until the CD is ready (poll until non-zero) ---- */
    while (SDK_cd_wait_ready() == 0)   /* 0x80040DFC */
        ;

    uint8_t  *dst        = (uint8_t *)0x8008A338;   /* s2 – result table   */
    uint32_t *param_ptr  = (uint32_t *)0x80056B78;  /* s1 – param pointers */
    int       remaining  = 3;                       /* s0 – outer counter  */
    uint32_t  result_buf;                           /* at sp+0x10          */

    do {
        /* Inner retry: call the CD read until it returns non-zero.
         *   a0 = &result_buf  (sp+0x10)
         *   a1 = *param_ptr   (the 32-bit value at param_ptr)       */
        while (SDK_cd_read(&result_buf, *param_ptr) == 0)  /* 0x80040FCC */
            ;

        /* Store the 4-byte result (lwl/lwr ≡ lw, swl/swr ≡ sw here) */
        *dst = result_buf;          /* 4 bytes at dst */
        dst += 4;

        remaining--;
        param_ptr++;                /* in the bgez delay slot */
    } while (remaining >= 0);       /* bgez s0: 4 iterations total */

    /* ---- Post-processing ---- */
    FUN_800356F8();                 /* game function, no args       */

    *(uint8_t *)0x8008A332 = 0x7F; /* status / flag byte           */

    FUN_800359A0(0x7F);            /* game function, a0 = 0x7F     */

    return 0;                      /* v0 = zero                    */
}
```

## 2. Globals Touched

| Address | R/W | Probable meaning | Confidence |
|---|---|---|---|
| `0x8008A332` | **W** (sb) | One-byte status/flag set to `0x7F` after the reads complete. Likely a "CD data loaded" or "track table valid" indicator. | Guess |
| `0x8008A338` | **W** (sw) | First 32-bit entry in a 4-entry table (16 bytes total, `0x8008A338`–`0x8008A347`). Each entry is the 4-byte result returned by the SDK read call. Could hold `CdlLOC` values (min/sec/sector/track) or file/sector positions. | Guess |
| `0x8008A33C` | **W** (sw) | Second entry in the same table. | Guess |
| `0x8008A340` | **W** (sw) | Third entry. | Guess |
| `0x8008A344` | **W** (sw) | Fourth entry. | Guess |
| `0x80056B78` | **R** (lw) | First 32-bit parameter passed to the SDK read (pointer or `CdlLOC`). | Guess |
| `0x80056B7C` | **R** (lw) | Second parameter. | Guess |
| `0x80056B80` | **R** (lw) | Third parameter. | Guess |
| `0x80056B84` | **R** (lw) | Fourth parameter. | Guess |

All four "parameter" values are **read** (the function never writes to `0x80056B78`–`0x80056B87`). All four "result" slots are **written**. The flag at `0x8008A332` is **written**.

## 3. The Two SDK Functions and Both Loops

### First loop – `0x80040DFC` (CD readiness poll)

```
80035660  jal     0x80040dfc
80035664  nop
80035668  beqz    v0, 0x80035660
8003566C  lui     v0, 0x8009      ← delay slot of beqz
```

* **What it calls:** A Sony PsyQ CD function (most likely `CdlStandby` or a "wait-for-CD" wrapper). No arguments are set before the call. *(Guess on exact name.)*
* **Loop condition:** `beqz v0` – the loop **repeats while the function returns 0** and **exits as soon as it returns non-zero**. *(Confirmed from the branch.)*
* **Unbounded:** There is no counter; it spins until the CD reports ready. *(Confirmed.)*
* The `lui v0, 0x8009` in the delay slot is free work the compiler parked there; it overwrites `v0` after the branch test has already been evaluated. *(Confirmed.)*

### Second loop – `0x80040FCC` (CD sector/entry read with retry)

```
80035680  lw      a1, 0x0(s1)
80035684  jal     0x80040fcc
80035688  addiu   a0, sp, 0x10   ← delay slot of jal
8003568C  addiu   v0, v0, 0x1
80035690  sltiu   v0, v0, 0x2
80035694  bnez    v0, 0x80035680
```

* **What it calls:** A PsyQ CD read function (most likely `CdlReadS` or `CdlReadN`). *(Guess on exact name.)*
* **Arguments:** `a0 = sp+0x10` (a 4-byte result buffer on the stack), `a1 = *s1` (a 32-bit parameter loaded from `0x80056B78`, `0x80056B7C`, …). *(Confirmed from the instructions.)*
* **Retry logic (inner loop):**
  * SDK returns **0** → `v0 = 0+1 = 1`, `sltiu(1,2) = 1` → `bnez` **taken** → retry with the *same* `a1`. *(Confirmed.)*
  * SDK returns **≥ 1** → `v0 ≥ 2`, `sltiu(v0,2) = 0` → `bnez` **not taken** → fall through to store the result. *(Confirmed.)*
  * So the loop retries until the SDK reports the operation is complete (non-zero return). *(Confirmed.)*
* **Outer loop (4 iterations):** `s0` starts at 3, is decremented after each successful read, and `bgez s0` loops while `s0 ≥ 0`. This gives exactly **4 iterations** (s0 = 3, 2, 1, 0). *(Confirmed by tracing the counter.)*
* **Parameter advance:** `s1 += 4` sits in the delay slot of `bgez`, so it executes only when the outer loop continues – i.e., a new parameter is used each successful iteration. *(Confirmed.)*

## 4. The `lwl`/`lwr`/`swl`/`swr` Pair

```
8003569C  lwl     v0, 0x13(sp)
800356A0  lwr     v0, 0x10(sp)
800356A4  nop
800356A8  swl     v0, 0x3(s2)
800356AC  swr     v0, 0x0(s2)
```

**What they do (Confirmed):**

* `lwl v0, 0x13(sp)` + `lwr v0, 0x10(sp)` together load the 4-byte word at `sp+0x10` into `v0`. Because `sp` is always 4-byte aligned, `sp+0x10` is already word-aligned, so this pair is **functionally identical to `lw v0, 0x10(sp)`**. The compiler emitted the split form (a common R3000 codegen pattern for "possibly unaligned" accesses).
* `swl v0, 0x3(s2)` + `swr v0, 0x0(s2)` together store that word to `s2`. Since `s2 = 0x8008A338` is also 4-byte aligned, this is **functionally identical to `sw v0, 0x0(s2)`**.
* The `nop` at `0x800356A4` is a load-delay-slot filler (the `lwr` at `0x800356A0` needs one cycle before its result can be used). *(Confirmed.)*

**Net effect:** `*(uint32_t *)s2 = *(uint32_t *)(sp + 0x10);` – copy the 4-byte SDK result from the stack buffer into the global table. *(Confirmed.)*

## 5. Plain-English Summary

**What the function does (Guess, based on the instruction flow):**

This is a **CD-ROM data-read routine** that:

1. **Spins until the CD drive is ready** (first SDK poll loop). *(Confirmed loop; Guess on exact SDK call.)*
2. **Reads four 32-bit values** from the disc (or from CD-controller state), retrying each read until the SDK reports success. Each read's parameter comes from a pre-populated table at `0x80056B78`. *(Confirmed from the loop structure.)*
3. **Stores the four results** sequentially into the global table at `0x8008A338`. *(Confirmed.)*
4. **Calls `FUN_800356F8`** (no arguments) – likely a "data loaded" notification or a cache/lookup-table builder. *(Guess.)*
5. **Writes `0x7F` to `0x8008A332`** – a one-byte flag/counter marking the table as valid or setting a default value. *(Confirmed write; Guess on meaning.)*
6. **Calls `FUN_800359A0(0x7F)`** – likely a "set mode / set track / set volume" call that uses `0x7F` (127) as a parameter. *(Guess.)*
7. **Returns 0** (success). *(Confirmed: `move v0, zero` before `jr ra`.)*

**When it probably runs (Guess):**

Given that it reads a small fixed number of entries from the CD and then sets a flag, this is most likely called **once during game initialization or level loading** – for example, reading the track/sector locations for a set of audio or data files, or reading a small configuration table from the disc before the game starts playing. The `0x7F` value (127) could be a default track number, a "no filter" value, or a maximum volume.

**Return value (Confirmed):** Always `0` (zero). The function does not return an error code; it blocks until the reads complete.