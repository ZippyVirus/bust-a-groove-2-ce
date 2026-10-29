# Corrected Reverse Engineering of FUN_8003564C (0x8003564C)

## Verification Walkthrough

### 1. Stores in execution order

| # | Address | Instruction | Effect |
|---|---|---|---|
| 1 | 0x80035650 | `sw ra, 0x34(sp)` | stack save |
| 2 | 0x80035654 | `sw s2, 0x30(sp)` | stack save |
| 3 | 0x80035658 | `sw s1, 0x2c(sp)` | stack save |
| 4 | 0x8003565C | `sw s0, 0x28(sp)` | stack save |
| 5 | 0x800356A8 | `swl v0, 0x3(s2)` | data byte (iter 1) |
| 6 | 0x800356AC | `swr v0, 0x0(s2)` | data 3 bytes (iter 1) |
| 7 | 0x800356A8 | `swl v0, 0x3(s2)` | data byte (iter 2) |
| 8 | 0x800356AC | `swr v0, 0x0(s2)` | data 3 bytes (iter 2) |
| 9 | 0x800356A8 | `swl v0, 0x3(s2)` | data byte (iter 3) |
| 10 | 0x800356AC | `swr v0, 0x0(s2)` | data 3 bytes (iter 3) |
| 11 | 0x800356A8 | `swl v0, 0x3(s2)` | data byte (iter 4) |
| 12 | 0x800356AC | `swr v0, 0x0(s2)` | data 3 bytes (iter 4) |
| 13 | **0x800356D8** | **`sb v1, -0x5cce(v0)`** | **flag byte → 0x8008A332** |

**[fixed]** The `sb` at 0x800356D8 is in the **delay slot** of `jal 0x800359a0` (0x800356D4). MIPS executes the delay-slot instruction *before* transferring control, so the store to 0x8008A332 happens **before** FUN_800359A0 is entered. My original C listed it after the call.

### 2. Loops

**Loop A – SDK_80040DFC (0x80035660):**
- No counter. Pure retry.
- Exit test: `beqz v0, 0x80035660` — branch if v0 == 0.
- Falls through when v0 ≠ 0.
- Iterations: unbounded. **Confirmed.**

**Loop B – SDK_80040FCC inner retry (0x80035680):**
- No counter. Pure retry.
- Exit test (3 instructions):
  ```
  addiu v0, v0, 1      ; v0 = ret + 1  (wraps on overflow)
  sltiu v0, v0, 2      ; v0 = (ret+1 < 2) unsigned ? 1 : 0
  bnez  v0, 0x80035680 ; retry if v0 ≠ 0
  ```
  - ret = 0 → 1 < 2 → v0=1 → **retry**
  - ret = 1 → 2 < 2 → v0=0 → **exit**
  - ret = 0xFFFFFFFF → 0 < 2 → v0=1 → **retry** [fixed: my original C only checked `== 0`]
  - ret = 2, 3, … → ≥ 2 → v0=0 → **exit**

**Loop C – outer loop (0x80035680 … 0x800356B8):**
- Counter: `s0`, initialised `addiu s0, zero, 0x3` → **s0 = 3**
- Decrement: `addiu s0, s0, -0x1` at 0x800356B4
- Exit test: `bgez s0, 0x80035680` — branch if s0 ≥ 0 (signed)
- Counter sequence: **3 → 2 → 1 → 0 → -1 (exit)**
- **4 iterations**, not 3. **[fixed]** My original C said `i < 3`.

| Iteration | s1 (source) read | s2 (dest) written |
|---|---|---|
| 1 | 0x80056B78 | 0x8008A338 |
| 2 | 0x80056B7C | 0x8008A33C |
| 3 | 0x80056B80 | 0x8008A340 |
| 4 | 0x80056B84 | 0x8008A344 |

`s1` is advanced in the delay slot of `bgez`: `addiu s1, s1, 0x4` at 0x800356BC. **Confirmed.**

### 3. Conditions (retry / exit paths)

| Branch | Taken when | Not taken when |
|---|---|---|
| `beqz v0, 0x80035660` (0x80035668) | v0 == 0 → retry SDK_80040DFC | v0 ≠ 0 → proceed |
| `bnez v0, 0x80035680` (0x80035694) | v0 == 1 (i.e. ret ∈ {0, 0xFFFFFFFF}) → retry SDK_80040FCC | v0 == 0 (i.e. ret ∉ {0, 0xFFFFFFFF}) → proceed |
| `bgez s0, 0x80035680` (0x800356B8) | s0 ≥ 0 → next iteration | s0 < 0 (i.e. s0 == -1) → exit loop |

### 4. Return value

Single path (no early exits):

```
800356EC  move    v0, zero       ; v0 = 0
800356F0  jr      ra
800356F4  addiu   sp, sp, 0x38   ; delay slot – does not touch v0
```

v0 = **0** on the only path to `jr ra`. **Confirmed.**

### 5. Constants

| Value | Binary | Where used |
|---|---|---|
| `0x7F` | `0b01111111` | `v1` for the sb store; `a0` for FUN_800359A0. 127 decimal. Bit 7 clear, bits 0–6 set. **Guess:** a mode/index/count parameter. |
| `0x3` | `0b0011` | Initial `s0` counter (yields 4 loop iterations). |
| `0x2` | `0b0010` | Threshold in `sltiu v0, v0, 2` for the retry test. |
| `0x5CC8` | — | Offset for 0x8008A338 (given). |
| `0x6B78` | — | Offset for 0x80056B78 (given). |
| `0x5CCE` | — | Offset for 0x8008A332 (given). |

### 6. Call arguments

| Call | a0 | a1 | a2 | a3 | Set where |
|---|---|---|---|---|---|
| `jal 0x80040dfc` (0x80035660) | unknown (caller) | unknown | unknown | unknown | delay slot = `nop` |
| `jal 0x80040fcc` (0x80035684) | `sp+0x10` (buffer ptr) | `*s1` (param word) | unknown | unknown | a1 at 0x80035680; **a0 in delay slot** 0x80035688 |
| `jal 0x800356f8` (0x800356C0) | unknown | unknown | unknown | unknown | delay slot = `nop` |
| `jal 0x800359a0` (0x800356D4) | `0x7F` | unknown | unknown | unknown | a0 at 0x800356D0; delay slot = `sb` (store, not arg) |

---

## 1. C Pseudocode (corrected)

```c
int FUN_8003564C(void)
{
    /* --- Wait for SDK resource to become ready --- */
    while (SDK_80040DFC() == 0)          /* Confirmed: beqz v0, loop */
        ;

    uint32_t *dest = (uint32_t *)0x8008A338;   /* Confirmed: resolved */
    uint32_t *src  = (uint32_t *)0x80056B78;   /* Confirmed: resolved */
    int      i;

    /* [fixed] 4 iterations (s0 = 3, decrement, bgez → runs while s0 >= 0) */
    for (i = 0; i < 4; i++) {
        uint32_t param  = *src;                 /* Confirmed: lw a1, 0(s1) */
        uint32_t buffer;                        /* lives at sp+0x10        */

        /* [fixed] retries when ret == 0 OR ret == 0xFFFFFFFF */
        int ret;
        do {
            ret = SDK_80040FCC(&buffer, param); /* a0=sp+0x10 (delay slot), a1=param */
        } while (ret == 0 || ret == 0xFFFFFFFF);/* Confirmed: sltiu v0,v0,2 + bnez */

        *dest = buffer;                         /* Confirmed: lwl/lwr + swl/swr */
        dest++;
        src++;
    }

    /* --- Post-processing --- */
    FUN_800356F8();                             /* Confirmed: jal, no args set   */

    /* [fixed] This store is in the DELAY SLOT of the next jal,
       so it executes BEFORE FUN_800359A0 is entered.               */
    *(uint8_t *)0x8008A332 = 0x7F;             /* Confirmed: sb v1, -0x5cce(v0) */

    FUN_800359A0(0x7F);                         /* Confirmed: a0 = 0x7F         */

    return 0;                                   /* Confirmed: move v0, zero    */
}
```

## 2. Globals Touched

| Address | R/W | Probable contents | Basis |
|---|---|---|---|
| `0x80056B78` – `0x80056B84` | **Read** (4 × 32-bit words) | Source parameters fed to `SDK_80040FCC`; likely sector numbers, file IDs, or sub-command codes | **Confirmed** read; **Guess** on semantics |
| `0x8008A338` – `0x8008A344` | **Write** (4 × 32-bit words) | Destination buffer receiving the 32-bit result of each successful `SDK_80040FCC` call; possibly a status/config/state table | **Confirmed** written; **Guess** on semantics |
| `0x8008A332` | **Write** (1 byte = 0x7F) | Flag/status byte 6 bytes before the data block; 0x7F (0b01111111) is a common "default" or "all-lower-bits-set" sentinel | **Confirmed** store; **Guess** on meaning |

## 3. The Two SDK Loops

### Loop A – `SDK_80040DFC`

```asm
80035660  jal     0x80040dfc
80035664  nop
80035668  beqz    v0, 0x80035660     ; v0 == 0 → call again
8003566C  lui     v0, 0x8009         ; delay slot
```

- **Waits for:** the SDK resource to report "ready" (non-zero return). **Guess** on exact hardware (CD-ROM, DMA, etc.).
- **Iterations:** unbounded. **Confirmed.**
- **Retries when:** v0 == 0. **Confirmed.**
- **Arguments:** none set in this function; caller may have left values in a0–a3. **Guess.**
- **Likely identity:** a PsyQ status-poll / wait-for-ready wrapper. **Guess.**

### Loop B – `SDK_80040FCC` (inner retry)

```asm
80035680  lw      a1, 0(s1)          ; a1 = *src
80035684  jal     0x80040fcc
80035688  addiu   a0, sp, 0x10       ; delay slot: a0 = &buffer
8003568C  addiu   v0, v0, 1
80035690  sltiu   v0, v0, 2
80035694  bnez    v0, 0x80035680     ; retry if (ret+1) < 2 unsigned
80035698  nop
```

- **Performs:** one parameterised read/transfer. Passes a 32-bit parameter (`a1`) and a destination buffer pointer (`a0 = sp+0x10`). **Confirmed.**
- **Retries when:** ret == 0 or ret == 0xFFFFFFFF (−1). **Confirmed** by the sltiu arithmetic.
- **Exits when:** ret ∉ {0, 0xFFFFFFFF} (in practice, ret == 1 for Sony SDK). **Confirmed.**
- **Outer loop:** the whole block repeats **4 times**. **Confirmed** (s0 = 3, bgez → 4 iterations). [fixed from 3]
- **Likely identity:** a PsyQ CD-read or block-transfer function (e.g. `CdRead`, `CdReadS`, or DMA read). **Guess.**

## 4. The `lwl`/`lwr`/`swl`/`swr` Pair

```asm
8003569C  lwl     v0, 0x13(sp)    ; v0[7:0]   = mem[sp+13]
800356A0  lwr     v0, 0x10(sp)    ; v0[31:8]  = mem[sp+10..sp+12]
800356A4  nop
800356A8  swl     v0, 0x3(s2)     ; mem[s2+3] = v0[7:0]
800356AC  swr     v0, 0x0(s2)     ; mem[s2..s2+2] = v0[31:8]
```

**Effect:** a 32-bit little-endian load from `sp+0x10` into `v0`, followed by a 32-bit little-endian store from `v0` to `s2`. Together they are equivalent to `lw v0, 0(sp+0x10); sw v0, 0(s2)`. **Confirmed.**

**Why the compiler used the split form:** the R3000 traps on unaligned word accesses; `lwl`/`lwr` + `swl`/`swr` work at any alignment. Here both addresses happen to be 4-byte aligned (sp+0x10 is aligned by construction; 0x8008A338 is divisible by 4), so the result is identical to a plain `lw`+`sw`. **Confirmed** (addresses are aligned); **Guess** (compiler emitted the generic unaligned pattern).

## 5. Plain-English Summary

**What the function does:**

1. **Spins** until an SDK resource (likely the CD-ROM subsystem or a DMA channel) reports itself ready. *(Guess on hardware.)*
2. **Reads four 32-bit parameters** from the table at `0x80056B78`. For each one it calls a second SDK function (passing the parameter and a stack buffer), **retrying until the call succeeds** (returns a value other than 0 or −1). The 32-bit result is **written sequentially** to `0x8008A338`, `0x8008A33C`, `0x8008A340`, `0x8008A344`. *(Confirmed: data flow; Guess: parameters are sector numbers / file IDs.)*
3. **Calls `FUN_800356F8()`** (no visible arguments). *(Guess on purpose.)*
4. **Stores the byte `0x7F`** at `0x8008A332` (six bytes before the data block) — this happens in the delay slot, so it executes **before** the next call. *(Confirmed: order; Guess: meaning of 0x7F.)*
5. **Calls `FUN_800359A0(0x7F)`**. *(Guess on purpose.)*
6. **Returns 0** (success). **Confirmed.**

**When it probably runs (Guess):**
The pattern — poll-for-ready, then a small fixed number of parameterised reads with retry, then a flag update and two post-processing calls — is typical of an **initialisation or "load a small configuration / state block" routine**. In Bust a Groove 2 this could plausibly be called during **game start-up** (loading a few words of configuration, high-score metadata, or hardware state) or when **entering a new stage / mode** where a small block of parameters must be refreshed.

**What it returns (Confirmed):**
`v0 = 0` unconditionally. The function blocks until the SDK calls succeed and does not propagate an error code.