# Hiro (1G) stage: the stripe under the TV (2026-11-25)

User report (with screenshot, taken during the match intro): "the corrupted stripe of pixels at the bottom of the tv in
hiro's 1st groove stage". Approved fix: preset the TV to sample only the 240 visible rows.

Worktree `C:/workspace/hiro-tv-20261125`, branch `claude/hiro-tv-stripe-20261125`, base `candidate-20261110` 2b33eb3.
Isolated BAG2_build (own `generated` copied from the primary's, unchanged since the 2b33eb3 candidate build; own
`tests`; junctions to candidate, ghidra, memorycards, archive, exports, ovl_*, proto_extract). Not merged into
candidate, not imported into Studio (nothing Studio-owned changed), not pushed, not published.

## Baselines

- Retail USA BAG2: not involved (BAG1 stage code running on CE's stage ABI).
- CE before: candidate image B4AA5B6F (2b33eb3). The TV drew from bss-zero UVs until floor mode 0 was re-entered.
- CE after: test image `BAG2_build/tests/hiro_tv/BAG2CE_USA.bin`, sha256 a7a954ff...b5eacbdc, gate 954 OK (1 skipped),
  all 12 BAG1 port compatibility checks pass.

## Cause (Confirmed: listing + runtime)

Full write-up: `notes/hiro1_port/STAGE.md` s9; readable C: `decomp/hiro1/stage/tv_monitor.c`.
- Floor mode 0 of BAG1 Hiro's floor machine 801E23EC draws the TV as a POLY_FT4 textured from the previous frame's
  buffer (16-bit tpage, y 0/256 by frame parity), UVs from bss u/x, v, w, h at 801E4692.
- Only case 0 (mode 0 entered from another mode, at a 512-frame boundary) stores them (rows 71..167). INIT leaves the
  mode at 0 and the rectangle at zero, so u+w-1 / v+h-1 wrap to 0xFF and the TV sampled all 256 rows.
- Rows 240..255 (and 496..511) under the 240-line buffers hold CE's song-title text since 2026-11-12
  (`tools/song_title.py`): that was the stripe. BAG1 never used those rows.

## Change

- `tools/hiro1_stage.py`: `TV_RECT`, `TV_RECT_STORES`, `TV_RECT_PRESET` = {0, 0, 0x100, 0xF0}, `tv_rect_stores()`,
  `preset_tv_rect()` (asserts: inside bss, zero in BAG1, only case 0's four `sh` write it, the preset stays within the
  visible rows). Pure package data; no code word changes.
- `tools/test_hiro1_stage.py`: `test_tv_samples_only_visible_rows` (19 tests OK).
- `docs/PORTING_BAG1.md`: shared rule under "Song titles" (rows 240..255 / 496..511 are CE storage; frame-buffer
  textures must keep v in 0..239, including before their rectangle is set) and a bullet in the Hiro section.
- `decomp/hiro1/stage/tv_monitor.c`: new readable C of the TV part of 801E23EC (decompile-while-adding rule).

## Runtime (cold boot, task DuckStation `C:/workspace/ds_hiro_tv_20261125`, MCP 2511, private card; closed after)

Scripts `runtime/step.py`, `runtime/capture.py`; evidence in `runtime/` (the PNGs are git-ignored, `*.png`; they stay in
this worktree).

| Check | Result |
|---|---|
| Before (candidate B4AA5B6F): VRAM dump on stage 22 | buffers at y 0 / 256; song-title text in rows 240..255 and 496..511 (`before_vram_*`); TV shows a live copy of the screen (`before_tv_live_copy.png`) |
| Before: 801E4690.. through the intro | all zero (full-page TV) until floor mode 0 is re-entered |
| After: VS Hiro (1G) v CPU Hiro (1G), stage 22, 801E4692.. from stage load | u 0, v 0, w 0x100, h 0xF0 (`intro_rect_log.json`) |
| After: intro camera on the TV, song title showing (the user's shot) | TV ends at the copied floor, no glyph line (`fixed_intro_tv*.png`) |
| After: later in the match | case 0 still sets the band (v 0x47, h 0x61; u 0 then 0x100); match ran to the end and back to select |
| After: ONE PLAYER, Hiro (1G) v Heat (first campaign match) | loads and plays |

Not checked: real hardware; 1P campaign on stage 22 itself (only reached when Hiro (1G)'s stage comes up as an
opponent's); WIDESCREEN on.

## Remaining

- Integration into `candidate-20261110` and a candidate rebuild (no Studio import needed).
- Other ported stages: none of the earlier ports calls GetTPage (BAG1 8004F96C was new with Hiro's stage,
  STAGE.md s2); later ports should be grepped for frame-buffer textures when touched.
