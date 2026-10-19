# Community Edition title logo, 2026-10-19

Implemented the user-supplied PNG beneath the original title logo. Final revision
stretches the cropped artwork to 311x24 game pixels, aligned with the original
logo's full width, immediately below its 50-pixel height. The earlier 232-pixel
version was widened by approximately 34%. Black source background becomes
transparent. The original artwork and its 16 palette colors are preserved.

Color follow-up: the added artwork now quantizes against the original retail
logo palette rather than an adaptive 15-color palette. Every nontransparent
color in the new artwork is an exact retail palette value. The disc highlights
retain bright green 0x2332 (decoded RGB 148,206,66), with 45 pixels of that exact
green in the resized artwork. Adaptive quantization had lost these small accents.
Checked the decoded added palettes against the original palette, preserved upper
logo pixels, and cold-booted both the normal candidate and published correction.
Screenshots: `candidate_palette.png`, `published_palette.png`. Rebuilt the Frida
experimental candidate afterward and verified its title package matches the
published correction. Published boot again mounted the persistent CE card.

`tools/build_title_logo.py` runs through `tools/build.py` after all guarded
patches in every USA CE build, including experiments. Untouched-disc builds skip
it. The generator converts both title panels to 8-bit TIMs and appends the rebuilt
title DFS package to the archive, updating only its root table pointer/size.
Other archive offsets remain stable. Three original height constants cover the
settled sprite and animated draw paths. PRESS START's TIM moves to the vacated
retail right-logo location to make room for the wider VRAM upload. Added regions
have static overlap assertions against title/common assets.

## Actual checks

- Built the normal candidate with `python tools/ce_build.py build`.
- Cold-booted that candidate through native DuckStation MCP, without save states
  or RAM patches. Observed the final wide artwork on the title menu, transparent
  background, intact original logo, and clear menu labels.
- Entered Options, observed its list, returned with Triangle, and verified the
  title artwork remained intact. Evidence: `candidate_wide.png`,
  `options_check.png`, `options_return.png` in this directory.
- Compared decoded original logo pixels/colors with the original upper 50 rows
  of each new TIM: identical. Compared all unrelated archive entries with retail:
  identical for the standalone title transformation.
- Shut down emulation before publishing with `python tools/ce_build.py publish`.
  The wrapper archived the previous published image and verified the published
  disc bytes against the tested candidate receipt.
- Cold-booted the published `BAG2_build/BAG2CE_USA.cue`, checked its mounted path,
  and observed the wide title artwork again. Evidence: `published_wide.png`.
- Confirmed persistent `BAG2_build/memorycards/BAG2CE.mcd` was mounted and valid,
  with `BASLUS-01159` present. The card was never reset or replaced.
- Rebuilt the shared experimental candidate with `--experiment frida` to retain
  the other chat's character-select work. Its title DFS package matches the
  published package byte-for-byte. The experimental candidate remains unpublished.

## Limits and handoff

No console-hardware testing, complete attract cycle, standalone PRESS START
visibility check, or full gameplay regression test was performed. The restored
experimental candidate was built and compared structurally, but was not booted
again in this task. DuckStation is left running the published image at the title
menu. The connector session expired during testing; `mcp_check.py` creates fresh
sessions against the same native MCP endpoint at `http://127.0.0.1:2346/mcp`.
