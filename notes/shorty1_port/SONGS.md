# Shorty (1G): songs in an extended ending file (2026-11-09)

First port songs placed in extended BUST2Exx channels (`notes/character_capacity/DESIGN.md` s6 designed it; this
builds it). Nothing here has been built into an image or listened to yet.

## Result

| | USA (default) | JP (SOUNDTRACK alternate) |
|---|---|---|
| source | BAG1 USA `XA/DANCEXA1.XA` ch 5 | BAG1 JP `XA/DANCEXA1.XA` ch 5 |
| audio sectors | 2907 (155.04 s) | 2834 (151.15 s) |
| target | `BUST2E22.XA` ch 0 = **XA track 200** | `BUST2E22.XA` ch 3 = **XA track 203** |
| duration entry (80048CB0 + 2t) | 1 -> **156** (Studio 80048E40) | 1 -> **152** (80048E46) |
| level entry (80048E70 + t) | 165 -> **237** (80048F38) | 165 -> **255** (80048F3B) |
| RMS 10..70 s / peak | -15.01 / -0.04 dBFS | -18.11 / -0.75 dBFS |

Chart: one for both (USA 800513DC[5] = 800511FC, JP 8004D980[5] = 8004D7A0, identical; asserted by
`build_shorty1.song_chart()`): first beat 871, 7953 frames, 292 beats, sections (96,0) (16,1) (16,2) (64,0) (16,2)
(16,1) (16,2) (16,1) + tail (36,0); packed with type 0 -> 3, no intro beats. 871 + 7953 = 8824 < 156 * 60 and
< 152 * 60. Registry record: `stage.track` 200, `stage.alt_track` 203 (both fit the record's u8 fields).

Levels: native median -11.85 dBFS (tracks 0..11, `notes/song_volume_20261026/levels.json`); level =
165 * 10^((median - rms)/20), capped at 255, kept at 165 within 0.5 dB (Kelly's USA case). The JP recording is
6.26 dB below the median, so even at 255 it stays about 2.5 dB quieter. Neither is checked by ear.

## Why BUST2E22 channels 0 and 3

- Eligible channels (`xa_extend.eligible`): silent in the build's copy (ending_themes output), not a track in
  `BAG2_build/generated/ending_themes/report.json`, not channel 2/4/5/7 (the ending music list moves those
  requests by +4/+8 under soundtrack bits), and channel 6 only while channel 2 of the same file is silent (6 is
  the +4 target of 2). `python tools/xa_extend.py channels` lists them: E06..E18 even files ch 3; E19 ch 3/6;
  E20 0/3/6; E21 1/3/6; E22 0/3/6; E23 1/3/6; E24 1/3/6.
- One extension grows a file to 8 x (longest song) sectors whatever its channels hold, so both songs share one
  file. Of the files with two eligible channels among 0/1/3, E22 is the largest (3008 sectors), so the cheapest.
  Its channel 6 (track 206) stays free for a later song of up to 2906 sectors at no further disc cost.
- E22's audio: ch 1 = track 201, Bi-O's backstory (ending 9 requests it at t=6120); ch 5/7 = ending_themes JP
  copies. All keep their sectors and positions. No ending music list (all 18 read) requests 200 or 203.

Note for the capacity table in DESIGN.md s6: with the 2/4/5/7 rule only 3 to 4 channels per ending file can take
a port song, not 7, so "3 extended files x 7 channels" is optimistic; 24 eligible channels exist today (22 after
Shorty), at most 3 per file (E19..E24) and 1 in each even file E06..E18.

## Disc growth

BUST2E22.XA 3008 -> 23256 sectors (**+20,248 sectors**, about 47.6 MB at 2352 B). Current candidate
`BAG2CE_USA.bin` = 275,247 sectors: 74-min CD-R (333,000) free 57,753 -> **37,505 after**; 80-min (360,000)
84,753 -> 64,505.

## Tool and build integration

- `tools/xa_extend.py` (NEW): `extend(data, {channel: sectors})`, `check_extended`, `eligible`, and a generator
  `generate()` that lays every registered port song (`PORT_SONGS` modules' `song_placements()`) on top of the
  ending_themes output (or retail for E24) and writes `BAG2_build/generated/port_songs/<file>` + `report.json`.
  Original sectors keep bytes and positions; the EOF sector moves to the end; new slots copy the file's own
  silent-slot sector (submode 0); song sectors keep payload and own EOF flag, get file/channel bytes and EDC.
- `tools/test_xa_extend.py` (11 tests, pass): synthetic layout, refusals, channel-7 row, policy, Shorty sources,
  one chart, Studio values == measured report, no ending requests 200/203, generated file invariants.
- `tools/build_shorty1.py`: `SONGS`, `song_placements()`, `song_chart()`, `song_report()`
  (`python tools/build_shorty1.py songs`). Its asset part mirrors build_kelly1 and needs shorty1_assets/stage.
- `tools/shorty1_studio.py`: `song_edits(p)` (four guarded Main Executable data edits); `make()` is where the
  SOUNDTRACK/Options part adds its own.

**ce_build.py changes needed (not made; outside this task's files):** in `EXPERIMENTS['community']`,
1. add `'tools/xa_extend.py'` to the generators **after** `'tools/ending_themes.py'` (ending_themes rewrites
   BUST2E01..E23 from retail whenever its inputs change, so port songs must be laid on its output each build);
2. append `('XA/BUST2E22.XA', 'BAG2_build/generated/port_songs/BUST2E22.XA')` after the ending_themes
   comprehension (build.py's `--replace` is a dict, the later entry wins).
Also add `test_xa_extend` to `check_port_compatibility.py`'s suite. ending_themes itself needs no change and need
not be rerun for this: it never reads the port_songs output, and its report/cache stay valid.

## Runtime checks still open

- Track 200 plays on stage 21 by default and 203 with SOUNDTRACK JP; the song ends cleanly (its own EOF-flagged
  last sector, then filler) and the duration entry stops it; listen to both levels.
- Bi-O's ending (DEBUG > ENDING VIEWER, character 9) still plays its backstory clip from the grown E22 (track 201)
  and its JP theme copies.
- The image still fits the chosen CD-R size; mkpsxiso places the larger file (LBA shift of later files only).
