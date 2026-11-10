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
- **Nobody listened**: songs, levels (237 / 255 from RMS; the JP song stays ~2.5 dB under the native median), voices.
- SOUNDTRACK in CE widescreen.
- Stage: no side-by-side with BAG1 yet (s Continue here); win/lose shots not looked at separately; texture 12 is 0x0.
- Kelly (1G) likely misses her own executable-called routine (BAG1 80031100 -> 801DB5A0) and her template-4 pose branch:
  outside this task (`template_branches` is not enabled for her).
- Ending (credits-only for roster ids), Dance View, 2 human players, hardware.
- Pre-existing, unrelated: `test_select_variants` fails 3 tests on main (not in the gate); `tools/font_assets/
  ending_msgothic/atlas.png` is git-ignored although `ending_subtitles.py` says it is committed (regenerated here,
  deterministic, added with `-f`).

## Follow-up tests (2026-11-10, same image, port 2373; this session's emulator PID 24908)

| Item | Result |
|---|---|
| Card save of SHORTY (1G) JP (`runtime/card.py`, `nav.py`) | PASS: SOUNDTRACK JP -> OPTIONS > MEMORY CARD > SAVE DATA > YES ("SAVE OK") -> cold boot reads g_Save+0x3B = 0x2. The save writes card offsets 0x223B / 0x233B (+0x3B of both save copies) and their checksums 0x22FF / 0x23FF, nothing else |
| Bi-O's ending music from the grown BUST2E22 (`shorty_rt.py endingxa`) | PASS: DEBUG > ENDING VIEWER Bi-O plays the backstory themes in turn; track 201 played at 2:03..2:20 with the CD at LBA 246,148..248,402, inside BUST2E22 (LBA 245,990..269,246; its original 3,008 sectors end at 248,998), then the next theme (57) |
| Her stage's crowd / hype and Fever (`shorty_rt.py crowd`) | PASS: hype byte 801DB8B8 0 -> 1 -> 2 at P1 scores 3,810 / 7,650 / 18,700 (forced in RAM, 8005FBE8); hype 1 flying sweets/cans, hype 2 lollipops, candies and the bouncing snowman (`shots/crowd_sheet.png`); g_FeverMode on at 0:47 in state 15, Fever solo after YOU WIN on her stage |

**Pitfall found (fixed for this copy):** the DuckStation copy was cloned from another task's runtime whose
`gamesettings/SLUS-01159.ini` points card 1 at the **persistent** `BAG2_build/memorycards/BAG2CE.mcd`, overriding
`settings.ini`. The first save test therefore wrote SHORTY (1G) JP to the persistent card (09:48:12); it was reverted
in game (US + SAVE DATA from the data just loaded, 09:51:25), and the diff of the revert is exactly the 4 bytes above,
so the persistent card is back to its prior content. The copy's per-game file now names the private card. Every
earlier run here was read-only on the card. Other tasks' runtimes (2348..2350) carry the same per-game override.

## Continue here (for the next LLM)

1. **BAG1 side-by-side of her stage**: not done. `runtime/bag1nav.py boot` boots `roms/Bust A Groove (USA)` on 2373;
   then `bag1nav.py NAME key ...` taps keys and saves `shots/NAME.png` (no BAG1 RAM map: navigate by screenshots to a
   1P/VS match as Shorty on her stage) and compare with `shots/crowd_*` / `rosterdebug_*` (hype 0/1/2, intro camera).
   Shut the game down (`shutdown_system`) before any rebuild: a mounted image blocks mkpsxiso.
2. **Kelly (1G) template-4 branch**: unfinished. WIP patch `notes/shorty1_port/kelly1_template_wip.patch` (applies
   cleanly: `git apply`) from a stopped sub-task: edits `tools/kelly1_overlay.py`, `tools/test_kelly1_overlay.py`, new
   `decomp/kelly1/overlay/kelly1_hair.c`; unreviewed, tests not run. Goal: BAG2's pose selector 8002C0EC sends id 4 to
   8002C128, which calls her overlay at +0x3AEC (801CFFFC / 801D7650) **instead of** the generic pose; Kelly (1G)'s
   kelly1_attack.c code sits there, so `template_branches` must not be enabled for her until +0x3AEC is a real entry.
   BAG1's executable also calls 801DB5A0 for id 4 at 80031100 (BAG1 Kelly's overlay; OVERLAY.md's "never entered"
   claim for 801DAAA8..801DB7F4 is wrong for it). Decompile both (BAG2 Kelly's +0x3AEC, rows 97/98; BAG1 801DB5A0),
   re-place her effect C around +0x3AEC in `kelly1_overlay.py`, set `"template_branches": true` for Kelly (BAG1) in
   `tools/bag1_ports.json` (CRLF, json.dumps indent=2), update tests and `notes/kelly1_port/OVERLAY.md`, rebuild the
   test image and rerun `shorty_rt.py natives` plus Kelly's own cases (`notes/kelly1_port/runtime/kelly_rt.py`).
3. **Columbo's jump-off** (gated, `COLUMBO_RELEASE 0`): TEMPLATE_BRANCHES.md s5.
4. **Integration** (needs the user's go-ahead): `shorty1_studio.py --apply` under the Studio lock, restore the
   held-back `ce_pages.c` note (`git apply notes/shorty1_port/build/ce_pages_note.patch`), `ce_c.py build` with Studio
   open (RANDOM-slot `li` 19 -> 20), then `ce_build.py build --experiment community` (candidate), cold boots. Another
   session's candidate change (ported-stage lamp bonus, memory note 2026-11-09) is also pending: combine them.
5. Still open: SOUNDTRACK in CE widescreen; listening to both songs; 2 human players; hardware.
