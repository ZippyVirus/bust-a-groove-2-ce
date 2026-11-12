# 1st Groove variants inherit their BAG2 counterpart's MIX lists (2026-11-11)

Branch `claude/variant-mix-commands-20261111`, worktree `C:/workspace/variant-mix-20261111`,
base `da78dfb` (= origin/candidate-20261110, contains Shorty (1G)). Not committed, not merged, not in
the shared candidate.

User request: "Ensure that 1st Groove variants inherit their mix mode move sets from their original
2nd Groove counterparts."

## What changed

- Ports: Heat (BAG1) id 23, Strike (BAG1) id 24, Kelly (BAG1) id 33, Shorty (BAG1) id 34.
  Their MIX lists were BAG1 directions + the BAG2 counterpart's final button (71-72 of 74 ids differed
  from BAG2). Now MIX = the BAG2 character's own retail lists on both sides. NORMAL and EASY unchanged.
- Command mode selects only the inputs per command id (8004EDCC/8004F00C tables); clips are by id, so the
  variants still dance their BAG1 moves in MIX.
- `tools/bag1_commands.py`: `modes(counterpart=True)` leaves MIX empty; `counterpart_ports()` reads the
  select-variant registry. `repack()` already keeps lists it is not given (no change).
- `decomp/<port>/assets/<port>_commands.c`: MIX block emptied, header explains; exports regenerate it.
- `tools/test_port_identity.py`: `test_variant_mix_is_counterparts` (in the mandatory gate).
- `docs/PORTING_BAG1.md`: shared rule under the anti-clone gate section.

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/variant-mix` (worktree),
BIN sha256 5dfe5bae...dd31a, gate 496 tests OK ("BAG1 compatibility checks passed" for all 8 ports),
log `build.log`. Isolation, so the active Hamm-camera session's Studio/receipts were not touched:
- The worktree has its OWN `BAG2_build` (copy of the primary `generated/`, not a junction).
- `generated/c_source/applied.json` there carries the c_source receipt of the shared candidate
  BUILD.json of 2026-11-10, which was built from this same base (C inputs identical; edits.json identical
  apart from CRLF). The shared receipt held the other session's uncommitted camera.c.
- `BAG2_build/candidate/files/{SLUS_011.59,BUST2.BIN}` copied from the shared candidate: ending_themes
  and test_shorty1_stage.test_relink_dry_run (via roster_scope.CAND) read that fixed path in every
  `--out` build. Ignored inputs copied from the Shorty worktree: tools/assets (22 files), mkpsxiso.exe.
- `tools/options_menus/remap_policy.h` must be LF for the timing receipt (restored afterwards).

## Runtime (cold boots, own DuckStation copy, MCP port 2391, PID 12028, private card copy; shut down)

`runtime/mix_rt.py` reads what the game uses: g_PlayerCommandMode, the player's slot, the live relinked
CommandTableShort/Long rows (0x8005E970 / 0x8005ECD0) for [slot][MIX][side] and every list in RAM.

- `vs1`: P1 Heat (BAG1) slot 23, P2 Strike (BAG1) slot 24, both MIX: live MIX = BAG2 Heat / Strike
  (74 ids, 0 differing), live NORMAL still BAG1. ALL PASS.
- `vs2`: P1 Kelly (1G) slot 25, P2 Shorty (1G) slot 26, both MIX: same. ALL PASS.
- `camp`: ONE PLAYER, P1 Shorty (1G) MIX, first campaign match (state 15, rival 16): same. ALL PASS.
- Screen: Heat (BAG1)'s MIX bar shows left up right O = BAG2 Heat MIX id 52; that list was in neither his
  old MIX nor his NORMAL (`shots/vs1_03_match_bar_2.png`).
- Pitfall: the ONE PLAYER match runs in game state 15 (VS uses 19); 15 with a black frame right after
  the commit is the loading of that match, not a hang (`camp_ab.py` A/B against the shared candidate).

Not covered: Debug Stage Select; a full played MIX match with judged inputs.

## Candidate (2026-11-12)

Merged into local `candidate-20261110` as 4d64249 (on 8bd8c97, Hamm camera / Mix marker). `BAG2_build/candidate`
rebuilt from it: BIN sha256 25c620446463548de6663db5d0867b399cc2733270f8f5de73db8644b94ba400, gate 496 tests OK,
all eight BAG1 compatibility checks passed (`candidate_build.log`). Cold boots on the candidate (own DuckStation,
port 2391, shut down afterwards): `vs1`, `vs2` and `camp` ALL PASS (`runtime/candidate/*.json`).
Not pushed (origin/candidate-20261110 is still da78dfb).
