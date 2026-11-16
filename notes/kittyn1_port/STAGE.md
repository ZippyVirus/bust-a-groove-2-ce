# Kitty-N (1G): BAG1 Kitty-N's stage (USA ST_KITY, the rooftop) as roster stage 23 (2026-11-13)

Tool `tools/kittyn1_stage.py` (Hiro's / Shorty's recipe, `build() -> (package, slots, report)`), test
`tools/test_kittyn1_stage.py` (21 tests: 20 pass in the worktree, the relink dry run needs the Studio manifest, see s8). Research: `tools/bag1_stage_research.py {inventory,coverage,fieldflow,calls,args}
KITY`; outputs and the listing in `notes/kittyn1_port/stage/` (`lst.py` -> `usa_kity_stage.lst`, `args.txt`,
`fieldflow.csv`). Built package: `BAG2_build/generated/kittyn1/stage/stage.dfs` + `stage_report.json` (worktree).
Nothing has run in the emulator (section 8).

## 1. Source and region (Confirmed: byte comparison)

`STAGEE/ST_KITY.DFS`, 13 children: 0 DBI_ (13324 B + bss 8240, load 801E17B0, ends 801E6BEC), 1 SEDT (15 banks),
2..10 TIMs (child 10 a 256-byte 4-bit TIM), 11 model (12 nodes; node 0 a type-3 list of 48 points; no type-2 node),
12 camera paths (only the intro path, 150 frames). JP differs only in child 0 (separate compile). DRAW 801E2FC4 /
INIT 801E47FC (BAG1 80056D7C[7] / 80058FC4[7]). Texture records: 80058F94[7] = 800588D4, 9 records + terminator
(80058A84, zero CLUT/rect fields) -> TEX (BASE+0x800).

## 2. Two charts (NEW for a port) and the chart-choosing init (NEW CE code)

| | table | chart | first beat / frames / beats | package |
|---|---|---|---|---|
| USA ("Bust A Groove", track 193) | SCUS 800513DC[7] | 80051230 | 870 / 7397 / 272 | `CHART_AT` = BASE+0x40 = **801DB1F8** |
| JP ("Aozora no Knife", track 195) | SLPS_012.32 8004D980[7] | 8004D7D4 | 1065 / 7393 / 272 | `ALT_CHART` = BASE+0x80 = **801DB238** |

Both: sections (72,0)(16,1)(16,2)(80,0)(16,2)(16,1)(16,2)(16,1)(8,2)(8,1) + implicit 8-beat tail, packed like Hiro's
(BAG1 type 0 -> BAG2 3, intro_beats 0, 32 B in a 0x40 slot); identical to `build_kittyn1.song_chart('USA'/'JP')`
(tested). BASE+0x80..0xFF was zero in every earlier layout (timeline 0..0x1B, chart 0x40..0x7F, stub 0x100).
Camera solo ticks 435 for both (16*7397/272 = 435.0, 16*7393/272 = 434.9): the camera is built from the USA timing.

Selection (main session's design, roster.c has no free bytes): the init entry (host slot 80055F98 = BASE+0x108,
801DB2C0) clears hype/previous hype/flags/last beat (as Shorty's), then reads the byte g_AddedStageTrack 80052684
(set by Roster_StageLoad before the stage loads) and stores ALT_CHART to g_ChartTable[0] 8004F280 when it is 195,
else BASE+0x40, and jumps to BAG1's INIT with a0 (heap) untouched (`j INIT` / `sw t4, 0(t1)` in the delay slot; the
`lbu` is followed by two instructions before its use). Ordering (main session's evidence): the init runs from the
scene loader 80032A9C via 80031DE0 and from Match_ReplayReset 80032220; Chart_Load reads 8004F280 later (Match_Prepare
step 3, 8001E360). Both addresses are absolute: `relayout.linked` leaves 80052684 and 8004F280 unchanged (checked
against the primary's Studio manifest). Test `test_init_chooses_the_chart_by_track` runs the wrapper (BAG1 INIT
stubbed) for tracks 195, 193, 0, 206 and checks 8004F280 and the cleared bytes.

## 3. Code (Confirmed: listing, coverage)

- 801E17B0 is a padding word (0x2D); code 801E17B4..801E4858; light records, UV and particle tables follow.
  DRAW + INIT reach all 3113 code words. **No jr/jalr** other than `jr ra`, no static or runtime call table.
- Heap: INIT calls 801E2C48 with a0, which stores it at 801E4BC0 and returns a0 + **0x5A00** (two parity buffers of
  16 x 18 POLY_FT4 floor tiles, 0x28 B; 801E2C90 / 801E2E34 / 801E2E60 asserted). DRAW indexes the buffer by the
  double-buffer index 800774EC * 0x2D00 (801E1B08..801E1B24: the only `sll 8`, arithmetic).
- No character access (no 80069390), no sound call, no actor field.

### Exe calls (`bag1_stage_research.py calls KITY`)

Shared `frida_stage_ovl.CALLS` (incl. 8002A2B8 -> 80022D48 light fade and 8002ACA0 -> 80023504 light set-up: no byte
twins, Frida's map, Frida's stage calls both the same way) plus exact twins 8004D044 -> 800482F4 (MoveImage),
8004F96C -> 8004ACFC (Hiro's), 8004FAAC -> 8004AE0C, 8004FBAC -> 8004AF0C (Pinky's). Private copies (no BAG2 twin):
80035A30 (628 B, billboard + world matrix) at 801DBB98, 80035F10 (600 B, billboard) at 801DBE0C, 80036AE8 (932 B,
projected sprite) at 801DC064; their own data refs (80056D48, 800613B8, 80051B74) and calls are all shared-map.

### Globals

Shared REMAP (packet pointer, matrices, sin table, pause byte, light-fade block 80069168.. -> 80060710.., light
pointer 80069368, frame counter 800774DC, OT 800774E4, frame delta 800774E8, double-buffer index 800774EC) plus:
hype 80068714 / 800979D0 -> BASE+0x700/0x701; flags 80068704 -> BASE+0x704; records 800588D4.. -> TEX..; common
sprites 80058FF4 -> g_HudSprites 80055FCC. Nothing unmapped. **Spilled bases:** the lo-half scan
(`unrelocated_lo_halves`, asserted in build() and tested) finds none: her only spilled values (record 0 in t1 at
801E2CBC/801E2CFC) are full addresses whose addiu was relocated, and the lui-only bases she keeps (t3 = 0x801E) are
her own body.

## 4. Field rewrites (2, each old value asserted; equal to the independent CFG scan)

| What | pc | BAG1 -> BAG2 |
|---|---|---|
| stage object nodes | 801E307C | +0x0C -> +0x20 |
| node 0 mesh pointer (48-point type-3 list) | 801E3084 | +0xDC -> +0x8C (node 0, BAG2 stride irrelevant) |

The scan's other rows are the point list (mesh +4 pointer, +8 count, points x/y/z at 0/2/4, stride 8): same layout
after bag1conv, kept. DRAW's a0 (the object in BAG2) is never read; `args` lists every a0..a3 access: her bss particle
pools (801E4BCC x 128 x 0x1C, 801E59CC x 128 x 0x24), primitives, OT (0x3FFC/0x3FF8/-0x180 off the OT pointer) and
records; none is the stage object.

## 5. Hype and effects (from the listing; all plain jal)

- every frame: floor grid (801E19E0, scratchpad transform, 16 x 18 tiles from TIM child 2); CLUT animation (801E17B4:
  MoveImage of one CLUT row of record 2, index from the frame counter, as Kelly's 801E17B4); two billboards per node-0
  point (DRAW 801E30BC..801E321C, record 0 / record 8 CLUTs; CLUT row 9, or 1 on the frame a beat passes: **flag bit
  0x01**, the only flag test, 801E3078; table 801E4B58); screen-space quads built from the camera matrix (801E3224.., records 1 / 5; a backdrop or sky by its shape, Likely, not looked at).
- hype > 0 (801E1D4C): a rising-sparkle sequence (state 801E6BCC 0 -> 1 -> 2, 801E6BCE countdown, four particles
  from 801E2558) drawn with 80035A30 and the common kyotu00 sprites: CLUT row = frame 0..15, UVs 801E4A88. BAG2's
  g_HudSprites record 0 is the same TIM at the same VRAM place with identical 16 CLUT rows (tested); the 16 frames'
  texels differ by 0..85 (Gas-O's "retouched puffs" finding).
- hype >= 2 (801E2488): 801E2800 spawns particles into the 801E59CC pool, drawn by 801E28F8 with 80036AE8 (records
  0 / 8).
- hype change (801E44B0, hype != previous): hype 1 loads light preset 801E4918 / 801E4978 into the BAG1 light-fade
  block, hype 0 or 2 loads 801E49CC / 801E4A2C; then 8002A2B8 fades every frame. INIT's 8002ACA0 sets the starting
  lights (801E4858 / 801E4864 / 801E48C4).

## 6. Presentation (shared, as every ported stage)

frida_camera director with BAG1 event handlers, score-lead cap (`score_limit_patches('Kitty-N (BAG1) - Stage', ...)`),
camera.c at 801DF960 (3224 B), ported camera paths (her 150-frame intro + BAG1 common dance paths + native result
paths, 28), lamp/lottery bonus callback (`stage_bonus_bridge.install`, update slot 80052F10 = 801E1780), stage sound
bank by the shared policy (her stage code plays nothing).

## 7. Values for the registry / build

- `kittyn1_stage.build()[0]`: 438,672 B (DBI_ 47,668 + sounds 144,344 + 9 TIMs + model 19,840 + camblock); native
  stage rows reach 517,844 B.
- Layout: timeline BASE..+0x1B, USA chart 801DB1F8, JP chart 801DB238, stub 801DB2B8, init 801DB2C0, draw wrapper
  801DB6B8, hype 801DB8B8 / prev 801DB8B9 / flags 801DB8BC / last beat 801DB8C0, records 801DB9B8 (slot 80055F64),
  copies 801DBB98.., camera block 801DC410, camera C 801DF960, private end 801E05F8 (< bonus 801E1780 < OLD 801E17B0),
  body end **801E6BEC** (PACKAGE_LIMIT 801E9DA4).
- Slots: Gas-O's host values except slot 12 (Main 80013E18 = `jal FridaCamera_Update` 801DF960);
  `gaso_comparison() == [12]`.
- Shared files (not edited here): `test_stage_bonus_bridge.STAGES` needs `'Kitty-N (BAG1)': 615` and `kittyn1_stage` in
  the generated-stages module tuple; `check_port_compatibility.py` needs `test_kittyn1_stage`; registry stage entry
  `"stage": {"id": 23, "track": 193, "module": "kittyn1_stage", ...}` with the alt track 195 (no record alt chart).

## 8. Not verified / runtime checks

Nothing ran. `test_relink_dry_run` needs `BAG2_build/generated/ghidra/workspace.json`, which the worktree lacks; run
against the primary's manifest (read-only) it flags nothing. To check in the emulator (and against BAG1 USA, Kitty-N
v Kitty-N on her stage, hype forced through 80068714 / 800979D0):
- the JP track (195) gets the JP chart: 8004F280 = 801DB238 after the stage loads, first beat at 1065 and Ready/Go /
  commands on the beat; USA (193) 801DB1F8 / 870; also after Pause RETRY (Match_ReplayReset re-runs init);
- intro path (150 frames) and the home shot; floor grid both parities; CLUT animation;
- node-0 billboards and their beat flash; backdrop;
- hype 1: sparkle sequence (kyotu00 puffs on BAG2's sheet) and light preset change; hype 2: particles and the
  preset back; hype back to 0;
- Fever / win / lose shots, a whole CPU match to the result, VS and 1P campaign on stage 23.
