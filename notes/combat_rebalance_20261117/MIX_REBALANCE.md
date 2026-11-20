# Mix command rebalance (combat rebalance Phase 3, 2026-11-19)

The user's request, 2026-11-19:

- "characters that are not Robo-Z or Pander have way easier mix mode commands": balance them out;
- slightly balance the button-to-arrow ratio where a character is lopsided;
- keep each character's command-bar personality;
- make up Mix lists for Frida, Hamm, Pinky and Gas-O, who have none of their own;
- the 1st Groove ports inherit their BAG2 counterpart's rebalanced lists;
- document the changes in a BAG2 magazine flowchart style.

**The chart:** `mix_chart.html`, published as https://claude.ai/artifact/WNAP8NhQY3J5U1A948dyGn (private until
shared). For each character it shows every Mix command as BAG2 chains them, with the old command under each one
that changed.

## How the lists were made (`tools/combat/mix_rebalance.py`)

- **Reference pace:** Robo-Z's and Pander's Mix pace, in inputs per second at their own song tempo, per level and
  solo group (levels 0-4 ≈ 1.9 / 2.6 / 2.8 / 3.4 / 4.1). Both stay as they are.
- **Target:** every other character moves to 85% of that pace at its own tempo, capped at 7 steps up to 140 BPM and
  6 up to 165. Capoeira gets 77%, the most his program's list space holds.
- **Commands only grow:** at most +2 steps (+3 for the four new ones). The shortest commands of a level grow
  first, so single-button commands at higher levels are gone.
- **Personality:** every original command stays inside its new version, and its final button is kept.
  - Inserted arrows follow the character's own habit between adjacent arrows (repeat, mirror, turn).
  - Inserted buttons follow the character's own favourite buttons and where it puts them.
  - Characters with no button habit get a declared pair and placement:
    - Heat: T and O, just before the final;
    - Hiro: O and S, opening the move;
    - Bi-O: T and X, in the middle.
- **Ratio:** each level's share of face buttons among the steps before the final moves into 25-80%, only as far as
  the edge.
  - Arrows-only lists gain some buttons.
  - All-button lists (Capoeira, Sushi Boy's dances, Chichi & Sally, Hustle Kong) gain some arrows, taken from the
    same move's Normal command.
- **The four new lists start from each character's own BAG1 moves:**
  - Frida: a quick tag button leads, inspired by Kitty-N; buttons S and T.
  - Hamm: doubled stomps like Robo-Z's R R O O; buttons O and X.
  - Pinky: arrow and button take turns like Strike's U T U T; buttons T and O.
  - Gas-O: a doubled puff in the middle, after his template Bi-O; buttons T and S.
- **Inheritance:**
  - Burger Dog dances Hamm's new lists, as he dances Hamm's moves in every mode.
  - The 1st Groove versions (Heat, Strike, Kelly, Shorty, Hiro, Kitty-N, Capoeira, Robo-Z) take their counterpart's
    rebalanced lists and vary slightly (user, 2026-11-19, follow-up):
    - 15 of the 73 commands change in one preliminary step;
    - the length and final button stay, so pace and tempo stay the same;
    - the change prefers an arrow from the character's own BAG1 move for that command (e.g. Heat (BAG1)
      4: R R T O -> R D T O); otherwise another of the counterpart's face buttons, or two neighbouring steps
      traded.
- **Checks:**
  - no two characters share a list for the same id;
  - the generator is deterministic;
  - every character's Normal + Easy + new Mix lists fit its program's list region.

## Result (Mix mode, `mix_audit_summary_before.csv` -> `mix_audit_summary.csv`)

| Character | BPM | Mean steps | Face-button share | 7-step | 1-step |
| --- | --- | --- | --- | --- | --- |
| Heat | 114 | 4.74 -> 5.93 | 23 -> 38% | 2 -> 26 | 1 -> 0 |
| Strike | 114 | 4.21 -> 5.75 | 50 -> 46% | 0 -> 19 | 1 -> 0 |
| Comet | 125 | 4.51 -> 5.45 | 47 -> 46% | 4 -> 14 | 1 -> 0 |
| Tsutomu | 130 | 4.68 -> 5.30 | 33 -> 41% | 3 -> 7 | 0 -> 0 |
| Kelly | 100 | 4.30 -> 6.08 | 32 -> 38% | 3 -> 30 | 1 -> 0 |
| Shorty | 120 | 4.26 -> 5.67 | 67 -> 65% | 4 -> 19 | 2 -> 0 |
| Pander (reference) | 160 | 4.89 | 52% | 9 | 0 |
| Kitty-N | 132 | 4.33 -> 5.18 | 46 -> 44% | 0 -> 5 | 1 -> 0 |
| Hiro | 123 | 4.75 -> 5.58 | 22 -> 39% | 1 -> 15 | 0 -> 0 |
| Bi-O | 130 | 4.73 -> 5.25 | 22 -> 40% | 1 -> 7 | 1 -> 0 |
| Capoeira | 123 | 3.51 -> 5.03 | 100 -> 84% | 0 -> 3 | 2 -> 0 |
| Robo-Z Gold (reference) | 140 | 5.90 | 58% | 38 | 0 |
| Columbo | 120 | 4.34 -> 5.64 | 62 -> 59% | 2 -> 17 | 2 -> 0 |
| Sushi Boy | 125 | 4.73 -> 5.48 | 74 -> 65% | 10 -> 16 | 1 -> 0 |
| Chichi & Sally | 123 | 4.67 -> 5.51 | 82 -> 72% | 8 -> 16 | 2 -> 0 |
| Michael Doi | 132 | 4.04 -> 5.18 | 57 -> 54% | 2 -> 6 | 4 -> 0 |
| McLoad | 100 | 4.67 -> 6.04 | 47 -> 55% | 8 -> 35 | 2 -> 0 |
| Hustle Kong | 123 | 4.16 -> 5.49 | 88 -> 76% | 0 -> 15 | 2 -> 1 |
| Frida (new) | 120 | 3.45 -> 5.56 | 29 -> 38% | 0 -> 15 | 2 -> 0 |
| Hamm (new) | 110 | 3.41 -> 5.88 | 29 -> 38% | 0 -> 23 | 6 -> 0 |
| Pinky (new) | 120 | 3.30 -> 5.60 | 30 -> 38% | 0 -> 15 | 6 -> 0 |
| Gas-O (new) | 140 | 3.51 -> 4.86 | 29 -> 40% | 0 -> 1 | 6 -> 0 |

The face-button shares here count every step, the final included; the chart's per-level figures count only the
steps before the final. Only Pander is over the tempo cap, as before.

A 1st Groove version dances its counterpart's lists at its own song's tempo, so some are faster than their
counterpart: Heat (BAG1) at 140 BPM, Shorty (BAG1) at 132.

## How they are applied

| Target | How |
| --- | --- |
| The retail characters' programs (4 each; Capoeira 2, his second costume loads the first's), Frida's and Hamm's | `tools/combat/mix_lists.py --offline`: each copy's list region is refilled 2-byte aligned with identical lists shared, and the per-mode tables are repointed. Every reader loads lists as halfwords (pad judge matcher 80011758, HUD row, CPU). Edits are written into this checkout's `patches/ghidra/edits.json`; canonical Studio is untouched. |
| Pinky, Gas-O, Burger Dog and the 1st Groove ports | Their C tables `decomp/<port>/assets/<port>_commands.c` now carry explicit MIX rows. |

**Receipt:** `mix_lists_receipt.json`.

**Studio reconciliation (integration owner):** apply the same plan to canonical Studio, the way
`tools/bag1_command_edits.py --apply` does for Hamm.

## Reviewed gate changes (no invariant removed)

- **`tools/test_port_identity.py` rule 1b:** a 1st Groove version's Mix lists must be its counterpart's as built
  (the rebalanced lists, not retail), varied slightly, on both sides. Per id that means the same length and final
  button, and at most one preliminary step changed (or two neighbouring steps traded). This replaces "exactly
  equal" on the user's instruction that 1st Groove versions may vary slightly. `tools/test_mix_lists.py` pins the
  exact lists.
- **The "BAG2 X is untouched" guards** of the Heat (BAG1), Strike (BAG1), Burger Dog, Kelly (BAG1), Shorty (BAG1)
  and Hiro (BAG1) ports, and the Kitty claw check, now strip exactly this change with `tools/mix_review.unlist`.
  It works like `stage11_view.unview` does for the rider-view patches: the command bytes go back to retail only if
  every Normal and Easy list is retail and every Mix list is the reviewed one. A wrong list or any other byte still
  fails (mutation-checked).
- **`tools/hiro_jp.py`** (JPN smoke on BAG2 Hiro's four overlays) also accepts differences that lie only inside
  Hiro's command lists and tables.

## Evidence (image CRC32 `17E3B0DE`; with the 1st Groove variations `A0851861`, gate 842 OK, built lists checked, VS and 1P cold boots pass, `BAG2_build/tests/combat-rebalance`, port gate 842 OK)

- **Built image:** `tools/test_mix_lists.py` (data checks, and `MixBuild` with `BAG2_MIX_BUILD` set). All 31
  characters' built Mix lists equal `mix_lists.json`, Normal and Easy are unchanged, and every costume and side
  copy agrees.
- **Lists in RAM:** `runtime/mix_probe.py`. In cold-booted VS matches in Mix mode, all 73 Mix lists match for
  Heat, Kitty-N, Capoeira, McLoad, Gas-O and Burger Dog (Hamm's lists). The harness select grid predates the
  roster, so its id 21/22 picks came out as Gas-O and Burger Dog. The lists in RAM were identified by matching all
  73 against every character.
- **Scripted players:** `runtime/mix_harness_results.json`. Accurate-vs-Accurate in Mix mode completed 100% of
  their commands (Just 60-92%), against 100% in Normal mode (Just 64-87%), on three matches: Heat vs Kitty-N,
  Capoeira vs McLoad, Gas-O vs Burger Dog. The harness enters each step like a model player, so this shows the game
  reads and judges the new lists, not how hard they feel to a person.
- **CPU:** `runtime/mix_cpu.py`, Debug Stage Select, both CPU at level 80. In Mix (mode bytes set as the scene
  loads) the CPU completed 89% / 85% of its bars, against 88% / 87% in Normal. Every completed command was a
  rebalanced list (plan 14, Phase 3 row 4).

- **Regression cold boots** (`*_mixreb_results.json`): VS, 1P to CONTINUE and replay, Practice to QUIT, Classic,
  attract demo, pause/RETRY/challenger and the attack matrix all pass.
  - The first matrix run reached 3 outcome kinds where its check wants 4. Which outcomes a run reaches is random;
    the rerun (`matrix_mixreb2`) reached 5.

## Replacing the originals, and keeping them as an option

The rebalanced lists replace the original Mix lists completely, in every character's program and port; no copy of
the originals is kept.

- **BAG1 ports:** in all 13 of them (Frida, Hamm, Pinky, Gas-O, Burger Dog and the eight 1st Groove versions), every
  byte of their list space outside the lists their tables point at is zero, checked on the built image.
- **Robo-Z and Pander** keep their own lists as the reference, still the hardest. The user (2026-11-19): "their
  attack powers can just be stronger to account for that": Pander's and Robo-Z's (Gold and 1G) attack profiles
  move more points (350 / 850 and 350 / 900, generic 250 / 700) at full meter rate (BATTLE.md section 11).
- **COMBAT RULES = CLASSIC** dances the new lists too.

Keeping the originals as a selectable option, measured 2026-11-19:

- **Inside the list space: no room.** Each retail program would need 554-760 bytes more for its original Mix lists
  plus a 292-byte fourth pointer table (73 x 4). Each has 4-304 bytes free, so each copy is 668-978 bytes short.
- **Past the end of each overlay, in its load window (0x7654 bytes per side): room.** After code and bss, the
  changed characters have 3,183 bytes free (Comet) up to 20,831 (Columbo). Robo-Z has 2, but he is not changed.
  tools/hiro_jp.py already grows Hiro's overlays into this space for the JPN smoke code.
- **What an option would take:**
  - a build step that appends each retail character's original Mix lists and table to its 62 overlay copies (bss
    becomes explicit zeros, as hiro_jp does: about 1-7 KB more per copy on the disc);
  - the unused fourth command mode slot of the executable's command rows (cfg 3, zero today) pointing at them;
  - a switch that swaps the Mix pointers to it: a TWEAKS or DEBUG item, or the COMBAT RULES = CLASSIC setting.
- **Not built:** waiting for the user's choice of where the option lives.

## Not covered

- How hard the lists feel to a person (Phase 5 balance testing).
- Pinky, Frida and the 1st Groove versions were not seen in RAM (offline build check only).
- COMBAT RULES = CLASSIC also dances the new Mix lists. The lists are data shared by both rule sets; a
  Classic-only copy would need a second set of lists per character and code to pick it.
