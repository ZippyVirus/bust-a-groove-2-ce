# Robo-Z / 1st Groove stage fixes (2026-11-16): handoff

User report (2026-11-16, testing as Robo-Z):
1. Two Robo-Zs on Robo-Z Gold's stage (stage 11): the water effects by the feet need correcting for both sides; the
   giants are too close; the attack reticles do not render in the right spot.
2. Robo-Z (1G)'s select nameplate is cut off between ROBO-Z and 1st Groove.
3. The Fever Time camera does not display correctly on Heat's 1st Groove stage.
4. The camera completely breaks on 1st Groove stages when the groove bars (lamp lottery) activate; it must stay as is.
5. When an opponent parries Robo-Z (1G)'s attack, its sound effect keeps playing.

Branch `claude/robo-stage-fixes-20261116` (worktree `C:/workspace/robo-giant-20261114`, reused from the giant work),
base `candidate-20261110` f861399. Emulator: `C:/workspace/ds_robo_giant` (MCP 2412, PID recorded in the session),
private card. Baseline image for diagnosis: `BAG2_build/tests/base-20261116` (copy of candidate f861399).

## Fixed

| # | Cause | Fix | Evidence |
|---|---|---|---|
| 2 | The 2026-11-15 crop showed the top 25 rows of BAG2's two-line ROBO-Z GOLD art; GOLD's outline merges with ROBO-Z's, so row 25 cut ROBO-Z's bottom outline flat (VRAM read of label sheet 2, `runtime/label_view.png`) | Registry `name_image: robo_z`: `select_variants.name_image_robo_z()` builds ROBO-Z alone from the retail art (BUST2.BIN entry 77 +0x2E0A0, sha-checked): fill components split the lines, GOLD's fill dropped, outline texels kept by the nearer line with ROBO-Z's own edge profile where the lines met (`runtime/label_clean_view.png`). 164x28 4bpp in the select extras row at 800D9520, uploaded to VRAM (960,392) = page 31 v 136 (free on VS select, `runtime/page31` map); the package draws it in place of the rectangle (NameLabel_Draw gets width 0 and passes the centre) with the name's CLUT/shade/scale | `test_robo1_port.test_select_name_*` (2); package 7,444 / 7,680 B |
| 4 | The bonus request starts the group-2 stage event; every cue change raises g_StageEventCueChanged 8005FB64 (StageEvent_Update 8002FC80), and the next frame Exe_FrameUpdateA (80013BE4) plays Camera_StartStageEventShot 800180E4 from mode/slot/length 8005FBA8/A1/AA, which only native stage callbacks fill: ported stages played a stale shot | The bridge callback (801E1780, every ported stage) clears 8005FB64 in its load-delay slot (`stage_bonus_bridge.py` word 2); Frida/Hamm: Studio plan `python tools/stage_bonus_bridge.py --apply` | `test_stage_bonus_bridge` (flag cleared in emulation, relink address) |
| 5 | A reflected volley is judged a bar after the parry, in phase 2/3, while the looping cylinder hum (0x2D03) or sparks crackle (0x2D0A) plays; the dodge path (BAG1 801DAF88) stops only the rings sound and the effect goes inactive, so nothing stops the loop | `result_update` case 3 and `robo1_effect_reset` call `stop_sounds()` (stops a slot only while it still holds that sound) | `test_robo1_overlay.test_dodged_reflection_stops_the_looping_sounds` fails before (0x2D03 left playing), passes after; all 42 overlay tests pass incl. BAG1 differential |
| 3 | BAG1's Fever handler (800190E0) plays one of seven stage paths every 32 quarter-beats relative to the winner's position captured once at the path's start (BAG1 80016B80 = BAG2 80013FC4, actor +0x810). BAG1's winner stays near his spot; BAG2's Fever winner travels far within one path (runtime: -1058 to the centre, then -335..+392, while the camera target stayed at x -1100..-400; `runtime/fever/heat1b.json`, `fever/sheet_heat1.png`) | `decomp/ports/bag1_fever_centre.h`, force-included into the shared camera.c for the generated BAG1 stages (`bag1_stage_presentation.compile_camera`): Bag1Camera_DirectCE records the winner's x/z when a Fever path starts and moves eye and target by his travel since then; BAG1's late close-ups (already aimed at the live dancer), solos and win/lose shots are untouched. (A first attempt that zeroed the spawn field had no effect: the Fever paths do not read it.) | all ten generated stages fit their room; runtime `fever/heat1fix2.json` + `sheet_heat1fix2.png`: Heat stays in shot through the Fever paths, no drift (eye/target bounded); a couple of frames still frame him low |

Lottery runtime (`bonus_cam.py`, a camera-logging copy of the 2026-11-09 bonus harness): cold-boot cases heat1 and
robo1 on the fixed image ALL PASS (bonus, eight measures, counters, no stage-event shot). With the stage-event shot
bytes seeded as a native match leaves them (`STALE_EVENT_SHOT=1`: mode 0, slot 0x1B, 8 beats): baseline image
**FAIL**, 8005E3E8 goes 1 at the lottery; fixed image PASS, never set (`heat1_results_stale_*.json`). In that window
the BAG1 director masked the visible jump, so the evidence is the flag, not a screenshot.

Select screen (`css_vram.py`, fixed image): VS P1 Robo-Z (1G) beside P2 Robo-Z Gold shows ROBO-Z with its full
outline over 1st Groove; Gold's ROBO-Z GOLD unchanged (`shots/css_vs_fixed.png`, `css_1p_fixed.png`).

camera.c and select_variants.h are not edited: their hashes belong to the Studio C import receipt
(`ce_c.require_synced`). Frida's and Hamm's Fever cameras keep the old framing until camera.c's wrapper is
re-imported into Studio (ce_c.py build / hamm_camera_import.py) under the Studio lock.

## Two giants on stage 11 (item 1): fixed 2026-11-17

User direction (2026-11-17): "Keep giant steps, but ensure they are spaced far enough (inside the pill box)", then
"The giants probably need to be closer together, but while taking normal steps to ensure they stay within the pill
box", then "The 2 giants appear way too close to each other in your preview images" (at seat 450).

Runtime findings (`runtime/gprobe`, `gseat`, `gsplash`, `gmark`, `shots/sheet_k.png`):
- Effects, splashes and Gold's reticle use each actor's stored positions (+0x810 node 0, +0x14B8 anchor). The
  2026-11-15 layout put the separation in the base matrix (+0x14D8, -/+1100 world) with both roots near 0, so those
  consumers aimed near the centre (Gold's blast landed beside Gold), and each giant's own wandering (anchor drift up to
  the clamp radius, BAG1 soft clamp 989 at giant scale) was drawn magnified, so the giants crossed.
- With the separation in the dancers' own positions (ctrl+0x28 [80060CC8 + 0x98 * side], anchor +0x14B8, spawn
  +0x1524) and the base matrix at x 0, the executable's effects and Gold's reticle and hit land on the other giant.
- Splash particles are drawn in world space at the foot node's value; under the drawn foot needs + 0.5 x node-0 x
  (calibrated live: 0, 0.5, 1.0, 1.5, 2.2; `shots/sheet_k.png`).

`tools/stage11_two_giants.py` (NEW CE, Studio component Robo-Z Gold; nothing runs unless g_Stage11Side is -1):
- Stage11_Place 'both' arm: base matrix x 0 for both, P1 seated at -600, P2 at +600 (SEAT_X).
- frame() wraps the per-frame update (801E6078): one giant per frame, alternately, as side 0 / 1, so footsteps and
  the giant puff run for both; swap() keeps the footstep counters 801E6812/14/16 and puff counter 801E65CC per giant;
  clamp() keeps both anchors within +-150 of their seat in x and of 0 in z (normal-size steps, in frame); this frame's
  new splashes move + 0.5 x node-0 x. The puff reads (1.5 x anchor x, 0, anchor z) instead of retail (x, x, x).
- Room: the six stage-11 thunks shortened from 8 to 7 words (robo1_studio.thunk_words; guards accept the 2026-11-15
  version); code in the zero tails of the INIT view block (behind `j 801DB4C8`: execution falls through that tail; a
  first build hung at stage load) and of the light mirror, and Stage11_Place (113/113 words).
- Tests: `test_stage11_two_giants` (7, unicorn: wrapper call, one giant untouched, alternation + side restored + box,
  per-giant counters, splash offset, skip jump, puff) in the port gate; `test_robo1_studio` placement asserts the seats.

Runtime (image `F46DFB83...`, gate 835 OK): VS Robo-Z Gold v Robo-Z (1G) on stage 11: match runs, both scale 272,
side -1, positions at +-600 held in the box for 40 s; attack capture (`shots/sheet_two_giants_600.png`,
`gattack_atk_096.png`): giants apart and in frame, splashes at both giants' feet, Gold's reticle on Robo-Z's chest,
the hit lands on him. The white cloud over Gold's head is Gold's own effect (not the stage puff; unchanged).
Not run: 1P campaign two-giant match, Debug Stage Select + RETRY with two giants, Robo-Z (1G) attacking Gold,
Gold v Gold, Fever with two giants, widescreen.
Integration: `python tools/robo1_studio.py --apply` (now also the two-giant edits) with `stage_bonus_bridge.py --apply`.
## Build / tests

`ce_build.py build --experiment community --out BAG2_build/tests/robo-stage-fixes` (BAG2CE_MAIN = this worktree):
gate **835 tests OK**, BAG1 compatibility checks passed for all 12 ports (`build6.log`). BIN sha256
`65AE574297A6D0A8C6DF00AFD6D089ACA5AB1A475CC613F4C6FC5EF7FFF1C0CC`.
Offline staging for the test build only (not committed): `python tools/stage_bonus_bridge.py --offline` wrote the
Frida/Hamm bridge word into `patches/ghidra/edits.json`; 37 receipt-hashed sources CRLF-mirrored + assume-unchanged
(`notes/robo_giant_20261114/crlf_mirrored.txt`).

Integration into candidate (under the Studio lock): `python tools/stage_bonus_bridge.py --apply`, export, candidate
build. Optional, for Frida's and Hamm's Fever: add the bag1_fever_centre.h wrapper to their camera C (ce_c.py build,
hamm_camera_import.py) — this changes the receipt-hashed camera.c and was deliberately not done here.

Not runtime-checked: the parry loop in a real match (CPUs rarely parry; covered by the overlay emulation test), 1P
campaign on a ported stage with the lottery, Fever on the other ported stages (same wrapper), widescreen.
