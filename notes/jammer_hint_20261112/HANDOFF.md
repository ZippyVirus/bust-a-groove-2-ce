# JAMMER hint and 4-beat solo cutoff (2026-11-12)

User request: rename the in-match "ATTACK" hint to "JAMMER", and hide it 4 beats before a solo
(it vanished only 2 beats before, so an attack input in the last bar looked valid).

## Native rule (decompiled, match_update_frame.c D6d)
`long_section = g_SectionBeatsLeft > 3` at the bar judge; a launch outside it clears the result
(clip 0x7B). The bar judge runs with the ahead index at bar start + 4, so an attack entered anywhere
in the last bar before a section end is refused. Parry already followed this via the bar test
(D6c counter-cancel rule).

## Changes (new CE code only)
- `decomp/timing_display/timing_display.c` `hint_word`: solo cutoff `g_BeatTimes[end-3]-12` ->
  `g_BeatTimes[end-5]-12` (`end>=5`). BeatTimes[end-1] = solo's first beat. Word rect width 89 -> 99.
- `tools/hud_hints.py`: label JAMMER. M = COMET cols 30..49; J (no retail J) = TSUTOMU's standalone U
  (cols 94..109) with the left stem cut to a two-row hook, capped by outline index 9. Rect 124,224,99
  (retail row 224 is empty there; test_hud_hints checks zero texels).
- Tests: `test_timing_display.py` (53 OK) now expects "Jammer", the solo test plants the cutoff at
  BeatTimes[9] (end 14). `test_hud_hints.py` OK against the test image.
- Studio Game Flow: `timing_display.py --apply`, exported; edits.json delta is 3 byte runs only.
  The export also pulled the unmerged parry-reflect Frida/Hamm programs from the shared Studio;
  those 8 components were restored to this branch's version.

## Build / runtime
`ce_build.py build --experiment community --out BAG2_build/tests/jammer-hint`: BIN 39ef8aa2...,
port gate passed. Cold boot, DEBUG stage select slot 0, Heat vs Comet, CPU 80/80 (`solo_probe.py`,
`solo_probe_slot0.json`, `shots/`): JAMMER R1 at full on both sides; P2's fade starts at 1905, alpha 0
at 1911; four-beats-before = 1917, two-beats = 1980, solo 2043 (turn change 2040). P1 faded at 1893
from the existing no-command rule (no attack involved).

## Candidate (2026-11-12)
Fast-forwarded local `candidate-20261110` to this branch and rebuilt BAG2_build/candidate
(`--experiment community`, `candidate_build.log`): BIN 39ef8aa2..., identical to the test image;
port gate passed; test_hud_hints OK against it. Cold boot of the candidate, stage slot 1
(`solo_probe_slot1.json`): both sides' JAMMER alpha 0 at 2349, four-beats-before 2355, solo 2457
(turn change 2454). PASS. `solo_probe_slot1_offbyone.json` is an earlier run whose probe read the
ahead/left counters on a running system and computed `end` one beat early (probe bug, code was right);
the probe now re-derives `end` while paused and checks the solo turn change. Not pushed.

## Pitfalls
- New worktree: junction `extracted` and `BAG2_build`, copy ignored `tools/assets/*` etc. from the
  candidate-build worktree; check out with autocrlf=false, then remapping.c/remap_input.c/rivals_menu.c
  must be CRLF for the remapping receipt (remap_policy.h stays LF).
- `from css import *` overwrites HERE: probe output landed in notes/gaso_port/runtime once.
- Export from a worktree: run the MAIN checkout's ce_c.run_studio_script with the worktree path.
