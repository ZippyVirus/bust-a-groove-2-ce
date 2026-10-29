# Analysis of FUN_8001FE24 (Bust a Groove 2, SLUS_011.59)

## 1. Complete list of global RAM writes

| Address | Width | Value | Instruction |
|---------|-------|-------|-------------|
| `0x8005FBA4` | word (4 B) | `0` | `sw $zero` at 0x8001FE34 |
| `0x8005FB61` | byte (1 B) | `0` | `sb $zero` at 0x8001FE3C |
| `0x8005FB50` | byte (1 B) | `rand() % 4` (0–3) | `sb $v0` at 0x8001FE74 |
| `0x8005FB51` | byte (1 B) | `0` | `sb $zero` at 0x8001FE80 |
| `0x8005FB71` | byte (1 B) | `0` | `sb $zero` at 0x8001FE84 |
| `0x8005FB78` | byte (1 B) | `1` | `sb $v1` at 0x8001FE88 |
| `0x8005FB79`–`0x8005FB88` | byte × 16 | `0` each | loop at 0x8001FE90 |
| `0x8005FC7C` | byte (1 B) | `0` | `sb $zero` at 0x8001FEAC |
| `0x8005FBBE` | byte (1 B) | `0` | `sb $zero` at 0x8001FEBC |
| `0x8005FBD8` | byte (1 B) | `0` | `sb $zero` at 0x8001FEC4 |
| `0x8005FB90` | word (4 B) | `0` | `sw $zero` at 0x8001FECC |
| `0x8005FBBC` | byte (1 B) | `0` | `sb $zero` at 0x8001FED0 |
| `0x8005FB94` | word (4 B) | `2` | `sw $v0` at 0x8001FED4 |
| `0x8005FBBD` | byte (1 B) | `0` | `sb $zero` at 0x8001FEDC |
| `0x8005FB56` | halfword (2 B) | `0` | `sh $zero` at 0x8001FEE4 |
| `0x8005FB4C` | byte (1 B) | `0` | `sb $zero` at 0x8001FEE8 |

All values **Confirmed** directly from the instructions.

---

## 2. The value stored at 0x8001FE74 and the bgez sequence

**The stored value:** `rand() % 4`, i.e. an integer in {0, 1, 2, 3}. **Confirmed.**

**Why the `bgez` / `addiu 3` / `sra` / `sll` / `subu` sequence exists:**

The compiler is computing `v1 % 4` using the classic "modulo by power-of-two" idiom that works for both positive and negative operands (rounding toward zero):

```
; v1 = rand() result (>= 0 per the problem statement)
; v0 = v1 (from the move at 0x8001FE40)

bgez  $v1, .Lskip      ; if v1 >= 0, skip the correction
addiu $v0, $v1, 3     ; v0 = v1 + 3   (only reached if v1 < 0)
.Lskip:
sra   $v0, $v0, 2     ; v0 = v0 >> 2  (arithmetic shift = divide by 4, floor)
sll   $v0, $v0, 2     ; v0 = (v0>>2)<<2  = v0 with low 2 bits cleared
subu  $v0, $v1, $v0   ; v0 = v1 - (v1 & ~3) = v1 mod 4
```

The `+3` correction ensures that for a negative `v1`, the arithmetic right-shift floors toward −∞, and the final subtraction yields a result in {0,1,2,3} (rounding toward zero). Because `rand()` is specified to return a non-negative value, the `bgez` is **always taken** and the `+3` path is dead code here. **Confirmed** that the sequence computes `v1 % 4`; **Confirmed** that the branch is always taken given the `rand()` contract.

The result is stored as a **byte** at `0x8005FB50`. **Confirmed.**

---

## 3. The loop at 0x8001FE8C–0x8001FEA0

```
a2 = 1                          (set in the bgez delay slot, 0x8001FE48)
a3 = 0x8005FB78                 (0x8001FE5C)

loop:
    sb  $zero, (a2 + a3)       ; store 0 byte at address (a2 + 0x8005FB78)
    a2++
    if (a2 < 0x11) goto loop   ; sltiu + bnez
```

**Addresses written:** `0x8005FB79`, `0x8005FB7A`, …, `0x8005FB88` (16 consecutive bytes). **Confirmed** (a2 runs from 1 to 16 inclusive; 16 < 0x11 = 17 is the last true comparison).

**Value written:** `0` (byte) at each. **Confirmed.**

**Iteration count:** 16. **Confirmed** (a2 starts at 1, increments to 17, loop exits when a2 = 17 because 17 < 17 is false).

The byte at `0x8005FB78` itself is written just before the loop (set to 1 at 0x8001FE88), so the full region `0x8005FB78`–`0x8005FB88` (17 bytes) ends up as `{1, 0, 0, …, 0}`. **Confirmed.**

---

## 4. Equivalent C code

```c
/* Globals (addresses as resolved; names are neutral placeholders) */
static unsigned char g_8005FB4C;          /* 0x8005FB4C */
static unsigned char g_8005FB50;          /* 0x8005FB50 – random selector 0-3 */
static unsigned char g_8005FB51;          /* 0x8005FB51 – flag */
static unsigned short g_8005FB56;         /* 0x8005FB56 – halfword value */
static unsigned char g_8005FB61;          /* 0x8005FB61 – flag */
static unsigned char g_8005FB71;          /* 0x8005FB71 – flag */
static unsigned char g_8005FB78;          /* 0x8005FB78 – count (set to 1) */
static unsigned char g_8005FB79[16];      /* 0x8005FB79-0x8005FB88 – 16-byte buffer */
static int           g_8005FB90;          /* 0x8005FB90 – pointer/value (zeroed) */
static int           g_8005FB94;          /* 0x8005FB94 – count/type (set to 2) */
static int           g_8005FBA4;          /* 0x8005FBA4 – pointer/value (zeroed) */
static unsigned char g_8005FBBC;          /* 0x8005FBBC – pointer byte (zeroed) */
static unsigned char g_8005FBBD;          /* 0x8005FBBD – flag */
static unsigned char g_8005FBBE;          /* 0x8005FBBE – flag */
static unsigned char g_8005FBD8;          /* 0x8005FBD8 – flag */
static unsigned char g_8005FC7C;          /* 0x8005FC7C – flag */

void FUN_8001FE24(void)
{
    int r;

    /* --- stores in the order the code performs them --- */

    g_8005FBA4 = 0;                       /* sw  at 0x8001FE34 */

    r = rand();                           /* jal at 0x8001FE38 */

    g_8005FB61 = 0;                       /* sb  at 0x8001FE3C */

    /* r is non-negative, so the bgez is always taken; the +3 path is dead */
    g_8005FB50 = (unsigned char)(r % 4);  /* sb  at 0x8001FE74 */

    g_8005FB51 = 0;                       /* sb  at 0x8001FE80 */
    g_8005FB71 = 0;                       /* sb  at 0x8001FE84 */
    g_8005FB78 = 1;                       /* sb  at 0x8001FE88 */

    /* 16-byte zero fill */
    {
        int i;
        for (i = 0; i < 16; i++)
            g_8005FB79[i] = 0;            /* loop 0x8001FE8C-0x8001FEA0 */
    }

    g_8005FC7C = 0;                       /* sb  at 0x8001FEAC */
    g_8005FBBE = 0;                       /* sb  at 0x8001FEBC */
    g_8005FBD8 = 0;                       /* sb  at 0x8001FEC4 */
    g_8005FB90 = 0;                       /* sw  at 0x8001FECC */
    g_8005FBBC = 0;                       /* sb  at 0x8001FED0 */
    g_8005FB94 = 2;                       /* sw  at 0x8001FED4 */
    g_8005FBBD = 0;                       /* sb  at 0x8001FEDC */
    g_8005FB56 = 0;                       /* sh  at 0x8001FEE4 */
    g_8005FB4C = 0;                       /* sb  at 0x8001FEE8 */
}
```

Every global listed in §1 appears exactly once in the C, in the same order as the stores. **Confirmed.**

---

## 5. Plain-English explanation and game-meaning guess

**What the function does (Confirmed):**
It is a one-shot initialisation routine. It:

1. Calls `rand()` and stores the result modulo 4 (a value 0–3) into `0x8005FB50`.
2. Zero-initialises roughly 20 small global variables / flags / pointers spread across `0x8005FB4C`–`0x8005FC7C`.
3. Sets a counter at `0x8005FB78` to **1** and the 16 bytes following it to **0** (a small fixed-size table or queue).
4. Sets the word at `0x8005FB94` to **2** (a sub-count, type tag, or "number of items" field).
5. Zeroes the word at `0x8005FB90` (likely a pointer that will later be filled in).

It does **not** return a value (v0 is clobbered before `jr $ra`). **Confirmed.**

**What the stored values likely mean for the game (Guess):**

- `0x8005FB50` = `rand() % 4`: a **random selector** choosing one of four variants. In a rhythm game like Bust a Groove 2 this is most plausibly a random pattern / difficulty modifier / event type for the next song or gameplay segment. The fact that `FUN_80033324` reads it (cross-reference table) supports "a value consumed later by game logic."

- `0x8005FB78` = 1 with 16 zero bytes after it: a **small queue or slot table** (16 slots) with an active-count of 1. In a rhythm game this could be the number of active "groove" modifiers, combo multipliers, or random-event slots that will be populated during a song.

- `0x8005FB94` = 2: a **count or type tag** (e.g. "2 items pending" or "mode 2"). Paired with the zeroed pointer at `0x8005FB90`, this looks like a small linked-list or array header (pointer + length).

- The many zeroed flags (`0x8005FB4C`, `0x8005FB51`, `0x8005FB56`, `0x8005FB61`, `0x8005FB71`, `0x8005FBBD`, `0x8005FBBE`, `0x8005FBD8`, `0x8005FC7C`): **state-reset flags** for a subsystem (e.g. "no event active", "no bonus triggered", "no special mode"). The function is called to reset this subsystem before a new round/song begins.

- `0x8005FBA4` = 0 (word): likely a **pointer** (zeroed to NULL) that will be assigned later, or a large counter reset to zero.

Overall **Guess**: this is the **"start-of-round / start-of-song initialisation"** for a random-event or bonus system in Bust a Groove 2. It picks a random variant (0–3), resets all event flags, clears a 16-slot table, and sets up a small data structure (pointer + count = 2) that the gameplay code (`FUN_80033324`, `FUN_8001E7B4`, `FUN_8001DFE8`, etc.) will read and modify during play.