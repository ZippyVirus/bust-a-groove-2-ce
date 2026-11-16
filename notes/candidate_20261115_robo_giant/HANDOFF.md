# Candidate 2026-11-15: giant Robo-Z on both Robo stages, attack rider rules, ROBO-Z select label

User request (2026-11-15): "push and publish to candidate".

## What went in (`candidate-20261110`, worktree `C:/workspace/candidate-build-20261112`)

Fast-forward ef4ecc4 -> c710e8d (`claude/robo-giant-20261114`, record `notes/robo_giant_20261114/HANDOFF.md`):

| Commit | What |
|---|---|
| 4477d43 | Robo-Z (Gold or 1G) giant on either side of stage 25 (BAG1 boss camera; two giants: P1 under the left rooftop, left building hidden, walls textured) and stage 11 (helicopter layout, Robo-Z side is the giant) |
| ad0a8da | Attacks: BAG2's stage-11 rider rules (stage object +3 kind / +6 scale) on both stages, BAG1 ports' fixed-size effects at rider size (port_rider.h) |
| c710e8d | Select screen: Robo-Z (1G) variants show ROBO-Z, not ROBO-Z GOLD |
| integration commit | Studio export, this record |

Uncommitted work in this worktree from other sessions (line-ending-only regenerated files, `tools/capacity_fixture.py`
row_sources change, untracked notes) was left alone and is not in this commit.

## Studio (canonical, shared): `integrate.py` (this folder) under `multi_llm.py run --resource ghidra`

- `expect` (offline): `robo1_studio.py --offline` on HEAD's `edits.json` -> `expected.json`: 80 components, 11,710 bytes.
- `check`: live Studio equalled HEAD's `edits.json` (`check.log`).
- `apply`: `robo1_studio.py --apply` (stage-11 dispatch2 + rider view, view sites in the dancer overlays, Hamm burger,
  Frida wolf), saved, exported (92 components); nothing restored; the export equals `expected.json` (`apply.log`).

## Build

`ce_build.py build --experiment community` -> `BAG2_build/candidate` (primary's, through the junction), copied to the
OneDrive ROM folder (SHA256 verified). BIN sha256 `DFF0C57C01BBE243...`, 751,692,144 B = 319,597 sectors.
Port gate **826 tests OK** (`build.log`).

## Runtime (cold boots of this image, task DuckStation `C:/workspace/ds_robo_giant`, MCP 2412, private card)

Harness copied from `notes/robo_giant_20261114/runtime` with `BAG2CE_CANDIDATE` = `BAG2_build/candidate`;
logs `runtime/run_*.log`, results `runtime/*_results.json`.

| Check | Result |
|---|---|
| 2P VS P1 Robo-Z Gold v P2 Robo-Z (1G) on stage 25: two giants (sides 0, 1), still so after 40 s | PASS |
| 2P VS P1 Robo-Z (1G) v P2 Heat on stage 11: giant side 0 | PASS |
| 2P VS P1 Heat v P2 Robo-Z (1G) on stage 11: giant side 1 | PASS |
| Debug Stage Select P1 Robo-Z (1G) v CPU on stage 25: P1 giant, the same after Pause > RETRY | PASS |
| Debug Stage Select P1 Robo-Z (1G) v CPU on stage 11: P1 giant, the same after RETRY | PASS |
| ONE PLAYER as Heat, rival CPU Robo-Z (1G): stage 25, track 198 | PASS |
| Attack: Heat v Robo-Z (1G) on stage 25; Frida and Hamm v Robo-Z Gold on stage 11 (P1 attack started, match continues) | PASS |
| Select screen: P1 Robo-Z (1G) shows ROBO-Z + 1st Groove, P2 Gold ROBO-Z GOLD, all four pairings and ONE PLAYER (`shots/gcss`, viewed) | PASS |

## Not done / not verified

- Not merged to main; not published as a release (`ce_build.py publish` not run).
- Two giants on stage 11; Capoeira costume-2 rows 161/162 (no Studio component) keep the old attack view.
