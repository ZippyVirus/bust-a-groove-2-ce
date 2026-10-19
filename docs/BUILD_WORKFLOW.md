# CE builds and persistent save

Shared by Codex and Claude. Updated 2026-10-16.

## Output locations

- `C:\Bust a Groove 2 CE\BAG2_build\BAG2CE_USA.cue` is the main CE disc to play.
- `C:\Bust a Groove 2 CE\BAG2_build\candidate\BAG2CE_USA.cue` is the single reusable test build.
- `C:\Bust a Groove 2 CE\BAG2_build\memorycards\BAG2CE.mcd` is the persistent completed CE card.
- `C:\Bust a Groove 2 CE\BAG2_build\archive` holds earlier published builds, one folder per
  version (`<date>_<name>`). Publishing moves the previous published build there.

DuckStation's game list scans the project recursively but excludes `candidate`
and `archive` (`ExcludedPaths` in `settings.ini`), so only the retail discs and
the published build, titled "Bust A Groove 2 CE (Latest)", are listed. Open an
archived image directly when an old version is needed.

Reuse the existing candidate in place for each iteration. Do not create extra
playable copies or DuckStation game-list entries for individual tasks. Save
development checkpoints with Git commits instead of accumulating test discs.

The build root moved from `C:\BAG2_build` into the project (found on 2026-10-16);
older notes still show the old path. Do not create additional sibling build folders. Keep research
and screenshots in this project's `notes/`. Original discs and `extracted/` are
inputs and must remain untouched. Older research directories already inside the
build root are not current disc releases.

## Main editing workflow

Use `BAG2_ghidra/BAG2CE_Studio.gpr` as the CE editing workspace. Open it with
`Open BAG2 CE.cmd`. In Ghidra's Script Manager, the **BAG2CE_BuildCandidate**
action exports workspace edits and invokes the build wrapper below. Named grid
position and sprite helpers are available alongside direct instruction/data
editing. See `docs/GHIDRA_WORKFLOW.md` for the human-facing workflow and limits.

Exported edits are in `patches/ghidra/edits.json`. The builder validates the
component baselines and expected old bytes before applying them after the base
generators. Do not discard/reimport a workspace to get past a baseline mismatch;
preserve the human's edits and reconcile the changed base first.

## Build, test, publish

1. From the project root run `python tools/ce_build.py build`. This regenerates
   the CE sources and consolidates selected patches by target file, with a feature
   index from `patches/manifest.json`. Ghidra byte edits apply last.
2. Cold-boot the candidate using DuckStation MCP at
   `http://127.0.0.1:2346/mcp`. Test affected features and record results. Never
   load an older emulator save state as evidence for new disc code.
3. Shut down emulation, then run `python tools/ce_build.py publish`.
   Publication copies the candidate bytes, checks their build receipt, and
   verifies that the published disc matches. It does not decide whether runtime
   tests are sufficient; the operator must perform and document those tests.
4. Cold-boot `C:\Bust a Groove 2 CE\BAG2_build\BAG2CE_USA.cue` and check the mounted path and card.

Experiments are opt-in: `python tools/ce_build.py build --experiment <name>` adds a generator's patches and
replacement files (`build.py --extra-patches` / `--replace`) to the candidate. `BUILD.json` records them and
`publish` refuses such a candidate by default. To explicitly promote a tested feature,
supply `publish --promote-experiment <name> --release-id <version>` for every
experiment in that candidate. A promotion must match the receipt exactly.
Costume test candidates remain unpublishable.

`tools/build.py` remains the low-level builder. Use the wrapper for routine work.
USA CE builds also run `tools/build_title_logo.py` after guarded patches, adding
`tools/assets/title/community_edition.png` beneath the retail title logo. This
applies to normal and experimental candidates; `--no-patches` skips it. The
original logo pixels and colors are preserved. The title asset package is
appended and its archive pointer updated, leaving other entry offsets intact.
The manifest lists every applied patch and file digest. `BUILD.json` records the
candidate artifact digests; the published XML has its source paths rewritten to
the main build directory, so its digest differs from the candidate XML.
Only one agent should build/publish at a time.

## Completed save on boot

DuckStation's per-game settings for serial `SLUS-01159` select a shared card at
the fixed path above, independent of image filename or directory. The card was
seeded from the existing USA save, whose eight character unlock flags and eighteen
Dance View completion flags are set. Its PS1 filename is `BASLUS-01159`.
The original USA and former CE cards are unchanged.

The per-game settings are at
`C:\Users\NinSe\OneDrive\Documents\DuckStation\gamesettings\SLUS-01159.ini`:

```ini
[MemoryCards]
Card1Type = Shared
Card1Path = C:\Bust a Groove 2 CE\BAG2_build\memorycards\BAG2CE.mcd
Card2Type = None
```

Use Windows backslashes here: this installed emulator failed to open/save the
forward-slash absolute path and temporarily presented a blank card. The corrected
path mounts the existing save. The serial setting also applies to the USA retail
disc because CE retains that serial.

Build and publish commands never touch memory cards. Do not overwrite the live
card to restore completion on every boot; preserve later scores and settings.
An initial completed seed and the previous per-game configuration are backed up
in `notes/debug_menu_research/ce_save_setup/`. Shut down emulation before any
manual card restoration. This is a persistent emulator save, not save data
embedded in the disc or an emulator save state.

## Consolidation evidence

The newly built candidate and previously tested debug-menu image both had disc
MD5 `9c31297c62a2e233a8b7e61a646acad3`; the exact candidate was published to the
main CE path. The three obsolete directories `C:\BAG2_debug_build`,
`C:\BAG2_debug_build_v2`, and `C:\BAG2_debug_menu` were removed after publication.

Cold-boot validation after setup: the published image mounted the dedicated card
with `BASLUS-01159` present on two successive boots. After each boot the save
structure at `0x8004F650` contained all 26 character/Dance View flags set to 1.
No cheat or emulator save-state load was used for these checks.
