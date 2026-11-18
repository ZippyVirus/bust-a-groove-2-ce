# Match_UpdateFrame D6: the bar judgement as compiled C

| | |
| --- | --- |
| Component | Game Flow overlay (BUST2.BIN entry 4), `Match_UpdateFrame` section D6, `8009AD30..8009C5FB` |
| Lifetime | every frame of a match (1P, VS, Practice, attract demo); does work once per bar |
| Source of truth | [`match_judge.c`](match_judge.c) (`Match_JudgeBar`), since 2026-11-17 on `claude/combat-rebalance-20261117` |
| Importer | `tools/timing_display.py` (same guarded Game Flow C pool as the timing HUD); `--offline` writes this checkout's export only |
| Retail comparison | `tools/test_match_judge_decomp.py`: native D6 bytes against the compiled C in unicorn, 20,000 randomized states, all RAM and the ordered callee list; 7 mutation checks; a second class repeats it on two built, relinked images |
| Kind | ORIGINAL LOGIC, RECONSTRUCTED, plus the CE CPU LEVEL adaptations that were already in the native bytes |

## How it is entered

`8009AD30: move a0,s2 / jal Match_JudgeBar / move a1,s3 / j 8009C69C / lui v1,0x8006`

`s2`/`s3` are D5's human flags. Liveness of the native function
(`notes/combat_rebalance_20261117/tools/liveness.py`) shows that section E reads nothing the block wrote except
`v1 = 0x80060000`, which the stub sets exactly as the native exit did. No branch, jump or data word in Game Flow
points into `8009AD44..8009C5FB`, so that range is plain room in the compiled pool.

## What it replaced

- The native block (6,348 bytes) with 25 CE words: the CPU LEVEL flag save and CPU-judgement test
  (`tools/options_menus/cpu_level.py`, retired there), four `cpu_level` reads, and the `CE_TimingNext` call
  (formerly a `CALLS` hook in `timing_display.py`, now a direct call from the C).
- `timing_display.D6_ADOPTED_SHA256` pins those pre-import bytes; any other edit inside D6 stops the import.

## Still binary around it

The rest of `Match_UpdateFrame` (D0 to D5, E to J), `Command_SelectNext`, `Cpu_AdvanceCommandInput`,
`Score_UpdateTier`, `Dancer_StartVibration`, the lamp meter and pop-ups, the main-executable pad judge
(readable and differential-tested, not source-built) and every character overlay.

## Space

Compiled size 5,992 bytes against 6,328 bytes of room: D6 alone frees 336 bytes (pool free 148 -> 484).
See `notes/combat_rebalance_20261117/SPACE.md`.
