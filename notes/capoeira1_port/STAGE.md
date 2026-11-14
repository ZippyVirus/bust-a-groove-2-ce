# Capoeira (1G): BAG1 Capoeira's stage (USA ST_KAPO, the round UFO interior) as roster stage 24 (2026-11-13)

Tool `tools/capoeira1_stage.py` (Kitty-N's / Shorty's recipe, `build() -> (package, slots, report)`), test
`tools/test_capoeira1_stage.py` (26 tests, all pass in the worktree, incl. the relink dry run and three unicorn runs).
Research: `tools/bag1_stage_research.py {inventory,coverage,fieldflow,calls,args} KAPO`; outputs and the listing in
`notes/capoeira1_port/stage/` (`lst.py` -> `usa_kapo_stage.lst`, `args.txt`, `fieldflow.csv`, `child2_usa.png` /
`child2_jp.png`). Built package: `BAG2_build/generated/capoeira1/stage/stage.dfs` + `stage_report.json` (worktree).
Nothing has run in the emulator (section 8).

## 1. Source and region (Confirmed: byte comparison)

`STAGEE/ST_KAPO.DFS`, 10 children: 0 DBI_ (12061 B + bss 1527, load 801E17B0, ends 801E4CC4), 1 SEDT (5 banks: bank 0
= stage effects 0x4A00 / 0x4A01, banks 1..4 announcers 0x3000), 2..7 TIMs, 8 model (43 nodes; node 0 a type-3 list of
18 points; no type-2 node), 9 camera paths (only the intro path, 150 frames). DRAW 801E2EBC / INIT 801E438C (BAG1
80056D7C[10] / 80058FC4[10]). Texture records: 80058F94[10] = 80058C94, 6 records + terminator (80058DB4) -> TEX.

JP differs in child 0 (separate compile) and **child 2**: a 4-bit TIM, 256x256 texels at VRAM (512,0), CLUT (960,32)
16x8. Same header and place; JP redrew the lower-right 128x128 quadrant (a hexagon floor tile, more mottled) and its CLUT
rows. No lettering. **USA used** (PLAN: USA stage).

## 2. Chart (one for both songs)

USA 800513DC[10] = 80051274 and JP 8004D980[10] = 8004D818 are byte-equal: first beat 650, 8355 frames, 256 beats,
sections (64,0)(16,1)(16,2)(32,0)(16,2)(16,1)(8,2)(8,1) + the implicit 80-beat type-0 tail. Packed like Hiro's (BAG1 type
0 -> BAG2 3, intro_beats 0) at `CHART_AT` = BASE+0x40 = 801DB1F8 (host slot 8004F280). Tracks 179 (USA) and 182 (JP)
both use it: no chart-choosing init (unlike Kitty-N (1G)), so no g_AddedStageTrack read and no EXCLUDE entry. Camera
solo ticks 522 (16*8355/256 = 522.2).

## 3. Code (Confirmed: listing, coverage)

- 801E17B0 is a padding word (0x30); code 801E17B4..801E43EC; INIT's light records follow. DRAW + INIT reach all 2830
  code words. **No jr/jalr** other than `jr ra`, no static or runtime call table.
- Heap: INIT calls 801E2AD4 with a0 (saved at 0x40(sp), stored at 801E4CC0) and returns a0 + **0x7D00** (two parities
  of 20 x 20 0x28-byte primitives, as Shorty's / Heat (BAG1)'s).
- No character access (no 80069390), no actor field, **no 80068704 game-flow flags** (the draw wrapper still keeps the
  shared flags/last-beat words; nothing reads them).

### Exe calls (`bag1_stage_research.py calls KAPO`)

Shared `frida_stage_ovl.CALLS` (8001DED8 -> 8001EEF8 RotMatrix, 8002A2B8 -> 80022D48 light fade, 8002ACA0 -> 80023504
light set-up, 800350E4 -> 8002D230 SFX play, 8004B4AC -> 800460DC, libgte/libgpu twins) plus 8004BF7C -> 80046AEC
(RotMatrixX, Shorty's), 8004B50C -> 8004613C (Gas-O's), 8004D044 -> 800482F4 (MoveImage), 8004FA6C -> 8004ADCC (Hiro's),
8004FB2C -> 8004AE8C (Shorty's). **Private copy**: 8004B5EC (176 B: GTE RTPT + NCLIP with depth / flag outputs through
stack pointers; no BAG2 window matches, no data reference, no call) at 801DBB08.

### Globals

Shared REMAP plus: hype 80068714 / 800979D0 -> BASE+0x700/0x701; records 80058C94.. -> TEX..; beat index 80068440 ->
g_BeatIndex 8005F7C0 (Gas-O's map, same table[i-1] use); **80061570 -> 8005E6B4** (shared REMAP: the DRAWENV isbg/r/g/b
word, which BAG2's frame update copies into both draw environments, 8001EABC / 8001EE64); **800613B0 -> the camera
block's shadow** 801DE58C (NEW for a port, section 5). Nothing unmapped. Spilled bases: none (lo-half scan asserted).

## 4. Field rewrites (5, each old value asserted; equal to the independent CFG scan)

| What | pc | BAG1 -> BAG2 |
|---|---|---|
| stage object nodes | 801E17D8, 801E2DBC | +0x0C -> +0x20 |
| node 0 mesh pointer (18-point list) | 801E17E4 | +0xDC -> +0x8C |
| spin loop first node (35) | 801E2DB0 `addiu s1, zero` | 0x2300 -> 0x1810 |
| spin loop step (every third node) | 801E2DE0 `addiu s1, s1` | -0x300 -> -0x210 |

Kept: the point list (mesh +4 / points x,y,z) and the two `lw a1, 0x28(node)` matrix-pointer reads (801E2DC8 / 801E2DD8;
BAG2 keeps the pointer at +0x28, Shorty's evidence). `args` lists no stage object through a0..a3 and no `sll 8` on an
argument.

## 5. Hype, spin, sound and background (from the listing)

- hype > 0 (801E191C): sets 801E46D5 and runs her hype-1 effect each frame (pause byte, frame step).
- hype change to 2 (801E2EF4): 801E46D2 = (beat index < 161); 801E2CF0(8): spin speed 8 and the stage sound **0x4A00**
  (0x4A01 for a negative speed, never requested); then one of two light presets into BAG1's light-fade block (chosen by
  801E46D2), faded by 8002A2B8 every frame. Every other frame 801E2CF0(0): angle 801E46D0 += speed * frame step,
  capped at 800, and nodes 35, 32, .., 2 get RotMatrix(node, node+0x28) then RotMatrixX(angle, node+0x28).
- Sounds: ids -> 0x5000 / 0x5001 in the code (801E2D20 / 801E2D24) and in her SEDT bank 0 before the shared
  `stage_sound_bank` (Heat (BAG1)'s recipe; bank 0 stays the stage-effects bank host stage 0 opens).
- Background clear (DRAW's tail 801E42F8): 8005E6B4 = 0 while the director phase < 2 (intro; no clear), 0xC0C0C001
  (clear to light grey) at hype 2 with 801E46D2 clear (the late-song hype-2 case), else 1 (clear to black). BAG1's
  director phase 800613B0 is 0 at intro start, 1 at set-up and 2 while running (BAG1 8001859C / 80018878 / 8001988C).
  The frida_camera block copies the director with its state (state + 0x100 is that word, written by the two copied
  stores); camera.c `Bag1Camera_Restart` zeroes the 0x200-byte state at every (re)start, standing in for BAG1's intro
  reset (8001988C is outside the copied range). BAG2 scene writers set 8005E6B4 back to 1 (80024D70, 80025700, 800329C4,
  80035498, ...).

Executed (unicorn, `test_capoeira1_stage`): the init entry; 801E2CF0(8) plays 0x5000 once, angle 16 at frame step 2, and
RotMatrix / RotMatrixX get nodes 35..2 at stride 0xB0 with their +0x28 pointers; DRAW's tail gives 0 / 0 / 1 / 1 /
0xC0C0C001 / 1 for (phase, hype, 46D2) = (0,2,0) (1,0,0) (2,0,0) (2,1,0) (2,2,0) (2,2,1).

## 6. Presentation (shared, as every ported stage)

frida_camera director with BAG1 event handlers (Fever / win / lose), score-lead cap (`score_limit_patches(..,
camera_base)`), camera block 801DBBC0, camera.c at 801DF110 (3224 B), ported camera paths (her 150-frame intro + BAG1
common dance paths + native result paths, 28), lamp/lottery bonus callback (`stage_bonus_bridge.install`, update slot
80052F10 = 801E1780), stage sound bank by the shared policy.

## 7. Values for the registry / build

- `capoeira1_stage.build()[0]`: 447,688 B (DBI_ 39,692 + sounds 144,040 + 6 TIMs + model 41,352 + camblock).
- Layout: timeline BASE..+0x1B, chart 801DB1F8, stub 801DB2B8, init 801DB2C0, draw wrapper 801DB6B8, hype 801DB8B8 /
  prev 801DB8B9 / flags 801DB8BC / last beat 801DB8C0, records 801DB9B8 (slot 80055F64), copy 801DBB08, camera block
  801DBBC0 (phase shadow 801DE58C), camera C 801DF110, private end 801DFDA8 (< bonus 801E1780 < OLD), body end
  **801E4CC4** (PACKAGE_LIMIT 801E9DA4).
- Slots: Gas-O's host values except slot 12 (Main 80013E18 = `jal FridaCamera_Update` 801DF110); `gaso_comparison() ==
  [12]`.
- Registry stage entry (main session): `"stage": {"id": 24, "track": 179, "module": "capoeira1_stage", "name_from": 10,
  "alt_track": 182, "alt_bit": <next free>}`; stage row 623. No `native_tables.EXCLUDE` entry (no g_AddedStageTrack read).
- Gate: `check_port_compatibility.py` needs `test_capoeira1_stage`; `test_stage_bonus_bridge` (STAGES row 623 + module)
  and `test_ported_end_shots.Pool` (Capoeira 2 entries) are updated and pass only once the port is registered and built.

## 8. Not verified / runtime checks

Nothing ran in an emulator; no BAG1 side-by-side yet. To check (and against BAG1 USA on Capoeira's stage):
- intro path and the home shot; whether the screen is clean with no background clear during the intro (phase < 2) and
  in Practice / Dance View, where the camera stays on the fly-in path and the phase may never reach 2;
- floor grids (both parities), CLUT animation, node-0 point effect;
- hype 1 effect; hype 2: spin of the 12 ring nodes (direction / pivot as BAG1's), the 0x5000 whoosh, light preset, and
  the grey clear when hype 2 comes late; that 8005E6B4 returns to 1 on the result / VS screens;
- Fever / win / lose shots, Pause RETRY (state zeroed -> intro again), a whole CPU match to the result, VS and 1P campaign
  on stage 24.
