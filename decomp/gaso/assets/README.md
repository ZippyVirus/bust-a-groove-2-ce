# Gas-O character assets (C source)

These C files are the source of Gas-O's character asset data (native id 22, built on Bi-O's
packages). Each file defines `const` objects whose compiled bytes are the asset; the format
types are `decomp/pinky/assets/include/bag2_assets.h` (shared, see `tools/c_assets.py`).
`tools/gaso_asset_export.py` wrote the first draft from the BAG1 USA disc once; edit the C now.

| File | Object(s) | Asset |
|---|---|---|
| `gaso_model.c` | `gaso_model` | BAG2 model block (BAG1 `PLAYER2/P_GAS_A2.DFS` child 0) |
| `gaso_alt_model.c` | `gaso_alt_model` | second costume model (`PLAYER4/P_GAS_A4.DFS` child 0, different geometry) |
| `gaso_prop.c` | `gaso_prop` | his prop model (`P_GAS_A2` child 2; replaces Bi-O's head prop) |
| `gaso_clips.c` | `gaso_clips` | 101-slot BAG2 clip block: his BAG1 clips by role, his result clips, Bi-O clips only in donor slots BAG1 has no clip for |
| `gaso_textures.c` | `gaso_tim_main0`, `gaso_tim_main1`, `gaso_tim_costume2` | model TIMs (`P_GAS_A1` children 4, 5; `P_GAS_A3` child 4) |
| `gaso_sounds.c` | `gaso_sfx_bank`, `gaso_name_calls` | SFX (BAG1 0x18xx renumbered 0x24xx) and his two BAG1 name calls (0x2090 / 0x2091) |
| `gaso_fever.c` | `gaso_fever_clip_a`, `gaso_fever_clip_b` | Fever routines: BAG1 clips 82 and 83, played a, b, a |
| `gaso_commands.c` | `gaso_commands` | dance commands `[mode][id]` (BAG1 tree + his solo chains; Bi-O's MIX/EASY fallbacks) |
| `campaign_icon.c` | `campaign_gaso_pixels`, `campaign_gaso_rect` | his gas-mask G on the campaign map (from the select atlas, `tools/gaso_campaign_icon.py`) |

Rebuild check: `python tools/c_assets.py --folder decomp/gaso/assets` compiles Pinky's asset list;
use `gaso_assets.build_assets()` (it passes `gaso_assets.ASSETS`). Round trip against the converters:
`python tools/gaso_asset_export.py --only <file> --force --check` rewrites a file, so use it only
for a file you have not edited.

No BAG1 2D artwork (docs/PORTING_BAG1.md s0): `P_GAS_A1` children 0-2 (portrait, name TIM,
caption) are never exported. His select label is the user-supplied `tools/assets/gaso/select_name.tim`;
his select portrait is Bi-O's by request; the HUD label is lettered from BAG2 HUD glyphs
(`gaso_assets.hud_label`, G built from COMET's C).
