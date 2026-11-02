# Combined candidate, 2026-11-02: Heat (BAG1), widescreen follow-up, BAG1 end shots, pool variants

Combined by Claude on `gaso-port`, then `main`. Runtime client: task DuckStation on port 2351 (private card,
nothing saved to the persistent card). Candidate image is byte-identical to the tested image; see `FINAL.json`.

## What is in it

- **Heat (BAG1)**, native id 23, Heat variants 03/04, his stage 17 (ring slot 1), USA song on track 24.
  `PORTING_LOG.md`, `OVERLAY.md`, `STAGE.md`. VS stack crash fixed: the package now ends at 801E6944.
- **Codex's widescreen follow-up**: sprite UV endpoints, ON above OFF popups, Options style gates, settings
  companions. `notes/widescreen_followup_20261102/HANDOFF.md`.
- **Earlier staged menu fixes**: stage arrows, remap arrows on the PLAYER row only.
  `notes/widescreen_20261101/MENU_ARROWS_20261102.md`.
- **BAG1 Fever Time theme and timing, BAG1 win, lose and Fever cameras** on all five ported stages. `FEVER.md`.
- **BAG2 dancers on ported stages use BAG1's distance limit** (`docs/PORTING_BAG1.md` section 4).
- **Character Pool** shares the select variants, one entry per identity, Repeat Rivals covers the 1st Groove
  entry. `notes/CHARACTER_POOL.md`.
- **Select**: L1/R1 uses the character-move transition; label 3 lines lower than the previous build.
- **Hamm's per-frame call regression fixed** (never committed). `FEVER.md`.

## Runtime results (cold boots, real pad input)

| Check | Result | Evidence |
|---|---|---|
| Fever, five ported stages: track 22, chart 113 / 895 / 32 beats, flow reaches exit | pass (Frida, Hamm, Pinky, Gas-O, Heat stage) | `runtime/fever/*.json` |
| Fever on native stage 0: track 28, chart 98 / 778, as retail | pass | `runtime/fever/native.json` |
| Win and Fever shots on Heat's stage | looked at | `runtime/fever/sheet_heat1.png` |
| Heat 03 Fever voices: 0x2506 (his bank) and common 0x0..0x2 only, no 0x10xx | pass | `runtime/fever/voices.json` |
| Start: Heat vs Comet at -784 / +784, BAG1's 80030990 / 800309AC; native stage -520 / +520 | pass | `runtime/positions/` |
| Spacing, same pair on Gas-O's stage: mean 1093 -> 1705, minimum 671 -> 1133 | pass | `gaso.json`, `gaso3.json` |
| VS on Heat's stage (the crash), pause, Retry | pass | `runtime/combined/` |
| VS on Hamm's stage (package runs past the VS stack; its tail is dead) | pass | `hamm_vs_results.json` |
| Pool editor: entries, toggles, wrap, costume-only families, exit | pass | `runtime/pool/editor_results.json` |
| Pool = BAG1 Heat only: route value 23, campaign match on his stage | pass | `rival_results.json` |
| Repeat Rivals off: BAG2 and BAG1 Heat on one path | 0 of 12 paths at runtime, unit test over 60 campaigns | `repeat_results.json`, `test_rival_pool.py` |
| Select regressions: Frida 1P, Practice, Dance View, pool, Debug, challenger, mirror | pass on this image; the pool case's old check (no variants in the editor) was changed to the new rule | `runtime/regress/` |
| 1P campaign, Heat 03, P1 CPU 80, anchors logged: dx -464..220, dz -178..212; he lost, native result and game-over flow ran. The rival's attack ran; his own attack (fire column drawn and hit) was seen on the earlier build | pass | `runtime/moves/heat03_final_cpu80_*`, `heat03_campaign_cpu80_*` |

Fever and VS checks ran on the build before the clamp change, which touched only the clamp guard. Gate: `tools/check_port_compatibility.py` through `ce_build.py`, 201 tests. New guards:
`tools/test_ported_end_shots.py`, `test_rival_pool.py` (now in the gate), `test_ported_stage_guards.py`.

## Widescreen

The mode works: the 3D scale drops 1.6 -> 1.2 and same-moment captures show the wider view
(`notes/integration_widescreen_20261101/ws/sheet_bio_ab.png`). It needs a 16:9 emulator aspect AND a 16:9-shaped
window. The user's window was 785x566, so the 16:9 picture sat in a band between black bars; aspect Auto shows it
squeezed instead. The companion INI now sets `AutoResizeWindow`; MCP cannot change aspect or window settings.

## Not tested

Real hardware. Listening: nobody heard the theme, the voices or the level (200 comes from RMS, 2.05 dB).
BAG1's cameras compared to a BAG1 run side by side. Fever at runtime after the clamp change on stages other than
Gas-O's. A lose shot with a human loser. Fever with a BAG1 rival winning. 2 humans on real controllers (VS used two
virtual pads). Most stage and roster pairs. The dancer scale itself: 132 for every dancer, BAG1's tables give Heat
128, unchanged here. Campaign past the first match with BAG1 Heat as a rival.
