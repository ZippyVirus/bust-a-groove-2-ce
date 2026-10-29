# Gas-O port log (native id 22, Bi-O template)

Started 2026-10-29. Labels: **Confirmed** (checked), **Likely**, **Unknown**. Shared rules belong in
docs/PORTING_BAG1.md (section "Second native-id port"); this is the per-port handoff.

## User decisions (2026-10-29)

- Port Gas-O and his stage; native id 22 (the id after Pinky's 21).
- Template Bi-O (BAG2 id 9), with no Bi-O remnants left in Gas-O.
- Select cell: the cell after Pinky's (object 21, screen position 22; its atlas tile at UV 132,112 is
  the gas-mask G icon), unlocked from the start.
- Select portrait: Bi-O's. Profile: male, age 15, 160 cm, 56 kg, 82/66/82.
- Select name label: user-supplied `tools/assets/gaso/select_name.tim` (176x34 4bpp, no CLUT).
- Song: USA version.

## Sources (BAG1 USA, read-only)

| File | Use |
|---|---|
| `PLAYER1E/P_GAS_A1.DFS` (8 children) | children 4, 5 model TIMs; 6 SFX bank 0x1800..0x180A; 7 name calls 0x2090/0x2091 (0x20F0 = "vs"); 3 DBI overlay (10184 B at 801DA778, bss 4180). Children 0-2 = BAG1 2D art, never used |
| `PLAYER2/P_GAS_A2.DFS` | model (62544 B), 84 clips, **prop model** (child 2, 1460 B) |
| `PLAYER3E/P_GAS_A3.DFS` | as A1, only child 4 differs (costume-2 TIM) |
| `PLAYER4/P_GAS_A4.DFS` | costume-2 model (different geometry); clips and prop identical to A2 |
| `STAGEE/ST_GAS.DFS` | stage (tools/gaso_stage.py, notes/gaso_port/STAGE.md) |
| `XA/DANCEXA2.XA` ch 1 | song, 2867 sectors (USA). Chart USA 800513DC[9] = 80051260: first beat 612, 8204 frames, 320 beats |

BAG1 tables at index 9: actor scale 800558FC = 116 (Heat 128); winner voice 80054E3C = 0x1804.
Overlay entries: node map 801DA7BC, hand 801DA8B0, init 801DB078, attack 801DAAA4, per-frame
801DAF54. His clips carry hand codes 0..6 and 0x76C..0x76E (gas effect) and one attack event
(type 0x10, value 1, frame 20 of clip 63). Fever = clips 82/83 (32 beats). **Confirmed** (tables, files).

## Layout (all Confirmed by construction; see the tools)

| Piece | Where |
|---|---|
| Archive rows | `native_tables.GASO_ROWS`: tex 196/198, model 200, alt tex 202/204, alt model 206, Fever 208, stage 210, preview 212 (P2 costume-2 model copies, aliased) |
| Assets | `decomp/gaso/assets/*.c` (C), `tools/gaso_assets.py` (packages on Bi-O rows 87/88, 123, 15) |
| Overlay | `decomp/gaso/overlay/*.c`, `tools/gaso_overlay.py` (subagent; notes/gaso_port/OVERLAY.md) |
| Tables | `native_tables`: TEMPLATES 22 -> 9; rows; WinnerVoice 0x2404; Fever row 208; VsNames "GAS-O" (80052800); HUD label record (0,248,65,7,1,0); CharDrawParam 77 (85*116/128; Bi-O's 98 drew him too tall) |
| HUD label | GAS-O from BAG2 HUD glyphs (G built from COMET's C, A PANDER, S STRIKE, -O BI-O) at (0,248) of his TIM 1, checked free of texels and UVs |
| Song | BUST2_04.XA channel 1 = XA track 25 (a filler Fever copy), duration 153 s (`tools/build_gaso.py`, `tools/gaso_studio.py`) |
| Stage | stage id 16, ring slot 15 (RANDOM 16), marker 0x90, added-stage list entry {0x90, 0x16, 210, 25} |
| Select | object 21 -> id 22 (800A8B30, tested before Pinky's 20 -> 21), clamp 0x17 (800A2128/44), unlock mask 0x7C07FF, profile/colour/label tables (C), setup 800A8260 (label upload, Bi-O portrait copy, preview row load to 800C7800), sheet 800A2E40, NameLabel_Draw object 21 |
| Campaign | route 22: remap to host stage 0; map record 117 (800485E4), G icon at sheet x 72..106 |
| Rivals pool | object 21 -> value 22 (select_pool.c) |
| Gate | `tools/test_gaso_port.py`, `test_port_identity` (PORTS/INHERITED), `bag1_ports.json` |

## Open / not done

- Stage preview `tools/assets/gaso/stage_preview.png` is a placeholder (gradient + text) until a
  screenshot of his stage replaces it.
- Dance View excludes him (as Pinky): `select_grid.c` ORs only 18/19/22 for game type 4.
- Endings, two-player VS input: not tested (as Pinky).
- Runtime evidence: see below.

## Runtime evidence (2026-10-29, candidate, cold boots, live card unchanged ef9334a2...)

Gate: `ce_c.py build` passed the mandatory port gate (92 tests; ports Frida, Hamm, Gas-O).
Harnesses: `runtime/select_load.py` (ONE PLAYER by real input), `runtime/ds.py` (manual menu
driving), `runtime/moves/gaso_moves.py` (anchor log; `--cpu 80` or `--observe` with DEBUG > P1 CPU
LEVEL 80 set in the menu, no RAM writes in the observe runs).

- **Select (ONE PLAYER):** cell 22 shows the G tile, Bi-O's portrait, the supplied GAS-O label and
  AGE 15 / HGT 160 / WGT 56 / 82 / 66 / 82 / MALE (`runtime/gaso_1p_select.png`). Cross stores
  packed 0x16 (native id 22). Confirmed.
- **Campaign match 1 (vs Kelly, Kelly's stage), P1 CPU 80:** his BAG1 model, HUD label GAS-O
  (`gaso_1p.png`); match to the result (LOSE), CONTINUE? with Gas-O, back to the title. 25 clips
  used; anchor dx -273..282, dz -661..451. Confirmed.
- **Debug Stage Select, Gas-O vs Heat on his stage (ring slot 15, stage 16):** preview panel shows
  the placeholder and the name GAS-O; the match runs all 320 beats of his chart; g_AddedStageTrack
  = 25 (his USA song); hype 2 reached (scores above 15000) without a crash; his attack (clip 74):
  the glass gas jar drops over Heat (`moves/gaso_stage_cpu80_attack_242/246.png`); he won
  35140-23630 and Fever Time ran (his clips 96 -> 102), then back to Options. Confirmed.
- **Debug, Heat vs Gas-O costume 2 on P2 (Circle), Heat's stage:** packed P2 0x36, alternate model
  and HUD label on the right (`moves/gaso_p2alt_heatstage_attack_121.png`), match to the result.
  Confirmed.
- **Anchors (observation):** in long finishers (clips 65/66) his permanent anchor drifts up to dz
  -826, and -1164 once at beat 270, while his rendered position stays within z -9..473 of the
  floor centre; the BAG1 soft clamp pulls it back (radius scales with his base 77). Hamm's
  largest was 584. Not a visual problem in these runs; watch it.

Not yet tested: campaign CPU route to Gas-O (rival on his stage, static gate only); the gas jar
being dodged/countered; his attack by human input (R1); P2 side on his own stage; floor
spotlight colour and smoke textures at hype changes (agent notes STAGE.md / OVERLAY.md s9);
Practice; Ending Viewer; two-player VS input. Dance View excludes him (as Pinky).
