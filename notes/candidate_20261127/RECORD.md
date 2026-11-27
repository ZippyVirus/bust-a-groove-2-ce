# Candidate 2026-11-27: the combat line (BAG1 camera and rendering on every port) merged

User (2026-11-27): "Complete those open tasks"; then, with another session's uncommitted disc-size-limit work in the
candidate checkout (C:/workspace/candidate-build-20261112: AGENTS.md, CLAUDE.md, docs, tools/build.py,
tools/xa_track_map.py, ... written 13:33, owner unknown), "Merge separately".

- Integration branch `claude/candidate-int-20261127` in the combat worktree, from candidate-20261110 9d871775
  (= origin). 67ef1b82: merge of experiment/combat-rebalance-phase1-20261118 022cdc93, no conflicts:
  level-up fresh chain and SHOW STEALER! under CLASSIC (b9244b05), the ported-stage song tail before Fever
  (42424dad), the BAG1 stage-draw / camera decompile (00a88263), the shared BAG1 camera and rendering for every port
  with Frida and Hamm on the same code (1fe23a85), BAG1 camera items 3..9 (022cdc93).
- The other session's checkout is untouched; its branch ref there stays at 9d871775 until it commits / pulls
  (its uncommitted edits to docs/PORTING_BAG1.md and tools/ce_build.py may need a merge then).
- Build `BAG2_build/tests/candidate-int-20261127` (ce_build build --experiment community, Game Flow Extension on,
  CRLF mirror for the receipts): port gate **1011 tests OK** (1 skipped), BAG1 compatibility for all 13 ports;
  CRC32 **E96963C0**, sha256 847f7812a4626aa7.... The shared BAG2_build/candidate image and the OneDrive copy were not
  rebuilt (they belong to the candidate checkout).
- Cold boot (combat DuckStation, MCP 2433): VERSUS on Heat (1G)'s stage (17), a full song
  (`notes/bag1_floor_analysis_20261127/runtime/int_stage17*`): solos below the floor (eye to -2346) with the floor
  hidden whole; just above it (eye 29..263) the near tile rows drop as BAG1's own floor routine does; home framing after
  the song; no crash.
- Canonical Studio (`studio_sync.py`, log `studio_sync.log`): live equalled 9d871775; Game Flow Extension refreshed
  (44 names); delta 4 components / 32,487 bytes imported; export equals this branch's edits.json in every component;
  C sync unchanged, receipt current.
