# Game Flow Extension: Studio component and default on the combat line (2026-11-25)

User request (2026-11-25): register the 16 KB Game Flow Extension in Studio and make it standard for the combat
line. The user chose **a Studio copy for the combat line** over integrating combat into candidate first, because
canonical Studio matches the candidate disc, which has no extension.

Branch `claude/gfx-studio-20261125` (worktree `C:/workspace/gfx-studio-20261125`), cut from the combat branch
`experiment/combat-rebalance-phase1-20261118` at 2b51e87. Merged into the combat branch (user: "merge when idle",
then "merge now") as 0db51c3 and 68195f5; not pushed. Coordination messages to the combat session were held and
expired (different permission mode). See "Merged into the combat branch" below.

## Baselines

- Retail: USA SLUS_011.59 / BUST2.BIN (`extracted/USA`), unchanged.
- CE before: combat 2b51e87 with `--gf-extension`. Rebuilt here as `BAG2_build/tests/gfx-base`: CRC32 E8A1E920,
  identical to the combat session's disc z.
- CE after: `BAG2_build/tests/gfx-studio-b`, CRC32 F0A156C7, port gate 954 tests OK, built without any flag
  (the extension is the default now).

## What changed

1. **Build order** (`tools/build.py`, `tools/game_flow_extension.py`). The extension used to be linked at final
   addresses *after* the relink and appended to the archive. Now `install()` carries the **Studio-address** image
   in Game Flow (entry 4) *before* the relink, padded to the whole 16 KB. `tools/relayout.py` translates it with the
   rest of the program, the same as any Studio component. `prelink/` holds the Studio layout, and the port gate's
   relink check covers it with no special replay (GFX_INSTALL.json schema 2; `replay()` still handles schema 1).
   After the relink, `install_extension()` checks that the relinked bytes equal the same C linked directly at final
   addresses. It found the same 22 translated words as the old post-relink link.
2. **Studio registration** (`python tools/game_flow_extension.py map-workspace`). In the workspace manifest
   (`BAG2_build/generated/ghidra/workspace.json`, per checkout, ignored by git):
   - Game Flow gets `mapped_size` 0xF73B (its own body).
   - New component **Game Flow Extension**: `overlay_region` entry 4, offset 0xFD20, size 0x4000, base 801FA000,
     project path `/CE Workspace/CE Additions/Game Flow/Game Flow Extension`. Its baseline is the padded
     Studio-address image, stored in `generated/ghidra/baseline/`.
   - It regenerates `decomp/game_flow/extension/annotations.json`: 22 functions (6 entry slots + 16 routines) and
     10 data labels from the link symbols, with `gfx_types.h` (GfxDiag) for the diagnostics record.
3. **Source-owned guard.** The build stops if the C (meter_hud.c, gfx_ext.c or the pool it calls) changed since the
   registration ("run map-workspace"), the same pattern as `timing_display.py --offline`. `ce_ghidra.apply_edits`
   refuses Ghidra byte edits to the component.
4. **Loaders without the extension.** `game_flow_extension.components()` leaves the component out when a
   BUST2.BIN has no extension: the shared candidate, a `--no-gf-extension` build, older discs. It is used by
   `relayout.load`, `roster_scope.modules` (the port tests' relink dry runs read the shared candidate) and
   `ce_ghidra.verified_candidate`.
5. **Default on** (`tools/ce_build.py`). `--gf-extension` is now the default (kept as a no-op flag);
   `--no-gf-extension` turns it off. Candidate builds are allowed. Publication still refuses an extension build
   (no real-hardware run yet).
6. **Studio copy.** `C:/workspace/gfx-studio-20261125/BAG2_ghidra/BAG2CE_Studio` is a copy of canonical Studio
   (copied with Ghidra closed; the canonical lock file was stale from 2026-11-11). `python
   tools/game_flow_extension.py studio` imports the program through `BAG2CE_RefreshComponent.java` (new: removes
   only a stale copy of a source-owned program), then `BAG2CE_Setup.java`, then `BAG2CE_ApplyAnnotations.java`
   (linked mode). Result: 34 applied, 0 skipped; GfxDiag = 52 bytes.
7. Tests: `tools/test_game_flow_extension_studio.py` (8 tests: carry layout, locators, Game Flow prefix unchanged,
   descriptor, loaders without the extension, refused Studio edits, registration), run by `ce_build.py` when the
   extension is on.

## Evidence

- `notes/gfx_studio_20261125/compare_builds.py gfx-base gfx-studio-b`:
  - 115 Studio components byte-identical, Game Flow included.
  - Extension image identical (sha bfaea5c1baa5…, 7,504 of 16,384 bytes used).
  - The disc is 27 sectors smaller: Game Flow's old 31 sectors are now compacted away, +4 for the padding.
  - Rows 501–508, written after compaction, moved +9 sectors (40 − 31).
  - One executable word differs, 8004BCB4 `addiu t1, t1, …` (0x48ADA3 → 0x48ADAC): a sector address of one of those
    rows, also +9.
- Runtime (private DuckStation `C:/workspace/ds_gfx_studio_20261125`, MCP 2474;
  `notes/code_space_20261123/tools/gfx_check.py`, now with `GFX_MCP_URL`). All samples: extension code identical
  to the built image, 0 guard-band hits, 0 stack-guard hits, image_bad 0.
  - VS Heat v Kitty-N (REVISED), pause, Retry, quit to title, second VS after a Game Flow re-install: draw peak
    801F7A3C (`runs/vs0_retry`).
  - Practice: peak 801F7A18 (`runs/practice`).
  - Attract demo: peak 801F777C (`runs/demo`).
  - 1P campaign, CLASSIC, retail rival order, each match skipped with L2+Start: all nine matches (rivals 8, 2, 4,
    9, 7, 3, 1, then Robo-Z Gold on stage 11 with the deep-stack boss intro, then Pander on stage 6) and the ending
    (state 27). 17 samples, draw peak 801F7A70 (`runs/campaign_skip`).
- Harness fix: on re-entry the VERSUS select keeps both picks and opens P2's COMMAND box (EASY/NORMAL/MIX), which
  needs one more Cross. The old harness stopped there on the baseline disc too (`runs/base_requeue_select.png`).

## Merged into the combat branch (2026-11-25 evening)

- 0db51c3 merged 41cee29 while the combat session was idle with 29 uncommitted files (none of them mine; left as they
  were). The combat session then committed 4af4d1c. 68195f5 merged 83eb86c (`BAG2CE_STUDIO_PROJECT`).
- `map-workspace` in the combat worktree registered the extension at the combat code (7,448 bytes, baseline
  fc30e379ba3f). The same command in this worktree, fast-forwarded to 68195f5, gives the same baseline.
- `studio` with `BAG2CE_STUDIO_PROJECT=C:/workspace/combat-studio-20261125` (a junction to the combat worktree's
  `BAG2_ghidra/`, a copy of this branch's Studio copy). `BAG2CE_RefreshComponent` removed the stale program (baseline
  75e9…, from 2b51e87) and Setup imported the current one; 34 annotations applied, 0 skipped.
- Build in this worktree at 68195f5: `BAG2_build/tests/gfx-combat-a`, CRC32 4026EF1A, gate 960; relinked extension
  equal to the direct link (21 words translated).
- `compare_builds.py` against the combat session's disc `combat-rebalance-ac` (same code, old post-relink flow):
  115 components equal, extension image identical (6f5950ec267b…), the same 27-sector saving, +9 row shift and one
  executable sector word as on 2b51e87.
- Runtime on that disc (`runs_combat/`, private DuckStation MCP 2474): every installed sample had the extension code
  identical to the built image, 0 guard-band hits, 0 stack-guard hits.
  - VS Heat v Kitty-N with Retry, quit and a second VS after re-install: draw peak 801F7A44.
  - Practice: peak 801F7A18.
  - Attract demo: peak 801F7A78.
  - 1P campaign, CLASSIC, retail order, skipped matches: all 9 matches (Robo-Z Gold on stage 11 included) and the
    ending (state 27), 17 samples, peak 801F79B0.

## Remaining binary dependencies / open items

- **Canonical Studio** has no extension program. It gets one when the combat line is integrated: merge this branch
  into combat, then into candidate, then run `map-workspace` and `studio` in the primary checkout with the
  integration lock. Until then the combat line's Studio copy is this worktree's `BAG2_ghidra/`.
- **edits.json**: Game Flow's exported record still has no `mapped_size`. Studio exports write it from the manifest
  next time. `apply_edits` spans the same bytes either way. `ce_ghidra.verified_candidate` (prepare/expand/map-packed
  only) would report "Exported mapping differs: Game Flow" until then.
- **The pool variant is not in Studio**: Game Flow's Studio program still shows the pool before meter_hud.c moved
  out (the build installs the variant before the relink). Importing it belongs with the combat line's timing import
  (`timing_display.py`), owned by the combat session.
- **Real hardware**: not run. Publication stays refused for extension builds.
- **The installed Ghidra scripts** (`%USERPROFILE%/ghidra_scripts`) are older than the repository's. Headless runs
  pick them first, so the annotations carry `types_header`/`types_category` to stay compatible. Reinstalling them
  (`ce_ghidra.py install`) affects every session and was not done.
- **Mode Module Slot** (`claude/module-slot-20261123`) uses the same 16 KB and cannot be combined with the
  extension. Two module-slot DuckStations were running on 2026-11-25 (ports 2472/2473), so someone may be working
  on it.

## Pitfalls

- A new C:/workspace worktree also needs the ignored `tools/assets/` copied from a working checkout (the first
  baseline build failed in `burger_select.py` without `select_name.tim`), plus mkpsxiso/dumpsxiso and the CRLF mirror.
- analyzeHeadless returns 0 after a script error. `studio()` checks for `SCRIPT ERROR` and the script's own report.
- PowerShell 5.1 `Set-Content -Encoding utf8` writes a BOM; strip it from DuckStation's settings.ini.
- Ghidra refuses a project folder whose path contains a dot-folder (`.claude/worktrees/...`): `studio` reads
  `BAG2CE_STUDIO_PROJECT`; point it at a junction such as `C:/workspace/combat-studio-20261125`.
