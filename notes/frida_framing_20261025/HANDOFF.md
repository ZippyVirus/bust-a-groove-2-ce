# Frida upper-body select art, 2026-10-25

User reports the previous Frida art was too low and too small, supplies a new
full image, and asks to favor its upper half when cropping. The exact supplied
2087x3637 RGBA PNG is now tools/assets/frida/select_art.png; previous_source.png
preserves the former input for reference.

The existing converter now has an explicit upper_body policy for Frida:
crop transparent outer padding, enlarge to at least 1.5 panel widths, center
horizontally, keep the top and clip below the 152x240 viewport. Compensate X by
8/5 for the game's 512x240 displayed at 4:3, so the imported square-pixel art
keeps its screen proportions. This frames her head and torso instead of fitting
the full figure at the bottom. All cutoffs favor the upper body.

The generic converter's default contain/bottom policy remains unchanged for
Burger Dog. Frida explicitly chooses FRIDA_FRAMING; the candidate asset check
now compares her generated art using that policy. TIM dimensions, headers,
upload coordinates and reserved transparent index remain unchanged. Existing
Studio code/analysis/edits are preserved through the established guarded
generated-payload reconciliation. No program was rebased or reimported.

Built in the existing candidate with python tools/ce_build.py build --experiment
frida. Mandatory compatibility gate: 24 passing checks. Converter tests: four
passing checks, including top-over-bottom crop preference, displayed marker
proportions, unchanged contain behavior and TIM/alpha invariants.

The first preview/build used the new crop without display-pixel compensation.
In-game inspection exposed an elongated face, so the final candidate adds 8/5
X compensation. Screenshots from the first pass are overwritten by final tests;
preview.png is that first raw preview, while pixel_aspect_preview.png is the
final raw texture preview. Inspect in-game screenshots for final proportions.

No additional disc output folder, publication or memory-card replacement.
Runtime checks and limitations are recorded below after final inspection.

Final candidate inspection:

- Compared Frida, Heat and Comet select portraits after a cold boot. Final
  frida_select.png shows a full-sized head and torso near the top, with lower
  body clipped. Burger Dog's select framing and enlarged name remain intact.
- Ordinary title-menu ONE PLAYER with Frida: route-map loading and gameplay
  reached, packed 40/07, native CPU stage callback 801E51CC, track 7.
- DEBUG > STAGE SELECT with Frida alternate costume, ring slot 13: gameplay
  reached with packed 60/40, Frida callback 801DB214 and track 29.
- No animation/model code changed. Full-match result, attack and movement-anchor
  tests were not repeated for this portrait-only asset change.
- Conditional VS loading: forced RAM game type 2 at the existing debug scene
  wrapper entry because only one controller is configured. FRIDA / VS / STRIKE /
  NOW LOADING displayed without portrait panels or campaign map, then reached
  post-loading. This verifies the presentation branch, not two-controller VS
  gameplay. Final cold boot clears the temporary RAM setup and leaves candidate
  on Frida's updated select portrait.
