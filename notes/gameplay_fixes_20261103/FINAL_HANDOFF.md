# Gameplay candidate validation, 2026-11-04

This is the prior full validation record. The latest binding-animation correction
and current candidate are documented in BINDING_SCALE_HANDOFF.md. FINAL.json
now identifies that newer scoped validation; FINAL_RUNTIME.json retains the
actual earlier campaign/ending artifact and was not relabelled.

The latest playable candidate is built and native-tested at
`C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `25190b10445871bbe55e2d064036c4c80918c3d6ad5e46896323ddcdbaf6a7bd`.
This is a validated candidate with open reproduction reports, not a claim that
all thirteen original reports have been conclusively fixed. No publish or push.

Source is secured on `codex/integrate-gameplay-fixes-20261103`, in
`C:/Bust a Groove 2 CE/.git/bag2ce-integration/gameplay-fixes-20261103`.
The pinned task commit is `8b0c65b`; reviewed source merge `507a1c5`, build-source
commit `35110fc`. Completed capacity and Gas-O-art handoffs are included.
The primary checkout remains at `d0801c0` with independent dirty work preserved.
It was not reset, stashed, switched or forced forward. Updating its source is
deferred until that independent work is available for integration. The user's
normal candidate path already contains this combined playable image.

## Current behavior

- Native and CE bar flash/bounce are suppressed during unavailable commands,
  finishers and recovery. Combo/freeze is restored to its exact retail position.
- Blue **Attack R1** is below the fourth timing indicator; red **Dodge L1** is
  above the fourth input. Words sit left of one preferred binding, using native
  seven-row name lettering. Only the binding bounces on the fourth beat.
- Incoming-response beats three/four show Dodge and change Attack to Parry.
  Attack/Parry requires stock and usable commands, fades when unavailable, and
  is absent by two beats before solo and throughout solo. Explicit remaps remain
  truthful. Both L1 and R2 remain effective default Dodge bindings.
- Kitty's port-stage claw parks at the native special-stage height of 7000 after
  crossing the original ascent threshold. Settled Pinky holds are offscreen;
  release timing and floor anchors are preserved. Both sides/costumes and all six
  ported stages have native coverage across the recorded cases.
- Ordinary loading-map port icons lose their outer dark corner/shadow while
  native records, connector layout and other pixels remain. This does not edit
  the VS logo or Stage Select photograph.
- Shared model-reference heights scale with enlarged port-stage dancers, improving
  camera framing. End-song cameras retain their final pose until result events.
  Port-song levels and Hamm's limited authored audio are included.
- Fever code has a dedicated reservation outside the native save backup. Native
  ending origins use the original clamp, widescreen packets remain in the finished
  frame half, and the CE CONTINUE display record is word-aligned.

## Validation

The final wrapper passed **326 port, 12 widescreen and 3 Options checks**. The
unchanged product input hashes also retain the passing **46 HUD/timing and
24 controller-remapping checks**. `FINAL_BUILD.json` records the final artifact.

Native MCP was explicitly targeted at primary DuckStation **2346/PID7476**.
No old emulator save states were used.

- Ordinary Kitty campaign with the original saved rival pool visited eight match
  nodes, completed native autosave/Fever, ran ending timer 0..19008 and returned to
  state 30. The save backup contains its signature while the reserved Fever stub
  still exactly matches the disc. Native win clips 94/95/96 reach final frames
  143/179/124 respectively. The ending sets and retains origin Z-4550 when scripted.
- Real VS Mix ran 1200 distinct clocks, two attacks/240 attack samples, and no P2
  red input markers from direction presses. Earlier phase sweeps remain separate
  non-reproduction evidence; native per-mode input masks are preserved.
- Both finishers produced seven dark native bar pieces. A real Pinky attack
  verified Parry/Dodge at the fourth beat, seven dark pieces during Kitty's
  knockdown, and the blue hint fully fading away. Solo alpha reaches 0 at 3411,
  before the two-beat boundary 3416 and solo 3476.
- Ordinary loss/CONTINUE completed 718 stepped frames to title-transition state6
  without the retired unaligned-display exception. The loading-map fixture restores
  its temporary RAM preferences immediately after scene loading.
- Twelve Gas-O portrait checks compare native VRAM pixels/CLUTs with the supplied
  art on both sides, through variant changes and cursor moves.
- Additional Pinky maximum-hype footage starts at 15,030 points/hype 2, includes a real
  Pinky attack, 1073 native stepped samples and ten inspected captures. No other
  effects read the new HUD texels. A settled high-hype Kitty claw hold also hides
  Pinky at 7000. This did not reproduce the reported left-edge particles.

After runtime testing a fresh serialized canonical Studio export still matches
all 23 changed components, SHA256
`fe3b7570ed8048c229b2193b74273a2d3614e00abe8ad64a1ef7666e887c9851`.
C sync required zero byte changes. Existing analysis and byte edits were retained.

The final disc differs from the earlier isolated image only in the existing
canonical Frida name-label override. Executable code, all other archive leaves,
generated audio, product C inputs, timing ELF and HUD lettering match. The existing
override was preserved. The successful build hash-verified the local OneDrive ROM
copy; cloud upload was not independently verified.

## Save and QA corrections

The old fixed-node pool-restoration harness was unsafe on a branching route that
never visited node 7. Its accidental rival preferences were restored through native
Options SAVE DATA and verified by cold reload to the exact previous card hash.
That story fixture is retired; the successful final campaign uses saved rivals.

The ordinary campaign legitimately set the native clear flag at save+0x42.
Read-only in-memory reversal of that flag and its two XOR checksums reconstructs
the entire old card hash exactly. The actual card retains the new progress and
all original preferences. Current card SHA256:
`e7afcd28b526334cb4935ca3e98a75a1ad6c66f4276923b58be1b0189137761c`.
The card was never reset or replaced. All subsequent probes leave it unchanged.

The HUD capture checker initially applied widescreen coordinates to unconverted
queued sprites and missed two pieces. It now distinguishes native sprites from
converted quads; the repeated native checks capture all seven dark pieces. A
phase 5-only animation analysis also missed clip 96's last frame, which is held in
phase 6/7. The complete trace confirms frame 124/125. These were QA errors, not new
game regressions, and did not require product code changes.

## Open reports and limits

- Pinky's left-edge black particles remain unreproduced in inspected normal,
  high-hype and attack captures. No speculative texture/mask patch was made.
- Kitty's reported early win-animation stop remains unreproduced. Camera-height
  references were corrected and observed clips complete; not every Pinky-stage
  victory/camera combination has been inspected.
- Intermittent P2 Mix directional red marks remain unreproduced. Native masks
  were retained rather than replaced without a demonstrated cause.
- Hamm's reproduced end-camera reset is fixed. Broader reported camera jitter
  remains unconfirmed in the inspected full-song run.

Hardware, every roster/costume cross-product and every camera seed are untested.
DuckStation is left on the candidate, paused in Kitty versus Pinky on Pinky's
stage, both controller sides human (`ffff` DEBUG overrides). `FINAL_EMULATOR.json`
identifies the actual mounted path and state. `HANDOFF.md`, `PORT_HANDOFF.md`,
`PROGRESS.md` and the scoped JSON/capture records contain detailed provenance.
