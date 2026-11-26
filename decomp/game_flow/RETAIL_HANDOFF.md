# Retail USA Game Flow: functional decompilation, handoff

Task started 2026-11-25. Worktree `C:/workspace/gameflow-decomp-20261125`, branch `claude/gameflow-decomp-20261125`
(base: candidate-20261110 bccd0a5). Instruction commit read: 760826b (verify the vanilla component first; one author per
commit, no co-author trailers). Scope: the retail Game Flow overlay only; no CE code in `src/game_flow_retail`.

## Target and inputs (verified from local files)

| Item | Value |
| --- | --- |
| Retail executable `extracted/USA/SLUS_011.59` | sha256 `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` (load 80010000, entry 80038270) |
| Retail archive `extracted/USA/BUST2.BIN` | sha256 `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| Original disc `roms/Bust A Groove 2 (USA).bin` | sha256 `b0384d6210808da733275f3909947ac990ee13e73748df51cdf8ac7b70814d30` |
| Mode table 80052CBC | halfwords {4,6,5,3,2,0}: mode 0 (Game Flow) = archive entry 4 |
| Entry 4 | DBI_ payload 63,303 B, sha256 `2eef43bbc8144db2db8afac7280aeedf777f872d1e7544eb9ad5d10cbe2f13da`; body 0xF73B B at 8008F6C0 (sha256 `31cc1540…`); second header word 0x12D70E: Dbi_Install clears to 801CC509 |
| Layout | jump tables/strings 8008F6C0..8008F864, code ..8009E920, data tables ..8009EDFB, overlay BSS 8009EDFC..8009F3BC |

## Build commands

```
python tools/bag2_decomp.py build game_flow_retail            # overlay from src/game_flow_retail (C + remaining INCLUDE_ASM)
python tools/bag2_decomp.py build game_flow_retail --match    # byte identity (holds only while every routine is assembly)
python tools/game_flow_diff.py [NAMES] --cases 4 --fuzz 12 [--record]   # differential test vs the retail bytes
python tools/game_flow_ledger.py                              # decomp/game_flow/RETAIL_LEDGER.md + retail_ledger.csv
python tools/game_flow_retail_disc.py                         # BAG2_build/tests/gameflow-retail/GAMEFLOW_USA.cue
python tools/game_flow_capture.py --cue <disc> [--attach]     # retail input capture (private DuckStation, port 2491)
```

## Interfaces (ledger section "Entries kept at their retail addresses")

- Resident executable -> Game Flow: state table 8004F778 states 14/15/18/19/22/23 (GameFlow_Init/Update, VsMatch_Init/
  Update, Practice_Init/Update); executable jal sites to Chart_Load, Hud_ResetMatchState, LoopSfx_StartPair,
  LoopSfx_UpdateFade, Match_ResetState, Match_UpdateFrame.
- Character overlays -> Game Flow: 72 retail copies call Dancer_StartVibration (800976AC).
- Game Flow -> executable: 50 targets (ledger); -> character/stage overlays: only through executable tables and jalr.
- Callback tables inside Game Flow data: jitter handlers 8009EA9C {HudPopup_JitterGlyph, HudPopup_JitterNone}, lamp-meter
  handlers 8009EB18 {LampMeter_Update, LampMeter_UpdateMatchFinale}.
- These 13 routines are pinned at their retail addresses by the build; data and BSS are pinned at 8009E920; everything
  else links where it fits (`pinned_layout`).

## Evidence model

- `differential N captured`: N harness runs (captured retail states + fuzz variants) agree on v0 (non-void), the ordered
  calls out of the overlay with their arguments, RAM outside the code area and stack, scratchpad and I/O writes.
- `differential N synthetic`: no capture of that routine yet; a captured Game Flow state with randomized arguments.
- `asm relocated, checked 1`: still retail assembly, one captured case after relocation.
- Exact byte matches are recorded separately (none claimed for C routines: modern GCC).
- Harness self-test: deliberate mutations of a global store, a call argument and a return value are all reported.

## Runtime evidence

- Retail captures (inputs): original USA disc, private DuckStation `C:/workspace/ds_gameflow_20261125` (PID 43056, MCP
  2491, own memory card): attract demo, 1P matches (lose, pause, Retry, continue, game over, Hiro), Practice, a challenger
  VS match. Captures under BAG2_build/decomp/game_flow_retail/captures (not committed: game RAM).
- Built disc, batches 1-4 (36 routines in C, commit 6bcd5595 overlay): cold boot, 1P match to game over, title, second
  1P match running: no fault.

## Status and next steps

See RETAIL_LEDGER.md for per-routine status. Remaining work is tracked there.
