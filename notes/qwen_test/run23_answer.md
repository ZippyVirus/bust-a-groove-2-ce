# Analysis of FUN_8001FE24 (0x8001FE24)

## 1. Complete list of global RAM writes (in execution order)

| # | Address | Width | Value | Note |
|---|---------|-------|-------|------|
| 1 | 0x8005FBA4 | word (4 B) | 0 | |
| 2 | 0x8005FB61 | byte (1 B) | 0 | in `jal` delay slot |
| 3 | 0x8005FB50 | byte (1 B) | `rand() % 4` | |
| 4 | 0x8005FB51 | byte (1 B) | 0 | |
| 5 | 0x8005FB71 | byte (1 B) | 0 | |
| 6 | 0x8005FB78 | byte (1 B) | 1 | |
| 7–22 | 0x8005FB79 … 0x8005FB88 | byte × 16 | 0 | loop |
| 23 | 0x8005FC7C | byte (1 B) | 0 | |
| 24 | 0x8005FBBE | byte (1 B) | 0 | |
| 25 | 0x8005FBD8 | byte (1 B) | 0 | |
| 26 | 0x8005FB90 | word (4 B) | 0 | |
| 27 | 0x8005FBBC | byte (1 B) | 0 | |
| 28 | 0x8005FB94 | word (4 B) | 2 | |
| 29 | 0x8005FBBD | byte (1 B) | 0 | |
| 30 | 0x8005FB56 | halfword (2 B) | 0 | |
| 31 | 0x8005FB4C | byte (1 B) | 0 | |

All values are **Confirmed** (read directly from the instruction stream).

---

## 2. The value stored at 0x8005FB50 and the bgez/addiu/sra/sll/subu sequence

**Value stored (Confirmed):** `rand() % 4`, i.e. an integer in {0, 1, 2, 3}.

**Why the sequence exists (Confirmed for the non-negative path; the negative path is dead code):**

```
8001FE40  move    $v1, $v0          # v1 = rand()  (always ≥ 0)
8001FE44  bgez    $v1, 0x8001FE50   # taken (rand() ≥ 0), so addiu is skipped
8001FE48  addiu   $a2, $zero, 1    # delay slot: a2 = 1 (always executes)
8001FE4C  addiu   $v0, $v1, 3      # DEAD: only if v1 < 0
8001FE50  ...
8001FE60  sra     $v0, $v0, 2      # v0 = floor(v0 / 4)
8001FE64  sll     $v0, $v0, 2      # v0 = floor(v0/4) * 4
8001FE68  subu    $v0, $v1, $v0    # v0 = v1 − floor(v1/4)*4 = v1 mod 4
```

For the **non-negative** case (the only case that actually runs):
- `sra v0, v0, 2` → integer division by 4 (rounds toward −∞, same as truncation for ≥ 0).
- `sll v0, v0, 2` → multiply back by 4, giving the largest multiple of 4 ≤ v1.
- `subu v0, v1, v0` → remainder, always in [0, 3]. **Confirmed.**

The `addiu $v0, $v1, 3` in the not-taken branch is the standard "(n−1) correction" for negative operands, but because `rand()` is documented to return a non-negative value, that path is **never executed**. The compiler emitted it as a general-purpose `x % 4` idiom. **Guess:** the compiler generated this from a C expression `rand() % 4` without knowing `rand()` is non-negative.

---

## 3. The loop at 0x8001FE8C – 0x8001FE9C

```
8001FE8C  addu    $v0, $a2, $a3     # v0 = a2 + 0x8005FB78
8001FE90  sb      $zero, ($v0)      # *(unsigned char *)v0 = 0
8001FE94  addiu   $a2, $a2, 1      # a2++
8001FE98  sltiu   $v0, $a2, 0x11   # v0 = (a2 < 17)
8001FE9C  bnez    $v0, 0x8001FE90  # loop while a2 < 17
```

- **a2** starts at **1** (set in the `bgez` delay slot at 0x8001FE48). **Confirmed.**
- **a3** = 0x8005FB78. **Confirmed.**

| Iteration | a2 (before) | Address written | a2 (after) | a2 < 17? |
|-----------|-------------|-----------------|------------|----------|
| 1 | 1 | 0x8005FB79 | 2 | yes |
| 2 | 2 | 0x8005FB7A | 3 | yes |
| … | … | … | … | … |
| 16 | 16 | 0x8005FB88 | 17 | **no → exit** |

**16 iterations**, writing the byte value **0** to each address from **0x8005FB79 through 0x8005FB88** inclusive. **Confirmed.**

---

## 4. Equivalent C code

```c
/* FUN_8001FE24 – initialise a game-state block with a random selector */

#include <stdlib.h>

/* ── global names (Guess: derived from apparent role) ── */
static unsigned char g_random_selector;      /* 0x8005FB50 */
static unsigned char g_selector_flags;       /* 0x8005FB51 */
static unsigned short g_selector_timer;      /* 0x8005FB56 */
static unsigned char g_flag_61;              /* 0x8005FB61 */
static unsigned char g_flag_71;              /* 0x8005FB71 */
static unsigned char g_entity_count;         /* 0x8005FB78 */
static unsigned char g_entity_data[16];      /* 0x8005FB79 – 0x8005FB88 */
static int           g_state_a;              /* 0x8005FB90 */
static int           g_state_b;              /* 0x8005FB94 */
static int           g_link_ptr;             /* 0x8005FBA4 */
static unsigned char g_flag_BC;              /* 0x8005FBBC */
static unsigned char g_flag_BD;              /* 0x8005FBBD */
static unsigned char g_flag_BE;              /* 0x8005FBBE */
static unsigned char g_flag_D8;              /* 0x8005FBD8 */
static unsigned char g_flag_4C;              /* 0x8005FB4C */
static unsigned char g_flag_C7C;             /* 0x8005FC7C */

void FUN_8001FE24(void)
{
    /* 1 */  g_link_ptr       = 0;          /* word  @ 0x8005FBA4 */
    /* 2 */  g_flag_61        = 0;          /* byte  @ 0x8005FB61 */

    int r   = rand();
    int mod = r % 4;                        /* always 0-3 */

    /* 3 */  g_random_selector = (unsigned char)mod;  /* byte @ 0x8005FB50 */
    /* 4 */  g_selector_flags  = 0;                    /* byte @ 0x8005FB51 */
    /* 5 */  g_flag_71         = 0;                    /* byte @ 0x8005FB71 */
    /* 6 */  g_entity_count    = 1;                    /* byte @ 0x8005FB78 */

    /* 7-22 */
    for (int i = 0; i < 16; i++)
        g_entity_data[i] = 0;               /* bytes @ 0x8005FB79+0..15 */

    /* 23 */ g_flag_C7C        = 0;          /* byte  @ 0x8005FC7C */
    /* 24 */ g_flag_BE         = 0;          /* byte  @ 0x8005FBBE */
    /* 25 */ g_flag_D8         = 0;          /* byte  @ 0x8005FBD8 */
    /* 26 */ g_state_a         = 0;          /* word  @ 0x8005FB90 */
    /* 27 */ g_flag_BC         = 0;          /* byte  @ 0x8005FBBC */
    /* 28 */ g_state_b         = 2;          /* word  @ 0x8005FB94 */
    /* 29 */ g_flag_BD         = 0;          /* byte  @ 0x8005FBBD */
    /* 30 */ g_selector_timer  = 0;          /* half @ 0x8005FB56 */
    /* 31 */ g_flag_4C         = 0;          /* byte  @ 0x8005FB4C */
}
```

Every store appears exactly once and in the same order as the assembly. **Confirmed** for addresses, widths, and values; **Guess** for the symbolic names.

---

## 5. Plain-English summary

**What the function does (Confirmed):**
It calls `rand()`, reduces the result modulo 4, and writes that value into a one-byte field at 0x8005FB50. It then initialises a cluster of nearby globals: a counter set to 1, a 16-byte buffer zeroed out, two 32-bit fields (one zero, one set to 2), and a dozen or so one-byte flags all cleared to zero. It also clears a word at 0x8005FBA4 (likely a linked-list pointer) and a byte at 0x8005FC7C. The function returns no value.

**What the stored values likely mean for Bust a Groove 2 (Guess):**

- **0x8005FB50 = rand() % 4** – a random selector among four possibilities. In a groove/combo-driven brawler this could pick one of four **enemy types**, **item drops**, **stage-event variants**, or **directions** for a spawned object.
- **0x8005FB78 = 1** with **16 zeroed bytes following** – looks like a **single-entity descriptor** (count = 1, 16 bytes of per-entity data such as position, velocity, type, animation state). The zero-fill means the entity starts in a "reset / inactive" state.
- **0x8005FB94 = 2** – a small integer constant that reads like a **state-machine state** (e.g. state 2 = "spawning" or "approaching").
- **0x8005FB90 = 0** (word) – likely a **linked-list head** or a **frame counter** for the entity/event.
- **0x8005FBA4 = 0** (word) – another pointer or counter, cleared.
- The scattered zeroed bytes (0x8005FB4C, 0x8005FB51, 0x8005FB61, 0x8005FB71, 0x8005FBBC–BE, 0x8005FBD8, 0x8005FC7C) are **flags or sub-fields** of the same or a neighbouring structure, all reset to "off / zero".

Overall the function appears to be an **initialiser for a random in-game event or spawn**: it picks a random variant (0–3), resets the entity's data buffer, sets its count to 1, puts a state field to 2, and clears every associated flag. This is consistent with a "spawn a random enemy / drop a random item / trigger a random groove event" routine in Bust a Groove 2's action loop. **All purpose-level claims are Guess.**