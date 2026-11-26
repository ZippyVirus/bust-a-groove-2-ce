# Mix command audit and list proposal (combat rebalance Phase 3, steps 24 and 25)

2026-11-19. **Superseded the same day.** The user asked for a broader rebalance instead ("characters that are not
Robo-Z or Pander have way easier mix mode commands"). It is built and documented in `MIX_REBALANCE.md`
and `mix_chart.html`. The audit below is still the "before" record (`mix_audit_before.csv`); Proposal A and
Question B were not applied as written.

## The audit (step 24)

`python tools/bag2_moves.py --source BAG2_build/tests/combat-rebalance/files --audit notes/combat_rebalance_20261117`
writes:

- `mix_audit.csv`: one row for each character, mode, command id and distinct list (6,789 rows). Columns:
  - the inputs, steps, preliminary steps and level;
  - face-button counts and share, adjacent repeats and the longest run;
  - the song's BPM and its source, inputs per second, frames per preliminary input (plan 10.3: 3 beats - 15 frames);
  - the tempo cap (7 steps up to 140 BPM, 6 up to 165, 5 above) and whether the list is over it.
- `mix_audit_summary.csv`: one row per character and mode (93).

It covers 31 characters in all three modes and all 73 ids:

- the 18 retail ids, in both costumes and from both sides;
- Frida and Hamm, who are Heat's costumes 2 to 5 here;
- Pinky, Gas-O, Heat/Strike (BAG1) and the seven roster ports.

The reader (`tools/bag2_moves.py`) had failed on CE builds since the relink moved the tables. It now handles:

- the moved command tables (8005E970 / 8005ECD0) and overlay rows (8005F210);
- entries with several code overlays;
- roster ports, which dance with their template's tables.

Tempos are decoded from each song's chart header (BPM = 3600 x beats / frames):

- retail stages from the retail chart table;
- secret characters from their aliased stage;
- each port from its own stage overlay.

Tests: `tools/test_bag2_moves.py` (8 OK).

## What the audit shows

1. **All costume and side copies are identical** for every character, mode and id.
2. **Tempo cap: only Pander is over it.** He has nine 7-step Mix commands at 160 BPM, which the plan keeps
   as his identity. Robo-Z's 38 seven-step Mix commands are at 140 BPM, within the cap. No other list exceeds it.
3. **Four retail Mix lists are arrows plus one final button**: Heat, Hiro, Bi-O and McLoad (both-dancer
   commands). At levels 2 to 4, 0 to 4% of their preliminary steps are face buttons. In Strike, Comet,
   Kitty-N, Columbo and Michael Doi it is 24 to 53%. Tsutomu has 4 to 5% at levels 2 to 4. Kelly falls from
   25% at level 2 to 7% at level 4. Frida's Mix is her directions plus Heat's final button: 0%.
4. **No character has a fixed face "button pair".** Retail characters that use face buttons mid-command use all
   four. What they keep is a pattern: Strike alternates (U T U T), Comet doubles (L L O O), Kitty-N opens with one.
5. **The BAG1-tree ports have very easy Mix lists.** Hamm, Pinky, Gas-O and Burger Dog:
   - their Mix lists are their BAG1 move tree with the template's final button;
   - 14 to 22 of their 73 Mix lists equal their Normal lists;
   - each has 6 single-button commands, some at level 4 (Hamm id 23 is just Triangle);
   - level 4 averages 4.2 steps against 4.5 to 7.0 for retail characters (most 5.0 to 6.0).
6. The 1G variants (Heat, Hiro, Kelly, Shorty, Kitty-N, Capoeira and Robo-Z (BAG1)) carry their counterpart's
   Mix lists, as decided on 2026-11-11.

## Proposal A: face buttons for the arrows-only Mix lists

These rules come from plan 10.3, "raise the floor, keep the shape":

- **Only Mix changes, only at levels 2 to 4** (ids 11 to 42). Normal, Easy, solo commands (ids 50 to 80) and
  levels 0 and 1 stay as they are.
- **Lengths stay the same.** Some arrow steps become face buttons, so tempo, the CPU's timing tables (2 to 7
  steps) and the 7-icon HUD row are unaffected.
- **How many:** one face step at levels 2 and 3, and two at level 4 when the command has 4 or more
  preliminary steps.
- **The final button is unchanged**, and the face step next to it never repeats it.
- **Each character gets its own pair of buttons and its own placement.** No proposed list equals another
  character's list for the same id (checked).

| Character | Buttons | Placement | Example (old -> new) | Preliminary face share L2 / L3 / L4, now -> proposed |
| --- | --- | --- | --- | --- |
| Heat | Triangle, Circle | right before the final | 30: L R L R L S -> L R L O T S | 0 / 0 / 3% -> 33 / 29 / 45% |
| Hiro | Circle, Square | opening the move | 42: U U U R L R T -> S O U R L R T | 0 / 0 / 3% -> 33 / 29 / 45% |
| Bi-O | Triangle, Cross | in the middle | 42: D R U L D R O -> D R X T D R O | 0 / 0 / 0% -> 30 / 27 / 44% |
| McLoad | Circle, Cross | alternating with arrows, like his solos | 30: D U U U U O -> D O U X U O | 0 / 0 / 4% -> 29 / 26 / 42% |
| Frida | Cross, Square | right before the final | 42: L L U R R O -> L L U S X O | 0 / 0 / 0% -> 60 / 43 / 38% |
| Tsutomu | Square, Triangle | opening; levels 3 and 4 only | 23: R R D R S -> S T D R S | 5 / 4 / 4% -> 5 / 29 / 46% |
| Kelly | Cross, Triangle | in the middle; levels 3 and 4 only | 42: L R U U D D S -> L R T X D D S | 25 / 16 / 7% -> 25 / 47 / 49% |

For comparison, the retail characters that already mix face buttons in: Strike 33 / 33 / 38%, Comet
33 / 30 / 39%, Columbo 39 / 37 / 53%. The pairs come from each character's own rare face steps where it has
any (Heat T and O, Hiro O and S, Bi-O T, McLoad O and X). The rest are chosen to differ.

The complete table is in `mix_proposal.csv`: 212 commands, with the old and new list for each. It is
regenerated by `python tools/combat/mix_proposal.py`, which changes no game file.

**1G variants:** Heat, Hiro and Kelly (BAG1) inherit their counterpart's Mix lists, so they would follow.
Whether their port build picks up the edited counterpart lists automatically has to be checked when the
change is applied.

## Question B: the BAG1-tree ports

This applies to Hamm, Pinky, Gas-O, Burger Dog and, through her directions, Frida. Their Mix lists are short
and include single-button commands at level 4. The options:

1. **Leave them.** Their commands are their BAG1 move tree, which is their identity.
2. **Proposal A's rule only.** Face buttons in preliminary steps. Single-button commands stay single.
3. **A's rule plus one more step.** Mix commands at levels 2 to 4 that have 0 or 1 preliminary steps get one
   more step from the move's own BAG1 directions, so no level-2+ Mix command is a lone button. This is the
   only option that changes lengths. It stays within the tempo cap: all of them are at 110 to 140 BPM.

## After approval (step 26)

- **Native characters:** apply through the Move Studio pipeline (`tools/bag2_moves.py` catalog, Studio
  edits of each character program; `frida_tree_commands.py` shows the pattern).
- **Ports:** apply through `tools/bag1_commands.py` / each port's `install_commands`. Then run the gates:
  - `test_port_identity.py`;
  - `check_port_compatibility.py` (through `ce_build.py`).
- **Checks:**
  - the audit rerun;
  - the CPU completes every changed list;
  - a Mix-mode match per changed character, run in the balance harness.
