# Flash-only command fill: integration handoff

2026-11-01. Requested by the user: merge into the current candidate. Source and Studio are merged on `gaso-port`.
Update: candidate has since been rebuilt with this behaviour; see `notes/integration_widescreen_20261101/HANDOFF.md`. The test image below remains the record for this step.

## Behaviour on guided rows (Normal, Easy)

Two shades only: native dark row (row 67, shade 0x7f), or full flash (row 66, shade 0xF8).
Beats 1, 2, 3 flash one, two, three thirds for 8 clock ticks each. Zero beats and between beats are the same dark row.
Beat 4 lights no green; the red box flashes and bounces. Mix is unchanged.

The native 4-tick whole-row lead flash before the first beat was also removed from guided rows, but it is probably not
reachable in normal play: commands started at bar 12 or 28 in the runs below, with the first beat long past.

## Commits

Task branch `feature/command-bar-fill-fix`: 5f69391, 9cb12cb, cac719c. Integration on `gaso-port`: 900bcac, 8f13d8b, d17fb0e, 6c8dd62, 50f469e, 293e8e8.
Studio: each import ran under the ghidra lock, only Game Flow changed, and it matched the reviewed task delta exactly.
Other branches left out: claude/confident-heyrovsky-7332ef (mesh dispatcher, 10-27, not in HEAD), claude/cranky-goldwasser-ad65ef,
claude/project-thread-*, local-snapshot-2026-10-16. They are old and were not reviewed for merging.

## Test image

`BAG2_build/tests/integration-flash/BAG2CE_USA.cue`, BIN SHA256 cd5b6bda12d64b4c3934bd78796049cf8c69bb6d4aba09c9d21535c6bdb28c32, built from 293e8e8. Port gate passed for Frida, Hamm, Gas-O.

Run on private DuckStation 2351 (PID 41784) with a private copy of the card. Port 2346 received only read-only status calls.

- Static: test_timing_display 34, test_ce_c 13, test_ce_c_functions 17, test_select_variants 14.
- `shades/shades.json`: every draw from before commands start through three bars. Guided sides emit exactly those two shades, and only the dark one at zero beats.
- Guidance routes: normal, easy, mix, two_normal, two_mixed, practice, gaso_vs pass (`guidance/summary.json`). Includes a JUST and a miss through real input.
- Character select, combined: release1p, release2p, frida1p, practice, danceview, pool, debug, challenger, mirror all pass (`select_*.log`).
- Visual: `shades/cycle.webp` and `shades/cycle_sheet.png` (ignored by git), consecutive frames of one Normal match.

An earlier run in this folder was discarded: the rebuild failed and the script tested the old image. `build_and_test.py` now refuses a stale image.
The first shades.py run failed on a bug in its stop condition; it was fixed and rerun on the same image. The guidance and select runs came from the same image.

## Not done or not tested

- Candidate build, candidate cold boot, and leaving candidate in the shared client. Shutting down 2346 was denied by the permission system, and it may be in use. It was running with a climbing frame count at 21:14.
- After 2346 is stopped: `python tools/ce_build.py build --experiment community`, then cold-boot and rerun these regressions against candidate. Publication is separate.
- Real hardware, title demo, campaign past the first match, most roster and stage pairs, A/V latency. In captures the flash first shows about 5-6 ticks after its beat; whether that is capture delay was not measured.
- The 3px strip under the row is still drawn; open question for the user.
