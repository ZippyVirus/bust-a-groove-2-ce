# Hamm movement and shared port compatibility, 2026-10-24

Latest candidate: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `9ac0606422f25f27de9b91d0fffbd7a8be27eabda486ca5ab090760832751f6a`.
Studio build job: `f4333944-8b07-498f-89ff-674ad84ef285`, complete.
Previous select-lock and campaign-map fixes are retained. Published snapshot
is unchanged. The persistent completed card was preserved.

## Confirmed cause and fix

The existing Frida root-anchor guard already included Hamm. It skipped
Actor_RebaseRootOnClipChange (8002A7DC), which otherwise replaces +14B8/+14C0
with world position minus the sampled root at clip transitions/loops. That
alone was insufficient. Actor_ClampRootTravel (8002A858) independently modifies
the same anchor when local root movement exceeds the controller's distance
limit. Hamm's larger dance and long-finisher movements exercised that path.
Before fixing it, real-input samples showed P1 anchor drift up to 718 units
and P2 up to 551 units relative to their spawn anchors.

Ghidra decompilation and disassembly confirmed both functions and the native
prologues. Names/comments were saved in Main Executable and confirmed original
meanings were added to decomp/main_executable/annotations.json. The original
context packs were refreshed; CE-only code is not added as an original routine.

tools/bag1_movement.py defines BOTH movement guards. Imported Heat identities
(id 0, costumes >=2) preserve their anchors on both paths, retaining local
dance root motion. Native ids and Heat costumes 0/1 use the native paths. New
imported Heat costumes inherit this policy without another per-character test.
The guarded import in patch_movement.py changes only the distance-clamp entry
and 44 bytes at 8002DA34. That space was the retired icon-only map copy; the
complete native map table remains at 800569FC. Existing code at 8002DA6C and
all frozen baselines are preserved. workspace_plan.json records exact bytes.

## Actual runtime checks

All used cold-booted candidate, genuine pad input, native execution breakpoints
for timing, and read-only telemetry. No score, actor, route or other RAM writes;
no emulator save states. Intro/menu boot speed varies between 1x/2x as recorded
by the runtime helper; command-driving runs at 2x. Final emulator speed is 1x.

- Hamm normal P1, alternate P2, Hamm stage: 97 sampled beats, P1 score 11100.
  P1 exercises long finisher clips 51,52,53, ordinary dance clips and transitions.
  Both dancers' permanent XZ anchors remain exactly at spawn, -784/0 and +784/0.
  Maximum sampled anchor drift is zero on both sides. The matched pre-fix run
  sampled the same 97 beats and P1 dance/finisher clip set, with 718/551 units
  of drift. CPU choices and final scores differ between runs.
- Alternate Hamm P1, normal Hamm P2, Hamm stage: 53 sampled beats. P1 executes
  attack clip 74 and finisher 52; P2 exercises hit/recovery clips 89/90 and
  finisher 52. Both sides retain zero sampled anchor drift. Screenshot
  hamm_alt_attacks.png and per-beat telemetry record the run.
- Frida P1 vs native Heat alternate P2 on native Heat stage: 65 sampled beats,
  including Frida finisher 53. Frida's anchor remains -520/0 with zero drift;
  native Heat retains normal engine behavior, with its anchor changing during
  motion. This is a native-path control, not a claim that native anchors must
  be constant under the import policy.
- The normal Hamm run continued without input to beat 193 after its 192-beat
  chart, reached the native loss/result sequence (11100 / 13950), and returned
  automatically to Options. Ending observations/captures are recorded under
  notes/port_regressions_20261024/movement_final_end*. The observation watcher
  attached during the result sequence, so it did not capture every result
  frame. The two control runs are partial matches, not complete-song tests.

motion_summary.json asserts the imported anchor invariant across every sample.
It lists all exercised clip IDs, so unsampled animations are not silently
claimed as tested. movement_inputs.py, control_runs.py and summarize_motion.py
are reusable for future port checks; attacks are enabled with --attacks.
This turn did not exercise every clip/frame, full campaigns, two-human VS or
real hardware. Local dance translation is intentionally retained and may move
the rendered actor temporarily; the permanent anchor must not accumulate it.

## What now prevents known omissions

Documentation alone did not prevent this regression. ce_build.py now calls
tools/check_port_compatibility.py for the Studio port profile before issuing
a successful build receipt. Ghidra's Build Candidate and both agents' required
wrapper therefore use the same gate. It validates actual candidate bytes for
both resident movement guards and runs 20 port integration tests covering the
known framing/countdown, announcer bank, camera/result slots, song cutoff,
stage matrix/hype relocation, supplied art and campaign map regressions.
Negative tests corrupt each movement hook and confirm rejection.

tools/bag1_ports.json is the shared port registry. Each registered stage gets
native camera-slot and final-chart/cutoff validation. New completed ports must
be registered. Results are written to candidate/PORT_COMPATIBILITY.json and
hashed in BUILD.json. Runtime behavior is explicitly recorded as requiring
separate testing; byte identity does not prove a dance or match passed.

AGENTS.md, CLAUDE.md, BUILD_WORKFLOW.md and PORTING_BAG1.md all describe the
mandatory gate, shared policy and measured animation acceptance requirements.
Future fixes belong in the shared code/checks and guide, not only a port's
private notes. Do not bypass the gate or regenerate Studio baselines to pass.

77 regression tests passed (tests.log), including the 20 automatically run by
the build. Expected linker failures in negative fixtures are not test failures.
final_validation.json confirms candidate hashes, Ghidra export digest, C
synchronization, compatibility receipt, valid persistent card, released pad,
zero active cheats/patches and an untainted candidate mounted at normal speed.
