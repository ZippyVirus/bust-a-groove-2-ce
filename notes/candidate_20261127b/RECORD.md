# Candidate 2026-11-27 b: the BAG1 ports' floor clipper merged

User (2026-11-27): "Fix what's not covered" (after the candidate 7e657d22 push: the black floor wedge under low cameras
on Heat (1G)'s stage, Capoeira (1G)'s pair framing and a Fever close-up not seen in play, the shared candidate image /
OneDrive copy not rebuilt).

- Integration branch `claude/candidate-int-20261127` (7e657d22 = origin/candidate-20261110) in the combat worktree, as
  in notes/candidate_20261127 (the candidate checkout C:/workspace/candidate-build-20261112 still holds another
  session's uncommitted disc-size-limit work at 9d871775; untouched). b122de24: merge of
  experiment/combat-rebalance-phase1-20261118 bfed2e70 (the shared floor clipper, notes/bag1_floor_analysis_20261127/
  FLOOR_CLIPPER.md); one conflict, the harness environment.json (combat side taken).
- Build `BAG2_build/tests/candidate-int-20261127b` (ce_build build --experiment community, Game Flow Extension on,
  CRLF mirror for the receipts): port gate **1014 tests OK** (1 skipped; +3 = tools/test_port_floor.py), BAG1
  compatibility for all 13 ports, `port_floor: 7 BAG1 floor routines in 7 stage rows`; CRC32 **FDD65E9C**, sha256
  56a19f83642ce1d5....
- Cold boot (combat DuckStation, MCP 2433), VERSUS Heat v Kitty-N on Heat (1G)'s stage 17
  (`notes/bag1_floor_analysis_20261127/runtime/int_b_stage17.json`, frame-exact shots): hook `jal 801FA030` from the
  first dancing frame to the end; at eye 1, 76, 102, 124 and 149 the floor reaches the bottom edge; no crash.
- Canonical Studio (`studio_sync.py`, log `studio_sync.log`): live equalled 7e657d22; Game Flow Extension refreshed
  (stale baseline replaced, 58 names applied); delta 0 components / 0 bytes (the clipper hooks at run time, no
  Ghidra edits); C sync unchanged, receipt current.
