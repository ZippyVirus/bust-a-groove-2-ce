# WIDESCREEN (Options > TWEAKS)

New CE feature, 2026-11-01. For a 16:9 screen: the TV, upscaler or emulator stretches the
console's normal 4:3 picture, and the game compensates.

- **3D (any frame that runs the camera builder)**: the camera's horizontal scale drops from
  1.6 to 1.2 (anamorphic), so the stretched picture shows a wider view with correct shapes.
  Billboard sprites (effects, sparkles) narrow the same way.
- **HUD in those frames**: every 2D primitive the game queues in its 4-entry top ordering
  table is squeezed by 3/4 about x = 256. Sprites become textured quads so they can shrink.
  On the stretched screen the HUD keeps its original 4:3 shape and sits in the centre.
- **Every other frame (title, menus, character select, VS, loading)**: the 512-dot picture is
  shown in 640-dot mode over 1920 of the 2560 scanline cycles, the exact 4:3 centre of a
  16:9 screen (pillarbox). VRAM x 16..495 is shown; the 16 pixels per side fall where a 4:3
  TV's overscan hid them. This also covers screens that blit straight into VRAM.

Off (default) is byte-for-byte the previous behaviour, apart from where the two constants are
read from.

## Where things are

| Piece | File | Lives in |
|---|---|---|
| Resident code (frame end, HUD squeeze) | `tools/widescreen/resident.S` | vacated table slots 800527D0, 8005279C, 8005663C, 8003B8BC, 800448CC |
| Its C model (documentation) | `tools/widescreen/reference.c` | not built |
| Install + guarded exe edits | `tools/widescreen.py` (`install`, called by `tools/relayout.py`) | final link |
| Receipt (assembled bytes + source hash) | `decomp/widescreen/resident.json` | |
| Options row | `tools/options_menus/widescreen_menu.c` | CE Options Menus 800A7500..800A77FF |
| Options import receipt | `decomp/widescreen/menu_import.json` | |
| Decompiled retail logic it touches | `decomp/main_executable/readable/frame_display.c` | |

Setting: bit 7 of expanded-save byte +0x91 (g_Save 800548CC + 0x91 = 8005495D after the relink).
The rival-pool writer and Controller Remap keep it on version-3 saves. Saved with SAVE DATA.

## Exe edits (installed after the relink, each guarded by the expected bytes)

| Address | Retail | CE |
|---|---|---|
| 8001EAC8 | `jal PutDispEnv` | `jal CE_WsPutDispEnv` (same argument) |
| 80017CDC..80017CFC | `li v0,0x199A` ... redundant `lui at` | load g_ViewAspectX; same stores; `sh v1,0x12(s0)` 3D mark |
| 8002DC28/30, 8002DEA8/B0, 8002E128/30, 8002E3C4/CC | `lui v0,0x6666` / `ori v0,v0,0x6667` | `lui v0,hi` / `lw v0,g_BillboardMagic` |
| 8002E6AC/B0 | same with a0 | same with a0 |

## Why resident, why assembly

The display and HUD step runs in every mode, so it must be in the executable. The executable
has no unused code left beyond small fragments, so it uses the old homes of character
tables that tools/native_tables.py moved (checked with
`notes/widescreen_20261101/vacated_slots.py`). Those slots total about 920 bytes in five
pieces, and the compiled C version needed about 1.3 KB, so the installed routine is
hand-scheduled MIPS with `reference.c` as its readable model.
# 2026-11-02 sprite sampling follow-up

The installed sprite-to-quad path uses exclusive UV endpoints u+w/v+h, with
page-edge 256 saturated to 255. Using v+h-1 dropped the last visible texel row
of score digits and popup text. Regression tests execute installed MIPS with
real score/pause dimensions. Evidence and remaining integration work:
`notes/widescreen_followup_20261102/HANDOFF.md`.

2026-11-03 packet ownership fix: the converter may allocate only inside the
finished frame's packet half, selected by `g_FrameParity ^ 1` after Game_Main
flips parity. Accepting either half let Kitty's ending cross 80086BC8; the
following frame overwrote those quads and left a self-linked GPU packet.
`test_conversion_stays_in_finished_frame_buffer` reproduces the spill with
the previous resident and verifies the other half remains untouched. Native
buffer setup/handoff is decompiled in main_executable/readable/frame_display.c.



2026-11-04 alignment correction: ws_pillar is at800527DC, aligned to4, with the
.ws_data payload32/36bytes. Original PutDispEnv80048840 performs lw env+16; the
old527DA record faults at527EA on CONTINUE. The new regression executes that
original SDK instruction, reproduces the retired address error, and reads the
aligned record. Native1P loss/CONTINUE returned to ready title state7; see
notes/gameplay_fixes_20261103/continue_aligned/results.json.
