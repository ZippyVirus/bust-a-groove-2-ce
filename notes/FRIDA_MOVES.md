# Frida's dance commands: Bust a Groove 1 → Bust a Groove 2

2026-10-25 correction: the BAG2 section labels below are reversed. IDs1..42
are selected in both-dancer sections; IDs50..80 are solo special commands.
The HUD has separate per-side rows. Just Command timing selects branches
within the normal-command chain. See `notes/CPU_AND_COMMAND_SELECTION.md`
for the live-code trace; retain the command strings below as port data.

Generated 2026-10-17 from her BAG1 data (USA `SCUS_942.63`) by the conversion in `tools/build_frida_model.py`
(`frida_commands`). Raw data and extraction scripts: `notes/frida_port_research/commands/`.

Symbols: ↑ → ↓ ← directions, ○ × △ □ buttons. A command is entered left to right; the last button lands on the beat.

## 1. How BAG1 does it

- **Two kinds of section.** In a BAG1 song, a *both dance* section (chart type 0) has both players entering commands at the
  same time, each on their own line. A *solo* section (type 1/2) gives one player the floor.
- **Both-dance commands are shared by every character.** They come from one 35-move tree in the exe (moves table `0x80056708`).
  - Each measure you move one row down the tree.
  - Your groove gauge decides how far right (harder) you may go.
  - Row 7 holds the finishers. After a finisher the tree starts again at row 0.
- **Solo commands are Frida's own.** She has 3 chains of 4 moves (table `0x800568E0`). A chain must start at step 0 and go in order.
- **There is no EASY/MIX option in BAG1.** Every command ends in ○ or ×.

### 1a. Shared tree (all characters, both-dance sections)

Columns run left (easy) to right (hard); the gauge unlocks columns.

| Row | Moves (id: command, score) |
|---|---|
| 0 | 1: ○ (100) |
| 1 | 2: → ○ (200) · 3: × (100) |
| 2 | 4: ↑ ↑ ○ (300) · 5: ← ○ (100) · 6: → × (100) |
| 3 | 7: ↑ → ○ (400) · 8: ↑ ↑ × (300) · 9: ↓ ○ (200) · 10: ↓ × (100) |
| 4 | 11: ↑ ↑ ↑ ○ (500) · 12: ← → ○ (400) · 13: ← → × (300) · 14: ↓ ↓ ○ (200) · 15: ↑ × (100) |
| 5 | 16: ↑ ↓ ← → ○ (1000) · 17: ← ← ← ○ (900) · 18: ↓ ↓ ↓ ○ (600) · 19: ↓ → × (300) · 20: → → ○ (200) · 21: → → × (100) |
| 6 | 22: ↓ ↓ → ← ← ○ (1100) · 23: ↓ ↑ ↓ ↑ ○ (1000) · 24: → ↑ → ○ (900) · 25: ↓ ↑ ↓ ○ (700) · 26: ↓ ↓ ↓ × (400) · 27: ← ← ○ (300) · 28: ↓ ↓ × (200) |
| 7 (finishers) | 29: ↓ ← → ↑ ← × (1251) · 30: ← ← ↑ → → ○ (1100) · 31: ↑ ↓ ↑ ↓ ○ (1100) · 32: ← → ← ○ (1000) · 33: ↑ ↓ ↑ × (700) · 34: → → → ○ (500) · 35: ↑ → × (300) |

### 1b. Frida's solo chains (her own moves)

| Chain | Step 0 | Step 1 | Step 2 | Step 3 |
|---|---|---|---|---|
| A | ↑ ↓ ↑ ○ (50) | → ← → × (100) | ↓ ← ↑ ○ (2000) | ↑ → ↓ × (2500) |
| B | ↑ ↑ ○ (300) | → ← ○ (600) | ↓ ↓ ↓ ○ (900) | ↑ ↑ ↓ × (1200) |
| C | ← × (100) | → → × (300) | ↑ → × (500) | ← → × (700) |

## 2. How BAG2 does it: one line

- **BAG2 shows a single command line, and the players take turns.** P1's line, then P2's. In *both dance* sections
  (chart type 3) both players use the same line at once.
- **Every character has their own command lists**, stored in their code overlay. There is no shared tree.
- **Ids 1-42** are the per-turn commands. They are grouped by level, starting at ids 1, 5, 11, 17 and 23 (exe `0x8004ED8C`).
  The game steps through them as you keep hitting.
- **Ids 50-80** are the both-dance commands, in three groups:
  - singles 50-52;
  - pairs 53-64;
  - chains of four 65-80.
- **Each list exists in three command modes**, picked on character select:
  - **NORMAL**: ○/× endings;
  - **MIX**: adds △ and □ endings;
  - **EASY**: directions only.
- **Storage:** BAG2 keeps each list as 16-bit pad masks, last input first, ending in 0.

## 3. How Frida's moves were fitted to the single line

1. **One line instead of two.** BAG2 has no shared tree, so all 35 shared BAG1 moves become *her* per-turn moves.
   They are ordered by length, so difficulty still rises with the level, as Heat's lists do.
   - Seven of her 3-4-input solo moves fill the remaining 7 of the 42 slots, placed by length (ids 20, 27-29, 32-34).
2. **Solo chains → both-dance chains.** BAG2's both-dance groups are built from her solo chains A, B and C:
   - singles 50-52 = the first step of each chain;
   - pairs = consecutive steps of a chain;
   - chains of four 65-76 = chains A, B and C in order;
   - 77-80 = four BAG1 finishers.
3. **Encoding:** each BAG1 byte list (count, codes first-input-first, 0xFF) is reversed and remapped to BAG2 masks
   (↑ `0x1000`, → `0x2000`, ↓ `0x4000`, ← `0x8000`, ○ `0x20`, × `0x40`), ending in 0.
4. **The three modes:**
   - **NORMAL** is the converted BAG1 command, unchanged.
   - **MIX** keeps her directions and takes the final button Heat uses for that id. That button is often △ or □, which BAG1 never used.
   - **EASY** keeps only her directions. Where the BAG1 command is a single button (○ or ×), Heat's EASY command for that id is used instead.
5. **Length:**
   - BAG1 commands are at most 6 inputs; BAG2's top levels go to 7.
   - Her highest levels are about one input shorter than Heat's.
   - Her low levels start easier: a lone ○ at id 1.
6. **Where the commands go in the game:**
   - They are written into her cloned code overlay (Heat's old hand-handler space).
   - Her per-mode command tables (one for P1, one for P2) are repointed to them.
   - Heat's own overlay is not touched.

## 4. The result: Frida's BAG2 command lists

| BAG2 id | from BAG1 | NORMAL | MIX | EASY |
|---|---|---|---|---|
| 1 | shared 1 | ○ | □ | ↑ |
| 2 | shared 2 | → ○ | → □ | → |
| 3 | shared 5 | ← ○ | ← △ | ← |
| 4 | shared 8 | ↑ ↑ × | ↑ ↑ ○ | ↑ ↑ |
| 5 | shared 3 | × | ○ | ↓ |
| 6 | shared 6 | → × | → △ | → |
| 7 | shared 9 | ↓ ○ | ↓ × | ↓ |
| 8 | shared 12 | ← → ○ | ← → □ | ← → |
| 9 | shared 13 | ← → × | ← → ○ | ← → |
| 10 | shared 14 | ↓ ↓ ○ | ↓ ↓ × | ↓ ↓ |
| 11 | shared 10 | ↓ × | ↓ △ | ↓ |
| 12 | shared 15 | ↑ × | ↑ ○ | ↑ |
| 13 | shared 19 | ↓ → × | ↓ → △ | ↓ → |
| 14 | shared 20 | → → ○ | → → □ | → → |
| 15 | shared 21 | → → × | → → × | → → |
| 16 | shared 27 | ← ← ○ | ← ← □ | ← ← |
| 17 | shared 4 | ↑ ↑ ○ | ↑ ↑ × | ↑ ↑ |
| 18 | shared 7 | ↑ → ○ | ↑ → △ | ↑ → |
| 19 | shared 28 | ↓ ↓ × | ↓ ↓ × | ↓ ↓ |
| 20 | solo 61 | → ← ○ | → ← ○ | → ← |
| 21 | shared 24 | → ↑ → ○ | → ↑ → × | → ↑ → |
| 22 | shared 25 | ↓ ↑ ↓ ○ | ↓ ↑ ↓ △ | ↓ ↑ ↓ |
| 23 | shared 35 | ↑ → × | ↑ → △ | ↑ → |
| 24 | shared 11 | ↑ ↑ ↑ ○ | ↑ ↑ ↑ × | ↑ ↑ ↑ |
| 25 | shared 17 | ← ← ← ○ | ← ← ← □ | ← ← ← |
| 26 | shared 26 | ↓ ↓ ↓ × | ↓ ↓ ↓ △ | ↓ ↓ ↓ |
| 27 | solo 50 | ↑ ↓ ↑ ○ | ↑ ↓ ↑ × | ↑ ↓ ↑ |
| 28 | solo 51 | → ← → × | → ← → △ | → ← → |
| 29 | solo 52 | ↓ ← ↑ ○ | ↓ ← ↑ ○ | ↓ ← ↑ |
| 30 | shared 33 | ↑ ↓ ↑ × | ↑ ↓ ↑ □ | ↑ ↓ ↑ |
| 31 | shared 18 | ↓ ↓ ↓ ○ | ↓ ↓ ↓ □ | ↓ ↓ ↓ |
| 32 | solo 53 | ↑ → ↓ × | ↑ → ↓ △ | ↑ → ↓ |
| 33 | solo 62 | ↓ ↓ ↓ ○ | ↓ ↓ ↓ □ | ↓ ↓ ↓ |
| 34 | solo 63 | ↑ ↑ ↓ × | ↑ ↑ ↓ × | ↑ ↑ ↓ |
| 35 | shared 34 | → → → ○ | → → → △ | → → → |
| 36 | shared 16 | ↑ ↓ ← → ○ | ↑ ↓ ← → ○ | ↑ ↓ ← → |
| 37 | shared 32 | ← → ← ○ | ← → ← □ | ← → ← |
| 38 | shared 23 | ↓ ↑ ↓ ↑ ○ | ↓ ↑ ↓ ↑ △ | ↓ ↑ ↓ ↑ |
| 39 | shared 31 | ↑ ↓ ↑ ↓ ○ | ↑ ↓ ↑ ↓ △ | ↑ ↓ ↑ ↓ |
| 40 | shared 22 | ↓ ↓ → ← ← ○ | ↓ ↓ → ← ← ○ | ↓ ↓ → ← ← |
| 41 | shared 29 | ↓ ← → ↑ ← × | ↓ ← → ↑ ← ○ | ↓ ← → ↑ ← |
| 42 | shared 30 | ← ← ↑ → → ○ | ← ← ↑ → → ○ | ← ← ↑ → → |
| 50 | solo 50 | ↑ ↓ ↑ ○ | ↑ ↓ ↑ × | ↑ ↓ ↑ |
| 51 | solo 60 | ↑ ↑ ○ | ↑ ↑ △ | ↑ ↑ |
| 52 | solo 70 | ← × | ← ○ | ← |
| 53 | solo 52 | ↓ ← ↑ ○ | ↓ ← ↑ □ | ↓ ← ↑ |
| 54 | solo 53 | ↑ → ↓ × | ↑ → ↓ ○ | ↑ → ↓ |
| 55 | solo 50 | ↑ ↓ ↑ ○ | ↑ ↓ ↑ □ | ↑ ↓ ↑ |
| 56 | solo 51 | → ← → × | → ← → ○ | → ← → |
| 57 | solo 62 | ↓ ↓ ↓ ○ | ↓ ↓ ↓ ○ | ↓ ↓ ↓ |
| 58 | solo 63 | ↑ ↑ ↓ × | ↑ ↑ ↓ △ | ↑ ↑ ↓ |
| 59 | solo 60 | ↑ ↑ ○ | ↑ ↑ ○ | ↑ ↑ |
| 60 | solo 61 | → ← ○ | → ← □ | → ← |
| 61 | solo 72 | ↑ → × | ↑ → △ | ↑ → |
| 62 | solo 73 | ← → × | ← → × | ← → |
| 63 | solo 70 | ← × | ← ○ | ← |
| 64 | solo 71 | → → × | → → □ | → → |
| 65 | solo 50 | ↑ ↓ ↑ ○ | ↑ ↓ ↑ ○ | ↑ ↓ ↑ |
| 66 | solo 51 | → ← → × | → ← → × | → ← → |
| 67 | solo 52 | ↓ ← ↑ ○ | ↓ ← ↑ △ | ↓ ← ↑ |
| 68 | solo 53 | ↑ → ↓ × | ↑ → ↓ ○ | ↑ → ↓ |
| 69 | solo 60 | ↑ ↑ ○ | ↑ ↑ × | ↑ ↑ |
| 70 | solo 61 | → ← ○ | → ← △ | → ← |
| 71 | solo 62 | ↓ ↓ ↓ ○ | ↓ ↓ ↓ □ | ↓ ↓ ↓ |
| 72 | solo 63 | ↑ ↑ ↓ × | ↑ ↑ ↓ ○ | ↑ ↑ ↓ |
| 73 | solo 70 | ← × | ← ○ | ← |
| 74 | solo 71 | → → × | → → △ | → → |
| 75 | solo 72 | ↑ → × | ↑ → ○ | ↑ → |
| 76 | solo 73 | ← → × | ← → △ | ← → |
| 77 | shared 35 | ↑ → × | ↑ → □ | ↑ → |
| 78 | shared 33 | ↑ ↓ ↑ × | ↑ ↓ ↑ × | ↑ ↓ ↑ |
| 79 | shared 32 | ← → ← ○ | ← → ← ○ | ← → ← |
| 80 | shared 34 | → → → ○ | → → → △ | → → → |

Source column:
- `shared n` = BAG1 shared-tree id n (section 1a). 77-80 are the finishers 35, 33, 32 and 34.
- `solo n` = her BAG1 solo move with result id n: chain A = 50-53, B = 60-63, C = 70-73, the last digit being the step (section 1b).

Testing status is in `notes/FRIDA_PORT_RESEARCH.md`.

## 2026-10-28: NORMAL ids 1-42 = BAG1's branching tree (shipped)

User decision: BAG1's two successors of each both-dance move map to BAG2's Just branch, the easier
(same column) to the no-Just path and the harder (next column) to the Just path. BAG2 id (tier t,
position p) from Cmd_BothTurnPairTable 8009EC98 takes BAG1 move (row p, column min(t, p, 6)).
Code: tools/bag1_commands.py (all ports), applied to Frida's four Studio programs by
tools/frida_tree_commands.py (Ghidra edits; the generator baseline is unchanged). Hamm (Heat's lists
until now) uses tools/bag1_command_edits.py, Pinky (Kelly's lists) the C asset
decomp/pinky/assets/pinky_commands.c. Runtime: a Frida input match showed ids 1-20 exactly as the
tree; Just branches not exercised by the harness. Gate: tools/test_port_identity.py.
