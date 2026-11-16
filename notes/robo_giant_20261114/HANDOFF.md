# Giant Robo-Z on either side of both Robo stages: handoff (2026-11-14)

User requests (2026-11-14, this session):
1. "1st Groove Robo-Z stage: When the 2nd player plays as Robo-Z, they should appear giant and use the same camera
   behavior that his boss fight in the first game uses ... replicated in his 2nd groove stage ..."
2. Follow-ups: "Perhaps in 2nd groove stage, both can be giant. For 1st groove stage, ... removing the left building
   can create enough room for a 2nd giant robo-z as p1"; asked when a P1 Robo-Z is giant: **"Always, either side"**.
3. Mid-task: feet clipping through the roof (stage 25 solo camera); BAG2 characters' attacks render wrongly on stage 25
   ("same rendering rules for attacks ... as in Robo Z's 2nd groove stage"); black squares where the building was
   removed; on the CSS, remove "Gold" for Robo-Z (1G).

Branch `claude/robo-giant-20261114` (worktree `C:/workspace/robo-giant-20261114`), base local `candidate-20261110`
ef4ecc4 (Robo-Z (1G) integrated). Not pushed, not published, not integrated into Studio.

## Rule now implemented

| Stage | Who is giant | Camera / layout |
|---|---|---|
| 25, BAG1 Robo stage (Robo-Z (1G)'s) | every side holding a Robo-Z (BAG2 Robo-Z Gold or Robo-Z (1G)), game types 1 and 2 (1P campaign, Debug Stage Select, VS); none otherwise (Practice/Dance View keep the VS layout) | BAG1 boss camera (spline lean, boss solo shots; mirrored only when P1 alone is a giant, BAG1's own side-0 case); two giants: P2 at the origin, P1 under the left rooftop point (-1462, -1506) with the left building hidden; non-Robo dancers 1/8 on the rooftops |
| 11, BAG2 Robo-Z Gold's stage | the Robo-Z side (P2 when both are Robo-Z); retail otherwise (VS: P2; 1P: the CPU; Debug Stage Select: VS rule) | BAG2's own giant presentation: the other side rides the helicopter at 1/14, BAG2's stage-11 camera |

## Changes

| What | Where |
|---|---|
| One predicate `Robo1_GiantMask()` (Gold id 11 or bound slot with roster 38), camera boss `Robo1_BossOf`, second giant `ROBO_GIANT2`, two-giant placement, both giants rise, crowd reacts to the nearer giant, left building (nodes 37..40) hidden for two giants | `decomp/robo1/stage/robo1_stage.c` (NEW CE) |
| BAG1 800379D8 stage-11 OT offset (every match on stage 25): every stage node's OT bias (g_StageObject+0x10) + 0x24 once per load (feet no longer hidden by roof quads) | same |
| Director trampolines: MIRROR sites compare with the camera's boss only ('bid'/'bcpu'), all others accept either giant | `tools/robo1_stage.py` MIRROR_SITES, tramp_source |
| Hidden walls behind the left building textured: node 28 front (z -8837) and node 21 side (x -8678) lower two storeys were flat untextured F3/F4 (drawn black); replaced by FT4 window quads copied from two storeys up, snapped to the wall grid | `tools/robo1_stage.py` HIDDEN_WALLS, texture_hidden_wall |
| BAG2 stage-11 INIT dispatch 801DB2D4..801DB35F (35 words, keeps the retail 3/4 tail): Robo-Z test = BRANCH[actor id] == 11 | `tools/robo1_studio.py` dispatch2_words / stage11_edits (guard accepts retail or the 2026-11-13 edit) |
| Robo-Z (1G)'s record writes BRANCH[slot] = 11 (`template_branches: true`; no BRANCH site has id-11 code) | `tools/bag1_ports.json` |
| Tests | `test_robo1_stage` (35: predicate, two giants, building, wall, depth, trampolines), `test_robo1_studio` (11: retail/debug equivalence without a Robo-Z, Robo-Z cases), `test_robo1_port` (shipped dispatch, BRANCH marker) |
| Docs | `docs/PORTING_BAG1.md` ("Giant Robo-Z on either side"), `notes/robo1_port/STAGE.md` s11 |

Decompilation done for this task: BAG1 stage-11 sites were already in `notes/robo1_port/research/STAGE11_BAG1.md`;
new: every g_Stage11Side reader in BAG2's stage-11 overlay and the executable (`STAGE11_SIDE.md`), every kind-11 test
in the executable, Game Flow and all dancer overlays classified (`STAGE11_SITES.md`, `scan_stage11_sites.py`),
Exe_FrameUpdateB's per-kind pre/post-draw hooks and Stage_DrawNode/Mesh_Draw OT use (80029DBC, 80029588, 80036230:
OT slot = (SZa + SZb) >> 3, base = [8006EE88] - 0x180 + bias*4, no clamp).

## Build

`ce_build.py build --experiment community --out BAG2_build/tests/robo_giant` (BAG2CE_MAIN = this worktree,
BAG2_MIPS_BIN = the primary toolchain): **gate 816 tests OK, BAG1 compatibility checks passed for all ports**
(`build_final.log`). BIN sha256 `6e7d9628c3e0fa93e69c75f6aef9f3c504c3e91f9e1c1f2f12ae0c0f465e0d56`, 319,597 sectors
(identical to the image every runtime check below ran on).

Offline staging for the test build only (not committed): `robo1_studio.py --offline` wrote the stage-11 dispatch into
`patches/ghidra/edits.json`; 37 receipt-hashed sources are CRLF-mirrored + assume-unchanged (`crlf_mirrored.txt`).
**Integration**: under the Studio lock `python tools/robo1_studio.py --apply` (Robo-Z Gold stage 801DB2D4, 140 bytes),
export, then the candidate build. Without it `test_robo1_port.test_bag2_stage11_giant_dispatch_shipped` fails.

## Runtime (cold boots, own DuckStation `C:/workspace/ds_robo_giant`, MCP 2412, private copy of the completed card)

`runtime/robo_rt.py` + `giant_modes.py` (modes gvs / gdebug / gcamp / gattack), `run_matrix.ps1`; per case
`run_<case>.log`, `<case>_results.json` (state samples and 40 s of both dancers' current/permanent anchor, world and
spawn positions), screenshots in `runtime/shots/<case>/` (git-ignored, kept in the worktree).

| Case | Result |
|---|---|
| VS Heat v Robo-Z (1G), stage 25 | PASS: P2 giant scale 132 at the origin, Heat 16 on the rooftop, BAG1 boss camera (matches BAG1 `b2.png`) |
| VS Robo-Z Gold v Robo-Z (1G), stage 25 | PASS: two giants (P1 at (-1462,0,-1506), P2 at the origin), building hidden, walls textured (contact sheets) |
| VS Robo-Z (1G) v Heat, stage 25 | PASS: P1 giant (mirrored boss camera), Heat tiny |
| VS Heat v Robo-Z (1G) / Robo-Z (1G) v Heat / Robo-Z Gold v Heat, stage 11 | PASS: g_Stage11Side 1 / 0 / 0, giant 272, rider 19 in the helicopter |
| Campaign P1 Heat v CPU Robo-Z (1G) (route written at select) | PASS: stage 25, P2 giant |
| Campaign P1 Heat v CPU Robo-Z Gold | PASS: stage 11, side 1 |
| Campaign P1 Robo-Z (1G) v CPU Robo-Z Gold | PASS: stage 11, side 1 (both Robo-Z: P2 giant, P1 in the helicopter) |
| Debug Stage Select P1 Robo-Z (1G) v CPU, stage 25, then Pause > RETRY | PASS: P1 giant before and after Retry |
| Debug Stage Select P1 Robo-Z (1G) v CPU, stage 11, then RETRY | PASS: side 0 before and after |
| Debug Stage Select P1 Robo-Z Gold v CPU, stage 25, then RETRY | PASS |
| Heat's attack on a giant, stage 25 (`gattack`, frames every 4, anchors logged) | attack runs and hits; **effects full size, partly at street height**: open item 1 |

Anchors (`ranges` in each results file): permanent anchors never drifted (0) over 40 s; current-minus-anchor stayed
within the soft clamp (tiny ±60, giants ±470). The clip id read (+0x154C) stays 0 for these dancers, so clip
transitions are not itemised; the attack frames log both dancers through the attack and the hit reaction.

Test-harness notes: the shared `BAG2_build/memorycards/BAG2CE.mcd` must be the instance's per-game-title card
(`memcards/Bust A Groove 2 (USA)_1.mcd` with `Card1Type = PerGameTitle`): as a "Shared" card path DuckStation saw no
save and Robo-Z Gold was locked. After Retry on stage 25 the default CPU P2 changed from Comet to id 8 (the giant rule
held); not investigated.

## Attacks on both Robo stages (2026-11-15, second commit)

User: "Ensure that the same rendering rules for attacks that appears in Robo Z's 2nd groove stage apply for 2nd groove
characters. Ensure that all attacks render properly in the stage"; then "ensure 1st groove characters attacks work
properly on robo z gold's second groove stage".

| What | Where |
|---|---|
| Rider view: the stage object loader widens two stores (80031844 `sb`->`sw` kind, 80031C08 `sh`->`sw` scale) so header bytes +3 and +6 start at 0; every attack/effect kind-11 test reads its kind from +3 and its rider scale from +6 (one-word offset changes: 15 executable, 456 in 70 dancer overlays, selected per compare: the exact `lbu`, `+4` reads reachable only under a kind-11 decision; group-c, Game Flow, Comet/Sushi Boy side-index tests and Kitty's claw hand-off untouched) | `tools/stage11_view.py`, `test_stage11_view` (in the gate) |
| BAG2 stage 11 INIT sets +3 = 11, +6 = +4 (its 15-byte clear compacted) | `robo1_studio.stage11_view_edits` |
| Stage 25 sets +3 = 11 (0 for two giants), +6 = 690, g_Stage11Side = giant side / 2 | `robo1_stage.c` |
| BAG1 ports: `decomp/ports/port_rider.h`; Hamm's burger (Studio edits through the plan), Burger Dog's burger, Frida's wolf (reflect build) | `hamm_burger.c`, `bdog_burger.c`, `frida_fx.py`, `robo1_studio.hamm_burger_edits/frida_fx_edits` |
| Build steps / guards made aware of the patches | `hiro_jp.view_patched` (JP smoke rebuilt on the current overlay), `stage11_view.unview` in 6 "BAG2 X is untouched" tests and the Kitty claw test |

Build: gate **825 tests OK** (`build5.log`). Runtime (`gattack`, 160 frames, screenshots every 8, both dancers'
anchors every 4: `runtime/gattack_*_results.json`, sheets `shots/attacks_*.png`, `ports*.png`, `ports_fixed.png`):
- all 18 BAG2 characters attacking a giant on stage 25: effects start rider-sized at the rooftop and land on the
  giant at its size (before: full size, Heat's partly at street height); Robo-Z Gold (giant) on a tiny Heat; two
  tiny dancers; Heat on stage 0 unchanged; Heat as the helicopter rider on stage 11 (retail behaviour kept);
- 13 BAG1 ports on stage 25 and as the stage-11 rider, plus Robo-Z (1G) as rider: attacker-side effects at the
  rider's size, the hit lands; Frida / Hamm / Burger Dog rerun after the fix; Frida and Hamm on stage 0 unchanged.
Not covered: BAG2 Capoeira's costume-2 overlays (rows 161/162, no Studio component) keep full-size rider effects;
ports' effects that land on a giant victim stay sized by the (small) attacker, as BAG1's own stage 11 did.
Integration: `python tools/robo1_studio.py --apply` now also applies the view sites (71 components), the stage-11
INIT view, Hamm's burger and Frida's wolf.

## Select screen: ROBO-Z, not ROBO-Z GOLD (2026-11-15, third commit)

User: "For Robo-Z's first groove character on the css, ensure that 'Gold' is removed". BAG2's name art for object
11 is one two-line rect (164x50, label sheet 2): ROBO-Z over GOLD, whose ascenders reach into the first line's
bottom rows. The registry gives a variant `name_rows` / `name_width` (Robo-Z (1G)'s two variants: 25 rows, chosen on
the live select screen: 26..30 leave GOLD's tops, 22..23 cut ROBO-Z's outline). The variant package (built per
build, not Studio C) sets Select_NameLabels[object] for the side about to be drawn and restores it after: frame()
prepares side 0, label() after side 0 prepares side 1, label() after side 1 restores. To make room (the package had
0 bytes left, 7,800 > 7,680 with the crop), the 1st Groove texels (1,056 B) moved out of the package into the
select extras row at 800D9100 (the gap after the Heat portrait); the package is now 7,020 bytes.
Files: `decomp/character_select/readable/select_variants/select_variants.c`, `tools/select_variants.py`,
`tools/select_variants.json`, `test_robo1_port.test_select_name_drops_gold`. Gate 825 OK (`build6.log`).
Runtime (`gcss`, `shots/css_names_final.png`): P1 Robo-Z (1G) beside P2 Robo-Z Gold, both switched with L1/R1 in
both directions, ONE PLAYER: ROBO-Z + 1st Groove for the 1G variants, ROBO-Z GOLD for Gold's. Pre-existing failures
outside the gate (same in the base worktree): test_select_variants x3, test_select_stats_labels, test_gaso_port
select_wiring.

## Open items (not done)

1. Done 2026-11-15 (section above).
2. Done 2026-11-15 (section "Two giants on BAG2's stage" below).
6. BAG2 Capoeira's costume 2 (resolved 2026-11-15, no change): rows 161/162 hold Strike (1G)'s packages and every
   reader goes to rows 89/90 (port_registry.row_table), which carry the view words; `test_stage11_view.CapoeiraCostume2`.
3. Done 2026-11-15 (section above).
4. Robo-Z (1G)'s own volley on stage 25 against a giant/tiny victim (BAG1 ports' attacks) not runtime-checked here.
5. Floor tiles under the hidden building are BAG1's dark asphalt cell (texture cell 2); left as is.

## Two giants on BAG2's stage (2026-11-15, fourth commit)

User: "why was the giant attempts backed out? they should be pushed to candidate". Two Robo-Zs (Gold, 1G or both) on
Robo-Z Gold's stage are both giants in 1P, VS and Debug Stage Select; no helicopter. Design and evidence:
`STAGE11_BOTH.md`. g_Stage11Side = -1, the stage stays kind 11; six executable "is this dancer the giant" tests jump to
thunks in the stage overlay (room from rewriting the INIT's light mirror as a swap loop) that substitute the dancer's
own side; the INIT sets rider view 0 and hides the helicopter; Stage11_Place puts both on the giant matrix at x -/+1100;
`relayout.MAIN_OVERLAY_ENTRIES` tells the relink the thunks belong to Robo-Z Gold. Tests: test_robo1_studio
(Stage11Giants, Stage11Both: dispatch, view block v retail, mirror swap v retail, every thunk, placement v retail),
test_stage11_view. Gate 833 OK (`build12.log`).

Runtime (task DuckStation, cold boots, `runtime/run_*.log`, `shots/two_giants_sheet.png`, `shots/gnext_sheet.png`):

| Check | Result |
|---|---|
| VS Robo-Z Gold v Robo-Z (1G) on stage 11: both scale 272, kind 11, side -1, still so after 40 s; BAG2's giant camera frames both, no helicopter | PASS |
| The same, Pause > RETRY, the match to its end, back to select, then Heat v Comet on Comet's stage: dances, stage tables retail | PASS |
| ONE PLAYER as Robo-Z (1G) against rival Robo-Z Gold (two giants in the campaign) | PASS |
| One giant (Heat v Robo-Z (1G) both ways on stage 11; Debug Stage Select Robo-Z (1G) v CPU with RETRY) | PASS |
| Stage 25 two giants (Gold v Robo-Z (1G)) | PASS |
| Attacks on stage 11 (Frida, Hamm v Gold); Heat v Comet on stage 0 control | PASS |

Seen, not changed: a white smoke puff above P1 and footstep dust under the giants (the retail giant effects, both keyed
to side 0's actor for -1); P2's footsteps make no dust.
