# Reverse Engineering of FUN_8003564C (0x8003564C)

## 1. C Pseudocode

```c
int FUN_8003564C(void)
{
    /* --- Wait for SDK resource to become ready (retry until non-zero) --- */
    while (SDK_80040DFC() == 0)   /* Confirmed: beqz v0, loop */
        ;

    uint32_t *dest = (uint32_t *)0x8008A338;   /* Confirmed: resolved address */
    uint32_t *src  = (uint32_t *)0x80056B78;   /* Confirmed: resolved address */
    int      i;

    for (i = 0; i < 3; i++) {                  /* Confirmed: s0 = 3, bgez loop */
        uint32_t param  = *src;                /* Confirmed: lw a1, 0(s1)   */
        uint32_t buffer;                       /* lives at sp+0x10          */

        /* Retry until the SDK call returns non-zero.
           Confirmed: sltiu v0,v0,2 + bnez = "if ret==0, loop"            */
        while (SDK_80040FCC(&buffer, param) == 0)
            ;

        *dest = buffer;                        /* Confirmed: lwl/lwr + swl/swr */
        dest++;
        src++;
    }

    /* --- Post-processing --- */
    FUN_800356F8();                            /* Confirmed: jal            */
    FUN_800359A0(0x7F);                        /* Confirmed: a0 = 0x7F     */
    *(uint8_t *)0x8008A332 = 0x7F;            /* Confirmed: sb v1, -0x5cce(v0) */

    return 0;                                  /* Confirmed: move v0, zero */
}
```

## 2. Globals Touched

| Address | R/W | Probable contents | Basis |
|---|---|---|---|
| `0x80056B78` | **Read** (3 × 32-bit words: +0, +4, +8) | Source parameters fed to `SDK_80040FCC` each iteration – likely CD sector numbers, file IDs, or sub-command codes | **Confirmed** that it is read; **Guess** on semantic meaning |
| `0x8008A338` | **Write** (3 × 32-bit words: +0, +4, +8) | Destination buffer that receives the 32-bit result of each `SDK_80040FCC` call; could be a status table, configuration block, or hardware-state snapshot | **Confirmed** that it is written; **Guess** on semantic meaning |
| `0x8008A332` | **Write** (1 byte = 0x7F) | Flag / status byte sitting 6 bytes before the data block at 0x8008A338; 0x7F is a common "all-but-one-bit-set" sentinel, possibly meaning "ready" or "default" | **Confirmed** that 0x7F is stored; **Guess** on meaning |

## 3. The Two SDK Loops

### Loop A – `SDK_80040DFC` (0x80035660 – 0x80035668)

```
jal   0x80040dfc
nop
beqz  v0, 0x80035660      ; if v0 == 0 → jump back and call again
lui   v0, 0x8009          ; delay-slot: sets up s2 for the next instruction
```

- **What it waits for:** the SDK resource (most likely the CD-ROM drive or a DMA/transfer channel) to report "ready". **Guess** on the exact hardware.
- **How many times:** unbounded – it spins until the call returns a non-zero value. **Confirmed** by the `beqz` back-edge.
- **When it retries:** every time the return value in `v0` is zero. **Confirmed.**
- **Arguments:** none are explicitly set in this function before the `jal`, so either the callee takes no arguments or the caller left values in `a0`–`a3`. **Guess.**
- **Likely identity:** a PsyQ "wait-for-ready" / status-poll wrapper (e.g. `CdControlB` with `Getstat`, or a DMA-ready check). **Guess.**

### Loop B – `SDK_80040FCC` (0x80035680 – 0x80035698)

```
lw    a1, 0(s1)           ; a1 = *src  (parameter)
jal   0x80040fcc          ; v0 = SDK_80040FCC(a0, a1)
addiu a0, sp, 0x10        ; delay-slot: a0 = &buffer
addiu v0, v0, 1           ; v0 = ret + 1
sltiu v0, v0, 2           ; v0 = (ret + 1 < 2)  ⟺  (ret == 0)
bnez  v0, 0x80035680      ; if ret was 0 → loop
```

- **What it does:** performs one data-transfer / read operation, passing a 32-bit parameter (`a1`) and a destination buffer in RAM (`a0 = sp+0x10`). The 32-bit result is later copied to `dest`.
- **How many times per outer iteration:** unbounded retry until the call returns non-zero. **Confirmed** by the `sltiu`/`bnez` pair.
- **When it retries:** only when the return value is exactly 0. If the function returns 1 or higher, the loop exits after that single successful call. **Confirmed** (arithmetic: `ret+1 < 2` is true only for `ret == 0`).
- **Outer loop:** the whole block (inner retry + copy + advance pointers) repeats **3 times** (`s0 = 3`, decremented, `bgez`). **Confirmed.**
- **Likely identity:** a PsyQ CD-read or block-transfer function (e.g. `CdRead`, `CdReadS`, or a DMA read). **Guess.**

## 4. The `lwl`/`lwr`/`swl`/`swr` Pair (0x8003569C – 0x800356AC)

```
lwl   v0, 0x13(sp)    ; load bytes [sp+13, sp+14, sp+15] → v0[7:0]
lwr   v0, 0x10(sp)    ; load bytes [sp+10, sp+11, sp+12] → v0[31:8]
swl   v0, 0x3(s2)     ; store v0[7:0]  → [s2+3, s2+4, s2+5]
swr   v0, 0x0(s2)     ; store v0[31:8] → [s2+0, s2+1, s2+2]
```

**What they do:** together they perform a **32-bit little-endian load from `sp+0x10` and a 32-bit little-endian store to `s2`**, without requiring either address to be 4-byte aligned. `lwl` grabs the low three bytes, `lwr` grabs the high three bytes; `swl`/`swr` mirror that on the store side. **Confirmed** by the instruction semantics.

**Why the compiler emitted them instead of plain `lw`/`sw`:** the R3000 traps on unaligned word accesses, so the compiler uses the load-lower / load-upper pair as a safe, alignment-independent way to move 32 bits. In this particular instance both `sp+0x10` and `s2` (0x8008A338, which is divisible by 4) happen to be naturally aligned, so the effect is identical to a single `lw` + `sw`. **Confirmed** that the addresses are aligned; **Guess** that the compiler simply emitted the generic unaligned pattern.

## 5. Plain-English Summary

**What the function does (Confirmed / Guess mix):**

1. **Waits** until an SDK resource (most likely the CD-ROM subsystem or a DMA channel) reports itself ready. *(Guess on exact hardware.)*
2. **Reads three 32-bit parameters** from the table at `0x80056B78`. For each one it calls a second SDK function (passing the parameter and a stack buffer) and **retries until the call succeeds**. The 32-bit result is then **written sequentially** to `0x8008A338`, `0x8008A33C`, `0x8008A340`. *(Confirmed: the data flow; Guess: that the parameters are sector numbers / file IDs.)*
3. **Calls two game functions** (`FUN_800356F8` and `FUN_800359A0(0x7F)`) – probably initialising or signalling that the data is now in place. *(Guess on purpose.)*
4. **Stores the byte `0x7F`** at `0x8008A332`, six bytes before the data block – plausibly a "ready" or "default" flag. *(Confirmed: the store; Guess: the meaning of 0x7F.)*
5. **Returns 0** (success / no error). **Confirmed.**

**When it probably runs (Guess):**
The pattern – poll-for-ready, then a small fixed number of parameterised reads, then a flag update – is typical of an **initialisation or "load a small configuration / state block" routine**. In Bust a Groove 2 this could plausibly be called during **game start-up** (loading a few words of configuration, high-score metadata, or hardware state from the CD or from a pre-staged RAM area) or when **entering a new stage / mode** where a small block of parameters must be refreshed.

**What it returns (Confirmed):**
`v0 = 0` unconditionally before `jr ra`. The function does not propagate any error code to the caller; it simply blocks until the SDK calls succeed.