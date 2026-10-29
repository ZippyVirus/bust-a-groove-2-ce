# Solo camera floor crossing, 2026-10-26

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `558985b8d36d5bc236574235bc9d4c4d0707e30d94127b8fd12fb6b9458a642e`.

## Evidence and scope

The reported underground solo view is reproducible. Ghidra confirmed that
Frida's ordinary director801DCDCC selects common BAG1 paths13..20 and plays
them through801DB88C. That routine decodes/interpolates the path, mirrors X
for P2 and adds the dancer-relative XYZ offset before outputting the pose.
Hamm uses the same director at addresses +AE0. The original pose wrappers
copied that result directly to BAG2's camera globals without a floor limit.
This is separate from the native attack camera fixed in the preceding build.

The eight selectable solo paths all contain negative eyeY coordinates.
Common path15 reaches -2548 before adding the dancer offset. In cold-boot
tests, forcing only the selected path pointer in a0 at the normal path setter
(801DCD34 Frida,801DD814 Hamm) reproduced negative world cameraY on both
solo sides. No camera coordinates, actor anchors or chart state were forced.
Frida's minimum observed Y was -1996; Hamm's was -2020. Screenshots show
the floor disappearing while the dancers remain visible from below.
The first unforced Frida run selected safer paths and reached minimumY106,
which explains why a single ordinary match can miss this issue.

Before evidence: `before_13.json`, `forced_before_13.json`,
`forced_before_14.json`, and their floor/below screenshots. A raw source
instruction dump at BAG1 80016C1C confirmed angle calculation, not a missing
Y sign reversal. The original BAG1 game was not played in this investigation;
these tests do not establish how often its original stage showed this view.

## Fix

`decomp/frida_stage/readable/bag1_camera_pose.h` is the shared camera output
boundary. It copies the private eye/target/roll to native globals, limits
rendered eyeY to128, then the caller recomputes native LookAt. 128 is an
engineering choice for positive clearance above floor0, one eighth of a
native1024 stage unit; it is not a recovered original-game constant.
Only camera height changes when it would otherwise fall below this limit.
Private spline state, timing, X/Z, target, roll and side mirroring remain
intact. Native attack and result cameras bypass this ordinary-path boundary.
This is a floor constraint, not general camera collision against walls.

Frida's enabled `FridaCamera_Angle` C function at801DF800 imports the shared
code through the normal guarded Studio C workflow. Hamm's angle entry
801DF4BC jumps to the shared compiled140-byte helper at801DB804..801DB88F,
immediately after the pre-camera wrapper and before live hype state B8B8.
`patch_workspace.py` and `workspace_plan_final.json` record the final guarded
edits. Existing Studio programs, analysis, independent
edits and frozen generator baselines were preserved. Both programs were saved.
`BAG2CE_SoloCameraAnalysis.java` names the new mapped helper and annotates
resident tail calls without changing bytes.

## Validation

The standard C/Studio build passed all33 mandatory compatibility checks.
The new executable regression runs BOTH candidate pose functions with R3000
load/branch delays against every frame of all8 selectable solo paths
(3840 executions). It checks minimum height128, unchanged X/Z and target,
unchanged private spline, native LookAt dispatch and Hamm's actual entry hook.
Existing movement, scale, floor-offset and attack-camera tests still pass.

An intermediate allocation atB840 crossed live hype byteB8B8. Visual review
caught ceiling-only Hamm views. Native tracing found a0=8001F948 at LookAt:
the draw wrapper's hype-byte store changed a LUI from8005 to8001. Ghidra xrefs
in the Hamm stage confirm writes801DB708 and reads801E224C/801E3034. I withdrew
only this task's misplaced helper and its new analysis, restored the original
zero data and moved the helper to B804..B88F. The linker now bounds both code
regions before B8B8; the gate checks that byte remains initial0. Final runtime
surveys compare loaded helper bytes with the disc during both solo sections.
Earlier `forced_after_*.json` and `regression_*` files describe the withdrawn
b1af6627... build, not final validation. The height_probe/clearance500 files
are temporary RAM experiments used in diagnosis, not disc validation.

The initial after-fix path15 replay on Frida's stage recorded414 observations,
minimum renderedY128 and zero negative cameraY samples, covering both solo
sides while private splineY still went below ground. The screenshot now shows
the floor during the same low part of the solo. Files:
`forced_after_13.json`, `forced_after_13_floor_1.png`,
`forced_after_13_floor_2.png`. Frida's result and automatic return to state21
also passed (`frida_return.json`).

The initial Hamm replay reached minimumY128 but its screenshots exposed the
misplaced-code corruption described above; it was not accepted as a visual
pass. Final-build evidence uses `final_after_*` and `final_attack_*` names.
Runtime surveys sample poses rather than every emulated frame; the executable
regression supplies exhaustive path-frame data.

No older save state was loaded and the persistent memory card was not
replaced or reset. Additional loading/attack regression results follow.

Ordinary title-menu ONE PLAYER cold boots passed for Heat, Frida and Hamm,
including route-selected native stages and entry into gameplay. Both added
characters also passed conditional VS resource loading using the controlled
game-type handoff. The VS probes stop after loading while waiting for the
absent second controller; they are not complete two-controller VS matches.
Evidence: `heat_campaign.json`, `frida_campaign.json`, `hamm_campaign.json`,
`frida_conditional_vs.json`, `hamm_conditional_vs.json`.

Final allocation cold-boot replay: Frida recorded418 observations and Hamm310.
Both reached minimum renderedY128 with no negative samples, covered both solo
roles, and passed comparison of loaded helper bytes against the linked disc
through their solo sections. Final Hamm screenshots show the dancers again,
without the intermediate ceiling-only corruption. Both matches observed
results while still in match state15 and automatically returned to state21.
Evidence: `final_after_13.json`, `final_after_14.json`, their floor screenshots,
`frida_final_return.json`, `hamm_final_return.json`. Final loading and attack
tests run sequentially in `validate_final.py`; their data files replace the
corresponding loading probes and use `final_attack_*` for attacks.

The full final sequence passed. P1 used real command prefixes and R1; P2 used
one controlled CPU command/timing decision after recovery at8009B2B4, then
native game code launched the attack. No camera flags, poses or attack timers
were forced. On both stages the camera selected owner1 and owner2 close-ups,
then returned to owner0; imported permanent/spawn anchors stayed equal through
the probes. Simultaneous owner3 remains covered by the executable gate rather
than a live simultaneous-attack test. All eight solo paths are covered by the
executable regression; the live low-path proof selects path15 specifically.

`final_validation.json` audits the final disc hash, minimum eye heights,
runtime code integrity, attack ownership, anchors, result returns, loading and
mounted emulator path. DuckStation is left running the candidate at normal
speed with no breakpoints. Neither original discs nor extracted inputs changed.
