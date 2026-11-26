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

- Complete overlay (all routines C, commit 7555009a, overlay body sha256
  `49f238863b590f20f9e4db4c2ce69fde7db72362c5f2bb3eea9764d5b1058e05`), disc `BAG2_build/tests/gameflow-retail-full/
  GAMEFLOW_USA.bin` sha256 `0aa6cd09bdf78bcb1491e10672b92488be08f5e1d4bc9946aeb6cb9073016ad6` (31 BUST2.BIN sectors
  differ from retail, all inside entry 4; loader contract checked: 17 pinned entries at their retail addresses, data
  8009E920 0x4DC, BSS 8009EDFC 0x5C0, code ends by 8009E920). Cold boot, private DuckStation (port 2491), no exception
  (cop0 Cause INT at every check):
  - attract demo (HUD, scores, command rows, combo counter drawn);
  - 1P matches lost through the continue countdown and game over back to the title (twice);
  - pause mid-match, RETRY/QUIT menu drawn, Retry restarts the match (step 2);
  - ending handoff: route node poked to 7 and P1's score held above P2's until the match ended; GameFlow_FinishMatch
    took state 33 into the ending (state 27, Stage Play), the credits played;
  - challenger VS: pad 2 Start during a 1P match, VS select, VS match (state 19), back to 1P, title;
  - Practice: match, result screen (RESULT / FINISH COMBO / DANCE RATE / JUST COMMAND RATE / POINTS, RETRY/QUIT), QUIT
    back to the title menu.

## Status

- All 102 routines of the retail overlay (99 named, HudPopup_JitterNone and three empty stubs) are C, plus seven static
  helpers split out of Match_UpdateFrame. No routine executes extracted retail assembly.
- Differential suite (`--cases 4 --fuzz 12`): 102 of 102 pass; Match_UpdateFrame 396 captured cases at fuzz 32.
  89 routines on captured retail states, 13 on synthetic states only (no capture reached them): see the ledger.
- Exact byte matches: none claimed (modern GCC 12, `-O2 -G0 -fno-reorder-blocks -fno-inline-small-functions
  -fno-inline-functions-called-once -fno-ipa-ra`, a few routine-level attributes to keep frame sizes or fit pinned slots).
- Annotations (decomp/game_flow/annotations.json) name the retail C and its evidence for every routine.

## Remaining gaps and decisions

1. **Data tables are not C.** 8009E920..8009EDFB (1,243 bytes: glyph definitions, lamp/route/command/CPU/voice tables,
   the two handler tables) and the rodata word at 8008F6C0 are still extracted from the retail archive at build time
   (asm/data, never committed). The project rule forbids committing extracted game bytes; converting them to C arrays
   means committing that data as source. Needs a decision.
2. **Paths covered only by directed runs.** The agents' path-forcing and stack-argument fuzz scripts reached branches the
   suite does not (stage 11, continue countdown, Fever, mid-flight glyphs, challenger, stage skip, route branching, lamp
   states, controller removed). Their results are recorded as `path_forcing` / `questions` in retail_evidence.json.
   Since 2026-11-26 those scenarios are one committed tool, `tools/game_flow_directed.py` (forced globals by retail
   address per routine, stack/register argument presets, retail block coverage; the debug-only scripts were dropped).
   Reproduce after `split`/`build game_flow_retail` with `GAME_FLOW_CAPTURES` set:
   `python tools/game_flow_directed.py all --json decomp/game_flow/directed_results.json` (about 28 minutes). Result:
   47 routines, 34,732 trials, 0 differences; Match_UpdateFrame 632/640 retail blocks (suite alone 99), missing
   8009A6C0, 8009A7A0, 8009A7A8, 8009C940 and the four division traps. 340 Match_UpdateFrame trials are set aside
   because only the u/v of a command row's leading unknown buttons differ (retail takes them from the caller's s5/s6).
   Match_Prepare forces g_ActiveSide on every trial: a fuzzed side such as -40 indexes past g_PlayerCommandMode into
   g_PlayerCharacter, and GCC orders that load differently (undefined in C; the game only uses 0/1). Mutation check:
   changing the route-branch store in GameFlow_FinishMatch (`row[5]` to `row[4]`) passed the suite (52 cases) and
   failed 189 of 1,080 directed trials. Results are in decomp/game_flow/directed_results.json.
3. **Harness limits.** A call argument pointing into the routine's own stack frame counts as equal when both point into
   their frames (buffers filled by stubbed calls); stack arguments that some retail call site sets from a saved
   register are not compared (e.g. Font_DrawText's y/font/text); Hud_DrawBothSides' frame is 8 bytes smaller than
   retail, so stack addresses passed to RotMatrix differ when a glyph is mid-flight (layout, not behaviour).
4. **Inputs not captured from retail play:** Fever Time, the win/draw result screens, Campaign_RecordClearUnlocks,
   VsMatch_Update and a few others run only on synthetic or forced states.
5. **Not done:** real hardware; a full campaign won by play (the ending was reached by a RAM poke of the route node and
   scores); Ghidra renames in the shared Studio project (not touched); a fresh-checkout build (inputs come from the
   primary checkout's extracted/ and tools through bag2_decomp.project_file).

Parallel work, merged here: branches claude/gameflow-a..e-20261126 (worktrees C:/workspace/gfd-a..e-20261126).
