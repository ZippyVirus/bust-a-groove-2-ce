# Analysis of FUN_8001FE24 (Bust a Groove 2)

## 1. Every global write, in execution order

| # | PC | Address | Width | Value |
|---|---|---|---|---|
| 1 | 0x8001FE34 | 0x8005FBA4 | word (4 B) | 0 |
| 2 | 0x8001FE3C | 0x8005FB61 | byte | 0 |
| 3 | 0x8001FE74 | 0x8005FB50 | byte | `rand() % 4` → 0, 1, 2, or 3 |
| 4 | 0x8001FE80 | 0x8005FB51 | byte | 0 |
| 5 | 0x8001FE84 | 0x8005FB71 | byte | 0 |
| 6 | 0x8001FE88 | 0x8005FB78 | byte | 1 |
| 7 | 0x8001FE90 ×16 | 0x8005FB79 … 0x8005FB88 | byte (×16) | 0 |
| 8 | 0x8001FEAC | 0x8005FC7C | byte | 0 |
| 9 | 0x8001FEBC | 0x8005FBBE | byte | 0 |
| 10 | 0x8001FEC4 | 0x8005FBD8 | byte | 0 |
| 11 | 0x8001FECC | 0x8005FB90 | word (4 B) | 0 |
| 12 | 0x8001FED0 | 0x8005FBBC | byte | 0 |
| 13 | 0x8001FED4 | 0x8005FB94 | word (4 B) | 2 |
| 14 | 0x8001FEDC | 0x8005FBBD | byte | 0 |
| 15 | 0x8001FEE4 | 0x8005FB56 | halfword (2 B) | 0 |
| 16 | 0x8001FEE8 | 0x8005FB4C | byte | 0 |

All values are **Confirmed** (read directly from the `sb`/`sh`/`sw` instructions and resolved addresses).

---

## 2. The store at 0x8001FE74 and the bgez / addiu 3 / sra / sll / subu sequence

**What is stored (Confirmed):**
The byte written to 0x8005FB50 is `rand() % 4`, i.e. a value in {0, 1, 2, 3}.

**Why the sequence exists (Confirmed for the arithmetic, Guess for the purpose):**

```
8001FE40  move    $v1, $v0          # v1 = rand()  (non-negative per problem statement)
8001FE44  bgez    $v1, 0x8001FE50   # if v1 >= 0 → skip the correction
8001FE48  addiu   $a2, $zero, 1    # delay-slot: a2 = 1  (ALWAYS executes)
8001FE4C  addiu   $v0, $v1, 3      # v0 = v1 + 3   (only if v1 < 0)
8001FE50  ...
8001FE60  sra     $v0, $v0, 2      # v0 = v0 >> 2  (arithmetic)
8001FE64  sll     $v0, $v0, 2      # v0 = v0 << 2  (logical)
8001FE68  subu    $v0, $v1, $v0    # v0 = v1 − (v1 rounded down to multiple of 4)
```

Because `rand()` is guaranteed non-negative, the `bgez` is **always taken** and the `addiu $v0, $v1, 3` at 0x8001FE4C is **dead code**. The live path is simply:

```
v0 = (v0 >> 2) << 2      // largest multiple of 4 ≤ v0  (for v0 ≥ 0)
v0 = v1 − v0             // = v1 mod 4
```

The `+3` correction is the standard idiom for making `sra`/`sll` compute a **modulo that rounds toward zero** for negative operands (e.g. −5 → −1 instead of 3). It is defensive dead code here. **Confirmed** that the arithmetic yields `v1 % 4` for all non-negative v1.

**Guess:** the value 0–3 is a random "direction" or "event type" for the upcoming turn (Bust a Groove 2 is a 4-direction turn-based fighter).

---

## 3. The loop at 0x8001FE8C–0x8001FEA0

**Confirmed:**

| Detail | Value |
|---|---|
| Base address (`a3`) | 0x8005FB78 |
| Loop counter start (`a2`) | 1 (set in the bgez delay-slot at 0x8001FE48) |
| Body | `sb $zero, (a2 + 0x8005FB78)` then `a2++` |
| Exit test | `sltiu $v0, $a2, 0x11` → loop while `a2 < 17` |
| Iterations | a2 = 1, 2, …, 16 → **16 iterations** |
| Addresses written | 0x8005FB79, 0x8005FB7A, …, 0x8005FB88 |
| Value written | 0 (byte) each time |

The byte at 0x8005FB78 itself was set to **1** one instruction earlier (0x8001FE88). So the 17-byte region 0x8005FB78–0x8005FB88 ends up as:

```
[1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```

**Guess:** this is a "move/attack queue" or "action buffer" whose first byte is a count (= 1, perhaps meaning "one pending action") followed by 16 bytes of zeroed payload.

---

## 4. Equivalent C

```c
/*
 * Global structure (all addresses in the 0x8005FB4C – 0x8005FC7C range).
 * Names are guesses based on position, width, and value written.
 */

typedef struct {
    /* 0x8005FB4C */
    unsigned char  flag_0x4C;          // byte   – always 0 here
    /* 0x8005FB4D */
    unsigned char  pad_0x4D;           // (not written)
    /* 0x8005FB4E */
    unsigned char  pad_0x4E;           // (not written)
    /* 0x8005FB4F */
    unsigned char  pad_0x4F;           // (not written)
    /* 0x8005FB50 */
    unsigned char  random_choice;      // byte   – rand() % 4  (0-3)
    /* 0x8005FB51 */
    unsigned char  flag_0x51;          // byte   – always 0
    /* 0x8005FB52-55 */
    unsigned char  pad_0x52[4];        // (not written)
    /* 0x8005FB56 */
    unsigned short counter_0x56;       // halfword – always 0
    /* 0x8005FB58-60 */
    unsigned char  pad_0x58[9];        // (not written)
    /* 0x8005FB61 */
    unsigned char  flag_0x61;          // byte   – always 0
    /* 0x8005FB62-70 */
    unsigned char  pad_0x62[0xEF];     // (not written)
    /* 0x8005FB71 */
    unsigned char  flag_0x71;          // byte   – always 0
    /* 0x8005FB72-77 */
    unsigned char  pad_0x72[6];        // (not written)
    /* 0x8005FB78 */
    unsigned char  action_count;       // byte   – set to 1
    /* 0x8005FB79-88 */
    unsigned char  action_buffer[16];  // 16 bytes – zeroed
    /* 0x8005FB89-8F */
    unsigned char  pad_0x89[7];        // (not written)
    /* 0x8005FB90 */
    int            value_0x90;         // word   – set to 0
    /* 0x8005FB94 */
    int            phase_0x94;         // word   – set to 2
    /* 0x8005FB98-9F */
    unsigned char  pad_0x98[8];        // (not written)
    /* 0x8005FBA0-BA3 */
    unsigned char  pad_0xA0[4];        // (not written)
    /* 0x8005FBA4 */
    int            value_0xA4;         // word   – set to 0
    /* 0x8005FBA8-BB */
    unsigned char  pad_0xA8[0x16];     // (not written)
    /* 0x8005FBBE */
    unsigned char  flag_0xBE;          // byte   – always 0
    /* 0x8005FBBF */
    unsigned char  pad_0xBF;           // (not written)
    /* 0x8005FBC0-BB */
    unsigned char  pad_0xC0[0xC];      // (not written)
    /* 0x8005FBBC */
    unsigned char  flag_0xBC;          // byte   – always 0
    /* 0x8005FBBD */
    unsigned char  flag_0xBD;          // byte   – always 0
    /* 0x8005FBBE is already above; 0x8005FBC0-DB pad */
    unsigned char  pad_0xBE[0x1A];     // (not written)
    /* 0x8005FBD8 */
    unsigned char  flag_0xD8;          // byte   – always 0
    /* 0x8005FBD9-C7B */
    unsigned char  pad_0xD9[0x103];    // (not written)
    /* 0x8005FC7C */
    unsigned char  flag_0xC7C;         // byte   – always 0
} TurnState;

/* Single global instance (address 0x8005FB4C) */
extern TurnState g_turn_state;

#include <stdlib.h>   // rand()

void FUN_8001FE24(void)
{
    /* Stores in exact execution order */

    g_turn_state.value_0xA4   = 0;          // sw, 0x8005FBA4
    g_turn_state.flag_0x61    = 0;          // sb, 0x8005FB61  (jal delay slot)

    int r = rand();

    g_turn_state.random_choice = (unsigned char)(r % 4);  // sb, 0x8005FB50
    g_turn_state.flag_0x51    = 0;          // sb, 0x8005FB51
    g_turn_state.flag_0x71    = 0;          // sb, 0x8005FB71
    g_turn_state.action_count = 1;          // sb, 0x8005FB78

    for (int i = 1; i <= 16; i++)           // 16 iterations
        g_turn_state.action_buffer[i - 1] = 0;  // sb, 0x8005FB79..88

    g_turn_state.flag_0xC7C  = 0;          // sb, 0x8005FC7C
    g_turn_state.flag_0xBE   = 0;          // sb, 0x8005FBBE
    g_turn_state.flag_0xD8   = 0;          // sb, 0x8005FBD8
    g_turn_state.value_0x90  = 0;          // sw, 0x8005FB90
    g_turn_state.flag_0xBC   = 0;          // sb, 0x8005FBBC
    g_turn_state.phase_0x94  = 2;          // sw, 0x8005FB94
    g_turn_state.flag_0xBD   = 0;          // sb, 0x8005FBBD
    g_turn_state.counter_0x56 = 0;         // sh, 0x8005FB56
    g_turn_state.flag_0x4C   = 0;          // sb, 0x8005FB4C
}
```

> **Note:** The `bgez`/`addiu 3` path is dead code (rand() ≥ 0), so the C simply uses `r % 4`. The `a2 = 1` in the bgez delay-slot is the loop start value and is reflected in the `for` loop.

---

## 5. Plain-English explanation and game-context guess

**Confirmed:** The function initialises a ~304-byte global structure (0x8005FB4C – 0x8005FC7C). It:

1. Zeros most fields (flags, counters, a 16-byte buffer, two 32-bit values).
2. Stores `rand() % 4` (a value 0–3) into one byte field.
3. Sets one byte to **1** (a count or "active" flag).
4. Sets one 32-bit field to **2** (a phase/state code).
5. Returns void (no value in v0 at `jr ra`).

**Guess (all inferences, not confirmed by the code alone):**

Bust a Groove 2 is a **turn-based** fighting game where each "round" the CPU (or a scripted event) picks a direction (up / down / left / right) and the player must counter it. The structure at 0x8005FB4C is most likely a **per-round / per-turn state block**:

| Field | Guess |
|---|---|
| `random_choice` (rand % 4) | The CPU's random direction choice for this round (0 = up, 1 = down, 2 = left, 3 = right, or similar). |
| `action_count` = 1 | Number of pending actions / moves this round. |
| `action_buffer[16]` | Payload for those actions (move IDs, timing, etc.), pre-zeroed. |
| `phase_0x94` = 2 | Current game phase – possibly "player is choosing" or "round in progress" (phase 0 = intro, 1 = countdown, 2 = active, …). |
| Various zeroed flags | "Not yet resolved", "no bonus", "no interrupt", etc. |

The function is therefore a **round-initialisation / turn-reset routine**: it clears the previous round's state, rolls a new random CPU direction, and sets the phase to "active" so the game loop can proceed to the player-input stage. **Guess** throughout; only the mechanical effect of each store is **Confirmed**.