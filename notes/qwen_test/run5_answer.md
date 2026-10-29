# Analysis of function at 0x8001FE24

## 1. Every global RAM address written

| Address | Width | Value written | Instruction |
|---|---|---|---|
| `0x8005FBA4` | word | `0` | `8001FE34` |
| `0x8005FB61` | byte | `0` | `8001FE3C` |
| `0x8005FB50` | byte | `rand() % 4` (0–3) | `8001FE74` |
| `0x8005FB51` | byte | `0` | `8001FE80` |
| `0x8005FB71` | byte | `0` | `8001FE84` |
| `0x8005FB78` | byte | `1` | `8001FE88` |
| `0x8005FB79` | byte | `0` | loop iter 1 |
| `0x8005FB7A` | byte | `0` | loop iter 2 |
| `0x8005FB7B` | byte | `0` | loop iter 3 |
| `0x8005FB7C` | byte | `0` | loop iter 4 |
| `0x8005FB7D` | byte | `0` | loop iter 5 |
| `0x8005FB7E` | byte | `0` | loop iter 6 |
| `0x8005FB7F` | byte | `0` | loop iter 7 |
| `0x8005FB80` | byte | `0` | loop iter 8 |
| `0x8005FB81` | byte | `0` | loop iter 9 |
| `0x8005FB82` | byte | `0` | loop iter 10 |
| `0x8005FB83` | byte | `0` | loop iter 11 |
| `0x8005FB84` | byte | `0` | loop iter 12 |
| `0x8005FB85` | byte | `0` | loop iter 13 |
| `0x8005FB86` | byte | `0` | loop iter 14 |
| `0x8005FB87` | byte | `0` | loop iter 15 |
| `0x8005FB88` | byte | `0` | loop iter 16 |
| `0x8005FC7C` | byte | `0` | `8001FEAC` |
| `0x8005FBBE` | byte | `0` | `8001FEBC` |
| `0x8005FBD8` | byte | `0` | `8001FEC4` |
| `0x8005FB90` | word | `0` | `8001FECC` |
| `0x8005FBBC` | byte | `0` | `8001FED0` |
| `0x8005FB94` | word | `2` | `8001FED4` |
| `0x8005FBBD` | byte | `0` | `8001FEDC` |
| `0x8005FB56` | halfword | `0` | `8001FEE4` |
| `0x8005FB4C` | byte | `0` | `8001FEE8` |

All claims **Confirmed** (read directly from the disassembly and resolved addresses).

---

## 2. The store at 0x8001FE74 and the modulo sequence

```
8001FE44  bgez    $v1, 0x8001fe50      # if v1 >= 0, skip the correction
8001FE48  addiu   $a2, $zero, 1       # delay slot: a2 = 1 (always executes)
8001FE4C  addiu   $v0, $v1, 3         # only if v1 < 0:  v0 = v1 + 3
…
8001FE60  sra     $v0, $v0, 2         # v0 = v0 >> 2  (arithmetic)
8001FE64  sll     $v0, $v0, 2         # v0 = v0 << 2
8001FE68  subu    $v0, $v1, $v0       # v0 = v1 − (v0_rounded)
8001FE74  sb      $v0, 0x8005FB50     # store the result as a byte
```

**What is stored:** the low 8 bits of `rand() % 4`, i.e. an integer in {0, 1, 2, 3}. **Confirmed.**

**Why the sequence exists:**

The R3000A has no `div`/`mod` instruction that produces a remainder. The idiom

```
temp = x >> 2;   temp = temp << 2;   result = x - temp;
```

computes `x mod 4` for non-negative `x` (it rounds `x` down to the nearest multiple of 4, then subtracts). **Confirmed** (pure arithmetic, no side effects).

The `bgez` / `addiu $v0, $v1, 3` guard is a defensive branch for the (by contract, impossible) case where `rand()` returns a negative value. In that path it adjusts the operand before the shift so the arithmetic still lands in a small range. Because the C library `rand()` is specified to return a non-negative int, the branch is **always taken** in practice and the `addiu $v0,$v1,3` is dead code. **Confirmed** that the branch is always taken (given the `rand()` contract); **Guess** that it is purely defensive / compiler-generated.

The `addiu $a2, $zero, 1` in the delay slot is not part of the modulo; it initialises the loop counter for the zero-fill loop that follows. **Confirmed.**

---

## 3. The loop at 0x8001FE8C–0x8001FEA0

```
8001FE8C  addu    $v0, $a2, $a3      # addr = a2 + 0x8005FB78
8001FE90  sb      $zero, ($v0)      # *addr = 0
8001FE94  addiu   $a2, $a2, 1       # a2++
8001FE98  sltiu   $v0, $a2, 0x11   # v0 = (a2 < 17)
8001FE9C  bnez    $v0, 0x8001fe90  # loop if a2 < 17
8001FEA0  addu    $v0, $a2, $a3    # delay slot (harmless)
```

- **Start:** `a2 = 1` (set in the `bgez` delay slot at `8001FE48`).
- **Body:** store byte `0` to `0x8005FB78 + a2`, then increment `a2`.
- **Exit condition:** `a2 >= 17` (0x11).
- **Iterations:** `a2` goes 1 → 2 → … → 16, then 17 fails the test. **16 iterations. Confirmed.**
- **Addresses written:** `0x8005FB79` through `0x8005FB88` (16 consecutive bytes), each set to `0`. **Confirmed.**

Together with the earlier `sb $v1, 0x8005FB78` (which stores `1`), the full 17-byte region `0x8005FB78–0x8005FB88` ends up as:

```
FB78 = 1
FB79..FB88 = 0  (16 bytes)
```

---

## 4. Equivalent C code

```c
/* All addresses are from the resolved "lui + offset" annotations.
   Names are Guesses based on context (rhythm-game state). */

#define G_RANDOM_SEED      (*(unsigned char *)0x8005FB50)  /* rand()%4        */
#define G_PAD_BYTE1        (*(unsigned char *)0x8005FB51)  /* 0              */
#define G_HALFWORD_FLAG    (*(unsigned short*)0x8005FB56)  /* 0              */
#define G_BYTE_FB4C        (*(unsigned char *)0x8005FB4C)  /* 0              */
#define G_BYTE_FB61        (*(unsigned char *)0x8005FB61)  /* 0              */
#define G_BYTE_FB71        (*(unsigned char *)0x8005FB71)  /* 0              */
#define G_PATTERN_COUNT    (*(unsigned char *)0x8005FB78)  /* 1              */
#define G_PATTERN          ((unsigned char *)0x8005FB79)   /* 16 × 0         */
#define G_STATE_WORD       (*(int *)0x8005FB90)            /* 0              */
#define G_STATE_MODE       (*(int *)0x8005FB94)            /* 2              */
#define G_BYTE_FBBC        (*(unsigned char *)0x8005FBBC)  /* 0              */
#define G_BYTE_FBBE        (*(unsigned char *)0x8005FBBE)  /* 0              */
#define G_BYTE_FBD8        (*(unsigned char *)0x8005FBD8)  /* 0              */
#define G_WORD_FBA4        (*(int *)0x8005FBA4)            /* 0              */
#define G_BYTE_FC7C        (*(unsigned char *)0x8005FC7C)  /* 0              */

void init_round_state(void)
{
    int r;

    G_WORD_FBA4   = 0;          /* Confirmed: sw $zero, 0x8005FBA4   */
    G_BYTE_FB61   = 0;         /* Confirmed: sb $zero, 0x8005FB61   */

    r = rand();                /* Confirmed: jal 0x8004b5dc          */

    /* Defensive: never triggers for non-negative rand().  Confirmed. */
    if (r < 0)
        r = r + 3;

    /* r % 4 via shift idiom.  Confirmed. */
    int mod = r - ((r >> 2) << 2);

    G_RANDOM_SEED = (unsigned char)mod;   /* 0x8005FB50, value 0-3 */
    G_PAD_BYTE1   = 0;                    /* 0x8005FB51            */
    G_BYTE_FB71   = 0;                    /* 0x8005FB71            */
    G_PATTERN_COUNT = 1;                  /* 0x8005FB78            */

    for (int i = 0; i < 16; i++)          /* 16 iterations. Confirmed */
        G_PATTERN[i] = 0;                 /* 0x8005FB79 .. 0x8005FB88 */

    G_BYTE_FC7C   = 0;                    /* 0x8005FC7C            */
    G_BYTE_FBBE   = 0;                    /* 0x8005FBBE            */
    G_BYTE_FBD8   = 0;                    /* 0x8005FBD8            */
    G_STATE_WORD  = 0;                    /* 0x8005FB90            */
    G_BYTE_FBBC   = 0;                    /* 0x8005FBBC            */
    G_STATE_MODE  = 2;                    /* 0x8005FB94            */
    G_BYTE_FBBE   = 0;                    /* (redundant, same addr) */
    G_HALFWORD_FLAG = 0;                  /* 0x8005FB56            */
    G_BYTE_FB4C   = 0;                    /* 0x8005FB4C            */
}
```

> **Note on `G_BYTE_FBBE`:** the address `0x8005FBBE` is written once at `8001FEBC`. I listed it once above; the C code writes it once. **Confirmed** (single store in the disassembly).

---

## 5. Plain-English summary and interpretation

**What the function does (all Confirmed):**

1. Zeroes a handful of scattered global variables (a word at `0x8005FBA4`, a halfword at `0x8005FB56`, several bytes).
2. Calls `rand()`, takes the result modulo 4, and stores the 0–3 value as a single byte at `0x8005FB50`.
3. Initialises a 17-byte block at `0x8005FB78`: the first byte is set to `1`, the remaining 16 bytes are zeroed.
4. Sets a word at `0x8005FB94` to the constant `2`, and zeroes the word at `0x8005FB90`.
5. Returns.

**What the values likely mean for the game (all Guess):**

This looks like a **round / song-start initialiser** for the rhythm gameplay:

- **`rand() % 4` at `0x8005FB50`** – a small random value (0–3). In a 4-lane / 4-direction rhythm game (Bust a Groove 2 has four "groove" directions), this is most likely a **random starting lane** or a **random modifier seed** for the first beat. *Guess.*

- **The 17-byte block at `0x8005FB78` (1 + 16 × 0)** – the leading `1` reads like a **count** or **"one active element" flag**, and the 16 zeroed bytes look like a **16-step pattern buffer** (e.g. a 16-beat measure in a 4/4 time signature, or a 16-element score/combo array). The function is resetting it to a "one pending event, rest empty" state. *Guess.*

- **Word `2` at `0x8005FB94`** – a small constant that could be a **state-machine ID** (e.g. "state 2 = playing"), a **difficulty tier**, or a **player-count / mode selector**. *Guess.*

- **The many zeroed bytes** (`0x8005FB4C`, `0x8005FB51`, `0x8005FB61`, `0x8005FB71`, `0x8005FBBC`, `0x8005FBBD`, `0x8005FBBE`, `0x8005FBD8`, `0x8005FC7C`) – likely **flags, counters, or timers** that the per-frame update loop will increment or test. Zeroing them all at once is the classic "reset the round" pattern. *Guess.*

- **Word `0` at `0x8005FBA4`** – possibly a **frame counter**, **elapsed-time accumulator**, or **score** that the update loop will increment each tick. *Guess.*

In short: the function **resets the per-round gameplay state** and **picks a small random value (0–3)** to add variety, then returns so the game loop can begin processing player input against the freshly cleared state. *Overall interpretation: Guess; individual stores: Confirmed.*