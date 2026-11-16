# Candidate 2026-11-14 (2): Robo-Z (1G) and the Kitty claw park height

User request (2026-11-14): "Commit and integrate, along with other uncommitted and integrated changes. Then rebuild."

## What went in (local `candidate-20261110`, worktree `C:/workspace/candidate-build-20261112`)

| Commit | What |
|---|---|
| ff41b68 (`claude/robo1-port-20261113`) | Robo-Z (1G) port as tested in its worktree (`notes/robo1_port/HANDOFF.md`) |
| 1438a40 | The Kitty-N (1G) session's uncommitted claw change (park at Y 20000 on ported stages instead of 7000; tool + test). It sat uncommitted in this worktree since 2026-11-13; the Tsutomu and Capoeira integrations set it aside. |
| e040541 | `--no-ff` merge onto 6538024 (Capoeira (1G), the donor-clip floor fix). Conflicts were list appends on both sides (registry, ring, pool, previews, song titles, gate lists, PORT_SONGS, generators): union, keeping the theme removal's xa_extend/ce_build. song_title_data.h regenerated. test_robo1_overlay reads Robo-Z Gold's stage DBI from the disc. |
| 941b7c9 | Robo-Z's clip builder passes `ground_rigs` (the floor fix's rule for every port builder), robo1_clips.c re-exported (round trip OK); the merged gate list's stale `test_ending_themes` dropped |
| integration commit | Studio export, timing receipts, this record |

Other uncommitted work found and left alone: only build-regenerated, line-ending-only files (patch files, debug symbol
notes, `ending_subtitles/studio_edits.json`); restored. Untracked `notes/port_parry_reflect_20261112/candidate_build.log`
and `notes/vertical_attack_survey_20261113/` belong to other sessions and are not committed here.

## Studio (canonical, shared), `integrate.py` (this folder) under `multi_llm.py run --resource ghidra`

- `check`: live Studio equalled HEAD's `edits.json` (no component differed).
- `apply`: `timing_display.py --apply` (title 198 FLY'N TO YOUR SOUL; Game Flow), `robo1_studio.py --apply` (Robo-Z Gold
  stage INIT debug dispatch 63 bytes; Main Executable: Clip_RootOffset rewrite + track 198 duration 133), the claw park
  height in the four Kitty-N overlays (guarded by the 7000 version), saved, exported. `apply.log`.
- `ce_c.py compile` first failed: "C function region differs in Ghidra: SelectCursors_Setup". The shared receipt
  `BAG2_build/generated/c_source/applied.json` (written 15:08 by some other run) recorded the RANDOM-slot `li` as 22
  while live Studio held Capoeira's 23; those two words were the only difference. The receipt was backed up
  (`applied.before.json`) and set to the live bytes, then `ce_c.py build` re-imported `SelectCursors_Setup` (li 23 -> 24);
  its trailing plain build failed by profile (expected), then `integrate.py restore` (restored nothing).

Final `edits.json` v HEAD of the merge: Character Select 2, Game Flow 963, Kitty-N (4 overlays) 2 each, Main Executable
174, Robo-Z Gold 63 bytes.

## Build

`ce_build.py build --experiment community` -> `BAG2_build/candidate` (primary's, through the junction), copied to the
OneDrive ROM folder (SHA256 verified). BIN sha256 `1f1620523f8010ae...`, 751,692,144 B = 319,597 sectors (74 min =
333,000). Port gate **807 tests OK** (`build.log`). The first build's gate found the two items fixed in 941b7c9.

## Runtime (cold boots of this image, task DuckStation `C:/workspace/ds_robo1`, MCP 2386, private card)

`runtime/robo_rt.py` + `robo_modes.py` (from the port worktree, pointed at `BAG2_build/candidate`), logs `runtime/run_*.log`.

| Check | Result |
|---|---|
| Debug Stage Select P1 Robo-Z (1G) v CPU on stage 25: track 198, chart 818, VS rule (both tiny, no giant) | PASS |
| ONE PLAYER, first rival Robo-Z (1G): giant CPU at the origin, human tiny on the rooftop | PASS |
| 2P VS P1 Robo-Z Gold v P2 Robo-Z (1G) on stage 25: no giant | PASS |
| Robo-Z Gold's stage 11 in Debug Stage Select, P1 Gold, Pause > RETRY: P1 stays the giant | PASS |
| ONE PLAYER as Robo-Z (1G) | PASS |
| Capoeira (1G) control on stage 24 | PASS |

## Not done / not verified

- Not pushed, not published, not merged to main.
- The claw change at runtime (Kitty-N's attack on a ported stage); Robo-Z (1G)'s attack/reflect at runtime (open items in
  `notes/robo1_port/HANDOFF.md`).
- `applied.json` is local generated state (not committed); it now matches live Studio.
