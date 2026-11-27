# Columbo (BAG1) / "Columbo (1G)" port, the nine-entry rival pool and split pool icons: handoff (2026-11-25)

Tasks (user, 2026-11-25):
1. "On candidate, port Columbo from BAG1, to BAG2CE. He is a clone character of Shorty from BAG1, and his associated
   stage is Shorty's 1st groove stage. This is the final ported character from that game."
2. "expand the pool. as well, on the pool selector, make it so that the character portrait (for characters that
   contain 1g and 2g variants) are split in half. When depending on which variant is selected and deselected, the
   appropriate half will be highlighted or darkened (left half for 2nd groove, right half for 1st groove). [...] as well,
   fix robo-z's 1st groove pool selector to ensure that he is only able to appear in the robo-z area of the campaign
   (so if both are enabled, its 50/50 which variant you face when facing robo-z on the 8th stage). and only robo-z 1st
   groove and 2nd groove appears on the 8 stage"

Worktree `C:/workspace/columbo1-port-20261125`, branch `claude/columbo1-port-20261125`, base `candidate-20261110`
2b33eb3. Isolated BAG2_build (own `generated`, `tests`). Plan and BAG1 facts: `PLAN.md`; overlay: `OVERLAY.md`.
Own DuckStation `C:/workspace/ds_columbo1_20261125` (MCP 2481, private copy of the completed card).

## What was built

| Piece | Where |
|---|---|
| Roster id 40 on BAG2 Columbo (template 12), rows 640..646, Columbo's variants 03/04 (already declared), US VS screen with BAG2 Columbo's portrait, BAG2's COLUMBO lettering (HUD label at his TIM 1 (0, 249)), draw 22, floor offset -64, map icon '?' (BAG2 Columbo's), no prop, no template branches, victim (202, 1), winner voice 0x2E03 | `tools/bag1_ports.json` (ports + roster), `tools/columbo1_assets.py` |
| Stage: Shorty (BAG1)'s stage 21 shared (`stage: {"shared": "Shorty (BAG1)"}`); `roster.stage_entry` resolves a roster host's stage; SOUNDTRACK group SHORTY (1G) lists him as owner | `tools/roster.py`, `tools/soundtrack_songs.json` |
| USA assets as C (round trip OK): model, 101-slot clips (BAG2 Columbo donors, grounded), both costumes' TIMs, SFX 0x1Cxx -> 0x2Exx, name calls, Fever a/b/a, BAG1 commands (MIX = BAG2 Columbo's) | `tools/columbo1_assets.py`, `tools/columbo1_asset_export.py`, `decomp/columbo1/assets` |
| Overlay: BAG1 Columbo's routines on BAG2 Columbo's layout; the candy attack is Shorty (1G)'s C compiled with `-DPORT_COLUMBO1` (sprite size 0xA0, scale 34, sound 0x2E06, one blink, no Columbo jump); parry reflect; Shorty (1G)'s bytes unchanged (tested) | `tools/columbo1_overlay.py`, `decomp/columbo1/overlay`, `decomp/shorty1/overlay/*`, `OVERLAY.md` |
| Build step | `tools/build_columbo1.py` (in `ce_build.py` community) |
| Gate | `test_columbo1_port`, `test_columbo1_overlay` in `check_port_compatibility.py`; entries in `test_port_identity`, `test_port_reflect`, `test_vs_presentation`, `test_ported_end_shots` |
| Nine-entry pool: entry k = pool bit 23 + k (was 24 + k), entry 8 = Columbo (1G) [12, 40], saved in save +0x3A bit 7; PoolEntries 20 bytes | `select_pool.c` (Studio C, imported offline), `select_variants.c`, `tools/roster.py`, `tools/native_tables.py`, tests `test_rival_pool`, `test_port_registry` |
| Split pool-editor icons (left BAG2, right 1st Groove; the half whose variant is out drawn again at POOL_DIM when only one is chosen) | `select_variants.c` `pool_icons`, `pool_split` table from `tools/select_variants.py`; package pieces `.ext4` 800E6F48..800E7000 and `.ext5` 800ECFA0..800ED000 (select_soundtrack PACKAGE_LIMIT / GAPS['b'] shortened) |
| Map records for roster ids 32..83 (52 bytes, was 56): PoolEntries grew by 4 bytes and the roster code after them must stay at 8005FE90 (Studio C campaign_icons calls it) | `tools/native_tables.py`, `tools/roster.py`, `roster.c` ROSTER_ICONS |

## Robo-Z final fight

Code review: `rivals_final` (select_pool.c) already puts one chosen Robo-Z (Gold, Robo-Z (1G) or 50/50 when both) on the
retail Robo-Z nodes 7/12/15 of the route (the 8th stage of every path: path A node 7, B/C node 12, D node 15) and the
ordinary draw excludes both Robo-Zs (`~ROBO_BITS`); `test_rival_pool` checks the rows (final_rows: one Robo-Z per
campaign, none elsewhere, ~50/50 over 200 runs). With the pool widened, ROBO_BITS follows (bit 30). Runtime: see below.
The rule applies with TWEAKS > RIVALS > RANDOM SELECT on (the pool is only used then; off = retail rivals, Gold).

## Test builds and runtime

Image `BAG2_build/tests/columbo1` (this worktree), built by `notes/columbo1_port/build/build_test.ps1` (CRLF mirror,
offline C import with `-ImportC`). Build 4 (final): gate **996 tests OK** (1 skipped), all 13 ports pass
`check_port_compatibility`. Fixed on the way: three test-wiring failures (template rows, twin row 150, the grounding
grep) and the roster code moving by 4 bytes when PoolEntries grew (map records now 52 bytes).

Cold boots on the own DuckStation (MCP 2481, private card), harness `notes/columbo1_port/runtime/`:

| Case | Result |
|---|---|
| roster1p (columbo_rt.py): ONE PLAYER as Columbo (1G) | PASS: slot 25 bound to id 40 (rows, name COLUMBO), dances past beat 8; shots `roster1p_*` |
| rostercpu: Columbo (1G) as the first campaign rival (route written in RAM) | PASS: slot 26, his shared stage (candy land) |
| columbo_vs.py p1: VERSUS, P1 Columbo (1G) under DEBUG P1 CPU 80 v CPU Comet on stage 21 | PASS twice: track 200 / 203 (SOUNDTRACK pick), beat counter through 292 beats, 34-39 clips, anchor within -111..338 x / -129..63 z of spawn, match to its end and back to select |
| columbo_attack.py: steered attacks (reflect_rt.py's steering) | PASS: 7 launches, hits (victim clip 89 = state 202, chicks), a parry reflect raining candies on Columbo; shots `vs_attack_*` |
| pool_rt.py (build 4): pool editor + two ONE PLAYER starts | PASS: Columbo (1G) bit 31 / +0x3A bit 7; both Robo-Zs; Heat (1G) without BAG2 Heat; split icons (shots `pool_*`); final nodes one Robo-Z, none elsewhere, Pander kept |
| pool_rt.py (build 3) | final-fight Gold in one run, Robo-Z (1G) in the other; Columbo (1G) (40) drawn as an ordinary rival |

Harness notes: DEBUG STAGE SELECT is gone (2026-11-18), so CPU matches go through VERSUS (P2 = the CPU, steered by pad 1);
the VS match state is 19 (1P 15); `boot(speed=3)` runs the song 3x as fast. The DEBUG page's P1 CPU LEVEL is row 2;
columbo_vs.py writes its RAM byte 800527FC instead of driving the menu (which leaves the title cursor on OPTIONS).

## Not done / not verified

- Integration into canonical Studio (select_pool.c's live import: `ce_c.py build` with Studio open) and the candidate.
- Side-by-side comparison with a BAG1 run of Columbo (size, candy size); BAG1 Columbo is locked on a fresh BAG1 card.
- Practice, Dance View (identity variants are skipped there), his ending through DEBUG > ENDING VIEWER, costume 2 on
  screen, widescreen, hardware. Nobody listened to his voices.
