# Kitty-N (BAG1) / "Kitty-N (1G)" port: handoff (2026-11-13)

Task (user, 2026-11-13): "Port Kitty-N from Bust a Groove 1 to BAG2CE. Business as usual, just use the attached image
for her stage select icon. Import both versions of her song." Later the same day: "When complete, build new build with
Hiro 1G merges to candidate" (integrate into `candidate-20261110`, which already holds Hiro (1G), and build).

Worktree `C:/workspace/kittyn1-port-20261113`, branch `claude/kittyn1-port-20261113`, base `candidate-20261110` cb4c108.
Decisions and facts: `PLAN.md`; overlay `OVERLAY.md`; stage `STAGE.md`.

## What was built

| Piece | Where |
|---|---|
| Roster id 36 on BAG2 Kitty-N (template 7), rows 608..615, stage 23 after Kitty-N's stage 7 in the ring, pool entry [7, 36], prop 1, template_branches | `tools/bag1_ports.json` |
| Variants 03/04 (already declared), stage 23 with the 1st Groove label (counterpart 7), preview at row 212 800F0000 from the supplied picture (centre crop to the 500x320 format of every other preview; the 1535x1152 original is kept) | `select_variants.json/.py`, `tools/assets/kittyn1/stage_preview.png` + `stage_preview_source.png` (git-ignored: added with `-f`) |
| USA assets: model, costume-2 model, prop (her boomerang), 101-slot clips, two model TIMs per costume with BAG2's KITTY-N label, SFX 0x19xx -> 0x2Bxx, name calls, Fever a/b/a/b/a (BAG2 Kitty-N's five slots), BAG1 commands (MIX = BAG2 Kitty-N's) | `tools/kittyn1_assets.py`, C in `decomp/kittyn1/assets` (`kittyn1_asset_export.py`, round trip OK) |
| Overlay: BAG1 USA Kitty-N in C, per side (BAG2 Kitty-N's P1 and P2 overlays differ): boomerang attack + glow, ponytail spring (exe-direct pose for id 7), hand codes, blink, parry reflect | `decomp/kittyn1/overlay`, `tools/kittyn1_overlay.py`, `OVERLAY.md` |
| Stage: USA ST_KITY relocated (2 field rewrites), shared camera, Fever/win/lose shots, lamp bonus, both charts, chart choice in its init | `tools/kittyn1_stage.py`, `STAGE.md` |
| Songs: USA "Bust A Groove" track 193 (default), JP "Aozora no Knife" track 195 (SOUNDTRACK page 2 "KITTY-N (1G)", save +0x3B bit 4), BUST2E21 ch 1/3 (24,000 sectors, +21,368); durations 151/152, levels 229/255 | `tools/build_kittyn1.py`, `tools/kittyn1_studio.py`, `xa_extend.PORT_SONGS`, `ce_build.py` (BUST2E21 replacement) |
| Song titles BUST A GROOVE / AOZORA NO KNIFE (lettered; ALT_TRACK 193 -> 195) | `tools/song_title.py`, `decomp/timing_display/song_title_data.h` |
| Gate | `test_kittyn1_port` (15), `test_kittyn1_overlay` (41), `test_kittyn1_stage` (22); entries in `test_port_identity`, `test_ported_end_shots`, `test_stage_bonus_bridge`, `test_port_reflect`, `test_soundtrack_pages` |

## Two charts (new for a port)

The regions' charts differ (USA first beat 870 / 7397 frames, JP 1065 / 7393; same 272 beats and sections). The stage
package carries both (BASE+0x40 USA, BASE+0x80 JP); her stage init (801DB2C0, runs from the scene loader before
Match_Prepare's Chart_Load) stores 801DB238 to 8004F280 when g_AddedStageTrack is 195, else 801DB1F8. roster.c was not
changed: its freed-RAM region ends exactly at 80060360 (zero slack; a header field cost 32 bytes).

**Pitfall found at runtime:** 80052684 (g_AddedStageTrack) is the vacated slot of the moved BaseCharacter table, so the
global relink redirected the init's read to the table's new home (8005F030); the JP song played with the USA chart.
`native_tables.EXCLUDE` now lists her init's lbu (`('Kitty-N (BAG1) - Stage', 0x801DB2D8)`, `kittyn1_stage.TRACK_READ`),
and `test_kittyn1_port.test_shipped_stage_reads_the_track` reads the relinked stage row of the built disc.

## Test build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/kittyn1` (Python 3.14 with numpy/PIL,
`BAG2_MIPS_BIN` = primary toolchain). Image `BAG2_build/tests/kittyn1/BAG2CE_USA.bin`, 295,473 sectors (Hiro's test image
273,150). Gate **638 of 639**; the one failure is `test_stage_ring_places_ports_before_random` (RANDOM slot 22): the ring
grew, `SelectCursors_Setup`'s compiled `li` needs `ce_c.py build` with Studio open (integration), as for Hiro.

Offline Studio staging used for the test build only (not committed; copies in the session scratchpad): her
`kittyn1_studio.py --offline` (durations 80048E32/80048E36, levels 80048F31/80048F33, SOUNDTRACK pages C) and the song
title HUD import through `notes/kittyn1_port/build/timing_offline.py`. At integration: `kittyn1_studio.py --apply` and
`timing_display.py --apply` under the Studio lock, then `ce_c.py build`, then the candidate build.

Worktree pitfalls met: the candidate's receipts hash CRLF working files and this worktree checked out LF
(`build/crlf_receipts.py` mirrors exactly the files whose CRLF form matches a receipt; 38 files, listed in
`build/crlf_mirrored.txt`, restored before the commit); `generated/ghidra/workspace.json` and the git-ignored `roms`
(arcade ROM for the song-title note) must be present; `ce_build.py` replaced only BUST2E22 from `port_songs` (BUST2E21
added).

## Runtime (cold boots, task DuckStation copy `ds_kittyn1`, MCP 127.0.0.1:2382, PID 58088, private card copy)

`runtime/kitty_rt.py` (from Hiro's), logs `runtime/run_*.log`, shots `runtime/shots/`.

| Mode | Result |
|---|---|
| rosterdebug: Debug Stage Select P1 Kitty-N (1G) v CPU on stage 23 | PASS: slot 25 bound to id 36, KITTY-N, marker 0x97, track 193, chart 801DB1F8 (first beat 870), past beat 8; preview with 1st Groove label seen |
| jpsong: SOUNDTRACK KITTY-N (1G) = JP, then debug match | first FAIL (USA chart, relink pitfall above), fixed: PASS track 195, chart 801DB238, first beat 1065 |
| rostervs (as P2), roster1p (ONE PLAYER), rostercpu (campaign CPU rival), rosterretry, rosterpractice, rostermirror | PASS |
| rosterfull: whole match, P1 CPU 80, stage 23 | PASS: to the end and back out (states 33 -> 15 -> 20), 36 clips incl. attack 74; anchors x -495..384, z -985..433 (the first two samples, before her actor existed, read garbage) |
| attack: frame-stepped from 801CFAF0 | PASS: routine ran; boomerang with its pink glow seen in flight (`shots/attack_sheet.png`); this throw was dodged |
| reflect_rt (notes/port_parry_reflect_20261112, 3 matches) | PASS: 4 reflects, pair swapped, counter clip, re-counters, 3 reflected hits landed on her |
| BAG1 USA comparison (`runtime/bag1/b1nav.py`) | the floating, flashing "KITTY NAKAJIMA" lettering in front of the dancers is BAG1's own (`runtime/bag1/shots/b1.png`, `b3.png`) |

## Not done / not verified

- Integration into canonical Studio and the candidate build (next step, user request).
- Nobody listened: both songs, their levels (229 / 255 from RMS), her voices.
- Her second costume on screen; the ponytail spring close up; a landed (not dodged) boomerang against BAG1's (201, 2)
  victim reaction side by side; hype levels 1/2 and Fever forced on her stage; her ending (credits-only for roster ids);
  Dance View; widescreen; hardware.
