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
