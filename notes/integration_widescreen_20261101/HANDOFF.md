# Widescreen and flash-only command bar: integration handoff

2026-11-01. Combined on `gaso-port`, with `main` fast-forwarded to it. Nothing pushed or published.
See `FINAL.json` here for the final commit, disc hash and client status.

## What was merged

- `feature/widescreen`: Options > TWEAKS > WIDESCREEN (`notes/widescreen_20261101/HANDOFF.md`). Finished from another client's uncommitted worktree.
- `feature/command-bar-fill-fix`: flash-only command bar (`notes/integration_flash_20261101/HANDOFF.md`).
- `claude/confident-heyrovsky-7332ef`: mesh dispatcher tools and notes only. Its generator output already equals the Studio export, so no game bytes changed.

Not merged, on purpose:

- `claude/cranky-goldwasser-ad65ef`: 10-27 base with a "do not push" snapshot; 59 files differ from later work.
- `claude/project-thread-1dx7cj`: early Pinky drafts; the port was finished later.
- `claude/project-thread-cnd6of`: Qwen tooling, retired in CLAUDE.md.
- `local-snapshot-2026-10-16`: backup; no file differences.

Already contained: `feature/css-variants`, both `worktree-agent-*`, `pinky-port-ported-stage-fixes`, `codex/integrate-claude-20261101`; `codex/four-beat-guidance` by an equivalent commit.

## Studio

Canonical Studio, port 8080, under the ghidra lock. `studio_review.json`.
The first import patched CE Options Menus, then the save returned PROGRAM_BUSY. `studio_resume.py` finished it. Only CE Options Menus and CE Options Pages changed, and the export equals the plan byte for byte. Menu bytes and chain equal what the first client tested. `tools/widescreen.py` now retries that save.
Shared Main Executable names were applied through `decomp/game_flow/annotations.json`; the export was unchanged.

## Regressions on the candidate, WIDESCREEN OFF

Shared client 2346, cold boots, native menus and controller input. Persistent card unchanged, ef9334a2....
Shade check, guidance routes (normal, easy, mix, two_normal, two_mixed, practice, gaso_vs), and character select (release1p, release2p, frida1p, practice, danceview, pool, debug, challenger, mirror) all pass.
Static: test_widescreen 9, test_ported_stage_guards 11, test_timing_display 34, test_ce_c 13, test_ce_c_functions 17, test_select_variants 14, test_mesh_draw_skip 3.

## WIDESCREEN ON, on the same candidate

Port 2346 has aspect ratio Auto and MCP cannot change it, so captures in `ws/` were cropped and stretched to 16:9 to judge them. Nobody has watched this live at 16:9 on this candidate. Routes other than the menu set the bit in RAM after a native boot; nothing was saved to the persistent card.

- Menu: row, popup and value by real input; flag 0x03 -> 0x83. `ws/sheet_menu.png`.
- Pillarbox: the ON picture is 3/4 the width of OFF. `ws/nav.png`.
- Ending viewer, Heat: the game's TV-off effect. Bars reach both edges, then the line shrinks about the centre. This verifies the first client's full-width fix. `ws/sheet_fade_detail.png`.
- Gameplay: normal, Practice, 2P on Comet's stage, Gas-O VS route. Camera 0x1334, billboards 0x4CCCCCCE. The command bar flashes one, two, three thirds, dark between. `ws/sheet_*.png`.
- Bi-O's stage (picker step 9, stage 9), same-moment OFF/ON pairs: sea and clouds reach both edges; the black upper sky is present in both, so it is original. `ws/sheet_bio_ab.png`. The first client's `34_bio_mid` and `35_bio_late` captures show the Options menu, so they did not support its earlier claim about this stage.
- Frame time, Comet's stage, 1P vs CPU, cache-accurate interpreter, one 960-vblank match window: mean CPU 131,488 -> 132,699 ticks; slow frames 7/232 OFF, 3/234 ON; one 196,594 peak ON. `ws/fps_ab.json`, `ws_fps.log`. Short window; the slow-frame counts are not significant.
- SAVE DATA, private emulator 2351 and private card: ON survives save and reboot, OFF survives save and reboot, and the card returns to its starting hash. `ws/save_results.json`.

The first client's stage sweep (Comet, Strike, Capoeira, Kitty-N, Tsutomu, Hiro, Kelly, Robo-Z, Pander, Frida, Hamm, Pinky, Gas-O, Shorty, Heat) ran on a build whose resident code lacked only the full-width rule. Its sheets are in that worktree. It was not repeated.

## Not tested

Real hardware with a 16:9 TV. GPU time. Fever Time, results and Dance View with ON on this candidate (the first client covered them on its image). FMV stays stretched. The old version-1/2 save case. Campaign past the first match. Most roster and stage pairs. Audio/video latency of the flash.

## Worktrees

`.claude/worktrees/widescreen` still holds the first client's ignored screenshots and RAM dumps, and its working tree shows about 900 line-ending-only differences. It and its emulator on 2352 were left alone; its commits are secured. Private 2351 and Ghidra 56441 from the command-bar task were left open with emulation stopped.
