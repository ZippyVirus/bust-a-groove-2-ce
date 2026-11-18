# Combat rebalance: baselines (Phase 0, step 1)

## CE baseline

The branch starts at `4290822` on top of the candidate `cf3d5c4`; the only difference from
`cf3d5c4` is the plan document (`git diff --stat cf3d5c4 4290822`: one file,
`docs/BAG2CE_COMBAT_REBALANCE_IMPLEMENTATION_PLAN.md`). No rebuild of the unchanged branch was made;
the existing candidate is that build:

| | Value |
| --- | --- |
| Image | `BAG2_build/candidate/BAG2CE_USA.bin` (built 2026-11-17 from `cf3d5c4`, `notes/candidate_20261117_robo_fixes/HANDOFF.md`) |
| BIN SHA-256 | `f46dfb831f1a2c9985e72cb40fe7df8287fd7087b8ea139bda77d91b1e62ed50` |
| Studio export (`ghidra_edits`) | `d27ea51a1f94e6ccae891710f41359deb65519fb129f11d8e65f2e9776f09deb`, equal to `patches/ghidra/edits.json` at `cf3d5c4` and at `4290822` |
| Profile | `community` |
| Port gate | `PORT_COMPATIBILITY.json`: 12 ports, 842 tests OK |
| Runtime | cold boots recorded in that handoff |

**2026-11-18:** the shared `BAG2_build/candidate` was rebuilt by another session (10:48, SHA-256 `f905af14...`;
its HUD unit placement differs from this branch's), so it is no longer this baseline. The relinked differentials
use an unchanged copy of the baseline image instead: `C:\Bust a Groove 2 CE\BAG2_build\tests\base-robopool-20261117`
(SHA-256 `f46dfb83...`, read only), through `BAG2_D6_NATIVE_BUILD`. Other copies: `C:\workspace\robo-giant-20261114\BAG2_build\tests\robo-stage-fixes`.

## Retail baseline

USA `extracted/USA/SLUS_011.59` and `BUST2.BIN` (Game Flow entry 4). The D6 differential test
compares against the Studio Game Flow bytes, which are retail D6 plus 25 documented CE words
(`tools/timing_display.py` `D6_ADOPTED_SHA256`).

## Studio

This branch does not write to canonical `BAG2CE_Studio`: the D6 import was written offline into
this checkout's `patches/ghidra/edits.json` (`tools/timing_display.py --offline`), because a
canonical import would remove the `8009C5EC` hook that every other checkout's timing receipt pins.
Integration into canonical Studio is a guarded reconciliation for the integration owner.
