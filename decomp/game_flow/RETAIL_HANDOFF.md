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
python tools/bag2_decomp.py build game_flow_retail            # overlay from src/game_flow_retail + decomp/game_flow/link only
python tools/bag2_decomp.py record-build game_flow_retail     # after a verified build: its hash becomes link/build.sha256
python tools/game_flow_diff.py [NAMES] --cases 4 --fuzz 12 [--record]   # differential test vs the retail bytes
python tools/game_flow_ledger.py                              # decomp/game_flow/RETAIL_LEDGER.md + retail_ledger.csv
python tools/game_flow_retail_disc.py                         # BAG2_build/tests/gameflow-retail/GAMEFLOW_USA.cue
python tools/game_flow_capture.py --cue <disc> [--attach]     # retail input capture (private DuckStation, port 2491)
python tools/bag2_decomp.py split game_flow_retail            # after a decomp/game_flow/retail_symbols.csv change
python tools/game_flow_fn_compare.py snapshot|compare F.json  # per-routine code identity between two builds
python tools/game_flow_directed.py all --json decomp/game_flow/directed_results.json   # forced paths (see gap 2)
python tools/game_flow_ghidra.py                              # private retail Ghidra program (never the shared Studio)
```

Build inputs (2026-11-26): `build` needs no retail archive and runs no split. It compiles src/game_flow_retail and links
with the committed `decomp/game_flow/link/` (splat's linker script and `externals.ld`, the addresses of every name outside
the overlay); pinned addresses come from the symbol lists. Every `split` refreshes that folder (commit what it changes),
and a build with a split present refuses a folder that disagrees with it. Without a split the build reports whether it
reproduces `link/build.sha256`, the image (0xF73C bytes, zero pad included) of the last verified build: `e09024ee…`,
whose body is the cold-booted `1bd63d9b…`. The image is a functional decompilation, not a matching one: pinned entries,
data and BSS sit at retail addresses, the other routines link where they fit. The verification tools (`game_flow_diff`,
`game_flow_directed`, `game_flow_ledger`, `game_flow_fn_compare`, the disc builder) still need `split` and the retail
archive, since they compare with retail.

Retail names: `decomp/game_flow/retail_symbols.csv` is read before the CE component's `symbols.csv` for this program
only; a renamed overlay label needs `split` before `build` (and the refreshed link folder committed). Record layouts: `src/game_flow_retail/game_flow_types.h`
(sizes and offsets asserted at compile time).

## Interfaces (ledger section "Entries kept at their retail addresses")

- Resident executable -> Game Flow: state table 8004F778 states 14/15/18/19/22/23 (GameFlow_Init/Update, VsMatch_Init/
  Update, Practice_Init/Update); executable jal sites to Chart_Load, Hud_ResetMatchState, LoopSfx_StartPair,
  LoopSfx_UpdateFade, Match_ResetState, Match_UpdateFrame.
- Character overlays -> Game Flow: 72 retail copies call Dancer_StartVibration (800976AC).
- Game Flow -> executable: 50 targets (ledger); -> character/stage overlays: only through executable tables and jalr.
- Callback tables inside Game Flow data: jitter handlers 8009EA9C {HudPopup_JitterGlyph, HudPopup_JitterNone}, lamp-meter
  handlers 8009EB18 {LampMeter_Update, LampMeter_UpdateMatchFinale}.
- These 17 routines are pinned at their retail addresses by the build; data and BSS are pinned at 8009E920; everything
  else links where it fits (`pinned_layout`).
- Resident data Game Flow writes for the executable (named in the analysis pass, retail_symbols.csv): the autosave exit
  triple 80060A40/44/48 (`g_AutosaveExitState` 33, `g_AutosaveExitNextState` 26, `g_AutosaveExitOverlayMode` 3: state
  32's exit step at exe 800256F0 copies them to g_GlobalState / g_NextState / g_NextOverlayMode, i.e. autosave, then the
  ending in overlay 3); scene buffers handed to the executable loader (`g_SharedArchiveBuffer` 800DDF88,
  `g_SceneLoadBuffer` 800DDF98, `g_P2ModelArea` 80155234, `g_StageCameraData` 8009F3C0); the save block `g_Save`
  (8004F650). Read from a stage overlay: `g_PanderStageEvent` (801E53C7, Pander's stage, Hiro_PlayVoice).
- Character overlays also call two empty routines right after Dancer_StartVibration (`Dancer_VibrationEventB/C`,
  800976D4/DC, same guard); `func_800962EC` has no reference anywhere (executable, every BUST2.BIN entry).

## Evidence model

- `differential N captured`: N harness runs (captured retail states + fuzz variants) agree on v0 (non-void), the ordered
  calls out of the overlay with their arguments, RAM outside the code area and stack, scratchpad and I/O writes.
- `differential N synthetic`: no capture of that routine yet; a captured Game Flow state with randomized arguments.
- `asm relocated, checked 1`: still retail assembly, one captured case after relocation.
- Exact byte matches are recorded separately (none claimed for C routines: modern GCC).
- Harness self-test: deliberate mutations of a global store, a call argument and a return value are all reported.
- Captures count only when the routine was really entered (`game_flow_diff.entry_kind`: a `jal` to it, a `jalr`, or a
  tail `j` from the called routine). Audit 2026-11-26: 87 of 749 retail captures were DuckStation execute-breakpoint
  stops at the address after the previous routine's `jr ra` delay slot (the next routine starts there), with the previous
  routine's registers; they are skipped by the harness and by the capture tool. Five routines had only such stops;
  VsMatch_Init/LoadScene/Exit got 12 genuine captures (challenger VS, 2026-11-26), FeverTime_Begin and LoopSfx_FadeSwell
  stay synthetic. GAME_FLOW_ALL_CAPTURES=1 restores the old behaviour.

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

- After the analysis pass (typed records and names, commit b39cdc60, overlay body sha256
  `1bd63d9b7c6f23b3542cf28d6be0b6a73e9bbd25beb5ee5da6792d9f208f3502`, disc `BAG2_build/tests/gameflow-retail-typed/GAMEFLOW_USA.bin` sha256
  `685fac14c8ad5f6116ecec47631d079558ec8afb59fba7e7cab41e9388b82265`, 31 BUST2.BIN sectors differ, all in entry 4). Cold
  boot, private DuckStation (port 2491), cop0 Cause INT at every check, screenshots in that folder's runtime/:
  - attract demo (DEMONSTRATION, HUD, lamp meter);
  - 1P match (command difficulty NORMAL), pause RETRY/QUIT drawn, Retry restarts at step 2;
  - challenger VS (pad 2 Start, VS select, state 19, back to the 1P match);
  - the 1P match lost: CONTINUE? countdown, game over, mode change to the title and the demo;
  - ending handoff (route node poked to 7, P1 score held above P2): state 27, Stage Play overlay 7, credits;
  - Practice from the title menu: LEVEL / POINTS / REST TIMES HUD and timing gauge, result screen with the replay
    dancing behind it, RETRY restarts, pause RETRY/QUIT, QUIT to the title and the demo.

## Analysis pass (2026-11-26)

- Names: every overlay and resident global the C used as `D_<address>` now has a name with evidence
  (decomp/game_flow/retail_symbols.csv: confidence and the retail instructions that show it); interior addresses became
  fields (g_MatchSide[n].attack_stock, g_Pad[n].pressed, g_RouteNodeState[9], g_LampMeter.event/matched/finale,
  g_HudSprites[n].clut/tpage, g_Save fields, g_SoundSlots[14].id). Left: `D_8008F6C0` (the overlay id word, rodata) and
  `func_800962EC` (empty, unreferenced).
- Types: game_flow_types.h holds MatchSide, SideAnim, PadState, SaveBlock, PracticeRecord, RouteBranch, ScorePanelFx,
  AttackStockAnim, ScoreCounter, ButtonPopup, HudTimSprite, NameLabelRecord, LampMeter/MeterColumn/MeterLamp,
  HudPopupSide/HudPopup/PopupGlyph/PopupGlyphDef, the GPU packets (DR_TPAGE, SPRT, TILE, POLY_FT4, POLY_GT4) and the
  established Actor fields. Raw offsets: 315 lines before, left only where a record's layout is not established (the
  per-side animation controllers g_SideAnimCtrl, the clip-table record FeverTime_Begin reads) and Chart_Load's halfword
  stream.
- Field corrections from retail loads/stores: MatchSide.attack_power u16, last_attacker s8, level s16 (stored signed, read
  unsigned), +0x24 attack_bar_timer; ScoreCounter +0xC is a halfword; PopupGlyph rot/spin are SVECTORs; HudPopup +0x100/
  +0x102 are timer/duration.
- Method: each batch compared every routine's compiled code before and after (tools/game_flow_fn_compare.py: section
  bytes + relocations by address). Unchanged routines need no new run; every changed routine passed the harness. The
  typing surfaced and fixed real problems: GCC 12 shortening loops over arrays indexed by unchecked run-time values
  (pointer + index now, as retail checks none), a hoisted re-read in HudPopup_LayoutGlyphs (no-strict-aliasing),
  Cpu_AdvanceCommandInput's read of the caller's $s2 (clobber declared), Practice_Update's reload after the 257th entry.
- Private Ghidra program (tools/game_flow_ghidra.py, BAG2_build/decomp/game_flow_retail/ghidra/project/GameFlowRetail.gpr):
  the untouched entry-4 body and executable text, all 102 routines created and named at their retail entries, 50
  executable routines, 440 labels, 250 annotation plate comments; all 102 decompile. The shared Studio is not touched.

## Status

- All 102 routines of the retail overlay (99 named, HudPopup_JitterNone and three empty stubs) are C, plus seven static
  helpers split out of Match_UpdateFrame. No routine executes extracted retail assembly, and since 2026-11-26 the image
  links no split bytes at all: data tables, BSS and rodata are C too (gap 1).
- Differential suite (`--cases 4 --fuzz 12`, genuine captures only): 101 of 102 pass; Match_UpdateFrame passes except
  one documented divergence (264 cases at `--cases 12 --fuzz 32`, 3 fail, all the same): when fuzzing makes the first
  button of a command row an id with no glyph, retail's Hud_DrawCommandRow keeps the u/v its caller left in $s5/$s6 and
  the C uses 0 (one sprite v byte). It depends on the caller's register allocation, cannot be matched in C, and retail
  command tables never hold such an id (retail_evidence.json `known_divergence`). The earlier 102/102 passed by register
  coincidence. A second quirk of the same kind (Cpu_AdvanceCommandInput, commands longer than 7) appears only in the
  directed runs (gap 2). 85 routines on captured retail states, 19 on synthetic states (ledger).
- Exact byte matches: none claimed (modern GCC 12, `-O2 -G0 -fno-reorder-blocks -fno-inline-small-functions
  -fno-inline-functions-called-once -fno-ipa-ra`, a few routine-level attributes to keep frame sizes or fit pinned slots).
- Annotations (decomp/game_flow/annotations.json) name the retail C and its evidence for every routine.

## Remaining gaps and decisions

1. **Resolved 2026-11-26: data tables are C.** Committing game bytes is allowed since 2026-11-26 (user rule, .gitignore
   header and docs/DECOMP_PROJECT.md). `src/game_flow_retail/game_flow_data.c` holds the 67 data tables
   (8009E920..8009EDFB: glyph definitions, word/spacing/delay tables, lamp, name-label, score, stock, route, command, CPU
   timing, voice, hype, special-clip and Ready-Go tables, the two handler tables) with the types the code declares, and
   the overlay's 7 BSS records; the overlay id word (`GameFlow_OverlayId`, 8008F6C0) and the last INCLUDE_RODATA strings
   are C in game_flow.c. The split's labels that were not objects are absorbed: alignment padding, interior labels
   (D_8009EC39 = Stock_U[1]), and folded addresses (Cmd_OwnTurnForcedTable 8009ECBE = Cmd_OwnTurnNextSpecial - 0x32,
   CpuTiming_VariantCount 8009ED8E = CpuTiming_VariantsByLen - 2, HudIndicator_CountFoldedBase 8009EDE4 = inside
   SpecialClipMap, whose 14th entry is the zero terminator). 8009EC6C (= {11, 12}, as RetryMenu_Palette) has no reader in
   Game Flow (`D_8009EC6C`). The build (`data_source` in tools/bag2_decomp.py) links only game_flow.c.o and
   game_flow_data.c.o (no split object); the data file is compiled with -fno-toplevel-reorder and
   -fno-zero-initialized-in-bss so definition order and all-zero tables keep the retail layout. Proof: the built body is
   byte-identical to the previous build (sha256 `1bd63d9b…`, all 71 objects at their retail addresses), so the typed
   disc and its cold-boot runs stand unchanged (rebuilt disc sha256 `685fac14…` again); the data region is
   byte-identical to retail (ledger). The BSS output section starts at retail 8009EDFC, 0x5C0 bytes to 8009F3BC (the
   linker script places it at the end of the data section; without that it took its first record's 16-byte alignment,
   8009EE00); the records themselves are at their retail addresses (g_ResultBannerTimer 8009EE00 .. g_HudPopups 8009EF70).
2. **Paths covered only by directed runs.** The agents' path-forcing and stack-argument fuzz scripts reached branches the
   suite does not (stage 11, continue countdown, Fever, mid-flight glyphs, challenger, stage skip, route branching, lamp
   states, controller removed). Their results are recorded as `path_forcing` / `questions` in retail_evidence.json.
   Since 2026-11-26 those scenarios are one committed tool, `tools/game_flow_directed.py` (forced globals by retail
   address per routine, stack/register argument presets, retail block coverage; the debug-only scripts were dropped).
   Reproduce after `split`/`build game_flow_retail` with `GAME_FLOW_CAPTURES` set:
   `python tools/game_flow_directed.py all --json decomp/game_flow/directed_results.json` (about 28 minutes). Result
   on the pre-typing build (6b89dcbf): 47 routines, 34,732 trials, 0 differences. Result on the typed build (b39cdc60,
   the recorded file): 47 routines, 34,732 trials, 1 difference, 371 set aside; Match_UpdateFrame 633/640 retail blocks
   (suite alone 119), missing 8009A6C0, 8009BBE4, 8009C940 and the four division traps. The one difference is a second
   caller-register quirk (section change trial 4512, fuzzed command_len 20): Cpu_AdvanceCommandInput has no timing
   table above length 7 and retail compares with its caller's $s2; replayed with an entry hook (retail $s2 1, C
   0x80060000). Every command table in the captured match states is 1..7 long, so retail play cannot reach it
   (retail_evidence.json `known_divergence`). Set aside: Match_UpdateFrame trials whose only difference is the u/v of a
   command row's leading unknown buttons (retail takes them from the caller's s5/s6).
   Match_Prepare forces g_ActiveSide on every trial: a fuzzed side such as -40 indexes past g_PlayerCommandMode into
   g_PlayerCharacter, and GCC orders that load differently (undefined in C; the game only uses 0/1). Mutation check:
   changing the route-branch store in GameFlow_FinishMatch (`row[5]` to `row[4]`) passed the suite (52 cases) and
   failed 189 of 1,080 directed trials. Results are in decomp/game_flow/directed_results.json.
3. **Harness limits.** A call argument pointing into the routine's own stack frame counts as equal when both point into
   their frames (buffers filled by stubbed calls); stack arguments that some retail call site sets from a saved
   register are not compared (e.g. Font_DrawText's y/font/text); Hud_DrawBothSides' frame is 8 bytes smaller than
   retail, so stack addresses passed to RotMatrix differ when a glyph is mid-flight (layout, not behaviour).
4. **Inputs not captured from retail play:** Fever Time (FeverTime_Begin/Update, LoopSfx_FadeSwell), the win/draw
   result screens, Campaign_RecordClearUnlocks, VsMatch_Update, LampMeter_UpdateMatchFinale and a few others run only
   on synthetic or forced states (19 routines; ledger). Fever needs good play to trigger.
5. **Not done:** real hardware; a full campaign won by play (the ending was reached by a RAM poke of the route node and
   scores); names in the shared Studio project (only the private retail Ghidra program has them). A fresh-checkout
   build works since 2026-11-26 (detached checkout of 2c133565, BAG2_build deleted, BAG2_PROJECT pointing at an empty
   folder, only BAG2_MIPS_BIN set: reproduced `e09024ee…`); the toolchain is still not in the repository.
6. **CE symbol rows found wrong (not changed: shared CE file):** decomp/game_flow/symbols.csv has `g_StageAliasTable`
   80052E08, `Cmd_OwnTurnForcedTable` 8009ECBE and `CpuTiming_VariantCount` 8009ED8E at the table address minus its first
   index (overlapping other data), and types `NameLabel_Records` as PopupGlyphDef[2][18] (6-byte NameLabelRecord).
7. **Frames:** HudPopup_UpdateSide is 0x38 (retail 0x30), Hud_ResetMatchState 0x38 (retail 0x40), Hud_DrawBothSides 8
   bytes smaller; only stack addresses passed to RotMatrix depend on it (behaviour equal in the harness).

Parallel work, merged here: branches claude/gameflow-a..e-20261126 (worktrees C:/workspace/gfd-a..e-20261126); analysis
pass claude/gameflow-types-{a,b,c,p}-20261126 and claude/gameflow-directed-20261126 (worktrees C:/workspace/gft-*).
