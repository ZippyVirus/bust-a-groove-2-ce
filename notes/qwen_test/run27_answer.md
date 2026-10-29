# Analysis of FUN_8001FE24 (Bust a Groove 2)

## 1. Global RAM addresses written (in execution order)

| # | Address | Width | Value | Source instruction |
|---|---------|-------|-------|--------------------|
| 1 | `0x8005FBA4` | word (4 B) | 0 | `sw` @ FE34 |
| 2 | `0x8005FB61` | byte (1 B) | 0 | `sb` @ FE3C (jal delay slot) |
| 3 | `0x8005FB50` | byte (1 B) | `rand() % 4` (0–3) | `sb` @ FE74 |
| 4 | `0x8005FB51` | byte (1 B) | 0 | `sb` @ FE80 |
| 5 | `0x8005FB71` | byte (1 B) | 0 | `sb` @ FE84 |
| 6 | `0x8005FB78` | byte (1 B) | 1 | `sb` @ FE88 |
| 7 | `0x8005FB79`–`0x8005FB88` (16 bytes) | byte each | 0 | loop @ FE8C–FE9C |
| 8 | `0x8005FC7C` | byte (1 B) | 0 | `sb` @ FEAC |
| 9 | `0x8005FBBE` | byte (1 B) | 0 | `sb` @ FEBC |
| 10 | `0x8005FBD8` | byte (1 B) | 0 | `sb` @ FEC4 |
| 11 | `0x8005FB90` | word (4 B) | 0 | `sw` @ FECC |
| 12 | `0x8005FBBC` | byte (1 B) | 0 | `sb` @ FED0 |
| 13 | `0x8005FB94` | word (4 B) | 2 | `sw` @ FED4 |
| 14 | `0x8005FBBD` | byte (1 B) | 0 | `sb` @ FEDC |
| 15 | `0x8005FB56` | halfword (2 B) | 0 | `sh` @ FEE4 |
| 16 | `0x8005FB4C` | byte (1 B) | 0 | `sb` @ FEE8 |

All claims **Confirmed** (directly from the instructions and resolved addresses).

---

## 2. The value stored at 0x8001FE74 and the bgez/sra/sll/subu sequence

**Value stored:** `rand() % 4`, i.e. an integer in {0, 1, 2, 3}. *(Confirmed)*

**Trace:**

```
FE40  move  $v1, $v0          ; $v1 = rand()  (non-negative, per problem statement)
FE44  bgez  $v1, FE50         ; always taken (sign bit = 0)
FE48  addiu $a2, $zero, 1    ; delay slot: $a2 = 1
; (FE4C: addiu $v0,$v1,3  — NOT executed)
FE60  sra   $v0, $v0, 2      ; $v0 = $v0 >> 2  (arithmetic; for non-negative = logical)
FE64  sll   $v0, $v0, 2      ; $v0 = ($v0 >> 2) << 2  =  $v1 & ~3
FE68  subu  $v0, $v1, $v0    ; $v0 = $v1 - ($v1 & ~3)  =  $v1 & 3  =  $v1 % 4
FE74  sb    $v0, 0x8005FB50  ; store the result
```

**Why the bgez / addiu 3 / sra / sll / subu sequence?**

This is the standard C compiler idiom for `x % 4` where `x` is a *signed* `int` and the result must truncate toward zero (C semantics). The compiler emits:

```
if (x < 0)  x_adj = x + 3;   // correction so >> rounds toward zero
q = x_adj >> 2;              // x / 4 (truncating)
r = x - (q << 2);            // x % 4
```

The `bgez` selects between `x` and `x+3` before the arithmetic shift. Because `rand()` is guaranteed non-negative, the `bgez` is **always taken** and the `+3` correction is never used. *(Confirmed that the code path is always the non-negative one; the presence of the correction is Confirmed from the instructions, its purpose is a standard compiler pattern.)*

---

## 3. The loop at 0x8001FE8C–0x8001FE9C

**Addresses written:** `0x8005FB79` through `0x8005FB88` (16 consecutive bytes). *(Confirmed)*

**Value written:** 0 (byte). *(Confirmed)*

**Iteration count:** 16. *(Confirmed)*

**Trace:**

| Iteration | `$a2` (entry) | Address stored | `$a2` (after ++) | `sltiu $a2,17` | Loop? |
|-----------|--------------|----------------|-------------------|-----------------|-------|
| 1 | 1 | 0x8005FB79 | 2 | 1 | yes |
| 2 | 2 | 0x8005FB7A | 3 | 1 | yes |
| … | … | … | … | 1 | yes |
| 16 | 16 | 0x8005FB88 | 17 | 0 | **no → exit** |

Combined with the store of `1` at `0x8005FB78` (instruction FE88), this initialises a **17-byte array** at `0x8005FB78` to `{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}`. *(Confirmed)*

---

## 4. Equivalent C code

```c
/* All addresses are in the 0x8005FB4C–0x8005FC7C range,
   likely a single game-state structure.  Names are neutral. */

typedef struct {
    /* offset 0x00 (0x8005FB4C) */
    unsigned char  flag_0x4C;          /* byte  */
    unsigned char  pad_0x4D[3];
    /* offset 0x04 (0x8005FB50) */
    unsigned char  random_choice;      /* byte  – rand()%4 */
    unsigned char  flag_0x51;          /* byte  */
    unsigned char  pad_0x52[3];
    /* offset 0x0A (0x8005FB56) */
    unsigned short field_0x56;         /* halfword */
    unsigned char  pad_0x58[3];
    /* offset 0x0F (0x8005FB5B) */
    unsigned char  pad_0x5B[2];
    /* offset 0x15 (0x8005FB61) */
    unsigned char  flag_0x61;          /* byte  */
    unsigned char  pad_0x62[7];
    /* offset 0x25 (0x8005FB71) */
    unsigned char  flag_0x71;          /* byte  */
    unsigned char  pad_0x72[5];
    /* offset 0x2C (0x8005FB78) */
    unsigned char  array_0x78[17];     /* 17 bytes: {1,0,0,...,0} */
    unsigned char  pad_0x89[0x1B];     /* up to 0x8005FBA4 */
    /* offset 0x58 (0x8005FBA4) */
    unsigned int   field_0xA4;         /* word  */
    unsigned char  pad_0xA8[8];
    /* offset 0x60 (0x8005FB90) */
    unsigned int   field_0x90;         /* word  */
    unsigned int   field_0x94;         /* word  = 2 */
    unsigned char  pad_0x98[0x24];     /* up to 0x8005FBBC */
    /* offset 0x70 (0x8005FBBC) */
    unsigned char  flag_0xBC;          /* byte  */
    unsigned char  flag_0xBD;          /* byte  */
    unsigned char  flag_0xBE;          /* byte  */
    unsigned char  pad_0xBF[0x19];     /* up to 0x8005FBD8 */
    /* offset 0x8C (0x8005FBD8) */
    unsigned char  flag_0xD8;          /* byte  */
    unsigned char  pad_0xD9[0x83];     /* up to 0x8005FC7C */
    /* offset 0x130 (0x8005FC7C) */
    unsigned char  flag_0x130;         /* byte  */
} GameState;

/* Global – address 0x8005FB4C (inferred base of the struct) */
extern GameState g_state;

/* Global – 0x8005FC7C is at offset 0x130 from the base,
   so it is the last byte of the struct.  We treat it separately
   only if the struct is larger; here it fits inside. */

void FUN_8001FE24(void)
{
    /* --- stores in exact execution order --- */

    /* 1 */  *(unsigned int  *)0x8005FBA4 = 0;   /* word  */
    /* 2 */  *(unsigned char *)0x8005FB61 = 0;   /* byte  (jal delay slot) */

    int r = rand();                               /* non-negative */
    int choice = r % 4;                           /* 0..3 */

    /* 3 */  *(unsigned char *)0x8005FB50 = (unsigned char)choice;
    /* 4 */  *(unsigned char *)0x8005FB51 = 0;
    /* 5 */  *(unsigned char *)0x8005FB71 = 0;
    /* 6 */  *(unsigned char *)0x8005FB78 = 1;

    /* 7 – 16 iterations of the loop */
    unsigned char *p = (unsigned char *)0x8005FB79;
    int i;
    for (i = 0; i < 16; i++)
        p[i] = 0;

    /* 8 */  *(unsigned char *)0x8005FC7C = 0;
    /* 9 */  *(unsigned char *)0x8005FBBE = 0;
    /* 10 */ *(unsigned char *)0x8005FBD8 = 0;
    /* 11 */ *(unsigned int  *)0x8005FB90 = 0;
    /* 12 */ *(unsigned char *)0x8005FBBC = 0;
    /* 13 */ *(unsigned int  *)0x8005FB94 = 2;
    /* 14 */ *(unsigned char *)0x8005FBBD = 0;
    /* 15 */ *(unsigned short*)0x8005FB56 = 0;
    /* 16 */ *(unsigned char *)0x8005FB4C = 0;
}
```

> **Note on ordering:** The C compiler is free to reorder independent stores; the assembly order above is the *execution* order and is preserved only because each store is to a distinct address with no data dependency. The `rand()` call sits between stores 2 and 3, matching the `jal` position.

---

## 5. Plain-English explanation and game-context guess

**What the function does (Confirmed):**
It initialises a block of game state (roughly 300 bytes starting near `0x8005FB4C`) by:
- Clearing most fields to zero.
- Writing a **random value in {0, 1, 2, 3}** into one byte (`0x8005FB50`).
- Setting a 17-byte array (`0x8005FB78`) to `{1, 0, 0, …, 0}` (first element active, rest inactive).
- Setting a word field (`0x8005FB94`) to **2**.
- Zeroing a word at `0x8005FB90`.

**What the stored values likely mean (Guess):**

| Field | Value | Plausible meaning |
|-------|-------|-------------------|
| `0x8005FB50` = rand()%4 | 0–3 | A **randomly selected option** – e.g. one of four directions, four special-move types, four opponent AI patterns, or four stage variants. In a fighting game like *Bust a Groove 2*, a 4-way random pick is typical for choosing a random special technique or a random "groove" (combo) to open a round with. |
| `0x8005FB78[0]` = 1, rest 0 | flag array | A **selection / availability table** with 17 slots. Slot 0 is active, the other 16 are not. Could represent 17 possible items, techniques, or status flags where only the first is initially available. |
| `0x8005FB94` = 2 | word | A **count or mode** – e.g. "2 rounds remaining", "difficulty level 2", or "2 active fighters". |
| `0x8005FB90` = 0 | word | A **pointer or index** reset to zero (no current selection). |
| Remaining zeros | – | Clearing timers, score accumulators, animation state, and other per-round fields before a new round begins. |

**Overall (Guess):** This is most likely a **per-round or per-battle initialisation routine** that resets the fight state, picks a random 4-way parameter (opponent behaviour, opening move, or stage modifier), and sets up a 17-slot table (perhaps a list of available "Groove" combos or item slots) with only the first slot active. The `field_0x94 = 2` could indicate the number of rounds in the set or the number of active players.