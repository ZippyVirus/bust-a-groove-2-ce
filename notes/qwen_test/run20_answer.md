# Analysis of FUN_8001FE24

## 1. Complete list of global writes (in execution order)

| # | Address | Width | Value | Instruction |
|---|---------|-------|-------|-------------|
| 1 | `0x8005FBA4` | word (4 B) | `0` | `sw $zero` @ FE34 |
| 2 | `0x8005FB61` | byte (1 B) | `0` | `sb $zero` @ FE3C (delay slot of `jal`) |
| 3 | `0x8005FB50` | byte (1 B) | `rand() % 4` ∈ {0,1,2,3} | `sb $v0` @ FE74 |
| 4 | `0x8005FB51` | byte (1 B) | `0` | `sb $zero` @ FE80 |
| 5 | `0x8005FB71` | byte (1 B) | `0` | `sb $zero` @ FE84 |
| 6 | `0x8005FB78` | byte (1 B) | `1` | `sb $v1` @ FE88 |
| 7–22 | `0x8005FB79` … `0x8005FB88` | byte (1 B) each | `0` (×16) | loop body @ FE90 |
| 23 | `0x8005FC7C` | byte (1 B) | `0` | `sb $zero` @ FEAC |
| 24 | `0x8005FBBE` | byte (1 B) | `0` | `sb $zero` @ FEBC |
| 25 | `0x8005FBD8` | byte (1 B) | `0` | `sb $zero` @ FEC4 |
| 26 | `0x8005FB90` | word (4 B) | `0` | `sw $zero` @ FECC |
| 27 | `0x8005FBBC` | byte (1 B) | `0` | `sb $zero` @ FED0 |
| 28 | `0x8005FB94` | word (4 B) | `2` | `sw $v0` @ FED4 |
| 29 | `0x8005FBBD` | byte (1 B) | `0` | `sb $zero` @ FEDC |
| 30 | `0x8005FB56` | halfword (2 B) | `0` | `sh $zero` @ FEE4 |
| 31 | `0x8005FB4C` | byte (1 B) | `0` | `sb $zero` @ FEE8 |

All values are **Confirmed** (read directly from the instruction stream).

---

## 2. The store at 0x8001FE74 and the bgez / addiu 3 / sra / sll / subu sequence

**What is stored:** The byte at `0x8005FB50` receives the value `rand() % 4`, i.e. an integer in the set {0, 1, 2, 3}. *(Confirmed)*

**Why the sequence exists:**

```
8001FE44  bgez    $v1, 0x8001fe50   ; if v1 >= 0, skip the correction
8001FE48  addiu   $a2, $zero, 1    ; DELAY SLOT – always executes (a2 = 1)
8001FE4C  addiu   $v0, $v1, 3      ; correction: v0 = v1 + 3  (only if v1 < 0)
8001FE50  sra     $v0, $v0, 2      ; v0 = v0 >> 2  (arithmetic ÷4)
8001FE64  sll     $v0, $v0, 2      ; v0 = v0 << 2  (×4, clears low 2 bits)
8001FE68  subu    $v0, $v1, $v0    ; v0 = v1 − (v1 with low 2 bits cleared)
```

This is the standard C-compiler idiom for **signed `x % 4` that rounds toward zero**:

1. If `x < 0`, add 3 so that the arithmetic right-shift rounds toward zero instead of toward −∞.
2. `sra 2` then `sll 2` computes `x − (x mod 4)` (the largest multiple of 4 ≤ x in magnitude).
3. `subu` recovers the remainder in [0, 3].

Because `rand()` is specified to return a **non-negative** int, the `bgez` is always taken, the `+3` is never executed, and the result is simply `v1 & 3`. *(Confirmed that the arithmetic yields v1%4; the "compiler idiom" interpretation is a **Guess** about intent, though the pattern is textbook.)*

The `a2 = 1` in the delay slot is **not** part of the modulo computation; it is the loop counter for the zero-fill loop that follows. It is placed in the delay slot purely for scheduling. *(Confirmed by the code layout.)*

---

## 3. The loop at 0x8001FE8C – 0x8001FEA0

```
8001FE8C  addu    $v0, $a2, $a3      ; addr = a3 + a2
8001FE90  sb      $zero, ($v0)       ; *addr = 0
8001FE94  addiu   $a2, $a2, 1        ; a2++
8001FE98  sltiu   $v0, $a2, 0x11     ; (a2 < 17) ?
8001FE9C  bnez    $v0, 0x8001fe90    ; loop
8001FEA0  addu    $v0, $a2, $a3      ; delay slot (dead store to v0)
```

- **Base address:** `a3 = 0x8005FB78` *(Confirmed, resolved at FE5C)*
- **Initial counter:** `a2 = 1` *(Confirmed, set in the bgez delay slot)*
- **Each iteration writes:** byte `0` to `0x8005FB78 + a2`
- **Iterations:** a2 runs 1 → 16 (loop exits when a2 = 17, since `17 < 17` is false)
- **Addresses written:** `0x8005FB79, 0x8005FB7A, …, 0x8005FB88` (16 consecutive bytes) *(Confirmed)*

Combined with the earlier `sb $v1(=1), 0x8005FB78`, this initialises a **17-byte array** at `0x8005FB78`:

```
[0] = 1,  [1] = 0, [2] = 0, …, [16] = 0
```

*(The "array" interpretation is a **Guess**; the 17 stores to consecutive bytes are **Confirmed**.)*

---

## 4. Equivalent C code

```c
/*
 * Globals – addresses taken from the resolved lui+offset comments.
 * Names are descriptive placeholders (no project symbol names are known).
 */
typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

static u32  g_state_word_a;          /* 0x8005FBA4 */
static u8   g_flag_b;               /* 0x8005FB61 */
static u8   g_random_selector;      /* 0x8005FB50  – the rand()%4 value */
static u8   g_flag_c;               /* 0x8005FB51 */
static u8   g_flag_d;               /* 0x8005FB71 */
static u8   g_flags17[17];         /* 0x8005FB78 … 0x8005FB88 */
static u8   g_flag_e;               /* 0x8005FC7C */
static u8   g_flag_f;               /* 0x8005FBBE */
static u8   g_flag_g;               /* 0x8005FBD8 */
static u32  g_counter_a;            /* 0x8005FB90 */
static u8   g_flag_h;               /* 0x8005FBBC */
static u32  g_counter_b;            /* 0x8005FB94  – set to 2 */
static u8   g_flag_i;               /* 0x8005FBBD */
static u16  g_halfword_a;           /* 0x8005FB56 */
static u8   g_flag_j;               /* 0x8005FB4C */

void FUN_8001FE24(void)
{
    /* --- stores before rand() --- */
    g_state_word_a  = 0;            /* 0x8005FBA4, word   */
    g_flag_b        = 0;            /* 0x8005FB61, byte   (delay slot of jal) */

    /* --- random selection --- */
    int r  = rand();                /* non-negative, per problem statement    */
    int idx = r % 4;               /* the bgez/+3/sra/sll/subu sequence      */

    g_random_selector = (u8)idx;   /* 0x8005FB50, byte   */
    g_flag_c          = 0;         /* 0x8005FB51, byte   */
    g_flag_d          = 0;         /* 0x8005FB71, byte   */

    /* --- 17-byte flags array: [0]=1, [1..16]=0 --- */
    g_flags17[0] = 1;              /* 0x8005FB78, byte   */
    for (int i = 1; i < 17; i++)   /* 16 iterations      */
        g_flags17[i] = 0;         /* 0x8005FB79..FB88   */

    /* --- remaining initialisation --- */
    g_flag_e    = 0;              /* 0x8005FC7C, byte   */
    g_flag_f    = 0;              /* 0x8005FBBE, byte   */
    g_flag_g    = 0;              /* 0x8005FBD8, byte   */
    g_counter_a = 0;              /* 0x8005FB90, word   */
    g_flag_h    = 0;              /* 0x8005FBBC, byte   */
    g_counter_b = 2;              /* 0x8005FB94, word   */
    g_flag_i    = 0;              /* 0x8005FBBD, byte   */
    g_halfword_a= 0;              /* 0x8005FB56, half   */
    g_flag_j    = 0;              /* 0x8005FB4C, byte   */
}
```

Every global listed in §1 appears exactly once in the C, in the same execution order. *(Confirmed)*

---

## 5. Plain-English summary and guessed meaning

**What the function does (Confirmed):**
It is a pure initialisation routine. It calls `rand()` once, reduces the result modulo 4, and stores that 2-bit value at `0x8005FB50`. Every other global in the range `0x8005FB4C`–`0x8005FBD8` (plus one at `0x8005FC7C`) is zeroed, except:

* `0x8005FB78` is set to **1** and the next 16 bytes are set to **0** (a 17-entry one-hot / flag array with the first entry active).
* `0x8005FB94` is set to **2**.

The function returns no value and has no side effects other than these stores.

**Guessed meaning for Bust a Groove 2 (all Guess):**

| Global | Guess |
|--------|-------|
| `g_random_selector` (0x8005FB50) | A **random stage / pattern / character index** (0–3) chosen at the start of a round or level. In a groove-rhythm game this could select which of four beat patterns or which of four playable characters is active. |
| `g_flags17[17]` (0x8005FB78) | A **per-element completion or "seen" table** (e.g. 17 notes, 17 tiles, 17 combo steps). Only slot 0 is initially "done"; the rest must be earned during play. |
| `g_counter_b = 2` (0x8005FB94) | A **mode or difficulty selector** (2 = "normal"?) or a **starting combo multiplier**. |
| `g_counter_a = 0` (0x8005FB90) | A **score, timer, or frame counter** reset to zero. |
| The many zeroed bytes/halfwords | **State-machine flags, timer accumulators, or input latches** cleared before a new round begins. |

The overall pattern—zero a block of state, pick one random 2-bit value, set one counter to 2, and mark the first of 17 slots as active—strongly suggests this is the **per-round / per-level state reset** called just before gameplay starts. *(Guess)*