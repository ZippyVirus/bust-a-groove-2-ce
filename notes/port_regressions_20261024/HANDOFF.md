# Port presentation and completion fixes, 2026-10-24

## Campaign-map follow-up (latest candidate, supersedes receipt below)

User screenshot exposed a regression missed by the previous Debug-only loading
checks. Scene_LoadStep used the old relocated table at 8002DA34. Its first
fourteen records were valid icon rectangles, but indices 14..18 consumed the
following executable instructions instead of the five route connectors. This
affects ordinary ONE PLAYER for any character; it is independent of which
portrait branch is selected. The native table at 800569FC already contains all
nineteen records, including Frida's spare-cell rectangle. Guarded Studio edit
80034704/08 restores the native table pointer without touching adjacent code.
Script and exact old/new bytes: `fix_campaign_map.py`, `campaign_map_plan.json`.
Ghidra instruction comment records the cause and test, and Main was saved.

Built through BAG2CE_BuildCandidate job `cd6c3504-df8e-443a-a1f8-e6f3d01231ad`.
Latest BIN SHA256:
`7e00ec5d35810736ac4d9580eb2f4c49daa7a56a31dd5ffd7a105343aab48d1d`.
`campaign_regression_tests.log`: 75 tests passed, including a new regression
resolving the actual Scene_LoadStep pointer and verifying all nineteen records.
Root AGENTS.md and CLAUDE.md now both require the shared PORTING_BAG1 guide,
shared helpers, preservation of subsequent fixes, shared documentation updates,
and ordinary one-player loading checks distinct from Debug/VS checks.

Actual cold boots use the normal title-menu ONE PLAYER flow for Heat, Frida
and Hamm, ordinary pad selection and no memory writes/save states. Evidence:
`campaign_*_map.png`, `campaign_*_gameplay.png`, `campaign_*_watch.json` and
`campaign_loading_tools.json`. This is loading/transition validation, not a
new full-campaign or complete-match test. The prior full-match evidence below
belongs to the preceding candidate, whose only subsequent disc change is the
two-instruction map pointer restoration. Persistent card and original inputs
are preserved; published snapshot is unchanged.

All three checks completed: each map was visually inspected without corrupt
streaks, and each reached gameplay with actual game type 1. Final receipt,
exported-edit digest and C synchronization checks passed. DuckStation remains
on the latest candidate at 1x with released buttons, no active cheats/patches,
and the valid persistent card. See `campaign_final_validation.json`.

---

Latest playable output: `BAG2_build/candidate/BAG2CE_USA.cue`.
Built through Studio's BAG2CE_BuildCandidate action and required ce_build wrapper.
Final build job: `09628590-fa16-44ee-84b5-2c1f6e6751de`.
BIN SHA256: `f6589a98559a67c5c69c7d4fbe49ada3d5ad8c1c5682f97cbdc0a7552839976d`.
The published snapshot was not replaced. The persistent CE memory card was retained.

## Changes and causes

- Hamm's supplied name TIM remains the source, including its H. Character Select
  NameLabel_Draw scales only Hamm to 3/5 and centers the scaled height. Frida's
  custom select art is retained. See `hamm_name_final.png`, `frida_art_final.png`.
- All four added Options headings now use the retail heading CLUT colors,
  neutral RGB modulation, x=48, y=27, height=25 and proportional widths. The
  earlier darkening changed modulation without matching the retail palette or
  geometry. Supplied glyph pixels remain intact. See `options_reference_final.png`,
  `tweaks_final.png`, `soundtrack_final.png`, `rivals_final.png`, `debug_final.png`.
- Frida's actor framing and pre-roll Ready/Go helpers are shared in
  `decomp/frida_stage/readable/bag1_presentation.h`. Hamm now calls the same
  compiled helpers before its relocated camera routine. Actor defaults become
  scale 132 and anchors -784/+784, without accumulating scale or breaking attacks.
- Hamm's BAG1 bank zero contains announcer voices, not effects. The BAG2 loader
  assumes bank zero is effects and opens later banks as announcers. The shared
  builder now identifies effects by their IDs and uses a native Heat effects
  placeholder when absent, followed by all native Heat announcers. Hamm's
  complete output SEDT matches native Heat byte for byte.
- Hamm's old 113-second XA table cutoff occurred at frame 6780, before its last
  chart frame 6786. The native XA stop behavior was checked in Ghidra. Its duration
  is now 117 seconds, derived from the complete JP track, allowing chart completion
  and the native result state to run.
- Both ports previously populated native result-camera slots with a 240-frame
  BAG1 dance clip. The native result player advances those paths at quarter speed.
  The shared camera builder now retains BAG1 dance slots 0..21 and native event/
  result slots 22..27, whose result paths have 60 frames. This removes the long
  result-camera gate. Normal actor/audio waits and loss Continue countdown remain.
- For VS presentation with either Frida or Hamm, a conditional Main Executable
  helper selects the native names/VS/NOW LOADING route and skips side portraits.
  It does not change the actual game type. Native pairs retain portrait layouts.
  `frida_mixed_win_loading_7.png` covers a missing portrait on P2; the native pair
  reference is `native_vs_portraits_final.png`.

Mapped edits were made with guarded Ghidra patches, saved and exported while
preserving existing edits and analysis. Main camera routines were named and
documented in Studio and the original-code annotations. CE-only helper metadata
is kept separately in `ce_annotations.json`, since original context packs read
the retail executable. Shared tooling and mandatory future-port checks are in
`docs/PORTING_BAG1.md`. Original discs, extracted files and frozen baselines were
not edited.

## Actual validation

`tests.log`: 74 tests passed. Includes Hamm assets, announcer bank identity,
cutoff beyond the final chart frame, both ports' native result slots, shared
compiled presentation bytes, Options retail colors and unchanged glyph pixels,
Frida art, Ghidra export/build guards, C synchronization and Options tooling.
Deliberate linker-error fixtures in the log are expected negative tests.

Final candidate was cold-booted through native DuckStation MCP. No save states,
RAM writes or score writes were used. Input drivers use ordinary pad buttons
and native execution breakpoints. Intro checks run at 1x; complete matches use
2x after the intro. `match_summary.json` and watch/tool JSON contain observations:

| Final candidate match | Final scores | Chart completion | Outcome |
|---|---|---|---|
| Hamm vs alternate Hamm, Hamm stage | 17450 / 6490 | beat 193 after 192 | You Win, automatic Options return |
| Frida vs alternate Frida, Frida stage | 0 / 19530 | beat 265 after 264 | loss and Continue, automatic Options return |
| Heat vs Frida, Frida stage | 23450 / 17050 | beat 265 after 264 | You Win, automatic Options return |

Winning result-to-transition samples took 2.926 seconds for Hamm and 2.683 for
Frida in real time at 2x. These are observations, not promised 1x timing. The
Frida loss includes the native Continue countdown and took longer. Comparing
the loss result-camera gate before/after gives approximately 977 versus 334
game-clock frames, including other native gates. `hamm_final_end_result.png`
and `frida_mixed_win_end_result.png` visibly show You Win. Hamm's full input
telemetry is under `notes/hamm_port/fix_20261024/regression_final*`; it also
exercises landed burger attacks, scale recovery and hype level 2.

Native-pair portrait and mixed-pair text loading layouts were visually checked
through the real Debug Stage Select UI, which exercises native Scene_LoadStep
with VS presentation. Only one controller slot is configured, so a complete
two-human VS match was not tested. Announcer correctness is supported by bank
identity and loader analysis; no listening test is claimed. No real hardware,
full campaign or additional Fever regression is claimed this turn.

Two harness errors were corrected: stage ring cursor is 80096F56, while
80096F59 is the RANDOM preview ID; an accidental native-stage run was discarded.
Two-frame pad taps could miss the 30 Hz input poll; final menu checks use
three-frame taps and verify row/page feedback. A screenshot named `*_go.png`
is not by itself evidence of a visible banner: capture latency can skip it.

Final explicit Hamm intro verification: a native execute breakpoint at 80092B28
was reached at XA clock 488. After clearing it and allowing ordinary rendering
at 0.25x, `hamm_go_normal_render.png` visibly shows Go at clock 504. The earlier
frame-step screenshot still showed the prior Ready frame; that was capture
latency, not missing Go. `frida_final_go.png` visibly shows Frida's Go as well.
`go_draw_tools.json` records this check. Final receipt/source/edit checks and
candidate path, valid persistent card, released buttons and zero active cheats/
patches are recorded in `final_validation.json`.
