# Gas-O stage port (BAG1 ST_GAS.DFS -> BAG2 stage-overlay ABI)

Started 2026-10-29. Scope: the stage package builder `tools/gaso_stage.py`, its static tests
`tools/test_gaso_stage.py` and the research scripts in `notes/gaso_port/research/`. Not in scope
(integration session): archive row 210, the added-stage list entry, XA track 25, `native_tables`
CODE_ROWS registration, the build and runtime tests.

Labels: **Confirmed** (direct evidence: bytes, code, offline execution), **Likely** (strong
evidence, not runtime-verified), **Unknown**. "Offline" = checked by the tools and the tests, not
in the running game.

Output: `python tools/gaso_stage.py` -> `BAG2_build/generated/gaso/stage/stage.dfs` (390352 B) and
`stage_report.json`. Tests: `python -m unittest test_gaso_stage` from `tools/` (20 tests; pytest
also collects them, but pytest is not installed in this Python).

## 1. Source (BAG1 USA, read-only)

`STAGEE/ST_GAS.DFS`, 7 children (Confirmed, `research/stage_inventory.py`):

| # | Size | Content | Package use |
|---|---|---|---|
| 0 | 15702 | DBI_: code+data 0x3D4A, bss 0x856, at 801E17B0..801E5D50 | relocated body |
| 1 | 97432 | SEDT: 4 banks, each one BAG1 announcer id 0x3000; no effects bank | replaced by `stage_sound_bank` = Heat's effects bank + native announcers (byte-identical to Heat's 144344 B SEDT, as Pinky/Hamm) |
| 2-4 | ~33 KB each | TIM gasst1/2/3 (records 80058BD4/C04/C34) | records 0..2 |
| 5 | 35764 | model, 33 nodes (node 16 = type-3 point list, 34 points) | `bag1conv.convert` -> 37300 B, parses |
| 6 | 1812 | 1 camera path (intro, 150 frames) | path 0 of the 28 |

Entries (Confirmed, same tables that gave Pinky's 801E2900/801E3374 at index 6): DRAW 801E22C8 =
80056D7C[9], INIT 801E41E0 = 80058FC4[9]. Texture records: per-stage table 80058F94[9] = 80058BD4
(index 6 = 80058844 is Pinky's, 3 = 800582A4 Hamm's). Code 801E1808..801E5388; 0x58 B of light/matrix
constants precede it, light records and the particle UV table (801E545C) follow it.

Chart (Confirmed, USA table 800513DC[9] = 80051260): first beat frame 612, 8204 frames, 320 beats;
sections 128 both / 16 P1 / 16 P2 / 32 both / 16 P2 / 16 P1, tail 96 both (BAG1 0 -> BAG2 3).
Packed (intro beats 0) into 24 B at BASE+0x40.

What it looks like (offline render `research/stage_model.png`, `research/render_stage.py`): a domed
gas chamber; the dome is red panels with skull/gas-mask motifs around a yellow light strip, over a
grey steel lower wall with hazard stripes and smoke vents.

## 2. Coverage and indirect calls

- **Confirmed (offline):** no switch table; five `jalr v0` at 801E266C, 801E29CC, 801E2A2C, 801E2F8C,
  801E31D0. Each calls through a table the code fills in its own bss just before (801E5510,
  801E5518, 801E5530, 801E5538, 801E5548), indexed by the pause byte (801E266C) or by the hype-2
  sub-state halfwords 801E5670/801E5672. Only reached at hype 2 (`lb 80068714 == 2` at 801E2628) -
  the exact shape of Hamm's hype-2 crash.
- The 14 possible targets (801E296C, 29E4, 29EC, 2A44, 2C5C, 2ED0, 2F48, 2FA4, 3128, 3178, 31E8,
  37FC, 3AF8, 3F30) are found by iterating the constant propagation to a fixed point over every
  lui/addiu that forms an in-code address (`gaso_stage.jalr_targets`); the build asserts both the
  site list and the target list, and every target is a function start (preceded by `jr ra`).
- With DRAW+INIT only, coverage is incomplete (test asserts it); with the 14 targets all
  **3808 of 3808 code words** are reached. The table pointers are body addresses (unchanged: the
  body stays at 801E17B0), so they need no relocation; only the reachability matters.

## 3. Data references (86 lo fixes at 73 lui sites, 0 unmapped)

Shared REMAP (Frida/Hamm/Pinky evidence): sin table 80051B74, identity matrix 80054374, world-screen
800613B8, camera counter 8006141C, pause 800674A4, light block pointer 80069368, character table
80069390, frame counter / OT / frame delta / buffer index 800774DC..EC, stage object 800979D4.
New for Gas-O:

| BAG1 | BAG2 | Status | Evidence |
|---|---|---|---|
| 80058BD4..80058C94 (3 records + terminator) | BASE+0x800 private records | Likely (= Pinky/Hamm block) | record format identical (Frida REMAP note); children 2..4 in record order |
| 80068714 hype | BASE+0x700 | Confirmed pattern | draw wrapper, thresholds 5000/14999 (BAG1 15000/45000 /3); 800979D0 is never read by his stage |
| 80058FF4 common sprite records (kyotu00..view1) | 80055FCC g_HudSprites | Likely | his particle routine reads +0x16 (record 0 tpage) and +0xA4 (record 3 CLUT, +0x2C0 = 11 rows down); BAG2 80019878/80019888 read the same two fields of 80055FCC. BAG1 G_COMM_E children 1/4 = BAG2 row 8 children 1/4 (same VRAM positions; CLUT row 11 identical). The 9 smoke-puff sprites (UV table 801E545C) differ by 0..46 texels per sprite: same puffs, slightly retouched (`research/common_tims.py`, `particles_bag1.png` / `particles_bag2.png`) |
| 80068440 beat index | 8005F7C0 | Likely (strong) | BAG1 80021AD0 indexes beat table 80068458 as [i-1]; BAG2 80016FEC does the same with 8005F7C0 / 8005F7E0 (notes/FRIDA_TESTER_FIXES.md: 8005F7C0 is a beat index). His draw uses `beat % 16` (7, 15) to pulse a panel |

No lui/lo constant pairs that are not addresses (NOT_ADDRESSES is empty; Pinky had 80010003).

## 4. Calls (`research/calls_map.py`, byte search; funcmap only as a hint)

| BAG1 | BAG2 | Evidence |
|---|---|---|
| 80019D0C | 80035C48 | 84 B identical |
| 80019DC0 | 80035CFC | 192 B identical except its call 80019D60 -> 80035C9C (96 B identical) |
| 8004ACCC | 8004588C | 352 B identical |
| 8004B408 | 80047B4C | 88 B identical |
| 8004B50C | 8004613C | 40 B identical (not in the funcmap) |
| 8004C11C | 80046C8C | Pinky P2 (only its rcossin table address differs) |
| 8004D044 | 800482F4 | masked match; 5 words differ = libgpu-internal data/call addresses (Hamm's map) |
| 800500EC | 8004B5CC | BIOS A0:2B (memset) stub, 12 B identical |
| 800500FC, 8004AFFC/B02C/B08C, 8004BA5C, 8004FB0C | shared `frida_stage_ovl.CALLS` | exact/masked matches re-checked by the test |
| 8002A2B8, 8002ACA0 | 80022D48, 80023504 | shared light routines (field-for-field, runtime-tested on all ports) |
| 80035F10 (billboard) | private copy at 801E5D50 | as Pinky (no BAG2 twin); its 80056D48 -> 80052E10 |

No SFX calls: the stage plays no sounds of its own.

## 5. Struct rewrites (89, each old immediate asserted)

Found by `research/fieldflow.py`: register tags (stage object from 800979D4, pointers loaded from it,
character table 80069390 and actors loaded from it) flow along the CFG with delay slots, calls and
joins. The test requires the set of rewritten pcs to equal exactly what the scan finds. The earlier
linear scan (`objscan.py`, Pinky's method) missed accesses that occur >80 instructions after the
pointer load; it is kept only as history.

| Field | BAG1 -> BAG2 | Sites | Status |
|---|---|---|---|
| stage object per-object matrices | +0x14 -> +0x28 | 26 | Confirmed shared table (docs s6) |
| stage object positions | +0x18 -> +0x2C | 11 | Confirmed shared table |
| stage object scales | +0x1C -> +0x30 | 39 | shared table, Hamm runtime; his code pulses X/Z scale by sin*0.1875 |
| stage object nodes | +0x0C -> +0x20 | 3 | Confirmed shared table |
| node 16 mesh pointer | 0x10DC -> 0xB8C (16*0xB0+0x8C) | 3 | node stride/mesh Confirmed (Pinky: BAG1 800299A4 vs BAG2 80022290); type-3 runtime +4 data pointer Likely (Pinky Q3) |
| actor x position (z at +8) | +0x36F4 -> +0x810 | 1 | Confirmed (Frida, runtime) |
| actor colour matrix column 0 | +0x4420/26/2C -> +0x157C/82/88 | 6 | Likely (Pinky's column 1 offsets) |

Not present: per-node matrices +0x10 (Hamm's pitfall), clip fields +0x70/+0x74, node type +0xF0,
variable node indexing (all eight `sll 8` are sin*768 arithmetic, not a node stride). Actor byte +0
(active) kept: BAG2 800289F4 reads the companion actor's +0 the same way (Likely). Offsets inside
MATRIX/VECTOR records (obj+0x14[i]+0..0x1C etc.) are unchanged.

What the stage does (Likely, from code): per frame, a light fade (80022D48); each actor slot standing
inside one of four floor quads (node 16 points 0..15, scaled 3/8 = 1536/4096, transformed by object
matrix 0) gets colour column 0 = 0x1800, others 0x800 (spotlight squares); hype 1 and 2 speed up a
counter (801E5562, caps 0x80 / 0x200); a beat-synced (beat % 16) panel pulse; hype 2 runs a state
machine (the jalr tables) that animates objects and emits smoke puffs from node-16 points 16..33 with
the billboard routine.

## 6. Package layout and host values

BASE 801DB1B8: timeline (Heat's 28 B) at +0, chart at +0x40, stub/init wrapper +0x100, draw wrapper
+0x500, hype bytes +0x700/0x701, records +0x800; body 801E17B0..801E5D50 (bss zeroed), billboard
801E5D50, camera block 801E5FA8, camera.c 801E94F0 (2072 B). **End 801E9D08** (< 801F0000; DBI 60240 B).

Slots (same 14 keys and order as Hamm/Pinky; tested): 80052F10 = 80052F78 = 801DB2B8 (stub),
80052F44 = 801DB6B8 (draw), 80055F98 = 801DB2C0 (init), 8004F280 = 801DB1F8 (chart),
80052E50/80/B0/E0 = 801DB1B8/BC/C4/CC, 8005674C/50/54 = 1536, 80013E18 = 0C07A53C (jal
FridaCamera_Update 801E94F0), 80055F64 = 801DB9B8 (records).

Camera (offline, tested): shared `camera.c` via `bag1_stage_presentation.compile_camera`;
`score_limit_patches('Gas-O - Stage', 801E5FA8)` applied; director angle 801E92AC -> `j
FridaCamera_Angle` + nop; solo floor executed (eye Y >= 128); director exit delay slot nop; no fixed
149/150 constant; his 150-frame intro path runs to the BAG1 home shot eye (0,752,4000) -> (0,752,0)
on the retail exe at tick 340; 28 paths = his intro + 21 BAG1 common + 6 native Heat (22..27);
solo ticks 410.

## 7. Must be runtime-tested (nothing here has run in the game)

1. Load (Debug Stage Select and the campaign/CPU route): stage renders; no bus error (requires the
   stage row in `native_tables.CODE_ROWS` so the relink moves 8008A2C8 etc.; Pinky's black screen).
2. Every hype level, forcing scores in RAM if needed: hype 1 (leading 5000) and hype 2 (14999) -
   hype 2 enters all five jalr tables and the smoke routine (80055FCC records; check the puffs look
   right in VRAM page 512,256 / CLUT 992,75).
3. Floor-spotlight colour on both dancers and companions (char+0x157C column 0): does BAG2's
   light/colour update overwrite it after the stage draw? Check on P1 and P2.
4. Beat-synced panel pulse (8005F7C0) and the hype counter.
5. Intro fly-in and hold, Ready/Go, solos (orbit + floor), attack camera (both sides), Fever, result
   paths (4 s), replay/second match on the same stage (bss state 801E5670/5672 is reset by INIT's
   801E45E8 call - Likely).
6. Pause during hype 2 (the 801E266C table is indexed by the pause byte 8005E7C4).

## 8. Open questions

- 80055FCC records are loaded during matches (HUD gauge uses records 0 and 4): Likely; a mismatch
  would only show wrong smoke textures.
- Type-3 mesh runtime layout in BAG2 (+4 data pointer) for node 16 (same assumption as Pinky's node 2).
- The INIT free-memory contract (a0 in, new end out) as Pinky's (Likely).
