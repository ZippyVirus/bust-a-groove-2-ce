# Comet's stage frame rate (started 2026-10-27)

Goal (Dylan): Comet's stage (stage 2, BUST2.BIN entry 233) should hold a steady 30 fps.
All runtime numbers below are from the CE candidate in DuckStation (MCP), USA base. Emulator
timing is not real-hardware timing; see "How far to trust this".

## How the game paces frames **Confirmed (static + runtime)**
- Main loop `Game_Main` (exe `0x8001E840`): each frame calls `VSync(n)` (`0x8004010C`, PsyQ),
  `n` = `0x8005E6CC` (candidate `0x8005FB6C`). Stage play and menus use `n = 2` = 30 fps cap; some
  screens use 0 (60 fps).
- After the VSync it swaps buffers, starts `DrawOTag` on the previous frame's ordering table, then
  runs the game-state function on the CPU while the GPU draws, then polls `DrawSync(1)`.
  So a frame costs max(CPU, GPU), rounded up to whole vblanks.
- VSync callback `0x8001ED0C` counts vblanks (`0x8005E7B0`); the loop stores vblanks per frame in
  `0x8005E6BC`, which `Frame_Begin` copies to `g_FrameStep` (`0x8006EE8C`). Game logic advances by
  `g_FrameStep`, so an over-budget frame shows as a **20 fps frame** (3 vblanks), not slow motion.
- The developers left timers in: root counter 2 (sysclock/8, `Timer_Get32` `0x800227EC`):
  `0x8005E6B0` state-function time, `0x8005E6A8` frame start to CPU done, `0x8005E6AC` frame start
  to DrawSync callback (`0x8001ED54`). Budget for 30 fps: two vblanks = about 141,500 ticks.
- CE candidate relinks these globals by +0x14A0 (`0x8005FB2C`...). `tools/frame_profile.py`
  finds the shift from the code and records them per vblank.

## Measurements (timer ticks, budget 141,500)
| Scene | CPU mode | frames | 3-vblank frames | CPU done avg / max | GPU done avg / max |
|---|---|---|---|---|---|
| Attract demo, Heat vs Strike, Strike's stage | recompiler | 121 | 0 | 106k / 112k | 74k / 106k |
| Attract demo, Comet vs Shorty, Shorty's stage | recompiler | 150 | 0 | 126k / 133k | 117k / 130k |
| Practice, Heat alone, Comet's stage | recompiler | 301 | 0 | 91k / 93k | 78k / 91k |
| DEBUG stage select, Heat vs Shorty, Comet's stage (100 s) | recompiler | 3001 | 0 | 119k / 136k | 90k / 132k |
| same match, 10 s | recompiler | 150 | 0 | 125k / 128k | 100k / 127k |
| same match, next 10 s | **interpreter (cache timing)** | 135 | **34 (25%)** | 137k / 144k | 98k / 137k |

- DuckStation's default recompiler does not charge instruction-cache misses; with any breakpoint set
  it switches to the debug interpreter, which does. That costs about 9% more CPU here and pushes a
  quarter of the frames past two vblanks. **Confirmed (runtime)**.
- The bottleneck is the **CPU**; the GPU finishes with room to spare on average (peaks get close).
  **Likely** (GPU timing in DuckStation is an estimate).
- The human player (Heat) was idle in these runs; effects from successful moves would add work.

## Where the CPU time goes (interpreter, one Comet-stage frame, emulated CPU cycles; 2 vblanks = 1.13M)
Breakpoint timing with DuckStation's tick counter (a few readings were inconsistent and dropped):
- Game-flow update before the dancers: about 20k.
- `Exe_FrameUpdateA` `0x8001361C` (camera): about 1k.
- `Exe_FrameUpdateB` `0x8002F1EC` (stage): 285k-345k, of which
  - Comet stage overlay pre-draw hook `0x801E3C64`: `0x801E3508` 30k + `0x801DB5D0` 40-42k + 2-5k;
  - the culled stage-part loop (28 parts, `FUN_80029F04` draws each visible part): about 229k;
  - post-draw hook `0x801E3C98`: about 1k.
- Dancer loop in `Match_UpdateFrame` (game-flow overlay `0x8009D3C4`-`0x8009D514`, one
  `Actor_RequestClip` `0x80027B10` per dancer): Heat about 370-380k, Shorty about 283k.
- `Hud_DrawMatchOverlay` `0x80093AD4`: 19-25k.
So the two dancers are about 60% of the frame and the stage about 30%.

## Stage geometry compared (tools: bag2model.py on each stage entry; scratch script)
Primitives in the stage model: Comet 1279, Shorty 1816, Tsutomu 1513, Kitty-N 1304, Bi-O 1263,
Robo-Z 1227, Pander 1223, Heat 1082, Kelly 950, Hiro 944, Strike 884, Capoeira 692.
Comet's scenery is mid-pack, so the stage is not unusually heavy by polygon count. **Confirmed (data)**
Visible parts vary with the camera (6 to 16 of 28 in samples).

## How far to trust this
- Recompiler numbers are optimistic (no I-cache cost). Interpreter numbers are closer to a PS1, but
  DuckStation's cache/memory timing is still an approximation. Real hardware: **Unknown** until tested.
- Not yet measured: Comet herself dancing on her stage (normal 1P case, opponent = Comet), Fever Time,
  attacks, a human who hits the moves.

## Instruction trace (DuckStation `trace`, one Comet-stage battle frame, about 450k instructions)
Call-tree profile from the trace (scratch script; inclusive share of the game-state function):
- Mesh draw dispatcher `0x80029588` (called per mesh by `0x80029DBC`) with its renderers: about 60%,
  shared by dancers and scenery. Vertex transform `0x80035F60`, lighting `0x8003602C`, then the
  32 hand-written primitive renderers `0x80036230`-`0x8003804C`.
- Dancer shadows `0x8002A46C` (flattened second draw of each dancer): about 10%.
- Animation blending `0x80012140`/`0x800122E0` (GTE orthonormalisation per joint, when a clip
  changes): up to 8%.
- Comet stage floor `0x801E3508` (overlay): a 20 x 20 grid of 400 quads rebuilt every frame, about
  110 visible: about 5.5%. Other Comet stage effects (`0x801DB5D0`, post hook `0x801DB7D8`): about 6%.
- Interrupt handlers (sound/CD): about 5%.

## Fix 1: skip empty primitive lists in the mesh draw dispatcher **Confirmed (emulator)**
- **Waste found (Confirmed, static + trace):** the dispatcher calls all 32 renderers for every mesh,
  with 10 instructions of argument setup each (3 loads, 3 stack stores). Every renderer begins
  `beq a0, zero, exit / li t3, 0` and exits `jr ra / move v0, a1`, so a call with count 0 returns the
  packet pointer and does nothing else. In the trace 3,239 of 3,546 renderer calls (91%) were empty.
- **Change:** `tools/mesh_draw_skip.py` regenerates `0x80029740`-`0x80029C3F` (the call chain) as 32
  unrolled guarded calls in the original order (read from the retail chain). An empty type costs 4
  instructions instead of 14; a non-empty call gets the same arguments, the same stack slots and the
  ordering-table pointer re-read as before. Main executable only; nothing else jumps into that range
  (checked: exe and every jal in BUST2.BIN target only the entry `0x80029588`).
- **Static checks:** renderers write the stack only at 0/4/8(sp), touch no s2-s8, use no global
  addresses, make no calls. `tools/test_mesh_draw_skip.py` runs the retail chain and the new code in an
  R3000 interpreter (delay slots, load delay) over 600 random count patterns and compares every
  renderer call (arguments and stack slots) and the returned packet pointer; a reordered block is
  detected.
- **Runtime A/B (RAM write into the running candidate, same save state, deterministic stepping):**
  - VRAM after 8 and after 300 vblanks: byte-identical between original and patched (recompiler), and
    the patched cache-accurate run matches too, so the picture and game progression are unchanged.
  - Recompiler: state-function average 123.5k -> 119.3k ticks (-3.4%).
  - Cache-accurate interpreter, rest of the song (5,400 vblanks from 35 s in): original 574 of 2,411
    frames at 20 fps (24%); patched 4 of 2,696 (0.15%), CPU-done peak 141.8k (limit 141.5k).
  - The first try (a table-driven loop, 9 instructions per entry) gained only 5%; unrolling doubled it.
- **Not yet done:** build through Ghidra Studio + relink (the relinked OT pointer is `0x80070328`,
  `lw t3, 0x328(s2)`; Studio uses retail `-0x1178`), cold-boot test, other stages, real hardware.

## Built into the candidate (2026-10-27, Dylan: the drop happens on real hardware, a PS2)
Dylan saw the slowdown on a PS2 running the disc, possibly never in an emulator; that matches the
recompiler/interpreter difference above. He asked for the fix to be built.
- **Round 1** (the skip-empty calls above) applied in Studio (Main Executable 0x80029740) and built
  with BAG2CE_BuildCandidate. The relink turned the OT load into `lw t3, 0x328(s2)` as expected;
  booted RAM matched the generator for the relinked build.
  Cold boot, Comet's stage, Heat vs Shorty, cache-accurate: 119 of 3,839 frames slow (3.1%), mostly the
  first 30 s of the song. Same opening section with the original routine written back: 595 of 600.
- **Round 2**, also exact output (`tools/mesh_draw_skip.py` now covers 0x80029624-0x80029C3F):
  - seam-vertex copy loops: 16 instructions per entry instead of 31 (table pointer and count read once,
    no load-delay nops; same stores, see the docstring for why the re-reads were redundant);
  - primitive types 10-31 (counts in order at 0xC0-0xEB, rarely used): one OR test over their 11 count
    words skips all 22 blocks when they are empty.
  - `tools/test_mesh_draw_skip.py` now runs both loops and the calls (800 random meshes, two OT
    offsets) and compares every buffer byte outside the dead outgoing-argument slots, every renderer
    call and the result; two mutation tests check that it notices a reordered call or a lost store.
  - RAM A/B from the same save state: VRAM after 300 vblanks identical for the original, round 1 and
    round 2.
  - Exported edits (`patches/ghidra/edits.json`, Main Executable, 152 changes in that range) reproduce
    the generator output exactly.
- **Cold boot of the round-2 candidate, cache-accurate interpreter, whole matches:**

| Match (Comet's stage) | original routine | round 2 |
|---|---|---|
| Heat vs Shorty, whole song from the start | (opening alone: 595/600 slow) | **0 of 3,898 slow**, peak 96% |
| Comet vs Shorty, from 22 s to the end | 837 of 3,180 slow (26%) | **0 of 3,598 slow**, peak 94% |
| Comet vs Comet (attract demo, 80 s) | not measured | 8 of 1,194 slow (0.7%), peak 102% |
| Shorty vs Hiro, Hiro's stage (attract demo, 20 s) | not measured | 0 of 298, peak 81% |

- The effective limit is about 137k ticks of CPU-done time, not 141.5k: the loop does a little work
  after the state function before the next VSync.
- **Remaining risk:** the Comet mirror match (both dancers Comet) can still drop a few frames in the
  emulator's accurate mode. Real hardware (PS2 back-compat) is untested; its timing can differ either way.

## Open questions / next steps
1. Dylan: test the candidate on the PS2 (Comet's stage, ideally a Comet mirror match).
2. If the mirror match still drops: Comet stage floor grid `0x801E3508` (400 cells rebuilt per frame,
   about 30k cycles) and the stage effects `0x801DB5D0` are the next Comet-specific targets; the
   renderer, vertex transform and lighting loops are already tight hand-written GTE code.
3. Publishing is a separate step (`ce_build.py publish`), not done.
