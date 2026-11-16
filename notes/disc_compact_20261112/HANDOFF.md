# Disc space: archive compaction and no DUMMY.BIN (test build, 2026-11-12)

User goal (2026-11-12): the whole project on one disc that plays on real hardware. Whole-project scope: 24 ported
tracks, 5 ported stages, 7 ported characters (2 brand new), a replicated BAG1 character select, 4 minutes of ported
FMV (BAG1's 11 ending movies, 36,698 sectors), a second audio track for the opening. User rule, same day: tracks and
movies stay as lossy as their original PS1 releases, so nothing is re-encoded to save room.

This task is the first two lossless steps. In `BAG2_build/candidate` since 2026-11-12 (see Candidate below). Committed on `claude/disc-compact-20261112`
(80c0fe9) and merged into local `candidate-20261110` (a6e480f); not pushed, not published.

| | Sectors | MB (raw) | Free on 74 min (333,000) | Free on 80 min (360,000) |
|---|---|---|---|---|
| Candidate `39ef8aa2...` (37c1d40) | 298,145 | 701.2 | 34,855 | 61,855 |
| Test image `17bbea98...` | 272,204 | 640.2 | 60,796 | 87,796 |

Saved 25,941 sectors: 13,191 in `BUST2.BIN` (53,619 -> 40,428) and 12,750 at the end of the disc.

## What changed

- `tools/archive_dir.py` `compact()` (new CE code): closes the gaps between rows. Generators that grow a row write the
  new body at the end of the file and leave the old sectors behind (`put_row`, `hiro_jp`, the port builders), so the
  candidate archive carried 13,206 sectors no directory entry covers (7,573 stale copies of live rows, 817 zero, 5,633
  not classified); retail has none. The game reads the archive only through the directory (`Archive_StartRead`, a
  row's whole sector span; audited: no other `CdRead` of `BUST2.BIN` in `decomp/` or `tools/`), so it cannot reach
  them. Rows keep their order and every byte of their sector span, including the bytes after a row's size in its last
  sector, because `CdRead` reads whole sectors.
- `tools/relayout.py` `apply()`: calls it after `archive_dir.reserve` and **before `roster.install`**, because roster
  records store directory entries (row sectors) for the window rows. Prelink files keep the Studio layout; only
  `files/BUST2.BIN` is compacted. The gate's `check_relink` reproduces it.
- `tools/build.py` `write_xml(slim=True)` for patched USA builds: leaves `DUMMY.BIN` out and ends the image with 900
  dummy sectors (6 s at double speed) in place of retail's 150. `DUMMY.BIN` is 13,500 sectors of zeros; neither
  `SLUS_011.59` nor `BUST2.BIN` contains its name. I kept a guard instead of removing everything because the opening
  movie is now the last file and a drive runs past the end of a stream before it is stopped (`tools/xa_extend.py`
  measured 1.6 s for XA). 900 is a judgment, not a console measurement.
- `tools/test_archive_compact.py`: 6 unit tests (gaps, sector tails, shared offsets, short last row, overlap refusal,
  idempotence). Not added to the gate's list.
- `docs/RESEARCH.md`: the `DUMMY.BIN` line now says what was checked.

## How the test image was built

`notes/disc_compact_20261112/build_test.py`, under the shared `build` lock. It does not run the generators: it copies
the finished candidate's `prelink/`, `files/` and XML to `BAG2_build/tests/disc-compact-20261112/base`, relinks the
prelink files with this branch, and writes the image from the same disc files the candidate used.

- Baseline: this worktree's relink with compaction switched off equals the candidate's `files/` byte for byte.
- With compaction: `SLUS_011.59` identical; 524 of 527 used rows identical; the 3 that differ are the roster records
  (rows 501..503), which differ only in the sector half of their directory entries. Rows cover the file with no gap.
- Image: 31 files identical to the candidate's (hashed with subheaders, so XA and STR too), `BUST2.BIN` different,
  `DUMMY.BIN` gone. Last file `STR/BUST2_OP.STR`. Receipt: `DISC_COMPACT.json` in the test folder.
- Gate: `BAG2CE_CANDIDATE=<test folder> python tools/check_port_compatibility.py`: 496 tests OK, all 8 ports
  (`gate.log`). The first run had 3 errors, all missing inputs of this shortcut (`CAMPAIGN_ICONS.json`, git-ignored
  `tools/assets`), none from the change.

## Runtime (cold boots, own DuckStation copy, MCP port 2392, PID 45328, private card copy; shut down)

`runtime/rt.py`, real pad input, no save states. Mounted path checked: `tests/disc-compact-20261112/BAG2CE_USA.cue`.

| Run | Result |
|---|---|
| `dir`: boot to title | PASS: RAM directory rows 0..556 equal the compacted file's entries |
| `vs`: P1 Kelly (1G) v P2 Shorty (1G) | PASS: state 19, frames advance, both bound to slots 25/26, window rows hold their compacted rows' entries; screenshot shows both dancers on the ported stage |
| `camp`: ONE PLAYER, Burger Dog | PASS: state 15, bound to slot 25, window rows correct, rival id 3 |
| `opening`: boot with no input, speed 1 | PASS: the movie plays from LBA 262,334 to at least 271,176 (file ends 271,304), then title music, then the attract demo; frames advance for 154 s |

## Candidate (2026-11-12)

Merged into local `candidate-20261110` as a6e480f (on 52dd41f, the JAMMER record) and rebuilt `BAG2_build/candidate`
from the build worktree `C:/workspace/candidate-build-20261112` with `ce_build.py build --experiment community`
(`candidate_build.log`): BIN sha256 `17bbea98...`, 272,204 sectors, **byte-identical to the test image**, so the
relink shortcut and the wrapper agree. Port gate 496 tests OK, all 8 ports; OneDrive copy verified by the wrapper.
Emulation in the shared client (2346) was shut down before the build. Cold boots of the candidate itself on 2346
(`runtime/candidate/*.json`): `dir`, `vs` and `camp` ALL PASS, mounted path and 272,354-sector track checked. The
`opening` run was not repeated on the candidate (same bytes as the test image, where it passed). 2346 was left
running the candidate at speed 1.

## Limits

- Nothing ran on a console. The emulator does not model an outer-edge read or a drive running into the lead-out.
- Not run: Practice, Dance View, endings, native-id ports (Pinky, Gas-O, Heat/Strike (BAG1)), a full match, saving.
  They load rows the same way, so the directory check covers them only indirectly.
- The test image came from the relink shortcut; the wrapper build of the candidate later gave the same bytes.
- `tools/options_menus/remap_policy.h` and `tools/timing_display.py` are LF in this worktree only to match their
  receipts. Do not commit them.
- Tools that address `files/BUST2.BIN` by a fixed file offset (not through the directory) would now be wrong. None
  was found in the gate's 496 tests.

## Still to do for the single-disc goal

Budget with everything in scope added the plain way: about 354,400 sectors after this task (80 min: 5,600 free).
Next lossless steps, in order of value: place the 14 remaining songs with a track-to-location table (about 20,000
saved, or 37,000 with a full repack by length); share duplicated rows between P1/P2 and costume copies (about 6,500,
needs a loader change). The BAG2 opening's frames fit beside a second audio channel with no growth (simulated, not built).
