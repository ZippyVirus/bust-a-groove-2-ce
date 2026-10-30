# Final-input filtering and CPU feedback, 2026-10-30

This supersedes the earlier same-day claim that cancelling JUST on a following
Right press fixed the reported next-marker movement. The user confirmed that
he meant the vertical timing marker and was opening the correct candidate folder.

## Confirmed cause and correction

The CE observer used native mask table 8004EDB4, which includes directional
command-entry steps. The native timing gauge's timestamp is updated only with
the narrower final-input table **8004EDAC**. Source evidence is native
PadJudge_ReadBar 80011C3C and PadJudge_FinishBar 80011F00; controller history
+2 is a press edge, not a held-button field (80022940..800229F8).

In Normal/Mix, the broader mask caused next-command arrows to create moving red
markers and cancel the previous rainbow. The earlier interruption test explicitly
asserted that wrong behavior. It was not an adequate acceptance test for this bug.
The observer now uses the exact native final-input table. Directional steps in
Normal/Mix create no marker and leave the previous award at its fixed X until its
short fade ends. Directions mode uses its own native final-input mask, which
legitimately includes arrows. Genuine final early/late presses still show red.

The GPU rainbow correction remains: three front-layer opaque Gouraud quads with
native sine stretch, no new texture or palette changes. No scoring, judgment,
combo, input recognition, native command prompts or timing windows changed.

## CPU request

Both native CPU input call sites now pass through CE_TimingCpu, which records
that route and calls the original Cpu_AdvanceCommandInput with the same two
pointers. No added RNG calls or CPU gameplay replacement. Native route changes,
including CPU overrides, determine whether a record is human or CPU.

At native final judgment, human awards use the native input timestamp. A CPU
has no controller timestamp: the evaluator stores input_time=0 and assigns a
native timing_offset plus result/perfect flags. CPU feedback maps native gauge
centre + signed native timing_offset through the original TimeToX function.
This displays the native simulated result rather than pretending time zero is
an actual early press. Yellow/rainbow comes solely from result/perfect. A CPU
failure with no accepted final input does not fabricate a red press.

## Final acceptance evidence

- Cold boot of candidate, ordinary 1 PLAYER GAME, native game type 1 and debug
  request 0. No emulator save states or native gameplay/timing/score writes.
- Human JUST followed by two real Right presses: input_kind remained 0, input X
  and award X remained 182, award_kind stayed 3 and age advanced naturally to 15.
  The directions did not create a red cursor or cancel/restart the award.
- An eight-frame held final button, consecutive JUST, yellow, early, and
  FULL-with-pink in the same campaign also passed. FULL was tested via the two
  centralized cosmetic configuration bytes, then defaults restored to 1 / 2.
- CPU accepted results were observed at the native post-judgment continuation
  8009C5F4. Recorded result/perfect, native offset, gauge centre and exact expected
  native X agree with the awarded marker. Both CPU yellow and JUST were observed
  and screenshots inspected. CPU samples: [{"attempt": 0, "game_type": 1, "side": 1, "clock": 2252, "turn": 3, "result": 1, "perfect": 0, "native_error": 5, "native_centre": 90, "phase": 95, "marker_x": 192, "marker_kind": 2, "human": 0, "score": 2550}, {"attempt": 1, "game_type": 1, "side": 1, "clock": 2372, "turn": 3, "result": 1, "perfect": 0, "native_error": 5, "native_centre": 89, "phase": 94, "marker_x": 192, "marker_kind": 2, "human": 0, "score": 3450}, {"attempt": 6, "game_type": 1, "side": 1, "clock": 2970, "turn": 2, "result": 1, "perfect": 0, "native_error": 5, "native_centre": 90, "phase": 95, "marker_x": 192, "marker_kind": 2, "human": 0, "score": 4050}, {"attempt": 7, "game_type": 1, "side": 1, "clock": 3090, "turn": 2, "result": 1, "perfect": 1, "native_error": 1, "native_centre": 89, "phase": 90, "marker_x": 184, "marker_kind": 3, "human": 0, "score": 4740}]
- **19 timing MIPS tests passed** (mips_tests_cpu.txt). New matrix covers both
  players, all three native command modes, arrows, face buttons and attack/dodge
  masks. CPU tests cover signed errors and both judgments, preserve native state,
  and verify that the wrapper calls native code with both original arguments.
- The mandatory compatibility gate passed **93 checks**, Frida/Hamm/Gas-O
  (build_cpu.log). No gate, invariant, baseline or independent Studio edit changed
  to get the build through.
- 5,926 live timing bytes matched the post-relink candidate,
  excluding only cosmetic state/config. Disc digest matched BUILD.json.

Runtime driver: verify_cpu.py, trace_play.py, cpu_watch.py. Final source/disc/card
receipt: filtered_final.json. Human frame sequences: filtered_*_trace.json and
PNGs. CPU evidence: cpu_results.json, cpu_kind2_frame06.png, cpu_kind3_frame06.png.
The older runtime.log is the final-mask-only intermediate build; runtime_cpu.log
and the final receipt are the final CPU-enabled build. Screenshot presentation
lags emulated memory by a few frames; complete sequences were captured.

## Final build

- Candidate: C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue
- BIN SHA256: 7d86de4332029c9271f06ac9d61898b86a4a5d166abb0b2ec4d40739dd368e4f
- Timing ELF SHA256: 5cc57e287127ac5558db8ad37909754cfaa510f7af38a5c33b211f8c933d2500
- Code/data: 5,692 bytes plus five 8-byte entry trampolines in the original
  5,944-byte HUD allocation. State remains 40 bytes plus two configuration bytes.
- The two new CPU call patches are guarded against their preserved baseline;
  the existing imported regions remain guarded against the prior receipt.
- Imported and saved in existing Studio Game Flow; all independent edits
  exported intact. Compiler annotations/data labels refreshed and saved.
- Normal PARTIAL / Practice FULL defaults restored. Existing persistent
  BAG2_build/memorycards/BAG2CE.mcd remains mounted and was never replaced.
- Candidate left running at normal speed. Wrapper copied and SHA256-verified the
  BIN/CUE to the configured local OneDrive ROM folder. No publication performed.
- Original PS1 hardware, full roster/campaign sweep and a full CPU-override mode
  sweep remain untested. CPU route/result behavior has both-player MIPS coverage
  and natural single-player opponent coverage.
