# CE builds and persistent save

Successful builds also emit `EMULATOR_SETTINGS.json`, `DuckStation-BAG2CE.ini`
and `EMULATOR_SETTINGS.txt`, hashed in `BUILD.json`. Include these companions
in patch downloads and derived disc bundles. The JSON identifies the source
disc and the recommended emulator/game settings; the disc cannot apply them.
A launcher or patcher must explicitly consume the profile. The INI is for
merging into a selected per-game profile, preserving other preferences.
Never replace global settings, controller mappings or memory cards.
Audio buffer size is a device-dependent starting point. Publication verifies
and copies the same companions. Existing OneDrive sync still copies only BIN/CUE.

Shared by Codex and Claude. Updated 2026-10-24.

For simultaneous clients, follow `MULTI_LLM_WORKFLOW.md`. Task-owned test images
under BAG2_build/tests/<task> are permitted with `ce_build.py build --out`; they
do not replace the final combined candidate. The wrapper now locks Studio/build
resources across worktrees for the entire command. Do not invoke it from inside
a `multi_llm.py run --resource ghidra` transaction, or nest a build lock.

## Output locations

- `C:\Bust a Groove 2 CE\BAG2_build\candidate\BAG2CE_USA.cue` is always the latest playable CE build.
- `C:\Bust a Groove 2 CE\BAG2_build\BAG2CE_USA.cue` is the last published snapshot.
- `C:\Bust a Groove 2 CE\BAG2_build\memorycards\BAG2CE.mcd` is the persistent completed CE card.
- `C:\Bust a Groove 2 CE\BAG2_build\archive` holds earlier published builds, one folder per
  version (`<date>_<name>`). Publishing moves the previous published build there.

DuckStation's game list scans the project recursively and includes `candidate`
(as of 2026-10-22). It still excludes `archive` (`ExcludedPaths` in `settings.ini`).
The candidate is titled "Bust A Groove 2 CE (Latest - Candidate)" and the published
snapshot "Bust A Groove 2 CE (Published Snapshot)" in `custom_properties.ini`.
Check the path in game properties: `BAG2_build/candidate/BAG2CE_USA.cue`. Open an archived image directly
when an old version is needed. Rescan the game list after rebuilding if needed.

For single-client work reuse the existing candidate in place. Do not create extra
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

When editing C tables or enabled C functions, use **Build Edited C.cmd** or `python tools/ce_c.py build`
with Studio open. It compiles and syncs the table and MIPS code bytes into Ghidra, exports the
existing edits and invokes this same wrapper with the Studio profile. Direct
wrapper builds reject C inputs changed since their last import. See
`docs/C_SOURCE_WORKFLOW.md`. Initial builds before creating a workspace still
use the normal wrapper without a C import.

1. From the project root run `python tools/ce_build.py build`. This regenerates
   the CE sources and consolidates selected patches by target file, with a feature
   index from `patches/manifest.json`. Ghidra byte edits apply last.
   Studio port builds also run `tools/check_port_compatibility.py`. This is a
   mandatory gate for shared BAG1 movement, stage ABI and known regressions,
   recorded in `candidate/PORT_COMPATIBILITY.json` and hashed in BUILD.json.
   Register new ports in `tools/bag1_ports.json`. Runtime checks below remain
   required; do not bypass the gate to obtain a successful build receipt.
   On the combat line (since 2026-11-25) builds include the 16 KB Game Flow
   Extension by default (`tools/game_flow_extension.py`, a registered Studio
   component). `--no-gf-extension` builds without it, and only such a build can
   be published until the extension has run on real hardware.
2. Cold-boot the candidate using DuckStation MCP at
   `http://127.0.0.1:2346/mcp`. Test affected features and record results. Never
   load an older emulator save state as evidence for new disc code.
3. Leave the tested candidate running. The user always opens candidate for the
   latest build. Close unused task-owned test instances before handoff using
   the session cleanup procedure in `MULTI_LLM_WORKFLOW.md`; preserve other
   clients' instances and the shared candidate window. Publishing is optional;
   when publishing, shut down emulation,
   then run `python tools/ce_build.py publish`.
   Publication copies the candidate bytes, checks their build receipt, and
   verifies that the published disc matches. It does not decide whether runtime
   tests are sufficient; the operator must perform and document those tests.
4. After an optional publication, cold-boot `C:\Bust a Groove 2 CE\BAG2_build\BAG2CE_USA.cue`
   and check the mounted path and card. Finish by cold-booting candidate again,
   keeping the latest build at the user's normal path.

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

## OneDrive ROM copy

After a successful `python tools/ce_build.py build`, including Studio and edited-C
builds that call the wrapper, the project-root `sync-rom.ps1` copies exactly
`BAG2CE_USA.bin` and `BAG2CE_USA.cue` from candidate to
`C:\Users\NinSe\OneDrive\ROMs\Bust a Groove 2 CE` on this machine. It resolves the
personal OneDrive root from `OneDriveConsumer` (or `OneDrive`) on other machines.
It runs after the mandatory compatibility gate and `BUILD.json` creation.
Failed builds do not invoke it. Publishing does not invoke it.

Both source SHA256 digests must match `candidate/BUILD.json` before any copy.
Copied files are hash-checked; unchanged destination files are skipped. The cue
already references the adjacent bin by filename. No recursion, folder backup,
deletions, zip files, generated files, receipts, or memory cards are involved.
Other files already in the destination are left alone. Candidate remains the
normal DuckStation path. A successful local copy does not confirm cloud upload;
the signed-in OneDrive client handles that separately.

To retry a failed copy without rebuilding, run from the project root:

```powershell
powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File .\sync-rom.ps1
```

Add `-WhatIf` for a preview that writes nothing, or `-Destination 'D:\Some folder'`
for a one-time alternate destination. Change the default relative path in the
script to change the automatic build destination. ExecutionPolicy Bypass applies
only to that PowerShell process. Copy failure returns a nonzero wrapper result
with an explicit message that the candidate itself was built successfully.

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

## Community profile name (2026-10-26)

The established Studio feature set is named `community` (formerly `frida`).
Use `python tools/ce_build.py build --experiment community`, or Studio's
Build Candidate action, which supplies the profile automatically. This is a
name change only: generators, Studio baselines, byte edits, publication rules
and the mandatory port compatibility gate are unchanged. The old `frida`
argument and historical receipts remain compatible; new receipts use `community`.
