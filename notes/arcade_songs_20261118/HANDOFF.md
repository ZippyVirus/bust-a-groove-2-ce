# Task completion handoff: arcade songs (Dance Tengoku Mix) in BAG2CE

Task ID / batch: `notes/arcade_songs_20261118/PLAN.md` (written 2026-11-18, executed the same night)
Owner: Claude (worktree session); commits authored by ZippyVirus only (user rule 2026-11-18)
Worktree / branch: `.claude/worktrees/arcade-songs-plan-7fbbd4`, `claude/arcade-songs-20261118`
Agreed base commit: `e8dddcb` (= local and origin `candidate-20261110`; the plan named `7cfe6f8`, the branch moved on)
Owned files: see "Integration". Studio programs: Main Executable (XA length/level entries of 18 logical tracks),
Game Flow (timing HUD C re-import); both offline in `patches/ghidra/edits.json` and `decomp/timing_display/imported.json`.
Dependencies: cherry-picked `cffdc23` (branch `claude/xa-track-map-rebase-20261114`, the rebased 17-pair XA map), then
replaced its pair list; that branch and `claude/xa-track-remap-25100e` are superseded by this one.

## Result

**Delivered (steps 1-7 of the plan, the six alternates):** the arcade's six alternate songs play on their BAG2 stages
with their own arcade charts, are offered in Options > SOUND OPTION > SOUNDTRACK (25 % each, offered after the stage's
first play) and show their arcade titles in the match intro and the SOUNDTRACK list:

| Stage | Song | Logical track | Disc slot | Length / level |
|---|---|---|---|---|
| Heat | Dragon Breaker (NEO HEAT, HDD 021) | 209 | BUST2E22 ch1 | 154 s / 213 |
| Comet | BLADE (NEO COMET, 020) | 214 | BUST2_03 ch6 | 135 s / 255 |
| Kelly | Debt Girl (NEO KELLY, 022) | 210 | BUST2E19 ch0 | 146 s / 204 |
| Shorty | Cookie Cookie (NEO SHORTY, 024) | 219 | BUST2E21 ch5 | 120 s / 165 |
| Bi-O | Over Shade (NEO BIO, 019) | 202 | BUST2E22 ch2 | 154 s / 129 |
| Robo-Z | Unknown (NEO ROBOZ, 023) | 205 | BUST2E22 ch5 | 150 s / 189 |

**Built but not offered yet (step 8, the Korean twelve):** all twelve Korean songs are encoded, on the disc, mapped,
charted (the chart row holds all 18) and have length/level entries. They have no registry entry and no title, so nothing
can pick them. Two limits stop them, both measured: (1) every title no longer fits the two resident VRAM bands (1,025 of
928 words even with shared copies); the fix the plan named is a title loader that uploads only the current stage's
arcade titles (timing HUD C, about 190 bytes of slot room left after this work); (2) `Song_Table` grows to 42 entries
(eight new groups need their native entries too), 127 bytes, larger than any freed block (B holds 108). Their titles are
ready in `tools/song_title.py` `KOREAN_NAMES`.

What changed, in one line each (details in the files' headers):
- **Full XA track map** (`tools/xa_track_map.py`, `decomp/main_executable/c_build/xa_map.c`): one byte per logical track
  (224) at 8004BBC8; Xa_Play's channel and file and Xa_SeekFile's file read it (three 5-word stubs at 80056B78).
  Xa_Init's search loop (rewritten in place, same 20 words) builds the 28 file names with XaName (80010E00) in one
  template (80056BB4), which freed the 28 name strings and their pointer table: blocks A..E (BLOCKS in the tool).
- **Clip moves, zero growth:** 11 short clips (22, 28, 30, 176, 177, 181, 183, 192, 197, 199, 201) moved from song-length
  channels into silent, unrequested channels of BUST2E01/E02/E04/E05/E06; tracks whose own channel received audio
  point at a silent slot (223). 19 song-length channels free; 18 used, BUST2E21 ch7 spare.
- **XA encoder** (`tools/xa_encode.py`, new): 44.1 -> 37.8 kHz polyphase Kaiser resampler and a closed-loop 4-bit
  stereo XA encoder (all 52 filter/shift choices per sound unit); bit-exact against `tools/xa_split.decode_sector`.
  Songs encode in about 10 minutes once and are cached (`BAG2_build/generated/arcade_songs`), pinned by hash in
  `tools/audio_assets/arcade_songs.json`. SNR 28.6..35.0 dB against the resampled source.
- **Song charts** (`tools/song_charts.py`, `decomp/main_executable/c_build/song_charts.c`): Chart_Load (Game Flow
  800999A0..800999C0, rewritten at the final link) asks ChartFor (80048F50); for stages 0..11 (and slot 0 still holding
  Heat's own chart) it rolls the stage's song (`Song_Pick`, the same roll Xa_Play gets later) and, for a track with a
  chart, ChartRead (8004BCA8) reads the one-sector chart row through the stage window row into its stack frame and
  copies the 64-byte chart into ChartBuf (Song_Ram + 56).
- **Registry / picker:** groups HEAT, BI-O, ROBO-Z new; COMET, KELLY, SHORTY gain an entry; save slots 16..24.
  `Song_Table` moved to block B (78 of 108 bytes).
- **Titles:** `arcade_lettering.WHOLE` (whole arcade strips at their own rows, own CLUT mapped), `MixedLettering`
  ("Unknown" in the alternates' mixed case, U and w synthetic), identical titles share VRAM pieces, the title record is
  compact (6 bytes: u8 track, one line; the unused two-line path removed), and the title packer leaves the SOUNDTRACK
  select's band B tag and arrow texels free. Four SOUNDTRACK select functions moved into row-212 gaps (package 4,016 ->
  under 3,904 bytes).
- **Datamine (D1..D4):** `docs/ARCADE_TRACKS.md` section 7. D1 resolved at runtime in MAME (stage select screenshots in
  both cabinet regions); D3 none; D4 region = DIP `:DSW Region`; D2 not decompiled in a separate project (owed).

## Decisions taken without the user (please confirm)

1. **Two arcade songs on one stage:** each gets 25 % (`share: 0.25`); only matters for the Korean step.
2. **Unknown:** lettered in the alternates' mixed case ("Unknown"); U and w come from the fallback font (no strip has
   them). Preview: `notes/arcade_songs_20261118/runtime/shots/` intro screenshots.
3. **Pander's and Robo-Z's Korean songs** (no strip, no ROM name): the user named Pander's **맨발의 청춘** (2026-11-19);
   Robo-Z's is the wiki's other Korean title, **현명한 선택**, by elimination (not confirmed by the user or the ROM). Both are
   lettered in Hangul (`arcade_lettering.HangulLettering`: Malgun Gothic Bold fitted to the Hangul strips' syllable box,
   pitch, word space and stroke weight; compared against the lettering of two existing strips). Preview of all twelve
   Korean titles: `runtime/shots/korean_titles_preview.png`. Korean titles stay in Hangul.
4. Tags: the alternates carry tag JP (shown only where two titles of a list are equal: Robo-Z's two "Unknown" later).

## Evidence

### Vanilla USA BAG2 contribution
- Xa_Init 8003564C..800356F4 decompiled (readable C in `decomp/main_executable/readable/xa_track_map.c`, annotation
  added, Confirmed against the listing); Xa_Play/Xa_SeekFile from the cherry-picked map (2026-11-12, re-checked sites).
- Chart_Load 8009999C: prologue and chart format confirmed (annotation now Confirmed); the arcade's main charts equal the
  console's in every section word, beats and intro beats, with first beat and length a few frames apart
  (`test_song_charts.test_the_format_is_the_consoles`, 8+ stages).
- Ghidra renames: not applied (no Studio session); annotations recorded for the integration import.

### BAG2CE contribution (all NEW CE)
- Test build `BAG2_build/tests/arcade-1` (worktree, `ce_build.py build --experiment community`, BAG2CE_MAIN = worktree,
  CRLF mirror applied for the receipts): BIN sha256 `7435102df5a32d051ddfcc92abd1fecae40301da020f110e2905f89f5b592c38`,
  319,603 sectors (candidate 319,602: +1, the chart row). SLUS md5 `CD8A7C17332B52EF5755DFED00C2F45E`. Port gate
  **910 tests OK**; BAG1 compatibility checks passed for all 12 ports.
- Audio: `tools/xa_audio_hashes.py compare candidate arcade-1`: all 143 previously audible logical tracks hash the same;
  newly audible only the 18 arcade tracks.
- New tests in the gate: `test_xa_track_map` (map/stubs/loop bytes; Unicorn: Xa_Play channel+file for all 224 tracks,
  Xa_SeekFile for all 224, Xa_Init's 28 searches in order; freed-block reference scan; clip payloads, cleared sources,
  unchanged channels, no growth, ce_build file list), `test_song_charts` (charts = u19 bytes, sums, 0xFFFF end, stop
  rule; Chart_Load patch and chart row in the image; ChartFor on the R3000 model for Fever, every native pick, added
  stage on slot 0, every chart track, Heat), `test_xa_encode` (bit-exact round trip, framing, resampler, SNR, pins).
- Changed expectations (each because this feature changes the behaviour): `test_soundtrack_songs` (arcade entries 25 %
  after first play; groups; arcade entry pinned to 0 in two-version tests; all-zero Kelly is 1/3),
  `test_xa_extend` (cleared bases), `test_song_title` (compact record; the two-line case removed).

### Runtime (own DuckStation `C:/workspace/ds_arcade_songs_20261118`, MCP 2491, PID 65792; private card
`memcards/arcade_private.mcd` copied from `BAG2_build/memorycards/BAG2CE.mcd` (sha256 7322A7FB...A586, never mounted);
cold boots, real pad input, Debug Stage Select, both sides CPU 80; weights poked into Song_Ram on the select)
Driver `runtime/arcade_rt.py` (results `runtime/arcade_rt.json`, screenshots `runtime/shots/`), title bursts
`runtime/title_rt.py`. Image `BAG2_build/tests/arcade-1` (BIN 7435102d...).

| Case | XA track | Chart taken (g_ChartSections, first beat, beats) | Played to | Intro title |
|---|---|---|---|---|
| NEO HEAT forced | 209 | ChartBuf+8 (80061DE0), 9, 352 = arcade | beat 353, match ended | Dragon Breaker |
| NEO COMET forced | 214 | ChartBuf+8, 111, 280 = arcade | beat 281, ended | BLADE |
| NEO SHORTY forced | 219 | ChartBuf+8, 9, 260 = arcade | beat 252 at the last 5 s sample, ended | Cookie Cookie |
| NEO KELLY forced | 210 | ChartBuf+8, 9, 288 = arcade | beat 289, ended | Debt Girl |
| NEO BIO forced | 202 | ChartBuf+8, 7, 336 = arcade | beat 337, ended | Over Shade |
| NEO ROBOZ forced | 205 | ChartBuf+8, 403, 336 = arcade | beat 333 at the last sample, ended | Unknown |
| Heat native forced | 0 | 801E5248 (stage overlay), 28, 280 | beat 281, ended | THE HEAT IS ON |
| Comet US forced | 2 | 801E4350, 222, 320 | beat 321, ended | (shot missed the fade) |
| Bi-O native forced | 9 | 801E2518, 506, 272 | beat 273, ended | ZOMBIE HOPPER |
| Robo-Z native forced | 11 | 801E61BC, 1009, 308 | beat 309, ended | (shot missed the fade) |

Every arcade case plays its logical track through the map (the drive reads the physical file; audio hashes above) with
the arcade's own chart; every native case keeps the stage's own chart. "Ended" = the flow phase left Match_Update (1)
after the song stopped (XA idle or the select music 15). Beat timing against the audio was not measured beyond the chart
reaching its last beats as the song ends; the stage camera and events ran (screenshots) but were not logged per section.

**Not tested:** one-player campaign, VS, Practice, Dance View and Retry with an arcade song; Fever during an arcade song;
`after_first_play` on a fresh save vs after one play (covered on the R3000 model only); the SOUNDTRACK select with the new
groups (lit entries, list scroll, Square preview of an arcade song, weight save/reload); listening (levels are measured,
not judged by ear); real hardware. The Korean twelve are not offered, so not playable.

### MAME (datamine, read-only)
Bundled MAME 0.274, private cfg/nvram/CHD diff copies in the session scratchpad (service DIP off, region by script);
driver `research/mame_drive.lua`; evidence `runtime/d1_english`, `runtime/d1_korean`. The original MAME folder was not
written.

### Pitfalls met
- Block F of the rebased map (8004F518, ".ws_poly tail") is widescreen code now; its guard passed only because widescreen
  installs later. The final link's chart install caught it. Check later installers, not only the bytes before yours.
- The timing HUD C embeds `song_title_data.h`: any title change needs its Studio import (here offline) and must fit the
  slots (16,136 / 16,348 bytes after compacting the record).
- `edits.json` must stay CRLF; `widescreen.write_offline` writes LF (convert back).
- MAME bam2 boots into TEST MODE with the shipped cfg (DSW mask 2 value 0); start is P1 Start/Jammar, not SYSTEM start.
- Python 3.14 + PowerShell: Set-Content -Encoding utf8 adds a BOM (commit messages, ini files).

## Integration

Not merged, not pushed, `BAG2_build/candidate` untouched. Before merging into `candidate-20261110`: live Studio import of
the Main Executable length/level edits (`tools/arcade_songs_studio.py --apply`) and of the timing HUD C
(`tools/timing_display.py --apply`) under the Studio lock, export, candidate rebuild, cold boot. Allocations taken: the XA
name strings' blocks A..E (BLOCKS in `tools/xa_track_map.py`), Song_Ram + 56..119 (ChartBuf), row-212 gaps b/c/e/f
(four select functions), one BUST2.BIN file-directory row (the chart row, appended at the final link).
