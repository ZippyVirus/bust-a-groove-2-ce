# Function at 0x8003564C — CD Query / Initialisation Routine

## 1. C Pseudocode

```c
/*
 * CD_QueryAndInitialise(void)
 *
 * Waits for the CD drive to be ready, then issues three CD queries
 * (one per 4-byte entry in the source table), stores the three 4-byte
 * results into the destination table, and finally calls two game
 * initialisation helpers.  Returns 0.
 */
int CD_QueryAndInitialise(void)
{
    /* ---- prologue ---- */
    unsigned int *pDest    = (unsigned int *)0x8008A338;   /* s2 */
    unsigned int *pSrc     = (unsigned int *)0x80056B78;   /* s1 */
    int          i         = 3;                             /* s0 – loop count */
    unsigned int result;                                    /* sp+0x10, 4-byte result slot */

    /* ---- loop 1: wait for CD drive to be ready ---- */
    /* CdSync() returns 0 while the drive is still in a
       transitional state (spinning up, seeking, etc.) and
       non-zero when it is idle and ready.                    */
    while (CdSync() == 0)          /* 0x80040DFC */
        ;

    /* ---- loop 2: issue 3 CD queries ---- */
    for (i = 0; i < 3; i++)
    {
        /* a0 = &result  (sp+0x10)
           a1 = pSrc[i]  (4-byte command / parameter from source table)
           a2 = (unspecified – left as-is)                              */
        while (CdControl_query(&result, pSrc[i]) == 0)   /* 0x80040FCC */
            ;   /* retry until the drive returns success (v0 != 0) */

        /* Copy the 4-byte result from the stack slot to the destination
           table.  The lwl/lwr + swl/swr pair is functionally identical
           to a plain lw/sw here (both addresses are 4-byte aligned);
           the compiler simply emitted the split form.               */
        *pDest = result;
        pDest++;
    }

    /* ---- post-query initialisation ---- */
    FUN_800356F8();                       /* game helper #1 */

    g_cdStateFlag = 0x7F;                 /* 0x8008A332 – "no track / invalid" */

    FUN_800359A0(0x7F, 0x7F);            /* game helper #2, both args 0x7F */

    return 0;
}
```

> **Note on the second SDK call.** The exact PsyQ symbol at `0x80040FCC` cannot be confirmed from the disassembly alone. The calling convention observed is `a0 = result-buffer pointer`, `a1 = 4-byte value from the source table`, `a2 = (unspecified)`, and the function returns 0 on failure / non-zero on success. This matches the shape of a `CdControl`-family query (e.g. `GetlocL`, `GetlocP`, `GetTN`, `GetTD`) where the 4-byte source entry is the command/parameter and the 4-byte stack slot receives the drive's reply. **Guess.**

---

## 2. Globals Touched

| Address | R/W | Probable meaning |
|---|---|---|
| `0x8008A338` | **Write** (3 × 4 B) | Destination table that receives the three 4-byte CD-query results. Also referenced by `FUN_80035760` and `FUN_80035930` (both take it as an address argument), so it is a shared "CD info" block. **Guess** (the write is Confirmed; the semantic label is a Guess). |
| `0x80056B78` | **Read** (3 × 4 B) | Source table of three 4-byte command/parameter entries sent to the CD drive. No other references found in the static image, so it is likely a small const or init-time table. **Guess** (the read is Confirmed). |
| `0x8008A332` | **Write** (1 B) | Set to `0x7F`. Multiple other functions read or write this single byte (`FUN_8002414C`, `FUN_80024B18`, `FUN_80024EA0`, `FUN_80025844`, `FUN_80026038`, `FUN_80035BE0`). `0x7F` is a common "no track / invalid / not ready" sentinel in PS1 CD code. **Guess** (the write of 0x7F is Confirmed). |

---

## 3. The Two SDK Loops

### Loop 1 – `0x80040DFC` (likely `CdSync`)

```
80035660  jal   0x80040dfc
80035664  nop
80035668  beqz  v0, 0x80035660
```

* **What it waits for:** the CD drive to leave its transitional state (spinning up, seeking, finishing a previous command) and reach the "ready / idle" state. **Guess** (based on the retry-until-non-zero pattern and the fact that the very next thing the function does is issue CD queries).
* **How many times:** unbounded; it loops until the call returns a non-zero value. **Confirmed** (the `beqz` back-edge is unconditional on v0 == 0).
* **Retry condition:** `v0 == 0` → the drive is not yet ready, so the call is repeated. **Confirmed**.
* **Arguments:** none are set before the first call; the registers hold whatever the caller left. Consistent with `CdSync(void)`. **Guess**.

### Loop 2 – `0x80040FCC` (likely a `CdControl`-family query)

```
80035680  lw    a1, 0(s1)          ; a1 = pSrc[i]
80035684  jal   0x80040fcc
80035688  addiu a0, sp, 0x10      ; a0 = &result  (delay slot)
8003568C  addiu v0, v0, 1
80035690  sltiu v0, v0, 2
80035694  bnez  v0, 0x80035680    ; retry if original v0 == 0
```

* **What it does:** sends one 4-byte command/parameter (from the source table) to the CD drive and receives a 4-byte result in the stack slot `sp+0x10`. **Confirmed** (the data flow is directly visible).
* **How many times per iteration:** unbounded; the inner `bnez` loops until the call returns non-zero. **Confirmed**.
* **Retry condition:** the return value is 0 (failure / drive busy). The test `addiu v0,v0,1; sltiu v0,v0,2; bnez` is equivalent to "if v0 == 0, branch". **Confirmed**.
* **Outer loop:** 3 iterations (`s0` starts at 3, decremented each pass, exits when `s0 < 0`). **Confirmed**.
* **What the 4-byte entries probably are:** Cdl command codes or `CdlLOC` structures. Given that the result is also 4 bytes and is stored into a shared info block, the most likely candidates are `GetlocL` (0x10), `GetlocP` (0x11), `GetTN` (0x13), or `GetTD` (0x14). **Guess**.

---

## 4. The `lwl` / `lwr` / `swl` / `swr` at 0x8003569C–0x800356AC

```
8003569C  lwl   v0, 0x13(sp)     ; v0 = (v0 & 0x00FFFFFF) | (mem[sp+0x13] << 24)
800356A0  lwr   v0, 0x10(sp)     ; v0 = (v0 & 0xFFFFFF00) | mem[sp+0x10..0x12]  (3 LE bytes)
800356A4  nop
800356A8  swl   v0, 0x3(s2)      ; mem[s2+3] = (v0 >> 24) & 0xFF
800356AC  swr   v0, 0x0(s2)      ; mem[s2+0..2] = v0 & 0xFFFFFF  (3 LE bytes)
```

**What they do (Confirmed):**
* The `lwl` + `lwr` pair assembles a 32-bit little-endian value from the four bytes at `sp+0x10` into `v0`.
* The `swl` + `swr` pair disassembles `v0` back into four little-endian bytes at `s2` (i.e. `0x8008A338`).
* Net effect: **a 32-bit copy from `sp+0x10` to `s2`**, functionally identical to `lw v0, 0x10(sp); sw v0, 0(s2)`.

**Why the split form (Guess):**
Both `sp+0x10` and `s2 = 0x8008A338` are 4-byte-aligned (sp is always 4-aligned on the R3000, and 0x8008A338 ≡ 0 mod 4), so no actual unaligned access is occurring. The split form is almost certainly a **compiler artefact** – the PsyQ GCC / mips-elf compiler of the era sometimes emitted `lwl/lwr/swl/swr` pairs instead of `lw/sw` when the source and destination registers were the same as a surrounding register, or when optimising for the "no exception on unaligned" path. It costs one extra cycle per pair (the `nop` in the load delay slot) but is semantically identical.

---

## 5. Plain-English Summary

**What the function does (mostly Confirmed, purpose is Guess):**

1. **Blocks until the CD drive is ready** (Loop 1). This guarantees the drive is not mid-seek or mid-spin-up before any query is issued.
2. **Queries the CD drive three times**, sending one 4-byte command/parameter from a small source table (`0x80056B78`) and collecting the 4-byte reply each time. The three replies are written sequentially into a shared info block at `0x8008A338`. Each query is retried until the drive reports success.
3. **Calls a game helper** (`0x800356F8`) – probably to parse or validate the query results.
4. **Sets a one-byte state flag** at `0x8008A332` to `0x7F` (a "no track / not selected" sentinel used elsewhere in the game).
5. **Calls a second game helper** (`0x800359A0`) with both arguments `0x7F`, likely to initialise or reset some subsystem to the "empty / default" state.
6. **Returns 0.**

**When it probably runs (Guess):**
The combination of "wait for CD ready → query drive info → reset state to 0x7F" strongly suggests this is a **CD initialisation or re-initialisation routine**, called either:
* once at game / stage start, after the disc has been inserted or the drive has been reset, or
* after a CD error / re-read, to re-establish the drive's location and track information.

The fact that `0x8008A332` is written to `0x7F` (the "invalid" sentinel) and that two other game functions are called with `0x7F` as arguments supports the "reset to default" interpretation.

**Return value (Confirmed):**
Always `0` (`move v0, zero` immediately before `jr ra`). The function is effectively `void`; the `0` is just the MIPS convention of returning a value in `v0`.