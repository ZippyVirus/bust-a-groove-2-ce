# Arcade songs (Dance Tengoku Mix) in BAG2CE: implementation plan

Written 2026-11-18 as a plan only; nothing below is implemented. Executor: Claude Opus 5.5, high effort.
Base: local `candidate-20261110` = `7cfe6f8` (worktree `C:/workspace/candidate-build-20261112`; it holds the
SOUNDTRACK menu). Candidate image at planning time: 751,703,904 bytes = 319,602 sectors. Target: the songs built
into `BAG2_build/candidate`, cold-booted and recorded. No push, no publish.

Labels: **Spec** = what the user asked (2026-11-18). **Fact** = read or computed during planning, with the
evidence. **Likely** = inferred, not proven. **Unknown** = still to find. **Design** = the planner's proposal;
change it when the code says otherwise and record why.

Evidence written during planning (all in `notes/arcade_songs_20261118/`, primary checkout, untracked):
`arcade_songs.json` (every table below, with each chart's bytes), `research/arcade_song_tables.py` (rebuilds it),
`research/title_strips.py` + `title_strips.png` (the arcade's title graphics), `research/ram_disasm.py`
(capstone listing of the arcade RAM dump), `research/staff_roll.py`, `disc_space.json` +
`research/disc_space.py` (where the candidate's sectors go), `research/disc_budget.py` (the layouts of section 7).

Revised the same day: the first version held the twelve Korean songs back for disc space. Measuring the image
showed the space is already there (section 7), so all 18 are in scope and placement is by a track map (6.5).

## 1. What the user asked (Spec)

1. The arcade version has 18 songs the console lacks: six in the Japanese/English arcade version (wiki names:
   Dragon Breaker, BLADE, Cookie Cookie, Debt Girl, Over Shade and one unnamed) and twelve in the Korean version.
2. Datamine the arcade version in Ghidra: do these songs have official names or composers attached, beyond the
   names shown in game?
3. Implement the songs in BAG2CE. The user expected the same length and tempo as existing songs and asked for
   that to be verified inside the game. (It is false: section 3.)
4. Every song must appear in the new SOUNDTRACK select menu and in the in-match song title.
5. The unnamed song is spelled **Unknown** (not "Unknow", the wiki's spelling).

## 2. Datamine results

Source: MAME set `bam2` (ROM Ver. 1999/07/17), program read from the cold-boot RAM dump
`notes/arcade_debug_20261028/ram.bin` (program at 80010000), stage overlays read from flash ROM `u19`, graphics
from mask ROM `mtr-bam-a02.u24`, audio from the hard disk (`BAG2_decoded/ARCADE_HDD/NNN.wav`).

### 2.1 The arcade uses the console's track numbers (Fact)

The arcade keeps the console's XA track ids: 0..11 are the character songs (0 Heat, 1 Strike, 2 Comet, 3 Tsutomu,
4 Kelly, 5 Shorty, 6 Pander, 7 Kitty-N, 8 Hiro, 9 Bi-O, 10 Capoeira, 11 Robo-Z), 12..14 select music, 28 Fever,
29 opening, 30 title, 31 staff roll, and **16 + c is the alternate song of character c**. The program calls the
alternates `NEO <character>` (sound-test names at 800152E8). The USA console disc uses the same 16 + c slots for
its Japanese versions (tracks 18, 20, 21, 23).

Program tables (code that reads them: 80045BB8 play, 80045F00 stop check, 8004603C level, 8003DEE0 sound test):

| Address | Layout | Meaning |
|---|---|---|
| 80065834 | u8 [region][25] | sound-test order -> track id |
| 80065868 | char* [region][25] | sound-test names |
| 80069C10 | u8 [mode][region][32] | track id -> hard-disk file number + 1 (0 = none); mode = byte 8007F538 |
| 80069C90 | u16 [region][32] | track id -> stop time, seconds |
| 80069D10 | u8 [region][32] | track id -> level |
| 8005E390 | chart* [4][16] | chart per character slot: JP main, JP NEO, KR main, KR NEO (index 12 = Fever) |

Region = byte 8007F5A1 (0 = Japan/English, 1 = Korea). In Korea the twelve main songs are replaced by Korean
songs, and the six "NEO" slots that exist there (Heat, Strike, Comet, Tsutomu, Hiro, Capoeira) play the original
Japanese songs with the original charts.

### 2.2 The 18 songs (Fact, except the Title column)

Chart = the console format (`Chart_Load`): first beat frame, duration in frames, beats, intro beats, sections.
Tempo = beats * 3600 / duration. "Native" = the same character's console/arcade main song for comparison.

Japanese/English alternates:

| HDD file | Arcade name | Stage | Length | Tempo | Beats | First beat | Native tempo / beats / length |
|---|---|---|---|---|---|---|---|
| 019 | NEO BIO | Bi-O | 153.0 s | 135.33 | 336 | 7 | 130.40 / 272 / 144.7 s |
| 020 | NEO COMET | Comet | 134.8 s | 128.39 | 280 | 111 | 125.42 / 320 / 163.8 s |
| 021 | NEO HEAT | Heat | 153.2 s | 146.33 | 352 | 9 | 114.34 / 280 / 152.2 s |
| 022 | NEO KELLY | Kelly | 145.8 s | 123.34 | 288 | 9 | 100.28 / 240 / 154.4 s |
| 023 | NEO ROBOZ | Robo-Z | 149.7 s | 146.33 | 336 | 403 | 140.41 / 308 / 163.4 s |
| 024 | NEO SHORTY | Shorty | 119.7 s | 133.89 | 260 | 9 | 120.38 / 304 / 169.9 s |

Korean songs:

| HDD file | Stage | Length | Tempo | Beats | First beat |
|---|---|---|---|---|---|
| 026 | Bi-O | 147.0 s | 130.39 | 308 | 8 |
| 027 | Capoeira | 136.8 s | 133.38 | 296 | 118 |
| 028 | Comet | 145.7 s | 135.37 | 320 | 116 |
| 029 | Heat | 129.9 s | 135.48 | 288 | 8 |
| 030 | Hiro | 137.0 s | 132.40 | 288 | 8 |
| 031 | Kelly | 128.1 s | 126.23 | 264 | 109 |
| 032 | Kitty-N | 129.7 s | 136.75 | 288 | 61 |
| 033 | Pander | 143.7 s | 164.24 | 384 | 96 |
| 034 | Robo-Z | 131.9 s | 139.39 | 300 | 35 |
| 035 | Shorty | 135.1 s | 122.76 | 264 | 126 |
| 036 | Strike | 138.7 s | 116.19 | 264 | 7 |
| 037 | Tsutomu | 133.4 s | 131.26 | 288 | 9 |

File 025 is the Korean title jingle (3 s); it is not a song. Sections, intro beats, stop times and level bytes of
every row are in `arcade_songs.json`. The charts sit in `u19` unpacked, two or three in a row inside each stage
overlay (JP main, JP NEO if the stage has one, KR), 26..56 bytes each: 214 bytes for the six, 482 for the twelve.
The script checks that the pointer spacing of the program's four chart tables matches the spacing in `u19`.

### 2.3 Official names and composers

- **Names (Fact).** The only names in the ROM are graphics: the song-select title strips in `mtr-bam-a02.u24`,
  two `DFS_` archives at banked offsets 0x751B48 (Japan/English, 15 strips) and 0x754C7C (Korea, 16 strips).
  See `research/title_strips.png`.
  - Japan/English archive: the ten console titles the arcade's song select can show (no strip for Pander's and
    Robo-Z's songs) plus exactly **five** alternate titles, drawn in mixed case at VRAM (704,399):
    `Dragon Breaker`, `Debt Girl`, `Over Shade`, `BLADE`, `Cookie Cookie`.
  - Six alternates exist but only five have a strip. The sixth has no name anywhere in the ROM: that is the
    wiki's "Unknow". **Likely** it is NEO ROBOZ (file 023), because neither archive has a strip for any Robo-Z or
    Pander song (those stages are not offered on the arcade's song select).
  - Korea archive: ten Korean titles at (640,399): 많이많이, 우리는, DOC와 춤을, 여름 이야기, 그래, 3!4!, 이브의 경고,
    LOVE IS, We Are The Future, 행복; then the six original titles at (704,399) for the Korean "NEO" slots, in
    track order (Heat, Strike, Comet, Tsutomu, Hiro, Capoeira). The wiki's other two Korean titles (현명한 선택,
    맨발의 청춘) have no strip: **Likely** Pander's and Robo-Z's songs.
- **Program text (Fact).** No song title exists as text. The program only has the slot names
  (`NEO BIO`, `NEO COMET`, ... and plain `BIO`, `COMET`, ...). An ASCII search of the RAM dump and `u19`/`u20` for
  the wiki titles finds nothing.
- **Composers (Fact).** None. The staff roll text in `u19` (0x1C411C..0x1C4C40) is the console staff roll: one
  `MUSIC / DIRECTED BY OSAMU SUZUKI` credit and the label executives, no per-song credit and no credit for the
  arcade songs or the Korean recordings. Not searched: Shift-JIS and EUC-KR text (section 4, task D3).
- **Which title belongs to which slot: Unknown.** The strip order in the Japan/English archive is not track order,
  and no simple index table was found by pattern search. This is the main datamine task left (section 4, D1).

## 3. What this changes from the request

- **Length and tempo are not shared with the stage's existing song.** Every one of the 18 has its own tempo, beat
  count, first beat and section layout (table above). Swapping only the audio would put the beat off within a bar.
- **The arcade already solved it the console's way.** Each song has a ready chart in the console's own format, and
  per stage the arcade changes only four things per song: the audio file, the stop time, the level and the chart
  pointer. The three per-stage pointer tables at 80065768 / 8006579C / 800657D0 (one entry per stage, not per
  song) are **Likely** the stage's other engine tables and do not vary by song; confirm in D2.
- So a song here = XA audio + its arcade chart + a length entry + a level byte + a title + a registry entry, on the
  character's own BAG2 stage. No new stage, model or dance data.

## 4. Datamine tasks left for the executor (Ghidra, read-only on the arcade)

Make a separate Ghidra project for the arcade (suggested `BAG2_ghidra/BAM2_Arcade`), not a program inside
`BAG2CE_Studio`. Import `ram.bin` as raw MIPS little-endian 32-bit at 80000000 (or `main.bin` at 80010000), and the
stage and song-select overlays from `u19` at their link addresses (stage overlays link near 8030E000..80316100:
solve each base from its chart offset in `arcade_songs.json` and the chart pointer). Open it in your own
CodeBrowser window with GhidraMCP and pass `instance=` on every call; never switch the shared default window
(AGENTS.md concurrency rule). The bundled MAME (`roms/Windy Fairy - BAM2 MAME`, Lua scripts in
`notes/arcade_debug_20261028`) can confirm anything at run time: region and game options are in the operator menu.

- **D1. Title of each slot.** Find the song-select code that loads the strip archive and picks a child per
  stage and per main/NEO choice. Deliver: slot -> strip for all 15 + 16 strips, and which alternate has none. If
  the static route stalls, run the arcade's song select in MAME for each stage in both regions and screenshot it;
  either route is acceptable evidence. Until D1 is done the mapping of the five names is not known: do not guess
  it into the build.
- **D2. Per-song differences.** Decompile the arcade's `Chart_Load` equivalent and every reader of the tables in
  2.1, and confirm that nothing else varies by song (stage timelines, cameras, Fever, result timing). Name the
  functions and tables in the arcade project.
- **D3. Text sweep.** Search the program and overlays for Shift-JIS and EUC-KR strings (song or artist names).
  Report "none" plainly if so.
- **D4. Regions.** Record how the region byte 8007F5A1 and mode byte 8007F538 are set (operator menu or hardware),
  what the test at 8001AAE8 is (when it passes, region 0 plays file 025 as the title jingle) and what byte
  800723D8 selects (in mode 1 the play code adds 39 * that byte to the file number: more than one 39-file set),
  so the notes say which cabinet setting shows which songs.
- Record D1..D4 in `docs/ARCADE_TRACKS.md` (new section 7; correct section 2's "18 animation blocks may be new
  choreography" lead: the songs use charts, not new dance blocks) and in the handoff.

## 5. State the work starts from (read from the records named; re-check before relying on an address)

- **Song registry and menu.** `tools/soundtrack_songs.json` (groups per stage song, `owners`, entries with `track`,
  save `slot`, `tag` US/JP/KR, `default` or `share`, `after_first_play`); `tools/soundtrack_songs.py` validates and
  emits `Song_Table`; `tools/soundtrack_pick.py` (`Song_Pick`, `Song_Ram`); select package
  `tools/select_soundtrack.py`. `share` and `after_first_play` are implemented and tested but unused. Save tail:
  51 slots, 16 used. Record: `notes/soundtrack_menu_20261118/HANDOFF.md`, `docs/PORTING_BAG1.md` "Soundtrack
  variants". Its last line matters: **`Song_Table` has room for about three more entries; arcade tracks need a
  bigger home.**
- **Song titles.** `tools/song_title.py` `NAMES` (track -> title), titles keyed on the playing XA track, every title
  resident in two VRAM bands for the whole match; `tools/arcade_lettering.py` already reads the arcade strips and
  uses a strip unchanged when the arcade has that title. Its `STRIPS` list covers only the console titles plus
  `LOVE IS` and `DOC`; the five alternate strips and the Hangul strips are not listed yet.
- **Charts.** `Chart_Load` 8009999C (Game Flow) reads `g_ChartTable` 8004F280 [stage]; entries 0..11 point into the
  loaded stage overlay. Kitty-N (1G) already switches chart by the picked track (`Song_Ram[2]`) from its stage
  init (`docs/PORTING_BAG1.md`, "Two songs with two charts"). `g_BeatTimes` holds 432 beats; the largest arcade
  chart has 384.
- **XA.** `Xa_Play` 80035760 refuses track >= 224; file = track >> 3 over 28 files (`g_XaFilePos` 80038988);
  lengths `g_XaLength` 80048CB0 (u16 seconds), levels `g_XaVolume` 80048E70. Ports place songs by extending the
  ending files (`tools/xa_extend.py`, `ce_build.py` `port_songs`). An unmerged branch
  `claude/xa-track-remap-25100e` (`66eec93`) adds a logical-to-physical track map with room for 17 pairs and frees
  six song-length channels; its handoff states that no RAM was left for a larger map.
- **No XA encoder in the repo** (Reported: every port copies sectors). The arcade audio is 16-bit 44.1 kHz PCM.
- **Tight RAM.** Main executable free space is nearly gone (see `notes/soundtrack_menu_20261118/SPACE.md` and the
  xa-track-remap handoff). Placement is the main technical risk, as it was for the menu.

## 6. Design

### 6.1 Where each song goes
A song joins the SOUNDTRACK group of its character's BAG2 stage. Twelve groups result (eight are new: Heat, Strike,
Tsutomu, Pander, Hiro, Bi-O, Capoeira, Robo-Z; Comet, Kelly, Shorty and Kitty-N exist). Owners follow the existing
groups' pattern: the character's cell plus the hidden character whose stage it is (take them from the stage
table, as the four existing groups were built). The (1G) stages get nothing.

| Stage | Entries after this work |
|---|---|
| Heat, Bi-O, Robo-Z | native, alternate, Korean |
| Comet, Kelly, Shorty | US, JP, alternate, Korean |
| Strike, Tsutomu, Pander, Hiro, Capoeira | native, Korean |
| Kitty-N | US, JP, Korean |

Registry fields for every arcade entry: `share: 0.25`, `after_first_play: true` (the menu spec: 25 % and only after
the stage has been played once, unless the player set the bar). A stage with two arcade songs gives each 0.25. This
is the planner's reading for the two-song case; list it in the handoff for the user.

### 6.2 Titles
- The five alternates use the arcade's own strips unchanged (mixed case, as the arcade shows them). The Korean
  songs use the arcade's own Hangul strips unchanged. Add them to `arcade_lettering.STRIPS` with their offsets
  (listed by `research/title_strips.py`) and to `song_title.NAMES`.
- **Unknown** (user's spelling) for the alternate without a strip, lettered in the alternates' mixed-case style
  from their glyphs (a missing lowercase letter falls back to the tool's synthetic glyph: check the preview).
- The two Korean songs without a strip need a decision (section 12). Default until answered: letter the wiki's
  romanized title in capitals like other lettered titles, and say so in the handoff.
- Check capacity first: all titles are resident in the two bands. Run `song_title.py` with the 18 added and read
  its packing result; if the bands overflow, load only the titles of the current stage's group (the stage and
  group are known at scene load) rather than shrinking any title. The SOUNDTRACK select uses the same pieces and
  has its own page limits (`select_soundtrack.tag_strips`): rerun its checks.
- `KR` tags appear only where two entries of one list share a title; none do with these names.

### 6.3 Charts
New CE code, shared by all stages: when the picked track has its own chart, `Chart_Load` uses it. Keep one
implementation: a small table {track, chart pointer} consulted where Kitty-N (1G)'s stage init does its own
switch today, and move Kitty-N (1G) onto it if that removes code.
Chart bytes come from `arcade_songs.json` through a generator (never typed by hand), with a test that each chart
equals the `u19` bytes and that section beats add up.
Placement, in order of preference; measure before choosing and record the numbers:
1. With the stage: each native stage needs at most two extra charts (under 100 bytes). This is what the arcade does.
   Needs free bytes in or beside each stage's loaded data.
2. One block for all 18 (696 bytes plus the lookup) in Game Flow space or a loaded pack child, if a block of that
   size exists without displacing a feature.
If neither fits, stop and report with the measured free space rather than moving another feature.
Checks the generator must assert for every song: `stop_seconds * 60 > first_beat + duration` (the rule in
`docs/PORTING_BAG1.md` section 5), beats <= 432, and the chart's last beat inside the encoded audio.

### 6.4 Audio
- Encode each WAV to standard XA (37.8 kHz stereo, 4-bit, the format of the console's own songs). Resample 44.1 kHz
  to 37.8 kHz (ratio 6/7) with a proper low-pass. No lower rate and no mono (user rule 2026-11-12: nothing more
  lossy than the PS1 releases).
- Encoder: write a small in-repo encoder (XA ADPCM is four filters and a shift search per sound group) with a
  round-trip test against the project's XA decoder, so builds stay reproducible and need no outside binary. Using
  an outside encoder instead needs the user's permission to download it. Pin the generated assets by hash as
  `tools/audio_assets/hamm_level.json` does; the WAVs and ROMs stay untracked inputs.
- Do not trim: keep each recording's full length; the stop time comes from the encoded sector count
  (`ceil(sectors / 18.75)`), not from the arcade's table (Pander's Korean entry says 160 s for a 143.7 s file).
- Levels: set `g_XaVolume` by measurement against the native songs' median, as the ports did
  (`docs/PORTING_BAG1.md` section 5). The arcade's level bytes are only a relative hint.

### 6.5 Track numbers and placement on disc
18 new tracks. Constraints: every track id is a byte in `Song_Table`, the title table and the save tail (id < 256);
`Xa_Play` stops at 224 and takes file = track >> 3, channel = track & 7.

**Chosen direction (section 7 has the measurements): no new files and no growth.** The candidate already has 19
song-length channels that are empty or hold only a short clip. What stops their use is that a channel's own track
number is requested by an ending list. So the engine needs a full **logical track -> (file, channel) map**:
- One byte per logical track (file 5 bits, channel 3 bits), consulted by `Xa_Play` (and `Xa_SeekFile`) in place of
  `track >> 3` / `track & 7`; lengths and levels stay indexed by the logical track. 224 bytes; identity for every
  track that does not move. This replaces the 17-pair list of the unmerged branch `claude/xa-track-remap-25100e`
  (`66eec93`): reuse its decompiled `xa_track_map.c`, its `eligible_physical()`, its audio-hash tool and its gate
  test, but not its pair list (it is full at 17 and this work needs 29 moves).
- RAM lead (verify before relying on it): the 24 ending-file names `\XA\BUST2E01.XA;1` .. `E24` are 432 bytes of
  strings in the executable (file offsets 0x3C3C8.. and 0xFF1F..), read once at boot by the `CdSearchFile` loop.
  Building those names in a loop from one template frees most of that for the map. If that fails, stop and report
  the measured free space.
- The 18 songs take free logical ids below 224 (`tools/xa_extend.py logical`); the 11 clips that move keep their ids
  and get a new map byte. Songs over 152 s (files 019 and 021) go to a 177 s or 181 s channel.
- A logical id that an ending list requests and that is silent today must stay silent: when its own channel
  receives a clip or a song, point that id at a channel that remains empty. List every such id (the branch's
  `eligible_physical()` already finds the requested ones) and test them.
- Moving a clip or adding a song must not change any other channel's bytes: hash every logical track's audio from
  the built image before and after (`tools/xa_audio_hashes.py` on the branch) and gate on it.

### 6.6 Larger `Song_Table`
The table grows from 16 to 34 entries (3 bytes each plus the end key) and gains the chart lookup. Find its new home
first (step 2 below); the save tail already has the slots (16 used of 51: take 16..33, append-only).

## 7. Disc budget (measured 2026-11-18; revised after the user asked whether the disc can be optimized)

Measured from the candidate image with `research/disc_space.py` (output `disc_space.json`) and
`research/disc_budget.py`. Sectors are 2352 bytes; a 74-minute disc holds 333,000, an 80-minute disc 360,000.

**Where the disc goes (Fact).** 319,602 sectors: XA audio 264,936 (83 %), `BUST2.BIN` 44,218, opening movie 9,360,
executable and overhead 1,088. Of the XA sectors only **153,535 carry sound; 111,401 are silence or filler.** An XA
file is 8 channels wide for as long as its longest channel, and the files are badly matched:
- `BUST2E19`, `E21`, `E22` (the extended ending files that hold the ported songs) are 75,752 sectors with 25,497 of
  sound: two or three songs each beside empty channels and 13-second clips.
- `BUST2E01`..`E18`, `E20`, `E23`, `E24` are 68,784 sectors with 34,205 of sound (three to seven clips in eight
  channels; `E20`, `E23`, `E24` hold one clip each).
- 3,121 sounding sectors are exact duplicates of another channel (`E05`/`E06`, `E24`).

**Free song-length channels today (Fact): 19.** Empty: `E19` ch 2, 4; `E21` ch 2, 4; `E22` ch 2, 4, 5, 7. Holding
only a short clip: `BUST2_03` ch 6; `BUST2_04` ch 4, 6; `E19` ch 0, 1, 5, 7; `E21` ch 0, 5, 7; `E22` ch 1. Their
files run 160 to 181 s; the longest arcade song is 153.2 s. The 11 clips (143 to 833 rows) fit empty channels of
the short ending files (73 are empty; with the 150-row guard the 833-row clip fits only `E01` ch 6, the 676-row
one `E02`), so moving them costs nothing either.

| Layout | Disc | Free on 74 min | Free on 80 min |
|---|---|---|---|
| Today | 319,602 | 13,398 | 40,398 |
| 18 arcade songs as three new files (the first plan) | 382,354 | -49,354 | -22,354 |
| **In place: 18 arcade songs in the free channels, clips moved** | **319,602** | 13,398 | 40,398 |
| In place + ending movies (36,698) | 356,300 | -23,300 | 3,700 |
| Regroup: every recording sorted by length, 8 to a file (today's content) | 247,242 | 85,758 | 112,758 |
| Regroup + 18 arcade songs | 295,642 | 37,358 | 64,358 |
| Regroup + 18 arcade songs + ending movies | 332,340 | 660 | 27,660 |
| Regroup + arcade + movies + 8 more 155-second songs | 356,796 | -23,796 | 3,204 |

"Regroup" keeps today's rule that a recording starts at the first row of its file, with 150 guard rows per file.
Letting a recording start at any row (a start row per track) would save about 17,000 more, and sharing the
duplicate clips 3,121; neither is needed for this work.

**Conclusions.** The target is an 80-minute disc (user decision, 2026-11-18): judge every number against 360,000.
- **All 18 arcade songs fit with no growth at all**, losslessly, once the track map of section 6.5 exists. The
  budget no longer blocks the Korean twelve.
- The same map makes the full regroup possible later: about 72,000 sectors back from today's content. With it the
  whole stated scope (18 arcade songs, the ending movies, about 8 more ported songs) fits an 80-minute disc with
  about 3,000 sectors to spare, or about 20,000 with start rows. It does not fit a 74-minute disc.
- The regroup is not part of this work: it re-places every recording and deserves its own task and tests. Build the
  map so that the regroup needs no further engine change (any track to any file and channel).
- Nothing here re-encodes existing audio. Not measured: real-hardware seeking; the image stays the same size, so the
  in-place layout adds no outer-edge risk.
Re-measure the candidate before quoting these numbers again.

## 8. Decompilation owed with this feature (user rule 2026-11-01)

- Vanilla USA BAG2: `Chart_Load` to readable C checked against bytes (it is "Likely" today), the chart record and
  section word layout, the readers of `g_ChartTable`, and the XA file/length/level table code touched by 6.5.
  Annotations with evidence, Ghidra renames, context packs rerun.
- Arcade (separate project, evidence only): the functions and tables of section 2.1 and D1..D4, named.
- Mark all new CE code as new. Handoff lists the retail baseline, the CE baseline, evidence gained and remaining
  binary dependencies separately (CLAUDE.md).

## 9. Order of work

1. Worktree from `candidate-20261110`; rename the branch `claude/arcade-songs-<YYYYMMDD>` before the first commit;
   set `BAG2CE_MAIN` and isolate `BAG2_build/generated` (memory `worktree-build-pinky-env`). Copy
   `notes/arcade_songs_20261118/` into the branch. Commits by ZippyVirus only, no Co-Authored-By line (user rule
   2026-11-18).
2. **Space first**: find homes for the track map (6.5), the larger `Song_Table`, the chart lookup and the chart
   bytes (6.3, 6.6) on measured numbers. Stop and report if nothing fits.
2a. **Track map on its own**: build the logical track -> (file, channel) map with identity contents, prove every
   existing track still plays the same audio (hash gate, Unicorn over all 224 tracks, cold boot with a match, an
   ending and Fever), then move the 11 clips and prove it again. Only then place songs.
3. Datamine D1..D4 (section 4). D1 gates the titles of the six; the rest of the build does not wait for it.
4. Decompile the retail code of section 8.
5. Encoder and its tests (6.4); encode the six; levels.
6. Shared chart switch (6.3) with the six charts; length and level entries; registry entries for the six; titles
   (6.2). Test one stage end to end before repeating: Heat with NEO HEAT is the hardest case (114 -> 146 tempo,
   280 -> 352 beats).
7. Gates, build, runtime matrix (section 10) for the six. Record. This is a complete deliverable on its own.
8. The Korean twelve by the same steps (new groups for the stages that had one song). They no longer wait for a
   budget answer (section 7); they wait only for step 7 to pass.
9. Docs: `docs/ARCADE_TRACKS.md`, `docs/XA_AUDIO_MAP.md`, `docs/PORTING_BAG1.md` (song titles table and the
   shared chart switch), `notes/OPTIONS_TWEAKS_IMPLEMENTATION.md`, `patches/manifest.json`, handoff from
   `docs/TASK_HANDOFF_TEMPLATE.md`.

## 10. Tests and gates

- Unit: chart generator (bytes equal `u19`, sums, the stop-time rule), registry validation with the new groups and
  slots, title packing in both bands and on the select page, encoder round trip, track id -> audio hash on the
  built image, the chart switch executed on the R3000 model (`tools/r3000_machine.py`) for every track including
  tracks without their own chart. Everything through `ce_build.py` and `tools/check_port_compatibility.py`; no
  invariant weakened, no gate skipped.
- Runtime (own DuckStation instance and task memory card, cold boots, real pad input, persistent card never
  mounted): for each new song forced by its weight, log first beat against the audio, the beat counter at the last
  section, result entry, the title in the intro, and the stage's camera and events through the end of the song
  (songs both shorter and longer than native). Fever during an arcade song. One-player campaign, VS, Practice,
  Dance View, Retry. `after_first_play`: not offered on a fresh save, offered after one play, offered at once
  when the bar was set. SOUNDTRACK select: every new group lit, lists scroll (four-entry lists exist now), Square
  preview plays the right recording, weights save and reload.
- State plainly what was not tested.

## 11. Integration

Merge into local `candidate-20261110`, live Studio import under the Ghidra lock, export, candidate rebuild, cold
boot, record. No push and no publish unless the user asks.

## 12. Left for the user

1. **Disc target: decided.** The user set an 80-minute disc (360,000 sectors) as the project's target on
   2026-11-18. All 18 songs fit today's disc size with the track map, so nothing is cut. Still open: whether the
   full regroup of the audio (needed for the rest of the project scope, not for this work) is scheduled as its own
   task after this one.
2. **Titles of the two Korean songs without a strip** and whether Korean titles stay in Hangul (the arcade's own
   strips) or are romanized.
3. **Two arcade songs on one stage**: 25 % each (this plan) or 25 % together.
4. Confirm that **Unknown** is shown in the alternates' mixed-case style like its five siblings.
