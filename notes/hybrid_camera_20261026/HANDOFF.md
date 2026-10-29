# BAG1/BAG2 hybrid camera: bounded leader framing, 2026-10-26

Latest candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `8679c0b6bc5691c9ff08d967c7c68cbf37f434a82bb7b1fccbf7f282fb424bb5`.

## Confirmed cause and policy

Studio decompilation of Frida801DBC04 and Hamm801DC6E4 confirmed that the
ordinary BAG1 score camera reads copied score difference, clamps it to
+/-12288, and has three ranges: <=4096, <=8192, and >8192. The final range
moves the target toward the winning dancer's spawnX/model height and brings
the eye to a low, close view. The wrappers already convert scores x3 into
BAG1 units. Large native leads reach that close-up range and can crop the
larger BAG2 dancers. Before-build cold-boot controlled 20000-point leads on
both stages reproduced the crop. This is score influence, not camera drift
accumulating over time. Original BAG1-game behavior was not retested here.

The hybrid keeps BAG1 stage movement, solo splines and easing; it caps the
score-camera influence before the last close-up tier. BAG2 continues to own
attack, Fever and result cameras. The cap is6144 BAG1 camera score units,
equivalent to2048 native points with the existing x3 copy. This is a chosen
framing policy, not a recovered native BAG2 constant. Actual scores, winner
judgment, command progression, stage hype, floor clearance and event cameras
are unchanged. Smaller leads and ties preserve their original camera math.

`tools/bag1_camera_policy.py` records six guarded immediate changes in each
existing director: three scheduled negative tests in predecessor/delay paths,
one positive test, and the two clamp values. All were edited and saved in
the existing Studio programs. Both functions are now named
`Bag1Camera_UpdateScoreView` and annotated. No allocation was added and the
frozen generator baseline, existing C imports and unrelated edits remain.
`patch_workspace.py` / `workspace_plan.json` record the guarded transactions.

## Evidence

- Standard Studio/C build passed35 mandatory compatibility tests, including
  the prior floor, scale, movement, attack and live-hype-byte protections.
- New `test_stage_camera_policy.py` executes the actual candidate routines
  with R3000 load/branch delays. Both signs of extreme leads stop at the cap;
  the target remains within128 of center and horizontal eye-target distance
  stays above3500 at maximum influence. Ties and small leads match execution
  of the original routine with only these constants restored in the test.
- Cold boots of Frida/Hiro on stage13 and Hamm/Bio-O on stage14 exercised
  initially tied scores, a20000-point lead for P2, the reversed lead for P1,
  and high tied scores. Only actual scores were forced; native CPU input can
  add small increments afterward. Recorded score values are in the JSON.
  The camera itself was not forced. Cases remained in both-dance section3.
- Before: P2 targetX around777, eyeY340 and eyeZ2492. After: targetX around121,
  eyeY1701 and eyeZ2492, with the eye farther to the side and both characters
  in a wider view. Before screenshots crop Hiro/Bio-O's head; the after views
  keep the leading dancer's body visible. Both lead directions were checked.
- Both controlled-score matches subsequently reached result screens while
  still in match state15 and automatically returned to state21. High score
  probes also exercise stage hype independently of the bounded camera input.

Files: `before_13.json`, `before_14.json`, `after_13.json`, `after_14.json`,
matching screenshots, `frida_return.json`, `hamm_return.json`.

`validate.py` runs sequential cold boots for the above comparisons, match
completion, ordinary campaign/conditional VS loading and native attack probes.
No old save state was loaded; no persistent memory card was replaced or reset.
The floor/spline/pose code is byte-identical to the preceding tested build;
the full existing executable path-frame regression remains in the35-test gate.
This is a bound on score-driven framing, not general collision against scenery
or a guarantee that every solo animation/path keeps every limb in frame.

Final runtime sequence passed. Ordinary ONE PLAYER cold boots of Heat,
Frida and Hamm entered gameplay on their route-selected native stages.
Both added characters passed conditional VS resource loading; those probes
stop in the loaded match while waiting for the absent second controller,
so they are not full two-controller VS matches. Files use `*_campaign.json`
and `*_conditional_vs.json` names.

Both attack sides passed on both imported stages, followed by recovery to
ordinary camera ownership0. P1 used genuine prefix/R1 input; P2 received one
controlled CPU command/timing decision at8009B2B4, after which native code
launched the attack. Camera ownership, poses and attack timers were not
forced. Imported permanent/spawn anchors stayed equal through these probes.
Files: `attack_13_attacks.json`, `attack_14_attacks.json`, corresponding
owner1/2 screenshots. Fever entry and simultaneous live attacks were not
specifically forced; their existing native routing remains in place and
owner3 is covered by the executable compatibility gate.

`final_validation.json` audits lead cases, complete-match returns, loading,
attack ownership, anchors, disc hash and emulator path. The tested candidate
is left running at normal speed with no breakpoints. Original discs and
`extracted/` inputs remain untouched.
