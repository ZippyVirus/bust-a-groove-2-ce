# Capoeira (BAG1) / "Capoeira (1G)" port: handoff (2026-11-14)

Task (user, 2026-11-13): "Port Capoeira from BAG1 to BAG2CE. Port both American and Japanese tracks. Use either models"
(stage select picture attached).

Worktree `C:/workspace/capoeira1-port-20261113`, branch `claude/capoeira1-port-20261113`, base `candidate-20261110`
6795ecb (= origin/candidate-20261110). Decisions: `PLAN.md`; overlay `OVERLAY.md`; stage `STAGE.md`.

## What was built

| Piece | Where |
|---|---|
| Roster id 37 on BAG2 Capoeira (template 10), rows 616..623, stage 24 after Capoeira's stage 10 in the ring, pool entry [10, 37], prop 0, template_branches | `tools/bag1_ports.json` |
| Variants 03/04 (already declared), stage 24 with the 1st Groove label (counterpart 10), preview at row 212 800F3000 from the supplied 500x320 picture | `select_variants.json/.py`, `tools/assets/capoeira1/stage_preview.png` (git-ignored: added with `-f`) |
| USA assets: alien model, costume-2 model, 101-slot clips, two model TIMs per costume with BAG2's CAPOEIRA label, SFX 0x1Axx -> 0x2Cxx, name calls (P2's two-bank name SEDT reduced to one bank), Fever a/b x4 (BAG2 Capoeira's eight slots), BAG1 commands (MIX = BAG2 Capoeira's) | `tools/capoeira1_assets.py`, C in `decomp/capoeira1/assets` (`capoeira1_asset_export.py`, round trip OK) |
| Overlay: BAG1 USA Capoeira in C (node map, hand codes 4/5, attack = BAG1's light column on the victim, parry reflect) and **the second alien**: the companion actor (S2 via BRANCH 10) posed by the overlay as BAG1's executable does (HandlerA/HandlerB copy the main's node matrices with BAG1's sideways offset, then draw it) | `decomp/capoeira1/overlay`, `tools/capoeira1_overlay.py`, `OVERLAY.md` |
| S3 template branch keeps the raw id in v1 (BRANCH in at), so a slot on BRANCH 10 skips BAG2's id-10 pair split | `tools/roster_template_branches.py`, `test_roster_template_branches` (+1 test) |
| Stage: USA ST_KAPO relocated (5 field rewrites, one private BAG1 routine, stage sound 0x4A00 -> 0x5000, BAG1 director phase mapped to the shared camera block), shared camera, Fever/win/lose shots, lamp bonus, one chart | `tools/capoeira1_stage.py`, `STAGE.md` |
| Songs: USA "Capoeira" track 179 (default), JP "Uwasa no Capoeira" track 182 (SOUNDTRACK page 2 "CAPOEIRA (1G)", save +0x3B mask 0x08), BUST2E19 ch 3/6 (27,152 sectors, +24,000); durations 173/168, levels 177/255; one chart (first beat 650) | `tools/build_capoeira1.py`, `tools/capoeira1_studio.py`, `xa_extend.PORT_SONGS`, `ce_build.py` (BUST2E19 replacement) |
| Song titles CAPOEIRA / UWASA NO CAPOEIRA (lettered; ALT_TRACK 179 -> 182) | `tools/song_title.py`, `decomp/timing_display/song_title_data.h` |
| Gate | `test_capoeira1_port`, `test_capoeira1_overlay` (30), `test_capoeira1_stage` (26); entries in `test_port_identity`, `test_ported_end_shots`, `test_stage_bonus_bridge`, `test_port_reflect`, `test_soundtrack_pages` (4th port row) |

## Test build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/capoeira1` (pythoncore-3.14, `BAG2_MIPS_BIN`
= primary psn00bsdk bin). Image `BAG2_build/tests/capoeira1/BAG2CE_USA.bin`, **320,395 sectors** (Kitty-N candidate
295,473; 74 min = 333,000). Gate **708 of 709**: the one failure is `test_stage_ring_places_ports_before_random` (RANDOM
slot 23): the ring grew, `SelectCursors_Setup`'s compiled `li` needs `ce_c.py build` with Studio open (integration), as for
Hiro and Kitty-N.

Offline Studio staging for the test build only (in the working tree, not committed): `capoeira1_studio.py --offline`
(durations 80048E16/80048E1C, levels 80048F23/80048F26, SOUNDTRACK pages C) and the song-title HUD import through
`build/timing_offline.py` (git-ignored folder). At integration: `capoeira1_studio.py --apply` and `timing_display.py
--apply` under the Studio lock, then `ce_c.py build`, then the candidate build.

Worktree pitfalls met: CRLF receipt mirrors (`build/crlf_receipts.py`, 38 files, not committed); git-ignored inputs must
be copied: `tools/assets/**` (burger_dog/select_name.tim stopped the first build), `mkpsxiso.exe`, `generated/ghidra`, and
junctions for `extracted` and `roms`.

## Runtime (cold boots, task DuckStation copy `ds_capoeira1` in the session scratchpad, MCP 127.0.0.1:2394, PID 27148, private card copy)

`runtime/capo_rt.py` (from Kitty-N's), logs `runtime/run_*.log`, results `runtime/*_results.json`, shots `runtime/shots/`.

| Mode | Result |
|---|---|
| rosterdebug: Debug Stage Select P1 Capoeira (1G) v CPU Comet on stage 24 | PASS: slot 25 bound to id 37, CAPOEIRA, marker 0x98, track 179, first beat 650; **both aliens dance side by side** on the BAG1 stage (`shots/rosterdebug_03_debug_match.png`); preview with 1st Groove label (`rosterdebug_02`) |
| rostervs (as P2), roster1p (ONE PLAYER), rostercpu (campaign CPU rival), rosterretry, rosterpractice, rostermirror | PASS |
| jpsong: SOUNDTRACK CAPOEIRA (1G) = JP, then debug match | PASS: track 182, first beat 650 |
| rosterfull: whole match, P1 CPU 80, stage 24 | PASS: to the end and out (states 33 -> 15 -> 33, 103 s), 33 clips incl. attack 74 and Fever (102); his position offsets from spawn x -612..951, z -707..453 (the first two samples, before his actor existed, read garbage); the native opponent (Comet) travelled to z -2415 in her clips 53/61 (local dance positions, not anchors) |
| attack: frame-stepped from 801CF064 | PASS: routine ran; the light column shimmers on the victim (`shots/attack_sheet.png`); this attack was dodged (victim clips 21, 76) |

## Not done / not verified

- Integration into canonical Studio and the candidate build; nothing pushed or published.
- Nobody listened: both songs, their levels (177 / 255 from RMS), his voices and the stage sound 0x5000.
- A landed (not dodged) attack and its (200, 0) victim reaction, compared with BAG1 (the s4 "look at it in BAG1" step was
  static reading only); parry reflect at runtime (only unit tests); the second alien's spacing against a BAG1 run; the
  pair on paused frames (not drawn: BAG1 drew it); the camera centres on the main alien, BAG1 on the pair's midpoint
  (BRANCH site 80013FC8 would add it).
- Stage: the ring spin and its sound, hype 1/2 effects, the background clear in the intro/Practice/Dance View, no
  side-by-side BAG1 comparison.
- His second costume on screen, Dance View, ending viewer, widescreen, hardware.
- `test_select_variants` (not in the gate) fails 3 checks in the base candidate as well (stale family counts).
