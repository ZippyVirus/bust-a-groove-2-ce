# Vanilla USA decompilation passes, 2026-11-25: handoff

Branch `claude/vanilla-stage-render-20261125` (worktree `C:/workspace/vanilla-render-20261125`, base
`candidate-20261110` bccd0a5). Local only: nothing pushed, no candidate rebuilt, no Studio edits. One commit per
pass. Scope: untouched USA retail; the BAG2CE widescreen fix pass is the next consumer.

## Pinned inputs (every pass)

| Input | Hash |
|---|---|
| `roms/Bust A Groove 2 (USA).bin` | MD5 `a91343a99ddc96854a556df6461a1587` (documented retail), sha256 `b0384d62…4d30` |
| `extracted/USA/SLUS_011.59` | sha256 `9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab` |
| `extracted/USA/BUST2.BIN` | sha256 `e2d32cf59ea7b911d18ec945000f58378b01852ba89b90745dab34aeb1be0cf5` |
| entry 242/0 (Shorty's stage overlay) | sha256 `4f911a04…4854`; other entries: each pass's `static/extract*.log` |

Live runs: task-owned DuckStation `C:/workspace/ds_vanilla_render_20261125` (portable copy, private card,
digital pads, recompiler, 4:3, no enhancements/cheats), MCP `http://127.0.0.1:2525/mcp`, cold boots of the retail
disc. Shared driver: `notes/vanilla_stage_render_20261125/runtime/vdrv.py`; breakpoint logger:
`notes/vanilla_lifecycle_20261125/runtime/events.py`. Controlled inputs are data writes only and are logged in each
run (route-table fixture for Shorty as first opponent, forced jammer command, score write for Fever, ending fixture B).

## Passes

| # | Pass | Commit | Readable retail source | Evidence | Main findings |
|---|---|---|---|---|---|
| 0 | Stage rendering, Shorty's tunnel | ca4665e | `decomp/main_executable/readable/stage_render_retail.c` | `notes/vanilla_stage_render_20261125/TRACE.md`; `tools/test_stage_render_retail.py` (retail bytes vs readable C, 7 tests); live trace with exact replay | origin-only cull (depth window, FLAG bit 31, K/otz box), kind-5 override draws tunnel walls 4..7 (types 26/27), no mesh bounds, no near plane; one edge sliver lost to the cull in 8 frames at 4:3 |
| 1 | Scene and overlay lifecycle | a89b0a0 | `mode_lifecycle_retail.c`, `decomp/game_flow/readable/match_lifecycle_retail.c` | `notes/vanilla_lifecycle_20261125/TRACE.md`, `MEMORY_MAP.md` | every read/install of select → load → match → RETRY → QUIT with DBI ranges; RETRY reloads nothing; stage record 800B5D0C after the model; stack/work-area addresses; VS differences |
| 4 | XA beat clock | 50c0653 | `xa_beatclock_retail.c`, `beat_engine_retail.c` | `notes/vanilla_beatclock_20261125/TRACE.md` | VSync clock, tick 0 at the first CD movement, first bar judged at 578, length stop at 10200; pause freezes the beat engine, no resume; CONTINUE/RETRY restart the song |
| 2 | Jammer (Heat, Kitty-N, both slots) | 918a1e1 | `jammer_retail.c`, `jammer_actor_retail.c`, `decomp/character_overlays/readable/*_jammer_retail.c` | `notes/vanilla_jammer_20261125/TRACE.md` | launch → clip 74 event 0x10 → handler table 80056674 → overlay effect → bar N+1 resolution → cleanup, all four overlays live |
| 3 | Camera shots | e3edfa1 | `camera_shots_retail.c`, `camera_events_retail.c`, `shorty_camera_retail.c`, `heat_camera_retail.c` | `notes/vanilla_camera_20261125/TRACE.md` | event → shot table confirmed on Shorty's and Heat's stages; the tunnel changes no shot |
| 5 | Campaign clear → ending → Title | ef91c919 | `ending_flow_retail.c`, `decomp/endings/readable/ending_host_retail.c` | `notes/vanilla_ending_20261125/TRACE.md` | final win → state 32 (save step) → entry 3 → states 26/27 (winner P1, host 0x12 P2, stage 12) → reads 93/320/245/338/321 into the match slots → host director record 0 at timer 0 with XA 0x1F → end at timer 10325 → entry 2 → Title; ending overlays stay resident |

(Pass 4 ran before 2 and 3 because its static half finished first; each pass was checkpointed on its own.)

## Annotations

Merged per pass (additive; existing names kept, retail meaning noted where CE reuses an address):
`decomp/main_executable/annotations.json`, `decomp/game_flow/annotations.json`,
`decomp/stage_overlays/annotations.json`, `decomp/endings/annotations.json`, new
`decomp/character_overlays/annotations.json`. Merge tools: `notes/vanilla_stage_render_20261125/static/
update_annotations.py` (render), `merge_proposed.py` (the other passes' `annotations_proposed.json`).
**Ghidra was not touched**: the canonical Studio project is shared and CE-patched; apply the names with the
existing ApplyAnnotations workflow under the Studio lock when integrating.

## For the BAG2CE widescreen fix pass

- Retail decides stage visibility only by each object's origin (render TRACE §3); on Shorty's stage the GTE x
  clamp (±1024) does the screen test because K = 0x240000 makes the box wider than the clamp; the tunnel walls are
  drawn only through the kind-5 override. WIDESCREEN widens the view, so origins of edge objects project inside the
  clamp more often (fewer R2 rejections) but polygons with clamped vertices (no near plane) stay, and GPU drops of
  oversized triangles move into the edge bands.
- Use `trace_tunnel.py --replay` on a CE image to get the same per-object table for the CE path; the retail
  re-run (`analyze_trace.py`) and the differential test give the retail baseline to compare against.
- Memory: Stage_DrawNodeList's work area 801EADA8..801FFDF8 and the minimum Mesh_Draw frame 801EA208 (live) sit
  just above the stage-overlay slot (Shorty ends 801E67D9); the CE limit "stage overlays end ≤ 801EA000" is
  stricter than retail needs on this stage.

## Unresolved (collected; details in each TRACE/STATIC_MAP)

- Render: Stage_UpdateTimeline 8002FC80 body; Mesh_LightNormals not run differentially; cold-boot frame timing
  is not deterministic (save-state replay is the reproducible artefact); MAC0-overflow SXY on real hardware.
- Lifecycle: the extra P1 package child copy to 8009F3C0 (item 9); VS-only entries 61/80 content; Practice path.
- Beat clock: step 2→3 two ticks later than predicted; early RETRY during the fade; Practice replay.
- Jammer: J2 (8009B34C) never observed; clip stretch 8002AA5C (Heat's event at ~0.95 bar, not 0.58); counter
  and dodge variants not run.
- Camera: cue driver 8005FB46; dancer byte +7; Shorty's long-solo gate; Fever mode 2; Heat's orbit cut entered
  on three consecutive beats.
- Ending: state 32 phases and the card path; the START skip; stage command 22; game-type-5 VRAM/SPU uploads;
  fixture B stands in for the node-7 win.

## Emulator

Task instance `C:/workspace/ds_vanilla_render_20261125`, PID 42832, MCP 2525: emulation shut down over MCP (no card writes pending), window did not close on request, the verified PID was ended; process and listener gone (checked). The runtime folder and its private card remain on disk; the anchor save state of the render replay is in its `savestates/`.

## Instruction update (read at candidate commit 760826b45da2d1bf066dddcbf52429ea0b26b121)

Rule "Verify the vanilla component before changing it" (AGENTS.md, CLAUDE.md, MULTI_LLM_WORKFLOW.md,
DECOMPILATION_ARCHITECTURE_PLAN.md at 760826b): finish and verify each component a CE change touches against
untouched USA retail, commit that baseline separately, record its commit in the task handoff, then base the CE
change on it. Single commit author, no co-author trailers (all seven commits here: author ZippyVirus, none).

Vanilla baseline commits from this task (no CE code in any of them): render path ca4665e, lifecycle a89b0a0,
beat clock 50c0653, jammer 918a1e1, camera e3edfa1, ending ef91c919.

Before the BAG2CE widescreen change, the declared component (stage render path: Camera_BuildView,
Exe_FrameUpdateB, Object_BuildMatrices, Stage_DrawNodeList/Node, Mesh_Draw, Mesh_TransformVertices,
Mesh_LightNormals, the 32 primitive renderers 80036230..8003804C; plus Shorty's stage overlay entry 242/0 if the
fix touches it) still has these gaps, to close and commit as a separate retail baseline first:
- renderers: only types 5 and 27 run differentially; the other 30 (incl. 26) read or listed only;
- Mesh_LightNormals (NCDT/NCDS/CDP, needs GTE model support) and Object_BuildMatrices not run differentially;
- Stage_UpdateTimeline 8002FC80 not decompiled;
- Shorty overlay: only callbacks, the step dispatcher's tunnel steps and the node-flag writers are read;
- exact byte matching is not claimed anywhere (functional evidence only) and must stay a separate record;
- Ghidra renames and context-pack refresh not applied (shared Studio; do it under the Studio lock).

## Render-path baseline completed (2026-11-26)

The gaps listed above are closed for the declared component (stage draw path): all 32 renderers, Mesh_LightNormals
and Object_BuildMatrices now run differentially against retail bytes (tools/test_stage_render_retail.py: 10 tests,
all pass); StageEvent_Update/QueueRequests (8002FC80/8002F6B0) are an external dependency with a verified write-set
interface; Main Executable in canonical Studio got 35 verified names (renderers, Object_BuildMatrices,
Matrix_ScaleByVector, Stage_ResetNodes) under the Ghidra OS lock, saved; context packs refreshed. Shorty's Studio
program has only 2 functions, so its names stay in decomp/stage_overlays/annotations.json for ApplyAnnotations.
Evidence is functional only; no exact byte match is claimed. The baseline commit for the CE widescreen change is the
commit that adds this section (see git log).

## CE widescreen fix built on this baseline (2026-11-26)

Shorty's tunnel with WIDESCREEN: near and guard-band clipping for the stage's GT3/GT4 renderers, based on retail
baseline commit 3c5e69f3. Handoff, runtime results and follow-ups: `notes/ws_tunnel_20261126/HANDOFF.md`.
