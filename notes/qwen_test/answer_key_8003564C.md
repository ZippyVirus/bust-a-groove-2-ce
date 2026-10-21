# Answer key: XA file lookup at boot (USA `0x8003564C`)

Written before the qwen runs from `docs/RESEARCH.md`, `docs/ENDINGS.md`, `docs/LEARNING.md` and the
disassembly of `extracted/USA/SLUS_011.59` (`0x8003564C`-`0x800356F4`, 43 instructions).
Status is static reading only unless marked.

## Control flow

1. `0x80035660` calls `0x80040DFC` until it returns non-zero (`beqz v0` back to the call). **Likely** the SDK's
   `CdInit` (waits for the CD system to come up).
2. `s2 = 0x8008A338` (XA file position table), `s1 = 0x80056B78` (table of 4 pointers to the strings
   `\XA\BUST2_01.XA;1` to `\XA\BUST2_04.XA;1`, **Confirmed** in `docs/RESEARCH.md`), `s0 = 3`.
3. Loop over 4 files (`s0` = 3, 2, 1, 0; `bgez s0` exits when it goes to -1):
   - `a1 = *s1` (the name pointer), `a0 = sp+0x10` (a local `CdlFILE`), call `0x80040FCC` = **likely** `CdSearchFile`.
   - Retry the same file while the result is 0 or -1: `v0+1 < 2` unsigned is true only for v0 = -1 or 0.
   - Copy 4 bytes from `sp+0x10` (the start of `CdlFILE`, which is its `CdlLOC pos`) to `*s2` with
     `lwl/lwr` + `swl/swr` (an unaligned-safe 4-byte copy, i.e. a struct copy).
   - `s2 += 4`, `s1 += 4` (in the `bgez` delay slot).
4. Calls `0x800356F8`: XA state reset (it calls the XA stop function `0x800358C8`, sets the current track
   `0x8008A350` to -1, clears `0x8008A348`, `0x8008A35D` and `0x8008A354`, sets `0x8008A358` and `0x8008A34C`
   to -1, then sends CD command 0x0B Mute).
5. Stores byte `0x7F` to `0x8008A332` (in the `jal` delay slot) and calls `0x800359A0(0x7F)`, which sets the
   CD audio mix volume (`CdlATV`, halved and sent to both sides when the byte at `0x8005E6B8` is non-zero,
   probably a mono setting) through `0x8004431C` (**likely** `CdMix`). So `0x8008A332` is **likely** the
   current XA/CD volume, 0x7F = full.
6. Returns 0 (`move v0, zero` at `0x800356EC`).

## Scoring (10 points)

| Pts | Item |
|---|---|
| 2 | Globals: `0x8008A338` (4 × 4-byte disc positions, written), `0x80056B78` (4 pointers, read), `0x8008A332` (byte, 0x7F) |
| 1 | The wait-until-ready loop on `0x80040DFC` (CD init/ready) |
| 2 | The search loop runs 4 times (s0 = 3..0), retries a file while the result is 0 or -1, and explains `addiu 1` + `sltiu 2` |
| 1 | `lwl/lwr/swl/swr` = 4-byte copy of the `CdlLOC` from the local `CdlFILE` (no field-by-field misreading) |
| 1 | Correct delay-slot reading: `addiu a0, sp, 0x10` before the search call, `addiu s1, 4` in the `bgez` slot, `sb 0x7F` before the volume call |
| 1 | Returns 0 |
| 2 | Purpose: looks up the 4 XA music files on the disc at startup and caches their positions, then resets XA state and sets volume. 1 point for "finds files on the CD and stores their positions" without XA/music |

Common traps: calling `0x80040FCC` a read rather than a search; saying the loop runs 3 times; reading the
`lwl/lwr` pair as two separate values; missing that `0x8008A332` is written in a delay slot.
