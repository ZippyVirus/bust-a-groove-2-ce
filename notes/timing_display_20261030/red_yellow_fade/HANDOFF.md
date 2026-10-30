# Red/yellow full-size fade, 2026-10-30

User request: preserve the accepted rainbow and particle animation; stop ordinary red/yellow markers shrinking from bottom to top; hold their full shape and fade them away. Test using a fourth DuckStation client because ports 2346, 2347 and 2348 are occupied. A separate build was explicitly authorized.

## Implementation

Only the ordinary-kind branch in marker() and the recent-input age cap changed in this revision. Red/yellow keep their full 2x3 geometry, retain full brightness at ages 0..8, fade channel level by 16 per native tick at ages 9..23, and emit nothing at age 24. Their actual input position stays fixed. Award age remains capped at 48. See MATH.md for the equations and the opaque RGB fade limitation.

The JUST rainbow, native button-origin spiral, palette, layering, input masks, CPU routing, mode defaults and all native judgments/scoring remain the existing implementation. A captured reference from the previously accepted ELF protects 36 rainbow GPU packet/state fixtures. This is a sampled exact comparison, supplemented by the existing geometry/palette/particle and native HUD differential tests, rather than a claim that every possible game state was enumerated.

The compiler still uses 6,020 bytes of code/data inside the same reviewed six HUD ranges, plus their 48 trampoline bytes. No allocation grew. Guarded import changed two regions of the existing Studio Game Flow program, with no baseline replacement. Studio edits were exported before and after import; annotations were refreshed and saved.

## Build identity

- Build command: python tools/ce_build.py build --experiment community --out "C:/Bust a Groove 2 CE/BAG2_build/timing_fade_test"
- CUE: C:/Bust a Groove 2 CE/BAG2_build/timing_fade_test/BAG2CE_USA.cue
- BIN SHA256: 77c244918b79e033667b07db6c8f11edd7ccbb48206c748b18d66d359afc5043
- Timing ELF SHA256: fb8a66e8d8d06d4525eedeb7b189a0fd95ab34955b2b538b35343913b15c857e
- Mandatory port gate: 93 tests passed for Frida, Hamm and Gas-O.
- Timing MIPS tests: 27 passed, including fixed-size ordinary fades for both sides at every age and exact accepted rainbow fixtures.

## Runtime validation

Both cold-boot validations completed successfully:

- Ordinary 1 PLAYER GAME selected through native title and character menus. Native game type was 1 and the debug-request flag remained zero. No Practice match or debug stage routing was used.
- Human red early/late inputs expired at age 24 with fixed input X. The accepted non-JUST result at X189 used yellow; JUST results at X180/X184 retained the rainbow. The case label yellow_early produced a native JUST on this song and is counted as JUST, not yellow.
- PARTIAL and FULL feedback were exercised. The FULL test used only the cosmetic mode setting, then restored normal mode 1 and Practice override 2.
- Campaign CPU produced non-JUST results with error +5 and a natural JUST at attempt 32 with error +1. Both used the corresponding native-derived marker X and kind; no CPU timing, RNG, scoring or result state was written.
- After a second cold boot, the title idle timeout entered a real demonstration. Both sides produced native yellow and JUST results, all four side/kind combinations. Native demo state 11 and game type 0 were observed, with human-routing flag zero on both sides. No game-mode or result writes were used.
- Both final checks compared 6,078 nonmutable live code bytes with the exact isolated disc. BIN/ELF hashes, mode defaults, mounted CUE and persistent memory card were confirmed. Evidence: filtered_final.json, demo_final.json, filtered_results.json, cpu_results.json, demo_results.json and the runtime logs. Screenshots and 64-frame input/result traces are alongside them.

The runtime uses DuckStation rather than original PS1 hardware. Practice was not entered during this revision's runtime tests; FULL was exercised in ordinary single-player and its shared rendering was covered by the MIPS tests. Port campaign/VS/debug regressions are not newly claimed for this HUD-only edit.

The isolated portable client uses native MCP at http://127.0.0.1:2349/mcp and mounts the existing BAG2_build/memorycards/BAG2CE.mcd. Runtime path and PID are in client.json. The tested client was finally restarted with its visible window and the same isolated CUE; PID is updated in client.json, and visible_client_final.json confirms its mounted image/card at normal speed 1. Other emulator clients were not stopped, reset or reconfigured. No old save states are used.

Initial harness attempts: the original urllib transport exhausted Windows TCP sockets during rapid capture. A task-local persistent HTTP transport now reuses one connection. Faster transport exposed asynchronous frame_step completion; the task-local wrapper now waits for the native paused state before the next step. Two menu attempts therefore timed out and were retried, not counted as gameplay passes. The final campaign run completed with exit code zero. These harness changes are local to this notes directory.

## Integration with concurrent work

The source and guarded bytes are integrated into the shared BAG2CE_Studio workspace and exported edits. This is not a Git branch merge. No branch switch, reset, broad staging or commit was performed. Other clients have unrelated edits in the same checkout and additional worktrees, so the shared edits.json must not be replaced with a whole-file copy from an older branch.

The shared candidate and publication were not overwritten by this isolated test build. After the concurrent clients finish, review and merge their branches one at a time, preserving the final Studio export, then make one combined candidate build and run the relevant regressions. This isolated image is evidence for the exact hash above, not for future combined builds.
