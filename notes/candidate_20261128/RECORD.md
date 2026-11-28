# Candidate 2026-11-28: the recent unmerged branches merged

User (2026-11-28): "Merge all recent unmerged changes to candidate".

## What was merged (committed tips only), on `claude/candidate-int-20261127` from 39f0b73c (= origin then)

| merge | branch | tip | content |
|-------|--------|-----|---------|
| 21b85412 | claude/beta-fixes-20261127 | 26ed78b5 | Discord beta fixes (stage-25 Jammer crash, 1G winners in the credits, Heat subtitles, Strike (1G) guns); carries claude/disc-71min-20261127 ef40d393 (disc fits real hardware: 71:00 data limit, inner movie, end padding, XA regroup, BUST2.BIN LZB) |
| 2a26c9dc | claude/robo-end-camera-20261128 | 3027fb0e | Robo-Z (1G)'s stage: result shots frame tiny dancers, giants stay down after the song |
| 43dffe46 | claude/credit-signature-20261128 | 82b4e8b2 | ZippyVirus credited as the BAG2CE developer on every USA disc |
| 445eb4f6 | claude/one-player-modes-20261127 | 2b19f1d9 | 1 PLAYER MODE box: FIRST GROOVE / SECOND GROOVE / TENGOKU MIX on the title |
| 370290ee | claude/decomp-proof-20261126 | 44d7d2f0 | decompilation proofs (tools/prove_exe.py, proof units, final-link / setup C) |
| (merge) | claude/combat-ending-check-20261125 | 4be346ca | combat ending check record |
| 275421f1 | claude/vanilla-stage-render-20261125 | 7a78281d | vanilla stage render baseline, Shorty's tunnel clipped with WIDESCREEN, the real WIDESCREEN byte in Shorty's sky |

Conflicts resolved:
- decomp-proof: the readable proofs `archive_load.c`, `xa_track_map.c`, `stage_visibility.c` = decomp-proof's proven C
  with the disc-size branch's notes (LZB decode in Archive_PollRead; the XA regroup channel) and without the Hamm-stage
  cull (removed from the disc 2026-11-27): **the proofs of these units must be re-run against a current disc**
  (tools/prove_exe.py). Annotation JSON 3-way merged by entry (no real conflicts); imported.json regenerated.
- vanilla-stage-render: tools/ce_build.py = candidate (CRLF) + its test_shorty_tunnel_clip call; annotation JSON merged
  by entry (16 evidence / 10 name+confidence values both sides had changed: the candidate's kept); patches/ghidra/
  edits.json merged per component and, for the Main Executable, byte by byte: no conflicting byte; against the
  candidate nothing lost, +215 bytes Main Executable and +1391 bytes Shorty from the branch.

Left out:
- uncommitted work in other sessions' checkouts at merge time: beta-fixes (38 modified), one-player-modes (45),
  candidate-build-20261112 (20). Two sessions were busy (Discord beta tester feedback, Robo-Z end-of-match camera).
- older branches: claude/module-slot-20261123 (opt-in module slot; its ending fix superseded by the combat line's own,
  per its handoff), main / origin/main rule commits, origin/claude/sweet-knuth-beu7ij (decomp progress note on main),
  everything from 2026-11-18 or earlier.

## Studio, build, cold boot

- Canonical Studio (`studio_sync.py`, log `studio_sync.log`): live had moved past 39f0b73c (other sessions imported
  parts of these branches: 22 components); every byte live changed was already the merged value (none the merge
  lacked), so the sync went ahead: Game Flow Extension refreshed (59 names), delta 6 components / 7,287 bytes, export
  equals the merged edits, C sync (select_grid.c, select_pool.c, title_menu.c, ce_c_functions.py) done, receipt current.
- Build `BAG2_build/tests/candidate-int-20261128` (ce_build build --experiment community, CRLF mirror for receipts):
  port gate **1023 tests OK** (1 skipped), BAG1 compatibility for all 13 ports, port_floor 7 routines; XA regroup
  264,936 -> 228,128 sectors; BUST2.BIN 45,054 -> 30,765 sectors; data ends at 268,443 sectors (50,907 below 71:00).
  BAG2CE_USA.bin CRC32 **C4D5C8EB**, BAG2CE_USA_80MIN.bin **6245BBD2**.
- Cold boot (combat DuckStation MCP 2433, relaunched: it had crashed at 13:22, emulator-side access violation): title
  -> VERSUS -> Heat v Kitty-N on Heat (1G)'s stage; floor clipper hook live start to end
  (`notes/bag1_floor_analysis_20261127/runtime/int_20261128_stage17.json`). Black under the horizon in two single shots
  was checked frame by frame (`runtime/floor_steps.py`, `steps_int_20261128.json`, and the disc-size base image
  `steps_disc71.json`): it occurs only on frames rendered with the eye below the floor (BAG1's whole-floor skip in its
  below-floor solo shots; the picture lags the eye by a game frame); frames rendered above the floor show it.
- Not checked in play here: the 1 PLAYER MODE box itself, the credits, Robo-Z (1G)'s result shots, the WIDESCREEN
  tunnel (their branches' own runtime records hold that evidence), real hardware.
