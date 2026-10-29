# Verification Pass

## 1. Stores in execution order

Tracing every `sb`/`sh`/`sw` in the order the CPU executes them (delay slots included):

| # | PC | Instruction | Address | Width | Value |
|---|----|-------------|---------|-------|-------|
| 1 | 0x8001FE34 | `sw $zero, -0x45c($v0)` | 0x8005FBA4 | word | 0 |
| 2 | 0x8001FE3C | `sb $zero, -0x49f($v1)` *(delay slot of jal)* | 0x8005FB61 | byte | 0 |
| 3 | 0x8001FE74 | `sb $v0, -0x4b0($v1)` | 0x8005FB50 | byte | rand()%4 (0–3) |
| 4 | 0x8001FE80 | `sb $zero, -0x4af($a0)` | 0x8005FB51 | byte | 0 |
| 5 | 0x8001FE84 | `sb $zero, -0x48f($v0)` | 0x8005FB71 | byte | 0 |
| 6 | 0x8001FE88 | `sb $v1, -0x488($a1)` | 0x8005FB78 | byte | 1 |
| 7–22 | 0x8001FE90 (×16) | `sb $zero, ($v0)` | 0x8005FB79 … 0x8005FB88 | byte | 0 |
| 23 | 0x8001FEAC | `sb $zero, -0x384($v0)` | 0x8005FC7C | byte | 0 |
| 24 | 0x8001FEBC | `sb $zero, -0x442($v0)` | 0x8005FBBE | byte | 0 |
| 25 | 0x8001FEC4 | `sb $zero, -0x428($v1)` | 0x8005FBD8 | byte | 0 |
| 26 | 0x8001FECC | `sw $zero, -0x470($t0)` | 0x8005FB90 | word | 0 |
| 27 | 0x8001FED0 | `sb $zero, -0x444($t1)` | 0x8005FBBC | byte | 0 |
| 28 | 0x8001FED4 | `sw $v0, 4($a0)` | 0x8005FB94 | word | 2 |
| 29 | 0x8001FEDC | `sb $zero, 1($v1)` | 0x8005FBBD | byte | 0 |
| 30 | 0x8001FEE4 | `sh $zero, -0x4aa($v0)` | 0x8005FB56 | halfword | 0 |
| 31 | 0x8001FEE8 | `sb $zero, -0x4b4($v1)` | 0x8005FB4C | byte | 0 |

My C code writes each of these exactly once, in this order. ✓ No corrections needed.

## 2. Loop

```
8001FE48  addiu   $a2, $zero, 1          ← delay slot of bgez, ALWAYS executes → a2 = 1
...
8001FE8C  addu    $v0, $a2, $a3          ; v0 = a2 + 0x8005FB78
8001FE90  sb      $zero, ($v0)
8001FE94  addiu   $a2, $a2, 1            ; a2++
8001FE98  sltiu   $v0, $a2, 0x11         ; v0 = (a2 < 17)  [unsigned compare]
8001FE9C  bnez    $v0, 0x8001fe90        ; loop while a2 < 17
8001FEA0  addu    $v0, $a2, $a3          ← delay slot of bnez (last iteration, value discarded)
```

- **Start:** a2 = 1
- **Increment:** a2 += 1 each iteration
- **Exit test:** `sltiu` → unsigned; loop continues while a2 < 17
- **Counter values at store:** 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16
- **Addresses:** 0x8005FB78+1 = 0x8005FB79 … 0x8005FB78+16 = 0x8005FB88
- **Iterations:** 16 ✓

## 3. Conditions

**Branch at 0x8001FE44:**
```
8001FE44  bgez    $v1, 0x8001fe50
```
- v1 ≥ 0 → jump to 0x8001FE50 (skip the `+3` correction). **Always taken** because `rand()` ≥ 0.
- v1 < 0 → fall through to `addiu $v0, $v1, 3`. **Never taken.**

**Branch at 0x8001FE9C:**
```
8001FE98  sltiu   $v0, $a2, 0x11
8001FE9C  bnez    $v0, 0x8001fe90
```
- a2 < 17 → loop continues.
- a2 = 17 (unsigned) → v0 = 0 → branch not taken → exit.

No other branches in the function. ✓

## 4. Return value

Tracing v0 to `jr $ra` at 0x8001FEEC:

```
8001FED8  lui     $v0, 0x8006            ; v0 = 0x80060000
8001FEDC  sb      $zero, 1($v1)          ; uses v1, not v0
8001FEE0  lui     $v1, 0x8006            ; uses v1
8001FEE4  sh      $zero, -0x4aa($v0)     ; uses v0 as base addr (0x8005FB56), does NOT modify v0
8001FEE8  sb      $zero, -0x4b4($v1)     ; uses v1
8001FEEC  jr      $ra
8001FEF0  addiu   $sp, $sp, 0x18         ; delay slot – stack cleanup only
```

**v0 at return = 0x80060000** (leftover from `lui`). This is not a meaningful return value. The function is **void**. ✓

## 5. Constants

| Constant | Where | Meaning |
|----------|-------|---------|
| `3` | `addiu $v0, $v1, 3` | Correction for C-style `% 4` on negative operands (round-toward-zero). Never executed since rand() ≥ 0. |
| `1` | `addiu $v1, $zero, 1` | Stored at 0x8005FB78. Count = 1. |
| `2` | `addiu $v0, $zero, 2` | Stored at 0x8005FB94. Mode/state = 2. |
| `0x11` (17) | `sltiu $v0, $a2, 0x11` | Loop bound: a2 < 17 → 16 iterations. |

No bit masks. ✓

## 6. Calls

One call: `jal 0x8004b5dc` → `rand()`.

Arguments: **none** (rand takes no arguments). a0–a3 are not set before the call. The delay slot (`sb $zero, 0x8005FB61`) is a store, not an argument. ✓

---

# Corrected Full Answer

*(No corrections were needed; all claims in the original answer are confirmed. The answer below is the verified version.)*

---

## 1. Complete list of global RAM writes (execution order)

| # | Address | Width | Value | PC |
|---|---------|-------|-------|----|
| 1 | 0x8005FBA4 | word (4 B) | 0 | 0x8001FE34 |
| 2 | 0x8005FB61 | byte (1 B) | 0 | 0x8001FE3C (delay slot of jal) |
| 3 | 0x8005FB50 | byte (1 B) | rand() % 4 ∈ {0,1,2,3} | 0x8001FE74 |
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

All **Confirmed**.

---

## 2. The instruction at 0x8001FE74 and the bgez/addiu/sra/sll/subu sequence

**Value stored (Confirmed):** `rand() % 4`, a value in {0, 1, 2, 3}, stored as one byte at 0x8005FB50.

**Why the sequence exists (Confirmed as C idiom):**

```
8001FE40  move    $v1, $v0              ; v1 = rand()  (≥ 0)
8001FE44  bgez    $v1, 0x8001fe50      ; if v1 ≥ 0 → skip correction
8001FE48  addiu   $a2, $zero, 1        ; [delay slot – always runs] a2 = 1
8001FE4C  addiu   $v0, $v1, 3          ; v0 = v1 + 3   (only if v1 < 0)
8001FE60  sra     $v0, $v0, 2         ; v0 = v0 ÷ 4  (arithmetic shift, sign-extending)
8001FE64  sll     $v0, $v0, 2         ; v0 = (v0 ÷ 4) × 4  (round to multiple of 4)
8001FE68  subu    $v0, $v1, $v0       ; v0 = v1 − (v1÷4×4) = v1 mod 4
8001FE74  sb      $v0, 0x8005FB50     ; store the remainder
```

This is the compiler expansion of **C `x % 4` with truncation-toward-zero**. The `bgez`/`addiu 3` pair adds 3 to a negative dividend so that `sra` (which rounds toward −∞) produces a quotient that, when subtracted, gives a remainder in [−3, 0] rather than [−3, +3]. Since `rand()` is guaranteed non-negative, the correction is dead code, but the compiler emits it for full C conformance.

The `addiu $a2, $zero, 1` in the delay slot is **unrelated** to the modulo; it unconditionally sets the loop counter to 1. **Confirmed.**

---

## 3. The loop at 0x8001FE8C – 0x8001FEA0

```
8001FE8C  addu    $v0, $a2, $a3       ; v0 = a2 + 0x8005FB78
8001FE90  sb      $zero, ($v0)        ; *(0x8005FB78 + a2) = 0
8001FE94  addiu   $a2, $a2, 1         ; a2++
8001FE98  sltiu   $v0, $a2, 0x11      ; v0 = (a2 < 17)  [unsigned]
8001FE9C  bnez    $v0, 0x8001fe90     ; loop while a2 < 17
8001FEA0  addu    $v0, $a2, $a3       ; [delay slot of last bnez, discarded]
```

- **Counter start:** a2 = 1 (set in the delay slot of `bgez` at 0x8001FE48). **Confirmed.**
- **Increment:** +1 per iteration.
- **Exit test:** unsigned `a2 < 17`; exits when a2 = 17.
- **Counter values at each store:** 1, 2, 3, …, 16.
- **Addresses written:** 0x8005FB79, 0x8005FB7A, …, 0x8005FB88.
- **Value:** 0 (byte).
- **Iterations:** 16. **Confirmed.**

The loop zero-clears the 16-byte array immediately after the count byte at 0x8005FB78.

---

## 4. Equivalent C code

```c
/* All globals in the 0x8005FB4C – 0x8005FC7C range.
   Names are neutral placeholders (Guess). */

static unsigned char  g_flag_4C;       /* 0x8005FB4C */
static unsigned char  g_random_50;     /* 0x8005FB50 */
static unsigned char  g_flag_51;       /* 0x8005FB51 */
static unsigned short g_counter_56;    /* 0x8005FB56 */
static unsigned char  g_flag_61;       /* 0x8005FB61 */
static unsigned char  g_flag_71;       /* 0x8005FB71 */
static unsigned char  g_array_count;   /* 0x8005FB78 */
static unsigned char  g_array[16];     /* 0x8005FB79 .. 0x8005FB88 */
static int            g_ptr_90;        /* 0x8005FB90 */
static int            g_mode_94;       /* 0x8005FB94 */
static unsigned char  g_flag_BC;       /* 0x8005FBBC */
static unsigned char  g_flag_BD;       /* 0x8005FBBD */
static unsigned char  g_flag_BE;       /* 0x8005FBBE */
static unsigned char  g_flag_D8;       /* 0x8005FBD8 */
static int            g_ptr_A4;        /* 0x8005FBA4 */
static unsigned char  g_flag_7C;       /* 0x8005FC7C */

void FUN_8001FE24(void)
{
    /* Stores in exact execution order: */

    g_ptr_A4 = 0;                          /* 0x8005FBA4, word   */
    g_flag_61 = 0;                         /* 0x8005FB61, byte   (delay slot of jal) */

    int rnd = rand();                      /* call at 0x8004B5DC */

    /* C idiom for rnd % 4 (truncation toward zero).
       The "if (rnd < 0) rnd += 3" branch is never taken
       because rand() >= 0.                    */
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

Every global from section 1 appears exactly once in the C, in execution order. **Confirmed** for addresses, widths, values, and order; **Guess** for names.

---

## 5. Plain-English explanation and game-context guess

**What the function does (Confirmed):**
It is a one-shot **initialisation / reset routine**. It calls `rand()` once, stores the result modulo 4 into a single byte, and then zeroes or sets roughly 30 other bytes/words spread across a ~0x130-byte region of RAM (0x8005FB4C – 0x8005FC7C). One field is set to the constant 2, a 16-byte array is cleared with its count set to 1, and a halfword counter is zeroed. The function returns void (v0 at `jr $ra` is 0x80060000, a leftover from address computation, not a meaningful return).

**What the values likely mean for Bust a Groove 2 (Guess):**

| Field | Value | Likely meaning |
|-------|-------|----------------|
| `g_random_50` | 0–3 | A **random starting direction** (up / down / left / right) or a **random character / weapon slot** chosen at the start of a round. In a beat-'em-up, picking one of four directions is a common "spawn facing" or "starting lane" choice. |
| `g_array_count` + `g_array[16]` | 1, then 16 × 0 | A small **item / effect queue** (e.g. active pickups, combo steps, or enemy-bullet slots) reset to "one empty slot" at the start of play. |
| `g_mode_94` | 2 | A **game mode, difficulty, or state-machine index** (e.g. "normal play" = 2). |
| `g_counter_56` | 0 (halfword) | A **frame or tick counter** for some timed effect (combo timer, invincibility window, etc.). |
| All other fields | 0 | Flags / pointers cleared so the next round starts from a clean slate. |

Overall, this function is most plausibly the **"start a new round / reset player state"** call: it picks a random initial direction or character, clears the item queue, sets the mode, and zeroes every other state variable so no data leaks from the previous round. **Guess** throughout this table; the code itself only confirms the stores, not their semantic role.