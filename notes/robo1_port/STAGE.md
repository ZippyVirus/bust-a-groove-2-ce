# Robo-Z (1G): BAG1 Robo-Z's stage (USA ST_ROBO, the night city) as roster stage 25 (2026-11-14)

Tool `tools/robo1_stage.py` (Kitty-N's recipe, `build() -> (package, slots, report)`), stage C
`decomp/robo1/stage/robo1_stage.c` (NEW CE code, compiled with the shared `camera.c` into the package's private gap),
test `tools/test_robo1_stage.py` (27 tests, 26 pass in the worktree; `test_roster_reads_are_kept_out_of_the_relink`
waits for the `native_tables.EXCLUDE` entries, section 9). Research: `research/STAGE11_BAG1.md` (every BAG1 stage-11
site, 1P vs VS), `tools/bag1_stage_research.py {inventory,coverage,fieldflow,calls,args} ROBO`, listing
`stage/usa_robo_stage.lst`. BAG1 runtime (main session, 2026-11-14): `runtime/bag1/boss_1p_actors.json`,
`vs_proxy_actors.json`, shots `b2/b4/b7.png` (1P boss) and `v1..v4.png` (VS proxy). Built package (worktree):
`BAG2_build/generated/robo1/stage/stage.dfs` + `stage_report.json`. Nothing has run in BAG2 (section 10).
The C build needs the PS1 compiler: `BAG2_MIPS_BIN` = the primary checkout's `tools/toolchains/psn00bsdk-0.24/bin`
in the worktree.

## 1. Source and region (Confirmed: byte comparison)

`STAGEE/ST_ROBO.DFS`, 12 children: 0 DBI_ (18122 B + bss 4516, load 801E17B0, ends 801E7020), 1 SEDT (bank 0 = his
effects 0x4B00..0x4B05, banks 1..5 BAG1 announcers 0x3000), 2..9 TIMs (8), 10 model (41 nodes, no type-2 node,
node 12 a type-3 list of 2 points), 11 camera paths (17: intro 130 frames, spline 240, boss shots 5 x 240, dancer
shots 5 x 240, Fever-sequence shots 5 x 120). JP differs in child 0 only (separate compile); USA is used (one song,
USA). DRAW 801E4C84 / INIT 801E5870 (BAG1 80056D7C[11] / 80058FC4[11]). Texture records 80058F94[11] = 80058DE4,
8 records + terminator -> TEX (BASE+0x800).

## 2. Chart (one, USA)

SCUS 800513DC[11] = 8005128C: first beat 818, 6768 frames, 264 beats, sections (32,0)(16,1)(16,2)(8,1)(8,2)(8,1)(8,2)
(64,0)(8,2)(8,1)(8,2)(8,1)(32,0)(16,1)(16,2) + implicit tail (8,0); packed as Kitty-N's / Hiro's
(`kittyn1_stage.pack_chart`: BAG1 type 0 -> BAG2 3, intro_beats 0) at `CHART_AT` = BASE+0x40 = 801DB1F8, the host
chart slot 8004F280's value. Camera solo ticks 410 (16*6768/264 = 410.2). Track 198 (BUST2E21 channel 6).

## 3. Code (Confirmed: listing, coverage)

Code 801E17E8..801E5974 (4195 words); 801E17B0 is padding, 801E17B4[5] and 801E17CC[7] are **runtime jump tables**
(object types, `jr v0` at 801E3184; floor-tile UV rotation, `jr v0` at 801E49A4), 801E17C8 a zero word. Entries: DRAW,
INIT and all twelve table targets (801E318C 801E364C 801E3AE0 801E4010 801E41A0; 801E49AC 801E49C8 801E49D8 801E4A0C
801E4A50 801E4A94 801E4AF0); with them every code word is reached (asserted). The tables keep their words (the body
keeps its load address). No other indirect jump, no static call table.

Spilled lui (Hiro's freeze class): 801E228C `lui t0, 0x8005`, t0 saved at 0x48(sp) across RotTransPers4, then BAG1's
packet pointer 80056D48 as `0x6D48(t0)` at 801E2334 / 801E2344 -> 0x2E10 (BAG2 80052E10, same hi half). The
unrelocated-lo-half scan then finds nothing.

### Exe calls
Shared table plus 8004D044 -> 800482F4 (MoveImage), 8004B56C -> 8004619C (RotTransPers4), 8004B53C -> 8004616C
(36 B exact twin); 80035A30 (billboard + world matrix) is a private copy (Heat (BAG1)'s / Kitty-N's); BAG1's
fixed-slot SFX player 80034F40 -> the `sfx` wrapper onto BAG2 8002D230 (Heat (BAG1)'s / Frida's).

### Globals
hype 80068714 -> BASE+0x700; flags 80068704 -> BASE+0x704 (bits 0x01 at 801E24A0 / 801E2968 and 0x40 at 801E2988,
Kitty-N's draw wrapper: beat passed / song over); 80061560 (game mode: 3/4 = Practice / Dance View) and 8006872A
(Dance View side) -> private zero bytes (only the 1P/VS preset rule applies); 80067498 (== 100 mutes his sounds) ->
private zero; texture records 80058DE4..; common sprites 80059008.. -> BAG2 g_HudSprites (Kitty-N's map); the rest by
`frida_stage_ovl.REMAP`.

### Sounds
Bank-0 effects 0x4B00..0x4B05 -> 0x5000..0x5005 in the SEDT and in his only id table 801E5BA4 (5 halfwords, asserted:
no other halfword or immediate in his code/data); then `stage_sound_bank` keeps that bank as effects and appends BAG2
Heat's announcers (BAG1 announcers dropped). Callers: 800350E4 at 801E33B8 / 801E376C / 801E3C54, 80034F40 at
801E3CE4 / 801E3E04.

## 4. Field rewrites (each old value asserted)

| what | sites | BAG1 -> BAG2 |
|---|---|---|
| per-object matrices | 801E434C | +0x14 -> +0x28 |
| node type through nodes, index << 8 | 801E1E70, 801E4334, 801E43AC (`sll 8` at +4) | `j hook; lw v1, 0x20(base)`: hook = index * 0xB0 + nodes, store at +0xA0, back to 801E1E80 / 801E4348 / 801E43BC (Kelly's stride pitfall; the shifts are all in `arg_accesses`) |
| character colour matrix (flash 801E54EC..801E57F4) | 30 lhu/sh | +0x4420.. -> +0x157C.. (Gas-O / Pinky / Hiro map) |
| character back colour | 801E5568 | addiu +0x4440 -> +0x159C (Likely: same block layout) |
| giant search | 801E3030..801E3134 | replaced (section 6) |
| side-0 CPU flag | 801E58A0 (INIT preset), 801E5548 (flash side) | `jal t_side0_*`: 1 when the boss is side 0 |

## 5. 1P vs VS in BAG1 (research/STAGE11_BAG1.md; runtime 2026-11-14)

BAG1 keys everything on GIANT(actor) = id 11 with the CPU flag (+5), so: **1P vs CPU Robo-Z** = giant Robo-Z at the
origin at full scale (128), hidden under the street (+0x43A0 = 0x1000) until every dancer's pre-song motion 0x69 (XA
clock 2*T0 - T1 - 0x1DB), where he plays his rise clip 0x54 (4 beats); the human on node-12 point [side] at scale/8
(runtime: Heat scale 16 at about (-1495, 1096, -1489)); human root motion /8; lean camera on the stage spline clamped
+-0x1000, boss solo shots when he solos, mirrored when he is side 0; light preset B when side 0 is the CPU; walkers
wander after he rises, idlers/runners explode near him; his second draw pass. **VS** (runtime proxy: CPU flag
cleared) = two tiny dancers (scale 16) on opposite rooftops (-1490, 1095, -1490) / (+1450, 1096, -1460), root motion
/8 for both, normal lean arc, the stage-11 dancer and Fever shot lists, preset A, no giant-triggered explosions.

## 6. What CE reproduces (decomp/robo1/stage/robo1_stage.c, robo1_stage.py)

**One predicate**, `Robo1_BossSide()`: boss side = g_ActiveSide ^ 1 when g_GameType == 1, g_CE_DebugRoute[0] != 3
(not a Debug Stage Select match, user decision), the slot holds a bound roster character (g_PlayerCharacter[side] ==
25 + side) and g_Roster[side] == 38; otherwise 2 = no boss (VS rules: 2P VS, Debug Stage Select, Practice, Dance View,
endings). Cached at stage INIT (also re-run by Match_ReplayReset) and every frame in ROBO_STATE (BASE+0x70C: boss
side, boss actor, his +0x43A0; BASE+0x724 tiny flags per actor slot). Tested for every game type 0..5, debug markers
2/3, both sides, another roster id, BAG2 Robo-Z Gold with a stale g_Roster.

| BAG1 behaviour | CE |
|---|---|
| placement (800307AC) | `Bag1Stage_ApplyFraming` (this stage's own, replacing the shared one that camera.c calls first every frame): after the shared `Bag1Stage_ApplyActorScale` (132/85, once per bind: the frame it changes the base scale is a fresh bind), the boss side goes to X = Z = 0 at the framed scale; every other dancer gets scale, base scale, model offsets (+0x1534, camera height) and +0x38 (= BAG1 +0x34) divided by 8 and anchor/current/spawn = node-12 point [side] * 1536 >> 12 (BAG1's rounding) + its Y offset / 8. Companions keep their offset to their dancer (784/520 framing, /8 when tiny), which is BAG1's own companion/id-10 rule (0x280 -> 0x50, 0x100 -> 0x20). Retry does not rebind; Match_ReplayReset restores current values from what was set (tested). Unicorn: VS both 16 at (-+1462, 1000, -1506); boss either side 132 at the origin. |
| giant hidden / rise | Before the rise tick his current Y = anchor + 0x1000; then up linearly over 4 beats; afterwards the engine owns Y (absolute per-frame writes: a Retry replays it). The crowd sees +0x43A0 = 0x1000 then 0 at the tick (BAG1). **Approximation**: the rise clip 0x54 is not played (section 8). |
| camera director | The shared BAG1 director (frida_camera) built with 800979D4 -> FAKE_PTR (BASE+0x720) -> a fake stage object (byte 0 = 11, +0x68 = ROBO_PATHS): every BAG1 S11 branch is taken on this stage (20 fake-stage reads, all byte 0 or +0x68, asserted). Its 22 GIANT/HUMAN actor tests (DIRECTOR_SITES) are `jal` trampolines: id = 11 / CPU = 1 for the boss actor, else 0 (HUMAN = not boss; BAG1 equal in 1P and VS). Each site: not in a delay slot, a harmless delay slot, the BAG1 function saves ra (asserted). So 1P: spline lean camera +-0x1000, mirrored for a side-0 boss, boss solo shots; VS: normal arc, stage dancer shots +0x1C, Fever shots +0x30, closer orbits. |
| path table | ROBO_PATHS (17 words), filled every frame: [0] = the list's path 0 (intro); [1..10] = ST_ROBO paths 1..10 after the 28-entry list's terminator in the same camera child; [11] = [8] (byte-identical); [12..16] = ST_ROBO paths 12..16 in the stage window (DBI_PATHS 801E7020: 5 pointers, then the paths). Section 7 explains the memory budget. |
| intro | BAG1 path 0 by camera.c; mirrored (eye/target X negated, then Angle + BuildMatrix again) before the song starts when the boss is side 0. |
| light preset / flash | INIT's and the flash's side-0 tests -> "boss is side 0": 1P human P2 -> preset B and flash side swapped; else A (BAG1's practical cases). |
| crowd | `Robo1_GiantQuery` (s1 = XZ distance from his spawn +0x810/+0x818, s0 = +0x43A0; none -> 0x7FFFFFFF): walkers, idlers, runners and explosions as BAG1. |
| Fever / win / lose | shared camera.c (ported paths 22..27 kept). |

## 7. Memory budget and the camera child (runtime 2026-11-14, main session)

The first builds froze at the first frame (black screen, an interrupt storm: the main thread never executed again).
Bisection on the task emulator: the character was fine on other stages, any dancer froze on this stage, and the
same stage with 40 KB of zero padding in place of the 16 extra paths froze too. Cause: the scene loader keeps the
stage model and camera child in a heap (from about 800A2xxx); later allocations start right after it (800C4000 in
the working build) and run up to player 1's model buffer at 800DDF98. With ST_ROBO's paths appended the kept data
was 142,588 B (natives at most 102,932) and the allocations overran player 1's model. The stage row is also read
whole into the shared load buffer at 800DDF98 (natives at most 517,844 B; this row was 537,104 B).
Design now (tools/robo1_stage.py, gated by test_robo1_stage):
- the camera child's list is exactly the 28-slot ABI the compatibility gate checks (native result paths at 22..27);
- the BAG1 director here always takes its stage-11 branches, which read the common "global bank" (paths+1) only at
  entries 0..5 and 10 (S11_GLOBAL_USED: BAG1 800190B0, 80018E10, 800194BC); the other 14 entries are 1-frame stubs;
- ST_ROBO paths 1..10 follow the list's terminator, path 11 = path 8, paths 12..16 live after the stage body
  (DBI_PATHS 801E7020; package end 801E8C68 < PACKAGE_LIMIT);
- announcers: Robo-Z Gold's own two stage announcer banks (row 241) in place of Heat's four;
- kept data 98,696 B (KEPT_LIMIT 102,208 = the first build that ran), file 441,188 B (FILE_LIMIT 517,844).

## 7a. Root motion (done: robo1_studio.root_motion_edits)

BAG1 80015EC4 divides a tiny (non-CPU) dancer's root-motion offset by 8. BAG2's twin Clip_RootOffset 800128CC does so
natively only for stage byte 0 == 11 and actor +7 == 0. The routine is rewritten in place (same size): on this stage
(g_AddedStageTrack 198) the flag ROBO_TINY[actor +5] (written every frame by Robo1Stage_Frame) selects the same >> 3;
every other stage, stage 11 included, keeps the retail result (test_robo1_studio runs retail and rewrite side by side).

## 8. Approximated or left out

- **Rise clip**: robo1_rise_clip (BAG1 clip 84 = 0x54, `decomp/robo1/assets/robo1_rise.c`) is not played; a 4-beat
  linear Y ramp stands in. Playing it needs a clip slot of his block.
  Since 2026-11-19 the ramp's end (the landing) fires the clip's frame-44 events: sound 0x2D04 (Robo-Z (1G) only)
  and 0x18 frames of camera shake, re-applied on the director's pose (`notes/robo1_stage_fixes_20261119/HANDOFF.md`).
- **Second draw pass** for the giant (BAG1 80031470, exe-side) and the stage-11 **OT +0x90** stage sort (80037BE8):
  executable behaviour, not reproduced.
- Tiny dancers keep BAG2's native Y offsets scaled /8.
- Practice / Dance View: never a boss; preset A. Demo/attract: none known on this stage.
- BAG2's native stage-11 engine paths (g_Stage11Side 801EA08C, /14 scaling) are not used.

## 9. Registry / build values (done)

- Registry stage entry `{"id": 25, "track": 198, "module": "robo1_stage", "name_from": 11}`; ring after stage 11.
- g_Roster (RosterState, a final address in the new data area) is read by the asm `roster:` reader at ROSTER_READ
  801DB2F4; `robo1_stage.linked_ranges()` makes the relink keep its lui/lbu/lbu as built (native_tables.linked_ranges
  asks a stage module now). EXCLUDE does not apply: it only covers table readers.
- The reader loads byte 1 first: the first version used `lbu v1` in the next instruction's operand (load delay), so
  the boss never appeared in DuckStation while unicorn passed; test_no_load_delay_hazards_in_the_stage_code.

## 10. Runtime (task DuckStation 2386, cold boots, image BAG2_build/tests/robo1; runtime/robo_rt.py + robo_modes.py)

| Mode | Result |
|---|---|
| robodebug: Debug Stage Select, P1 Robo-Z (1G) v CPU Comet on stage 25 | PASS: VS rule, both scale 16 on the rooftop points, track 198, chart 801DB1F8 (818), BAG1 solo shots |
| robovs: 2P VS, P1 Robo-Z Gold v P2 Robo-Z (1G), stage 25 | PASS: no giant, both tiny |
| robocpu: ONE PLAYER, P1 Heat, first rival Robo-Z (1G) (route written at select) | PASS: boss side 1, giant at the origin scale 132, Heat 16 on the rooftop (`shots/robocpu_cpu_boss.png` matches BAG1 `runtime/bag1/shots/b2.png`) |
| stageonly / charonly bisection | see section 7 |

## 11. Superseded rule (2026-11-14, giant Robo-Z on either side)

User request 2026-11-14: Robo-Z is a giant whenever he dances on this stage or on BAG2 Robo-Z Gold's, on either side,
with BAG1's boss camera. `Robo1_GiantMask()` replaces `Robo1_BossSide()`: in 1P and VS (Debug Stage Select too) every
side holding a Robo-Z (Gold or (1G)) is a giant; two giants stand at the origin (P2) and under the left rooftop (P1,
node 37 hidden, walls behind it textured); the camera's boss is P2 when he is a giant. BAG1 800379D8's OT offset is now
reproduced (section 8 listed it as left out). Record: `notes/robo_giant_20261114/HANDOFF.md`.
