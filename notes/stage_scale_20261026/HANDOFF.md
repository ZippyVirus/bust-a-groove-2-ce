# Imported-stage actor scale, floor alignment and stage order, 2026-10-26

## Confirmed cause and implementation

The old shared `Bag1Stage_ApplyFraming` accepted only actors whose current XYZ
scale equaled 85, then changed them to 132. `Actor_BindData` at 80029088 uses
the native per-id byte table at 80052C7C: Hiro is 92, Bi-O 98, and thirteen of
the eighteen native ids differ from 85. This was a presentation-helper bug,
not evidence of damaged model imports. Cold boots reproduced Heat 132 versus
Hiro 92 on Frida's stage, and Heat 132 versus Bi-O 98 on Hamm's stage.
Evidence: `before.json` and `before_*.png`.

The shared header now applies rounded 132/85 to each native scale, retaining
each model's normalization. All four actor-pointer slots are processed,
including companion overrides 47 for id6 and 60 for id14. All three native
base scale values guard the once-only correction. Current attack scale is
multiplied proportionally; base scale receives the corrected neutral value,
which replay reset restores. Repeated camera updates do not accumulate scale.

The same correction must transform vertical origins. McLoad's native Y is
-236, Hustle Kong's -144. Enlarging geometry while leaving those offsets alone
lifts their feet relative to the ground. Spawn, permanent and current Y now
move together by the offset delta, once inside the base-scale guard. Corrected
Y values are -366 and -224. Companions receive the same treatment. Existing
primary X framing remains -784/+784; native horizontal movement behavior and
both imported-character movement guards remain intact.

Frida imports this header through enabled `FridaCamera_Update` using
`python tools/ce_c.py build`. Hamm's helper at 801DB2F8 calls the new per-actor
helper at 801DB4F0. That 0x1C0 reservation was verified zero in the preserved
baseline and live edited image, after existing animation thunks and before
the active helper at 801DB6B8. Framing is 236 bytes, per-actor scale/grounding
340 bytes; Ready/Go remains 164 bytes. The old framing reservation is padded
with NOPs. No frozen generator baseline, original disc, extracted input or
existing unrelated Studio edits were replaced. Guarded plans:
`workspace_plan.json`, `floor_plan.json`.

## Stage picker

The ring ends with Frida at slot12, Hamm at13 and RANDOM at14. Stage ids remain
13/14. Left from Heat is RANDOM, Hamm, Frida. The editable forward/inverse
tables were synced through C. Guarded Studio edits update both remembered
RANDOM initializations, cursor cycle/sound comparisons, confirm flag and
name comparison. RANDOM's name-table id stays12. The row43 helper still uses
rand()%14, but no longer skips the old random slot12. Frozen row43 generator
baseline is preserved. Plan: `stage_order_plan.json`.

Real-pad cold-boot validation passed wraparound in both directions and correct
Frida/Hamm/RANDOM labels/previews. RANDOM sampled all fourteen real stage ids,
including13/14, in an eight-second observation. Evidence: `stage_order.json`
and `order_*.png`.

## Build and tests

Final build command: `python tools/ce_c.py build`, which invokes the required
`ce_build.py build --experiment community` workflow. Mandatory gate: 31 tests
passed. `test_stage_actor_scale.py` executes actual candidate Hamm instructions
with R3000 load/branch delays across all eighteen native ids, both player and
companion slots, temporary attack scaling, repeated calls, replay-style scale
reset, vertical origins and empty slots. Presentation checks verify shared
compiled bytes, stage order, inverse mapping, all six slot comparisons and
RANDOM's direct modulo14 mapping. Existing compatibility tests remain enabled.

An intermediate build correctly failed the gate when Ghidra analysis delayed
the second guarded helper import. The missing helper was then imported and
the program saved; the subsequent complete build passed all checks. That
intermediate disc was not booted as a test result.

## Runtime evidence

`survey.json` contains 25 passing matchup checks on the final candidate,
covering all 21 selectable objects (native0..17, Frida18, Hamm19 and Burger
Dog22) on BOTH imported stages. Every active primary/companion object was
checked against its expected XYZ current/base scale and corrected spawn Y.
Hiro/Bi-O alternate-costume matches and an unrelated native-stage control
also passed. The native control retained scales92/98 and native anchors.
`survey_summary.json` lists coverage and the tested disc digest. Screenshots
accompany each match. `floor_before.json`/`floor_after.json` and matching
screenshots isolate McLoad/H-Kong on both ports; a native-stage reference is
also recorded. Both repaired floor screenshots were visually inspected.

Initial checks cold-booted each match. At the user's explicit request to use
save states, the remaining sweep and full matches used a NEW debug character
select state made from a cold boot of this final candidate. Every reuse checked
the full disc SHA256 against `fresh_state.json`. No state containing older
disc code was loaded. All ten numbered slots were occupied, so original slot10
was backed up before the temporary state was created. After testing it was
restored byte-for-byte and SHA256 verified (`state_restore.json`). The temporary
current-build state was retained as `fresh_candidate_select.sav` in this note
folder. Its existence does not authorize using it after another disc build.

Full matches: Frida vs Hiro on Frida's stage and Hamm vs Bi-O on Hamm's stage
both reached a result banner and automatically returned to Options. Actual
evidence: `frida_full_match.json`, `hamm_full_match.json`, result screenshots.
Both players' permanent/spawn anchors and clip ids were sampled. The imported
dancer's complete permanent anchor equaled its spawn anchor at every sample,
including after an R1 attack input. Imported sampled clips: Frida
0/71/78/79/87/88/99; Hamm0/71/79/89/90/98. The native opponent's ordinary
permanent-anchor movement is retained. These observations do not establish
exhaustive four-/eight-beat finisher, attack-hit/dodge or all-costume coverage.

Ordinary title-menu ONE PLAYER cold boots passed for Heat, Frida and Hamm,
including route-map loading and transition to active gameplay. The Frida
route-map screenshot was visually inspected for the prior icon-height/line
corruption. These are separate from Debug Stage Select. Evidence:
`heat_campaign.json`, `frida_campaign.json`, `hamm_campaign.json` and loading
screenshots. Conditional VS loading also passed for both ports: each started
from a cold-boot campaign selection, broke at Main8002D8D8 and changed only
the live game-type halfword to2 before resuming. Both reached phase1 after the
loading scene. This validates conditional VS loading, not a full VS match;
their XA track was still -1 at that checkpoint. See `*_conditional_vs.json`.

Full-match CPU score maxima were18990 (Frida stage) and11550 (Hamm stage).
Hamm's 15000-point hype2 threshold, every finisher and every costume were not
exhaustively repeated in this session. Native scale/id/companion permutations
and repeated/reset/temporary-scale behavior have instruction-level coverage;
runtime roster coverage uses one primary orientation per ordinary pair plus
the additional Hiro/Bi-O and alias matches described above. No claim is made
that every dance pose has identical foot contact; native hopping/steps remain.

All runtime scripts use native DuckStation MCP at127.0.0.1:2346. Harness
addresses are translated through this build's BSS shift0x14A0; Studio and
prelink addresses above remain the original names. Tested candidate SHA256:
`6ab11522b36e47fb1396fc3712edc17d90f4140fdbc68ea6cd3c362c649d9898`.
Candidate receipts: `final_tested_build.json`; survey summary:
`survey_summary.json`. The candidate was not published. The persistent
`BAG2_build/memorycards/BAG2CE.mcd` was never reset or replaced.

Final cold boot: Hustle Kong vs Bi-O on Hamm's stage, packed1109, XA27.
Both base/current scales152; H-Kong spawn Y-224. Candidate is left running
at normal speed. `final.json` and `final_status.json` confirm the mounted
candidate path, unchanged tested disc hash and correct persistent card path.
