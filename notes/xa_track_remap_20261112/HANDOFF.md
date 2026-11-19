# XA track-to-location map (Task A, 2026-11-12)

Branch `claude/xa-track-remap-25100e` (from `candidate-20261110` dcc840b). Not pushed, not published, `BAG2_build/candidate`
untouched. Test image: `BAG2_build/tests/xa_track_remap/BAG2CE_USA.cue` (BIN md5 `5e0450b9832d398bef3cd75b6820f5ed`,
277,004 sectors; the candidate is 272,204).

## Result in one table

| | sectors |
|---|---|
| Test image vs candidate | **+4,800** (BUST2E19 grown 394 -> 994 rows to hold the three moved clips) |
| Song-length slots that now cost nothing | **6**: BUST2_03 ch 6, BUST2_04 ch 4, BUST2_04 ch 6 (vacated by the clips) and BUST2E22 ch 2, 4, 6 |
| A 2907-sector song (Shorty-length, 155 s) in a new file | BUST2E24 +22,496 for up to 7 songs (**3,214 per song**); BUST2E21 +21,968 for 5; BUST2E23 +22,496 for 5; BUST2E20 +22,648 for 5 (4,394-4,530 per song) |
| Further 8 songs after the free 6 | 7 in BUST2E24 + 1 in BUST2E21 = 22,496 + 21,968 = **44,464** (4 more slots then free in BUST2E21) |
| The 14 remaining songs (6 free + 8 new) plus the clips' 4,800 | **49,264** |
| Same 14 songs under the old rule (`eligible()`: channels 0/1/3/6 only, nothing free) | **111,056** (five extensions: 21,968 + 22,496 + 22,496 + 22,648 + 21,448) |

Cost depends on song length: `python tools/xa_extend.py slots N` prints it for an N-sector song (2000 sectors: BUST2E24
+15,152, 2,165 per song). One lever not built: BUST2E24 channel 0 holds an unrequested 14 s clip (track 216; no ending
list in the 18 read asks for it). Moving it into BUST2E21 (329 -> 432 rows, about +824 sectors) would make all 8 channels of
BUST2E24 free, so the 14 songs would cost 6 free + 8 in one extension = about 22,496 + 824 + 4,800 = **28,100**. The 74-min
CD-R is 333,000 sectors; 277,004 + 44,464 = 321,468 before the endings' 36,698 and the select screen.

Songs placed so far use track numbers equal to their slot (Shorty 200/203). A new song takes a free logical number from
`python tools/xa_extend.py logical` (32 free now) and any slot from `slots`; the pair goes into the map automatically.
**The map holds 17 remapped tracks** (3 clips + 14 songs exactly); more would need more RAM (below).

## What the game does (Task A step 1, decompiled)

`decomp/main_executable/readable/xa_track_map.c` (every line checked against the candidate's bytes) and the new
annotations in `decomp/main_executable/annotations.json`. Xa_Play 80035760: refuses when track >= 224 or a track plays;
CdlMute; CdlSetfilter {file 1, channel = track & 7}; CdlSetmode 0xC8; retries CdlReadS at `g_XaFilePos[track >> 3]`
(80038988, 28 CdlLOC words, filled at boot by CdSearchFile of the 28 file names); CdlDemute; records the **logical**
track. Xa_Update stops a track by `g_XaLength[track]` (80048CB0, seconds), Xa_ApplyTrackVolume uses `g_XaVolume`
(80048E70). Xa_SeekFile 80035930 (select screens' CdlSeekL) also uses `track >> 3`. The ending list's +4/+8 soundtrack move
rewrites the logical track before Xa_Play, so it composes with the map.

## What was built

- `tools/xa_track_map.py` (NEW): pair list + lookup + two hooks (`800357D0`, `80035810`), clip moves, cleared BUST2_03/04.
- `tools/xa_extend.py`: placements may carry a logical `track`; `eligible_physical()` (silent channel whose own number is
  never requested by any of the 18 ending lists, never a soundtrack-move target, never owned by the themes generator; unlike
  `eligible()` this allows channels 2/4/5/7); `slots()`, `free_logical()`, CLI `slots` / `logical`; `BAG2_XA_GENERATED`
  redirects generated XA files (a test build keeps its own copies). `eligible()` and its tests are unchanged.
- `tools/relayout.py`: calls `xa_track_map.install`. `tools/ce_build.py`: replaces BUST2_03/04 with the cleared files and
  BUST2E19/E22 with the port_songs output.
- Gate: `tools/test_xa_track_map.py` added to `check_port_compatibility.py` (executes the hooked Xa_Play in Unicorn for all
  224 tracks, scans the exe and every overlay for readers of the two RAM blocks, checks clip audio, destination eligibility,
  capacity). No invariant weakened.
- `tools/xa_audio_hashes.py`: per-logical-track audio hash straight from a disc image.
- Moves: track 22 (BAG1 Fever theme for ported stages, 676 sectors) BUST2_03 ch6 -> BUST2E19 ch2; track 28 (BAG2 Fever Time,
  833) BUST2_04 ch4 -> E19 ch3; track 30 (announcer clip, 143) BUST2_04 ch6 -> E19 ch6. All three are played by the game
  (static scan of every XA request, `build_frida_xa.py`; 22 is the ported stages' Fever, 28 native Fever, 30 the announcer).
  E19 grew to 994 rows = rows_for(833 sectors) (duration 45 s + 150 guard rows).

## RAM (step 2): where it went, what is left

Nothing was free. The freed RAM of the archive slot is exactly full (roster code ends at the limit, 0 bytes), the new data
area has 16 bytes, `relayout.SHIFT` stays frozen. Used instead, both verified unreferenced in the exe and all 145 overlays:
- **80056B88..80056BE8 (96 B)**: the retail XA length/level tables (the CE tables at 80048CB0/80048E70 replaced them). Holds
  XaMap_Lookup (44 B) + two stubs (40 B); 12 B left.
- **8004F518..8004F53C (36 B)**: unused tail of widescreen's `.ws_poly` slot. The pair list (17 pairs).
Left after this: 12 B at 80056BDC; nothing else contiguous (vacated-slot scan: widescreen takes 1,040 of the 1,463 free
bytes; added_stages/controller remap the rest). A bigger map needs a real RAM decision (e.g. shrink roster code).
Not hooked: Xa_SeekFile (no room for a third stub). It only primes the drive; a moved track primes its logical file and
Xa_Play's ReadS then seeks to the right one.

## Evidence

Build: `ce_build.py build --experiment community --out BAG2_build/tests/xa_track_remap`, gate **506 tests OK** (the same
count the candidate runs plus the new test file). Edits made after that gate are additive: `slots()` / `free_logical()` and
one more test; run afterwards against the image, 49 tests OK (`test_xa_track_map test_xa_extend test_ending_themes
test_port_registry`).

Audio (`python tools/xa_audio_hashes.py compare candidate.bin test.bin`): all 186 audible tracks hash the same before and
after (sha256 of each sector's 2304 audio bytes); the moved clips match source-to-destination (22 `b1c175c1a9fd...`, 28
`2b8d2be06d04...`, 30 `2ac05f922916...`); Shorty 200/203 and the credits 31 unchanged. The only differences are logical 178,
179, 182 (BUST2E19 ch 2, 3, 6), silent before and never requested: they now hold the clips.

Cold boots, own DuckStation (PID 44456, port 2348, private card copy `xa_remap_card.mcd`, portable runtime in the session
scratchpad; never port 2346; stopped afterwards), no save states: `notes/xa_track_remap_20261112/runtime_xa.py`. Booted the
test image, waited at the title (frame 1499), then at an Xa_Update breakpoint stopped the current track and called
`Xa_Play(track)` for tracks 22, 28, 30 (moved clips), 200 and 203 (Shorty (1G) US/JP, BUST2E22 ch 0/3), 3 and 12 (native
songs) and 40 (an ending clip). In every case the drive's LBA was inside the extent of the **physical** file from the disc
directory (22/28/30 in BUST2E19.XA, LBA 225,977-226,072 of 225,399..233,351) and `g_XaTrack` held the logical number.
Also executed in Unicorn for all 224 tracks (channel, file position, logical record) as part of the gate.

**Not run:** a played match with Fever Time, the announcer clip in a real match start, a Shorty (1G) campaign/VS match, and an
ending with its music end to end (no controller-driven playthrough). Those paths go through the same Xa_Play and are covered
only by the forced calls and the Unicorn run above, not as played. Hearing the audio was not possible (LBA, filter channel
byte and hashes only; the channel byte after track 40 read 0 as expected). Drive timing on real hardware is unverified;
the clips' files keep the 150-row guard that tools/xa_extend.py already requires.

## Pitfalls found

- **Pinky builds from the main checkout.** `tools/pinky_env.py` puts the *primary checkout's* `tools/` first on `sys.path`
  for worktrees under `.claude/worktrees`. The primary checkout is at 6b29ef1 (no lamp-bonus bridge), so a worktree build
  silently produced a Pinky stage without it and the gate failed 7 tests (Pinky bonus x2, Kelly/Shorty stage package,
  presentation x2, ...). Build with `BAG2CE_MAIN=C:/workspace/candidate-build-20261112` (same commit) and it passes.
- `BAG2_build/generated` is shared by every worktree: other sessions' builds rewrite `frida_model` and the ending outputs
  while you read them (one transient test failure). `ce_build` takes the `ghidra`/`build` locks only while it runs.
- `python -I` hides the user site-packages (numpy, unicorn): run tools without it.
- `tools/options_menus/remap_policy.h` and `tools/timing_display.py` must be LF before a build (done, uncommitted).
- Python in a Bash heredoc ate backslashes again; write helper scripts to files.
- The DuckStation plugin tools in a Claude session always use the shared endpoint; use `tools/duckstation_http.py`
  `NativeMCP(url=...)` for a private port.
- Leftovers: branch `claude/frosty-rubin-620c68` had no commits and no worktree (at main 6b29ef1); deleted. A second branch
  `claude/xa-track-map-20261112` with a clean worktree (`vibrant-turing-c2774d`, at dcc840b, no work) belongs to another
  session; left alone.
