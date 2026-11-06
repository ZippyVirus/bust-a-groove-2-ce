<!-- MANUALLY MAINTAINED. -->
# Game Flow decompilation (BAG2 CE)

Readable, traceable analysis of the **Game Flow** overlay (BUST2.BIN entry 4, RAM
`8008F6C0`), the code that runs a match: 1P story, VS and Practice flow, the beat
engine and judging, scoring and attacks, Fever Time, the in-match HUD, continue and
retry, and route progression. It follows the same conventions as
`../character_select/`. It is **not** recompilable source.

Start here:

1. [FLOW.md](FLOW.md): how a match runs, state by state; CE changes; where to start reading.
   [BATTLE.md](BATTLE.md): the complete 1v1 battle rules (input, judging, scoring, turns,
   attacks, Fever) with the code behind each rule.
2. [coverage.md](coverage.md): what is covered, what is uncertain, and the data map.

## Layout

| Path | Kind | What |
| --- | --- | --- |
| `README.md`, `FLOW.md`, `BATTLE.md`, `coverage.md` | manual (coverage tables generated) | documentation |
| `annotations.json` | **manual, source of truth** | names, prototypes, comments, labels, globals, confidence, evidence |
| `../main_executable/annotations.json` | **manual, shared** | Main Executable routines/globals used here and by Character Select |
| `symbols.csv` | generated | component, address, name, kind, confidence, evidence |
| `readable/bag2_game_flow_types.h` | manual | structures and enums; also imported into Ghidra (`/BAG2CE_GameFlow`) |
| `readable/game_flow_globals.h` | generated | one `RAM(type, address)` define per named global |
| `readable/game_flow/*.c` | manual | readable C for all 99 functions, grouped by responsibility |
| `raw/studio/*.c` | generated | Studio decompiler output |
| `raw/linked/*.c` | generated | decompiler output from a throwaway image of Game Flow + main exe |
| `raw/external/*.c` | generated | the main-exe routines Game Flow calls |
| `raw/linked/_analysis_extra_functions.csv` | generated | entries auto-analysis proposed and that were rejected (see coverage.md) |

Readable C files:

| File | Contents |
| --- | --- |
| `hud_lamp_meter_and_popups.c` | centre lamp meter, judgement pop-up words and their glyphs |
| `hud_words_banners_panels.c` | pop-up letters, banners, STAGE/CONTINUE/result banners, name labels, score panels |
| `hud_score_and_match_setup.c` | score panels and digits, attack stock, button pop-ups, RETRY/QUIT box, `Match_Prepare`, `Match_Update`, unlocks |
| `flow_pause_sound_gauge.c` | `GameFlow_Init`/`Update`/`FinishMatch`, pause menu, loop sounds, command row and Practice timing gauge, match steps 0..3 |
| `match_end_vs_practice.c` | match end and Fever Time, chart loading, command selection, CPU input, VS mode, Practice mode and replay |
| `match_update_frame.c` | `Match_UpdateFrame`, the per-frame match routine (beat engine, judging, scoring, attacks, animation) |

## How this was produced

1. Inventory in Studio (98 functions, none named) and the current bytes
   (baseline + `patches/ghidra/edits.json`, equal to the candidate disc).
2. A linked headless image (Game Flow + main exe, with auto-analysis to recover
   `switch` jump tables) for pseudocode in which main-exe routines are named.
3. Six analysts each covered one address slice from the pseudocode and the
   instructions, producing names, comments, types and readable C. The coordinator
   merged them: one name per address, one canonical structure per memory layout.
   Where slices disagreed, the reading the code supports was chosen and checked
   (e.g. `MatchSide +0x18/+0x1A`).
4. Four reviewers harmonized each readable C file with the merged names and types and
   re-checked every function against the pseudocode and the instructions.
5. Annotations applied to Studio (Game Flow and, for the shared routines, Main
   Executable) and saved; bytes verified unchanged.

Every CE change in the overlay was found by diffing against the retail entry 4 and is
listed in `FLOW.md`.

## Confidence words

**Confirmed** = read from the current instructions/data or established docs;
**Likely** = consistent with all uses found, not runtime-verified; **Unknown** = the
thing exists but its role is not established. Most Game Flow names are **Likely**: the
code was read carefully, but nothing was checked at run time in this task.

## Regenerating

```bash
python decomp/tools/export_decomp.py game_flow symbols
```

```bash
python decomp/tools/export_decomp.py game_flow header
```

```bash
python decomp/tools/export_decomp.py game_flow linked
```

```bash
python decomp/tools/export_decomp.py game_flow studio
```

To re-apply the annotations to Studio, run `BAG2CE_ApplyAnnotations` with the
arguments `<path to decomp/game_flow/annotations.json> studio`, then save Game Flow and
Main Executable. Re-running is idempotent. After any headless run, touch
`ghidra/scripts/BAG2CE_ApplyAnnotations.java` before running it in the GUI.

## Limitations

- Readable C is a representation, not source: it is not compiled or tested and is
  not guaranteed behaviour-equivalent. Each function header says what it was checked
  against.
- Nothing here was runtime-tested. Text inside HUD images (banner words, pop-up
  words) is inferred from glyph patterns only and marked as such.
- Character-specific branches use character ids; names for ids 12-17 remain Likely.
- `raw/` contains decompiled retail game code; decide whether it belongs in version
  control before committing it.

## Enabled debug-match C

`c_build/debug_match.c` is now a persistent editable C input, compiled by
**Build Edited C.cmd** into the existing Studio programs. It owns the complete
`GameFlow_FinishMatch` at 80096A94, the resident `CE_DebugScene_LoadStep` at
8002D8D8, and `CE_EndingViewerDispatch` at 8002ED4C. Other functions in the
readable Game Flow analysis remain diagnostic unless explicitly allowlisted.
The enabled match-finish source is this file; its older readable reconstruction
in flow_pause_sound_gauge.c records the pre-change behavior.

`SelectState_ExitFade` is enabled in the existing select_flow.c. It compiles
into Select Extension's checked zero padding 800A1900..800A1FFF. The original
callable entry at 80090B50 becomes an eight-byte jump. The previous CE debug
finish fragment is unused by that complete C replacement and is repurposed,
with its exact previous bytes pinned, for the ordinary scene-loader wrapper.
CE_SelectedStage at 8002D944 immediately follows and is preserved.

Request marker 2 opens the debug picker; marker 3 identifies its one active
battle. The native scene loader sees VS mode only during its synchronous calls,
then the wrapper restores the CPU-battle mode. Match finish checks marker 3
before score accumulation, route advancement, endings or campaign unlocks. It
clears the debug marker/stage override and queues Options (overlay 4, init state 20, followed by update state 21).
Ending Viewer still uses marker 1. Normal campaigns retain the original finish
branches. Actual tests and limitations: notes/debug_single_stage/HANDOFF.md.
