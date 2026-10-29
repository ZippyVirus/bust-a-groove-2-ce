# Reverse Engineering: `FUN_80035760` (Bust a Groove 2)

## 1. C Pseudocode

```c
/*
 * Globals (all in the 0x8008A338–0x8008A35D block):
 *   0x8008A338  g_toc_table[4]     – 4 × 4-byte track-start LSN entries
 *   0x8008A348  g_cached_flag      – halfword, bit-0 of the "flag" argument
 *   0x8008A34C  g_cached_lsn       – word, 24-bit LSN result
 *   0x8008A350  g_drive_status     – halfword, -1 when drive is ready
 *   0x8008A354  g_reserved         – word, always cleared to 0 here
 *   0x8008A358  g_lsn_high         – word, intermediate then final LSN
 *   0x8008A35D  g_cached_idx_lo3   – byte, low 3 bits of track_index
 */

int cd_get_track_lsn(int track_index, int flag)
{
    /* ---- validation ---- */
    if (track_index >= 0x20)                        /* Confirmed: slti + beqz */
        return -1;

    if (g_drive_status != -1)                       /* Confirmed: lh + beq */
        return -1;

    /* ---- local buffers on the stack ---- */
    unsigned char buf_d[2];   /* sp+0x10 */
    unsigned char buf_e[1];   /* sp+0x18 */

    /* ---- pause / standby the drive ---- */
    sdk_drive_control(0xB, 0, 0);                   /* Confirmed: jal 0x80043F5C */

    /* ---- query TOC / track descriptor ---- */
    buf_d[0] = 1;
    buf_d[1] = (unsigned char)(track_index & 7);
    g_cached_idx_lo3 = (unsigned char)(track_index & 7);  /* delay-slot store */
    sdk_drive_query(0xD, buf_d, 0);                 /* Confirmed: jal 0x800441CC */

    /* ---- set drive parameter (0xC8) ---- */
    buf_e[0] = 0xC8;                                /* delay-slot store */
    sdk_drive_query(0xE, buf_e, 0);                 /* Confirmed: jal 0x800441CC */

    /* ---- read the track's start LSN (poll until ready) ---- */
    int idx = track_index / 8;                       /* round-toward-zero, Confirmed */
    do {
        sdk_drive_query(0x1B, &g_toc_table[idx], 0); /* Confirmed: jal 0x800441CC */
    } while (/* v0 == 0 */ 0);                       /* Confirmed: beqz loop */

    /* ---- resume / active the drive ---- */
    sdk_drive_control(0xC, 0, 0);                   /* Confirmed: jal 0x80043F5C */

    /* ---- cache results ---- */
    g_drive_status = (short)track_index;            /* Confirmed: sh to 0x8008A350 */
    g_cached_flag  = (short)(flag & 1);             /* Confirmed: sh to 0x8008A348 */

    /* Build 24-bit LSN from three bytes of the table entry:
       byte0 → bits 16-23, byte1 → bits 8-15, byte2 → bits 0-7 */
    unsigned int lsn =
        ((unsigned)g_toc_table[idx][0] << 16) |
        ((unsigned)g_toc_table[idx][1] <<  8) |
        ((unsigned)g_toc_table[idx][2]);

    g_lsn_high   = lsn;                             /* Confirmed: sw to 0x8008A358 */
    g_reserved   = 0;                               /* Confirmed: sw zero to 0x8008A354 */
    g_cached_lsn = lsn;                             /* Confirmed: sw to 0x8008A34C */

    return 0;                                       /* Confirmed: v0 = 0 at 0x80035880 */
}
```

> **Note on the loop:** `s0` (the original `flag` argument) is clobbered by `sll s0, v0, 2` inside the loop. Because `s1` is unchanged, the value re-computed each iteration is identical, so the later use of `s0` at `0x80035858` still yields `(track_index / 8) * 4`. This is a compiler quirk, not a bug.

---

## 2. Global Variables Touched

| Address | Size | Probable meaning | Confidence |
|---|---|---|---|
| `0x8008A338` | 16 B (4 × 4) | **TOC / track-start LSN table** – each 4-byte entry holds the 24-bit starting LSN of a track (bytes 0-2 used, byte 3 ignored). | Guess |
| `0x8008A348` | 2 B | **Cached flag bit** – stores `flag & 1` for later use by other code. | Guess |
| `0x8008A34C` | 4 B | **Cached LSN** – the resolved 24-bit track-start LSN, kept for callers. | Confirmed (written) / Guess (purpose) |
| `0x8008A350` | 2 B | **Drive status / last index** – `-1` (0xFFFF) means "drive ready / uninitialised"; after a successful call it holds the `track_index`. | Confirmed (value) / Guess (name) |
| `0x8008A354` | 4 B | **Cleared to 0** every successful call; likely a "dirty" or "pending" flag. | Confirmed (written 0) / Guess (purpose) |
| `0x8008A358` | 4 B | **LSN intermediate / mirror** – first written with the low 16 bits, then overwritten with the full 24-bit LSN. | Confirmed (written) / Guess (purpose) |
| `0x8008A35D` | 1 B | **Cached low-3-bits of track_index** (`track_index & 7`). | Confirmed (written) / Guess (purpose) |

---

## 3. SDK Functions and Command Codes

### `0x80043F5C` – drive state control (2 meaningful args, 3rd ignored)

| Call site | a0 (cmd) | a1 | a2 | Meaning |
|---|---|---|---|---|
| `0x800357B8` | **0xB** | 0 | 0 | **Pause / Standby** the CD drive (stop the spindle so the TOC can be read). *Guess* |
| `0x80035840` | **0xC** | 0 | 0 | **Active / Resume** the CD drive after the query is done. *Guess* |

The 0xB / 0xC pair is the classic "pause → query → resume" idiom seen in PS1 CD code. *Guess* (the exact SDK symbol name is not recoverable from the disassembly alone; the behavioural pairing is Confirmed).

### `0x800441CC` – drive data / status query (cmd, buffer*, flag)

| Call site | a0 (cmd) | a1 (buffer) | a2 | Meaning |
|---|---|---|---|---|
| `0x800357E0` | **0xD** | `sp+0x10` = `{1, idx&7}` | 0 | **Query TOC / track descriptor** – the game pre-fills the buffer with a sub-select (`1`) and a track sub-index (`idx & 7`). *Guess* |
| `0x800357F8` | **0xE** | `sp+0x18` = `{0xC8}` | 0 | **Set a drive parameter** – `0xC8` (200 decimal) is pre-loaded into the buffer. Likely a timeout, pre-read sector count, or mode. *Guess* |
| `0x8003582C` | **0x1B** | `&g_toc_table[idx]` | 0 | **Read a specific track's start LSN** into the table entry. Polled in a loop until the drive returns non-zero (ready). *Guess* |

### Value `0xC8` (200 decimal)

Stored as a single byte into the query buffer before the `0xE` call. Most plausible interpretations: *Guess*
- A **timeout** in some unit (e.g. 200 ms, or 200 × 4 ms = 800 ms).
- A **pre-read / buffer depth** in sectors.
- A **mode or speed flag** specific to the game's CD driver.

It is *not* passed as a register argument; it is written into the buffer in the branch-delay slot, so the SDK function reads it from memory. *Confirmed* (mechanism) / *Guess* (semantics).

---

## 4. Plain-English Summary

**What the function does:**
Given a track index (0 – 31) and a one-bit flag, it asks the PS1 CD drive for the **starting Logical Sector Number (LSN)** of that track. It pauses the drive, issues a sequence of low-level drive queries (TOC select → parameter set → read track LSN), polls until the drive reports the LSN is available, resumes the drive, and caches the result in a block of global variables for other parts of the game to read. *Guess* (the "track index → LSN" interpretation; the mechanism is Confirmed).

**Arguments:**
- `a0` / `track_index` (0 – 31): selects which track (or sub-track) to look up. Bits 0-2 (`& 7`) are a sub-select passed to the drive; bits 3-4 (`/ 8`) index into the 4-entry TOC table. *Confirmed* (bit usage) / *Guess* (naming).
- `a1` / `flag`: only bit 0 is used; cached to `0x8008A348` for other code. *Confirmed* (only bit 0 read) / *Guess* (purpose).

**Return value:**
- **0** on success (v0 is explicitly zeroed at `0x80035880` and never re-written before `jr ra`). *Confirmed*
- **−1** (0xFFFFFFFF) on failure (index ≥ 32, or drive not ready). *Confirmed*

---

## 5. The `bgez / addiu 7 / sra 3` Sequence (0x80035810 – 0x80035820)

```
80035810  bgez    s1, 0x8003581C     ; if s1 >= 0, skip the adjustment
80035814  move    v0, s1             ; delay slot (always executes)
80035818  addiu   v0, s1, 7          ; v0 = s1 + 7   (only when s1 < 0)
8003581C  (fall-through)
80035820  sra     v0, v0, 3          ; v0 = v0 >> 3  (arithmetic shift)
```

**What it computes:** `track_index / 8` with **round-toward-zero** semantics (C integer division).

| Input | Path | Arithmetic | Result |
|---|---|---|---|
| `s1 = 0 … 31` | `bgez` taken → skip addiu | `s1 >> 3` | `0,0,0,0, 1,1,1,1, 2,2,2,2, 3,3,3,3, …` |
| `s1 = −1` | `bgez` not taken | `(−1+7) >> 3 = 6 >> 3` | `0` |
| `s1 = −8` | `bgez` not taken | `(−8+7) >> 3 = (−1) >> 3` | `−1` |

**Why the compiler emits it:**
- MIPS R3000 has no fast integer divide; for a power-of-2 divisor the compiler uses a shift. *Confirmed*
- `sra` (arithmetic shift right) implements **floor** division, which matches C for non-negative operands but **not** for negative ones (C truncates toward zero). *Confirmed*
- The `addiu 7` (i.e. `+ (divisor−1)`) before the shift converts the floor result into a round-toward-zero result for negative operands. This is the standard GCC/PSX-compiler idiom for `x / 8` when `x` might be negative. *Confirmed*
- The `bgez` guard avoids adding 7 when the value is already non-negative, saving one cycle in the common case. *Confirmed*

---

## 6. Input Limitations

| Constraint | Where enforced | Confidence |
|---|---|---|
| `track_index` must be **< 32** (0 – 31). Values ≥ 0x20 cause an immediate `return −1`. | `slti v0, s1, 0x20` + `beqz` at `0x80035774/0x8003578C` | **Confirmed** |
| The halfword at `0x8008A350` must be **−1** (0xFFFF) before the function proceeds; otherwise `return −1`. This acts as a "drive not yet initialised" guard. | `lh` + `beq` at `0x80035798/0x800357A0` | **Confirmed** |
| `track_index` is assumed **non-negative** in practice. If it were negative, `track_index / 8` could be −1, giving a table pointer *before* `0x8008A338` (e.g. `0x8008A334`), and `track_index & 7` would be a large unsigned byte. The code does not guard against this. | `bgez` at `0x80035810` handles the arithmetic but does **not** reject the value | **Confirmed** (no guard) / **Guess** (would cause out-of-bounds access) |
| `flag` is only used as `flag & 1`; all other bits are discarded. | `andi s3, s0, 1` at `0x80035800` | **Confirmed** |
| The TOC table at `0x8008A338` must contain **at least 4 valid 4-byte entries** (indices 0-3, since `track_index/8` ranges 0-3). If the drive does not fill them, the `0x1B` poll loop spins indefinitely. | Loop at `0x80035810`–`0x80035834` | **Confirmed** (loop structure) / **Guess** (infinite-spin risk) |
| The function is **not re-entrant**: it writes to ~8 global variables in the `0x8008A338`–`0x8008A35D` block and to the stack. | All `sw`/`sh`/`sb` to fixed addresses | **Confirmed** |