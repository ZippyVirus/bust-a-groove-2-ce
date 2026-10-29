# BAG1 stages: native BAG2 attack camera, 2026-10-26

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `8631e8c70555faab2e694aeda4ed9469e01f78a166230c10d3af020bde7aa1ad`.

## Confirmed cause and fix

Studio decompilation of Main Executable `Exe_FrameUpdateA` (8001361C),
camera updater 80014A6C and 800163DC established the native pipeline.
Attack-state bytes 8005FC44/8005FC76 select camera owner 8005E525:
1=P1, 2=P2, 3=both. Mode2/submode1 computes attacker goals via 800163DC,
then eases the current pose and updates LookAt before the final per-stage
matrix callback at 80013E18. 800163DC is now named
`Camera_UpdateAttackTarget` and commented in the existing Studio program;
the reconstruction annotations and context pack record the finding.

Both imported-stage wrappers omitted E525 from their native-camera gates,
overwriting the native eased pose with ordinary BAG1 stage direction.
8005FBCA, previously mistaken for an attack flag, is the result-pose flag.

Before-fix real-input evidence: `before_13_attacks.json`, screenshot
`before_13_owner1.png`. At beat9 the native attack goal targeted Heat
(-663,486,245), but the actual target stayed at (0,752,0), with the eye at
(2320,882,3717). Native attacker goal selection was already working.

The shared header `decomp/frida_stage/readable/bag1_presentation.h` now
defines `BAG1_ATTACK_CAMERA_ACTIVE()`. Frida's enabled C camera uses it in
the existing native-camera gate. Hamm's pre-camera wrapper at 801DB7B8
still calls shared framing/countdown, then tail-calls Camera_BuildMatrix
while E525 is nonzero, or the existing Hamm director 801DF528 otherwise.
Native attacker targeting, companion centering, model height, hold timing,
easing, simultaneous-attack wide view and matrix generation are reused.
No separate zoom formula or character-specific camera exception was added.

Frida's C import and Hamm's guarded 76-byte wrapper import were saved into
their existing mapped Studio programs. Existing edits/analysis and frozen
generator baselines were preserved. `patch_workspace.py` and
`workspace_plan.json` record the guarded Hamm edit. Python compiles/prepares
the helper and gathers emulator evidence; the disc byte edits are in Studio.

## Validation

- Standard wrapper build passed all 32 mandatory compatibility tests.
  `test_stage_actor_scale.py` executes the actual candidate Hamm wrapper
  with R3000 load/branch delays for owners0/1/2/3. All retain framing and
  countdown; owner0 calls the ordinary director, owners1/2/3 build the native
  matrix without calling it. Existing scale/floor tests remain intact.
- Cold-booted Frida versus Hiro on stage13 and Hamm versus Bio-O on stage14.
  `verified_13_attacks.json` and `verified_14_attacks.json` record real P1
  prefix/R1 commands, native attack clip74, attack camera ownership/goals,
  eye/target, and both dancers' current/permanent/spawn anchors each beat.
  P2 was supplied one controlled CPU command at the post-decision judgment
  point 8009B2B4, after recovery/sitout ended. Only entered-command,
  input timing and result-kind fields were set. Native game code then
  launched the attack. Camera flags, timers, poses and anchors were not set.
- Both stages exercised owner1 and owner2 followed by owner0, preserving
  attacker close-ups and returning to ordinary stage direction. Screenshots
  `verified_13_owner1/2.png` and `verified_14_owner1/2.png` capture the shots.
  Hamm P2 example at beat33: target(637,765,309), goal(654,728,308), with
  Bio-O in attack clip74. Imported-character permanent/spawn anchors stayed
  equal throughout both attack probes.

No older save state was loaded. Tests use the persistent CE memory card.
Simultaneous ownership3 is covered by the executable regression; simultaneous
live attacks, every character's attack and Fever entry were not exercised in
this camera-focused probe. The previous all-roster scale/floor evidence is in
`notes/stage_scale_20261026/HANDOFF.md` and is not a new test of this build.

Both cold-booted Debug matches also completed through result banners and
automatic return to state21: Frida/Hiro on stage13 (154 observations,
150 gameplay anchor samples), Hamm/Bio-O on stage14 (124 observations,
121 gameplay anchor samples). Imported permanent anchors remained equal to
spawn throughout. Files: `frida_full_match.json`, `hamm_full_match.json`.
These unattended full matches are separate from the genuine P1/controlled
P2 attack probes; their arbitrary R1 smoke input is not attack coverage.

Ordinary ONE PLAYER cold boots of Heat, Frida and Hamm traversed campaign
loading into gameplay. These use the native route-selected opponent stages,
not a forced BAG1 stage. Loading observations are in `heat_campaign.json`,
`frida_campaign.json`, `hamm_campaign.json`.

Both added characters also passed conditional VS resource loading
(`frida_conditional_vs.json`, `hamm_conditional_vs.json`), using the existing
controlled game-type switch at the VS handoff. These checks stop in the
loaded mode2 match waiting for the absent second controller. They establish
loading, not a completed two-controller VS match.

Ghidra analysis-only refresh expanded Hamm's existing pre-hook function body
to its new 76-byte extent and marked its resident matrix tail-call correctly.
Frida's matrix tail-call received the same flow annotation. These annotations
change no disc bytes. Both programs and Main Executable were saved.

A final Hamm/Bio-O cold-boot replay repeated both attack sides and recovery;
`final_14_attacks.json` and `final_14_owner1/2.png` include the close-up after
the initial easing frame. DuckStation is left running this candidate at
normal speed, with no breakpoints. `final_status.json` records its disc path.
