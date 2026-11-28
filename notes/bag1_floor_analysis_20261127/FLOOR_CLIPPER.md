# The BAG1 ports' floor clipper (2026-11-27)

User: "Fix what's not covered" -- among the open items, the black wedge at the bottom of the picture on Heat (1G)'s
stage (stage 17) when a camera sits just above the floor (eye y 29..263).

## Cause (BAG1_STAGE_DRAW.md)

BAG1's floor routine, byte-identical in five ported stages apart from the grid origin and the tile pitch, keeps a tile
only when ONE corner's depth (otz = SZ / 4) lies in 96..4191. With the eye just above the floor the nearest tile rows
have corners behind the camera or nearer than 96, so they are dropped whole and the bottom of the picture shows the
clear colour. BAG1 itself has the same behaviour; its camera paths seldom sit that low, ours do (the camera now follows
BAG1's paths without the old eye-Y clamp, BAG1_CAMERA.md item 1).

| row | stage | routine | grid origin | pitch |
|----:|-------|---------|------------:|------:|
| 49  | Hamm (14), also Burger Dog | 801E1928 | -5240 | 524 |
| 210 | Gas-O (16) | 801E1A7C | -7360 | 736 |
| 230 | Heat (1G) (17) | 801E2984 | -8480 | 848 |
| 591 | Kelly (1G) (20) | 801E1A1C | -6400 | 640 |
| 623 | Capoeira (1G) (24) | 801E27E8 | -5440 | 544 |
| 599 | Shorty (1G) / Columbo (1G) (21), variant B | 801E1AE8 | -6400 | 640 |
| 615 | Kitty-N (1G) (23), variant C | 801E19E8 | -5760 | 640 |

The same routine in three register forms (bag1_floor_glue.S table): variant A (the five above), B (packet a1, row a2,
depth pointer a3, every tile linked at the ordering table's far end, next tile +0x274) and C (A's registers on an
18 x 16 grid: depths 0x98 after the screen points, next tile +0x29C, a packet depth of 0 means no tile). The hook site,
BAG1's x test and the grid constants sit at the same offsets in all three. On the 640-pitch floors BAG1 covers the
bottom of the picture down to an eye of about 60; below that the wedge appears there too (model: eye 10 -> 128 of 960
cells). Hiro (1G), Robo-Z (1G), Frida and Pinky have other floor code; Strike (1G) has no floor routine.

## Fix: one clipper, in the Game Flow Extension

- `decomp/ports/bag1_floor.c`: Hamm's 2026-11-19 clipper (retired with his own floor code the same day) made generic:
  `Floor_OffPicture` (quick skip on BAG1's GTE results), `Floor_Near` (view-space transform, near plane z = 4 and a
  960 x 464 guard band, Sutherland-Hodgman, POLY_FT3 fans with the tile's colour, CLUT, texture page, UVs and OT
  entry; corners left whole beyond H/2 keep BAG1's GTE point, so no cracks), `Floor_Hook`.
- `decomp/ports/bag1_floor_glue.S`: `Floor_Depth` / `Floor_DepthB` / `Floor_DepthC`, extension entries 6..8
  (`GFX_E_FLOOR`, `_B`, `_C`), one per variant, into one shared body. Called with `jal` from the
  routine's tile loop head (routine + 0x14C, BAG1's depth-test load), so ra = routine + 0x154; the grid constants
  are read from the routine's own code (ra - 0xF8, ra - 0xE8). All four corners in BAG1's window (OR of SZ - 384 below
  2^14): back to BAG1's x test (ra + 0x14). All behind the camera or beyond the far limit: the variant's next tile
  (ra + 0x138 / 0x120 / 0x148). Otherwise the C clipper (`Floor_Variant` selects the depth offset, the ordering-table
  rule and Kitty-N's empty tiles), then the next tile.
- `Floor_Hook` (from `Gfx_Frame`, every displayed match frame): on a ported stage (`g_StagePreDraw[0]` = 801DB6B8) each
  table address that holds BAG1's routine untouched gets the `jal`; FlushCache once after. Studio and the disc keep
  BAG1's bytes: the stage overlays are also drawn in modes without the extension (Dance View), where a call into
  801FA000 would run whatever is there. A stage load or a Retry restores BAG1's bytes and the next frame hooks again.
- `tools/port_floor.py`: the extension build (game_flow_extension.install) scans every stage overlay of the prelink
  BUST2.BIN for the routine's signature and requires the addresses found to equal `floor_at` exactly.

## Evidence

- `tools/test_port_floor.py` (in the port gate; unicorn, the game's Camera_LookAt / Camera_BuildView, GTE model +
  RTPT/NCDS, each variant's own routine from the build: Heat (1G), Shorty (1G), Kitty-N (1G), the linked extension
  image): at eye (0, 30, -3000) looking level BAG1 covers 0 of 64 bottom-row cells in all three (Heat 192, Shorty /
  Kitty-N 448 of 960 cells), the hooked routines 64 of 64 and all 960; every cell BAG1 covers stays covered; at an
  ordinary eye (0, 1400, -5200) the same BAG1 tiles (130 / 164 / 132) and the same cover. Floor_Hook writes each
  variant's own entry and nothing else; a non-port stage and Strike (1G)'s overlay are left alone.
  Model sweep (eye 4..60, level and diagonal views): nothing below the horizon uncovered.
- Cost in the model: about +25k instructions on the floor (the glue on all tiles, C on about 40 edge tiles and the
  row that crosses the camera plane). One 30 fps frame is about 1.13M CPU cycles.
- Runtime, disc combat-rebalance-ap (variant A only), harness VS Heat v Kitty-N CPU 100 on Heat (1G)'s stage 17
  (`runtime/floor_ab.py`): the routine's hook site reads `jal 801FA030` at the first dancing frame and at the end of
  the song. Low shots (`shots/ap_heat1_low.png`, frame-exact with `--pause`: `ap_heat1_p_low.png`,
  `ap_heat1_p60_low.png`): at eye 18, 85, 165 and 244 the floor reaches the bottom edge. A first unpaused shot showed
  black at the lower left while the eye changed 9 -> 128 within the capture (a camera cut); the paused capture of
  the same shot (eye 85) is whole. Eyes below 0 keep BAG1's whole-floor skip (unchanged).
- Frame cost, same span (28 s after the dancing starts, 1,800 vblanks, `runtime/floor_cost.py`, debug interpreter with
  I-cache misses): ap state avg 98,823 / max 112,107 ticks, CPU end avg 103,538 / max 116,365 (82 % of 141,500); ao
  (no clipper) 94,271 / 107,896 and 99,233 / 112,059 (79 %). +4.3k ticks (3 % of a 30 fps frame); 899 of 899 frames
  stayed at 2 vblanks on both discs.
- Disc combat-rebalance-aq (all three variants; port gate 1,014 tests OK, 1 skipped; BAG1 compatibility 13 ports):
  Shorty (1G)'s stage 21 hooks `jal 801FA038`, Kitty-N (1G)'s stage 23 `jal 801FA040`, from the first dancing frame to
  the end of the song (`runtime/aq_stage21.json`, `aq_stage23.json`, frame-exact shots `shots/aq_b_c_low.png`): at eye
  34..121 the floor reaches the bottom edge. One Kitty-N frame (eye 40) shows the city below a straight floor edge:
  her floor is an octagonal platform (`runtime/kitty_holes.json`, packet depths read in play: the grid's corners are
  empty tiles, BAG1's own design), not the wedge.

## The two other open camera items, seen in play on the same discs

- Capoeira (1G)'s pair midpoint (BAG1_CAMERA.md items 6/7), disc ap, VS P1 Capoeira (1G) (object 10, R1 x2) v Kitty-N
  on stage 24 (`runtime/pair_ab.py`, `ap_capo1.json`): an execute breakpoint on the offset helper's store (801DCCB8)
  stopped at every duo-shot start (6 in the song). For his actor (slot id 25, BRANCH 10) the helper returned x -1046 =
  (2 x spawn -784 + companion -1523 - main -999) >> 1, BAG1's pair midpoint, all three times; Kitty-N kept her spawn
  784. Shots: `shots/ap_capo1_sheet.png` (both aliens framed in his solos).
- Fever close-ups (item 5b), disc aq, Heat (1G)'s stage, P1 held at max(60,000, P2 + 30,000) from six beats before the
  chart's end (FORCED, recorded; CPU 100 v 100 otherwise ties, and a Draw has no Fever) (`runtime/fever_ab.py`;
  camera state 801DEA7C, extras 801DF3B4 decoded from the helper's own `la`): Fever flag 0x200, the path counter runs
  0 -> 129; in `aq_fever17e` BAG1's 1-in-4 roll gave no close-ups, in `aq_fever17f` it did (flag set by the game, no
  write): cuts at counters 117, 122 and 128 (BAG1's 0x71..0x80 window), eye 3,236..4,966 from the target in random
  directions (BAG1 1,000..5,095), target y 860 = standing + hip at 128, 712 = the winner's root y 434 + chest node 277
  at 117; then path 10 at half speed after 0x80. Shots `shots/aq_fever17f_close.png`.
