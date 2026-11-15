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

## Open items (not done)

1. **BAG2 characters' attacks on stage 25** (user: "Ensure that all attacks render properly in the stage"). Kind 0
   hosts never take BAG2's kind-11 rider branches, so a tiny BAG2 dancer's attack effects are full size. Design in
   `STAGE11_SITES.md`: a stage-object "view" pointer (an 8-byte copy of the stage header with byte 0 = 11) swapped in
   at 68 sites per overlay copy (rows 87..121 / 159..194, 18 characters, x2 sides) + 15 executable sites, kept equal
   to g_StageObject on every other stage by the stage loader, g_Stage11Side owned by stage 25 (0/1, never -1: Comet
   801CF4F0 / Sushi Boy 801CF948 dereference actor[side]); 32 sites per overlay must keep the real stage (calls into
   the stage-11 overlay 801E3C1C/801E3C78). The BAG1 ports' own overlays (C) need their BAG1 stage-11 branches keyed
   to stage 25 too. Every character's attack then needs a runtime check. Not started.
2. **Two giants on BAG2's stage 11**: no native "both giant" state (STAGE11_SIDE.md "Both-giant design"); the same view
   pointer would serve it (kind 0 view for both giants) plus the helicopter skip/placement edit at 801DB7CC.
3. **CSS "Gold" for Robo-Z (1G)**: the select screen draws the family's name art (ROBO-Z GOLD) for every variant of
   object 11; needs per-variant name art in the select C (Studio C import, lock).
4. Robo-Z (1G)'s own volley on stage 25 against a giant/tiny victim (BAG1 ports' attacks) not runtime-checked here.
5. Floor tiles under the hidden building are BAG1's dark asphalt cell (texture cell 2); left as is.
