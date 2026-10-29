# Answer key: qwen decomp test (campaign start, SLUS_011.59 `0x8001FE24`)

The prompt is in `qwen_test_prompt.txt`. Paste it as is into Open WebUI with qwen3.8:27b selected. First set
**Chat Controls > Context Length = 32768**. At 16K, qwen's thinking used up the space and its answer was cut off.

The disassembly comes from the original US executable. The meaning of each value is from
`notes/RANDOM_OPPONENTS_RESEARCH.md` (route table, node, node states). That part is confirmed from the code
only; it was not checked in the emulator.

## Q1: every global write (16 store instructions)

All addresses are `0x80060000` plus a negative offset. Give 1 point for each correct address with its width and value.

| PC | Address | Width | Value | Meaning (known) |
|---|---|---|---|---|
| FE34 | 0x8005FBA4 | word | 0 | unknown |
| FE3C | 0x8005FB61 | byte | 0 | unknown (store in the `jal` delay slot, runs before rand) |
| FE74 | **0x8005FB50** | byte | rand() % 4 = 0..3 | **route A-D** |
| FE80 | 0x8005FB51 | byte | 0 | unknown |
| FE84 | 0x8005FB71 | byte | 0 | unknown |
| FE88 | 0x8005FB78 | byte | 1 | node-state[0] = 1 |
| FE90 (loop) | 0x8005FB79..0x8005FB88 | byte x16 | 0 | node-state[1..16] = 0 |
| FEAC | **0x8005FC7C** | byte | 0 | **current node = 0** |
| FEBC | 0x8005FBBE | byte | 0 | branch flag (used by node advance) |
| FEC4 | 0x8005FBD8 | byte | 0 | branch flag (used by node advance) |
| FECC | 0x8005FB90 | word | 0 | unknown |
| FED0 | 0x8005FBBC | byte | 0 | unknown |
| FED4 | 0x8005FB94 | word | 2 | unknown (`$a0` = 0x8005FB90, +4) |
| FEDC | 0x8005FBBD | byte | 0 | unknown (`$v1` = 0x8005FBBC, +1) |
| FEE4 | 0x8005FB56 | halfword | 0 | current opponent id |
| FEE8 | 0x8005FB4C | byte | 0 | unknown |

Common traps:
- The `-0x45C`, `-0x428` and `-0x384` sums. In our runs the models wrote FB44 / BAA4, FCD8 / BB98 and C27C.
- FED4 writes to `0x8005FB94`, not `0x80060004`.

## Q2: the route value

- The stored value is **0, 1, 2 or 3**. rand() is never negative, so it is just `r & 3`.
- `bgez` is taken for r >= 0. Its delay slot is `addiu $a2,1`, not the `+3`. The `addiu $v0,$v1,3` at FE4C runs
  **only when r < 0**, which is the compiler's rounding fix for signed `%`.
- Fail it if the answer says the value can be negative, or if it calls `addiu ... 3` a delay slot.

## Q3: the loop

- It writes 0 to 0x8005FB79..0x8005FB88 in **16 iterations**, with `$a2` running from 1 to 16.
- Byte 0x8005FB78 was already set to 1 just before the loop. Together that makes a 17-entry array = {1, 0 x16}.
- Bonus: the `addu` in the `bnez` delay slot computes the next address.

## Q4: C (reference)

```c
extern u8  g_route;          /* 0x8005FB50 */
extern u8  g_node;           /* 0x8005FC7C */
extern u8  g_node_state[17]; /* 0x8005FB78 */
extern s16 g_opponent;       /* 0x8005FB56 */

void campaign_new(void) {
    g_unk_FBA4 = 0;
    g_unk_FB61 = 0;
    g_route = rand() % 4;
    g_unk_FB51 = 0;
    g_unk_FB71 = 0;
    g_node_state[0] = 1;
    for (int i = 1; i < 17; i++) g_node_state[i] = 0;
    g_node = 0;
    g_branch_flag_FBBE = 0;
    g_branch_flag_FBD8 = 0;
    g_unk_FB90 = 0;  g_unk_FBBC = 0;  g_unk_FB94 = 2;  g_unk_FBBD = 0;
    g_opponent = 0;
    g_unk_FB4C = 0;
}
```

## Q5: purpose

Full marks: it picks one of 4 campaign routes at random, and resets progress to the first node (node 0 unlocked,
the rest locked). Half marks: "random start configuration and reset of progress state". In our earlier test no model
worked out that it is the route picker.

## Scoring so far (via the API, 16K context)

| model | address errors / 16 | Q2 | notes |
|---|---|---|---|
| qwen3.8:27b | 2 | correct | answer cut off before Q4 because the 16K context filled up |
| gpt-oss:20b | 3 | wrong (negative values) | fast |
