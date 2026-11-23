# Candidate -> canonical Studio sync (2026-11-23)

User request: "ensure all new changes in candidate are integrated in ghidra studio workspace".
Target: local `candidate-20261110` = 1fe86d0 (worktree C:/workspace/candidate-build-20261112).
Canonical `BAG2_ghidra/BAG2CE_Studio`, CodeBrowser 8080. Every Studio step ran under the shared
`ghidra` lock (`tools/multi_llm.py run --resource ghidra`).

## Starting state

- A side export of live Studio (`export_live.py`, written to `live_export/`, never to
  `patches/ghidra/edits.json`) equalled exactly the edits.json of candidate commit 8d7fc2e
  (2026-11-18d, Shorty sky import). No live-only bytes existed.
- Candidate has 52 commits after 8d7fc2e; 21 change edits.json (SOUNDTRACK menu, arcade songs, Korean
  songs, Circle-back Pad_Read, VERSUS one-controller CPU, Hamm floor/despawn, WIDESCREEN ending bars,
  VERSUS rounds 1-13, select round 2, DEBUG STAGE SELECT removal, ...).
- The shared C receipt (BAG2_build/generated/c_source/applied.json) was from 2026-11-18 and did not
  match candidate's C inputs.

## What was imported

1. Bytes (`import_candidate.py` + new `ghidra/scripts/BAG2CE_ImportEditsDelta.java`): delta.json, 3,716
   guarded ranges / 24,103 bytes in 10 components:
   Main Executable 457, Title and Options 16, Stage Play 76, Game Flow 8,544, Character Select 6,547,
   Select Extension 1,166, CE Options Pages 12, CE Options Menus 4,414, Hamm - Stage 1,857,
   CE Select Assets and Hooks 1,014. Every old range was checked before any write. 1,975 ranges that held
   instructions were cleared and disassembled again inside the range; data ranges kept their definitions.
   The re-export equals candidate's edits.json in every component.
2. C receipt: `notes/ws_heat_strike_20261118/studio_c_sync.py` run from the candidate checkout
   (BAG2CE_SCRIPT_ROOT = primary): "59 MIPS functions; 0 guarded regions" (compiled C equals the imported
   bytes), export unchanged, `ce_c.require_synced()` and `timing_display.verify_import()` pass there.
   Candidate's edits.json unchanged (sha256 4f4d269e...).
3. Analysis (`apply_annotations.py`): endings (4), options (41), game_flow incl. main_executable
   (629), timing_display (95, after game_flow so the CE_C_ timing names win). Programs opened in the
   CodeBrowser first, saved after; bytes re-verified equal to candidate. Spot check: Pad_Read 80022940
   decompiles to the Circle-back rewrite with its evidence comment.

## Tooling changes (CE, new)

- `BAG2CE_ImportEditsDelta.java`: reusable guarded delta import (args: root, delta.json).
- `BAG2CE_ApplyAnnotations.java`: `types_header`, `flow_overrides`, `comments` and `labels` are now
  optional. decomp/endings/annotations.json ("recorded for the next Studio import") has none of them and
  failed before.

## Not done / limits

- No build, no runtime test: Studio bytes equal the already-tested candidate image's export, so the
  candidate BIN (63C1562D) is unchanged. A Studio-profile build from the primary checkout still needs the
  primary on candidate's sources (its C/timing inputs differ from the receipt now).
- Studio-only analysis from worktrees that never had a Studio session (other than the annotation files
  above) does not exist to import. Work outside candidate-20261110 (e.g. claude/code-space-20261123,
  claude/stage-overlay-limit-20261123, experiment/combat-rebalance-phase1-20261118) was not imported.
- Nothing pushed.
