# Robo-Z (BAG1) / "Robo-Z (1G)" port: handoff (2026-11-14)

Task (user, 2026-11-13): "Port Robo-z from BAG1 to BAG2CE along with his stage. In regards to his stage, ensure that the
stage replicates its behavior from single player and 2 player versus. Ensure that Robo-Z's 2nd groove stage in stage
select maintains its same behavior as in 2 player versus." Stage picture attached (`tools/assets/robo1/stage_preview.png`,
500x320, git-ignored: add with `-f`). Song: user answer "US only".

Worktree `C:/workspace/robo1-port-20261113`, branch `claude/robo1-port-20261113`, base `candidate-20261110` 6795ecb.
**Uncommitted, not integrated.** Decisions: `PLAN.md`; stage `STAGE.md`; overlay `OVERLAY.md`; BAG1 research
`research/STAGE11_BAG1.md`, BAG1 runtime `runtime/bag1/`.

## What was built

| Piece | Where |
|---|---|
| Roster id 38 on BAG2 Robo-Z Gold (template 11), rows 624..631, stage 25 after Robo-Z Gold's stage 11 in the ring, pool entry [11, 38], prop 0, victim (200, 0) | `tools/bag1_ports.json` (ports + roster + ring + pool) |
| Variants 03/04 (already declared), stage 25 with the 1st Groove label (counterpart 11), preview at row 212 800F5E00 (after Capoeira (1G)'s 800F3000) | `select_variants.json/.py` |
| USA assets: model, costume-2 model, 101-slot clips, rise clip 84 exported, two model TIMs (costume 2 changes the first), Gold's 33x56 effect TIM kept, SFX 0x1Bxx -> 0x2Dxx, name calls (P2 name SEDT reduced to its first bank), Fever 82/83 a/b/a/b/a in row 28's five slots, BAG1 commands (MIX = Gold's), HUD label = the ROBO-Z word of Gold's retail ROBO-Z GOLD label (75 px) | `tools/robo1_assets.py`, C in `decomp/robo1/assets` (`robo1_asset_export.py`, round trip OK) |
| Overlay: BAG1 Robo-Z in C on Gold's layout: volley (8 rings from his head node, cylinder round the victim, lightning sparks), parry reflect | `decomp/robo1/overlay`, `tools/robo1_overlay.py`, `test_robo1_overlay` (41) |
| Stage: USA ST_ROBO relocated, stage-11 1P/VS rules in C (one predicate: boss only in a genuine 1P match with a CPU Robo-Z (1G); Debug Stage Select and VS: no boss), BAG1 director in stage-11 mode, rooftop placement, rise, lights, crowd | `tools/robo1_stage.py`, `decomp/robo1/stage/robo1_stage.c`, `test_robo1_stage` (30) |
| Executable: Clip_RootOffset rewritten in place (tiny dancers' root motion /8 on his stage) | `tools/robo1_studio.py` root_motion_edits, `test_robo1_studio` |
| BAG2 Robo-Z Gold's stage (row 241): a Debug Stage Select match keeps the VS giant rule after Pause > RETRY | `tools/robo1_studio.py` stage11_edits, `test_robo1_studio` |
| Song: USA "FLY'N TO YOUR SOUL" track 198 = BUST2E21 ch 6 (already extended: no disc growth), duration 133 s, level 165 (native) | `tools/build_robo1.py`, `xa_extend.PORT_SONGS`, `robo1_studio.song_edits` |
| Song title FLY'N TO YOUR SOUL (lettered) | `tools/song_title.py` |
| Shared: `native_tables.linked_ranges` asks a stage module for kept words; EXCLUDE for the Clip_RootOffset track read | `tools/native_tables.py` |
| Gate | `test_robo1_port`, `_overlay`, `_stage`, `_studio` in `check_port_compatibility.py`; entries in `test_port_identity`, `test_port_reflect`, `test_stage_bonus_bridge` |

## Test build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/robo1` (Python 3.14,
`BAG2_MIPS_BIN` = primary toolchain). Image 697,226,880 B. Gate **733 of 734**: the one failure is
`test_stage_ring_places_ports_before_random` (RANDOM slot 23): the ring grew, `SelectCursors_Setup`'s compiled `li` needs
`ce_c.py build` with Studio open (integration), as for Hiro/Kitty-N/Capoeira.
Offline staging for the test build only (not for commit): `robo1_studio.py --offline` and
`build/timing_offline.py` wrote `patches/ghidra/edits.json` and `decomp/timing_display/imported.json`; 38 files are
CRLF-mirrored (`build/crlf_mirrored.txt`). At integration: restore those, merge the current candidate (Tsutomu fix,
Capoeira (1G)), then under the Studio lock `python tools/robo1_studio.py --apply`, `python tools/timing_display.py
--apply`, `python tools/ce_c.py build`, then the candidate build.

## Runtime (cold boots, task DuckStation `C:/workspace/ds_robo1`, MCP 127.0.0.1:2386, private card)

`runtime/robo_rt.py` (+ `robo_modes.py`), logs `runtime/run_*.log`, results `*_results.json`, shots `runtime/shots/`.

| Mode | Result |
|---|---|
| robodebug: Debug Stage Select P1 Robo-Z (1G) v CPU Comet, stage 25 | PASS: slot 25 = id 38, track 198, chart 801DB1F8 (818), VS rule: both scale 16 on the rooftops, BAG1 solo shots |
| robovs: 2P VS, P1 Robo-Z Gold v P2 Robo-Z (1G), stage 25 | PASS: no giant, both tiny |
| robocpu: ONE PLAYER P1 Heat, first rival Robo-Z (1G) | PASS: giant CPU Robo-Z (1G) at the origin, Heat 1/8 on the rooftop (`shots/robocpu_cpu_boss.png` = BAG1's `runtime/bag1/shots/b2.png`) |
| roster1p (ONE PLAYER as Robo-Z (1G)), rosterretry | PASS |
| rosterfull: whole match P1 CPU | PASS to the end and back out (states 33 -> 15 -> 33), 33 clips; no attack was launched (check failed) |
| golddebug: BAG2 stage 11, P1 Robo-Z Gold v CPU Comet / control P1 Heat | PASS: side 0 / 1 (VS rule) |
| goldretry: same, Pause > RETRY | candidate 83c21997: **FAIL, the CPU became the giant** (`shots/goldretry_baseline_after.png`); this build: PASS |
| attack (CPU demo control, R1 spam) | not reached: no CPU attack in 240 s in this build **and on the candidate with native Heat**: harness/AI issue, not a port regression. His volley is verified only by the overlay's unicorn tests against BAG1's code |
| BAG1 USA comparison | `runtime/bag1/`: 1P boss (b2/b4/b7) and a VS proxy (v1..v4) |

Found and fixed at runtime (details STAGE.md s7, s9): the stage froze at the first frame (kept stage heap 40 KB over
the native budget: camera child redesigned, announcers = Robo-Z Gold's two banks); the 1P boss never appeared (load
delay in the roster reader; relink shifted a final-address read).

## Not done / not verified

- Integration into canonical Studio and the candidate (merge, Studio edits, ce_c.py build, candidate build).
- His attack and parry reflect at runtime; the victim reaction (200, 0) beside BAG1's.
- Hype levels 1/2 and Fever on his stage; the rise approximation (linear, the BAG1 rise clip is not played); the giant's
  second draw pass and BAG1's stage-11 OT offset are not reproduced; 1P with the human on P2 (mirrored boss camera,
  preset B); CONTINUE; Practice; Dance View; his ending; costume 2 on screen; widescreen; hardware.
- Nobody listened to the song or his voices.
