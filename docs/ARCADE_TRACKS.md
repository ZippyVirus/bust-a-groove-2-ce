# ARCADE_TRACKS.md: arcade music and how many tracks the CE disc can hold

Started 2026-10-16. Tags as in RESEARCH.md: **Confirmed**, **Likely**, **Unknown**.
Goal: add the 18 arcade-only tracks to the USA CE build.

**2026-10-22 update:** Sections 1-5 are the earlier research snapshot. See
section 6 for the measured current disc budget, corrected raw-byte accounting,
and the current Frida audio implementation. Chart discovery and Frida porting
have progressed since the original "Unknown" entries below.

## 1. The arcade version (MAME set `bam2`)
- Hardware: Sony **ZN-1** (PlayStation-based: same CPU, GPU and SPU) + an IDE hard disk (Quantum Fireball CR 4.3 GB)
  + 40 MB of banked mask ROM + a 2 MB flash program ROM (`u19`). MAME lists it as "Bust a Move 2 - Dance Tengoku Mix
  (HDD Japanese ROM ver. 1999/07/17)", Metro / Enix / Namco, and marks it **not working**. **Confirmed** (MAME `src/mame/sony/zn.cpp`)
- `bam2.chd` = the hard disk: one FAT32 partition (LBA 63), root directory only, files `000.4`-`038.4`. **Confirmed**
- Each file is raw **16-bit stereo 44.1 kHz PCM**, with the track stored **4 times back to back** (that is the ".4").
  The 4 copies are byte-identical. **Confirmed** (hash of each quarter). Music plays from the disk through its own DAC
  (TC9293), not through XA.
- The ROMs use the **console formats**: DFS_, SEDT, pBAV, TIM, models. Most blocks are byte-identical to the JPN
  BUST2.BIN: character models and textures, sound banks, and all **15 stage blocks** (= JPN 197-211). So there are no new stages.
  **Confirmed** (hash match).
- `u19` contains original development filenames the console disc lacks: `dfs1\title.dfs`, `option.dfs`, `select*.dfs`,
  `ending.dfs`, `END_HEAT\EPHEAT01.DFS`... (per-character ending files), `STR\BM2OP*.BS` / `BG2OP*.BS` (intro frames). **Confirmed**

## 2. Arcade track map
One copy each, exported by `tools\bam2hdd.py` to `BAG2_decoded\ARCADE_HDD\NNN.wav` (852 MB, 39 files).
Identity is from matching lengths against the console XA tracks (**Likely**) and still needs listening.

| Files | Length (one copy) | Likely content |
|---|---|---|
| 000, 025 | 4.5 s, 3 s | short jingles / voice |
| 001 | 260 s | title theme (console title themes are 264.5 s) |
| 002, 003 | 98.7 s each | ? (menu music?) |
| **004-015** | 134-175 s | **the 12 console character themes**: lengths line up with JPN BUST2_01/02 (e.g. 010 = 181 s ≈ Kitty-N 181.1 s, 011 = 164 s = Pander 164.0 s, 005 = 146 s = Capoeira 146.0 s) |
| 016 | 42.6 s | Fever Time (console: 44.4 s) |
| 017 | 171 s | credits theme (console: 177 s) |
| 018 | 32 s | ? |
| **019-024** | 120-153 s | **arcade-only (6)** |
| **026-037** | 128-147 s | **arcade-only (12)** |
| 038 | silent | — |

**019-024 + 026-037 = 18 tracks**, matching the 18 new arcade tracks. Total running time ≈ **2,493 s (41.6 min)**:
019 153.0, 020 134.7, 021 153.1, 022 145.8, 023 149.7, 024 119.7, 026 147.0, 027 136.8, 028 145.7, 029 129.9,
030 137.0, 031 128.1, 032 129.7, 033 143.7, 034 131.9, 035 135.1, 036 138.7, 037 133.5 (seconds, trailing silence trimmed).

### Arcade-only gameplay data (lead, **Likely** / **Unknown**)
At banked-ROM offsets `0x400000`-`0x9B2BC8` there are **18 animation blocks** in the console's dance format
(same header as sub-block 1 of the console model+dance entries, e.g. `98 07 00 00 1C 00 00 00 35 00 02 13 ...`).
Only 2 of the 18 are byte-identical to a JPN block. Everything else in the ROM that is shared with the console matches
exactly, so these are **likely new choreography**, possibly for the 18 new tracks. Which song each one belongs to,
and where the arcade keeps its button charts, is **Unknown** (needs RE of `u19`; MAME does not run the game).
**Correction (2026-11-18, section 7):** the 18 songs do not use new dance blocks. Each has a chart in the console's own
format inside the stage overlays in `u19`, and the stage's own dancing follows it. MAME runs the game (section 7).

## 3. Console limits for adding tracks (USA CE)

### 3a. Disc space: not the bottleneck **Confirmed** (arithmetic)
- USA image: 260,379 sectors (2352 bytes). A 74-min CD-R holds 333,000, an 80-min one 360,000.
  Free: **72,621** (74 min) or **99,621** (80 min). `DUMMY.BIN` (13,500 sectors of padding) could be dropped for more.
- XA at 37.8 kHz stereo uses 1 sector in 8: **18.75 sectors per second per track**. An XA file lasts as long as its
  longest channel, so pack tracks of similar length together.
- The 18 tracks in 3 new files (8 + 8 + 2), sorted by length: 153.1 s → 22,965, 137.0 s → 20,550, 128.1 s → 19,215,
  **≈ 62,700 sectors (~147.5 MB of raw BIN space)**. That fits a 74-min disc with ~9,900 sectors to spare. A third file with 6 more channels of
  ≤128 s would add capacity at no extra cost.
- Possible free slots on the disc already: USA BUST2_03 ch1/3/6 and BUST2_04 ch0-3/5 hold **9 copies of Fever Time**
  (≈177-181 s slots). If the game never plays those copies, 8 of them could take new tracks with no growth of the disc.
  Whether they are played: **Unknown** (breakpoint on XA play `0x80035760` and log track numbers).
- Rough ceiling by space alone (2.5-min tracks, packed well): ~25 extra tracks on 74 min, ~30 without DUMMY.BIN;
  ~35 / ~40 on 80 min. Encoding at 18.9 kHz would double this, at an audible quality loss.

### 3b. XA track numbering: solvable, needs code **Confirmed** (static) / **Likely**
- Track number = file × 8 + channel. USA exe: 4 files, `slti s1,32` at `0x80035774`; length (u16) and volume (u8)
  tables of 32 entries. JPN: 28 files, limit 224.
- `patches/ending_xa_tables.patch` (untested) already gives the US exe the Japanese 28-file / 224-track layout. All 224
  slots then belong to BUST2_01-04 + BUST2E01-24 (103 ending clips, many empty channels in short files).
- New tracks need **new XA files** (or free channels, see 3a): +1 name string, +1 file position (4 bytes) per file,
  and +3 bytes per track (length + volume), plus raising the two counts (lookup loop `0x8003567C`, limit `0x80035774`).
  Memory cost is under 100 bytes per file. **Confirmed** (from the patch's table layout)
- 3 new files → **31 files / 248 tracks**. If any table or music list stores the track number as a **byte**, the hard
  ceiling is **256 tracks = 32 files** (4 beyond the Japanese layout: 32 new slots, still enough for 18). The width of the
  track number in the song-selection code is **Unknown**.

### 3c. The real limit: each song is tied to a character **Confirmed** (static) / **Unknown**
- The console has no song list. The song, stage and dance follow a **character / stage number**: stage table
  `0x80056958` has 13 u16 slots (0-11 characters, 12 credits studio), hidden characters 12-17 reuse stages via
  `0x80052E14`, and the character → XA track choice lives in the code overlays (ASSIGNMENTS A2, still open).
- The **button chart and dance timing per song**: location **Unknown**. Ruled out: SEDT blocks are sound banks
  (VAB headers + samples, **Confirmed** 2026-10-16), so the charts are probably in the character or stage DBI_ overlays.
- So a new track can be used in three ways, in rising difficulty:
  1. **Swap the audio of an existing song**, like the soundtrack variants do for the JP themes (2026-11-18: weighted per
     scene by Options > SOUND OPTION > SOUNDTRACK, `tools/soundtrack_songs.json`; earlier `soundtrack_select.patch`). Only works if the
     new track has the same tempo and structure as the chart it replaces (remixes of a theme might; new songs won't).
  2. **Menu / title / attract music**: no chart needed. Only the XA work in 3b.
  3. **A new playable song**: needs a chart, dance animations synced to it, a stage (reuse one of the 15), a way to
     pick it (new selection code, since the game picks by opponent), and save bits for unlocks. The 18 arcade-only
     dance blocks (section 2) may cover the animations if they turn out to belong to these songs.

### 3d. Other limits
- **RAM** (2 MB): music streams from disc, so track count costs only table bytes. New gameplay data is loaded per stage
  into existing buffers (overlays at `0x801CC510`, `0x801D3B64`, `0x801DB1B8`), so a new song's data must fit the
  size of what it replaces. Exe code space is tight: CE patches already reuse dead library code.
- **BUST2.BIN**: entry count is a u32 and entries are addressed by number, so new entries can be appended (the
  tables that point at them must be extended or patched).
- **Audio conversion**: arcade PCM is 44.1 kHz 16-bit; XA needs 37.8 kHz 4-bit ADPCM (lossy but standard). Needs an XA
  encoder (e.g. psxavenc) plus a step that interleaves 8 channels into one file; `mkpsxiso` then builds the disc.

## 4. Answer
- **Disc space and XA numbering allow all 18 tracks** (≈147.5 raw MB as 3 new XA files; or fewer if the Fever Time copies are
  unused). With the 224-track patch as a base, extending to 31-32 files is a small table change.
- **The practical limit is gameplay data.** Every playable song needs a chart and synced dances. The console's chart
  location is still unknown, and the console has no song select. Until that is solved, the 18 tracks can only be
  used as menu music or as same-tempo replacements.

## 5. Next steps
1. Listen to `BAG2_decoded\ARCADE_HDD\019-024, 026-037.wav` and name them; confirm 004-015 = the 12 themes.
2. DuckStation: log XA track numbers through a full game (are the Fever Time copies ever played?).
3. Finish ASSIGNMENTS A2: the overlay code that maps character → XA track (and its data width).
4. Find the console chart data (diff the character / stage overlays' data sections; watch RAM during play).
5. Arcade `u19`: find the code that loads the 18 dance blocks to learn which song each belongs to.

## 6. Current audio implementation and disc budget (2026-10-22)

### What has actually been added

- The four US/JP theme choices select recordings already present on the USA
  disc. They do not require adding audio files. Since 2026-11-18 they are soundtrack variant groups
  (`tools/soundtrack_songs.json`) weighted in Options > SOUND OPTION > SOUNDTRACK and rolled once per scene; an
  arcade track added later joins its stage's group (optional `share` / `after_first_play`). `Song_Table` (resident
  picker table, 3 bytes an entry after the picker at 8004BEB4) has room for about three more entries; the arcade set
  needs a larger home.
- Frida's song is copied from BAG1 `DANCEXA1.XA` channel 2 into an otherwise
  unused playback slot: BAG2 `BUST2_04.XA` channel 5, track 29. This replaces
  a duplicate Fever recording and filler, without increasing the file length.
  The generator adjusts channel IDs and checksums, redirects playback while
  her stage is installed, and updates the track-length table. See
  `tools/build_frida_xa.py`. Her chart and stage/dance code are separate port
  work; audio insertion alone does not make a new playable song.
- The 18 arcade songs are extracted research assets, not 18 integrated
  playable CE stages. They need XA encoding and gameplay integration. Their
  identities remain subject to the earlier listening/mapping caveats.

### Measured budget and estimates

Reproduce with `python notes/disc_music_budget.py`. It reads the published BIN
and lengths of the 18 extracted WAVs; it does not build or modify assets.
MB here means decimal **raw BIN bytes**, 2352 bytes per sector.

| Content / limit | Sectors | Raw MB |
|---|---:|---:|
| Current published CE | 261,344 | 614.681 |
| 18 candidate arcade songs, three new 8-slot XA files | +62,752 | +147.593 |
| Projected sum, audio only | 324,096 | 762.274 |
| Nominal 74-minute capacity | 333,000 | 783.216 |
| Nominal 80-minute capacity | 360,000 | 846.720 |

The projection excludes added charts, models, textures, stage code, directory
growth, mastering alignment, and a safety margin. It is not a built image.
Those 18 WAVs total 41.555 minutes; at stereo 37.8 kHz 4-bit XA the audio stream
uses 18.75 sectors/second. The game's eight-slot, double-speed interleave
allocates each file according to its longest channel. Similar-length grouping
reduces filler. The final group has six unused slots, which could accommodate
six additional songs up to about 128 seconds without further XA-file growth.

An 80-minute disc's "700 MB" label describes ordinary data capacity, not a
700,000,000-byte ceiling on a raw BIN. Nominal raw capacity is calculated as
80 * 60 * 75 * 2352. This is a media budget, not a promise of compatibility on
every PlayStation drive. Sony's older mastering guidance was more conservative
and warns about seeking near the outer edge; see sources below.

`DUMMY.BIN` accounts for 13,500 sectors: 27.648 MB of ordinary file data,
31.752 MB of raw disc space. Reclaiming that filler is a candidate optimization,
not yet implemented or validated. Repacking verified-unused XA slots is
another candidate; do not overwrite channels merely because recordings match.

There is no completed budget for all BAG1 characters/stages/music plus the
arcade additions. Copying whole source XA files wastes space on duplicate
music and filler. A single-disc edition may be practical with selective
repacking; the complete asset inventory must establish that first.

### Hardware-focused edition proposal

Keep a full edition and a single-disc hardware profile if the complete content
set exceeds the chosen sector budget. First reclaim verified filler and
duplicate storage without removing content. If necessary, offer a selected
soundtrack set, fewer optional videos/ending audio, or themed disc editions.
Keep the standard stereo rate initially; 18.9 kHz is a later quality tradeoff,
not a necessary first step. The current pipeline has no lite profile yet.

Music streams from CD; adding songs mostly consumes disc space and lookup
table entries, rather than retaining every song in the PS1's 2 MB RAM.
Loaded charts, stage/character code, models/textures, CPU/GPU time, and drive
seek/streaming behavior impose separate limits. Disc fit and emulator success
do not establish real-hardware compatibility. No console/burn tests were
performed for this budget audit.

Sources:
- Sony SCEE Developer's Guide 2.9, sections 3.2.1-3.2.3:
  https://psx.arthus.net/sdk/Psy-Q/DOCS/TECHNOTE/scee_dev.pdf
- CD-R manufacturer specification, 700 MB / 80 minutes:
  https://www.verbatim.com/en/cd/products/97488-cd-r-80min-700mb-52x-50pk-wrap?country=US
- Existing port implementation: `tools/build_frida_xa.py`,
  `notes/FRIDA_PORT_RESEARCH.md`, `notes/FRIDA_MOVES.md`.

## 7. The 18 arcade songs: datamine results (2026-11-18)

Plan and full tables: `notes/arcade_songs_20261118/PLAN.md` (sections 2 and 4) and `arcade_songs.json`. Implementation:
`notes/arcade_songs_20261118/HANDOFF.md`.

**What a song is (Fact).** The arcade keeps the console's XA track ids (0..11 character songs, 16 + c the alternate
"NEO" of character c). Per song it changes only the hard-disk file (`80069C10`), the stop time (`80069C90`), the level
(`80069D10`) and the chart pointer (`8005E390`, [JP main, JP NEO, KR main, KR NEO][16]). Each chart is in the console's
`Chart_Load` format: the arcade's main charts equal the console's except for the first beat and length, a few frames
apart (`tools/test_song_charts.py`). Files 019-024 are the six alternates (NEO BIO, COMET, HEAT, KELLY, ROBOZ, SHORTY),
026-037 the Korean songs in slot order. File 025 is the Korean title jingle.

**D1, titles (Fact, runtime).** MAME `bam2` (bundled 0.274) driven by `research/mame_drive.lua`, with private copies of
cfg, nvram and the CHD diff and the service DIP switch off: coin, start, then the cursor walked over the arcade's
**Stage Select**. For the highlighted stage it lists two songs: the note (Rhythm) button plays the first one and the J
(Jammer) button the second. Screenshots: `notes/arcade_songs_20261118/runtime/d1_english/` and `d1_korean/`.

| Stage | English/Japan cabinet | Korea cabinet |
|---|---|---|
| Heat | **Dragon Breaker** (NEO HEAT, 021) / THE HEAT IS ON | 많이많이 / THE HEAT IS ON |
| Strike | HERE COMES TROUBLE | 우리는 / HERE COMES TROUBLE |
| Comet | MAGIC TOWER / **BLADE** (NEO COMET, 020) | DOC와 춤을 / MAGIC TOWER |
| Tsutomu | GOT TO BE HAPPY | 여름 이야기 / GOT TO BE HAPPY |
| Kelly | **Debt Girl** (NEO KELLY, 022) / MOON LIGHT PARTY | 그래 |
| Shorty | HIZASHINO OKUNO HAPPY HEART / **Cookie Cookie** (NEO SHORTY, 024) | 3!4! |
| Kitty-N | HELLO! KETTY-N | 이브의 경고 |
| Hiro | LET THE MUSIC TAKE CONTROL | LOVE IS / LET THE MUSIC TAKE CONTROL |
| Bi-O | **Over Shade** (NEO BIO, 019) / ZOMBIE HOPPER | We Are The Future |
| Capoeira | ALLEGRETTO BREAK | 행복 / ALLEGRETTO BREAK |

Pander's and Robo-Z's stages are not on the arcade's Stage Select, so their songs never get a strip: the sixth alternate,
NEO ROBOZ (023), is the wiki's unnamed song ("Unknown"), and Pander's and Robo-Z's Korean songs (033, 034) have no title
in the ROM. The Korean strip archive is in stage order (Pander and Robo-Z skipped); the Japan/English one is not.
Titles used for those two (2026-11-19): Pander's **맨발의 청춘** (user), Robo-Z's **현명한 선택** (the wiki's remaining Korean
title; confirmed by the user), lettered in Hangul by `tools/arcade_lettering.py` HangulLettering. All twelve Korean songs are offered in BAG2CE since
2026-11-19 (SOUNDTRACK default weight 25, the originals 100; offered after the stage's first play).

**D3, text (Fact).** A Shift-JIS and EUC-KR sweep of the cold-boot RAM, `u19` and `u20`
(`research/text_sweep.py`, output `text_sweep.txt`) finds no song, artist or composer text: every hit is a mirror-symmetric
numeric table read as text. The staff roll credits the console's music director only. No composer is named anywhere.

**D4, regions (Fact / Likely).** The cabinet region is DIP switch `:DSW Region` (mask 12): 0 English, 4 Japanese (2),
8 Korean, 12 Japanese (MAME's own settings, read by the driver script). English and Japanese show the alternates, Korean
the Korean songs (runtime above). The region byte 8007F5A1 and the mode byte 8007F538 are written together at
80045990..80045A30 (four store pairs) and read by the play, stop and level code (80045BF0.., 80045D38..) and the sound
test (8003DF38..). **Likely** that block maps the DIP setting to (mode, region); 800723D8, the file-set byte (in mode 1
the play code adds 39 * it to the file number), is written at 8001ADA0 / 8001B288 / 8001C380. Not decompiled further.

**D2, per-song differences.** The four tables above are what the play (80045BB8), stop check (80045F00), level
(8004603C) and sound-test (8003DEE0) code read by song; the three per-stage pointer tables (80065768 / 8006579C /
800657D0) are indexed by stage only. Not decompiled in a separate Ghidra project (the plan's suggestion); the runtime
stage select and the port's own runtime tests stand in for it. Recorded as owed.

