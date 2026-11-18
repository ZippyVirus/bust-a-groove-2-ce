# "1st Groove" under the name on the US VS screen (2026-11-18)

User request: "Can you add the "1st Groove" under the characters name on the US vs screen, like it is on the CSS?"

Branch `claude/vs-first-groove-20261118` (worktree `.claude/worktrees/gas-o-animation-timing-1f911d`), on candidate
`afb0dac`. Test image `BAG2_build/tests/vs-first-groove-20261118`: gate 862 tests OK (857 + `test_vs_first_groove`),
all 12 port checks (`build1.log`).

## Baseline (retail + CE)

The US VS screen (Scene_LoadStep 80033324, CE_VsPresentationMode 2) draws on its first two frames only
(8008A2DC < 2, one per display buffer; the image then stays): portraits at OT 0xFFF, each name as a sprite centred at
(112 | 400, 0xCC) from the TimTable records 8005638C / 8005647C (w +0x10, h +0x12, clut +0x14 plus 0x40 per command
mode, tpage +0x16) at OT 0xFFE. Robo-Z Gold's name is 164x49, so a name ends at line 229: no room under it (visible
lines 8..231). No 1st Groove marking on that screen.

## Change (NEW CE)

- `decomp/main_executable/c_build/vs_first_groove.c` + `tools/vs_first_groove.py` (installed by `tools/roster.install`
  after vs_presentation and frida_hamm_ids, every replaced word guarded):
  - Scene_LoadStep's call at 800334B8 goes to `Vs_PresentationDraw` (800483BC, the NOP rest of the old
    CE_VsPresentationMode body), which calls CE_VsPresentationMode and, on the US screen's drawn frames, `Vs_FirstGroove`
    (8004A940) for both sides: a side with an id >= 19 gets the select screen's 1st Groove texture (VRAM (960,376),
    texture page 31, u 0 v 120, 132x16; `runtime/vs_vram.py` / `vs_vram.json`: unchanged from the VS screen's first
    call through four drawn frames) as a sprite one row under the name in the name's CLUT, and its name centre line is
    lifted until the label ends at line 231; every other side keeps 0xCC. `Vs_LabelSprite` (80047DDC) builds the
    DR_TPAGE + SPRT at the head of OT 0xFFE.
  - Name centre lines: 80033540 `lhu v0, 0x63C0(s2)` and 80033928 `lhu t0, 0x34(fp)` read 800563C0 / 800564B0 (the
    spare bytes of each TimTable's terminator record; no code reads them, checked over the executable and every
    module), initialised to 0xCC.
  - Room (the executable has none): the Frida/Hamm costume hooks retired by the id move (notes/hamm_frida_ids_20261118).
    Hamm's texture/model row hooks + their cave rest (80047DDC..80047E8F): the four callers call Archive_StartRead
    8001F5E8 directly (what the hooks did for every non-Hamm byte). The VS portrait/name helpers 8004A940..8004A9F7: compact
    native copies (6 words each, same registers) at the Hamm P2 cave 8003ACCC, the four callers retargeted.
- Tests: `tools/test_vs_first_groove.py` (unicorn: Heat (1G) v Comet label + lifted name and the exact primitive words,
  both sides, native pair and non-drawn frame untouched, name-only screen untouched, compact helpers = native table
  reads, call sites), in the gate; `test_frida_hamm_ids` reads Hamm's rows from the registry now.
- Docs: `docs/PORTING_BAG1.md` s0 VS rule.

## Runtime (own DuckStation C:/workspace/ds_robo_pool_20261117, MCP 2421, cold boots)

| Case | Result |
|---|---|
| VS Robo-Z (1G) v Kelly (1G), Heat (1G) v Comet, Strike (1G) v Shorty (1G) (`vs_sheet1.jpg`, `vs_zoom_robo_kelly.jpg`) | 1st Groove under each 1G name, in its colours, names lifted; Comet unchanged: PASS |
| VS Gas-O v Strike (1G): name-only screen (`vs_sheet_nameonly.jpg`) | GAS-O VS STRIKE through the compact name helpers: PASS |
| VS Frida v Hamm, Hamm alt v Frida alt (`ids_rt_check.json`) | ids 19/20, both costumes' rows and Hamm's prop load through Archive_StartRead: PASS |

The label is centred on its 132-pixel box as on the select screen (its ink ends at column 109, so it reads slightly left
of the name's centre, as there).
