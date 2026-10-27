# Frida tester fixes, 2026-10-20

Work continues from `notes/FRIDA_PORT_RESEARCH.md` section 13. Code edits to
mapped components were made in `BAG2CE_Studio` and exported to
`patches/ghidra/edits.json`. Existing select-grid edits and analysis were retained.
New assets and allocations remain in the backend generators.

## Changes

- Intro camera: play the original BAG1 stage's 150-frame path with BAG1's
  decoder, calculate BAG2's look-at angles, and update the view matrix.
  The ordinary dance camera runs BAG1's director and 21 common paths. The gate
  uses XA frame clock `8008A354`; `8005F7C0` is a beat index, not a frame clock.
- Chart: preserve the first playable measure. The previous four-beat type-0
  insertion is removed; h3 is zero. The chart allocation remains 28 bytes.
- SFX: both Frida banks and her clip events use unique `1Cxx` IDs. The native
  resolver returns the first matching ID, so sharing Heat's `10xx` IDs made the
  result depend on bank load order. Native fixed Heat hit cues are remapped for
  a panned Frida side. Common sounds retain their normal IDs.
- Movement: retain Frida's spawn anchor across clip transitions, preserving
  local animation movement without accumulating end-to-start displacement.
  Native reactions, attacks, and stage-driven movement remain active.
- Wolf: compose the world-screen matrix with BAG2's actor stage matrix at
  `char+14C4`, as Heat's native effects do. On Shorty's stage the old code
  projected the wolf around x=-433, entirely off screen. The corrected draw
  projects it into view. The original ordering-table bias is retained.
- Debug Stage Select: native Practice character/command-mode/stage menu,
  followed by a normal CPU battle. The selected player is retained; the stage
  picker chooses its corresponding opponent. Frida's appended stage is ring
  index 13; the existing random entry remains index 12. Random chooses among
  thirteen stages, including Frida.
- The supplied stage screenshot is the Frida preview. The map's spare icon
  cell now contains her character-select brush icon, with a resident UV-table
  extension for route marker 19. Existing '?' cells are preserved.

The new stage UI package occupies archive row 43 at `800A8000`, above the
existing Select Extension and below the retail decompression buffer. The old
extra-animation reference to row 43 is redirected to its identical row 33.
Resident routing/SFX/movement code occupies the previously unreferenced library
range `8002D868..8002DB48`; readable source is
`ghidra/assembly/frida_runtime.s`. Asset code is `tools/build_stage_select.py`.

## Actual runtime evidence

All runs used cold boots of the candidate, the existing persistent CE card, and
native DuckStation MCP. No emulator state was loaded and no scores were written.
The input harness reads the displayed command and sends real arrows and final
buttons. Its logs identify masks, commands, scores, positions, and clips.

- `heat_vs_frida_full.json`: full song, Heat earned 28,441 points. The roof
  disappeared, the sky became gray, white rain streaks appeared, and higher
  hype added blowing leaves and darkened the scene. This run preceded the
  corrected camera gate and fixed anchor, so it proves the effects, not the
  final camera implementation.
- `frida_anchor_camera.json`: Frida earned 330 points on the first command
  group (beat-store event 4). Her anchor stayed at (-520,0,0) through successive
  successful moves until an opponent reaction changed it. Ordinary BAG1 camera
  paths ran. This run exposed the missing intro matrix update, corrected later.
- `frida_attack_probe_sounds.json`: unique Frida IDs observed from both panned
  sides, including `1C05`. An interrupted trace run is not a full-song pass.
- `shorty_actual_wolf_wolf_trace.json`: actual R1 attack against Shorty,
  stock consumed, wolf active, polygon constructed off screen. It also exposed
  that an earlier file called `shorty_wolf_probe` was actually Tsutomu's stage;
  that mislabeled run must not be cited as a Shorty test.
- `shorty_wolf_fixed.json`, `shorty_wolf_fixed_035.png`: cold boot with the
  transform fix; actual R1 attack visibly paints the wolf above Frida on
  Shorty's stage. Subsequent frames show travel/hit and consumed stock.
- `frida_stage_preview_fixed.png`: supplied image correctly shown in the
  Practice stage picker. `latest_nav.png`: custom brush on the loading map.

## Final candidate validation

- `final_intro_samples.json` / `final_intro_1.png` / `final_intro_3.png`:
  original fly-in advances through the roof/masks to the wide front shot.
- `random_stage_samples.json` / `random_frida_preview.png`: native RANDOM
  preview selected stage 13. No game-memory write forced that selection.
- `final_camera_effects.json`: all 264 normal-song beats played with controller
  inputs. Final scores 31,380 / 22,770; first command group earned 330 points.
  Camera, first notes, rain, gray sky, roof removal, and higher-level leaves
  observed in the final candidate. The run earned the normal Fever transition.
- `final_camera_effects_sounds.json`: Heat P1 emitted `1000`/`1001` while CPU
  Frida emitted `1C05` on the P2 pan. The namespace collision is absent in this
  matchup. Raw wolf fields in this Heat-P1 log refer to unrelated Heat data and
  must not be used as wolf evidence; use the dedicated Frida attack runs.
- `validation_summary.json` records the tested candidate receipt, input method,
  random samples, and sound/anchor assertions.

Published as `2026-10-20_frida-camera-practice-fixes`. The exact tested candidate
was copied to `BAG2_build/BAG2CE_USA.cue`; its BIN SHA-256 is
`2b84d8bafcc01d995242dbb94c17ce2066a1cb0789aa21af562ac075fa95fadd`.
The previous release was archived by the build wrapper. A cold boot of the
published path mounted the existing `BAG2CE.mcd`, with `BASLUS-01159` present.
The emulator identified it as CE Latest. See `published_validation.json` and
the publication portion of `validation_summary.json`.

No physical PlayStation hardware test has been performed. BAG2-specific
attack/Fever camera behavior remains native rather than pretending BAG1 had
those events. Debug uses normal 1P battle progression after the chosen fight;
the new flow changes the picker and the initial player/opponent/stage pairing.
