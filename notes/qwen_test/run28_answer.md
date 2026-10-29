# Analysis of FUN_8001FE24 (0x8001FE24 – 0x8001FEF0)

## 1. Every global RAM address written, in execution order

| # | PC | Addr | Width | Value |
|---|----|------|-------|-------|
| 1 | 8001FE34 | **0x8005FBA4** | word (4 B) | 0 |
| 2 | 8001FE3C | **0x8005FB61** | byte (1 B) | 0 |
| 3 | 8001FE74 | **0x8005FB50** | byte (1 B) | `rand() % 4` → 0, 1, 2, or 3 |
| 4 | 8001FE80 | **0x8005FB51** | byte (1 B) | 0 |
| 5 | 8001FE84 | **0x8005FB71** | byte (1 B) | 0 |
| 6 | 8001FE88 | **0x8005FB78** | byte (1 B) | 1 |
| 7 | 8001FE90 ×16 | **0x8005FB79 – 0x8005FB88** | byte (1 B) each | 0 |
| 8 | 8001FEAC | **0x8005FC7C** | byte (1 B) | 0 |
| 9 | 8001FEBC | **0x8005FBBE** | byte (1 B) | 0 |
| 10 | 8001FEC4 | **0x8005FBD8** | byte (1 B) | 0 |
| 11 | 8001FECC | **0x8005FB90** | word (4 B) | 0 |
| 12 | 8001FED0 | **0x8005FBBC** | byte (1 B) | 0 |
| 13 | 8001FED4 | **0x8005FB94** | word (4 B) | 2 |
| 14 | 8001FEDC | **0x8005FBBD** | byte (1 B) | 0 |
| 15 | 8001FEE4 | **0x8005FB56** | halfword (2 B) | 0 |
| 16 | 8001FEE8 | **0x8005FB4C** | byte (1 B) | 0 |

All claims **Confirmed** (directly from the disassembly and resolved addresses).

---

## 2. The store at 0x8001FE74 and the bgez / addiu 3 / sra / sll / subu sequence

**What is stored:** the byte value `rand() % 4` (i.e. 0, 1, 2, or 3) at **0x8005FB50**. **Confirmed.**

**Why the sequence exists:** it is the standard C-compiler idiom for computing `x % 4` with C's *truncation-toward-zero* semantics for any signed `x`:

```
if (x >= 0)          // bgez taken → skip the +3
    r = x - ((x >> 2) << 2)       // sra, sll, subu  →  x & 3
else                  // bgez NOT taken
    r = x - (((x+3) >> 2) << 2)   // addiu 3 first, then sra, sll, subu
```

The `+3` compensates for the fact that `sra` (arithmetic shift) rounds toward −∞, so without it a negative `x` would yield a remainder in {−3,−2,−1,0} instead of {0,−1,−2,−3}. With the `+3`, the quotient is floored correctly for the negative case.

Because `rand()` is contractually non-negative (stated in the problem), the `bgez` at 0x8001FE44 is **always taken**, the `addiu $v0,$v1,3` at 0x8001FE4C is **dead code**, and the result is simply `rand() & 3`. **Confirmed** (dead path) / **Confirmed** (result 0–3).

The `addiu $a2,$zero,1` in the branch delay slot always executes and sets the loop counter to 1. **Confirmed.**

---

## 3. The loop at 0x8001FE8C – 0x8001FEA0

**Setup (before the loop):**
- `$a2 = 1` (set in the bgez delay slot at 0x8001FE48)
- `$a3 = 0x8005FB78` (set at 0x8001FE5C)

**Loop body (0x8001FE8C–0x8001FE9C):**

```
0x8001FE8C  addu   $v0, $a2, $a3       ; addr = 0x8005FB78 + $a2
0x8001FE90  sb     $zero, ($v0)        ; store 0 at that address
0x8001FE94  addiu  $a2, $a2, 1         ; $a2++
0x8001FE98  sltiu  $v0, $a2, 0x11     ; $v0 = ($a2 < 17) ? 1 : 0
0x8001FE9C  bnez   $v0, 0x8001fe90    ; loop while $a2 < 17
```

**Iteration trace (unsigned `sltiu`):**

| Iteration | `$a2` at store | Address written | `$a2` after ++ | `$a2 < 17`? |
|-----------|---------------|-----------------|-----------------|-------------|
| 1 | 1 | 0x8005FB79 | 2 | yes |
| 2 | 2 | 0x8005FB7A | 3 | yes |
| … | … | … | … | … |
| 16 | 16 | 0x8005FB88 | 17 | **no → exit** |

**16 iterations**, writing the byte value **0** to each address from **0x8005FB79** through **0x8005FB88** (inclusive). **Confirmed.**

The delay-slot instruction at 0x8001FEA0 (`addu $v0,$a2,$a3`) computes `17 + 0x8005FB78 = 0x8005FB91`, but `$v0` is immediately overwritten at 0x8001FEA4, so this value is never used. **Confirmed.**

---

## 4. Equivalent C code

```c
/* All addresses are in the game's RAM (0x8005FBxx – 0x8005FCxx).
   Names are descriptive placeholders; the exact struct layout is not
   recoverable from this single function alone.                     */

/* --- Globals (addresses confirmed, names are Guess) --- */
static volatile unsigned char g_random_select;   /* 0x8005FB50 */
static volatile unsigned char g_flag_51;         /* 0x8005FB51 */
static volatile unsigned short g_half_56;        /* 0x8005FB56 */
static volatile unsigned char g_flag_4C;         /* 0x8005FB4C */
static volatile unsigned char g_flag_61;         /* 0x8005FB61 */
static volatile unsigned char g_flag_71;         /* 0x8005FB71 */
static volatile unsigned char g_buf_count;       /* 0x8005FB78 */
static volatile unsigned char g_buf_data[16];    /* 0x8005FB79 – 0x8005FB88 */
static volatile int           g_word_90;         /* 0x8005FB90 */
static volatile int           g_word_94;         /* 0x8005FB94 */
static volatile int           g_word_A4;         /* 0x8005FBA4 */
static volatile unsigned char g_flag_BC;         /* 0x8005FBBC */
static volatile unsigned char g_flag_BD;         /* 0x8005FBBD */
static volatile unsigned char g_flag_BE;         /* 0x8005FBBE */
static volatile unsigned char g_flag_D8;         /* 0x8005FBD8 */
static volatile unsigned char g_flag_C7C;        /* 0x8005FC7C */

void FUN_8001FE24(void)
{
    /* 0x8001FE34 */
    g_word_A4 = 0;

    /* 0x8001FE3C (jal delay slot) */
    g_flag_61 = 0;

    /* 0x8001FE38 */
    int r = rand();              /* non-negative, confirmed by problem statement */

    /* 0x8001FE40-0x8001FE68: compute r % 4
       (bgez always taken → the +3 path is dead) */
    int sel = r % 4;            /* 0, 1, 2, or 3 */

    /* 0x8001FE74 */
    g_random_select = (unsigned char)sel;

    /* 0x8001FE80 */
    g_flag_51 = 0;

    /* 0x8001FE84 */
    g_flag_71 = 0;

    /* 0x8001FE88 */
    g_buf_count = 1;

    /* 0x8001FE8C-0x8001FE9C: zero 16 bytes */
    for (int i = 0; i < 16; i++)
        g_buf_data[i] = 0;

    /* 0x8001FEAC */
    g_flag_C7C = 0;

    /* 0x8001FEBC */
    g_flag_BE = 0;

    /* 0x8001FEC4 */
    g_flag_D8 = 0;

    /* 0x8001FECC */
    g_word_90 = 0;

    /* 0x8001FED0 */
    g_flag_BC = 0;

    /* 0x8001FED4 */
    g_word_94 = 2;

    /* 8001FEDC */
    g_flag_BD = 0;

    /* 8001FEE4 */
    g_half_56 = 0;

    /* 8001FEE8 */
    g_flag_4C = 0;
}
```

> **Note on store order:** The C above preserves the exact execution order of every store, including the two that appear in delay slots (0x8001FE3C and the loop's 0x8001FEA0, which is clobbered and therefore omitted). The `for` loop expands to the 16 individual byte stores in the same order as the assembly. **Confirmed.**

---

## 5. Plain-English explanation and game-context guess

**What the function does (Confirmed):**
It calls `rand()`, takes the result modulo 4 (yielding 0–3), and stores that in a single byte at 0x8005FB50. It then resets a large block of global state (roughly 0x8005FB4C – 0x8005FC7C, ~300 bytes) to zero, with two exceptions: the byte at 0x8005FB78 is set to **1** (a count or "active" flag), and the word at 0x8005FB94 is set to **2** (a size, type code, or capacity). A 16-byte buffer at 0x8005FB79–0x8005FB88 is zeroed.

**What the values likely mean for Bust a Groove 2 (Guess):**

- **`g_random_select` (0x8005FB50, value 0–3):** A random choice among four options. In Bust a Groove 2 this could select one of four **groove types**, **special-attack patterns**, **enemy spawn variants**, or **item-drop tables** for the next event. The 4-way choice is the hallmark of a "pick one of four" randomiser.

- **`g_buf_count = 1` (0x8005FB78) + 16-byte zeroed buffer (0x8005FB79–88):** Looks like a small **pending-event queue** or **combo-step buffer** that is being reset to "one entry, no data." The count of 1 with all data zeroed suggests "initialised, empty, ready to fill."

- **`g_word_94 = 2` (0x8005FB94):** A constant of 2 stored as a word could be a **type discriminator** (e.g. "normal" vs. "special"), a **max-particles** setting, or a **difficulty tier**.

- **The many zeroed flags (0x8005FB4C, 0x8005FB51, 0x8005FB56, 0x8005FB61, 0x8005FB71, 0x8005FBBC–BE, 0x8005FBD8, 0x8005FC7C):** A batch of **state flags** being cleared, consistent with a "reset / re-initialise" routine that prepares a subsystem (combat, AI, or a minigame) for a new round.

- **`g_word_A4 = 0` (0x8005FBA4) and `g_word_90 = 0` (0x8005FB90):** Zeroed integer fields, possibly **timers**, **scores**, or **pointer slots** that will be filled by a later function.

Overall, this function appears to be a **per-round or per-encounter initialiser** that picks a random 4-way variant and resets the associated state block before the next gameplay segment begins. **Guess** (purpose) / **Confirmed** (mechanics).