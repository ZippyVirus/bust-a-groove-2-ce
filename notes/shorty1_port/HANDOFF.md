# Shorty (BAG1) / "Shorty (1G)" port: handoff (2026-11-09)

Task (user, 2026-11-08): "Port Shorty and her stage from BAG1 to BAG2CE. Use Shorty from BAG2 as a base for her port.
Port the character from the US version. Port both the US and JP version of her song, with the US being her default.
For the soundtrack select menu, you may add a paging feature ... her selection will say Shorty (1G)". Stage picture
supplied (`tools/assets/shorty1/stage_preview.png`, 500x320, git-ignored: add with `-f`). User decisions 2026-11-09:
the SOUNDTRACK arrows are the Controller Remap selector arrows; SOUNDTRACK opens with the cursor on the PAGE row.

Worktree `C:/workspace/shorty1-port-20261109`, branch `claude/shorty1-port-20261109`, base main 6b29ef1. **Not
integrated** (canonical Studio untouched; the Studio edits are in this branch's `patches/ghidra/edits.json` through
`shorty1_studio.py --offline`), not merged, not pushed, not published. Emulator: task-owned DuckStation copy in the
session scratchpad (`ds_shorty1`), MCP 127.0.0.1:2373, PID 73824, private card copy `BAG2CE_shorty1.mcd`. 2346 was never
driven.

## What was built

| Piece | Where |
|---|---|
| Roster id 34 on BAG2 Shorty (template 5), rows 592..599, stage 21 after Shorty's stage 5 in the ring, pool entry [5, 34], `template_branches` | `tools/bag1_ports.json` |
| CSS: Shorty's variants 03/04 (already declared, `port:Shorty (BAG1)`), stage 21 with the 1st Groove label (counterpart 5), preview at row 212 800EA000 | `tools/select_variants.json`, `select_variants.py` (`SHORTY1_PREVIEW`) |
| Character assets (USA BAG1): model, costume-2 model (geometry and both TIMs differ), Columbo (child 2), 101-slot clips (BAG2 Shorty donors), SFX 0x1500.. -> 0x2900.., name calls 0x2050/0x2051, Fever a/b/a, BAG1 commands, HUD label = BAG2's SHORTY lettering | `tools/shorty1_assets.py`, C in `decomp/shorty1/assets` (`shorty1_asset_export.py`, round trip OK) |
| Overlay: BAG1 Shorty's routines in C on BAG2 Shorty's layout (DEAD-range placement); attack = candy waves dropped on the opponent; blinks; pigtail spring; Columbo's node map | `decomp/shorty1/overlay`, `tools/shorty1_overlay.py`, `OVERLAY.md` |
| Template branches: roster slots take their template's id-specific executable branches (pose/hair, companion creation, companion requests) through a 32-byte table in freed words of `Actor_RequestClip` | `tools/roster_template_branches.py`, `tools/roster.py`, `decomp/main_executable/readable/template_branches.c`, `TEMPLATE_BRANCHES.md` |
| Stage ST_SYOW relocated (USA), 18 field rewrites, 13 texture records, switch table, private 80036AE8 copy | `tools/shorty1_stage.py`, `STAGE.md`, `tools/bag1_stage_research.py` (generic research tool) |
| Songs: USA BAG1 DANCEXA1 ch 5 -> XA track 200 (default), JP -> track 203, both in BUST2E22 (grown 3,008 -> 23,256 sectors), durations 156 / 152, levels 237 / 255 | `tools/xa_extend.py`, `tools/build_shorty1.py`, `tools/shorty1_studio.song_edits`, `SONGS.md` |
| TWEAKS > SOUNDTRACK pages: PAGE row, Controller Remap arrows, 4 songs a page, rows from the registry; SHORTY (1G) on save +0x3B bit 1 | `tools/options_menus/soundtrack_ports.c`, `soundtrack_pages.py`, `soundtrack_rows.py`, `shorty1_studio.options_edits`, `SOUNDTRACK.md` |
| Gate | `test_shorty1_port`, `test_shorty1_overlay`, `test_shorty1_stage`, `test_soundtrack_pages`, `test_xa_extend`, `test_roster_template_branches` in `check_port_compatibility.py`; entries in `test_port_identity`, `test_ported_end_shots` |
| Docs | `docs/PORTING_BAG1.md`: one-page "Current port recipe" at the top, Shorty section before s7a |

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/shorty1` (`build/build6.log`): gate
**479 of 480 OK**; the one failure is `test_stage_ring_places_ports_before_random` (RANDOM slot 20): the ring grew, and
`SelectCursors_Setup`'s compiled `li` needs `python tools/ce_c.py build` with Studio open, which is an integration step.
Image `BAG2_build/tests/shorty1/BAG2CE_USA.bin`, sha256 `60d9262a14fa6ac4fee5e1f2f9b0cb3f8d5fd858943356d6fcd399a0752ee9a8`, 296,465 sectors.

Test-base mirrors (restore before integration, `TEST_BASE_MIRRORED.txt`): the SOUNDTRACK note in
`decomp/options/readable/ce_pages.c` is held back in `build/ce_pages_note.patch` (a C receipt input);
`tools/options_menus/remap_policy.h` is LF and assume-unchanged in this index (timing receipt).

## Runtime (cold boots, port 2373, `runtime/shorty_rt.py`, results `runtime/*_results.json`, `run*.log`, shots `runtime/shots`)

| Mode | Result |
|---|---|
| soundtrack: opens on page 1 / PAGE row; wrap on both pages; arm, page both ways with arrows; SHORTY (1G) JP in +0x3B bit 1 (Kelly's bit kept); back to US; reopen on page 1 | PASS 19/19 (4:3) |
| rosterdebug: Debug Stage Select, P1 Shorty (1G) 03 v CPU Comet on stage 21 | PASS: slot 25 bound to id 34, name SHORTY, marker 0x95, **track 200** |
| jpsong: SOUNDTRACK JP, then the same match | PASS: **track 203** |
| rostervs / roster1p / rostercpu / rostermirror / rosterretry / rosterpractice | PASS |
| bisect: native Shorty on stage 21; Shorty (1G) on Heat's stage 0 | PASS |
| rosterfull: whole match P1 CPU 80 v CPU Comet on stage 21 | PASS: end of match; 35..43 of her clips; attack clip 74; anchors x -444..483, z -363..421 (one garbage sample at t=3.8 s before the actor initialised) |
| attack: breakpoint on her attack wrapper, 200 frames stepped | PASS: event 1 ran; candy waves fall on Comet, bounce and fade (`shots/attack_sheet.png`); dodged in that run |
| natives (template-branch regression): BAG2 Shorty, Pander, Kitty-N, Capoeira, Chichi & Sally | PASS: all dance; companions 0x20C / 0x206 / none / 0x20A / 0x20E as retail |
| companion: Columbo companion for her slot | PASS: g_actor[0][1] = 0x20C; CPU never chose clip 46 (4 matches) |
| force46: forced clip 46 (Columbo release) | Columbo came on but hung at shoulder height (anchor vs frame translation, TEMPLATE_BRANCHES.md s5): **release gated off** (`COLUMBO_RELEASE 0`), he stays on her body |
| hair (`runtime/hair.py`): her hair spring entry (P1 overlay +0x396C) through the template branch | PASS: entered 30 times in 31 frames (P2 Comet has no id-5 branch), node 13 (left pigtail) changed after posing 3/3; the swing itself not judged by eye |
| build 6 rerun: rosterdebug, jpsong, rostervs, roster1p, natives; force46 with the release gated | PASS; forced clip 46 leaves Columbo inactive and on her body |

Candy size: the C matches BAG1 80036AE8 exactly, and BAG1's demo has the same GTE H (384) and similar depths (SZ
3,700..4,500 v BAG2 3,700), so BAG2 draws them at BAG1's size: large wrapped sweets. No BAG1 Shorty attack was
captured side by side.

## Not done / not verified

- **Integration**: `shorty1_studio.py --apply` under the Studio lock, `ce_c.py build` (ring `li`, the held-back
  ce_pages.c note), candidate build, candidate cold boots. Kelly's `kelly1_studio.py` no longer compiles the row-5 C
  (superseded by the pages; its song/glyph edits are unchanged).
- Columbo's jump-off (gated off, above); BAG1's mode/level conditions on it have no known BAG2 twin.
- **Nobody listened**: songs, levels (237 / 255 from RMS; the JP song stays ~2.5 dB under the native median), voices,
  Bi-O's ending (track 201) from the grown BUST2E22.
- SOUNDTRACK in CE widescreen; card save of +0x3B bit 1 (RAM only tested).
- Stage: hype 1/2, Fever, win/lose shots not checked on screen; no side-by-side with BAG1; texture 12 is 0x0.
- Kelly (1G) likely misses her own executable-called routine (BAG1 80031100 -> 801DB5A0) and her template-4 pose branch:
  outside this task (`template_branches` is not enabled for her).
- Ending (credits-only for roster ids), Dance View, 2 human players, hardware.
- Pre-existing, unrelated: `test_select_variants` fails 3 tests on main (not in the gate); `tools/font_assets/
  ending_msgothic/atlas.png` is git-ignored although `ending_subtitles.py` says it is committed (regenerated here,
  deterministic, added with `-f`).
