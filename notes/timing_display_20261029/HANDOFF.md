# Global timing feedback handoff, 2026-10-29

Historical implementation/test receipt. The JUST gradient and next-input
interruption correction is recorded in `../timing_display_20261030/HANDOFF.md`.

Implemented, built and tested through **ordinary one-player campaign play**.
The final test cold-boots the candidate, selects 1 PLAYER GAME, and checks native
game type 1 and debug request 0. It does not route through Practice or Debug.

Per the user's final clarification, Practice/FULL uses **the same revamped
coloured feedback as PARTIAL, plus the moving pink cursor**. There is one shared
renderer and one shared feedback state. The old white-only Practice renderer
is not the final implementation.

## Current candidate and defaults

- Disc: `BAG2_build/candidate/BAG2CE_USA.cue`.
- Tested BIN SHA256: `b2b167efcf838ed357c3f777ed853033849bb102b73f4d0f29cd9b327938619d`.
- Timing ELF SHA256: `44eff39d885b562ac11f04e868226bf884d2a1d9a2b009622d2c4af9257b93ad`.
- Normal gameplay: `CE_TimingMode=1`, PARTIAL, no pink cursor.
- Practice: `CE_PracticeTimingMode=2`, revamped feedback plus pink cursor.
- Both defaults restored after testing. Candidate left running in ordinary 1P.
- Persistent card remains `BAG2_build/memorycards/BAG2CE.mcd`, with
  `BASLUS-01159` mounted. No card reset/replacement and no save-state loading.
- The existing build workflow synchronized the candidate BIN/CUE to OneDrive.
  No publication was performed.

`single_player_final.json` records the mounted disc/card, defaults, native mode,
debug marker and source receipt. It verifies **5,918 live bytes** against the
candidate's post-relink Game Flow, excluding only the 40 state bytes and two
configuration bytes. The BIN digest also matches BUILD.json.

## Implementation

- `decomp/timing_display/timing_display.c`: the shared renderer, native-input
  observer, native-result observer, clock-based cleanup and centralized settings.
  It also compacts six existing HUD routines into their original mapped space.
- `tools/timing_display.py`: MIPS-I compiler, bounded section packing, guarded
  Studio import, source/import receipt checks and computed annotation map.
- `tools/ce_build.py`: refuses stale timing imports and records timing provenance
  in BUILD.json. The mandatory port gate is retained.
- `tools/test_timing_display.py`: deterministic retail/compiled MIPS comparisons
  and timing-state regressions using Unicorn.
- `decomp/timing_display/imported.json` and `annotations.json`: exact imported
  regions, source/compiler provenance and current Studio symbol addresses.
- `patches/ghidra/edits.json`: exported Studio bytes, preserving independent edits.
- `ghidra/scripts/BAG2CE_TimingDataLabels.java`: refreshes only compiler-owned
  data labels after packing; no byte or baseline changes.
- `docs/TIMING_DISPLAY.md`: native timing investigation, rendering/state design,
  allocation, settings, rebuild instructions and limitations.

Native `TimingGauge_BuildTimes`, `TimingGauge_ScaleToPixels` and
`TimingGauge_TimeToX` remain authoritative. The original beat table, XA clock,
148-entry per-player pad rings and per-command-mode masks determine position.
Final colours come from the native `result_kind` and `perfect` flags before
the next-command routine clears input time. There is no new timing evaluator.

The green region uses the native good window, which is wider than the perfect
window. Accepted non-JUST inputs remain yellow on either side of the perfect
point. Markers never snap to centre. A provisional red marker appears on the
press; the accepted colour follows when the game finalizes its judgement.

The rainbow consists of untextured primary/complementary coloured rectangles.
The native sine table drives a short vertical stretch. A six-tick gold/white
target ramp and three small deterministic sparks complete the effect. Effects
expire at 15 native clock ticks, approximately 250 ms. Two bounded marker slots
per player prevent accumulation and let new input appear immediately.

Code/data occupies 5,424 bytes plus five eight-byte entry trampolines inside
5,944 bytes of existing HUD instruction space. There is no overlay growth,
new texture, heap allocation or added RAM reservation. The original button
popup, command frame, rolling score and score-colour output have native MIPS
differential coverage. No new audio was added.

## Final ordinary single-player tests

Source: `single_player.py`, `single_player_results.json`,
`single_player_full_results.json`, `single_player.log`.

Native game type was **1** throughout; the debug request remained **0**.
The final acceptance run stayed in single-player. Practice was not substituted
for campaign testing; its FULL variant is covered by the shared-renderer and
game-type-3 MIPS tests.
Heat played the normal campaign against Sushi-Boy on the Sushi Planet stage.
Only genuine controller input was used for gameplay. Display configuration
bytes were changed temporarily for the FULL check and restored afterward.

| Actual native outcome | Observed feedback |
| --- | --- |
| Rejected early press | Red, X=158; no accepted award |
| Rejected late press | Red, X=195; no accepted award |
| Accepted early, non-JUST | Yellow, X=178; result=1, perfect=0 |
| Accepted late, non-JUST | Yellow, X=189; result=1, perfect=0 |
| JUST | Rainbow, X=182; result=1, perfect=1 |
| Consecutive JUST | Rainbow retriggered; native score advanced 990 to 1920 |
| Missed final input | No new award; previous marker already expired |
| Rapid repeated final inputs | Latest actual X=199, red; no false JUST |
| R1 attack | Immediate position and rainbow award; native result=2, perfect=1 |
| R2 dodge | Immediate position and rainbow award; native result=2, perfect=1 |
| FULL in the same 1P campaign | Revamped JUST feedback with pink cursor enabled |

Images include `single_player_early_input.png`,
`single_player_yellow_early_award.png`, `single_player_just_award.png`,
`single_player_full_just_with_pink_input.png` and `single_player_final.png`.
Screenshot score digits can lag the native score because the game's original
rolling counter is intentionally retained.

The test driver's offset labels are requested controller offsets, not timing
verdicts. The verdict is taken from the game's native flags. Its beat breakpoint
is four ticks ahead of the actual beat; the driver waits for native bar state
before scheduling inputs. Earlier calibration/Practice traces in this folder
are historical and are not the final ordinary-1P acceptance evidence.

## Additional verification

- **14 deterministic MIPS tests passed**, including hundreds of retail GPU
  packet/state comparisons. Log: `mips_tests.txt`.
- The FULL/PARTIAL test compares their packets and state directly: the only
  additional primitive is the native 2x3 pink cursor. Red, yellow and rainbow
  states are covered, including the native award path in game types 1 and 3.
- Native good/perfect precedence, exact boundary timestamps, port independence,
  attack/dodge masks, rapid interruption, cleanup and OFF are covered.
- Mandatory compatibility gate passed for **Frida, Hamm and Gas-O**; the current
  PORT_COMPATIBILITY.json records 92 static/integration checks. This is not a
  claim of complete runtime testing of those ports.
- Earlier builds were also exercised in ordinary campaign on Strike's and
  Kitty-N's stages, at different native beat-table spacings, and with two real
  emulated controllers in VS. Both sides earned JUST with distinct native
  offsets 0 and +1 and distinct X positions 182 and 184. Those traces are
  `heat_retrigger_results.json` and `dual_results.json`; their older BIN hashes
  are retained rather than relabelled as final-build evidence.

## Limits and deliberate choices

No original PlayStation hardware test or whole-roster/full-campaign sweep was
performed. CPU/GPU cost is bounded by construction, but hardware performance is
not established by emulator success. The PS1 viewport clips an extreme late
P2 marker naturally; its position is not artificially moved onto the bar.

The setting is centralized in named Studio bytes, not a new Options/save
infrastructure. Native judgement finalization causes a short delay between
initial press feedback and its final accepted colour. Optional afterimages,
JUST streak effects and new sounds were not added.

Rebuild/import instructions and exact hook/allocation explanations are in
`docs/TIMING_DISPLAY.md`. Existing Studio baselines, unrelated edits, extracted
inputs, original discs and the persistent card were preserved.
