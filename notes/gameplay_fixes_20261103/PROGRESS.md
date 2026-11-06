# Gameplay fixes, 2026-11-03

Worktree: C:/workspace/gameplay-fixes-20261103. Canonical unrelated dirty work preserved.
Completed capacity source secured in 160a567, reconciled with gameplay checkpoint in 6e0aff8.
Shared Studio byte union was verified, not resolved by choosing a JSON side.
Primary DuckStation 2346 is explicitly authorized; PID7476 verified. No old states. The full campaign
test invoked native autosave. See the card-preference restoration evidence below.

## Implemented and evidence

- Inactive finisher/knockdown bars suppress both CE guidance and native lead flash. Two-sided finisher packets passed cold boots in Debug and ordinary campaign loading passed. Real R1 attacks on Pinky produced native attack knockdowns with command0/recovery2. More full regression coverage remains.
- L1 and R2 default to Dodge; explicit nonzero saved bindings retain their semantics. Menu screenshots show L1/R2 Dodge on both sides. One hint binding per action prefers R1 Attack and R2 Dodge. User revised the layout: combo/freeze now centres at y146 directly below the bar, and hints use native seven-pixel HUD name lettering/blue CLUT row12. Revised compile and 41 timing tests pass. hud_names cold boot visually confirmed both hints and Combo position; both-side finishers and P2 attack knockdown had all seven native bar pieces dark. The image passed 302 port/11 widescreen/3 Options checks. Card unchanged. Real Pinky attack screenshots include delayed R2 Dodge. Timing/remapping focused suites: 65 passed.
- Shared camera phase4 hold imported into mapped Frida/Hamm and compiled for generated stages. Old Hamm trace jumped from eye(-2359,424,-3457) at clock6778 to (0,752,4000) at6790. Compiled callback transition test passed. Camera build passed 300 port checks. Cold boot still reset the pose during phase4. Phase4-only and actual-beat guards were both late. Native bytes 8009A358..A39C confirm the four-tick-early section clock can clear the solo while the actual index still equals total. A third guard uses BeatAheadIndex>ChartTotalBeats. The expanded test fails both earlier versions, and the new source fits exactly in Hamm's 2544-byte slot. The ahead-boundary build passed302 port/11 widescreen/3 Options gates. Hamm cold boot held eye(-1076,465,2052) from ahead193/actual192 through phase4, then changed on the native result flag; card unchanged. Broader camera instability is not established as solved.
- Kitty normal ending viewer reproduced a GPU stall at ending timer11300. DMA-chain inspection found a self-link at packet80086BC8. The widescreen converter accepted allocations in either frame half and could cross into the next frame. The fix restricts allocation to finished parity^1. Its new test fails the old resident and passes the new one; all11 widescreen tests pass. Rebuild passed 300 port/11 widescreen gates. Kitty normal ending viewer then completed, advanced through timer19012 and returned to title state7, card unchanged. This does not establish ordinary story completion or fix Z placement.

## Findings that are not fixes

- Kitty claw native phases0/1/2/3/6 were observed on Pinky; screenshots show the claw during descent and grab. No claw-source replacement made. Need remaining stages and costume/P2 coverage.
- P2 Mix direction-only input: modes0001, 100 sampled frames, no new red input marker. Native per-mode final masks retained. Intermittent user report is not yet reproduced.
- Pinky result camera held its final pose through continue/fade. Hamm did reproduce the pre-result reset above.
- Pinky master127/applied255/track26 confirmed from a coherent native RAM snapshot. New authored Hamm audio is +3.386dB decoded RMS at equal duration, with fewer modeled postmix clipped samples (0.186% to0.000216%). Frida routes its own volume240 and Heat uses185; Strike already had251 and is preserved, Gas-O165/Pinky255/Hamm255 stay. Source processing, native byte arithmetic and timing tests pass; combined rebuild/runtime audio checks pending.
- User clarified icons themselves, specifically Pinky diamond, when asked about the VS/Stage Select icon issue. Inspect icon pixels/placement, not the VS logo. Both select and campaign uses of the supplied atlas are being compared.
- Native ending initialization DOES call Scene_LoadStep with stage12. The earlier stale-hook idea remains unconfirmed; the observed GPU stall supplies a concrete different cause.

## Still open

The latest requested Combo/name-font revision is implemented and cold-boot verified in the isolated hud_names image. Full requested scope includes claw consistency, Pinky left-edge particles, Kitty result truncation, icon corners/height, song loudness, ending completion/Z placement, intermittent P2 Mix markers and Hamm camera stability. Do not mark all13 requests complete from build gates or these partial observations. Final canonical candidate integration and sealed handoff have not been performed. No publication or push.

Native Pinky campaign observations: five wins reached with real campaign transitions from the RAM-only pool fixture, then P1 lost on node5 at CPU30 vs0. Card unchanged. This is not story completion. Two result MP4 captures and native clip-frame traces are in kitty_story_continuation; animation truncation has not yet been established.

## Later full-story evidence and Fever/save-buffer fix

The full Kitty story fixture (real 1P selection, temporary RAM rival pool and existing DEBUG CPU
override, no route/score writes) reached all eight native nodes, autosave and ending entry, then
raised ReservedInstruction with EPC80052D78. Paused RAM contains the save signature there. The
final-linked Xa_Play jump targets this same address: bag1_fever's stub reused g_SaveBackupB's
runtime home. This is a second defect, separate from the previously repaired GPU packet-half
boundary. Retired-layout regressions in test_fever_overlap_before.log show the actual CPU exception
after populating that buffer, and the exact allocation overlap.

FeverStub now has its own 152-byte reservation at8005F6D0 in the inserted data area (132 code bytes).
Existing tables, fixed freed-RAM roster/icon allocations and save-buffer homes retain their addresses.
build_fever_allocation.log passed310 port/11 widescreen/3 Options checks. Disc SHA256:
26807137935965df996bfcd72160dba560fe06ea95fa9fa5f10b65fe00c5416c.

The cold-booted retest in kitty_story_fever_fixed completed native route0..7, Fever and Kitty's
credits/ending (timer0..19004 sampled) and reached native state30 via33. In final RAM, g_SaveBackupB
contains the save signature while the new Fever stub still exactly matches the disc. No CPU state
or route transition was forced. This verifies the reproduced normal-Kitty story crash fix, not
every character/costume ending or the reported ending Z issue. The HUD UV audit found no other
gameplay-state primitive sampling the new hint glyph strips. Ending-state hits require a separate
VRAM texture-lifetime check because the credits reuse that page.

The first full story's autosave also persisted temporary rival-pool fixture bytes45..47. That was
an unintended test side effect. Only those preferences were restored from the recorded pre-fixture
RAM, through native Options > MEMORY CARD > SAVE DATA, then verified by cold reload. No card file
was reset/replaced. fixture_preferences_restored/results.json records the native save, valid record
checksums and preserved new campaign-clear flag. The corrected full-story harness restores all
temporary pool fields in RAM once node7 is loaded, before native autosave. Its retest left the card
byte-identical (SHA25649ca0841751c3aff17c57bfd3906d64da8b96f89a63d9d1f287bae3edb30b9c8).

## Claw clarification

The user means the grabbed opponent remaining visible at the top after the lift finishes, not
missing claw geometry. Native P1/normal Kitty's hold body801CE5E4..801CE75F writes the victim's
permanent anchor from the claw pose and clamps primary claw Y at3000, or7000 on native stage11.
The prior phase6 screenshot was at Y1862 during ascent, so it was not evidence about full lift.
claw_hold_stage_16 captures a real Kitty-versus-Comet attack on Pinky's stage at Y3000: the victim
is out of view in that home shot. A separately labelled RAM-only7000 experiment also hides it;
that experiment is not a changed-disc fix or feature validation. Need other angles/opponents and
ported stages before selecting the visibility fix. Card unchanged by this probe.

Later exact reproduction: the user specified Kitty versus Pinky on Pinky's stage. Real selections
and R1 attacks in claw_kitty_pinky_repro show Pinky's feet at the top edge while claw Y is3000.
The new bounded hold block in tools/kitty_claw_visibility.py is imported into both sides/costumes.
It retains the native ceiling threshold and release timer, but crossing that ceiling on a ported
stage parks at the existing native-stage11 offscreen height7000. A gradual higher ceiling alone
can outlast a short attack; the changed-disc policy does not add ascent time. Native stages and
all four release paths match original instructions in execution tests. The whole built overlays
differ from their native baselines only at this reviewed block and its release branch.

build_claw_ending_guard_retry.log passed318 port/11 widescreen/3 Options checks. Disc SHA256:
ac88658369adeb15901e0e598f6eacc8ff08235e27a5deb7080c418418c39eee.
claw_kitty_pinky_fixed is a cold boot of that disc, without RAM code changes: Pinky is fully out
of view during the high hold, then back at currentY945/permanentY0 by clock4490. Card unchanged.
Actual P2/costume runtime checks and other stages remain to be run, beyond four-overlay execution.

## Ending origin and hint spacing

The old movement guard inferred port framing from spawnX!=controlOriginX. Kitty's native ending
deliberately moves origin to(0,80,-4550) at timer2136 while spawn stays(-672,0,0). The old guard
selected the spawn-centred soft clamp and pulled her from Z-4247 to-427 over142 ticks. The new
guard uses the installed stage-camera call to identify port framing, retains native handling for
native dancers in native scenes, and still uses soft limits for imported dancers/ported stages.
Original clamp body8002A858..8002A937 is reconciled in readable/actor_root_clamp.c. Its guard still
fits64 bytes without touching unknown data at8002DA60..8002DA6B or the select helper at8002DA6C.
The stack step is in the entry jump delay and RA save in the guard branch delay. Three focused
guard tests plus the shipped-entry integration fixture preserve the framed-stage behavior and
add the ending-origin case. The old fixture was updated to install its actual ported camera,
retaining its original soft-limit assertion. No gate was removed or relaxed.

kitty_ending_origin_fixed cold-booted the native Ending Viewer:19 samples in timer2150..3000 keep
the scriptedZ-4550 origin and dancer within1100 of it. Credits complete through timer19012 to
state6, card unchanged. This verifies normal Kitty placement, not all characters/costumes.
Ending GPU audit hits use a separately uploaded texture: ending_texture_lifetime.json compares
native VRAM with the gameplay HUD sheet and confirms all eight hint strips differ.

Native audio_runtime cold boots verify Frida track29/master127/applied240, Hamm27/127/255 and
Heat(BAG1)24/127/185. Ten-second native audio/video captures were retained; card unchanged.

The attack hint moved from184 to170 after a capture showed overlap with native MISS at180.
Seven-pixel blue name lettering, Combo/freeze centre146 and Dodge102 remain. The spacing change
is imported into Studio,41 timing tests pass, and only Game Flow exported bytes changed during
that import. This last spacing revision has not yet been rebuilt or cold-boot checked.

Latest user clarifications: icon defect is the ordinary single-player loading map, not Stage
Select or the VS logo; the animation report means Kitty's win pose after YOU WIN. The corrected
campaign_loading_probe captures through the full load rather than stopping on state15 entry.
campaign_pinky_icons_full reproduces the dark bitmap shadow and restores fixture preferences in
RAM; card unchanged. Icon-shadow correction and precise win-pose end tracing remain pending.


## November3 follow-up: map, geometry and revised action hints

The icon location is the ordinary1P route map. campaign_pinky_icons_fixed captures
the changed disc with Pinky's diamond's outer dark shadow removed. Native35x21
records, palettes, connectors and other pixels remain; only the rounded32x18
front face survives in build-copy port buttons. Card unchanged.

Actor_InitTransform8002B40C derives actor+1534/+1538/+153C from model offsets and
bind scale. Actor_GetCameraTarget80014068 uses +1538 as camera height. These
original excerpts are reconciled in actor_camera_geometry.c, named in Studio,
and their context packs refreshed. The shared once-only132/85 stage scaling now
also updates these offsets. Hamm reuses its mapped396-byte scale helper, reducing
his bounded camera.c block from2544 to2244 bytes. Frida's helper resides in the
angle-code reservation. The325-check geometry/map/Gas-O-art build passed; native
Kitty vs Pinky won with clip94 reaching frame143 of144, height646->1003, and the
captured raised arm/head visible. Other win variants/shot seeds remain untested.
No early animation stop was reproduced in either successful win-pose trace.

A first geometry retest instead lost and later raised AdEL at EPC80048840 with
BadVAddr800527EA on CONTINUE. Cause unknown; it is retained as a separate native
failure, not attributed to the height change or declared fixed. Its QA CPU levels
had been set after Match_ResetState snapshots skill. The corrected harness sets
DEBUG CPU levels before loading and preserves card preferences. That winning
retest completed its pose wait to native Match_SetExitPhase; card unchanged.

The user's later layout replaces the earlier Combo/hint choices: Combo/freeze
returns to the exact retail y166 word at800913E8. Attack R1 is right-aligned at
each fourth input's right edge below the indicator (baseline139); Dodge L1 sits
above (baseline102), in red from native grey CLUT4 with red modulation. Blue
Attack/Parry uses native name CLUT12. Both words precede one binding. Saved
explicit mappings remain truthful; L1 and R2 both remain effective defaults.
Only the button glyph bounces, using the fourth-box native-clock envelope.
Attack/Parry fades over8 game ticks when unavailable, including empty stock,
knockdown, outgoing attack and the two-beat solo approach. It returns immediately
when usable. Native unavoidable victim holds do not advertise a response.

The seven-pixel PARRY glyphs come from the same retail name lettering, in verified
empty row240 texels. All existing HUD resources remain byte-exact. Sharing the
native stock/score constructors and shake arithmetic fits the revised code in
10368/10372 reviewed bytes, without expanding the overlay. Full retail packet
comparisons still pass. A new regression preserves the OT tag's command-count
byte in the compact sprite writer. The packer now rejects aggregate overflow
before searching and memoizes impossible equivalent bin states.

Native trace vs_mix_tag shows launch at clock696/BeatIndex4, third response beat
at780/index7, fourth at810/index8. The first window ended at the fourth beat and
could not show L1's fourth-beat bounce. The updated tests fail that version; the
new window uses launch+3/+4 and all46 focused HUD tests pass. The corrected disc
build_hint_counter.log passed325 port/11 widescreen/3 Options gates. Native visual
retest vs_mix_counter is in progress; do not claim it passed before inspection.

The two completed long VS Mix traces (vs_mix_long_reuse and vs_mix_tag) each
advanced1200 distinct clocks, exercised two real P1 R1 attacks/240 attack samples,
and saw no red P2 input markers from directional presses. This is non-reproduction
in that setup, not a generic Mix fix. The native per-mode final masks stay intact.
A broader input-phase sweep is still useful. The task-local runtime_http.py reuses
one TCP connection (1000 read-only native calls verified); it does not replace
other clients' independent shared-tool work. All these probes preserved the card.


## November4 native verification and display fault

vs_mix_counter cold-booted e5d5e17cb3d82bda612de2b35edf2b9c3c779ddb6fb35e97fe166bebd69ce9a2.
Native captures show red Dodge L1 and blue Parry R1 on the fourth beat, button-only
bounce, and the blue prompt fading when Kitty is knocked down. The record reaches
word8 on the third response beat and retains it on the fourth. The1200frames
include240attack samples, no directional red input marks and an unchanged card.

mix_arrow_sweep continued that same match for2400distinct clocks,142direction
press edges spaced17frames apart (covering differing beat/judge phases),2020
active-command frames and the first solo. No P2 red input marks occurred. This
remains non-reproduction in this setup, not a claim that every reported Mix case
is fixed. All mask values and original judgement behavior remain authoritative.

The first solo fade began at the two-beat boundary. An8tick lead made state alpha
zero on time, but a captured frame still showed the last dark text. The final
12tick lead accounts for8fade ticks plus4buffered-display ticks. On current disc,
solo_fade_render_lead shows alpha zero at3411, no displayed hint at boundary3416,
and continued absence through solo timestamp3476 while P2 still has2attacks.
All46focused HUD tests pass. Code remains10368/10372reviewed bytes.

The separate CONTINUE crash is traced to new CE widescreen data, not attributed
to actor geometry: old ws_pillar527DA is unaligned, while original libgpu48840
loads env+16 with lw. Its native BadVAddr527EA exactly matches that operand.
The regression executes the actual SDK load and reproduces the retired fault.
.balign4 moves only the record to527DC, within its existing36byte slot. The
original function was read in full and its mode condition reconciled in
libgpu_display_excerpt.c; Studio evidence and context pack are refreshed.

build_disp_env_align.log passed326port/12widescreen/3Options gates, BIN SHA256
b661c4532ca88bd207657dd438da51180f81e9f8ddad4b8076593a871d35f687.
continue_aligned cold-booted a real1P Kitty vs Pinky loss with CPU levels set
before reset. It displayed CONTINUE, completed726stepped frames to state6, then
reached ready title7 without the prior exception. Card unchanged. Fixture pool
fields were restored in RAM before play. Capture artifacts were moved from an
accidental drv.HERE-derived output folder into this task's continue_aligned;
the harness now uses PROBE_DIR to avoid star-import name collisions.

The camera linker now defines the external scale-helper address only for Hamm.
Other stages had a duplicate absolute symbol hiding their local helper in reports.
Four generated camera blocks are byte-identical after this metadata correction;
the new compatibility test verifies local addresses and unchanged built bytes.
Current full gate includes that test (326). No canonical source merge, final
combined candidate integration, publication or push has yet been performed.

## Additional native coverage, November4

P2 Kitty normal and alternate costumes versus Pinky on Pinky's stage each have
112 high-hold frames, fully hidden settled victim captures, and floor-level
permanent/spawn anchors after release. P1 alternate Kitty also passes with114
high-hold frames. Normal P2 holds pass on Frida, Hamm, Gas-O, Heat and Strike;
the inspected settled frames hide Pinky and both actors return toY0. The eight
new run records/video/trace hashes are in claw_coverage.json. A RANDOM-slot test
and invalid slot were not counted as named-stage checks. The corrected helper
asserts the registry slot and actual cursor stage ID (field+1D, not previous
index+1B). All these runs kept the card unchanged.

Full native-speed widescreen Pinky/Hamm songs reached26940/18060points, win,
Fever and exit33. Their28/21pre-result phase4samples each retain one exact camera
pose; both spawnY values and ordinary-dance permanentY remain0. The sampled GPU
walks find0other effects reading the new lettering texels. Eight full-frame
movie samples per stage did not reproduce Pinky's left-edge black particles or
another Hamm camera fault. This is limited non-reproduction, not an assertion
that every reported case is repaired. Reports retain movie and trace hashes.

Fresh focused tests pass46HUD/timing and24controller-remapping checks. A locked
live Studio export matches all23changed components exactly, SHA256
fe3b7570ed8048c229b2193b74273a2d3614e00abe8ad64a1ef7666e887c9851.
The ordinary-story QA driver now also installs the task's persistent HTTP
transport and supplies DEBUG CPU parameters before the first native match reset.
No game source changed after the d2a9b7b build checkpoint.


## Final canonical candidate, November4

Reviewed source merge507a1c5 and receipt commit35110fc produced canonical
candidate BIN25190b10445871bbe55e2d064036c4c80918c3d6ad5e46896323ddcdbaf6a7bd.
326port/12widescreen/3Options gates passed. The remaining hash difference from
the isolated image is the pre-existing canonical Frida label override, preserved
by the builder's explicit override policy. Executable/all other archive leaves,
audio, C source inputs, timing ELF and HUD lettering are unchanged.

The saved-pool ordinary Kitty campaign completed eight native match nodes,
autosave/Fever/ending0..19008 and state30. All three observed win clips94/95/96
reach143/179/124final frames; completed pose96 remains held in phases6/7. Ending
origin[0,80,-4550] and permanentZ-4550 coincide at timer2146. The initial
fixed-node pool-restoration harness failed on a branching route; its settings
were restored through native Options back to the exact old card. That fixture
is retired. The subsequent ordinary campaign legitimately added clear flag+42;
in-memory reversal of only that flag/checksums reconstructs the entire old hash.
The actual card preserves new progress, hash e7afcd28b526334cb4935ca3e98a75a1ad6c66f4276923b58be1b0189137761c.

Final native VS passes1200distinct clocks,240attack samples and0P2arrow marks.
Both finishers and a real Pinky knockdown have all7dark pieces; Parry/Dodge is
captured on the fourth beat and the blue hint fades on knockdown. The corrected
GPU audit distinguishes unsqueezed queued sprites from converted quads; it does
not lower the color/count requirement. Solo clears at3411before boundary3416.
CONTINUE completes718steps to6without AdEL.12Gas-O portrait VRAM checks pass
on the same candidate. High-hype Pinky attacks (15030points/hype2,1073steps,
10inspected frames) produce no HUD texture collisions or reproduced particles;
a settled high-hype Kitty hold is also fully offscreen.

Final Studio export remains exact across23components (fe3b7570ed8048c229b2193b74273a2d3614e00abe8ad64a1ef7666e887c9851),
Csync0byte changes. Candidate is paused in authorized primary2346/PID7476,
both sides human. Unreproduced particle/win-timing/Mix/jitter reports and
primary dirty-source preservation remain explicit in FINAL_HANDOFF.md. No
publication/push, card reset/replacement or old state validation.


## Binding animation clarification, November4

User clarified that bouncing means growth/expansion like the fourth input box.
Source6ce3221 uses the same eight-step scale curve and original8002D68C renderer
for R1/L1 about fixed centers, keeping the words unchanged. Native renderer
119instructions are byte-exact to the original and reconciled in readable C;
annotations/context pack refreshed. Shared sprite construction preserves native
command/score/stock packets and leaves10272/10372reviewed bytes.47HUD tests pass.
Canonical candidate6d3f276b178f13e33c64d084f24c31fb7421b4df5fc1f9e503ee8391752cc31a
passes326port/12widescreen/3Options checks. Real attacks on both receiving sides
show normal Attack R1 and Parry R1/Dodge L1 expanding (R1 24x7->30x8,
L1 23x7->28x8), centerY142/105fixed, words7rows. A further attack verifies
knockdown/fade and7dark pieces. Card unchanged. Prior full campaign/ending
record remains bound to its old artifact; no false repeat claim. Latest scope
and limitations are in BINDING_SCALE_HANDOFF.md/FINAL.json.
