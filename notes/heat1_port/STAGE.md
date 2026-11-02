# BAG1 Heat stage port (BAG1 ST_HEAT.DFS -> BAG2 stage-overlay ABI)

**Layout changed after this was written (2026-11-02, VS crash fix):** the private copies and the
camera block + camera C now sit in the gap before the body (from BASE+0x950), so the package ends at
801E6944, not 801EADF4. Addresses below that place them after the bss are the original layout.

Started 2026-11-02. Scope: the stage package builder `tools/heat1_stage.py`, its static tests
`tools/test_heat1_stage.py` and the research scripts in `notes/heat1_port/research/`. Not in scope
(integration session): archive row 230, the added-stage list entry, the XA track, `native_tables`
CODE_ROWS registration, `bag1_ports.json`, the build and runtime tests.

Labels: **Confirmed** (direct evidence: bytes, code, offline execution), **Likely** (strong
evidence, not runtime-verified), **Unknown**. "Offline" = checked by the tools and the tests, not
in the running game. Nothing in this file has run in the game yet.

Output: `python tools/heat1_stage.py` -> `BAG2_build/generated/heat1/stage/stage.dfs` (473664 B) and
`stage_report.json`. Tests: `python -m unittest test_heat1_stage` from `tools/` (30 tests, OK).
Offline render: `research/render_stage.py` -> `research/stage_model.png`.

## 1. Source (BAG1 USA, read-only)

`STAGEE/ST_HEAT.DFS`, 10 children (Confirmed, `research/stage_inventory.py`):

| # | Size | Content | Package use |
|---|---|---|---|
| 0 | 12933 | DBI_: code+data 0x3279, bss 0x1F1B, at 801E17B0..801E6944 | relocated body |
| 1 | 124688 | SEDT: 5 banks; bank 0 = one effect id 0x4000, banks 1..4 = BAG1 announcer 0x3000 | his bank 0 (renumbered 0x5000) + BAG2 Heat's four announcer banks via the shared `stage_sound_bank` (143792 B) |
| 2-7 | ~33 KB each | six 4-bit TIMs (BAG1 records 80057FA4 + 48*i) | records 0..5, children in record order |
| 8 | 17424 | model, 14 nodes (node 4 = type-3 point list, 76 points) | `bag1conv.convert` -> 18048 B, parses |
| 9 | 2172 | 1 camera path (intro, 180 frames) | path 0 of the 28 |

Entries (Confirmed, same tables that gave Gas-O index 9 and Pinky index 6): DRAW 801E358C =
80056D7C[0], INIT 801E4698 = 80058FC4[0]. Texture records: per-stage table 80058F94[0] = 80057FA4
(six records + terminator; the next stage's block starts at 800580F4). Code 801E17B4..801E48F0 (the
word at 801E17B0 is a zero `xor`; the first function, 801E17B4, is called from INIT); light records,
primitive templates and the panel UV table (801E4A24) follow, 313 B of literal data with no pointers.

Chart (Confirmed, USA table 800513DC[0] = 8005118C, index = BAG1 song id = Heat's id 0, the same
indexing that gave the runtime-tested Hamm/Pinky/Gas-O charts): first beat frame **816**, **6565**
frames, **256** beats; sections 64 both / 8 P1 / 8 P2 / 16 P1 / 16 P2 / 8 P1 / 8 P2, implicit tail
128 both (BAG1 type 0 -> BAG2 3). Packed (intro beats 0) into 26 B at BASE+0x40.

What it looks like (offline render, textures approximate): a wooden pavilion frame with a pyramid
roof, a band of red flame/tribal glyph panels under the eaves, and small crates on the floor. Much of
the stage is drawn by his code, not the model (section 5).

## 2. Coverage and indirect calls

- **Confirmed (offline):** his code has **no `jalr` and no `jr` other than `jr ra`**, and no lui/addiu
  pair forms an in-code address (no runtime-built call table, no switch table). The inventory's only
  "indirect" hit (801E48F0) is literal data after END_CODE. DRAW + INIT alone reach **3151 of 3151**
  code words (`research/stage_coverage.py`); `heat1_stage.build()` asserts the empty jalr list, the
  empty code-pointer list and full coverage, so a changed derivation fails the build (Hamm's hype-2
  crash cannot recur silently).
- The private copies (below) contain no `jr`/`jalr` other than `jr ra` and no absolute `j` (asserted).

## 3. Data references (92 lo fixes at 60 lui sites, 0 unmapped)

Shared REMAP (Frida/Hamm/Pinky/Gas-O evidence): sin table 80051B74, primitive pointer 80056D48,
world-screen 800613B8, camera MATRIX 2 800613E8, camera counter 8006141C, pause 800674A4, light-fade
block 800691B0/80069220/80069308 (uniform -0x8A58), light block pointer 80069368, frame counter / OT /
frame delta / buffer index 800774DC..EC, stage object 800979D4. New for this stage:

| BAG1 | BAG2 | Status | Evidence |
|---|---|---|---|
| 80057FA4..800580F4 (6 records + terminator; read: rec 0 base, rec 1 +0x14, rec 4/5 +0x14/+0x16) | BASE+0x800 private records (801DB9B8) | Likely (= Pinky/Gas-O/Hamm block) | record format identical; children 2..7 in record order |
| 80068714 hype | BASE+0x700 (801DB8B8) | Confirmed pattern | draw wrapper, thresholds 5000/14999 (BAG1 15000/45000 / 3) |
| 800979D0 previous hype | BASE+0x701 | Confirmed pattern (Pinky) | written after his draw, as BAG1 80037A5C |
| **80068704 game-flow flags** | BASE+0x704 (801DB8BC), kept by the draw wrapper | Likely | see below |

**80068704** (BAG1 global flags word, no BAG2 counterpart). His four loads (801E1A4C, 801E1B10,
801E1B64, 801E1C28) test only `& 1` and `& 0x40` (asserted). BAG1 sets bit 0 at 800219CC when the
song clock passes beat_time[80068440] (and increments that beat index), clearing it otherwise; it sets
0x40 at 80021C18 once the beat index reaches 80068782 = the chart's beat count (stored at 8002542C)
at a bar tick. The draw wrapper rebuilds both bits each frame from BAG2's beat index 8005F7C0
(g_BeatIndex, Likely as BAG1 80068440: Gas-O evidence) and the chart's beat count (256):
bit 0 = the index rose since the last frame (BASE+0x708 keeps the last index), bit 0x40 = index >= 256.
Differences: BAG1 also waits >= 5 frames after the bar beat before 0x40 (about 5 frames earlier
here); after a retry the index falls back to 0 and only resets the stored value (no spurious beat).
Executed offline (`test_draw_wrapper_keeps_hype_and_flags`). BAG2's own flow ends the dance when the
index passes 8005FCA2 (the same count), so 0x40 is reached in BAG2 too (Likely).

Camera MATRIX 2 (800613E8 -> 8005E500): he reads m00/m02/m20/m22 for a ratan2 yaw exactly as the
runtime-tested Frida and Hamm stages do (tested).

## 4. Calls (`research/calls_map.py`, byte search; funcmap only as a hint)

| BAG1 | BAG2 | Evidence |
|---|---|---|
| 8001E1A4 | 8001F278 | Confirmed equivalent: 119 words, identical once s0/s2 (and their two stack slots) are swapped and one `move s3, zero` moved out of a delay slot is put back; its two local `j` land at the same offsets; callees 8004B6B4/8004B1DC/8004B1BC = BAG2 80047BDC/8004601C/80045FFC byte-identical (test) |
| 8004B56C | 8004619C | RotTransPers4, 120 B identical |
| 80034F40 (SFX, fixed voice slot) | wrapper BASE+0x120 -> 8002D230 (first free slot) | Frida's `sfx_slot` (frida_stage_ovl, runtime-tested on Frida): a0=id, a1=a2, a2=a3, a3=[sp+16] |
| 80035A30 (billboard + world matrix) | private copy 801E6944 (628 B) | no byte twin; BAG2 8002DB48 rescales the size by projection distance (Gas-O OVERLAY.md); copy keeps BAG1's look. Data 80056D48/800613B8, calls all shared |
| 80036AE8 (projected sprite) | private copy 801E6BB8 (932 B) | Frida's private copy (no BAG2 twin); data 80051B74/80056D48/800613B8 |
| 8004A86C (libgte LoadAverageShort12) | private copy 801E6F5C (136 B) | not linked in BAG2 (byte search: absent); BAG2's game-code twins 800120EC/80022CF4 read MAC (not the saturated IR) and keep the pad; pure GTE, no data, no calls |
| 8002A2B8, 8002ACA0 | 80022D48, 80023504 | shared light routines (field-for-field, runtime-tested on all ports) |
| 8004A5BC, 8004AFFC, 8004B02C, 8004B08C, 8004B47C, 8004B4AC, 8004C45C, 8004FA0C, 8004FB0C, 800500FC | shared `frida_stage_ovl.CALLS` | exact/masked matches re-checked by the test |

Sound: one effect, played by 801E2014 through 80034F40 slot 20 with id 0x4000, a2=a3=[sp+16]=-1,
at most once every 30 frames (counter 801E693C, decremented at 801E22F0). BAG2 numbers stage effects
0x50xx (BAG2 Heat bank 0 = 0x5000..0x5007, Frida's 0x420n -> 0x500n), so the id is rewritten to 0x5000
in the code (801E2234, asserted) and in his SEDT (`sedt_renumber(..., {0x4000: 0x5000})`) before the
shared `stage_sound_bank`, which then keeps his bank as the effects bank (selected by the 0x50xx id)
followed by BAG2 Heat's complete announcer banks (his BAG1 announcers are dropped by that policy).
Tested: bank ids [[0x5000], BAG2 announcers...], his tone header/body bytes unchanged.

## 5. Struct rewrites (4, each old immediate asserted) and what the code does

Found by `research/fieldflow.py` (Gas-O's CFG tag flow from every 800979D4 load, entries DRAW+INIT);
the test requires the rewritten set to equal what the scan finds and fails on any other tagged access.

| pc | Field | BAG1 -> BAG2 | Status |
|---|---|---|---|
| 801E1920, 801E470C | stage object nodes | +0x0C -> +0x20 | Confirmed shared table (docs s6) |
| 801E1928, 801E4714 | node 4 mesh pointer | 0x4DC (4*0x100+0xDC) -> 0x34C (4*0xB0+0x8C) | stride/mesh Confirmed (Pinky/Gas-O); type-3 runtime +4 data pointer Likely (same assumption as Pinky node 2, Gas-O node 16) |

Not present: stage-object matrices/positions/scales (+0x14/+0x18/+0x1C), per-node matrices +0x10
(Hamm's pitfall), clip fields +0x70/+0x74, node type +0xF0, variable node indexing, the character table
80069390 (no dancer access: no colour-matrix or position fields). Point offsets inside node 4's data
(+0x200/+0x202/+0x204 = point 64+i x/y/z) are unchanged.

What the stage does (Likely, from code; function map from `research/stage_body.asm`):
- INIT 801E4698: light set-up (8002ACA0, his light records 801E48F0/48FC/495C), builds two 8x16 grids
  of POLY_FT4 panels (bss 801E4A3C, record 1 tpage, UV table 801E4A24) from node-4 points 0..63,
  clears the flame grid 801E56BC (2 x 8 x 16 bytes) and the object tables (801E17B4: 12 x 20 B at
  801E684C, 64 x 12 B at 801E654C), then 801E1FE0.
- DRAW 801E358C: hype rise (current != previous) feeds 801E3004 with 0x20 (to hype 1) or 0x40 (to hype
  2): that many random grid cells flare (801E2DE0 -> 801E2014, which also plays the effect sound);
  801E297C every frame; a camera-yaw billboard layer from camera MATRIX 2 (ratan2 8004765C, RotTransPers3
  800460DC, record 4/5 sprites); light fade (8002A2B8); then 801E183C (12 emitter objects + up to 64
  particles) and 801E2284 (8 objects at 801E57CC drawn by 801E2314 with the 80036AE8 projected sprite).
- Emitter objects 801E18CC (12, anchored on node-4 points 64..75; semi-transparent quads with record 0's
  page, spawning particles through 801E25E4 into the 64 x 12 B table 801E654C, drawn by 801E2638 with the
  80035A30 billboard): state 1 toggles a flag on every beat (flags bit 0) and eases between two target
  sizes; hype != 0 -> state 2; song end (flags 0x40) -> state 3.

## 6. Package layout and host values

BASE 801DB1B8: timeline (Heat's 28 B) at +0, chart at +0x40, stub/init/SFX wrapper +0x100
(stub 801DB2B8, init 801DB2C0, sfx 801DB2D8), draw wrapper +0x500 (801DB6B8), hype/previous +0x700/+0x701,
flags word +0x704, last beat index +0x708, records +0x800 (801DB9B8..801DBB08); body 801E17B0..801E6944
(bss zeroed), copies 801E6944 / 801E6BB8 / 801E6F5C, camera block 801E6FF0, camera.c 801EA540 (2228 B).
**End 801EADF4** (< 801F0000; DBI 64572 B; Hamm's runtime-tested stage ends at 801EC09C).

Slots (same 14 keys and order as Hamm/Pinky/Gas-O; tested): 80052F10 = 80052F78 = 801DB2B8 (stub),
80052F44 = 801DB6B8 (draw), 80055F98 = 801DB2C0 (init), 8004F280 = 801DB1F8 (chart),
80052E50/80/B0/E0 = 801DB1B8/BC/C4/CC, 8005674C/50/54 = 0x600 (1536), 80013E18 = 0C07A950 (jal
FridaCamera_Update 801EA540), 80055F64 = 801DB9B8 (records).

Textures/CLUTs (Confirmed, `research/stage_tims.py`): pixels 512..895 x 0..255 (six 64x256 4-bit
pages, exactly the six pages native stage 0 (row 234) loads); CLUTs (960,32)x5, (960,48)x5,
(976,48)x1, (976,32)x1, (992,32)x7, (1008,32)x8, all inside native stage 0's CLUT block 960..1023 x
32..62. Nothing outside the VRAM the host stage already owns.

Hype (Confirmed pattern, executed offline): leading score >= 5000 -> 1, > 14999 -> 2 (BAG1 15000 /
45000 divided by 3, as Frida/Pinky/Gas-O); only rises; 0 when both scores are 0 (new match/retry).

Camera (offline, tested): shared `camera.c` via `bag1_stage_presentation.compile_camera`;
`score_limit_patches('Heat (BAG1) - Stage', 801E6FF0)` applied; director angle 801EA2F4 -> `j
FridaCamera_Angle` + nop; solo floor executed (eye Y >= 128); director exit delay slot nop; no fixed
149/150 constant; his 180-frame intro path runs to the BAG1 home shot eye (0,752,4000) -> (0,752,0) on
the retail exe at tick 340; retry (g_MatchTimer smaller) replays the intro; attacks keep the BAG1
director (EXTRA+0x46 bit 8); 28 paths = his intro + 21 BAG1 common + 6 native Heat (22..27, result
paths 60 frames); solo ticks 410 (16*6565/256).

Package size 473664 B: above native stage 0 (471688) and below Hamm's runtime-tested row 49 (473840)
and native rows 237..240 (481248..517844), so the stage load buffer holds it (Likely).

## 7. Integration needs (for the integrating session)

1. **Archive row 230** = `heat1_stage.build()[0]` (473664 B, 10 children: DBI_, SEDT, 6 TIMs, model,
   28-path camera block). The DBI is code: register it in `native_tables.CODE_ROWS` as e.g.
   `('Heat (BAG1) - Stage', 0x801DB1B8, 230, 0)`; the name must end in `Stage` so `linked_ranges` returns
   [] (whole row relinked). Without it the stage reads 8008A2C8 / 8005FBE8 / **8005F7C0** (new: the draw
   wrapper's beat index) at pre-relink addresses (Pinky's black screen / bus error). Add the row to the
   `test_pinky_stage.test_code_rows_are_relinked` loop's expectations if it filters names.
2. **Added-stage list entry** (`decomp/pinky/stage/added_stages.c`): `{0x91, 0x17, 230, <track>,
   Heat1Values, 4}` = marker 0x80|17, CPU identity native id 23 (0x17, costume bit masked), row 230, the
   XA track you assign, 14 values with stride 4. The list room is exactly full (4 entries incl. the
   terminator, 8004F460..8004F490), so it must grow to 60 B and the value blocks move: e.g. list
   8004F460..8004F49C, Gas-O values 8004F49C..8004F4D4, Heat values 8004F4D4..8004F50C, all inside the
   vacated CharDanceBytes slot 8004F41C..8004F53C (re-check `native_tables.STRINGS` overlaps and
   update `added_stages.LIST_END/GASO_VALUES*`, `added_stages.h`, `install()`). Values come from
   `added_stages.stage_values(heat1_stage, 56)` (it checks the keys against `hamm_stage.build()[1]`).
   The 14 values in slot order:
   `801DB2B8 801DB6B8 801DB2B8 801DB2C0 801DB1F8 801DB1B8 801DB1BC 801DB1C4 801DB1CC 00000600 00000600
   00000600 0C07A950 801DB9B8` (keys 80052F10 80052F44 80052F78 80055F98 8004F280 80052E50 80052E80
   80052EB0 80052EE0 8005674C 80056750 80056754 80013E18 80055F64). These are pre-relink Studio-space
   values as for Gas-O (the stage row itself is relinked; the values are body addresses that do not move).
3. **Song** (user chose USA): chart above (first beat 816, 6565 frames, 256 beats; packed in the stage
   at BASE+0x40, nothing else to install for the chart). Audio: BAG1 USA `XA/DANCEXA1.XA` **channel 0**
   (Likely Heat's: Frida id 2 = ch 2, Hamm id 3 = ch 3, Pinky id 6 = ch 6, Gas-O id 9 = DANCEXA2 ch 1),
   **2588 audio sectors** (37.8 kHz stereo 4-bit, coding 0x01, EOF flag on the last). Duration entry
   `80048CB0 + track*2` = ceil(2588/18.75) = **139 s**; 139*60 = 8340 > 816+6565 = 7381 (tested). Song
   level byte: measure as for Pinky/Hamm (BAG1 songs 4..8 dB low; they use 255) - not measured here.
4. **`tools/bag1_ports.json`** registration (camera table + song duration for
   `check_port_compatibility.py`); the camera block base is `report['camera_base']` = 801E6FF0.
5. **Exe/Studio edits for the stage itself: none.** No new caves; the SFX wrapper, flags emulation and
   copies are inside the package. The Debug Stage Select ring slot for stage 17, the campaign route
   (stage alias table 80052E08 for value 23 -> host stage 0, as Pinky's test), the select/VS name and
   the stage preview art are yours (no BAG1 2D art).
6. **Shared test lists** to extend when the row exists: `test_ported_stage_guards.stages()` /
   `test_director_exit_delay_slots_stay_nop` (row 230, `heat1_stage.build()[2]`), `test_stage_camera_policy`
   if it enumerates ported directors.
7. **Practice / Dance View / Retry specifics:**
   - Practice and Dance View: scores stay 0 -> hype 0 (no flame bursts); the light objects still toggle
     on beats (flags bit 0 from the beat index), as BAG1 with no hype. Camera holds the home shot after
     the first beat for types 3..5 (shared camera.c).
   - Retry / Continue / Practice Retry do not rerun INIT: hype returns to 0 (zero scores), the beat flag
     re-syncs to the restarted index, the camera replays the intro; his own bss (light-object states
     801E684C, flame grid 801E56BC, pending bursts 801E57BD) keeps its last values. A stage that ended
     (state 3 after flags 0x40) would keep state 3 objects after a post-song Continue: check at runtime
     (Unknown whether BAG1 reloads the stage on retry).

## 8. Must be runtime-tested (nothing here has run in the game)

1. Load via Debug Stage Select **and** the campaign/CPU route (identity 0x17) and conditional VS: stage
   renders, no bus error (needs item 7.1).
2. Every hype level, forcing scores in RAM if the harness cannot reach them: leading 5000 (burst of 32
   flares) and 15000 (burst of 64); the effect sound 0x5000 plays (bank 0, BAG2 first free voice) and
   does not cut BAG2 voices; announcer at stage intro is BAG2's.
3. Light objects toggling on the beat (8005F7C0 timing vs BAG1's song-clock bit), and their song-end
   state (0x40) during the result.
4. Billboard/sprite copies: flames/sparks drawn with records 0/4/5 (tpage/CLUT from BAG2's loader).
5. Intro fly-in (180-frame path stretched over 300 ticks) and hold, Ready/Go, solos (orbit + floor),
   attack camera (both sides), Fever, result paths (4 s), Retry before the first beat and mid-song,
   pause during a flare burst.

## 9. Open questions

- Type-3 mesh runtime layout in BAG2 (+4 data pointer) for node 4 (same assumption as Pinky/Gas-O).
- BAG2 8002D230 with a2/a3/[sp+16] = -1 (BAG1 defaults): Frida's wrapper passes the same (Likely).
- XA channel 0 = Heat's USA song: Likely by the id pattern; confirm by ear before shipping.
