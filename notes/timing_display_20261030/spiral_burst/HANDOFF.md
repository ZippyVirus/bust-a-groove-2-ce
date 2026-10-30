# Bright rainbow and six-particle spiral burst, 2026-10-30

Implemented the user's concept refinement in the existing Studio timing HUD.
The effect is an outward spiral burst: six rounded particles begin at the same
centre, rotate and move outward together. The actual timing marker's X stays
at the native input position.

## Visual implementation

- Six opaque native Gouraud quads now cover red/yellow/green/cyan/blue/magenta,
  instead of three primary-to-primary blends. The full sequence stays bright:
  each colour has a half-intensity white floor (127 at the impact peak), and
  full brightness is held through native age 5 before the short fade.
- The gradient stretches from six to twelve native pixels using the existing
  native sine envelope. Target flash and original native button popup remain.
- Six particles use the same bright six-hue palette. Each is two native tiles
  forming a 4x3 rounded pixel dot. Both pieces draw in front OT slot 0, alongside
  the gradient, so the native button glow cannot cover them.
- Each starts at the line centre. Phase offsets are approximately 60 degrees;
  angle advances 1/16 turn per native age tick and radius equals age, 0..14.
  Vertical displacement is halved for the game's non-square native pixels.
- Positions come directly from age and the existing sine table. There are no
  particle objects, velocities, heap allocations, queues, textures, or palette
  mutations. Six particles always retrigger from the centre and expire at age 15.
- Ordinary red/yellow feedback and native game judgments remain unchanged.
  Normal/Mix command-entry arrows still cannot create red timing cursors or
  cancel JUST. Final-input interruptions still cancel the previous award.

## Verification and provenance

- **21 timing MIPS tests passed**: mips_tests.txt. The new particle regression
  inspects native GPU packets for exactly six rounded dot pairs, centre emission,
  rotation, radius bounds, bright colour, front layering and expiry across ages.
  Existing native score/button/frame comparisons, input filtering, both CPU
  records, demo type 0, OFF/PARTIAL/FULL and cleanup tests still pass.
- Mandatory compatibility gate: **93 checks passed**, Frida/Hamm/Gas-O,
  build_final.log. No capacity, baseline, invariant or port check was weakened.
- Cold-boot ordinary single-player campaign: native type 1, debug request 0.
  Verified JUST, consecutive JUST, held final input, next-command arrows during
  JUST, yellow, early, and FULL with pink; native CPU yellow and JUST also checked.
  runtime_campaign_final.log and filtered_* traces/PNGs record actual results.
- A second cold boot idled at the title until a real attract demonstration.
  Native type 0/state 11, both dancers CPU. Yellow and rainbow JUST observed on
  both sides; captured demo_p1_kind2/3.png and demo_p2_kind2/3.png and inspected
  both JUST screenshots. runtime_demo_final.log and results.json record events.
- Both runtime passes verified 5,926 live bytes against
  the post-relink candidate, excluding only mutable cosmetic state/config.
- Final BIN SHA256: a0c6669de42a1c7018bac46c3ce4e1cdcd0b26ba81a360564b9ece132448d2e1
- Final timing ELF SHA256: 97cca3a765bd54b1f72ad68c7bc5228bec7943efbfe6d01ee14d5b4d15fb4369
- Initial visual iteration was reviewed and its brightness floor raised from
  one quarter to one half. build.log and runtime_campaign_initial.log describe
  that intermediate iteration, not the final accepted disc. build_final.log,
  runtime_campaign_final.log, runtime_demo_final.log, filtered_final.json and
  final.json are the final receipts.

## Resource bounds and workspace

- 5,888 bytes code/data plus five eight-byte entry trampolines occupy 5,928 of
  the existing 5,944 mapped HUD bytes. Overlay size did not grow.
- Per-player feedback remains one 20-byte record. Total writable allocation
  remains 40 bytes plus two configuration bytes; the new read-only hue table is
  24 bytes within the same mapped HUD allocation.
- Peak PARTIAL allowance is 464 GPU packet bytes per visible player: six quads,
  twelve dot tiles, native target/base and a concurrent provisional red input.
  FULL adds a 16-byte pink cursor. The count is bounded per frame and event.
- Guard-imported into the existing Studio Game Flow; preserved independent
  edits and baselines. Compiler function/data annotations refreshed and saved.
- Persistent BAG2_build/memorycards/BAG2CE.mcd remained mounted, never reset or
  replaced. Normal mode 1 / Practice mode 2 restored after cosmetic mode tests.
- Latest playable candidate remains BAG2_build/candidate/BAG2CE_USA.cue,
  left running at speed 1. Wrapper synchronized and verified the local OneDrive
  BIN/CUE copy. No publication was performed.

## Preview

just_spiral_gameplay.webp is a cropped actual single-player frame sequence
(filtered_just_again_frame00..21.png), enlarged with nearest-neighbour sampling.
It plays at half speed (34 ms per captured native frame) with a pause at the
end of each loop. No generated/mock game visuals are used. just_detail_*.png
are enlarged native diagnostic crops. Screenshots have presentation latency
relative to sampled emulated memory, so the full sequences are retained.

Limitations: original PS1 hardware performance and a full roster/campaign/demo
pairing sweep remain untested. This change was validated in DuckStation.
