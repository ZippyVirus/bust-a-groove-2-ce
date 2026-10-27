# Frida's BAG1 alternate costume, 2026-10-20

The requested alternate is BAG1's blue trousers / white top costume. Select
Frida with Cross for green / orange, or Circle for blue / white, using the
same costume controls as the native BAG2 characters. A CPU Frida uses the
opposite costume when the human also plays Frida. Native character mirror
selection remains handled by BAG2's original code.

## Source evidence and implementation

- `PLAYER1E/P_FRIEA1.DFS` is BAG1's first costume, P1. `PLAYER3E/P_FRIEA3.DFS`
  is the alternate, P1. A/B denotes player side, not costume. Comparison of
  all children shows only child 4, the first model texture, differs. The
  model/animation assets are shared. Original extracted files were not edited.
- Archive rows 44/45 clone Frida's existing P1/P2 texture/code entries 34/36,
  replacing only that model TIM with the BAG1 alternate. Texture placement is
  adapted to the existing BAG2 VRAM allocations. Code, HUD labels, wolf art,
  Frida sound banks and announcer banks are byte-identical between costumes.
- Frida's costume rows are now 2 (packed `40`) and 3 (packed `60`). Both use
  model 37, portrait entries 38/39 and Fever entry 42. The selector preserves
  the native 0/1 choice and adds 2 after native VS mirror resolution.
- The campaign marker-19 helper checks the human's character and costume.
  Human Frida 2/3 produces CPU Frida 3/2; any other human gets CPU Frida 2.
  The side index uses XOR 1 rather than assuming that the human is always P1.
- Both costume-indexed resource tables now have four complete rows. Texture
  table `800448CC`, model table `8003B8BC`; CPU helper `800449EC`; selector
  conversion `8002DA6C`. The two newly occupied library ranges were unchanged
  in CE and passed the existing static reference scan against the original
  executable and all archive DBI bodies. This is static evidence, not a
  proof against every possible computed jump.
- Existing Frida portrait, name, HUD, sound, stage and movement checks now
  recognize both costumes. Native rows 0/1 retain their original values.
  Original extra-animation references to archive rows 44/45 point to their
  byte-identical row 33 before those entries are reused.

All mapped instruction/data changes were guarded edits in live
`BAG2CE_Studio`, then exported to `patches/ghidra/edits.json`. Existing
baselines and analysis were preserved. Assembly is recorded in
`ghidra/assembly/frida_costumes.s`, `frida_select_costumes.s` and the updated
`frida_runtime.s`. The asset backend is `tools/build_frida_model.py`.

## Runtime validation

Native DuckStation MCP, cold-booted candidate, persistent CE card. Controller
inputs use actual arrows, face buttons and R1. No score or command-result
writes and no emulator-state loads.

- Cross-selected Frida versus her stage/opponent: packed pair `40 60`.
  Screenshot `frida_mirror_main_003.png` shows green P1 and blue P2, both
  named FRIDA. Seventy-two beat events played, scores 5,490 / 4,680.
  Real R1 attacks consumed stock and activated/projected the wolf. P1's
  anchor remained (-520,0,0) throughout this run. Both panned sides emitted
  Frida's `1Cxx` sounds.
- Circle-selected Frida versus her stage/opponent: packed pair `60 40`.
  Screenshot `frida_mirror_alternate_003.png` shows blue P1 and green P2,
  both named FRIDA. All 264 consecutive beat events are present across the two
  traces; final scores 31,560 / 21,360. The first command earned 330 points.
  Roof removal, gray skies and blowing leaves appeared with the alternate
  costume. Both panned sides used `1C05`. The Fever resource-load breakpoint
  received entry 42 for the blue player, then the game advanced to Kelly while
  retaining the blue costume. `frida_alternate_fever.json` records the load;
  the similarly named PNG shows the following Kelly match, not the Fever dance.
- The blue run's sound-log write encountered a Windows file-open error.
  Emulation remained paused at its sound breakpoint. The input harness now
  retries transient trace-write failures; the same match resumed, with its
  trace split into `frida_mirror_alternate` and
  `frida_mirror_alternate_continued`. This interruption is a harness failure,
  not a completed uninterrupted test.
- Native Heat mirror regression: packed pair `00 20`, visibly different native
  costumes. Played through beat 80 using real commands, scores 4,890 / 2,550.
  `native_heat_mirror_inputs_051.png` shows both Heat costumes and combos.

Published as `2026-10-20_frida-alternate-costume` to
`BAG2_build/BAG2CE_USA.cue`. BIN SHA-256:
`3ead960ea8e944a799fcb2902ef99da4d85220a950e5a2dea8b8ab6bfa91cc8d`.
The wrapper archived the previous disc and verified the published bytes match
the tested candidate. A subsequent cold boot reached the title, mounted the
published path, and retained `BAG2_build/memorycards/BAG2CE.mcd` with its
`BASLUS-01159` save present. See `alternate_validation_summary.json`.

Runtime mirror tests covered CPU matches in both costume directions. Two-human
VS mirror resolution was inspected in the native code but not separately
played. No physical PlayStation hardware test has been performed.
