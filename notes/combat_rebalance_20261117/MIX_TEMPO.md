# Stage tempo and Mix command balance (2026-11-21)

User request (2026-11-21, "Correct Stage BPM Dependency in Mix Mode Balancing"): a character's commands belong to the
character, the tempo to the stage; character difficulty should not depend too much on which stage is picked.

## 1. Audit: how the game uses tempo (read from the code)

| Question | Answer | Evidence |
|---|---|---|
| Are Mix lists fixed per character, or chosen by stage? | Fixed. The pad judge reads a list from table 8004EDCC (ids 1-42) / 8004F00C (50-80) at `actor id * 32 + mode * 8 + side * 4`; there is no stage index, and no stage-specific command data exists. | `PadJudge_ReadBar` 80011C3C (decomp/main_executable/readable/pad_input.c), native_tables `CommandTableShort/Long` (18, 4, 2) |
| Does the rebalance generator use home-stage BPM? | Yes, in both earlier versions. 2026-11-19 set every level to 85% of Robo-Z's and Pander's inputs per second at each character's home tempo (so a 100 BPM character got the longest lists); 2026-11-20 scaled its curve by (120 / home BPM)^0.35 and capped steps by the home tempo. The 2026-11-21 middle ground picks between those two, so it inherited both biases. | tools/combat/mix_rebalance.py (`TARGET_SHARE`, `TEMPO_EXP`, tempo cap), the archived datasets |
| Does execution time scale with song BPM? | Yes, minus a fixed 15 frames. The preliminaries are entered between the window opening (5 frames after the previous bar's judgement at beat 4 + the 5-frame Good window) and this bar's beat 4 - the Good window: 4 beats - 15 frames. 100 BPM: 129 frames (2.14 s); 160 BPM: 75 frames (1.25 s). | `PadJudge_OpenWindow` 80011700, `Command_SelectNext`, Match_UpdateFrame's judgement frame (match_frame.c), `PadJudge_CountCommandSteps` 80011758 |
| Same number of beats for preliminaries on every stage? | Yes: one bar of 4 beats, every stage. | as above |
| Can a command span more than one bar? | No. Two-bar moves keep the dancer busy for 2 bars, and pair/chain specials run their clip over 2/4 bars, but each command's inputs are entered in one bar window. When the window opened after the bar's 4th beat, the judgement moves to the next bar's 4th beat (match_frame.c `jt = g_BeatTimes[bb + 7]`), which is still one window. | match_frame.c, BATTLE.md s5 |
| Tempo changes inside a song? | None. `Chart_Read` spaces every beat evenly: beat i = start + i * duration / beats frames. | decomp/game_flow/match_judge/match_setup.c |
| Stage-specific command modifications? | None. | the table index above |
| Parser input-rate limits? | The history holds 148 frames (2.47 s), one sample per frame; a press counts on its first frame, so a repeated button needs a release frame between presses (at most 30 a second); different buttons can follow on consecutive frames. The slowest stage's window (129 frames at 100 BPM) fits the history, so no early press is lost. Up to 2 wrong button bits between correct steps are forgiven; a third fails the command. | pad_input.c, test_pad_judge_decomp.HeavyPreliminaries |

Runtime check of the window (runtime/window_probe.py, window_probe.json, cold boots 2026-11-21): stage 4 (100.3 BPM,
35-36 frames a beat) 127-129 frames per bar, formula 129; stage 8 (123.4 BPM, 29-30 frames a beat) 101-102 frames,
formula 101.7. (The probe asked for stage 6 but CPU-vs-CPU VERSUS picks the stage itself; the 160 BPM case is in the
scripted matches of section 6.)

## 2. The stage roster's tempos

Every distinct song a match can use (the secret stages reuse retail songs): 100.3 (Kelly), 104.2 (Kelly 1G), 110.3
(Hamm, Strike 1G, Capoeira 1G), 114.1 / 114.3 (Strike, Heat), 115.2 (Hiro 1G), 120.2 / 120.4 (Pinky, Shorty,
Frida), 123.4 (Hiro, Capoeira), 125.4 (Comet), 130.4 (Tsutomu, Bi-O), 132.2 / 132.4 (Kitty-N, Shorty 1G,
Kitty-N 1G), 140.4 (Robo-Z Gold, Gas-O, Heat 1G, Robo-Z 1G), 160.5 (Pander). Median about 121 BPM.

## 3. What the matrix shows (MIX_TEMPO_MATRIX.md, mix_tempo.csv)

- **At equal tempo the order is set by the commands, not the stage.** Faster stages make every character harder by
  the same factor (shorter window), so the ranking at 100 BPM and at 160 BPM is the same.
- **The home-tempo calibration had made slow-song characters the hardest at equal tempo.** Before the correction,
  Heat, Strike and Kelly (home songs 100-114 BPM) had longer level 3 / level 4 / solo commands than Robo-Z Gold;
  Kelly's level 4 went from 5.9 (retail) to 8.9 mean effort, above Robo-Z's 8.2, so on Pander's 160 BPM stage she
  would have out-demanded both specialists.
- **Pander's own lists are moderate.** His mean effort per command is 6.84 (Robo-Z Gold 7.58); his retail reputation
  comes from his 160 BPM song. At equal tempo he ranks in the middle of the roster, in retail as now. Keeping him
  "hardest at equal tempo" would need his lists changed (the user asked to keep them) or most characters shortened
  below retail (the user ruled that out); his difficulty is his song plus Gravity, and he stays hardest on his own
  stage (mix_difficulty.py, home pressure).
- **Heat was already near the top at equal tempo in retail.** His retail level 4 (8.1) is almost Robo-Z Gold's (8.2);
  he felt easier because his song is 114 BPM.

## 4. Options

| Option | What | For | Against | Verdict |
|---|---|---|---|---|
| A. Fixed lists balanced across the roster | One list per character, tuned at equal tempo against the whole stage roster | Memorisation, identity, no engine change, matches how the game works | Fast stages stay harder for everyone (intended) | **Chosen** |
| B. Predetermined tempo variants | Shorter or longer versions chosen by stage tempo | More even physical demand | A move changes with the stage (breaks mastery); every overlay needs 2-3 list sets (the list regions hold 4-304 free bytes); a stage-aware list lookup in the native judge | Not justified: the matrix shows a uniform tempo factor, not a stage-specific defect |
| C. Dynamic adjustment | The game trims or extends commands at run time | Fine control | Unreadable and unpredictable; changes the native judge and the CPU; competitive inconsistency | Rejected |

## 5. The correction (tools/combat/mix_middle.py, 2026-11-21)

- Difficulty is compared at equal tempo. For every level (L0-L4, Just routes, solo groups) the **ceiling** is 95% of
  the higher of Pander's and Robo-Z Gold's mean effort for that level.
- A level above its ceiling takes back retail commands (largest effort drop first), never going below its own
  retail effort; the middle-ground step toward 2026-11-19 is only taken while the level stays under the ceiling.
- The home-tempo cap of the 1st Groove versions (added earlier on 2026-11-21) is gone; they vary their counterpart's
  lists, which are within the ceiling.
- Not a broad rewrite: every command is still one of its three vetted versions (retail, 2026-11-20, 2026-11-19);
  Pander and Robo-Z Gold are unchanged; the early levels keep the middle-ground rules.

Results (mean effort per command; ceiling 95% of max(Pander, Robo-Z Gold)): Kelly L4 8.9 -> 7.7, Strike L4 9.1 -> 7.8,
Heat L4 9.6 -> 8.1 (his retail value), Bi-O L4 8.8 -> 7.6, Columbo L4 8.6 -> 7.8. Frida's L4 (7.92) stays 0.13 above
(no retail list; her 2026-11-20 version is the lowest available). Commands changed from retail after the correction:
see the chart (`changed`) and MIX_MOVE_LIST.md. Across the stage roster Robo-Z Gold and Robo-Z (1G) are now the two
hardest at equal tempo; Pander stays hardest at home.

## 6. Verification

- Unit: test_mix_lists (shape, retail inside, no shared lists per id, early levels, Pander and Robo-Z hardest at home,
  both generators deterministic), test_pad_judge_decomp (differential + heavy preliminaries).
- Runtime: window_probe.py (section 1), and cold-boot Mix matches with the balance harness on image 327AF71C (scripted
  perfect P1, idle P2; harness_data runs 20261121T180242Z_a32d906d, ..._3e2cf920, ..._d14ace6b):
  - Kelly on Pander's stage 6 (160.5 BPM), the longest lists on the fastest song: 148 of 148 offered commands completed,
    all Just, no miss.
  - Pander on Kelly's stage 4 (100.3 BPM) and Kelly at home on stage 4: 82 of 82 completed in both (one bar at the
    section change at 47% offers no command, so nothing is judged there).
  - These prove the lists are executable inside every stage's window by the real judge; the scripted player is
    machine-fast, so they say nothing about human difficulty (that is the model's and, later, players' job).
- Gate: the build with these lists passed the port gate (945 tests) with 24 effect-module copies tag-checked.

## 7. Limitations

- Completion figures are a model; no player data. The matrix's tempo factor is uniform by construction of that model
  (it ignores reading load at speed); real players may find fast stages harder than modelled.
- Effort weights (turns 0.5, hand switches 0.7, face switches 0.4, repeats -0.3) are judgement, not measured.
- Pander's equal-tempo rank is a property of his retail lists, kept by user decision.
