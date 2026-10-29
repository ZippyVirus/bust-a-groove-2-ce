# Frida portrait framing, 2026-10-26

Source: tools/assets/frida/select_art.png (2087x3637). Reference:
tools/assets/frida/reference_fourth.png (152x240), user image 4.
Image 2 is the artwork; images 1/4 are examples, image 3 is intended in-game look.

Compared a 50% overlay before import. Fitting the entire source to height 240
and stretching width 150% made the figure too small (overlay_before.png).
The reference uses a head/torso crop. Matching its geometry gives source
viewport (439,26)..(1398,2419), resized to 152x240 with top-left placement.
This is about 158% horizontal scale relative to vertical, close to the user's
approximate 150%. overlay_after.png shows the final TIM round-trip overlaid
with the reference; alignment is close, not pixel-identical. Source artwork
is preserved; reference background artifacts were not copied into the sprite.

The existing converter uses reference_crop with fractional source bounds.
No second upper-body zoom or 8/5 factor is applied. Other characters retain
their own framing. Fixed TIM dimensions, upload coordinates, headers and
transparent palette index are unchanged. Studio bytes/analysis/baselines are
preserved through the existing generated-payload reconciliation.

Validation:
- Six converter tests passed, including no second zoom/centering and fixed TIM ABI.
- Candidate built via ce_build.py build --experiment community. Required gate
  passed 26 checks. TEMP/TMP needed the permitted local temp directory.
- OneDrive post-build copy failed on destination access. Candidate BUILD.json
  exists; no publication or memory-card replacement.
- Cold-booted current candidate using native DuckStation MCP. Updated portrait
  inspected in ordinary one-player select and debug P1/P2 selection.
- Ordinary ONE PLAYER route map displayed without corrupt connectors, then
  reached Frida vs Strike gameplay. Packed identities 40/01.
- Options > DEBUG > STAGE SELECT: Frida alternate vs Comet, stage ring slot 13.
  Text-only conditional VS loading displayed FRIDA / VS / COMET / NOW LOADING.
  Gameplay reached with packed 60/02, callback 801DB214 and track 29.
  This covers the debug conditional presentation, not two-controller VS gameplay.
- No full-match, attack or anchor-motion retest for this portrait-only change.
- Final fresh cold boot on candidate, paused on Frida's updated portrait.

Existing lettering settings verified in both template and generated Studio:
Options heading (retail lettering size) and Options titles palette. Preset
uses options_metrics, single-line height, text-dependent width and thinner
outline. No Studio code changes were needed. Attempted existing lettering
unit checks could not import fontTools in the available Python runtime;
these were not claimed as passing.

Runtime harness uses pre-relayout symbols; current resident BSS addresses are
shifted by 14A0. Direct native MCP was used because sandboxed shell HTTP access
failed. Runtime screenshots in this directory record actual UI checks.
