# Function at 0x8003564C – Bust a Groove 2 (SLUS_011.59)

## 1. C Pseudocode

```c
/*
 * Reads four 2048-byte CD sectors (positions taken from an array of
 * CdlFILE pointers), extracts the first 4 bytes of each sector into a
 * 16-byte table at 0x8008A338, then performs two post-read initialisation
 * steps.  Returns 0.
 */
int FUN_8003564C(void)
{
    /* ---- stack frame (0x38 bytes) ---- */
    /*   sp+0x10 : 2048-byte (or 2340-byte) CD-sector scratch buffer
                   (only the first 4 bytes are ever read back)         */

    /* ---- 1. Wait for the CD-ROM drive to report ready ---- */
    while (CdInit() == 0)          /* 0x80040dfc – Sony PsyQ SDK */
        ;                          /* busy-wait / retry            */

    /* ---- 2. Read 4 sectors, harvest 4 bytes each ---- */
    uint8_t  *dest     = (uint8_t *)0x8008A338;   /* output table      */
    uint32_t *file_ptr = (uint32_t *)0x80056B78;  /* array of 4 CdlFILE*/
    int       i;

    for (i = 0; i < 4; i++) {
        uint8_t *buf = (uint8_t *)(sp + 0x10);    /* local scratch     */

        /* Retry until the drive finishes the sector read.
           0x80040fcc – Sony PsyQ SDK (CD sector read) */
        while (CdSectorRead(buf, (CdlFILE *)file_ptr[i]) == 0)
            ;

        /* Copy the first 4 bytes of the sector into the output table */
        *(uint32_t *)dest = *(uint32_t *)buf;
        dest += 4;
    }

    /* ---- 3. Post-read initialisation ---- */
    FUN_800356F8();              /* game function (purpose unknown)   */

    FUN_800359A0(0x7F, 0x7F);   /* game function, both args = 0x7F   */

    *(uint8_t *)0x8008A332 = 0x7F;  /* flag / ID byte just before the table */

    return 0;
}
```

> **Note on the lwl/lwr / swl/swr pair.** Because `sp` is 4-byte-aligned after the prologue (`-0x38`) and `0x10` is a multiple of 4, `sp+0x10` is 4-byte-aligned. Likewise `0x8008A338` is 4-byte-aligned. The compiler nevertheless emitted the unaligned-load/store idiom; the net effect is identical to a plain `lw` / `sw`. See §4 below.

---

## 2. Globals Touched

| Address | R/W | Probable meaning |
|---|---|---|
| `0x80056B78` | **Read** (4 × 4 bytes = 16 bytes) | Array of four `CdlFILE *` (or `CdlLOC *`) pointers, each identifying a sector to read from the disc. *Guess* – the code loads a pointer, passes it to a CD-read call, and advances by 4 each iteration. |
| `0x8008A332` | **Write** (1 byte) | A status / ID flag byte set to `0x7F` immediately before the 16-byte table. Likely a "table loaded" marker or a track/file identifier. *Guess* |
| `0x8008A338` | **Write** (4 × 4 bytes = 16 bytes) | 16-byte output table: the first 4 bytes of each of the four CD sectors. The exact meaning of those 4 bytes per sector is unknown (could be a hash, a checksum, a track header, a song ID, etc.). *Guess* |

No other globals are read or written. The stack slot `sp+0x10` is purely local (the CD-read scratch buffer).

---

## 3. The Two SDK Loops

### Loop A – `0x80040dfc` (CdInit)

```
jal   0x80040dfc
nop
beqz  v0, 0x80035660      ; retry while v0 == 0
```

| Aspect | Detail |
|---|---|
| **What it waits for** | The CD-ROM controller to finish its power-on / spin-up sequence and report "ready". *Guess* – the call takes no arguments and is retried until it returns non-zero, which matches the documented behaviour of `CdInit()` (returns 1 when the drive is ready, 0 while still initialising). |
| **How many times** | Unbounded – it loops until the drive reports ready. In practice this is a few milliseconds to a couple of seconds after power-on. |
| **Retry condition** | `v0 == 0` (drive not yet ready). |
| **Confirmed / Guess** | The loop structure (retry-while-zero) is **Confirmed** from the code. The identification as `CdInit` is a **Guess** based on the no-argument / return-1-when-ready signature. |

### Loop B – `0x80040fcc` (CD sector read)

```
lw    a1, 0x0(s1)         ; a1 = file_ptr[i]
jal   0x80040fcc          ; read one sector
addiu a0, sp, 0x10       ; a0 = dest buffer (delay slot)
addiu v0, v0, 1
sltiu v0, v0, 2          ; v0 = (v0 < 2) ? 1 : 0
bnez  v0, 0x80035680     ; retry while v0 != 0
```

| Aspect | Detail |
|---|---|
| **What it waits for** | Completion of a single CD sector read. The function returns 0 while the transfer is still in progress (or on error) and 1 when the sector is in the buffer. *Guess* – the retry-while-zero pattern and the (buffer, CdlFILE\*) argument pair are consistent with a non-blocking sector-read wrapper around `CdControl(Cdl_READN, …)`. |
| **How many times** | The *inner* retry loop is unbounded per sector (retries until the read succeeds). The *outer* loop runs exactly **4** times (counter `s0` starts at 3, decrements, loops while ≥ 0). **Confirmed** from `addiu s0,zero,3` / `addiu s0,s0,-1` / `bgez s0,…`. |
| **Retry condition** | SDK returns 0 (sector not yet available / read failed). **Confirmed** from `sltiu v0,v0,2` + `bnez`. |
| **Arguments** | `a0` = `sp+0x10` (destination buffer), `a1` = `*(0x80056B78 + 4*i)` (file/sector pointer). **Confirmed** from the instructions. |

---

## 4. The lwl / lwr / swl / swr at 0x8003569C–0x800356AC

```
lwl   v0, 0x13(sp)      ; load 1 byte  (sp+0x13) → v0[7:0]
lwr   v0, 0x10(sp)      ; load 4 bytes (sp+0x10..0x13) → v0[31:0]
swl   v0, 0x3(s2)       ; store 1 byte  v0[7:0]  → mem[s2+3]
swr   v0, 0x0(s2)       ; store 4 bytes v0[31:0] → mem[s2+0..s2+3]
```

**Why the compiler emitted four instructions instead of `lw`/`sw`:**
The R3000A traps on unaligned `lw`/`sw`. The compiler (or its backend) did not prove that `sp+0x10` and `s2` are 4-byte-aligned at the point of use, so it fell back to the byte-granular `lwl`/`lwr`/`swl`/`swr` idiom, which is always safe. In practice both addresses *are* 4-byte-aligned (`sp` is aligned after `addiu sp,sp,-0x38`; `0x10` and `0x8008A338` are multiples of 4), so the four-instruction sequence is **functionally identical** to a single `lw v0,0x10(sp)` followed by `sw v0,0(s2)`. **Confirmed** (arithmetic on the offsets).

**What they do in context:** they copy the first 32 bits of the freshly-read CD sector (which the SDK placed at `sp+0x10`) into the next 4-byte slot of the output table at `0x8008A338`. **Confirmed** (immediately follows the CD-read loop and precedes `s2 += 4`).

---

## 5. Plain-English Summary

**What the function does.**
It is a **CD-ROM boot / asset-loading routine**. It:

1. Spins until the CD-ROM controller is ready (`CdInit`).
2. Reads **four sectors** from the disc (at positions described by four `CdlFILE`-style pointers stored at `0x80056B78`), retrying each read until the hardware reports success.
3. Extracts the **first 4 bytes of each sector** and packs them into a 16-byte table at `0x8008A338`. (These 4 bytes per sector are likely a small header – a track ID, a checksum, a song pointer, or a level identifier. *Guess*.)
4. Calls two game initialisation functions (`0x800356F8` and `0x800359A0(0x7F, 0x7F)`), then stamps the byte at `0x8008A332` with `0x7F` as a "table is ready" flag. *Guess*
5. Returns **0** (success). **Confirmed** (`move v0, zero` before `jr ra`).

**When it probably runs.**
Early in the game's boot sequence, after the BIOS / PsyQ library has started but before the main game loop – i.e., during the "loading" or title-screen preparation phase when the game first needs data from the CD. *Guess* – the function initialises the CD, reads a small table, and sets a flag; it has no per-frame or per-input logic.

**What it returns.**
Always `0` (v0 is zeroed unconditionally before `jr ra`). There is no error path; if the CD never becomes ready or a sector read never succeeds, the function hangs in an infinite loop. **Confirmed** (no branch to an error exit exists in the code).