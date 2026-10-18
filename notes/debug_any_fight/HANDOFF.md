# DEBUG Stage Select: roster opponent picker

2026-10-17, USA CE with the Frida experiment.

## Final requested behavior

Options > DEBUG > STAGE SELECT opens the normal character-select screen
immediately. Choose the CPU opponent there, including original secret characters,
Robo-Z, Pander, and Frida. The human is always P1 Heat in his main costume.
Confirm the normal command difficulty to start. There is no intervening opponent
list in Options. Triangle backs out through normal character-select behavior.

The earlier Any Character Options picker was a provisional implementation and
was replaced after the user's clarification. Its unprefixed screenshots/JSON
in this local research folder are historical, not validation of the final flow.
Final-flow evidence uses `final_*` filenames.

## Implementation

- `tools/build_debug_menu.py` sets one-shot mode 2 at `0x8002ED48`, initializes
  normal single-player progression 0, and opens character select.
- `tools/build_debug_stage_select.py` generates
  `patches/debug_stage_select/debug_stage_select.patch`. `tools/ce_build.py`
  applies that directory after all experiment patches.
- State 14's existing ending-viewer dispatcher at `0x8004F7B0` is wrapped by a
  108-byte helper at `0x80018920..0x8001898B`. The containing retail function
  `0x800187B0..0x80018997` is proved unreferenced by the existing static checker.
  The helper follows both Frida CPU and stage helpers. Every generated
  experimental EXE patch is also checked for overlap before generation.
- Only mode 2 changes behavior. Mode 0 (normal play) and mode 1 (ending viewer)
  pass through the existing viewer dispatcher. Title state 7 already clears the
  one-shot byte, including cancellation before starting a match.
- After character-select stores the selected character/costume, mode 2 copies
  that character to node 0 of all four live route tables. Frida's selected
  Heat/costume-2 representation becomes route marker 19, which the existing
  Frida CPU helpers resolve correctly. Human id, costume and side become 0.
  Normal game-flow initialization and CPU setup then continue.
- Normal campaign reset restores its selected route before use, so the chosen
  opponent is not saved as a persistent campaign modification. No memory card
  file is written or replaced by this feature.

## Integration and build

The other chat, "Update character select portraits", was notified at the user's
request and reported leaving the disc build untouched. Its portrait/typeface checkpoint
is commit `3f8197b`, followed by the typeface Frida label in `701483f`.
Both chats share this checkout; no divergent branch merge is
needed. The combined build includes its Comet art under Frida's unchanged asset
filename, the three blank last-row tiles, and these debug changes.

Build with `python tools/ce_build.py build --experiment frida`. Reuse the existing
`BAG2_build/candidate/BAG2CE_USA.cue`. Experimental candidates cannot be published
under the current workflow. The published image is unchanged.

## Actual validation of the final implementation

- Cold-booted the combined candidate through native DuckStation MCP, using the
  existing persistent CE memory card and no old emulator states or RAM writes.
- DEBUG > STAGE SELECT entered the roster directly with mode byte 2. Comet's
  replacement art for Frida and the three blank tiles remained present.
- Selected Frida through the normal roster and command confirmation. Actual
  match: Heat versus Frida on Frida's imported stage. Human/CPU character words
  were 0/0, costumes 0/2, packed selections `00 40`, and mode cleared to 0.
  Evidence: `final_choose_frida.png`, `final_heat_vs_frida.png`,
  `final_frida_setup.json`.
- Selected Comet: actual character words 0/2, packed selections `00 02`, mode 0.
  Evidence: `final_match_validation.json`, `final_match_comet.png`.
- Selected Sushi-Boy (secret id 13): actual character words 0/13, packed selections
  `00 0D`, mode 0. Match showed his model and stage with Heat as P1.
  Evidence: `final_sushiboy_setup.json`, `final_heat_vs_sushiboy.png`.
- Selected Robo-Z and Pander on the roster: actual character words 0/11 and 0/6,
  packed selections `00 0B` and `00 06`, respectively. Both loaded their stages
  and showed Heat as P1. Evidence: `final_match_validation.json`,
  `final_match_robo-z.png`, `final_match_pander.png`.
- Entered Stage Select, then cancelled from the roster: mode changed from 2 to 0
  and game state returned to title state 7. Evidence: `final_cancel_validation.json`.
- ENDING VIEWER regression: chose Comet, reached ending state 27 with P1 character
  id 2 and mode 0. The new wrapper did not turn the ending into a Heat fight.
  Evidence: `final_viewer_regression.json`.
- `python -m unittest discover -s tools -p test_debug_stage_select.py` passed.
  The tests execute the generated MIPS instructions with branch/load delays:
  normal/viewer modes leave memory unchanged; all 18 ids in both ordinary
  costumes and Frida's costume-2 representation keep the human Heat and write
  only the intended route entries and one-shot setup fields.
- The controller-driven checker retries confirmation when an input tap is missed;
  a prior run stopped on the DEBUG root without launching. That was not reported
  as a passing match.
- Final combined rebuild after the other chat's `701483f` label update was
  cold-booted again. Frida's generated typeface label, Comet placeholder portrait,
  and blank tiles were visible on the opponent roster; choosing Frida again
  loaded Heat versus Frida with packed selections `00 40`. Final receipt,
  mounted path, valid persistent card and empty taint list are recorded in
  `combined_build_validation.json`. Images: `combined_frida_label.png` and
  `combined_heat_vs_frida.png`. Disc bytes were checked against that receipt.

These are match-loading and UI smoke tests, not completed-match, full-campaign,
hardware, or fresh-memory-card tests. The completed persistent save provides the
original secret-character unlocks. The final change does not override save unlocks.

## Confirmation sound and transition follow-up

The user's follow-up requested the same confirmation sound and transition as
other Options choices. Stage Select now calls the native fade starter
`0x8009636C` and resident sound player `0x8002D230` with sound `0x201`. It keeps
drawing the Options page and blocks input while the native fade advances, then
waits for `0x8009638C` to report completion before doing cleanup and opening the
roster. Pending Stage Select uses private byte 3 value 2; popup choices use 0/1.

The native main-list completion call at `0x80093364` is wrapped to return false
only during that pending Stage Select exit. This prevents the original main
list from also entering Sound Option as the shared fade completes. In all other
cases it tail-calls the original completion routine.

Rebuilt the same Frida candidate and cold-booted it. Actual execution-breakpoint
checks verified the native fade entry and sound `0x201` with return addresses
inside Stage Select. Native fade alpha advanced 185,190,...,220 on consecutive
frames, reached 255, and only then entered the character-select path. The native
option page stayed 0 during the exit. Evidence: `stage_transition_validation.json`
and `validate_stage_transition.py`; no RAM writes or old emulator states were used.
The sound identity/call was verified in the debugger, not compared by ear.

Regression: original Sound Option still transitions to native page 1 and returns
to page 0; Stage Select subsequently reopens the roster with mode 2.
Evidence: `stage_transition_regression.json`. The instruction-level opponent
tests still pass. All temporary execute breakpoints were removed. Current disc
receipt, mounted candidate path, and persistent-card details are in
`stage_transition_build.json`. This is the latest candidate, superseding the
earlier receipt in `combined_build_validation.json`; it remains unpublished.
