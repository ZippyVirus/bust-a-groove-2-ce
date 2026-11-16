# Candidate 2026-11-16: WIDESCREEN frame-cost work for Comet's and Shorty's stages

User: "Integrate what we have" (after the third session of `notes/widescreen_perf_20261115/HANDOFF.md`).

`candidate-20261110` merged `claude/widescreen-perf-20261115` (b7012b8, clean). Contents: mesh bounding-box cull and GTE
wait fixes (first session); Comet floor grid, Comet sky item loop, Shorty strip, sprites, panels, both line steppers
(second/third sessions, exact); Shorty's sky backdrop drawn once (same picture, one TILE less). The joint-blend
rewrite stays shelved (not built).

Studio (`integrate.py` here, under `multi_llm.py run --resource ghidra`): live Studio equalled HEAD (`check.log`);
`expect` planned 29 guarded edits in Main Executable, Comet and Shorty (6,437 bytes). First `apply` was refused by
patch_bytes (rolled back, nothing changed): the 88-byte renderer address table at 800299B4 was a data edit over
instructions Studio still listed, and patch_bytes clears the listing only for code edits. `draw_speed_studio.py` now
marks that table as a code edit (bytes identical; Ghidra lists the 22 addresses as instructions until retyped). Second
`apply`: 15 + 6 + 8 edits saved, export equal to the plan, nothing restored (`apply.log`).

Build: `ce_build.py build --experiment community` -> `BAG2_build/candidate`, copied to OneDrive (SHA256 verified).
BIN sha256 `daa5be4b115b4dcec7708c7ffe824520fd41a45e1b767d2bcb406a3347cce550`, gate **833 OK**, BAG1 compatibility
checks passed, stage_speed 35 OK, test_draw_speed OK (`build.log`).

Cold boots of this image (task emulators, `runtime/`): campaign as Comet and as Shorty, VS on stages 0, 2, 5: ALL
PASS. perf.py, 100 s, accurate CPU, two runs (slow % / CPU-bound %): Shorty WS on 0.0/0.0 ; 0.1/0.1, WS off 0.0 ; 0.1;
Comet WS on 2.1/1.9 ; 0.5/0.5, WS off 0.0 ; 0.2. Comet's remaining drops are clip-change frames (see the
widescreen_perf handoff). Not pushed, not published.
