# Smooth fixed-colour timing feedback, 2026-10-30

Implemented the user's layer, colour, radius and recovery changes. Full equations
and fixed-point details are in MATH.md; just_smooth_realtime.webp is an actual
single-player capture at real time, with a pause between loops.

## Final behavior

- Timing base, target, input line and particles draw behind their command panel
  in the existing back HUD slot 3, using reverse emission order. Native popups
  remain in front. No extra ordering-table entry is used.
- RGB palette values remain constant throughout each marker/particle lifetime.
  JUST colours use full 255 and light 127 channels; red/yellow also stay fixed.
  Disappearance reduces visible area instead of multiplying RGB toward black.
- JUST runs up to 48 native ticks, about 0.8 s. A damped sine height pulse settles
  over 24 ticks, then the line contracts over the remaining 24.
- Six particles use cubic smoothstep radius growth to 32 native X pixels over
  32 ticks. They turn 1/64 revolution per tick and continue rotating during the
  coverage fade. Vertical travel remains half-height for native pixel aspect.
- Endings are staggered at ticks 36,38,40,42,44,46. Rounded dots shrink through
  8,4,1,0 visible pixels with no dark RGB ramp or accumulated particle queue.
- Native game timing, input recognition, judgments, scoring, combos and CPU RNG
  remain unchanged. Command-entry directions still cannot move a timing cursor.
  New final inputs immediately interrupt the old cosmetic award as before.

## Actual verification

- **23 timing MIPS tests passed**, mips_tests.txt. They check constant GPU colour
  words throughout the full lifetime, gradual height/coverage changes, smoothstep
  radius bounds, staggered particle endings, native routing and both CPU records.
- Every test call now guards the word after the native four-entry HUD ordering
  table. A dedicated test follows native OT playback and asserts that timing
  primitives draw before their command panel on both sides.
- The first runtime attempt used an invalid fifth HUD entry and stalled before
  commands began (runtime_campaign.log, timeout.png). Native Frame_Begin clears
  only four top entries. That attempt was rejected. The final implementation uses
  slot 3's existing list order; this is covered by the new bounds/order tests.
- Final mandatory compatibility gate: **93 checks passed**, Frida/Hamm/Gas-O,
  build_final.log. No gate, baseline, layout bound or invariant was relaxed.
- Cold-boot ordinary 1 PLAYER GAME: native type 1, debug request 0. Verified JUST
  with next-command arrows, held final button, consecutive JUST, yellow, early,
  FULL-with-pink, plus natural CPU yellow and JUST. Each input capture now spans
  64 native frames, covering the complete 48-tick effect and its recovery.
- Final campaign evidence: runtime_campaign_final.log, filtered_results.json,
  filtered_*_trace.json / frame PNGs, cpu_results.json and filtered_final.json.
- Second cold boot: title idled into a real demonstration, native type 0/state 11.
  Both CPU sides displayed yellow and JUST. runtime_demo_final.log, results.json,
  demo screenshots and final.json record the actual events and byte verification.
- Both final runs verified 5,926 live timing bytes against
  post-relink candidate data, excluding only mutable cosmetic state/config.
- Final BIN SHA256: 560ddf115e31f0782adedc8b777aec8248368ea7281c49eca8567846627660d8
- Final timing ELF SHA256: d96b20e00ff08f8886a92d83e337a049ebc47043f6fc395bf50c0aa86e36e424

## Preserved resources and limitations

- Code/data: 5,900 bytes plus 40 trampoline bytes in the existing 5,944-byte HUD
  allocation. The packed Gouraud writer is packet-equivalent; CPU routing records
  the native side with a two-pointer comparison and still calls the original CPU
  function with unchanged arguments. Both are covered by MIPS tests.
- State remains 40 writable bytes plus two config bytes. The hue table is 28
  read-only bytes, including the repeated first hue for contiguous interpolation.
  No overlay growth, new archive entry, texture, heap or particle storage.
- Peak packet allowance remains 464 bytes/player in PARTIAL, plus 16 for FULL's
  pink cursor. Packet count falls as dots contract and disappear.
- Imported/exported in existing Studio Game Flow with independent edits intact;
  compiler annotations and data labels refreshed and saved.
- Normal PARTIAL and Practice FULL defaults restored. Existing persistent
  BAG2_build/memorycards/BAG2CE.mcd remained mounted, never reset or replaced.
- Candidate remains BAG2_build/candidate/BAG2CE_USA.cue, running at speed 1.
  Wrapper verified the local OneDrive BIN/CUE copy. No publication performed.
- Pixel-size changes are necessarily discrete. This is coverage contraction,
  not arbitrary per-pixel alpha. Native overlying panels can occlude/tint pixels.
  Original PS1 hardware performance and full roster/campaign sweeps are untested.

The preview uses filtered_just_again_frame00..63.png, cropped/enlarged with nearest
neighbour sampling. It uses 17 ms per captured native frame (approximately real
NTSC time) and a 650 ms loop pause, without generated or mocked game visuals.
