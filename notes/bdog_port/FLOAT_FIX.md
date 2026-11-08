# Burger Dog floating above the floor: fix (2026-11-07)

Request (Dylan, via the project chat): fix Burger Dog floating midair in game.

## Reproduction (Confirmed)

Candidate `BAG2_build/candidate` (BAG2CE_USA.bin 553904fe...), DuckStation MCP 2346, cold boot, Debug Stage
Select, P1 Burger Dog (CPU 80) v Comet on Hamm's stage. His shadow sits on the floor and his feet hang well
above it in every clip (`runtime/float/f2.png`). Actor slot 25: scale 90 (58 x 132/85, the BAG1-stage
framing), spawn/permanent Y 0.

Not original behaviour: BAG1 has him on the floor. A CE port regression.

## Cause (Confirmed)

- BAG1's bind (SCUS_942.63 800309D0..80030A04) sets the y of its {x, y, z} bind position (sp+0x14, passed
  to 800320C0) from an if-chain on the BAG1 id: 12 (Columbo) -0x40, **13 (Burger Dog) -0x50**, 5 +0x38.
- BAG2's Actor_BindData does the same for its secrets (`80052C9C[id - 12]`, s16: -88 -80 -88 -40 -236 -144).
  CE's range fix limits that to ids 12..18, so roster slots 25/26 read 0. The port never carried BAG1's -80.
- Pose math (method; the pose script was scratch, the runtime scripts are in `runtime/float/`): root height of each clip plus the lowest posed
  vertex (BAG2 Heat's overlay track map) is about 0 for Heat (BAG1), Gas-O and BAG2 Heat, and +3000..+5000
  model units for Burger Dog's own clips, about 19% of his hip height: about 77 world units at scale 90.
- Runtime: writing his permanent Y (+0x14BC) to -80 put his feet on the shadow; +80 lifted him further
  (`runtime/float/crop_y80.png`: rows 0, -80, +80). Negative lowers.

## Fix (NEW CE, link time)

- `tools/roster.py draw_offset_hook`: Actor_BindData's range fix (80029390, 15 words, guarded) reads ids
  12..26 from a signed-byte table in units of 4 at 80052C7C, the vacated CharDrawParam slot (guarded: its
  retail bytes). Retail 12..17 unchanged (every value is a multiple of 4), 18..24 zero.
- Every roster record writes its slot's byte: `bag1_draw_offset` (BAG1 units) x 85/128 / 4, rounded.
  Burger Dog: -80 -> -13 (-52); on Hamm's BAG1-framed stage the shared helper scales it by 132/85 to -81.
- Registry: `tools/bag1_ports.json` roster Burger Dog `bag1_draw_offset: -80`. Gate:
  `test_bdog_port.test_floor_offset`. Readable C: `decomp/main_executable/readable/actor_floor_offset.c`;
  annotations: Actor_BindData evidence, global `g_SecretFloorOffset` 80052C9C (Ghidra rename not applied).

## Verification (test image `BAG2_build/tests/bdog-floor`, cold boots, DuckStation MCP 2346, P1 CPU 80)

Build (BIN sha256 dc53ca73...b7ebbc737b): `ce_build.py build --experiment community --out BAG2_build/tests/bdog-floor`: gate 386 tests OK,
"BAG1 compatibility checks passed" for all seven ports. `test_bdog_port.test_floor_offset` and
`test_stage_actor_scale` pass against it. Table bytes read back in RAM: `ea ec ea f6 c5 dc 00 ...` (retail
12..17 unchanged) and the bound slot's `f3` (-13).

| Run | Result |
|---|---|
| Debug, P1 Burger Dog v Comet, Hamm's stage (`runtime/float/verify.py hamm`) | slot 25 scale 90, spawn/permanent Y -81; feet on the shadow in every sampled clip (`float/crop_hamm_fixed.png`); anchors dx -183..135, dz -114..184 |
| Debug, same, native stage 0 (`verify.py native 0`) | scale 58, Y -52, grounded (`float/crop_native_fixed.png`) |
| VS, P1 Hamm v P2 Burger Dog (`bdog_rt.py rostervs`) | ALL PASS; slot 26 Y -81, P1 (id 0, Hamm costume) Y 0 |
| ONE PLAYER as Burger Dog (`bdog_rt.py roster1p`) | ALL PASS; slot 25 Y -52 on the first node; CPU M-Doi (id 15) keeps retail -40 (`float/onep_1.png`) |

Before the fix (candidate 553904fe...): `float/f2.png` (float), `float/crop_y80.png` (RAM experiment).

Not run: a whole match to the result screen, the attack/flattening on the fixed image, Fever, mirror
match, retail secrets other than M-Doi (static check covers the table), PAL/real hardware.
