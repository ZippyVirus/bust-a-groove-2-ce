# Candidate 2026-11-23 (evening): stragglers committed, shared image rebuilt

Commits on `candidate-20261110` since 79c7586:
- efb3989: merge `codex/model-resource-20261115` (retail model review/checker tools; no disc effect).
- af357be: the primary checkout's uncommitted docs/tools (Ghidra concurrency rule, DuckStation cleanup
  procedure + window identity patch, MODEL_FORMAT lighting/culling, vanilla inventory tool).

Deliberately not merged: the combat line (`experiment/combat-rebalance*`, `claude/combat-rebalance-20261117`)
and the branches built on it (`claude/code-space-20261123`, `claude/module-slot-20261123`); Banbi
(`claude/banbi-slot-20261116`, user decision 2026-11-23) and its `capacity_fixture.py` row_sources change.

Build: `ce_build.py build --experiment community` from `C:/workspace/candidate-build-20261112` with the CRLF
mirror (`notes/versus_cpu_20261120/tools/crlf_mirror.py apply|restore`, 1 file: remapping receipt) and
`BAG2CE_MAIN` = that worktree; missing `BAG2_build/generated` inputs (incl. `arcade_songs/`) were added
(add-only) from `C:/workspace/overlay-limit-candidate-20261123`. Port gate 953 tests OK; "27 stage overlays end
at or below 801EA000". `BAG2_build/candidate/BAG2CE_USA.bin` CRC32 `B4AA5B6F`, synced to OneDrive.

Runtime: the disc is byte-identical (CRC32 B4AA5B6F) to the overlay-limit candidate test image that passed
VS stages 21/23 at CPU 80 (notes/stage_overlay_limit_20261123/HANDOFF.md). No new cold boot was run here
(DuckStation MCP unavailable in this session).
