# Four-beat command-bar guidance: implementation and runtime handoff

2026-10-30. Implementation, canonical Studio integration, the standard candidate build and combined candidate HUD validation are complete. The user explicitly authorized use of candidate and port 2346. The final candidate is running at normal speed on that shared client. Other clients' pending character work is preserved and is not declared complete by this feature handoff.

## Implemented behavior

- Normal (native command mode 0) and Easy (2) enable guidance. Mix (1) retains its original command-frame packets. Each side uses its own mode and native JUST popup state. The centralized condition is in `Hud_DrawCommandRow`; human versus CPU routing does not gate guidance.
- `command_frame` reads the existing shared XA clock and song-specific beat table. Width is floor(168 * (clock - beat[bar]) / (beat[bar+3] - beat[bar])), clamped to 0..168. The finish point is the actual native fourth-beat judgment centre, three beat intervals after beat 1. Width holds through beat 4 and resets with the native bar index. Native direction-latching, judgment windows, input processing, RNG and scoring are unchanged.
- The original six green texture pieces, CLUT and silhouette stay in place. Filled pixels use modulation 160, briefly 192 for five native ticks on beats 1..3. All filled pieces use the same brightness. Unfilled pixels retain 127. Splitting the piece at the fill edge adds at most one 28-byte primitive allocation per visible row. Arrows keep native position and completion dimming.
- The red seventh piece keeps its native palette flash, including the original four-tick anticipation. At the actual fourth beat, an eight-tick native scaled-quad envelope peaks at 1.125 scale with a small rebound, about 134 ms at NTSC. It yields when that side's native JUST popup is active. Native JUST geometry/state remains packet-equivalent to the previous implementation.

## Sources, allocation and Studio

`decomp/timing_display/timing_display.c` contains the feature, the unchanged feedback observers, and compact equivalents of native HUD routines. New/changed functions: `command_frame`, `Hud_DrawCommandRow`, the public native `Hud_DrawCommandFrame` wrapper, and shared `score_panel` with both original `PolyGT4_DrawGradientRect` entry points. `tools/timing_display.py` packs and guard-imports the code. `tools/test_timing_display.py` holds the MIPS regressions. `docs/COMMAND_BAR_GUIDANCE.md` explains the equations and GPU behavior. Two compiler-label scripts refresh only the compiler-owned function/data analysis in Game Flow.

Code/data is 7,188 bytes plus eight 8-byte native trampolines, in 7,332 bytes of existing mapped HUD routines. No overlay growth, new texture/palette, extra OT slot, heap allocation, new state record or model-memory reservation. The allocator now includes the final 256 bytes of the already-replaced native rolling-score function, whose raw body ends at 80095003. It also shares the two native score-panel gradient writers. Two hundred fixtures compare those gradient packets exactly with retail, including prior nonzero padding and all valid blend modes.

The user confirmed handoff of the previous timing source/Studio work. That completed scope was secured in 5c7fc8f without committing the other clients' components. This task used branch codex/four-beat-guidance and a separate managed worktree, a sealed four-beat-20261030 batch, and explicit ready handoff. The automatic source integration commit is b04e1b45049d17d20a27c3f6d89e58a5a6679753. Its reviewed five-file source delta was applied with per-file base guards to the canonical checkout in d3212c9, preserving unrelated dirty files and without switching/resetting the user's checkout. Canonical guarded bytes, receipts, labels and extra tests were secured in 3779746.

Canonical Studio: BAG2CE_Studio, `/CE Workspace/Game Flow`, HTTP http://127.0.0.1:8080/, PID 35124. All byte import, save, annotation and export operations were serialized under `multi_llm.py run --resource ghidra`. The transaction verifies that Game Flow is the only changed component and every other exported component remains identical. It preserves all existing baselines and the mixed export, and never reimports a program. `studio_transaction.json` records export hashes. The whole mixed export is intentionally still dirty for its other owners; only this task's Game Flow component was staged in its scoped commit.

## Build identity

Command: `python tools/ce_build.py build --experiment community --out "C:/Bust a Groove 2 CE/BAG2_build/tests/four-beat-guidance"`.

- Disc: `C:/Bust a Groove 2 CE/BAG2_build/tests/four-beat-guidance/BAG2CE_USA.cue`.
- BIN SHA256: 26838ee5be387832c11b354c9f32d2d43e38a18894484f67511a3bff195da978
- Timing ELF SHA256: c58f73007e0850442d75191149b3adf90f5614638eadc1e7ca231164b1e791eb
- Mandatory BAG1 compatibility gate: 94 tests passed for the existing Frida, Hamm and Gas-O ports. No gate or invariant was weakened.
- Final timing MIPS suite: 33 tests passed. The original 27 feedback/JUST tests pass, including accepted rainbow fixtures. New coverage includes 4,608 guidance fixtures across three tempo/offset tables, both sides, Easy/Normal, human/CPU and entered/missed commands; exact Mix packets; native score-panel packets; clock-driven bounce; active JUST precedence; frozen-clock repeatability and native next-bar reset.
- Runtime checks compare 7,314 immutable loaded bytes with this exact post-relink disc. Source/import provenance and disc hash were verified. No save states or gameplay/timing/score/RNG/mode writes were used. Mode selection used actual native menus and controller inputs. The existing accuracy-display settings were left at their defaults.

## Runtime evidence

The isolated tests in this section used task-owned native DuckStation MCP http://127.0.0.1:2350/mcp. The private executable and current PID are in client.json; its listener was verified against that PID and path. It was copied from the installed project DuckStation executable with identical SHA256. During isolated validation, shared ports 2346/2347/2348 were not paused, reset, reconfigured or sent input. The persistent BAG2_build/memorycards/BAG2CE.mcd remains mounted with BASLUS-01159 present and was never copied over or reset.

- Ordinary one-player Normal: 441 human and 435 CPU row samples. Both sides ranged 0..168 fill pixels, used whole-filled-area pulses and clock-driven fourth-beat quads. The native red flash palettes were observed. Every sampled fill matched the native beat table exactly.
- Ordinary one-player Easy: 175 human and 169 CPU samples, mode bytes [2,2], stage 8. Both fills ranged 0..168. Native CPU JUST popup samples exercised precedence. Its tempo differs from the Normal campaign capture.
- Ordinary one-player Mix: 118 human and 112 CPU samples, mode bytes [1,1]. No fill or guidance quad. The original palette-based frame flash remains. Full row packets also match retail in the MIPS differential test.
- Two-player Normal: 116 P1 and 110 P2 samples, native game type 2 and human flags [1,1], stage 2. Both bars filled and bounced. Genuine controller input subsequently produced a native JUST and +330 score for each side independently, with the existing rainbow/popups still functioning.
- Two-player mixed modes: 118 P1 Easy samples and 112 P2 Mix samples, mode bytes [2,1], stage 5. Only Easy filled/bounced, proving that the restriction is per HUD context.
- Practice: 114 human-row samples, native game type 3, stage 2, existing FULL/pink-cursor behavior. The absent opponent remained absent (character 255). The feature follows native visibility rules.
- Natural title-idle demonstration: 108 P1 and 102 P2 CPU samples, native game type 0, human flags [0,0], stage 7. Both bars filled/pulsed/bounced without human input. Both naturally scored. No fabricated CPU result or timestamp.
- Ordinary input regressions: successive JUSTs with a two-direction command, next-command directions during JUST, early input, invalid final button and a missed command. Native judgments and score changes are recorded in normal_inputs_results.json and full traces. Early/invalid/missed inputs did not gain score. Both two-player JUST cases have separate traces.
- Retry from the native Start menu cold-loaded a fresh match/beat state; another 62 human and 57 CPU samples verified the fresh fill/reset. Emulator pause held the XA clock; resume advanced it. The native Start menu offers Retry/Quit, so the original attempt to treat Start as pause/resume had a false test assumption. Its failed clock-freeze assertion is retained in pause_resume.json and is not counted as a pass. The subsequent retry and emulator-pause probes are the actual passing tests.

Each `*_rows.json` contains actual per-side native GPU packets decoded at the row entry/return breakpoints. `runtime_summary.json` verifies uniform filled-area brightness, no major green pulse on beat four, and the bounce/active-JUST predicate for every captured row. Some short captures do not hit the exact zero-width render on P2; the longer Normal and Easy captures do, and all sampled widths are checked against the actual clock.

Screenshots cover beginning, partial fill, pulses, near-end fill, fourth-beat bounce and original Mix frames. `four_beat_native_cycle.webp` is a 109-native-frame crop of an actual CPU demo, encoded at 17 ms/frame. No generated imagery or simulated frames. Full original screenshots and cycle_trace.json remain beside it. `native_just_sequence.webp` preserves a separate original full-frame JUST recording. The final normal-speed snapshot reported 59.8173 video frames/s, target speed 1 and no taints; this does not measure original PS1 hardware cost.

## Final shared candidate validation

After the user explicitly authorized port 2346, its executable/PID 7476 was verified, its candidate emulation was shut down without a resume-state save, and the standard `python tools/ce_build.py build --experiment community` completed. All 94 compatibility checks passed again. The BIN is byte-identical to the isolated validated image above, with the same timing ELF and unchanged canonical Studio export digest. The wrapper copied and SHA256-verified the BIN/CUE to the established local OneDrive ROM folder. Cloud upload status is not claimed.

The exact candidate was cold-booted on http://127.0.0.1:2346/mcp for ordinary Normal, Easy, Mix, two-player Normal/Mix and Practice routes, then ordinary Normal again. Each route verified 7,314 immutable loaded bytes against candidate. Actual per-side GPU rows check native-clock fill widths, uniform pulse brightness, bounded/centred bounce, JUST precedence and Mix bypass. The shared candidate produced a native JUST with +330 points and a missed command with no score gain. `candidate/summary.json`, each candidate verified JSON and `candidate/FINAL.json` hold the results, mounted image/card, current defaults and running state. Native debugger taints were empty; final target speed was 1.

The harness completed all gameplay checks and saved FINAL.json, then its final console print encountered a cp932 Unicode error in the status string. The print now uses ASCII-safe JSON. `candidate/verify_results.py` subsequently passed, and a live final recheck verified the mounted candidate, code bytes, Normal mode, card and running speed again. The console failure in runtime.log is retained and is not presented as a failed gameplay assertion.

The final coverage audit found that the initial two-player candidate capture ended after two P1 rows at a bar boundary, before sampling P2. It was rerun across four observed bar boundaries. The completed capture contains 116 P1 Normal rows and 110 P2 Mix rows, with both native human flags set. P1 fill/bounce and P2 Mix bypass were verified explicitly. The offline verifier now requires both sides, at least twenty rows per side, and the expected per-mode bounce behavior before it can pass.

The private task client on 2350 was shut down and closed after candidate validation. Shared clients 2347/2348 remain untouched. The tested candidate remains running on the authorized shared client; no old save states were loaded and the persistent card was not reset or replaced.

## Remaining limitations

The completed candidate is C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue. No publication or push was performed. Other clients' pending character work remains preserved and is not declared complete by this handoff.

Original PlayStation hardware, every stage/roster pairing, and independent audiovisual output-latency measurement were not tested. The feature is anchored to the game's native music/evaluator clock. Native input windows and direction latching were not altered. The emulator's native pixel/render cadence quantizes the otherwise clock-derived fill and bounce.
