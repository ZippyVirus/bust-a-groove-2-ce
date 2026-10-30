# JUST gradient and next-input interruption, 2026-10-30

Superseded by `report_followup/HANDOFF.md`: the previous interruption test
incorrectly treated a Normal-mode command-entry arrow as a final timing input.
The follow-up corrects that native mask and adds CPU feedback.

This correction follows the user's report that JUST looked red/broken and the
next input line briefly moved. Final acceptance used ordinary 1 PLAYER GAME,
native game type 1, debug request 0, after a cold boot. No save states, native
judgment/timing/score writes, game-mode writes or debug-stage routing were used.

## Changes and evidence

- The old renderer emitted three extremely thin alternating flat-colour bands
  behind the native JUST button popup (timing slot 3, button slot 1). Before
  captures show the provisional red marker and partially covered colour effect.
  That overlap and limited geometry plausibly explain the reported appearance;
  the exact perception on the user's display cannot be established from code.
- JUST now draws three opaque, untextured Gouraud quads in front slot 0. Together
  they interpolate continuously red -> green -> blue -> red, including the
  intermediate yellow, cyan and purple hues. The marker stays at the original
  input X. Its six-pixel normal height stretches to nine pixels with the native
  sine envelope. No texture, shared palette, native popup or judgment changed.
- Every relevant new press cancels the previous award/pending effect. Only its
  own stationary red input marker remains until a new native judgment arrives.
  Previous bounce, sparks and target flash cannot follow that new marker.
- The next-input fix specifically covers the vertical timing marker. A question
  asking whether the user meant that marker or a button-prompt row was still
  unanswered when this handoff was written. Native button-prompt animations
  remain unchanged and their packets still match retail in the regression test.
- PARTIAL remains default; FULL/Practice shares the same feedback plus pink.

## Verification

`python -m unittest discover -s tools -p test_timing_display.py -v`: **16 passed**.
New tests execute compiled MIPS and check actual Gouraud colour/vertex packets,
continuous endpoints, fixed X and front OT linkage at ages 0,2,4,6,14,15 for both
players. A fresh press during JUST must clear the award/pending fields and emit
only a fixed red 2x3 tile and normal target, with no gradient/flash.
All existing native score, popup, command frame and OFF-row packet comparisons
also passed. The mandatory compatibility gate passed **93 checks** for Frida,
Hamm and Gas-O. No invariant, baseline or gate was relaxed.

Runtime driver: `verify.py`, common controller helper `trace_play.py`.
Build log: `build.log`; CPU test log: `mips_tests.txt`.

Cold-boot campaign results (`after_results.json`, per-frame `after_*_trace.json`):
- JUST and consecutive JUST: native result 1, perfect 1, awarded kind 3 at X182.
- Interrupt: JUST kind 3 age 4 was active; a real Right press replaced it with
  red kind 1 at X206 and cleared award kind to 0. X206 remained fixed throughout
  the following trace, with native result/perfect still 1/1 from the old bar.
- Yellow: native result 1, perfect 0, kind 2 at X178.
- Early: red X162, native result 0, perfect 0, no award.
- FULL-with-pink in the same single-player campaign: kind 3, result/perfect 1/1.
- Effects expired at native age 15. Screenshots have presentation latency of a
  few emulated frames relative to memory reads; the trace captures the entire
  effect rather than claiming screenshot frame N is native state frame N.

`after_just_frame10.png` and its nearest-neighbour diagnostic `_detail.png`
visually show the gradient during the native button glow. `after_just_interrupt`
frame12 shows the subsequent stationary red marker after cancellation.

## Candidate and preserved state

- Candidate BIN SHA256: `1d2d1d2a1ca8a57156cec5eeeb2a42a509753e81a9fe5002e9a26161523ae702`.
- Timing ELF SHA256: `090199dfa64b0f122d2a3e985d1b69c07cc9535ca9e03a8bc525710c6bc6635d`.
- Verified 5,918 runtime bytes against the post-relink
  candidate, excluding only mutable cosmetic state/config.
- Candidate remains `BAG2_build/candidate/BAG2CE_USA.cue`, running at normal speed.
- Normal mode 1 and Practice mode 2 restored. Existing persistent
  `BAG2_build/memorycards/BAG2CE.mcd` remains mounted, not reset or replaced.
- Guarded edits imported into existing Studio Game Flow, exported with all
  independent edits preserved. Analysis labels refreshed and programs saved.
- Code/data: 5,608 bytes plus 40 trampoline bytes in the existing 5,944-byte
  HUD allocation. State remains 40 bytes plus two configuration bytes.
- Maximum feedback packet allowance: 212 bytes/player in PARTIAL, plus 16 for
  FULL's pink cursor. No overlay growth, heap, particle queue or new assets.
- No publication. Original PS1 hardware and full roster/campaign sweep untested.
