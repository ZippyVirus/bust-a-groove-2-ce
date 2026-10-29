# Analysis of FUN_8001FE24 (0x8001FE24 – 0x8001FEF0)

## 1. Complete list of global RAM writes

| # | Address | Width | Value | Instruction |
|---|---------|-------|-------|-------------|
| 1 | 0x8005FBA4 | word (4 B) | 0 | 0x8001FE34 |
| 2 | 0x8005FB61 | byte (1 B) | 0 | 0x8001FE3C (delay slot of jal) |
| 3 | 0x8005FB50 | byte (1 B) | rand() % 4 (value 0–3) | 0x8001FE74 |
| 4 | 0x8005FB51 | byte (1 B) | 0 | 0x8001FE80 |
| 5 | 0x8005FB71 | byte (1 B) | 0 | 0x8001FE84 |
| 6 | 0x8005FB78 | byte (1 B) | 1 | 0x8001FE88 |
| 7 | 0x8005FB79 | byte (1 B) | 0 | loop iter 1 |
| 8 | 0x8005FB7A | byte (1 B) | 0 | loop iter 2 |
| 9 | 0x8005FB7B | byte (1 B) | 0 | loop iter 3 |
| 10 | 0x8005FB7C | byte (1 B) | 0 | loop iter 4 |
| 11 | 0x8005FB7D | byte (1 B) | 0 | loop iter 5 |
| 12 | 0x8005FB7E | byte (1 B) | 0 | loop iter 6 |
| 13 | 0x8005FB7F | byte (1 B) | 0 | loop iter 7 |
| 14 | 0x8005FB80 | byte (1 B) | 0 | loop iter 8 |
| 15 | 0x8005FB81 | byte (1 B) | 0 | loop iter 9 |
| 16 | 0x8005FB82 | byte (1 B) | 0 | loop iter 10 |
| 17 | 0x8005FB83 | byte (1 B) | 0 | loop iter 11 |
| 18 | 0x8005FB84 | byte (1 B) | 0 | loop iter 12 |
| 19 | 0x8005FB85 | byte (1 B) | 0 | loop iter 13 |
| 20 | 0x8005FB86 | byte (1 B) | 0 | loop iter 14 |
| 21 | 0x8005FB87 | byte (1 B) | 0 | loop iter 15 |
| 22 | 0x8005FB88 | byte (1 B) | 0 | loop iter 16 |
| 23 | 0x8005FC7C | byte (1 B) | 0 | 0x8001FEAC |
| 24 | 0x8005FBBE | byte (1 B) | 0 | 0x8001FEBC |
| 25 | 0x8005FBD8 | byte (1 B) | 0 | 0x8001FEC4 |
| 26 | 0x8005FB90 | word (4 B) | 0 | 0x8001FECC |
| 27 | 0x8005FBBC | byte (1 B) | 0 | 0x8001FED0 |
| 28 | 0x8005FB94 | word (4 B) | 2 | 0x8001FED4 |
| 29 | 0x8005FBBD | byte (1 B) | 0 | 0x8001FEDC |
| 30 | 0x8005FB56 | halfword (2 B) | 0 | 0x8001FEE4 |
| 31 | 0x8005FB4C | byte (1 B) | 0 | 0x8001FEE8 |

All **Confirmed** (directly from the disassembly and resolved addresses).

---

## 2. The instruction at 0x8001FE74 and the bgez/addiu/sra/sll/subu sequence

**Value stored (Confirmed):** `rand() % 4`, i.e. a value in {0, 1, 2, 3}, stored as a single byte at 0x8005FB50.

**Why the sequence exists (Confirmed as idiom, Guess as intent):**

```
8001FE40  move    $v1, $v0              ; v1 = rand()  (always ≥ 0)
8001FE44  bgez    $v1, 0x8001fe50      ; if v1 ≥ 0 → skip the addiu
8001FE48  addiu   $a2, $zero, 1        ; [delay slot – ALWAYS executes] a2 = 1
8001FE4C  addiu   $v0, $v1, 3          ; v0 = v1 + 3   (only if v1 < 0)
8001FE60  sra     $v0, $v0, 2         ; v0 = v0 ÷ 4  (arithmetic shift)
8001FE64  sll     $v0, $v0, 2         ; v0 = (v0 ÷ 4) × 4
8001FE68  subu    $v0, $v1, $v0       ; v0 = v1 − (v1÷4×4) = v1 mod 4
8001FE74  sb      $v0, 0x8005FB50     ; store the remainder
```

This is the standard C compiler expansion of **`x % 4` with truncation-toward-zero semantics**. The `bgez`/`addiu 3` pair corrects the dividend when it is negative so that the arithmetic right-shift (`sra`) rounds toward zero rather than toward −∞. Because `rand()` is documented to return a non-negative int, the `addiu 3` path is **never taken** in practice, but the compiler still emits it for full C conformance. The `sra`+`sll` pair computes "round down to the nearest multiple of 4," and the final `subu` extracts the remainder.

The `addiu $a2, $zero, 1` in the delay slot is **unrelated** to the modulo; it always executes and sets the loop counter to 1 (see task 3).

---

## 3. The loop at 0x8001FE8C – 0x8001FEA0

```
8001FE8C  addu    $v0, $a2, $a3       ; v0 = a2 + 0x8005FB78
8001FE90  sb      $zero, ($v0)        ; *(char*)(0x8005FB78 + a2) = 0
8001FE94  addiu   $a2, $a2, 1         ; a2++
8001FE98  sltiu   $v0, $a2, 0x11      ; v0 = (a2 < 17)
8001FE9C  bnez    $v0, 0x8001fe90     ; loop while a2 < 17
8001FEA0  addu    $v0, $a2, $a3       ; [delay slot, value discarded]
```

- **Starting value of `a2`:** 1 (set in the delay slot at 0x8001FE48). **Confirmed.**
- **Addresses written:** 0x8005FB78 + 1 = **0x8005FB79** through 0x8005FB78 + 16 = **0x8005FB88**. **Confirmed.**
- **Value written:** 0 (byte). **Confirmed.**
- **Iteration count:** a2 runs 1, 2, …, 16 → **16 iterations**. **Confirmed.**

The loop zero-clears the 16-byte array immediately following the count byte at 0x8005FB78.

---

## 4. Equivalent C code

```c
#include <stdlib.h>

/* All globals are in the 0x8005FB4C – 0x8005FC7C range.
   Names are neutral placeholders (Guess). */

static unsigned char g_flag_4C;       /* 0x8005FB4C */
static unsigned char g_random_50;     /* 0x8005FB50 */
static unsigned char g_flag_51;       /* 0x8005FB51 */
static unsigned short g_counter_56;   /* 0x8005FB56 */
static unsigned char g_flag_61;       /* 0x8005FB61 */
static unsigned char g_flag_71;       /* 0x8005FB71 */
static unsigned char g_array_count;   /* 0x8005FB78 */
static unsigned char g_array[16];     /* 0x8005FB79 .. 0x8005FB88 */
static int           g_ptr_90;        /* 0x8005FB90 */
static int           g_mode_94;       /* 0x8005FB94 */
static unsigned char g_flag_BC;       /* 0x8005FBBC */
static unsigned char g_flag_BD;       /* 0x8005FBBD */
static unsigned char g_flag_BE;       /* 0x8005FBBE */
static unsigned char g_flag_D8;       /* 0x8005FBD8 */
static int           g_ptr_A4;        /* 0x8005FBA4 */
static unsigned char g_flag_7C;       /* 0x8005FC7C */

void FUN_8001FE24(void)
{
    /* --- stores in exact execution order --- */

    g_ptr_A4 = 0;                          /* 0x8005FBA4, word   */
    g_flag_61 = 0;                         /* 0x8005FB61, byte   (delay slot of jal) */

    int rnd = rand();                      /* call at 0x8004B5DC */

    /* C idiom for rnd % 4 (truncation toward zero);
       the "if (rnd < 0) rnd += 3" branch is never taken
       because rand() ≥ 0.                     */
    int t = rnd;
    if (t < 0) t += 3;
    int rem = rnd - ((t >> 2) << 2);       /* == rnd % 4 */

    g_random_50 = (unsigned char)rem;      /* 0x8005FB50, byte   */
    g_flag_51   = 0;                       /* 0x8005FB51, byte   */
    g_flag_71   = 0;                       /* 0x8005FB71, byte   */
    g_array_count = 1;                     /* 0x8005FB78, byte   */

    for (int i = 1; i < 0x11; i++)         /* 16 iterations      */
        g_array[i - 1] = 0;               /* 0x8005FB79..FB88   */

    g_flag_7C = 0;                         /* 0x8005FC7C, byte   */
    g_flag_BE = 0;                         /* 0x8005FBBE, byte   */
    g_flag_D8 = 0;                         /* 0x8005FBD8, byte   */
    g_ptr_90  = 0;                         /* 0x8005FB90, word   */
    g_flag_BC = 0;                         /* 0x8005FBBC, byte   */
    g_mode_94 = 2;                         /* 0x8005FB94, word   */
    g_flag_BD = 0;                         /* 0x8005FBBD, byte   */
    g_counter_56 = 0;                      /* 0x8005FB56, halfword */
    g_flag_4C   = 0;                       /* 0x8005FB4C, byte   */
}
```

Every global listed in section 1 appears exactly once in the C (the 16 array elements are written in the loop). **Confirmed** for the addresses, widths, and values; **Guess** for the names.

---

## 5. Plain-English explanation and game-context guess

**What the function does (Confirmed):**
It is a one-shot **initialisation / reset routine**. It calls `rand()` once, stores the result modulo 4 into a single byte, and then zeroes out roughly 30 other bytes/words spread across a ~0x130-byte region of RAM (0x8005FB4C – 0x8005FC7C). One of those fields is set to the constant 2, and a 16-byte array is cleared with its count set to 1. It does not return a value (the return path is `jr $ra` with no meaningful `v0`).

**What the values likely mean for Bust a Groove 2 (Guess):**

| Field | Value | Likely meaning |
|-------|-------|----------------|
| `g_random_50` | 0–3 | A **random starting direction** (up / down / left / right) or a **random character / weapon slot** chosen at the start of a round or stage. In a beat-'em-up, picking one of four directions is a common "spawn facing" or "starting lane" choice. |
| `g_array_count` + `g_array[16]` | 1, then 16 × 0 | A small **item / effect queue** (e.g. active pickups, combo steps, or enemy-bullet slots) that is reset to "one empty slot" at the start of play. |
| `g_mode_94` | 2 | A **game mode, difficulty, or state-machine index** (e.g. "normal play" = 2). |
| All other fields | 0 | Flags / counters / pointers cleared so the next round starts from a clean slate. |

Overall, this function is most plausibly the **"start a new round / reset player state"** call: it picks a random initial direction or character, clears the item queue, sets the mode, and zeroes every other state variable so no data leaks from the previous round. **Guess** throughout this table; the code itself only confirms the stores, not their semantic role.