# Options, visual identity and sequential debug selection, 2026-10-25

Current playable image: `BAG2_build/candidate/BAG2CE_USA.cue`.
Candidate BIN SHA256: `f4f2ec1804b6cead33e2df5bf6156aa4badd899eac443301e1692e7942fb0f07`.
Built through Studio's C import/export and the required ce_build.py wrapper.
No publication, original-disc change, save-state validation or card replacement.

## Changes

- Options: native x=48,y=27, neutral RGB128, 25-pixel packet, 1:1 drawing.
  Calibrated fixed glyph scale against the visible 208x20 OPTION MODE artwork.
  Four reviewed heading assets under tools/assets/options/retail/ retain the
  exact full native CLUT, with outline9/fill15 and final-size thin borders.
  TWEAKS visible height20. Studio's default Options preset uses the same
  metrics, palette roles and natural word width, including its CLUT in TIMs.
- Mirror colors: select-side visual groups are bounded and give Frida/Hamm
  separate groups; Burger Dog retains its Hamm alias group. Native campaign
  mirror comparison at Game Flow800963E4 calls Main8002DB10 to exclude Heat-host
  costumes2+ from native Heat matching. Heat costumes0/1 retain native logic.
- Debug: native VS layout, controller1 sequential P1/P2/stage input, backtracking
  to P1, all stage bits exposed. Marker3 preserves the chosen CPU after the
  native GameFlow initializer. Gameplay remains human versus CPU.

## Evidence completed

- Mandatory candidate compatibility gate: 26 passing tests. It includes the
  actual candidate identity helper executed with R3000 load/branch delays,
  both sides, IDs0..17 and costumes0..7 (288 input combinations).
- Font/Studio tests14; C-function tests17; C-import tests13; Options3;
  Ghidra exporter tests23; visual-identity tests2. Some linker diagnostics in
  C tests are intentional negative cases, with suite results OK.
- BUILD.json file hashes, exported Studio edit hash and gate digest match.
  ce_c.require_synced confirms compiled C matches current sources.
- Gameplay revision before the final Options-only outline adjustment, cold
  boots, real controller1 input, no RAM/score writes:
  Hamm(main) versus Heat(main) on Robo-Z Gold, packed8000/track11;
  Heat(main) versus Frida(main) on Heat's stage, packed0040/track0;
  native Heat mirror, packed0020/track0, correct opponent alternate.
  See final_match_results.json; final_match_tools.json covers the last two
  cases. Screenshots retain all three pairs. The first case's original raw
  tool log was overwritten when the remaining cases were rerun.
- Previous candidate immediately before the final all-stage-mask addition:
  controller1 moving P2, P2 Triangle restoring P1, stage Triangle restoring P1,
  then Frida versus Heat on Hamm's stage (packed4000/track27), CPU scoring.
  See first_debug_tools.json and debug_flow_result.json/debug_flow_tools.json.
  Selector/mirror code is otherwise identical to the final candidate.

## Allocation and test-harness corrections

The build guard rejected an initial C placement inside zero-looking Frida
texture pixels. It was never accepted as a playable build. New selector and
mirror code now use verified padding A8C00..A8FFF in CE Select Assets and Hooks,
between Burger helpers and the A9000 thumbnail. The exact retired C byte hashes
are pinned by debug_allocation_migration.json; only those bytes were restored.
Existing independent Studio edits and immutable baselines were preserved.

Early test runs dropped pad taps because short-lived MCP sessions invalidated
pending input, and a longer held tap could cross the native repeat threshold.
They were rejected as evidence. Successful final tests use one native MCP
session and explicit press/release taps below the repeat threshold. No cheat,
RAM mutation or old save state was used to complete a test.

Shared contract updates are in docs/PORTING_BAG1.md, GHIDRA_WORKFLOW.md,
C_SOURCE_WORKFLOW.md and BAG2_DISPLAY_TYPEFACE.md.

## Final debug match completion

The gameplay-tested revision's native Heat mirror completed with CPU score14580,
winner2, and automatically returned to Options (state21), without a campaign
advance. See debug_full_match_final.json and debug_match_result_final.png.
This exercises the full debug finish path as well as CPU input and judgement.

## Final outline calibration and ordinary campaign checks

Visual review plus a measured pixel comparison caught the first outline weight
being too light despite correct palette and height. The final Options outline
uses font-space radius5; calibration keeps the same 20px visible reference
height. TWEAKS and native OPTION MODE now have equal solid-outline distances
from pale fill at the 25th, 50th, 75th and 90th percentiles: sqrt(2),2,sqrt(5),3.
This is a stroke-weight comparison, not a claim that different words or glyph
shapes are pixel-identical. The mandatory test checks these values against the
native disc artwork independently of the font generator. See
outline_comparison.json and outline_build.log. All26 gate tests and14 font
tests passed after this correction. The first rebuild hit the emulator's open
disc-file lock; emulation was shut down and the complete wrapper rerun.

Before that Options-only asset correction, ordinary title-menu ONE PLAYER
cold-boots passed for native Heat and Frida: packed0002/4002, native Comet
opponent/track2, intact campaign loading maps and transition into gameplay.
See menus_campaign_results.json and the campaign_*_final screenshots. This
is separate evidence from Debug's chosen opponents and loading presentation.

The final build changes only the four heading TIMs and their width descriptors
from that gameplay-tested revision. All code and C source are unchanged.
build_verification.json checks the final disc/manifest/edit/gate receipts and
C synchronization. Latest final-heading screenshots replace the earlier captures.

Limits: no exhaustive matrix of every fighter/stage combination, no replay of
all character animation clips, and no new full campaign completion. This task
does not claim those checks. Existing port/movement invariants remain mandatory.

## Final candidate handoff

The final outline build was cold-booted and all four Options submenus were
captured and inspected. Both Triangle paths were then retested with real
controller1 input: backing from P2 restored P1 movement, and backing from stage
selection also restored P1 movement. See latest_backtracking_results.json and
latest_backtracking_tools.json. DuckStation is left running the final candidate
on DEBUG character select at1x speed, with the persistent BAG2CE.mcd mounted,
zero active cheats/patches and no emulation taints. The completed save file was
preserved. outline_menu_tools.json records the final heading inspection run.
