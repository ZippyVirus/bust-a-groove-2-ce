# Parry reflect for the nine BAG1-ported attackers (2026-11-12)

Branch `claude/port-parry-reflect-b27782` (worktree `.claude/worktrees/beautiful-nash-834f10`, base 8bd8c97 =
local `candidate-20261110`). Not merged, not pushed. User report 2026-11-10: "When characters parry a ported
character's attack, the parry effects are missing." Scoped in `notes/mix_ending_hamm_20261111/HANDOFF.md` s5.

## What was wrong

BAG2 draws a parried attack flying back in the **attacker's own overlay**. Every native effect checks the result
on the judgement frame (`g_JudgeTick` 8005FBC8): target's `hit_flag_a` -> hit; own `attack_state` == 2 -> swap
source/target and relaunch; else dodged. BAG1 has no counter, so none of the nine ports' BAG1 effect code did this:
a parried ported attack vanished (Heat/Strike/Kelly/Shorty (1G), Pinky, Frida never read the result; Hamm, Burger
Dog and Gas-O read `attack_state != 1` and played it as a dodge). Score, clip and ring were already right.

## Decompiled (native BAG2, Heat costume 1 P1)

`decomp/heat/readable/heat_attack_result.c` + `decomp/heat/annotations.json`, applied to Studio (`Heat - Costume 1 -
P1`, saved): `Heat_LoadPair` 801CC514, `Heat_SwapPair` 801CC590, `Heat_ResetAttacks` 801CC5B4, `Heat_LaunchAttack`
801CC69C, `Heat_Relaunch` 801CC7A4, `Heat_CheckArrival` 801CC860, `Heat_UpdateAttacks` 801CCB34, `Heat_StepAttack`
801CCC10, `Heat_ProjectileSetup` 801CCE3C. Correction to the s5 scoping: the relaunch **waits** `timer_0x24/5*3`
(slot +0xA, projectile hidden) and then **flies** `timer_0x24/5`; it arrives at 4/5 of a bar, just before the next
judgement. Hit is read from the current target's side, the counter from the overlay's own side (Game Flow D6c keeps
`attack_state` with the launcher through every re-counter). All 36 native character overlays (70 programs incl.
both sides) have exactly one such test (`test_port_reflect`).

## New CE code

- `decomp/ports/port_reflect.h`: `PortPair` {armed, src, dst, seen}, `port_pair_arm`, `port_result` (PENDING /
  HIT / REFLECT / DODGED, edge latch on `g_JudgeTick` so a second call or a pause on the frame changes nothing),
  `port_reflect_wait/flight/arrive`. Unicorn differential against native `Heat_CheckArrival` on 8 cases.
- Per port (each aims at the pair's target, never `c[CHAR_SIDE] ^ 1`, and replays on REFLECT; marked NEW CE):

| Port | Source | On reflect |
|---|---|---|
| Hamm / Burger Dog | `decomp/hamm/hamm_burger.c`, `decomp/bdog/overlay/bdog_burger.c` | `burger_reflect`: rises from the parrier, drops on the attacker at arrive; squash/thin/inflate/pop-up follow the target |
| Gas-O | `decomp/gaso/overlay/gaso_attack.c` | `gas_reflect`: jar leaves the parrier (loan returned), drops on Gas-O at arrive, `pose_lend` lends the choke pose to him (reflected hit = state 0x6C on Gas-O) |
| Heat (1G) | `decomp/heat1/overlay/heat1_attack.c` | `fire_reflect`: column at the parrier's feet, lands on Heat (frames*17/16 = arrive) |
| Strike (1G) | `decomp/strike1/overlay/strike1_attack.c` | `shot_return`: tracer from the parrier's chest to Strike's, impact sparks on Strike at arrive |
| Kelly (1G) | `decomp/kelly1/overlay/kelly1_attack.c` | sparkles out; after the native wait six appear at the parrier and home on Kelly in the flight time |
| Shorty (1G) | `decomp/shorty1/overlay/shorty1_attack.c` | a candy wave over Shorty, first candy at arrive |
| Pinky | `decomp/pinky/overlay/pinky_tarot.c` | `cards_reflect`: card dealt at the parrier's head, thrown at Pinky, lands at arrive |
| Frida | `tools/frida_fx.py` (`reflect=True`), installed by `tools/frida_reflect.py` | wolf hidden for the native wait, then leaps from the parrier to Frida in the flight time |

- Space: Gas-O's effect block was 66 bytes from full: `gaso_overlay.EXTRA_TEXT` links `pose_watch` into
  `gaso_init`'s spare room and `gas_reflect` into `gaso_hand`'s; `G` narrowed `pair`/`hit` to s8 to hold the pair
  without growing (state end still P2 +0x3EA4). Hamm block A 1872/2104, B 1480/2136.
- Frida: her fx is generated into the Studio baseline, so `frida_fx.build()` (default) is byte-identical and the
  reflect variant goes in as guarded Studio edits (Hamm's pattern). Her draw moves by 0xFC: `native_tables.MANUAL`
  now carries her texture-table stride sites at both layouts (`FRIDA_REFLECT_SHIFT`, test-guarded); the first build
  stopped in the relink without it.
- Resident symbols `g_match_side`, `g_judge_tick` (`pinky_overlay.REFLECT_GLOBALS`, gaso/bdog GLOBALS, hamm
  linker symbols). The relink retargets Hamm's/Frida's Studio-address reads (checked in the built disc).

## Gate and tests

- `tools/bag1_ports.json`: `attack.reflect` for all 8 gated ports (costume ports list overlay rows); policy text.
- `check_port_compatibility.check_reflect` (called from `check_attacks`): every built overlay of every port, plus
  registry characters outside the list (Pinky), must test `attack_state == 2` and read `g_JudgeTick`
  (`tools/port_reflect_check.py`). Fails the pre-change candidate (checked), passes the new build.
- `tools/test_port_reflect.py` (8 tests, in the mandatory gate list). Allowlists updated in the six overlay tests;
  `test_heat1_overlay.test_bag2_heats_attack_is_not_bag1s` now asserts the port's blocks do read the reflect.

## Studio

Applied with the ghidra lock held: `hamm_burger.py --apply` (Hamm P1/P2/Alt P1/Alt P2, 4 changes each) and
`frida_reflect.py --apply` (Frida Blue/Green P1/P2, 2 each); saved; exported to this worktree's
`patches/ghidra/edits.json` (`BAG2CE_ExportEdits` with the worktree as root). The export differs from 8bd8c97's only
in those 8 programs. Heat P1 analysis names applied (no byte change).

## Build

`python tools/ce_build.py build --experiment community --out BAG2_build/tests/port-parry-reflect`: BIN sha256
`ec6ec58ae469de00a6b2ef66a80a8ceefd5a1645f058537d3d021dece4d69320`, gate 503 tests OK, all eight port checks passed
(`build1.log`). Pitfall: `tools/options_menus/remap_policy.h` must be LF in the worktree for the timing receipt
(converted locally, not committed).

## Runtime

Own DuckStation copy (scratchpad `ds_reflect`, MCP 2397, private card copy), cold boots, no save states.
`reflect_rt.py`: Options > DEBUG both CPU levels 100, Debug Stage Select, P1 = port, P2 = Comet; during the match
both sides' MatchSide CPU level 255 (always answers an incoming attack with a counter attempt, perfect ~54%), RAM-
only NOP of the CPU's 1-in-32 attack roll (Game Flow 8009B224, guarded), port stock kept at 2, rival stock at 0
(Hamm's run: both 2). The effect code, judgement and counter rules are untouched. Logged on every change: MatchSide
both sides, both clips, the port's PortPair; screenshots scheduled across the bar after each reflect / re-counter.
Contact sheets: `<port>_sheet.jpg`; full logs and JSON in `runtime/`.

Image `BAG2_build/tests/port-parry-reflect` (BIN `ec6ec58a...`). Per port (P1 = port on the P1 overlay, P2 = Comet):

| Port | Matches | Port attacks | Reflects (pair -> 1->0) | Re-counters (pair alternates) | Reflected hits on the port | Result |
|---|---|---|---|---|---|---|
| Hamm | 3 | 21 | 4 | 2 | 2 | ALL PASS |
| Burger Dog | 1 | 5 | 2 | 1 | 1 | ALL PASS |
| Gas-O | 2 | 7 | 3 | 3 | 2 | ALL PASS (Gas-O in clip slot 70, the lent pose, on each) |
| Heat (1G) | 2 | 9 | 5 | 8 (power up to 6) | 3 | ALL PASS |
| Strike (1G) | 2 | 8 | 3 | 6 | 1 | ALL PASS |
| Kelly (1G) | 3 | 15 | 4 | 4 | 2 | ALL PASS |
| Shorty (1G) | 2 | 12 | 4 | 3 | 3 | ALL PASS |
| Pinky | 3 + 1 | 14 + 4 | 3 + 3 | 5 + 4 | 0 + 1 | run 1: no reflected hit occurred (54% roll); run 2 ALL PASS |
| Frida | 1 | 7 | 2 | 1 | 1 | ALL PASS |

Checks per port (`runtime/<tag>_results.json`): a countered port attack (side 0 attack_state 1 -> 2); at that frame
the port's PortPair is armed with source 1 / target 0; the parrier plays the counter (state 0xAC = clip slot 77);
every re-counter swaps the pair with the flight (odd power: 0 -> 1, even: 1 -> 0); a reflected attack lands on the
port (side 0 hit_flag_a, pair disarmed). Every resolution (hit or dodge) disarmed the pair.

Pictures (`<tag>_sheet.jpg`, rows = reflect / re-counter / reflected hit, frames 0.2..2.5 s after the event):
the burger rises over Comet and comes down on Hamm / Burger Dog ~1.8 s later (back on Comet after a re-counter);
the jar drops on Gas-O and he chokes inside it; Heat's column burns at Comet's feet and crashes on Heat; Kelly's
sparkles and Frida's wolf appear after the native wait and fly to the port; Shorty's candies rain on her; Pinky's
card comes down on her. Strike's return tracer is drawn for three frames, so it was captured frame by frame
(`frame_capture.py`, breakpoint on `shot_return`): tracer from Comet's chest at frames 85..87 after the counter,
impact sparks on Strike at 103..105 (`strikebag1_tracer.jpg`, `runtime/strikebag1_frames.json`).

ONE PLAYER campaign smoke (`campaign_rt.py 19`): cold boot, ONE PLAYER, Hamm, first campaign match (Stage 1 v
Sushi-Boy, state 15, beats 6 -> 23); `runtime/campaign_obj19.json`, screenshot `runtime/shots/campaign_obj19.png`
(png not committed). Emulator shut down afterwards.

## Not verified

- A person parrying with the pad (all counters were CPU, steered as above); other rivals than Comet; a Capoeira
  or other pair as the parrier (Hamm/Burger Dog aim between a pair, Gas-O's jar covers both; untested live).
- A port on the P2 overlay at runtime (P2 code is built from the same source and passes the gate's scan; the pair
  addresses are in `pair_addr.json`), Alt costumes of Hamm / Frida Green / costume-2 variants at runtime.
- Practice / Fever / widescreen during a reflect; Debug-only match setup for the reflect runs (campaign was
  smoke-tested separately with Hamm only).
- Forward attacks changed only where they read the result: Hamm, Burger Dog and Gas-O now resolve on the judgement
  frame (`port_result`) instead of "attack_state left 1"; their hit/dodge paths ran in these matches. The ports that
  never read the result still finish their forward effect on a dodge as before (native clears it).
- Shorty (1G)'s candies look very large in these shots; the reflect reuses her own spawn/draw path, so this is
  her existing look, not checked against BAG1 here.

## Follow-ups / pre-existing

- `test_ce_ghidra.test_real_candidate_has_every_dbi_mapped` fails with "Invalid nested archive bounds" on the shared
  `BAG2_build/candidate` too (it always reads that path); unrelated to this branch, not in the gate.
- Merge: local `candidate-20261110` is now ab24733 (variant MIX, 3 commits past 8bd8c97). The only file both
  touch is `docs/PORTING_BAG1.md` (different sections); its Studio export (`patches/ghidra/edits.json`) is unchanged
  there, so this branch's export (8bd8c97's + the 8 Hamm/Frida programs) applies on top. After merging, rebuild the
  candidate (Studio already holds these edits) and rerun `reflect_rt.py` for one port as a smoke.

## Merged into candidate-20261110 (2026-11-13)

User: "merge to candidate". Merged local `candidate-20261110` (a5dc7ba: Hiro (1G), song title HUD, disc compaction,
JAMMER, variant MIX) into this branch (2447371; one conflict, the gate's test list: both lists kept), then:

- **Hiro (1G)** (new since the branch started) got the reflect too (cb4c108): after the native wait a card leaves the
  parrier's head, flies at the camera and his picture shows on the attacker's half of the screen (x 0x80; a
  re-counter shows it at BAG1's 0x180). Registered in `bag1_ports.json`, covered by `check_reflect` and
  `test_port_reflect`.
- `patches/ghidra/edits.json` merged as the exact union (candidate changed Character Select / Game Flow / Main
  Executable, this branch the 8 Hamm/Frida programs; no overlap). The live Studio holds both (Hamm P1 and Frida Blue
  P1 bytes read back).
- Local `candidate-20261110` fast-forwarded to this branch. Not pushed.
- Build of the merged branch: `BAG2_build/tests/candidate-reflect-20261113` (BIN sha256
  `29982adb7a96a74760b4e055d0e70574a27d420e49e8712efccb527cd2c80ac0`), gate 562 tests OK, all nine port checks
  (`runtime/merged/candidate_build.log`). **`BAG2_build/candidate` was NOT rebuilt**: the user's emulator (2346) had
  `BAG2_build/candidate/BAG2CE_USA.cue` mounted and running, and an image must not be replaced while mounted. It is
  still c9e80840 (a5dc7ba, without the reflect). Rebuild it with `ce_build.py build --experiment community` from
  `C:/workspace/candidate-build-20261112` once it is closed.
- Runtime on the merged image (own emulator 2397, cold boots): Hiro (1G) 5 reflects / 1 re-counter / 4 reflected
  hits, ALL PASS (`hirobag1_sheet.jpg`); Hamm, Frida, Gas-O ALL PASS (`runtime/merged/`); ONE PLAYER campaign with
  Hiro (1G) to the first match (v McLoad, state 15, beats 6 -> 20).

## Shared candidate check (2026-11-13)

BAG2_build/candidate was rebuilt by the Kitty-N (1G) session from 6795ecb (contains 28f13f4; BIN 83c21997..., gate 639 OK, 10 ports incl. Kitty-N's own reflect). No rebuild from this branch was needed. Cold boots on the task-owned emulator (2397), run_candidate.sh: Hiro (1G) ALL PASS (5 reflects, re-counters, 2 reflected hits), Hamm ALL PASS (5 reflects, 9 re-counters, 2 reflected hits). Logs/JSON: runtime/candidate/. Not pushed.
