# Continuation handoff: Comet's and Shorty's stages, frame cost with WIDESCREEN on

Written 2026-11-15 for a fresh session (Opus 5.5). Read this first, then `HANDOFF.md` in this folder for the full
record of what was done and measured. Project rules are in `AGENTS.md`, `CLAUDE.md`, `docs/BUILD_WORKFLOW.md`,
`docs/MULTI_LLM_WORKFLOW.md`; they apply as written.

## 1. Goal

User request (2026-11-15): "Fix and optimize Shorty and Comets stages running badly with widescreen rendering on and
with the fix to have anything beyond the original pillarbox be rendered correctly."

Done means: with Options > TWEAKS > WIDESCREEN on, a whole match on Comet's stage (stage id **2**) and on BAG2
Shorty's stage (id **5**) holds 30 fps in DuckStation's cache-accurate CPU mode, with the picture unchanged. The
first session got part of the way. Your job is the rest.

## 2. Where it stands

**Update, second session (same day):** Comet's floor grid and background-sprite loop and Shorty's 62-quad strip are
replaced by exact hand-scheduled code (`tools/stage_speed.py`; HANDOFF.md "Second session"). Built image, two runs
each, WIDESCREEN on: Comet 1.9 % / 2.7 % slow frames, Shorty 0.7 % / 0.9 %. Comet is the remaining gap. Section 5
items 1-2 are partly done: see HANDOFF.md "Looked at and not changed" and "Next for Comet". The table below is the
first session's state.

Branch `claude/widescreen-perf-20261115`, worktree `C:/workspace/ws-perf-20261115`, commit f8dcd48 (+ this file),
base `candidate-20261110` ae10a1b. **Not in canonical Studio, not in `BAG2_build/candidate`, not pushed.**

Slow frames (20 fps) in the accurate mode, 100 s Debug Stage Select matches, cold boots:

| Stage | WIDESCREEN | reference candidate | this branch |
|---|---|---|---|
| Comet (2) | on | 16.4 % | 7.0 % |
| Comet (2) | off | 5.3 % | 1.0 % |
| Shorty (5) | on | 8.4 % | 3.5 % |
| Shorty (5) | off | 0.3 % | 1.1 % (noise; mean CPU fell 2 %) |

The limit is about 137,000 timer ticks of CPU-done time per frame. In the main Comet shot (20-23 stage objects
visible) the mean is still near 130k, so every percent counts. The default recompiler shows no CPU-bound slow frames
at all; only the accurate mode (and presumably a console) does. Real hardware has not been measured.

Installed so far, all picture-exact: `CE_MeshBoxCull` (stage meshes whose bounding box is off the picture skip their
primitive renderers), the loop over primitive types 10-31 in the mesh draw, eleven GTE busy-wait loops shortened.
Sources: `tools/mesh_draw_skip.py`, `tools/gte_waits.py`, `tools/draw_speed_studio.py`; readable C:
`decomp/main_executable/readable/mesh_draw.c`.

## 3. First decision: integrate, or keep working on the branch

The user was asked whether to import this into Studio and rebuild candidate and had not answered when this was
written. Check the conversation or ask once. Either way you can keep optimizing in this worktree:

- This worktree builds in isolation. `patches/ghidra/edits.json` here holds the edits **staged offline** (uncommitted
  on purpose), 37 receipt-hashed sources are CRLF-mirrored and marked assume-unchanged (`crlf_mirrored.txt`), and
  `BAG2_build/` here has its own `generated/` and a reference `candidate/` (needs `files/BUST2.BIN`, already there).
- After changing a generator: `git checkout -- patches/ghidra/edits.json`, then
  `python tools/draw_speed_studio.py --offline`, then build (section 5).
- Integration when asked: under the Studio lock (`tools/multi_llm.py run --resource ghidra -- ...`)
  `python tools/draw_speed_studio.py --apply`, export, commit the export, candidate build. Until then
  `tools/test_draw_speed.py` (now part of `ce_build.py`) fails a candidate build by design. Another client (Codex,
  model-resource task) was using the shared Ghidra window on 2026-11-15: do not switch its program.

## 4. Where the time goes (one heavy frame per stage, instruction trace)

| Share of the frame's work | Comet | Shorty |
|---|---|---|
| Two dancers (draw, shadows, animation) | 58 % | 55 % |
| Stage model draw (`Stage_DrawNodeList`) | 15 % | 16 % |
| Stage overlay effects (pre/post-draw hooks) | 12 % | 15 % |
| Pad polling and interrupt handling (PsyQ, retail) | 7 % | 13 % |
| Stage node matrices `FUN_80013430` | 3.7 % | 3 % |
| WIDESCREEN HUD squeeze (resident, `tools/widescreen/resident.S`) | 1.8 % | 2.2 % |

The hand-written renderers, vertex transform and lighting are tight; I found no waste left in them beyond what is
fixed. Profiles: `runtime/trace_*.profile.json`; regenerate traces with `runtime/profile.py`, read them with
`runtime/analyze.py <trace> <top N> [function address to break down]`.

## 5. Candidate next steps, best value first

1. **Comet's stage overlay effects (12 %).** Entry 233 item 0, base 801DB1B8, Studio component `Stages/Comet`.
   Floor grid `801E3508` (5.8 %: 21 x 21 points projected per frame, 400 cells, about 220 drawn at 60 instructions,
   culled cells 18-34; it has x and depth tests but **no y test**), `801DB5D0` (3.7 %; children 801DCC9C, 801DFBC8,
   801DFD2C x21, 801E220C x10), post-draw `801DB7D8` (2.5 %; 801E0BDC, 801E0FC4, 801E2360). None is decompiled yet:
   decompile first (project rule), then look for per-frame work that can be skipped exactly. Measure how many floor
   cells are off the top/bottom before adding a y test.
2. **Shorty's stage overlay effects (15 %).** Entry 242 item 0, `Stages/Shorty`. Dispatcher `801DB430`:
   `801DC90C` (5 %; calls `801E2E64` x32, a quad with a matrix multiply each), `801DFF4C` -> `801E33F8` (3 %, one big
   loop), `801DF464` -> `801DF8D4` x14 (3.6 %). `notes/widescreen_edges_20261113/static/ovl_funcs.py` lists what each
   routine draws.
3. **Whole-mesh skip for single-node objects (about 1 %, more in close-ups).** Today an off-picture mesh is still
   transformed and lit. Skipping both is exact only if nobody reads its lit colours: true for a root object with one
   node and no seam tables, **except Pander's stage** (entries 238-240: mesh 21 reads 44 lit colours of mesh 1 across
   objects, from the uncleared work area on the stack; `scan_normals.py`). Needs a stage-kind 6 exception or a
   data flag, and a gate test that no other stage model has a cross-object reader.
4. **HUD squeeze (0.5-0.7 % attainable, WIDESCREEN only).** 130-150 commands, 37 rectangles, 18 polygons per frame
   cost 8-10k instructions; `CE_WsSx` is called per vertex. Inlining it needs room the vacated slots may not have.
5. **Stage node matrices (3-4 %).** `FUN_80013430` recomputes world and screen matrices for every node of every
   admitted object through a software `8004572C` (88 instructions). Not decompiled. A GTE-based multiply or skipping
   static world matrices could halve it; correctness needs care with animated objects.

Not worth pursuing: pad/interrupt time (PsyQ's driver polling in the vblank handler), the renderers themselves.
Outside this task but related and still open: stage 16/18 edge slivers from the y range test
(`notes/widescreen_edges_20261113/HANDOFF.md` sections 11-12).

Stop and ask the user before anything that changes the picture or drops detail (level of detail, skipping shadows,
lowering effect counts). Everything so far is exact, and that was the standard.

## 6. How to measure (harness in `runtime/`, project Python
   `C:/Users/NinSe/AppData/Local/Python/pythoncore-3.14-64/python.exe`)

Emulators are task-owned portable copies, started on demand by `boot.py` `ensure_emulator()`:
A = `C:/workspace/ds_ws_perf_20261115` (MCP 2420), B = `C:/workspace/ds_ws_perf_b_20261115` (2421, env `WSPERF_B=1`).
Never use 2346 or another client's port. Image: env `BAG2CE_CANDIDATE` (default the reference copy
`C:/Bust a Groove 2 CE/BAG2_build/tests/ws-perf-ref`; the built test image is
`C:/workspace/ws-perf-20261115/BAG2_build/tests/ws-perf`). Both were stopped at the end of the first session.

| Script | Use |
|---|---|
| `perf.py <stage> <tag> <ws> <accurate> [s]` | frame timers of a cold-booted match -> `perf_<tag>.json` |
| `summarize.py` | table over all `perf_*.json`, with the CPU/GPU split of slow frames |
| `ab.py perf <stage> <tag> <ws> [s]` | same-moment A/B: reference code vs RAM-patched generator output |
| `ab.py audit <stage> <tag> <ws> [n] [gap]` | whole-VRAM identity per sample, with a "hide everything" control arm |
| `audit_all.sh` | the audit over every stage the Debug picker offers (about 25 minutes) |
| `profile.py` + `analyze.py` | one heavy frame's instruction trace and per-function costs |
| `bbox_survey.py` + `rules.py` | how many drawn stage primitives a cull rule would skip |
| `modes.py campaign <obj>` / `vs <stage>` | campaign and VS smoke on a built image |

`ab.py` patches a running **reference** image, so it only works for code the reference does not have yet; extend
`patch()` for new edits, and prove a change with `ab.py audit` before building.

Build: from the worktree, `BAG2CE_MAIN=C:/workspace/ws-perf-20261115`,
`BAG2_MIPS_BIN="C:/Bust a Groove 2 CE/tools/toolchains/psn00bsdk-0.24/bin"`,
`python tools/ce_build.py build --experiment community --out BAG2_build/tests/ws-perf` (about 8 minutes; gate was
827 tests OK). Shut down any emulator that has the image mounted first.

## 7. Pitfalls already paid for

- **Comet's stage is id 2** (28 objects). Id 1 is Strike's; older notes that say "stage 1 = Comet" measured Strike.
- Single cold-boot runs differ by several points of slow frames (different shots). Compare same-moment A/B arms, or
  several runs.
- `Game_Main` calls `rand()` on every pass of its wait for the GPU (8001EBC0). A faster arm consumes fewer random
  numbers and draws different random HUD effects (COMBO popup, beat ring). `ab.py audit` NOPs that call in both arms;
  a sample whose arms differ in frame timing is void, not a failure.
- A frame built now is on screen about four `frame_step`s later; the audit steps six.
- DuckStation `trace`: the log (`cpu_log.txt` in the portable folder, about 75 MB per four vblanks) survives only
  `frame_step`. `continue` or adding a breakpoint afterwards closes it empty. Delete traces after analysis.
- Do not query an emulator's MCP while a harness is using it; the first session lost an emulator that way.
- `800296E0-8002973F` belongs to `tools/added_stages.py` (installed at the final link, must be zero in Studio). The
  seam-copy code before it has no spare word.
- The executable has no free code space. The new routine lives in the mesh draw's old call chain
  (80029740-80029C3F: about 70 words still free after 80029B14). `8004BD90-8004BE3B` is unreferenced PsyQ code next
  to `CE_WsCullFlag`, usable only with the same hash guard and evidence.
- Lighting is depth-cued by the mesh's own last transformed vertex (NCDT/NCDS use IR0), so "light without
  transforming" is not exact.
- The relinker moves BSS globals by +14A0 at the final link. New code in Studio ranges must reach globals with a
  plain `lui` + load/store pair next to each other (not in a branch delay slot), in retail addresses.
- In this Bash tool a heredoc containing Python with `'''` fails to parse: write the script with the Write tool and
  run it. Python in a heredoc also eats backslashes in Windows paths.
- `sed -i`, `robocopy /XF *.bin` and friends: `BUST2.BIN` matches `*.bin`.

## 8. Before you call it done

- `tools/test_mesh_draw_skip.py` and `tools/test_draw_speed.py` pass; add tests that execute any new code.
- `ab.py audit` on stages 2 and 5 (WIDESCREEN on and off) and `audit_all.sh`: zero differing valid samples.
- Built image passes the gate; campaign and VS smoke; `perf.py` on stages 2 and 5, both WIDESCREEN states, at least
  two runs each; report the numbers as measured, including what did not improve.
- Decompile what you touch (readable C, annotations, context packs) in the same commit; update `HANDOFF.md`.
- Not yet covered by anyone: Fever Time, win/lose shots, endings, Dance View, Practice, stage ids 12 and 19, real
  hardware.
