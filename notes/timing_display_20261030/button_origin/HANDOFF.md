# Native button-origin spiral burst, 2026-10-30

Moved particle emission from the timing line to the original JUST button popup.
The particle motion, colour, radius, geometric fade and layering from the user's
accepted smoother revision are unchanged. The timing marker keeps its actual
input-derived X and its existing bounce/contraction.

## Origin and synchronization

- Both native popup and burst use ButtonPopup_X[side] (214/470 in the current
  table) and the shared JUST_BUTTON_Y=121 constant. No duplicated guessed X.
- The same final native JUST result starts the award and the native button's
  original growth animation. The existing popup growth is preserved exactly;
  no new button-scale, timing judgment or scoring model was introduced.
- Particle positions are the original smoothstep spiral offsets plus that button
  anchor. Their native back-HUD ordering remains behind the command panel and
  native popup, so they emerge from behind the growing button.
- Render routing remains the existing visible command-row feedback routing;
  this revision changes the emission anchor, not native row visibility rules.
- Full equations, including the original button-scale expression, are in MATH.md.

## Fitting the mapped HUD space

The reviewed native draw-mode reset at 80098610..800986A7 is now compact C,
retaining its original entry with a trampoline. Its emitted packet, ordering
link and primitive pointer match retail in a differential MIPS test, including
nonzero prior ordering links. The old bytes were checked against the preserved
Studio baseline before adding this allocation; independent edits were not lost.
The overlay size, archive, VRAM layout and particle state allocation did not grow.

Code/data: 6,020 bytes plus six eight-byte entry trampolines, 6,068 total in the
six original HUD ranges totaling 6,096 bytes. Writable feedback still uses
40 bytes plus two configuration bytes; the existing hue table remains 28 bytes.
Peak feedback packets remain 464 bytes/player in PARTIAL, plus 16 for FULL.

## Actual acceptance evidence

- **25 timing MIPS tests passed**, mips_tests.txt. New native-popup birth test
  verifies both sides: the real button popup activates on the JUST judgment,
  the burst age is zero, and all six dot pairs are at the native button anchor.
  It deliberately uses a different input-derived marker X (179), proving the
  timing line is not snapped to the button. Existing native popup-growth packet
  and state comparisons still match retail for all tested icons and both sides.
- The mandatory compatibility gate passed **93 checks**, Frida/Hamm/Gas-O,
  build.log. No gate, invariant, baseline or allocation bound was relaxed.
- Cold-boot ordinary single-player campaign, native type 1/debug request 0:
  JUST with next-command arrows, held final button, consecutive JUST, yellow,
  early, FULL-with-pink, and natural CPU yellow/Just results. Complete 64-frame
  captures cover the growth, button-centred spiral, shrinking dots and recovery.
- Second cold boot waited for the real title idle demo: native type 0/state 11.
  Both CPU sides displayed yellow and JUST feedback. No gameplay/mode/RNG/score
  writes and no save states in either acceptance route. Only the cosmetic display
  configuration was temporarily changed for FULL, then defaults restored.
- Both passes verified 6,078 live timing bytes against
  the post-relink candidate, excluding only the mutable cosmetic state/config.
- BIN SHA256: 1f6ee83b4cdb8a707f3239e357909fe17d394c01dd6492f23925950ee60ebe6b
- Timing ELF SHA256: 269c6ff2a8c78fc4bb5f6d886d43e2a24754895f67c3c0a5dffd68d215fd7dc1

Evidence: runtime_campaign.log, runtime_demo.log, filtered_*_trace.json / PNGs,
cpu_results.json, results.json, filtered_final.json and final.json.

button_spiral_realtime.webp is an actual single-player sequence, cropped and
enlarged with nearest-neighbour sampling. Playback uses 17 ms per captured native
frame (approximately real NTSC time), with a pause at the loop end. It is not a
mockup or generated depiction. The background can include native stage effects.

Imported/exported in the existing Studio Game Flow, compiler annotations/data
labels refreshed and saved, independent edits preserved. Persistent
BAG2_build/memorycards/BAG2CE.mcd remained mounted and was never reset/replaced.
Normal PARTIAL and Practice FULL defaults restored. The candidate remains at
BAG2_build/candidate/BAG2CE_USA.cue, running at speed 1. Wrapper copied and
SHA256-verified the local OneDrive BIN/CUE. No publication performed.

Limitations: original PS1 hardware, all stage/roster pairings and Dance View
playback were not tested. Native pixel-size changes remain discrete.
