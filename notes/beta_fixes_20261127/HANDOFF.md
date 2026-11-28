# Discord beta reports (2026-11-27): fixes

Source: `BAG2CE_Discord_Beta_2026-11-27.zip` (transcript, brief, screenshots), read 2026-11-27 22:40.
Branch `claude/beta-fixes-20261127`, worktree `C:/workspace/beta-fixes-20261127`, base `ef40d393` (disc-size branch =
origin/candidate-20261110 39f0b73c + the 71:00 disc layout). Isolated `BAG2_build` (own `generated` copy, own
`candidate/` holding a copy of the shared candidate's files for the relink dry-run tests, junctions for the rest).
Own DuckStation `C:/workspace/ds_beta_20261127` (MCP 2741, copy of the completed card).

Baselines: retail = USA SLUS_011.59 / BUST2.BIN (Studio baselines); CE base = shared `BAG2_build/candidate` built
22:23 (BIN sha256 ee2b113b...), copied to `BAG2_build/tests/base_candidate`. The testers played the 00:36 image
(4636397c...); every repro below is on the current base, not the testers' image.

## Triage

| Report | Status |
|---|---|
| Burned-disc FMV hang (SCPH-30001) | Fixed before this task (71:00 layout, 80-minute image; confirmed on the tester's console) |
| USB/POPStarter lag, bouncing JAMMER hint, "parry" on finishers | POPStarter artefacts; absent on the burned disc (tester) |
| DuckStation lag on Comet/Hiro/Bi-O | Not reproduced, CE <= retail (notes/perf_report_20261127, other session) |
| Streak longer than 8 | Fixed before this task (022cdc93, level-up fresh chain) |
| Frida stage/audio drift | Frida/Hamm moved to the shared BAG1 camera (67ef1b82) after the testers' image; not re-measured |
| **Jammer crash on Robo-Z (1G)'s stage (Heat, Tsutomu)** | **Fixed** (below) |
| **Ending: black credits / Gas-O a shadow (1G characters)** | **Fixed** (below) |
| **Heat ending subtitles** | **Fixed** (below) |
| **Strike (1G) keeps his guns out** | **Fixed** (below) |
| PARRY shown before a solo | Checked: no case found (below); no change |
| Robo-Z end-of-match camera / squish | Partly analysed, not fixed (open items) |
| 400-point loss, repeated losses at the end | Design (Absorb = R1 Good) per the user's own explanation in the chat; not changed |
| Lottery readability, Frida's JP black-hair costume, widescreen title | Design requests; not in scope |

## 1. Jammer crash on Robo-Z (1G)'s stage (stage 25)

Repro (base candidate, `runtime/jammer_crash.py 0 6 25 0`): VS Heat v Pander, both CPU 80, Combat_CpuLaunch
patched in RAM so side 0 launches whenever it can. Heat's first Jammer launched at clock 920; at the hit (1003) the
clock stopped: Reserved Instruction at EPC 800B92D0 in one run, AdEL BadVAddr 0x19 at 801E3D50 (s3 = 1) in the next.
No crash in 100 s with launches disabled.
Cause (breakpoints, `runtime/s3_probe.py`): 801E3D0C reached with ra = 801CCBD8: Heat's P1 overlay calls
`801E3C78(4, 0, 0, 8)` when its private flag 801D2936 == 1 and 801D2937 == 0. 801E3C78 is BAG2 stage 11's helicopter
event; on stage 25 the same address is mid-function in BAG1 ST_ROBO's crowd updater. The flag is set by the rider arm
of the kind test at 801CC990, which tools/stage11_view.py (2026-11-15) moved to the rider view (+3 = 11 on stage 25).
Static scan of every rider-view pick (`scan_rider_flags.py`): the same flag-only call exists for Heat, Tsutomu
(the testers' second crash), Columbo, Shorty and Michael Doi, P1/P2, both costumes; Comet's call is also behind a real
kind test (safe).
Fix: `stage11_view.select()` skips a kind test whose 11 arm stores a flag that `stage_call_flags()` finds gating a call
into the stage window without a real kind test; `edits()` puts the 20 words back to retail (+0). On BAG2's own stage
11 +3 == +0 == 11, so nothing changes there; on stage 25 these five characters no longer send helicopter events.
Studio: `tools/robo1_studio.py --offline` (test builds) / `--apply` (canonical, Studio lock).
Runtime (image beta1): Heat P1 x5, Tsutomu P1 x6, Shorty P2 x5 Jammers on stage 25, no stall, effects drawn.
Base image, Tsutomu P1 v Pander: hang at the hit (clock 1107), the testers' second report.

## Builds and gate

- beta1: stage-11 view fix + subtitles only (the ending edit landed in edits.json mid-build).
- beta2: all fixes; `check_port_compatibility.py` on it after the bag1_movement update: 1020 tests OK (skipped 1),
  13 BAG1 compatibility checks passed (`gate_beta2.log`).
- beta3: clean rebuild of the final tree (`build_beta3.log`); see the end of this file.

## 2. Ported winners in the credits ending

Repro (base, `runtime/ending_check.py 22` = Burger Dog via DEBUG > ENDING VIEWER): credits over black from ~30 s.
Sampling (`runtime/ending_watch.py --sample`): the winner's Y = -32739 (0x801D) from the first record, constant;
vanilla Hustle Kong: -150. Writer: Stage Play 800932D0, `rec.y += g_EndingHeight[g_PlayerCharacter[g_ActiveSide]]`
(u16[18] at 8009A17C: 0 x 12, -80, -90, -150, -30, -240, -140). Ported ids read the pointer table after it.
Decompiled: `decomp/endings/readable/ending_identity.c` (actor-script step 8009316C..80093318).
Fix: `tools/ending_height.py` rewrites 800932A8..800932D0 (11 words, no new space): ids >= 18 add nothing.
Gate: `test_ported_ending.test_ported_winner_height` (unicorn on the shipped words, ids 0..26, slots 0..3).
Runtime (beta2, ENDING VIEWER, screenshots every 8 s): Burger Dog (object 22) and Gas-O (object 21) dance on the
studio floor through the whole credits and the game returns to the title; base image: Burger Dog's credits black
from ~30 s. Frida / Hamm not run (same table, ids 19 / 20; covered by the gate test).

## 3. Heat's ending subtitles

`tools/assets/ending_subtitles/english.json`: box 17 "However, he felt a burning inner power within him!", box 19
"From that point, Heat has been known as the Fire Boy, ..." (the tester transcribed the audio; the 2026-11-06
proofreading pass had removed "inner" and added "on"; notes/ending_english_20261105/proofread.py still lists the old
pair and must not be re-run over this text). `python tools/ending_subtitles.py plan` changed one Studio entry (Stage
Play sprite record 80095B6C). Canonical Studio: `python tools/multi_llm.py run --resource ghidra -- python
tools/apply_ending_studio_edits.py --from notes/beta_fixes_20261127/studio_edits_before.json`. Test builds:
`subtitles_offline.py`. Preview sheet checked (two lines / three lines, layout unchanged otherwise).

## 4. Strike (1G)'s guns

Clip events (`notes/strike1_port/research/clip_events.py`): his clips 43, 46, 50, 56, 63, 77 draw the guns
(0x44C / 0x44E) and never drop them. BAG1 USA clip start 80031DA4..80031E3C sends 1, 4, then BAG1 Strike's
0x44D / 0x44F / 0x457 / 0x459 (Hamm, Burger Dog: 0x514 / 0x516). BAG2's clip start (8002B018..8002B168) is the
same code with a 17-entry jump table 80010CE0; native id 24 is outside it. Decompiled:
`decomp/main_executable/readable/clip_start_props.c`.
Fix: `tools/port_clip_reset.py`: the range branch 8002B06C goes to a 5-word stub in the retired anchor guard
8002DA08 (zero, unreferenced) that sends id 24 to Strike's case 8002B090. Gate:
`test_strike1_port.test_clip_start_puts_his_guns_away` (unicorn, ids 0..26).
Not covered: Burger Dog (slot 25/26) would need a roster lookup; his only hot-dog clip (62) hides it itself.
`tools/bag1_movement.py` checked the whole retired guard as zero (the first beta2 gate run failed "BAG1 movement policy
missing/stale at 8002DA08"); it now checks only the word after the stub.
Runtime (`runtime/strike_guns.py L1 1`, VS P1 = Strike's cell + L1 = Strike (1G), id 24; execute breakpoint on his P1
overlay's Event entry 801CE3B0): base image 6 draws (0x44C/0x44E), 0 drops in 182 events; beta2 6 draws, 108 drops,
every clip start after a draw sends 0x44D 0x44F 0x457 0x459.

## 5. PARRY before a solo (no change)

`hint_word` hides PARRY when the response bar's judge runs with fewer than 4 section beats left, the D6c rule that
cancels a Just Reflect. Runtime (`runtime/parry_probe.py 0 2 0`, image beta1, both sides launching): 62 judged bars,
no bar where PARRY showed at full alpha and its judge had < 4 beats left. Under Rebalance an R1 Good (Absorb) still
works in the last bar; only the Just Reflect is cancelled there. Ask the tester for the exact situation (side, rules,
heavy/light) before changing anything.

## Open items

- Robo-Z end-of-match camera on stage 25 (`runtime/end_shots.py 22 11 25`): the result shots use the ported list's
  native result paths 22..27, built for full-size dancers at street level. With a 1/8 winner on the rooftop the eye
  ends ~2,200 units away at about rooftop height, facing a building wall (the tester's "weird camera angle"); the
  first result shot starts below the street. BAG2's own stage 11 has rider-specific result shots behind kind tests
  that read stage-11 overlay paths (Camera_StartResultShot 80015328 / 80015424 / 800154F0), so they cannot simply be
  redirected. Needs its own task: port the result framing for tiny dancers (BAG1 stage 11 or BAG2 rider rules).
- Robo-Z Gold "feet cam" and "horizontally squished" on BAG2's stage 11: not reproduced yet.

## Pitfalls

- Worktree builds: copy `mkpsxiso.exe` / `dumpsxiso.exe` into the worktree; `crlf_mirror.py apply` before building
  (restore before committing); `BAG2CE_MAIN` = the worktree; the relink dry-run tests read
  `BAG2_build/candidate/files` (put a copy of the shared candidate's files there in an isolated BAG2_build).
- Writing `patches/ghidra/edits.json` while a build runs changes what that build ships (beta1 missed the ending fix).
- `notes/.../dis.py` shadows the stdlib `dis` (capstone imports inspect -> dis): named `plan_dis.py`.
- DuckStation write-breakpoint hits report the pc after the store.
- RAM disassembly of Stage Play is only valid while the ending runs (overlays swap); use the Studio plan
  (`plan_dis.py "Stage Play" ADDR N`) instead.

## Integration (not done; needs the user's go-ahead)

Canonical Studio still has the old bytes. Under the Studio lock (`python tools/multi_llm.py run --resource ghidra -- ...`):
1. `python tools/robo1_studio.py --apply` (rider-view words back to +0 in 20 dancer components);
2. `python tools/ending_height.py --apply` (Stage Play);
3. `python tools/port_clip_reset.py --apply` (Main Executable);
4. `python tools/apply_ending_studio_edits.py --from notes/beta_fixes_20261127/studio_edits_before.json` (Heat boxes);
then export, compare with this branch's `patches/ghidra/edits.json`, merge into candidate-20261110 and rebuild the
shared candidate. Restore the CRLF mirror (`notes/combat_rebalance_20261117/tools/crlf_mirror.py restore`) and the
generator-rewritten tracked files before committing.
## Integrated (2026-11-28)

- Canonical Studio: subtitles (`apply_ending_studio_edits.py --from studio_edits_before.json`), `robo1_studio.py
  --apply`, `ending_height.py --apply`, `port_clip_reset.py --apply`, all under `multi_llm.py run --resource ghidra`
  (`studio_integrate.py`, log `studio_integrate.log`); every patched program saved; the fresh export equals this
  branch's `patches/ghidra/edits.json` in all 94 components.
- Commit 26ed78b5 on `claude/beta-fixes-20261127` (not pushed, not merged into candidate-20261110).
- Candidate: `ce_build.py build --experiment community` in this worktree (`build_candidate.log`, gate OK, OneDrive copy
  SHA256-verified), copied into the shared `BAG2_build/candidate`: BAG2CE_USA.bin sha256 a5ecf1cc..., 80MIN
  2faaf594..., byte-identical to test image beta3 (cold-booted, stage-25 Jammers). Pitfall: a junction for
  `BAG2_build/candidate` is refused ("Ghidra edits may only write inside BAG2_build"); build into the worktree's own
  folder and copy.
- Not in this candidate: `claude/robo-end-camera-20261128` (Robo-Z result camera) and
  `claude/credit-signature-20261128` (ZippyVirus credit), both from side sessions, unmerged.