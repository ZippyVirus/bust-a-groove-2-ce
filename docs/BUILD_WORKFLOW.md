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

## Disc size limit (real hardware, user rules 2026-11-27)

CE must burn and run on real consoles, including early PS2s (SCPH-10000..39004) in PS1 mode.
**80-minute CD-Rs are the primary burn target** (the most available media). `tools/disc_layout.py`
lays out the USA image and enforces these rules; the build fails when they break. Record:
`notes/disc_71min_20261127/HANDOFF.md`.

- **Game data ends by 71:00** (image sector 319,350, `DATA_LIMIT_SECTORS`). Check the
  headroom in `BAG2_build/candidate/DISC_LAYOUT.json` (`data_headroom_sectors`) before adding a
  port, song, movie or anything else that grows the disc. 2026-11-27 after the XA regroup and the
  BUST2.BIN compression: data ends at 268,437 (59:41), headroom 50,913 sectors (about 11 minutes). Why 71:00 on an 80-minute disc: early PS2 drives seek with a table for
  standard density and overshoot on 80-minute media by up to about 80/71 (estimate), so a seek aimed
  at 71:00 lands near 80:00. Data past 71:00 can overshoot off the burned area.
- **Burned padding after the last file is mandatory.** `BAG2CE_USA_80MIN.bin` (burn this one to
  80-minute CD-Rs) is padded to 79:30 (`END_80_SECTORS`, never less than 27,000 sectors, psx80mp's
  6 minutes). `BAG2CE_USA.bin` (emulators, 74-minute CD-Rs) ends with retail's 13,500. A seek that
  lands past the burned area hangs the drive. Never shrink or drop the padding, never put files
  after it, and never raise `DATA_LIMIT_SECTORS` to make room.
- **Seek-sensitive data stays inward.** Physical order: SYSTEM.CNF, SLUS, BUST2.BIN, the opening
  movie, then the XA files normal play reads (every soundtrack song and retail tracks 0..31 through
  the CE track map: BUST2_01..04, E01, E02, E06, E19, E21, E22; `disc_layout.play_files()`), then the
  ending-only XA files. Normal play ends at sector 228,536 (50:49). New streamed content goes into
  the play group automatically when it is registered as a soundtrack song; anything else that normal
  play reads must be added to `xa_regroup.play_tracks()`. Disc files are found by name
  (`CdSearchFile` into the position table), so never hard-code a sector number.
- **XA regroup (`tools/xa_regroup.py`, every build).** Every reachable XA channel is repacked by
  length into as few files as possible (play group first), identical channels are stored once,
  unused file names share one extent, and `xa_track_map.final_table()` links the composed map.
  Even file indexes are written as XA file 1, odd ones as file 9, and the CE `XaMap_Channel` stub
  sets the CdlSetfilter file number by the same parity, so a track's read-ahead never plays the next
  file. The regroup verifies every track's audio before/after; also check a burn image with
  `python tools/xa_audio_hashes.py compare OLD.bin NEW.bin`. Lossless: no audio is re-encoded.
  Port tools still lay songs into the 28 input files (`tools/xa_extend.py`); the regroup runs after.
- **BUST2.BIN compression (disc copies only, every build).** `tools/archive_dir.py package_disc` writes
  `BAG2_build/candidate/disc/BUST2.BIN` (rows LZB-compressed when that saves a sector; format
  `decomp/main_executable/c_build/lzb.h`, encoder `tools/lzb.py`) and `disc/SLUS_011.59` (its baked
  RAM directory, roster record entries remapped). `files/` stays uncompressed: tools, tests and Studio
  read it as before; the image uses `disc/`. The PS1 decodes a row in place in its own read buffer
  (`archive_dir.c` Archive_PollRead, hand-written MIPS: keep `stage_speed.load_delay_hazards` clean,
  unicorn tests cannot see load delays) and reads the same sector span as before. The RAM directory is
  baked into the executable (Archive_OpenToc only finds BUST2.BIN). Gate: `tools/test_archive_lzb.py`
  (every row through the real loader code). New reads of BUST2.BIN must go through Archive_StartRead +
  Archive_PollRead/Archive_LoadEntry; a disc-side tool reading `disc/BUST2.BIN` uses
  `archive_dir.row_bytes()` or `archive_dir.expanded()`.
- **Identical files share one extent** (the regroup's unused XA names); duplicates must be the
  last files on the disc (`disc_layout.finish` checks).
- **When content does not fit**, free space losslessly first (no re-encoding, user rule
  2026-11-12) or ask the user; do not trim the padding. A second disc is not an option (user,
  2026-11-27). Built: the XA regroup (36,808 sectors) and BUST2.BIN compression (14,276 sectors).
  Left: a stronger codec (zlib bound about 19,000 vs LZB's 14,276; the decoder must stay in the 404
  bytes of `.open` or find other resident room), duplicate BUST2.BIN sub-rows (about 7,900, loader
  change). Re-measure the planned scope against the headroom before porting.
- **Check images meant for burning** with `python tools/disc_audit.py IMAGE.bin`: sync, MSF,
  subheaders, EDC/ECC on every sector (exit 1 on any error). DuckStation ignores EDC/ECC and
  does not model seeks, so an emulator pass does not prove a burn works.
- **Burning advice for testers:** `BAG2CE_USA_80MIN.cue` on 80-minute CD-Rs (quality brands:
  Verbatim AZO, Taiyo Yuden/CMC Pro TY; avoid unbranded, black or coloured discs);
  `BAG2CE_USA.cue` on 74-minute CD-Rs. Disc-at-once from the cue, about 8x-16x, verify after
  burning. PS2 browser PS1 options: Disc Speed and Texture Mapping both Standard. POPStarter
  (USB/HDD .VCD) emulates the PS1 in software and does not test the disc layout.

## Developer credit (user request, 2026-11-28)

Every USA CE build credits **ZippyVirus** as the developer (`tools/ce_credits.py`). A PS1 disc has
no cryptographic code signing (the console checks only the license sectors and SYSTEM.CNF), so this
is attribution in the places a disc or executable inspector looks:

- **ISO 9660 primary volume descriptor:** publisher `ZIPPYVIRUS`, data preparer
  `BAG2CE DEVELOPED BY ZIPPYVIRUS`, volume set `BUST A GROOVE 2 COMMUNITY EDITION BY ZIPPYVIRUS`,
  copyright file `CREDITS.TXT;1`. System and application stay retail's `PLAYSTATION`; the volume
  identifier stays blank like retail's.
- **`CREDITS.TXT`** in the disc root: one plain-text sector, physically after the opening movie and
  before the XA files (duplicate XA extents must stay last).
- **SLUS_011.59 header:** an ASCII credit at file offset 0x100, inside the PS-X EXE header pad
  (0x84..0x7FF, zero in retail and every CE executable). The BIOS never loads the header pad into RAM,
  so no code or allocation changes. `sign_executable()` refuses to write if anything else ever uses
  the pad. It runs before the relink, so `prelink/`, `files/` and `disc/` all carry it.

The build reads all three back from the image (`CREDITS.json`, `credits` in `BUILD.json`) and fails
if one is missing. Check any image with `python tools/ce_credits.py IMAGE.bin`.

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
