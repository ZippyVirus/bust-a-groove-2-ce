# Analysis of FUN_8001FE24 (Bust a Groove 2)

## 1. Complete list of global RAM writes (execution order)

| # | PC | Address | Width | Value | Notes |
|---|---|---|---|---|---|
| 1 | 0x8001FE34 | **0x8005FBA4** | word (4 B) | 0 | `sw $zero` |
| 2 | 0x8001FE3C | **0x8005FB61** | byte (1 B) | 0 | delay-slot of `jal` |
| 3 | 0x8001FE74 | **0x8005FB50** | byte (1 B) | `rand() % 4` → {0,1,2,3} | see §2 |
| 4 | 0x8001FE80 | **0x8005FB51** | byte (1 B) | 0 | |
| 5 | 0x8001FE84 | **0x8005FB71** | byte (1 B) | 0 | |
| 6 | 0x8001FE88 | **0x8005FB78** | byte (1 B) | 1 | |
| 7 | 0x8001FE90 ×16 | **0x8005FB79 – 0x8005FB88** | byte (1 B each) | 0 | loop, see §3 |
| 8 | 0x8001FEAC | **0x8005FC7C** | byte (1 B) | 0 | |
| 9 | 0x8001FEBC | **0x8005FBBE** | byte (1 B) | 0 | |
| 10 | 0x8001FEC4 | **0x8005FBD8** | byte (1 B) | 0 | |
| 11 | 0x8001FECC | **0x8005FB90** | word (4 B) | 0 | |
| 12 | 0x8001FED0 | **0x8005FBBC** | byte (1 B) | 0 | |
| 13 | 0x8001FED4 | **0x8005FB94** | word (4 B) | 2 | |
| 14 | 0x8001FEDC | **0x8005FBBD** | byte (1 B) | 0 | |
| 15 | 0x8001FEE4 | **0x8005FB56** | halfword (2 B) | 0 | |
| 16 | 0x8001FEE8 | **0x8005FB4C** | byte (1 B) | 0 | |

All claims **Confirmed** (directly from the `sw`/`sh`/`sb` instructions and the resolved addresses).

---

## 2. The `bgez / addiu 3 / sra / sll / subu` sequence (0x8001FE44–0x8001FE68)

**Confirmed** (arithmetic follows directly from the instructions):

```
$v1 = rand()              ; R ≥ 0  (given)
bgez $v1, →FE50           ; R ≥ 0 → taken (always, per problem statement)
  delay: $a2 = 1          ; (always executes)
  [not-taken path:] $v0 = R + 3
; --- both paths converge at FE50 ---
$v0 = $v0 >> 2            ; arithmetic shift right by 2
$v0 = $v0 << 2            ; shift left by 2
$v0 = $v1 - $v0           ; R - (X >> 2 << 2),  where X = R or R+3
```

This is the classic C-compiler idiom for **`R % 4` with truncation-toward-zero** (i.e. C's `%` operator), implemented without a hardware divide:

| R (signed) | X used | X>>2<<2 | R − (X>>2<<2) | C: R%4 |
|---|---|---|---|---|
| 0…3 | R | 0 | 0…3 | 0…3 |
| 4…7 | R | 4 | 0…3 | 0…3 |
| −1 | 2 | 0 | −1 | −1 |
| −5 | −2 | −4 | −1 | −1 |
| −8 | −5 | −8 | 0 | 0 |

The `+3` correction in the negative path is the standard `(2ⁿ−1)` bias that makes the arithmetic shift round toward zero rather than toward −∞. Because the problem statement guarantees `rand() ≥ 0`, the `bgez` is **always taken**, the `+3` path is dead defensive code, and the stored value is simply **`rand() % 4` ∈ {0, 1, 2, 3}**.

The value written at **0x8005FB50** is therefore a byte in the range 0–3. **Confirmed** (arithmetic). Its game meaning is a **Guess** (see §5).

---

## 3. The loop at 0x8001FE8C–0x8001FEA0

**Confirmed** (traced directly):

```
$a2 = 1                  ; set in bgez delay slot
$a3 = 0x8005FB78

loop (16 iterations):
    addr = $a3 + $a2     ; 0x8005FB78 + $a2
    *addr = 0            ; sb $zero
    $a2++
    if ($a2 < 0x11) goto loop     ; sltiu + bnez
```

| Iteration | $a2 (in) | Address written | $a2 (out) | $a2 < 17? |
|---|---|---|---|---|
| 1 | 1 | 0x8005FB79 | 2 | yes |
| 2 | 2 | 0x8005FB7A | 3 | yes |
| … | … | … | … | … |
| 16 | 16 | 0x8005FB88 | 17 | **no → exit** |

**16 iterations**, zeroing bytes **0x8005FB79 through 0x8005FB88** inclusive. **Confirmed.**

Together with the preceding `sb $v1(=1), 0x8005FB78`, the 17-byte region **0x8005FB78–0x8005FB88** is initialised to `{1, 0, 0, …, 0}` (17 bytes total). **Confirmed** (the byte values); its semantic meaning is a **Guess**.

---

## 4. Equivalent C code

```c
/* FUN_8001FE24 – initialises a block of game-state globals.
   All addresses are in RAM (0x8005Fxxx – 0x8005FCxx). */

void FUN_8001FE24(void)
{
    /* --- random pick (0-3) ------------------------------------------ */
    int r = rand();                       /* non-negative (given)       */
    int t = (r < 0) ? (r + 3) : r;       /* defensive; r is ≥ 0        */
    int mod4 = r - ((t >> 2) << 2);      /* == r % 4, C semantics      */

    /* --- stores, in exact execution order ---------------------------- */
    *(int *)          0x8005FBA4 = 0;    /* word                        */
    *(unsigned char *)0x8005FB61 = 0;    /* byte  (jal delay slot)      */
    *(unsigned char *)0x8005FB50 = (unsigned char)mod4;  /* 0-3        */
    *(unsigned char *)0x8005FB51 = 0;    /* byte                        */
    *(unsigned char *)0x8005FB71 = 0;    /* byte                        */
    *(unsigned char *)0x8005FB78 = 1;    /* byte                        */

    unsigned char *buf = (unsigned char *)0x8005FB79;
    for (int i = 0; i < 16; i++)         /* 16 iterations               */
        buf[i] = 0;

    *(unsigned char *)0x8005FC7C = 0;    /* byte                        */
    *(unsigned char *)0x8005FBBE = 0;    /* byte                        */
    *(unsigned char *)0x8005FBD8 = 0;    /* byte                        */
    *(int *)          0x8005FB90 = 0;    /* word                        */
    *(unsigned char *)0x8005FBBC = 0;    /* byte                        */
    *(int *)          0x8005FB94 = 2;    /* word                        */
    *(unsigned char *)0x8005FBBD = 0;    /* byte                        */
    *(unsigned short *)0x8005FB56 = 0;   /* halfword                    */
    *(unsigned char *)0x8005FB4C = 0;    /* byte                        */
}
```

Every global listed in §1 appears exactly once, in the same order as the stores. **Confirmed** (control flow and values).

---

## 5. Plain-English explanation and game-meaning guess

**What the function does (Confirmed):**
It is a **one-shot initialisation / reset routine**. It calls `rand()`, reduces the result modulo 4, and then writes a fixed pattern of zeros, a `1`, a `2`, and the random 0–3 value into a cluster of global variables spanning roughly 0x8005FB4C–0x8005FC7C. No arguments are read; no function is called other than `rand()`. It returns no value.

**Guess (purpose in Bust a Groove 2):**

| Address | Value | Likely meaning (Guess) |
|---|---|---|
| 0x8005FB50 | 0–3 | A **random direction** (up / down / left / right) or a **random item / enemy type** chosen at the start of a round or when spawning an object. |
| 0x8005FB78 + 16 B | `{1, 0×16}` | A small **buffer or palette** with a length/count byte set to 1. Could be a 16-byte colour table, a name string of length 1, or a 16-slot lookup table that starts with one active entry. |
| 0x8005FB94 | 2 (word) | A **state-machine state** or **mode** (e.g. "round type = 2", "difficulty = 2"). |
| 0x8005FB90 | 0 (word) | A **pointer, counter, or timer** reset to zero. |
| 0x8005FBA4 | 0 (word) | Another **counter or pointer** reset. |
| Remaining bytes | 0 | Flags, sub-counters, or padding cleared to 0. |

The overall pattern—zeroing many small fields, setting one to a small constant (2), one to 1 with a 16-byte zero tail, and one to a random 0–3—is consistent with **initialising a player state, an enemy-spawn table, or a round/level descriptor** at the start of a new round or after a reset. The `rand() % 4` is the most distinctive element and most plausibly picks a **random starting direction or random variant** for the round. **All semantic claims are Guesses**; the code-level facts are Confirmed.