# Groove-bar lottery tuning (2026-11-21, amendment s4)

Goal from the amendment: the draw happens **more often than vanilla, never guaranteed**, in about **60 to 75%** of
representative matches, as a result of play (no random gate at match start), with **no late shortcut**, and the
**8-bar prize must be able to complete**.

## Result

| | Vanilla (CLASSIC) | REBALANCE before (full bar, 1/2/3) | **REBALANCE now** |
|---|---|---|---|
| Matches with a lottery / draw | 7 of 20 (35%) | 11 of 20 (55%) | **13 of 20 (65%)** |
| Double bars paid at all | 4 of 20 (20%) | 9 | 13 |
| Whole 8-bar prize (32+ beats left at pay) | 2 of 20 (two paid at 93% / 97% of the song) | 7 | **13** |
| Mean song position of the draw | 84% (the four paid) | 68% | 51% |
| Chance the points leader wins the draw | n/a | 0.79 | 0.75 |
| Expected lead changes from the prize (sum over draws) | n/a | 1.33 | 2.83 |

By match type (new rule): player vs player 6 of 8, player vs CPU 6 of 9, CPU vs CPU 1 of 3.

**The rule now** (`tools/combat/combat_tuning.json` `groove`, `lamp_meter.c` `groove_frame`):
- COOL lights **2** lamps, CHILLIN' **3**, FREEZE **4** (were 1/2/3). The gradient stays, and one streak to FREEZE
  fills the bar.
- The draw opens on **5 or more lit lamps** (two words from one or both players), once the song is **40%** through,
  and only while **48 or more beats** are left. After that cutoff no draw can open, so a song can end without one.
- The late shortcut (3 lamps from 65%) stays off (`deadline_lamps` 0).
- Matches with fewer than two words before the cutoff get no draw: here, both beginner pairs and the CPU 40 and
  80 pairs.

## Method

- `runtime/lottery_batch.py` (sets 1 and 2) runs 20 scenarios, each twice from a cold boot on image
  `combat-rebalance-b`:
  - a REBALANCE **trace** run with the draw disabled (`--open-lamps 10`), so the bar's whole history is recorded;
  - a **CLASSIC** run, the retail lottery, as the vanilla baseline.
- Scenarios: scripted profiles (expert, accurate, good, beginner) against each other, scripted players against the
  CPU at 40/80/100 (the 1P case), and CPU pairs. They cover 18 characters and 15 stages. Run ids are in
  `runtime/lottery_runs.txt`.
- `runtime/lottery_sim.py` rebuilds each trace's bar from the run's own streak words and heavy knocks, with
  `lamp_meter.c`'s rules. Under the built values (1/2/3), the rebuilt bar equals the recorded one within 0 to 8
  frames (letter-flight lag measured per run). It then replays any (values, open lamps, earliest, beats left) rule.
  - The words are play and don't depend on the bar, because the trace runs never draw.
  - Shared with `runtime/lottery_rules.py`: the payment check (the first shared section with 8+ beats left, after
    150 roulette frames), the full prize (32+ beats left at payment), each side's chance (lamp share), and the
    expected lead changes (the chance that the winner's own next 8 bars, counted again, change the final leader).
- `lottery_rules.py` also reads the CLASSIC runs. A lottery means `g_LampMatchPlayers` was set; "paid" means bonus
  bars appeared.
- Outputs: `runtime/lottery_rules_20261121.json` and `runtime/lottery_sim_20261121.json`.

**Rules compared** (20 traces; whole table in `lottery_sim_20261121.json`):

| Values | Open lamps | Left beats | Draws | Full prize | Leader wins |
|---|---|---|---|---|---|
| 1/2/3 | 9 (before, no cutoff) | 0 | 11 | 7 | 0.79 |
| 1/2/3 | 7 | 48 | 9 | 9 | 0.80 |
| 2/2/3 | 6 | 48 | 12 | 11 | 0.73 |
| 2/3/4 | 9 | 48 | 9 | 9 | 0.85 |
| 2/3/4 | 6 | 48 | 12 | 11 | 0.73 |
| **2/3/4** | **5** | **48** | **13** | **13** | **0.75** |
| 2/3/4 | 5 | 40 | 14 | 14 | 0.77 |
| 2/3/4 | 4 | 48 | 16 | 16 | 0.67 |
| 3/3/3 | 6 | 48 | 16 | 16 | 0.68 |

- Values 1/2/3 cannot reach the target under any lamp count: most words are COOL, and few streaks reach FREEZE.
- 4 lamps (16 of 20, 80%) is over the target band.
- 40 beats left gives one more draw, but less margin for the wait for a shared section.

## Per run (new rule; vanilla from the paired CLASSIC run)

| Scenario (CPU levels) | Words | Knocks | New rule: draw at, lamps P1:P2, P(leader), beats left at pay | Vanilla |
|---|---|---|---|---|
| expert vs expert | 17 | 0 | 45%, 2:4, 0.67, 150 | none |
| accurate vs accurate | 20 | 0 | 40%, 9:0, 1.0, 128 | none |
| accurate vs good | 15 | 0 | 49%, 6:2, 0.75, 80 | 82%, paid |
| good vs good | 14 | 0 | 40%, 4:4, 0.5, 164 | none |
| good vs beginner | 6 | 0 | none | none |
| beginner vs beginner | 1 | 0 | none | none |
| accurate vs beginner | 4 | 0 | 67%, 7:0, 1.0, 58 | none |
| CPU 40 vs CPU 40 | 3 | 0 | none | 88%, not paid |
| CPU 80 vs CPU 80 | 3 | 0 | none | after the song, not paid |
| CPU 100 vs CPU 100 | 11 | 1 | 49%, 4:2, 0.67, 118 | none |
| accurate vs CPU 40 | 12 | 1 | 43%, 7:0, 1.0, 169 | 69%, paid |
| accurate vs CPU 80 | 5 | 1 | 71%, 1:4, 0.8, 73 | none |
| accurate vs CPU 100 | 17 | 1 | 40%, 3:2, 0.4, 213 | 90%, paid |
| good vs CPU 40 | 7 | 0 | none | none |
| good vs CPU 80 | 7 | 1 | 65%, 1:4, 0.8, 64 | none |
| good vs CPU 100 | 7 | 1 | 56%, 1:5, 0.83, 102 | 96%, paid |
| beginner vs CPU 40 | 1 | 0 | none | none |
| beginner vs CPU 80 | 3 | 0 | none | none |
| good vs good (set 2) | 9 | 0 | 59%, 4:2, 0.67, 56 | none |
| expert vs CPU 80 | 14 | 0 | 40%, 4:2, 0.67, 158 | none |

(The vanilla good vs good in set 1 matched after the song ended, not paid.)

## Limits

- 20 pairs is a small sample: one run more or less moves the rate by 5 points. The 65% is a first experimental
  tuning, as the amendment asks; `open_lamps` is a data byte (`CE_GrooveOpenLamps`), so it can be retuned without
  moving code.
- The replay keeps each run's streaks fixed. With the draw live, players' behaviour (and the CPU's lamp-driven
  heavy preference, `Groove_HeavyLevel`) could change the knocks slightly.
- Scripted profiles approximate human skill tiers; no human play was measured.
- The 13 draws were simulated from real bar histories. The built image's runtime check is recorded in HANDOFF.md.
