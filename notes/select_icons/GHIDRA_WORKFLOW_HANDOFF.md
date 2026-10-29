# Ghidra editing/build integration

2026-10-19, America/Chicago.

## Delivered

`BAG2_ghidra/BAG2CE_Studio.gpr` is the primary editing project, with seven programs
under `/CE Workspace`: Main Executable; Title and Options; Stage Play; Game Flow;
Character Select; Mode 1; Select Extension. The existing BAG1/BAG2CE research
projects were not overwritten. The old BAG2CE project refused a headless lock,
so the new Studio project was created without closing research sessions.

`Open BAG2 CE.cmd` launches that project. Java scripts are versioned under
`ghidra/scripts` and installed in `C:/Users/NinSe/ghidra_scripts`:

- Setup: imports candidate components once, preserving existing programs.
- GridPosition: changes all three grid-Y setter instructions together.
- IconSprite: edits the UV record corresponding to a public position and sprite.
- ExportEdits: exports changes across all seven workspace programs.
- BuildCandidate: exports, then invokes the required CE build wrapper with the
  workspace's build profile (currently `frida`).

Known character-select functions and grid setters are named. The extension's
grid and UV records are typed data. Runtime-only group coordinates are labeled
as BSS and distinguished from the permanent setter instructions.

`tools/ce_ghidra.py` prepares baseline snapshots and validates/applies exported
edits. `build.py` applies them after existing base patches and title artwork,
before disc packing. `ce_build.py` checks build-profile compatibility and records
the exported edit digest when there are active edits. `--no-patches` skips them.

The exporter compares workspace bytes to the captured baseline and writes
`patches/ghidra/edits.json` atomically. The builder verifies the entire edited
component's baseline digest, every expected byte, edit bounds, target paths,
profile and overlaps. No edited file is written until all edits validate.
Additional initialized memory outside the imported region is rejected rather
than omitted. No imported binary databases or baseline retail bytes are tracked.

The select helper MIPS source was extracted from its Python string into
`ghidra/assembly/select_icons.s`. The backend still supplies layout addresses.
Generated machine code remained byte-for-byte identical (SHA256
`cd968477d5fbf7b3a1a74fcc2c2c9e52acdf818d856f59e804a23013b6d60f6b`).

## Actual verification

- Ran the real Ghidra 12.1.4 headless engine to import all seven programs.
- Ran GridPosition in Ghidra to change Y=34 to Y=44, then BuildCandidate in
  Ghidra. Export contained three one-byte modifications in the select overlay.
- Built with the standard CE wrapper and its Frida experiment. Cold-booted the
  resulting candidate using native DuckStation MCP, not a save state. Runtime
  select state was 13 and group Y at `80097002` was 44. Evidence:
  `ghidra_roundtrip_y44.json`, `ghidra_y44.png`, `ghidra_build_test.log`.
- Restored Y=34 in Ghidra and built again through its BuildCandidate action.
  The resulting disc SHA256 equaled the original tested 24-icon candidate's
  SHA256. Export is now empty; no test movement remains applied.
- Cold-booted the restored candidate. Verified state 13 and Y=34, with the
  original 24-icon 4x6 layout. Evidence: `ghidra_roundtrip_restored.json` and
  `ghidra_restore_test.log`.
- Ran the actual IconSprite Ghidra helper for position 24 / sprite 28 (its existing
  value), then exported. No byte differences were emitted. Evidence:
  `ghidra_sprite_helper_test.log`.
- Eight bridge tests passed, covering copy-only edits, stale baselines, invalid
  ranges/expected bytes, no partial commit on later failure, overlaps, profile
  mismatch, archive locators, wrong targets and output-root confinement.
- Four existing select tests passed; `git diff --check` passed.
- The persistent card SHA256 remained
  `D80B05369577B7238001419B00834CE5D74873559F1DAEE7F57F7E2FA2D06BD2`.

The workflow was exercised in Ghidra's headless scripting engine. Java scripts
compiled and ran, but the GUI dialogs, menu registration and launcher were not
interacted with in this session. The normal GUI API calls remain to be exercised
by a user. The existing research application was left open.

## Scope

This is a working first Ghidra workflow, not a completed migration of every
legacy generator. The executable, five main overlays and select extension can
be edited through Ghidra; asset conversion, new allocations and base CE features
still use the backend. New/moved regions and changes to archive layout require
an explicit mapping rather than a plain byte export. Baseline changes require
reconciliation, not deleting/reimporting human work.

The candidate remains experimental and was not published. Original discs and
`extracted/` were not modified. The ambiguous earlier six-index/eight-sprite
request remains unresolved and was not applied.

User guide: `docs/GHIDRA_WORKFLOW.md`. Shared build instructions and AGENTS.md
now identify the Studio project as the main code/data editing workspace.
