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
with their own arcade charts, are offered in Options > SOUND OPTION > SOUNDTRACK (default weight 25, the originals 100; offered after the stage's
first play) and show their arcade titles in the match intro and the SOUNDTRACK list:

| Stage | Song | Logical track | Disc slot | Length / level |
|---|---|---|---|---|
| Heat | Dragon Breaker (NEO HEAT, HDD 021) | 209 | BUST2E22 ch1 | 154 s / 213 |
| Comet | BLADE (NEO COMET, 020) | 214 | BUST2_03 ch6 | 135 s / 255 |
| Kelly | Debt Girl (NEO KELLY, 022) | 210 | BUST2E19 ch0 | 146 s / 204 |
| Shorty | Cookie Cookie (NEO SHORTY, 024) | 219 | BUST2E21 ch5 | 120 s / 165 |
| Bi-O | Over Shade (NEO BIO, 019) | 202 | BUST2E22 ch2 | 154 s / 129 |
| Robo-Z | Unknown (NEO ROBOZ, 023) | 205 | BUST2E22 ch5 | 150 s / 189 |

**Step 8, the Korean twelve (2026-11-19): delivered.** Each stage's Korean song is in its SOUNDTRACK group (weight 25, after
the stage's first play; five new groups STRIKE, TSUTOMU, PANDER, HIRO, CAPOEIRA, save slots 25..41), plays with its arcade
chart and shows its title:

| Stage | Korean song | Track | Stage | Korean song | Track |
|---|---|---|---|---|---|
| Heat | 많이많이 | 218 | Pander | 맨발의 청춘 (lettered) | 211 |
| Strike | 우리는 | 178 | Kitty-N | 이브의 경고 | 194 |
| Comet | DOC와 춤을 | 207 | Hiro | LOVE IS | 180 |
| Tsutomu | 여름 이야기 | 215 | Bi-O | We Are The Future | 204 |
| Kelly | 그래 | 196 | Capoeira | 행복 | 212 |
| Shorty | 3!4! | 213 | Robo-Z | 현명한 선택 (lettered) | 217 |

How the two blockers were solved:
- **Titles: the stage slot.** All titles no longer fit the two resident bands (1,025 of 912 usable words), but every
  stage has exactly one Korean song. The bands keep one 26-word slot (band B x 192); `CE_SongTitle_Load` (timing HUD C)
  uploads the loaded stage's Korean title into it from HUD pack child 14 (an 8-byte head per stage id 0..31, then an image
  per stage id every 1,024 bytes) and writes that title's record into `song_titles[]`'s last entry, which the intro's
  unchanged scan finds. The stage is the Debug Stage Select marker (as `CE_SelectedStage` reads it) or `g_StageId`
  (1P route, VS and Practice set it before the call); hidden characters' stage ids 12..17 map to the stages they play on
  (retail table 80052E14). A wrong stage only leaves the title out (the record names its own track). The SOUNDTRACK
  select shows the Korean titles from its own VRAM (x 549..752, rows 496..511, right of the controller hint; free on
  that screen), uploaded by the preloader with the rest of its art. Fitting it: the six alternates and every other title
  now pack with an exhaustive search when first fit fails (bands 99 % full); the timing HUD's upload became one loop;
  the select package's song record shrank from 10 to 6 bytes (beat timing via a small table) and one function moved
  into a new row-212 gap h (800F5DC0, the tail of Capoeira (1G)'s preview slot).
- **Song_Table: block B grows to 192 bytes.** After the six E19..E24 name strings, block B continues into the rest of the
  retail dead range they were put in (hamm_studio CAVES 8001F720+192: three retail functions). Checked on the build: no
  pointer, lui pair, j/jal or branch anywhere reaches 8001F720..8001F7DF, and the tail still holds the retail bytes (the
  install guards both). `Song_Table` is 129 of 192 bytes.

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

1. **Default weights (user decision 2026-11-19):** every arcade song starts at weight 25 (`default: 25`, the bar at
   25 %), every original US/JP song at 100. The planner's `share: 0.25` (25 % of the draws each, weights 50..100) is
   gone. Draw chance = weight / group sum, e.g. Strike's KR 25/125 = 20 %, Heat's JP or KR 25/150, Comet's arcade
   songs 25/250 each.
2. **Unknown:** lettered in the alternates' mixed case ("Unknown"); U and w come from the fallback font (no strip has
   them). Preview: `notes/arcade_songs_20261118/runtime/shots/` intro screenshots.
3. **Pander's and Robo-Z's Korean songs** (no strip, no ROM name): the user named Pander's **맨발의 청춘** (2026-11-19);
   Robo-Z's is the wiki's other Korean title, **현명한 선택** (by elimination; confirmed by the user 2026-11-19). Both are
   lettered in Hangul (`arcade_lettering.HangulLettering`: Malgun Gothic Bold fitted to the Hangul strips' syllable box,
   pitch, word space and stroke weight; compared against the lettering of two existing strips). Preview of all twelve
   Korean titles: `runtime/shots/korean_titles_preview.png`. Korean titles stay in Hangul.
4. Tags: the alternates carry tag JP, the Korean songs KR (shown only where two titles of a list are equal; none are).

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
  after first play; groups; arcade entries pinned to 0 in two-version tests; all-zero Kelly is 1/4; 0..11 are groups),
  `test_xa_extend` (cleared bases), `test_song_title` (compact record; the two-line case removed; HUD pack child 14).
- Step 8 tests: `test_song_title` (now in the port gate) `KoreanTitles`, `test_stage_slot_upload` (every stage id 0..31,
  hidden characters' aliases, the marker incl. 13 -> 0, non-native ids), `test_slot_title_draws_only_its_own_track`.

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

#### Step 8, the Korean songs (2026-11-19; image `BAG2_build/tests/arcade-2`, BIN F5C51971..., same DuckStation, PID 15864)
Driver `runtime/kr_rt.py` (results `runtime/kr_rt.json`, log `kr_rt.log`); contact sheets
`runtime/shots/korean_intro_titles.png`, `regression_titles.png`, select screens `runtime/shots/select_*.png`.

| Case | XA track | Chart (first beat, beats) | Slot record (track, width) | Intro title |
|---|---|---|---|---|
| Heat (played to the end) | 218 | 8, 288; beat 289 | 218, 55 | 많이많이 |
| Strike | 178 | 7, 264 | 178, 42 | 우리는 |
| Comet | 207 | 116, 320 | 207, 76 | DOC와 춤을 |
| Tsutomu | 215 | 9, 288 | 215, 79 | 여름 이야기 |
| Kelly | 196 | 109, 264 | 196, 32 | 그래 |
| Shorty | 213 | 126, 264 | 213, 43 | 3!4! |
| Pander (played to the end, 164 BPM) | 211 | 96, 384; beat 385 | 211, 78 | 맨발의 청춘 |
| Kitty-N | 194 | 61, 288 | 194, 78 | 이브의 경고 |
| Hiro | 180 | 8, 288 | 180, 44 | LOVE IS |
| Bi-O | 204 | 8, 308 | 204, 102 | We Are The Future |
| Capoeira | 212 | 118, 296 | 212, 33 | 행복 |
| Robo-Z | 217 | 35, 300 | 217, 77 | 현명한 선택 |
| 1P campaign, first match (marker 0, g_StageId 1) | 178 | 7, 264 | 178, 42 | 우리는 |
| Practice, Hiro on Hiro's stage (Practice sets marker 0x88) | 180 | 8, 288 | 180, 44 | LOVE IS |

Every chart is ChartBuf+8 (80061DE0) with the arcade's own first beat and beat count. SOUNDTRACK select: the lists of
Bi-O, Robo-Z, Hiro, Comet (four entries: scrolls) and Kitty-N show their Korean title from the select-only VRAM, and
Triangle PLAY on the Korean entry plays it (204, 217, 180, 207, 194); after browsing every cell the uploaded block reads
back from VRAM unchanged (texel mask equal). Regression on arcade-2 (resident titles re-packed): Dragon Breaker, Debt
Girl, THE HEAT IS ON (Heat's stage with its Korean title in the slot) and ACID-LINE draw as before. Gate on arcade-2:
910 tests OK, 12 ports; the arcade test modules (81 tests, `test_song_title` included) OK on the image. Final build
`BAG2_build/tests/arcade-3` (after adding `test_song_title` to the port gate): gate **929 tests OK**, 12 ports, BIN
byte-identical to arcade-2 (sha256 `f5c519716f82f3f0041939365cd2ad6b08c0d87d912dc1d6d2fc7192f7b06ed4`, 319,622 sectors;
SLUS md5 `E12DC4401C14CFC2D23B2F2B26AD0E28`). Persistent card unchanged (7322A7FB...A586).

**Not tested:** VS mode and Dance View with an arcade song (VS sets g_StageId like the campaign; the slot code is the
same path); Retry; Fever during an arcade song; `after_first_play` on a fresh save vs after one play (R3000 model only);
SOUNDTRACK weight save/reload with the new slots (the save tail has room for 51 slots; 42 used); Pander's SOUNDTRACK list
(Pander's cell is locked on the test card); listening (levels measured, not judged by ear); real hardware.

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
- Generated C headers must stay ASCII (song names escaped): the console is cp932 and Path.write_text/read_text default
  to it.
- The SOUNDTRACK list's buttons: Triangle PLAY, Square STOP, Circle closes (Triangle on the grid leaves the screen).
- Timing HUD slots and the select package are nearly full again (timing about 200 B, package 3,856 / 3,904 B; title
  bands 99 %): the next title or select feature needs space work first.

## Integration

Not merged, not pushed, `BAG2_build/candidate` untouched. Before merging into `candidate-20261110`: live Studio import of
the Main Executable length/level edits (`tools/arcade_songs_studio.py --apply`) and of the timing HUD C
(`tools/timing_display.py --apply`) and of the SOUNDTRACK preloader (`tools/select_soundtrack.py --apply`) under the
Studio lock, export, candidate rebuild, cold boot. Allocations taken: the XA name strings' blocks A..E (BLOCKS in
`tools/xa_track_map.py`; B now 8001F720..8001F7DF), Song_Ram + 56..119 (ChartBuf), row-212 gaps b/c/e/f and the new gap h
800F5DC0..800F5DFF (five select functions), title band B x 192..217 (the stage slot), select-screen VRAM x 549..752 rows
496..511 (Korean titles, SOUNDTRACK screen only), HUD pack child 14, one BUST2.BIN file-directory row (the chart row).

### Merge with candidate-20261110 1b448ef (2026-11-19)

User request 2026-11-19: arcade songs default to weight 25, the original US/JP songs 100 (commit 16fe774), then merge
and build the candidate. Merged the SOUNDTRACK follow-ups (Square plays and stops, confirm-sound start delay, no bar
shake, new card tint, measured tempos). Resolution:
- `select_soundtrack.c`: the follow-ups kept; gap placement re-balanced (package 3,880 / 3,904 B): `weight`, `set_ui` in
  gap e, `strip_w` in h, `offered` in d, `sfx` in b, `list_of` in the new gap **i** 800D90A0..800D90FF (the padding
  between the Heat portrait TIM, 0x90A0 bytes from 800D0000, and the 1st Groove texels at 800D9100; select_variants
  attach() refuses overlaps).
- `select_soundtrack.data_header`: a group's other owners share its song rows (identical bytes; 19 rows, 114 B).
- `soundtrack_preload.c` `Soundtrack_Hint`: two passes (Square, then PLAY or STOP) instead of three with a skip, the
  same pieces drawn; 8 B for the Korean block upload.
- `soundtrack_songs.json`: the candidate's 16 runtime tempos kept; the other 26 entries' tempos READ statically from the
  same Chart_Load headers (the stage overlay chart g_ChartTable points into; Pander from its stage rows 238..240; the
  arcade charts via ChartFor). The static read reproduces all 16 runtime values exactly, and the arcade first
  beats / beat counts equal kr_rt.json's runtime reads. `test_sound_soundtrack` tempo bound 160 -> 170 BPM (Pander's
  chart 160.5, its Korean song 164.2).
- `edits.json`: every candidate change was inside CE Select Assets and Hooks; reset to this branch's side and
  re-imported offline from the merged sources (`select_soundtrack.py --offline`).
Build `BAG2_build/tests/arcade-4`: BIN sha256 f710b3e2d7af..., 319,622 sectors (unchanged), gate 930 OK; the image
tests (song charts, XA map, soundtrack, titles) 77 OK against it. Runtime (cold boot, private card) `runtime/merge_rt.py`
-> `merge_rt.json`: SOUNDTRACK bars of Heat, Comet, Robo-Z, Hiro read 100 for originals and 25 for every arcade entry;
Square plays the Korean entry (218, 207, 217, 180) with the STOP hint, Square again returns to 13 with PLAY, Triangle
closes the list; save tail untouched; Korean VRAM block intact after browsing every cell. `kr_roboz`: track 217, arcade
chart (35, 300), slot title.

### Follow-ups 2026-11-19 (user): intro title height, Pander in SOUNDTRACK, card colour

- **Dragon Breaker sat too low in its intro box.** The box was already a fixed 23 rows (18..40); the arcade's
  mixed-case strips letter their capitals on piece rows 4..14, one row below every resident title (3..13). Fix:
  `song_title.intro_dy` adds -1 to the intro record's dy of a title lettered at the resident capital height but lower
  (Dragon Breaker, BLADE, Debt Girl, Cookie Cookie, Over Shade, Unknown); texels unchanged. Only the intro reads dy, so
  the SOUNDTRACK list is unchanged (user: the list must look as in earlier builds; a first attempt moved texels and
  changed the list, reverted). Header: six records' dy; timing HUD re-imported offline. Test
  `test_every_title_has_the_same_box_and_sits_inside_it`.
- **Pander in SOUNDTRACK.** `select_grid.c` dropped Pander (bit 6) and hid his tile for every CE marker >= 4, so
  SOUNDTRACK (marker 5) inherited the pool editor's boss rule. Now only the pool editor (4) drops him; SOUNDTRACK shows
  exactly the main select's unlocks (runtime: main 1P mask 0x7FFFFF vs SOUNDTRACK 0x7FFFBF before, same card).
  C re-imported offline (`notes/arcade_songs_20261118/c_import_offline.py`, the CompileC equivalent: guarded plan,
  edits.json, applied.json; 18 regions because the helper placement re-packs), then `select_soundtrack.py --offline`.
  `test_rival_pool.test_normal_and_pool_share_unlocked_roster` covers marker 5.
- **Card colour** back to the deep violet (0x2C/0x15/0x38), user request.
- Note for runtime screenshots: the shot shows 224 lines (NTSC overscan crop), lines 8..231.
- Pre-existing, not from this branch: `test_ce_c_functions.test_real_mips_symbols_and_budget` expects 20 translation
  units, finds 21 (same at e8dddcb/1b448ef sources); not in the gate.
Build `BAG2_build/tests/arcade-6`: BIN sha256 40f4d129b9a1..., gate 931 OK; image tests 107 OK against it.

### Follow-ups 2026-11-19 (user), round 3: stage-clear default, SOUNDTRACK on the stage select

- **Arcade songs get their default (25) only once their stage is completed in the one-player game** (user). Before,
  the first roll of the group (any mode) wrote the default byte. Now: registry field `after_stage_clear` (renamed from
  after_first_play); Song_Walk no longer marks at a roll, it has a mark mode (a3 = -1; 12 bytes saved by always
  summing and a shorter default test, so it still fits old_save, 128/132 B); `Song_StageClear` (resident, 8004BF60,
  libapi region after Song_Pick, 224/232 B) checks g_GameType == 1 and marks the group rolled for this scene;
  `GameFlow_FinishMatch` (decomp/game_flow/c_build/debug_match.c, 872/880 B of its slot) calls it on a one-player win
  (normal and final-boss paths; the Debug Stage Select exit returns before). The SOUNDTRACK bar shows 0 for an
  unmarked arcade entry (StSong default byte bit 7, `weight()`). Tests: test_soundtrack_songs `test_after_stage_clear`,
  `test_unset_bytes_stay_unset_after_a_roll`, `StageClear` (runs the built GameFlow_FinishMatch: win marks, loss /
  VS / debug match / no roll do not).
- **SOUNDTRACK uses the stage select** (user): the select loads as before (marker 5, the pool editor's path), then
  `enter()` goes straight to state 3 in the one-player game type (no dancers, names or VS), grid origin 256, panels
  -152/512 (blue everywhere), icons parked below, RANDOM's ring entry set to stage 31 (never offered), the stage
  cursor on the first offered stage. Offered stages: groups with two or more songs (ST_STAGES: 0..11, 20, 21, 23,
  24) limited by the main select's unlocks (stage n < 12 = object n). Cross/Circle: the preview shakes (anim_timer 0)
  and the song box opens left of the preview (x centred in 0..163, y CARD_Y), growing from its middle over 8 frames
  like the difficulty box (PlayerPanel_DrawCommandMode, 80095070); Triangle leaves as the select's own exit (fade,
  exit state 6 / mode 4). Lists are keyed by stage (StList.stage). Package 3864/3904 B. Not using StageSelect_Open:
  it uploads both dancers' portraits (P2's cursor is idle in the one-player select).
- **"Soundtrack" heading** (user): the Lettering Studio (Tengoku Mix; custom canvas 208x20, Character select palette,
  Keep proportions, no CLUT, VRAM 576,256) export `tools/assets/select/soundtrack_heading.tim` / `.json` (Studio's own
  encodeTim, SHA-256 checked against the page), uploaded by the preloader over the stage heading's rows (SelectUiSprites[3]
  v 0..19) on this screen only; SelectAssets_Load runs before the preloader and every select entry re-uploads the sheet.
  ART_SIZE 0x2000 -> 0x2800 (art block 9,820 B); new guard: the whole HUD pack must fit the select's row-212 window
  (HUD_PACK_LIMIT 200,952 B; in a match it loads into player 1's 488,092-byte model buffer).
Build `BAG2_build/tests/arcade-8` (BIN d9e0862251c4...), gate 933 OK. Runtime `runtime/stage_soundtrack_rt.py` ->
`stage_soundtrack_rt.json`: state 3 at entry, heading in VRAM = the export, the ring offers exactly 0..11, 20, 21, 23,
24 (no RANDOM, Pander included), Comet's box: bars 100/100/0/0 (arcade songs 0: stage not cleared on this card),
Square 207 then 13, Triangle closes, Pander's list opens, Triangle on the stage select returns to SOUND OPTION.

### Follow-ups 2026-11-19 (user), round 4: VERSUS song list, Circle is back, WIDESCREEN ending bars

- **VERSUS stage select inherits the SOUNDTRACK menu** (user). `pool_frame` (select_variants.c) now runs the SOUNDTRACK
  package in game type 2 as well as on marker 5; `CE_Pool_SelectUpdate` (select_pool.c) always calls `pool_frame`,
  which decides (pool editor 4, SOUNDTRACK 5, VERSUS, else nothing; GCC's tail duplication had pushed the old shape to
  0x744 of 0x700 B). Cross on a stage decides it as before: the match's song is rolled by the SOUNDTRACK weights; RANDOM
  is a random stage with a song rolled from its pool. **Select** on a stage with two or more songs (user: not
  Triangle, which is the native back) opens its list with the difficulty-box animation; new hint "Select SONGS" under
  the stage name (capsule glyph built from the BAG2 hint pieces, `soundtrack_hint_art.py` 'sel'/'songs'); Square
  previews; Cross makes the focused song the match's: `choose()` writes Song_Ram[2] = track, [3] = the group key + 1,
  and `Song_SceneEntry` (soundtrack_pick.c, 7 instructions) turns [3] into the new scene's roll ([1]) so `Song_Pick`
  returns it without a draw; no weight editing in VERSUS. Select init clears [3].
- **RANDOM has no list.** Runtime (arcade-9) showed the native stage select cycling the stage cursor's stage id every
  frame on RANDOM (4, 2, 13, 17, 22, 7), so Select there opened (and the hint showed) whichever stage was under it.
  `vs_list()` (gap r) returns -1 on the ring's last slot; Select and the VERSUS hint use it. Test
  `test_random_offers_no_list_whatever_stage_it_shows`.
- **Circle is back, never a confirm** (user): on the VERSUS ring Circle becomes the native Triangle (back to the
  dancers) and is stripped; in the list Circle closes it (as Triangle); on the SOUNDTRACK bar Circle closes the bar.
- **Space.** The package's functions that only the two selects run (open_list, stage, choose, small_text,
  Soundtrack_Hint, shadow) moved to a resident gap **r** 800A7600..800A7EFF (after the Select Extension package, before
  CE Select Assets; `runtime/ram_canary.py`: untouched through the VERSUS select and the SOUNDTRACK screen, overwritten
  only by the match overlay after the exit). Its bytes travel as HUD pack child 15 (`select_soundtrack.resident_code()`)
  and the preloader copies them, then FlushCache (8004B60C). The preloader runs for marker 5 or game type 2; the art
  child begins with its own upload table (u32 count, then {RECT, offset}); the heading upload is last and skipped in
  VERSUS. Korean titles moved to VRAM rows 240..255 ((783..896), (912..946), (960..1024)): row 511 x 512..747 is the
  VERSUS stage preview's CLUT (`runtime/vs_row511_test.py`). Variant package: panel_open() and the marker-5 entry filter
  removed (SOUNDTRACK no longer shows characters), 7,416 / 7,680 B.
- **WIDESCREEN ending pictures** (user: the slideshow showed the show stage beyond the pillarbox). Decompiled the
  ending display pass (Ending_Update 800927F8: 80093428..80093924, jump table 8008F7C4; the CG slideshow is display types
  2 and 3, one SPRT each into the HUD table; entry 4 of the table is unreachable) and the camera director call 80093AE8:
  `decomp/endings/readable/ending_pictures.c`, `decomp/endings/annotations.json`. NEW `tools/ending_ws_bars.py`:
  types 2/3 jump to the old type-4 slot, which sets a flag byte (80092704); 80093AE8 calls `CE_EndingPictureFrame`
  (800926C8, the dead tail of the no-ending set-up code that ending_pointers.patch skips), which runs Exe_FrameUpdateA
  and on a picture frame clears the flag and the camera's 3D mark (8005E4E2, relinked to 8005F982): CE_WsPutDispEnv then
  shows the frame through the pillarbox DISPENV (black sides) and the HUD squeeze skips it. Every real ending script
  uses only types 2..7 for full-screen content. Guarded offline edits (5 sites, each retail or already applied),
  receipt `decomp/widescreen/ending_bars.json`, `tools/test_ending_ws_bars.py` in the build gate (references into the
  cave over every Studio component; unicorn: picture frames drop the mark, other frames keep it).
- Tests changed because the behaviour changed: test_pool_variant_shading (marker 4 set; new: other selects leave the
  pool alone), test_song_title (HUD child 15), test_ported_end_shots (entry_ok text), test_port_registry (Song_SceneEntry
  window 28 B). New: test_sound_soundtrack `Versus` (4: Select opens, Cross picks for the match, Circle closes, Circle is
  back on the ring, no list = no box, new select clears the choice), test_soundtrack_songs
  `test_a_versus_song_choice_becomes_the_next_scenes_roll`, test_ending_ws_bars (5).
- Pre-existing failures, not from this branch (same at 3c7aa22): test_select_variants registry counts (4, stale after
  the 1G ports), test_ce_c_functions translation units 21 vs 20. Neither is in the gate.

Build `BAG2_build/tests/arcade-10`: BIN sha256 `f3e095b1f37dc21bd3144b6205fcc0b2895d616e94bda80f5813ec41615a3ccc`,
319,625 sectors, gate 939 OK (`build10.log`; arcade-9 before the RANDOM fix: 938 OK after two pinned tests were updated,
`build9.log`). The relink retargets the stub's mark store to 8005F982 (`lui 0x8006 / sh -0x67E`, checked in the image).
Runtime (own DuckStation 2491, private card, cold boots, real pads on both controllers):
- `runtime/vs_songs_rt.py list` -> `vs_songs_rt.json`: Title > VS, both dancers, stage select; a one-song stage (17):
  no hint, Select opens nothing; Comet's stage: "Select SONGS" hint, Select opens the list (ui LIST, open 1), Down +
  Square previews 18 with the STOP hint, Circle closes the list (no choice, preview stopped, XA back to 13), Circle on
  the ring returns P1 to the dancers (select state 1); back on the stage select, Select, Down, Cross: Song_Ram 2..3 =
  12 03, the match plays track 18 and Song_Ram 1..2 = 03 12 (the forced roll). The 8-frame opening is faster than an
  MCP screenshot (only the open box captured; the unit test covers the frames).
- `vs_songs_rt.py random` (arcade-10): on RANDOM the cursor's stage id cycles (7, 10, 24, 8, 25, 9), Select opens
  nothing; Cross: a random stage (4) and the song rolled from its list (track 4, Song_Ram 1..2 = 05 04).
- `runtime/st_circle_rt.py` -> `st_circle_rt.json`: SOUNDTRACK screen: the Korean block (rows 240..255) unchanged after
  walking all 16 offered stages (every preview uploaded), Heat's Korean title draws; Cross opens the bar, Circle closes
  it (LIST), Circle closes the list, Circle on the stage select leaves for SOUND OPTION (state 21, submenu 1).
- `runtime/ending_ws_rt.py 0` -> `ending_ws_rt.json` (Heat's ending, WIDESCREEN bit set in RAM only): every sampled CG
  frame reads ws_drawn3d = ws_shown3d = 0 (pillarbox) and its screenshot has black sides; the studio scenes stay 3D.
  The unfixed candidate (d9e08622) shows the stage's wall and floor beside the same picture
  (`shots/ending_ws_before_0_picture_t2999.png` vs `shots/ending_ws_arcade9_0_picture_t2963.png`). Dense run (speed 1,
  timer 2200..7300, 154 picture samples): the only 3D samples are the CG-bank load stalls (timer 3277, 3906, 6126,
  7153), where 801C9E94 = 0xFF000 (fully faded; the display pass draws nothing) and the screen is black
  (`runtime/ending_stall_probe.py`, `shots/stall_a9_*`).
- Live Studio still lacks this round (offline edits.json only): `tools/ending_ws_bars.py --apply`, the C import
  (BAG2CE_CompileC sync; offline equivalent `c_import_offline.py`), `tools/select_soundtrack.py --apply`, and the
  renames in `decomp/endings/annotations.json` (Ending_Update, EndingBank_Load, EndingStage_Command,
  CE_EndingPictureFrame).

### Follow-ups 2026-11-19 (user), round 5: box under the stage select, Circle is back, titles, song levels

- **Layout.** The stage select moved up and the song box opens under it (user). `STAGE_Y` 37 (retail 79), one value in
  `tools/select_soundtrack.py`: it writes the header define and four guarded Character Select immediates, the panel's
  home y in StageSelect_Open (80090418) and StagePanel_DrawName's name y (80093B80, h + 39) and arrow centre y
  (80093BE0 / 80093C7C, h + 44): those two draw at absolute rows, not from the panel. Every stage select moves
  (VERSUS, Debug Stage Select, SOUNDTRACK); the VERSUS badges, names and VS emblem now overlap and are to be redesigned
  (user). Box: x and width of the stage preview (163, 186), BOX_Y 112, four titles (BOX_ROWS), growing downward by the
  bar's room while the bar is open (BAR_ROOM 28 -> 18, LABEL_GAP 6 -> 3) so four titles and the bar fit (closed
  112..213, open ..231): no scroll arrows unless a stage has more than four songs. The card is drawn in nine slices
  (corners unscaled). Hints: VERSUS "Select SONGS" under the stage name (row 114); PLAY / STOP bottom right on both
  screens.
- **Scroll arrows** are the stage name's own arrow (SelectUiSprites[4]) turned a quarter by texture coordinates, 19 x 8
  (the 12 x 12 art at the screen's 0.625 pixel aspect), 4 rows inside the box edge; own OT slot 0x74 with the texture
  window off.
- **Slider**: constant 2 weight units per frame held (no acceleration; runtime 38 units in 20 frames). RARELY / OFTEN
  brightness 0xB0 -> 0x60, then 0x80 (user: 0x60 too dark; the hint's own level). The bar sits 2 rows
  further below the focused title (user: slightly too close; bar top 8 rows under the lettering, arcade-13).
- **Marquee**: out to the end, a 1 s rest, back at the same speed, a 2 s rest (no jump to the start).
- **Space**: card() and arrow() moved to the resident gap r, which grew to 800A7578..800A7FFF (2,696 B; 2,556 used)
  after a wider RAM canary (`runtime/ram_canary.py 800A7578 800A8000` -> `ram_canary_wide.json`: untouched through the
  VERSUS select and SOUNDTRACK, overwritten only by the match overlay). Main package 3,720 / 3,904 B.
- **Korean dots**: the dotted row under every Korean title in the user's screenshots is the stage preview's CLUT
  (row 511) over the Korean strips' last row in builds before arcade-9 (920ca92 moved the strips to rows 240..255).
  Reproduced on arcade-8 (`shots/fb_a8_top_box.png`), absent on arcade-10 1:1 frame-buffer captures
  (`shots/fb_top_box.png`): already fixed in the pushed candidate.
- **"Unknown"** (user: U and w too big, another colour): both are now built from arcade texels, U from the arcade O
  (lower half kept, side strokes carried up), w from two half-turned arcade n's sharing a stroke
  (`arcade_lettering.MixedLettering.letter_u / letter_w`); no synth() letters remain in it.
- **Synthesized Hangul** (현명한 선택, 맨발의 청춘; user: looked awful): Malgun Gothic regular thresholded to crisp
  strokes (vertical strokes widened to the arcade's 2 texels) with the arcade's glow around them, each glow texel the
  median arcade value for its count of orthogonal / diagonal stroke neighbours (learned from the six Hangul strips).
  Title header regenerated, timing HUD imported offline (`notes/arcade_songs_20261118/timing_import_offline.py`).
- **Circle is back in every menu** (user): `tools/menu_circle_back.py` rewrites the resident pad routine Pad_Read
  (80022940, decompiled: `decomp/main_executable/readable/pad_read.c`, annotation added) in its own 47 words: in
  g_GlobalState 7 (title menu), 13 (every select) and 21 (Options) Circle is folded into Triangle in the held buttons
  before the edges are derived; matches (15/19/23), endings and movies keep Circle. `tools/test_menu_circle_back.py`
  (gate): identical to retail in the other 31 states on random inputs. Runtime: Circle in Options returns to the title.
  The CHARACTER POOL editor's Circle toggle is now its back key as well (rule: all menus).
- **Song levels** (user: Strike's Korean songs too quiet): the match applies Xa_ApplyTrackVolume for the stage's own
  request before Xa_Play, and Song_XaHook swapped in the picked version afterwards, so every alternate played at the
  default song's level byte. Song_XaHook now applies the picked track's own level when it differs from the request
  (2 words, the stub region is full: 84 / 84 B). Strike's Korean song (178, -17.2 dBFS RMS, 5.4 dB under the native
  median) now plays at its 255 instead of track 1's 165; it and NEO Comet's BLADE (214, -17.3) stay about 1.5 dB under
  the median because 255 is the byte's ceiling (their peaks are at 0 dBFS, so more needs re-encoding with a limiter).
Build `BAG2_build/tests/arcade-12`: BIN sha256 `8820b00f21d44fc271e10d3c6f4737c578b5093323c54de18742a1e2895f0176`,
319,625 sectors, gate 939 OK (`build12.log`; arcade-11, the same without the level fix, 939 OK). Runtime (own
DuckStation 2491, private card, cold boots):
- `runtime/r5_rt.py menus` (arcade-11): Circle in Options returns to the title (state 21 -> 7); on the title menu
  Circle confirms nothing (state stays 7).
- `r5_rt.py soundtrack` (arcade-11): stage panel at (163, 37); Heat's and Comet's boxes under the stage, four titles,
  the bar under Comet's fourth title with all four still shown and no arrows (`shots/r5_st_comet_bar.png`); slider 0 ->
  38 in 20 held frames and back to 0; Circle closes the bar, then the list; the marquee on stage 5's first title runs
  out to 44 texels and back at one texel a frame with rests between (trace in `r5_rt.json`).
- `r5_rt.py versus` (arcade-11): the same layout on the VERSUS stage select (`shots/r5_vs_list.png`); Select opens,
  Circle closes.
- `runtime/level_rt.py` -> `level_rt.json`: Strike's Korean song in a match applied CD volume 165 on arcade-11 (track
  1's level), 255 on arcade-12 (its own); BLADE 255; Strike's default song 165 on both.
- Korean dots: `runtime/layout_probe.py`, `shots/korean_vram_r5.png` (clean texels), `fb_top_box.png` (arcade-10) vs
  `fb_a8_top_box.png` (arcade-8, dots).
Final build `BAG2_build/tests/arcade-13` (arcade-12 plus RARELY / OFTEN at 0x80 and the bar 2 rows lower): BIN sha256
`e72cd29b0e717c72dd0838aa852847888c612fd5bccb8e5b3a4e4f347cfe4e54`, gate 939 OK (`build13.log`); `r5_rt.py soundtrack` on it: the same results, `shots/r5_st_comet_bar.png`.
- Live Studio lacks this round too (offline edits.json): `tools/select_soundtrack.py --apply` (preloader, layout),
  `tools/menu_circle_back.py --apply`, `tools/timing_display.py --apply`; the Pad_Read annotation.
- Round 6 (user): RARELY / OFTEN beside the bar's ends on its line, in the song titles' colour (palette 5's grey ramp
  modulated 0x00/0x89/0x84 to the title CLUT's #00E8E0). The note is now the bar's thumb (its centre travels
  NOTE_W/2 .. BAR_W - NOTE_W/2 for 0..100) so it never covers them; bar track 86 dots (was 100); the group is centred
  in the box. pill() moved to the main package (3,876 / 3,904 B). Build `arcade-14`: BIN `7b060e4d09396a215ae02add00fc7ba7ea307d62f7be424610830f41fe02851f`, gate 939 OK;
  `shots/r6_bar_0.png`.

### Follow-ups 2026-11-19 (user), round 7: VERSUS with one controller, VERSUS layout, DEBUG STAGE SELECT removed

- **VERSUS with one controller.** The title's VS flag (80191CC0, set only with two usable pads) is always set
  (`tools/versus_one_pad.py`, guarded Title and Options edit 80098B88 `bnez` -> `b 80098BD0`; receipt
  `decomp/options/versus_one_pad.json`). In the select, `CE_DebugSelect_Update` (800A8C00, the retired Debug Stage
  Select's compiled-C slot; the name is kept as the slot's region key) is now the VERSUS CPU routine
  (`decomp/character_select/readable/character_select/versus_cpu.c`, was debug_select.c), called first on every select
  by the variant package's pool_frame: with controller 2 missing (g_PadStatus[1] not status 0 + type 4/7) P2 is the CPU,
  controller 1 steers P2 once P1 has decided (Triangle on P2's grid steps P1 back); P2's choice locks the CPU for the
  select and its match and sets the P2 CPU LEVEL override (800527FD; 50 unless DEBUG > P2 CPU LEVEL is set), which
  Match_UpdateFrame already treats as "not human" and Match_ResetState as the level; controller 2 is ignored from then
  on, also in the match. A controller plugged in before the lock gives P2 back. The next select restores the override.
  State: two resident bytes 8001F7DE/DF after Song_Table (select_variants.h VERSUS_CPU; soundtrack_pick 'table' region
  now ends at 8001F7DE; test_xa_track_map allows references to exactly these bytes).
- **Grey CPU cursor**: IconGrid_DrawCursor (select_grid.c) uses a grey pulse instead of P2's blue while VERSUS_CPU[0]
  is set; blue again with a controller.
- **VERSUS layout**: PlayerPanel_Draw passes VERSUS offsets to PlayerTag_Draw / NameLabel_Draw (both full in place):
  the 1P / 2P tags at the top of the portraits (x 28 / 388, y 10), the names at 3/4 size centred on the portraits
  (x 82 / 430; 13/16 at 76 / 436 ran Strike's name off the right edge, arcade-15). The CHANGE VARIANT hint is centred (x 256) in VERSUS (select_variants.c draw_small_text, a negative
  right edge centres). The VERSUS stage preview snaps to its home y 37 (the native slide stopped 3 rows short, at 34):
  select_soundtrack.c update, package 3,900 / 3,904 B.
- **DEBUG > STAGE SELECT removed** (user): page 1 ENDING VIEWER, P1 / P2 CPU LEVEL, UNLOCK ALL; page 2 STAGE SKIP
  (`tools/options_menus/debug_page.c`, offline import; test_debug_page updated). CE_Pool_SelectUpdate's mode-2 branch
  is gone. Runtime drivers that used Debug Stage Select (arcade_rt.start_match, level_rt, stage_shot, ...) need VERSUS
  with one controller now.
- **Space work**: choosing_input_pass (select_flow.c) handles one cursor per call (SelectState_Choosing calls it four
  times, same order): the two-side helper (144 B) no longer fitted a slot tail after PlayerPanel_Draw grew; rivals_final
  moved to a Character Select slot tail (the old debug slot holds the VERSUS routine and rivals_slots).
- Tests: `tools/test_versus_cpu.py` (8, in the gate: routing, lock and level, DEBUG level kept, restore at the next
  select, late controller ignored, early controller gives P2 back, other selects untouched, Triangle steps P1 back),
  test_debug_page (new rows), test_pool_variant_shading (stub for the call), test_xa_track_map (VERSUS bytes).
Build `BAG2_build/tests/arcade-16`: BIN sha256 `a5fdb25fb7cf95e80f9a2d2eafad5a43feb06f049f09bc9011c7f1357bef9288`, gate 939 OK (`build16.log`; arcade-15 the same with names at
13/16). Runtime (own DuckStation 2491 restarted with controller 2 unplugged, settings.ini [Pad2] Type = None, restored
afterwards; `runtime/vs_cpu_rt.py` -> `vs_cpu_rt.json`): Title > VS opens the select in game type 2 with one
controller; VERSUS_CPU 1 at entry (P2 grey); P1 picks; controller 1 then moves P2's cursor; P2's pick locks it
(VERSUS_CPU 2, saved 0xFF) and sets the P2 override to 50; stage preview at y 37; the match runs (state 19) with the
override 50. Screenshots `shots/vs1_css.png`, `vs1_p2_steer.png`, `vs1_stage.png`, `vs1_match.png`. Not run at
runtime: plugging a controller in mid-select (DuckStation's MCP cannot change controllers; covered by test_versus_cpu).
- Studio import pending for this round too: `tools/versus_one_pad.py --apply`, `tools/options_menus/debug_page.py
  --apply`, the C import (BAG2CE_CompileC; offline `c_import_offline.py`).

### Integration 2026-11-19: Hamm despawn + Robo-Z (1G) stage fixes on c07bce7

Branch `claude/integrate-candidate-20261119`: c07bce7 + merge of `claude/hamm-despawn-20261119` (a2f3439, Hamm's floor
clipper + CE_HammStageCull, WIDESCREEN edge cull / Heat near clipper removed) + merge of
`claude/robo1-stage-fixes-20261119` (1daacd7, Retry giant, landing shake, small-camera lift, Pander stage read). One
conflict: decomp/main_executable/annotations.json (Pad_Read and Camera_ApplyShake both appended; both kept).
Left out on purpose: experiment/combat-rebalance-phase1 (experiment), claude/banbi-slot (older, unrequested).
Build `BAG2_build/tests/integrate-20261119`: gate 944 OK, BAG1 compatibility passed for all 12 ports, BIN sha256
569f747f..., ghidra_edits receipt = HEAD edits.json. Runtime (`runtime/integrate_rt.py`, my DuckStation 2491, cold
boots): ONE PLAYER match (state 15, track 17); VERSUS on Hamm's stage 14 (track 27, floor and burger stack whole) and
on Robo-Z (1G)'s stage 25 (track 198), both still in state 19 after 14 s.

### Follow-ups 2026-11-19 (user), round 8: grey 2P tags, TRACKS, VERSUS stage select at its place, Korean glow

- **Grey 2P tags while P2 is the CPU** (user: the blue behind both 2P's grey, blue with a controller). Both tags are
  4-bit sprites whose blue CLUT entries nothing else uses (`runtime/tag_clut_probe.py`): portrait tags
  (SelectUiSprites[1], CLUT 512,481) entries 4 and 9, grid tags (SelectUiSprites[6], CLUT 528,485) entries 3, 4, 6.
  The SOUNDTRACK package's frame (every VERSUS frame, select_soundtrack.c `tag_colours`, gap c, words in gap b) links
  two GP0 A0 image loads + GP0 01 into OT slot 0x190 (the portraits'): grey or the sheet's own blue. Pitfalls found at
  runtime: slot 0x1B8 (PlayerPanel_Draw's backdrop Tile) lies past the drawn part of the table (a load there never
  ran: VRAM watch, no hit); without GP0 01 the grid tags kept the cached blue CLUT while VRAM held grey.
- **"Select TRACKS"** instead of SONGS (tools/soundtrack_hint_art.py: T from EXIT, A/C from CANCEL, K from OK, R drawn
  as P + a leg, S drawn; select_soundtrack.py HINT_ORDER 'tracks'). VS_HINT_END centres the 102-wide hint.
- **VERSUS stage select at its retail place; the box pushes it up** (user). tools/select_soundtrack.py LAYOUT: the home
  y is retail 79 again (rests at 76), and StagePanel_DrawName's three `lhu v0, 0x12(s3)` (preview h) read
  g_PanelSlot[2].y (`lhu v0, 0x1A(s2)`): name at y + 65, arrows at y + 70 (retail at the VERSUS rest: 141 / 146; the
  name sits 5 rows under the preview everywhere, user: it had come too close). Select opens the list: the box grows up
  from its bottom (BOX_Y 116..217) and the preview goes from its rest to STAGE_Y 37 over the 8 opening frames, back on
  closing (`st.rest`). SOUNDTRACK keeps the preview at 37 (its name 3 rows lower than round 5, box at 116, growing from
  the middle as before). The round-7 snap to home y is gone.
- **VS emblem hidden while the tracks are listed**: SelectState_StageSelect's `jal CenterEmblem_Draw` (80090814) goes to
  Soundtrack_Emblem, pinned first in gap r (800A7578, own section `.text.gap.r.first`; compile_package refuses another
  address). Receipt `decomp/character_select/soundtrack_preload_import.json` (layout + emblem).
- **Play hint under the box's bottom right** on both screens (x + w, bottom + 2).
- **Korean titles' glow** (user: dimmed Korean a different colour): the Korean-set strips' glow was darker (index ~4 next
  to a stroke against ~6 for the Latin titles); over a dimmed row the full-strength mask left a navy rim. arcade_lettering
  `reglow`/`latin_glow`: KOREAN_SET strips (HANGUL + DOC + 3!4!) keep their strokes and take the Latin glow; the
  synthesized Hangul (HangulLettering) uses the same table.
- Space: pill back in the main part, bar input in gap d (`bar_update`), tag colours in gap c; main 3,884 / 3,904.
- Build `BAG2_build/tests/arcade-18`: gate 944 OK, BAG1 compatibility passed, BIN sha256 8698fdc2... Runtime
  (`runtime/r8_rt.py`, my DuckStation 2491, cold boots): SOUNDTRACK preview at 37 with Heat's list open (dimmed Korean
  row now the same teal as Dragon Breaker); VERSUS with controller 2: tag entries blue, preview rests at 76, Select
  pushes it to 37 frame by frame (76 72 67 62 57 52 47 42 37) and Triangle brings it back the same way, emblem gone and
  PLAY hint under the box; VERSUS without controller 2: VERSUS_CPU 1, tag entries grey and both tags drawn grey (2P
  letters still yellow). Live Studio import still pending (select_soundtrack --apply).
