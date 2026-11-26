# Bust a Groove 2 CE: Combat Rebalance Game Design (as of 2026-11-21)

Everything this rebalance changes in how a match plays, in plain language, followed by every character's
Mix mode commands. This describes the test build of the combat rebalance branch. It is not released;
section 10 lists what is built but not yet play-tested.

The game has two rule sets, chosen in Options > DEBUG > COMBAT RULES:

- **REVISED** (the default on this branch): the rules below.
- **CLASSIC**: the original battle rules, unchanged. The Mix mode commands are the new ones in both settings.

## 1. The attack meter

- Each player has one attack meter, shown as **two circles** of 100 points each. You start a match with **one
  circle**.
- You fill it by completing dance commands:
  - Good: 12 points; Just: 18 points;
  - a two-bar move counts double;
  - the 6th, 7th and 8th moves in a row add 4, 6 and 8 points (the COOL / CHILLIN' / FREEZE words).
- Each character fills the meter at their own **rate** (section 6).
- **Comeback help:** a player who is behind fills faster, up to 1.4x when far behind. "Far" scales with the
  song's length.
- During **solos** you fill at half speed.
- Practice mode never fills or spends meter.
- When both circles are full, a soft rising chime plays.

## 2. Attacking

- Press **R1** during a shared section to attack.
- **Light attack:** costs one circle.
- **Heavy attack:** enter every arrow of the offered command, then press R1 instead of its final button. It costs
  two circles and needs a command of 3 or more buttons. With only one circle it becomes a light attack. A heavy
  plays the finisher flash, so your opponent can see it coming.
- Launching with **Just** timing gives 15 points back.
- You cannot attack an opponent who is already knocked down. The JAMMER hint hides while you can't.

## 3. Defending

Against an attack arriving this bar:

| Your answer | Against a light attack | Against a heavy attack |
|---|---|---|
| **R2, Good: Block** | no damage; you glow blue; the attacker gets 25 meter back | as light, but 200 points still go to the attacker |
| **R2, Just: Dodge** | no damage; you gain 10 meter (up to 15 while leading) | same |
| **R1, Good: Counter** | no damage; you lose 250 points, the attacker loses 150; you gain 20 meter | fails: you take the full heavy hit |
| **R1, Just: Reflect (Parry)** | the attack flies back at the attacker with its strength, +100 points each reflect | same |
| no answer, or a miss | hit | hit |
| already knocked down | the attack misses | the attack misses |
| in the second bar of a two-bar move | the attack misses | guard break: half the points, no knockdown, no effect |

The on-screen hints: **DODGE** shows when an attack is coming, with an orange band behind it if the attack is
heavy. **PARRY** stays on screen against a heavy, because a Just R1 (Reflect) still beats it.

## 4. Being hit

- The attacker takes points from you (their **transfer**, section 6).
- **Knockdown:** depending on the attacker you either stagger on one foot (0 turns) or sit out 1 or 2 bars
  after the hit bar (the original game always used 2).
- Only a **heavy** hit hands your next solo to the attacker.
- A **heavy** hit also knocks one of your lamps off the groove bar (section 8).
- Some characters' attacks also put an **effect** on you (section 6). You can carry only one effect at a time: a
  stronger or equal one replaces it, a weaker one is ignored. A small diamond next to your meter shows which effect
  is on you.

## 5. CPU opponents

- CPU players earn meter, groove points and lamps by the same rules as people.
- They attack more often with more meter, and twice as often when far behind. They never attack a downed player.
- They choose heavy attacks more often at higher CPU levels, and twice as often when you own more of the groove
  bar.
- Against a heavy, higher-level CPUs switch from Counter (which fails against a heavy) to Block or Dodge.

## 6. Characters

**Rate** = how fast the meter fills (1.00 is standard). **Knockdown** and **Points** are light / heavy.
A knockdown of 0 is a stagger.

| Character | Rate | Knockdown | Points | Light attack effect | Heavy attack effect |
|---|---|---|---|---|---|
| **Hiro** | 1.10 | 0 / 1 | 250 / 500 | **Siphon:** takes 15% of your next 3 successful moves' points, up to 400 | takes 25% of your next 6, up to 1,200 |
| **Pinky** | 0.95 | 0 / 1 | 150 / 400 | **Curse:** your points drop 10% for 8 judged bars, up to 600; 2 Just moves clear it | 25% for 16 bars, up to 1,500; 4 Justs clear it |
| **Pander** | 0.90 | 1 / 2 | 350 / 850 | **Gravity:** once you are up, your next 2 commands are shown mirrored (the buttons you must press do not change) | your next 2 commands are shown upside down, with no timing feedback |
| **Heat** | 0.95 | 0 / 1 | 250 / 650 | **Heat Haze:** burns 10 of your meter, then you fill 25% slower for 6 bars once you are up | **Overheat:** burns 30, then 35% slower for 8 bars |
| **Gas-O** | 0.95 | 0 / 1 | 200 / 600 | **Toxic Gas:** you fill 40% slower for 6 bars once up; Just moves still fill fully | **Containment:** 60% slower for 8 bars once up |
| **Columbo** | 1.20 | 0 / 1 | 150 / 500 | **Copycat:** copies 20% of your next 4 successful moves' points to Columbo, up to 500; you keep yours | **Imitation:** copies 30% of your next 6, up to 1,200 |
| **Hamm** | 0.95 | 1 / 2 | 300 / 850 | none (simple and strong) | none |
| **Robo-Z Gold** | 0.95 | 1 / 2 | 300 / 950 | none (the strongest heavy) | none |
| **Robo-Z (1G)** | 0.95 | 1 / 2 | 400 / 850 | none (the strongest light) | none |
| **Everyone else** | 1.00 | 0 / 1 | 250 / 700 | none yet (see below) | none yet |

Effects continue into solos: a Siphon, Curse or Copy keeps counting your solo moves, and a drain keeps slowing
your meter. Gravity counts the commands shown, solo rows included.

**Designed, not built yet** (these characters use the standard row for now):

| Character | Light attack | Heavy attack | Planned rate |
|---|---|---|---|
| Shorty | Candy Trap: one marked button you must not press | Cake Crush: 1-turn knockdown, short trap | 1.20 |
| Strike | Foot Trap: one marked forbidden arrow | Suppressing Fire: strong knockdown | 0.90 |
| Burger Dog | Grease Trap: one marked button you must not press | Burger Slam: 1-turn knockdown, short trap | 1.25 |
| Tsutomu | Pop Quiz: a false 4th-beat cue or a forbidden button | Bucket Prank: 1-turn knockdown, stronger trick | 1.20 |
| Frida | Wet Paint: one upcoming input changed (shown to you first) | Wolf Hunt: 1-turn knockdown, larger change | 1.00 |
| Comet, Sushi Boy | Transmutation: your next command replaced by another valid one | Transformation: a longer change | 1.00 |
| Capoeira, Chichi & Sally | Alien Transmission: wobbling command icons | Shrink Ray: 1-turn knockdown, resized icons | 1.05 |
| Kitty-N, Michael Doi | Dazzle: afterimages over the command row | Claw Drop: strong knockdown | 1.10 |
| Kelly, McLoad | False Alarm: a misleading 4th-beat cue | Sonic Shock: 1-turn knockdown, brief cue interference | 1.15 |
| Bi-O | Blood Veil: part of the command row covered | Infection: 1-turn knockdown; Justs cleanse | 1.00 |

The 1st Groove versions (Heat, Strike, Kelly, Shorty, Hiro, Kitty-N, Capoeira (1G)) will get designs of their own,
not copies of their 2nd Groove counterparts. Hustle Kong stays standard by design.

## 7. Command level (how hard your commands get)

- The level that picks your commands (0 to 4) no longer follows your score. You earn **groove points**: Good 2,
  Just 3, a two-bar move 4 more. A miss costs 1 (never below 0). Attacks, defences and stolen points give none.
- The level goes up at 16, 32, 48 and 64 groove points (scaled by song length) and **never goes down**. Getting
  robbed or cursed no longer locks you out of harder commands.
- Score still decides the winner, Fever Time, the hype and the panel colours.

## 8. The groove bar (lamp meter)

The original lottery, where both players pushed the same counters and luck decided who got the bonus, is
replaced:

- **One shared bar of 9 lamps**, empty at the start. Your streak words light lamps in **your colour** (P1 red, P2
  blue): **COOL 2 lamps, CHILLIN' 3, FREEZE 4**. One streak that reaches FREEZE fills the whole bar. Each word
  fills its own column first, then the lowest empty lamp.
- **Tug of war:** when the bar is full, your words repaint your opponent's oldest lamps to your colour.
- **A heavy hit** that lands knocks the victim's newest lamp off.
- **The draw:** it opens once the bar holds **5 or more lamps** (two words, from either player), the song is at
  least 40% through, and **48 or more beats are left**, so the 8 bars of double points always fit in the song.
- **Not guaranteed:** a match with fewer than two words before the cutoff ends without a draw. In 19 measured
  matches, 63% had one (more than the original lottery); the leader on points won it 76% of the time.
- **Roulette:** a highlight hops over the lit lamps, slowing down, with the menu cursor click, and stops on one.
  That lamp's owner wins. **Every lit lamp is one ticket**: owning 6 of 9 lamps gives a 2-in-3 chance.
- **Prize:** as in the original game, once per song: 8 bars of double points, the hype voice, the stage event and
  the 1P campaign route.
- Under CLASSIC rules the original lottery runs unchanged.

## 9. Mix mode commands (2026-11-20 recalibration)

- The first rebalance (2026-11-19) made every level as long as Pander's and Robo-Z's, which made the early levels
  hard for everyone. The recalibration uses a **gradual curve** instead. Average inputs per command, including
  the final button, at 120 BPM:

  | Level 0 | Level 1 | Level 2 | Level 3 | Level 4 | Solos |
  |---|---|---|---|---|---|
  | 2.5 | 3.3 | 4.0 | 4.7 | 5.6 | 3.8 to 4.5 |

- Faster songs get slightly fewer inputs, slower songs slightly more. Each character keeps a small personal offset
  and their own style of face-button steps.
- Every original command is still inside its new version, so the old moves are still there, just longer.
- **Pander and Robo-Z Gold are unchanged** and remain the hardest to execute. They hit harder in exchange.
- **Frida, Hamm, Pinky and Gas-O** have their own new Mix lists. The 1st Groove versions dance their 2nd Groove
  counterparts' new lists (with small variations allowed).
- Normal and Easy mode commands are the originals.

The complete list for every character follows (section 11).

## 10. Status of this build

- **Run in cold-boot emulator tests** (build of 2026-11-21 before this round):
  - VS, 1P, Practice, CLASSIC, attract demo, pause / RETRY and the attack matrix;
  - CPU groove-bar matches;
  - the Mix recalibration.
- **Built and passing automated tests, not yet run in the emulator:**
  - all six character effects in their new home in each character's own data;
  - Heat's, Gas-O's and Columbo's effects are new in this round.
- Not on real hardware yet.

## 11. Mix mode move list

Plain-text export of every character's Mix mode commands, for reading by people and tools. Generated by tools/combat/mix_move_list.py from tools/combat/mix_lists.json.

### How to read this

- A command is a sequence of inputs, read left to right. The last input is the button pressed on the beat.
- Input names: Up, Down, Left, Right (d-pad arrows); Circle, Cross, Triangle, Square (face buttons).
- Each character has 73 commands: IDs 1-42 are danced in shared (both-dancer) sections, IDs 50-80 are solo commands.
- Shared commands form chains. Each level (0 to 4) starts a chain; "Next" is the command that follows. A command with a "Just goes to" entry is a branch point: hitting it with Just timing drops you to that command on a Just route instead. "Finisher" marks the last command of a chain.
- The command level (0-4) is earned from groove points during the song (Good 2, Just 3, two-bar move +4, miss -1).
- Solo commands: Single (50-52), Pair (53-64), Chain (65-68, 69-72, 73-76, 77-80).
- "Original" is the retail command (for a 1st Groove version: its BAG2 counterpart's current command); "2026-11-19" is the first, more aggressive rebalance. Blank means the same as the current command.
- 2026-11-20 recalibration: each level follows a gradual curve (mean inputs per command, final button included, at 120 BPM): L0 2.5, L1 3.3, L2 4.0, L3 4.7, L4 5.6; solos 3.8 to 4.5; slightly more on slower songs, fewer on faster ones; small per-character offsets from level 2. Every original command stays inside its new version exactly. Pander and Robo-Z Gold are the unchanged reference and remain the hardest to execute.
- COMBAT RULES = CLASSIC restores the original battle rules but not the original Mix lists.

### Characters

- Pander: reference, unchanged, 160 BPM
- Robo-Z Gold: reference, unchanged, 140 BPM
- Heat: rebalanced, 114 BPM
- Strike: rebalanced, 114 BPM
- Comet: rebalanced, 125 BPM
- Tsutomu: rebalanced, 130 BPM
- Kelly: rebalanced, 100 BPM
- Shorty: rebalanced, 120 BPM
- Kitty-N: rebalanced, 132 BPM
- Hiro: rebalanced, 123 BPM
- Bi-O: rebalanced, 130 BPM
- Capoeira: rebalanced, 123 BPM
- Columbo: rebalanced, 120 BPM
- Sushi Boy: rebalanced, 125 BPM
- Chichi & Sally: rebalanced, 123 BPM
- Michael Doi: rebalanced, 132 BPM
- McLoad: rebalanced, 100 BPM
- Hustle Kong: rebalanced, 123 BPM
- Frida: new (no Mix lists of its own), 120 BPM
- Hamm: new (no Mix lists of its own), 110 BPM
- Pinky: new (no Mix lists of its own), 120 BPM
- Gas-O: new (no Mix lists of its own), 140 BPM
- Burger Dog: inherits Hamm, 110 BPM
- Heat (BAG1): varies Heat, 140 BPM
- Strike (BAG1): varies Strike, 110 BPM
- Kelly (BAG1): varies Kelly, 104 BPM
- Shorty (BAG1): varies Shorty, 132 BPM
- Hiro (BAG1): varies Hiro, 115 BPM
- Kitty-N (BAG1): varies Kitty-N, 132 BPM
- Capoeira (BAG1): varies Capoeira, 110 BPM
- Robo-Z (BAG1): varies Robo-Z Gold, 140 BPM

### Pander

Source: reference, unchanged. Tempo: 160 BPM. Commands different from the original: 0 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Up Right Circle | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Right Down Square | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Down Triangle Circle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Left Square Cross |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Triangle Triangle Square | 6 |  |  |  |  |
| 6 | Level 1 (chain start) | Circle Up Cross | 7 | 13 |  |  |  |
| 7 | Level 1 (chain start) | Up Left Up Square | 8 |  |  |  |  |
| 8 | Level 1 (chain start) | Left Down Left Triangle | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Left Up Down Square | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Square Right Down Cross |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Down Down Square Cross | 12 |  |  |  |  |
| 12 | Level 2 (chain start) | Circle Square Square Square | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Circle Up Down Cross | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Left Triangle Down Cross | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Triangle Square Right Cross | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Circle Down Triangle Square |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Left Down Down Triangle Cross | 18 |  |  |  |  |
| 18 | Level 3 (chain start) | Square Up Down Right Triangle | 19 | 25 |  |  |  |
| 19 | Level 3 (chain start) | Up Right Right Up Square | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Up Circle Left Left Cross | 21 | 27 |  |  |  |
| 21 | Level 3 (chain start) | Circle Down Down Right Cross | 22 |  |  |  |  |
| 22 | Level 3 (chain start) | Up Left Cross Up Triangle |  |  | yes |  |  |
| 23 | Level 4 (chain start) | Right Right Up Circle Down Square | 24 |  |  |  |  |
| 24 | Level 4 (chain start) | Down Up Up Cross Left Circle | 25 | 31 |  |  |  |
| 25 | Level 4 (chain start) | Circle Left Cross Right Square | 26 |  |  |  |  |
| 26 | Level 4 (chain start) | Triangle Cross Down Square Circle | 27 | 33 |  |  |  |
| 27 | Level 4 (chain start) | Circle Triangle Triangle Square Cross | 28 |  |  |  |  |
| 28 | Level 4 (chain start) | Left Up Down Triangle Square | 29 | 35 |  |  |  |
| 29 | Level 4 (chain start) | Cross Triangle Up Triangle Square | 30 |  |  |  |  |
| 30 | Level 4 (chain start) | Down Down Cross Up Right Circle |  |  | yes |  |  |
| 31 | Just route 1 | Circle Circle Cross Square Down Circle | 32 |  |  |  |  |
| 32 | Just route 1 | Up Left Triangle Down Up Square | 33 | 37 |  |  |  |
| 33 | Just route 1 | Left Up Circle Cross Right Triangle | 34 |  |  |  |  |
| 34 | Just route 1 | Cross Triangle Down Up Left Square | 35 | 39 |  |  |  |
| 35 | Just route 1 | Left Triangle Down Left Square Circle | 36 |  |  |  |  |
| 36 | Just route 1 | Down Up Right Square Left Cross |  |  | yes |  |  |
| 37 | Just route 2 | Up Up Right Down Down Left Square | 38 |  |  |  |  |
| 38 | Just route 2 | Left Down Down Circle Right Up Cross | 39 | 41 |  |  |  |
| 39 | Just route 2 | Circle Circle Triangle Square Square Cross Cross | 40 |  |  |  |  |
| 40 | Just route 2 | Down Triangle Triangle Down Square Cross Circle |  |  | yes |  |  |
| 41 | Just route 3 | Cross Left Triangle Triangle Square Down Circle | 42 |  |  |  |  |
| 42 | Just route 3 | Right Circle Left Up Down Cross Square |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Up Right Triangle Right Cross |  |  |
| 51 | Single | Right Triangle Left Cross |  |  |
| 52 | Single | Triangle Down Cross |  |  |
| 53 | Pair | Down Down Up Left Triangle Up Circle |  |  |
| 54 | Pair | Cross Left Up Up Circle Triangle Square |  |  |
| 55 | Pair | Right Square Up Triangle Right Circle |  |  |
| 56 | Pair | Left Down Triangle Cross Right Circle |  |  |
| 57 | Pair | Down Down Cross Left Triangle |  |  |
| 58 | Pair | Up Down Left Up Down Square |  |  |
| 59 | Pair | Left Up Square Circle |  |  |
| 60 | Pair | Cross Triangle Down Square Cross |  |  |
| 61 | Pair | Right Up Square |  |  |
| 62 | Pair | Circle Right Down Cross |  |  |
| 63 | Pair | Up Cross Circle |  |  |
| 64 | Pair | Circle Triangle Cross |  |  |
| 65 | Chain 1 (step 1) | Right Right Right Triangle Square Cross |  |  |
| 66 | Chain 1 (step 2) | Circle Left Left Down Cross Square |  |  |
| 67 | Chain 1 (step 3) | Down Up Square Circle Circle Square |  |  |
| 68 | Chain 1 (step 4) | Right Square Left Circle Up Cross Triangle |  |  |
| 69 | Chain 2 (step 1) | Up Up Triangle Down Circle |  |  |
| 70 | Chain 2 (step 2) | Left Up Square Up Circle |  |  |
| 71 | Chain 2 (step 3) | Cross Right Down Down Triangle |  |  |
| 72 | Chain 2 (step 4) | Circle Circle Cross Left Left Circle |  |  |
| 73 | Chain 3 (step 1) | Right Circle Up Triangle |  |  |
| 74 | Chain 3 (step 2) | Left Right Triangle Cross |  |  |
| 75 | Chain 3 (step 3) | Circle Up Down Down Square |  |  |
| 76 | Chain 3 (step 4) | Down Right Circle Right Cross |  |  |
| 77 | Chain 4 (step 1) | Down Right Cross |  |  |
| 78 | Chain 4 (step 2) | Triangle Up Circle |  |  |
| 79 | Chain 4 (step 3) | Circle Circle Circle |  |  |
| 80 | Chain 4 (step 4) | Cross Triangle Left Square |  |  |

### Robo-Z Gold

Source: reference, unchanged. Tempo: 140 BPM. Commands different from the original: 0 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle Circle Circle | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Cross Cross Cross | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Square Square Square | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Triangle Triangle Triangle |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Right Circle Circle Circle | 6 |  |  |  |  |
| 6 | Level 1 (chain start) | Down Cross Cross Down Cross | 7 | 13 |  |  |  |
| 7 | Level 1 (chain start) | Left Square Square Left Square | 8 |  |  |  |  |
| 8 | Level 1 (chain start) | Up Triangle Triangle Up Triangle | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Right Circle Circle Right Circle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Up Triangle Triangle Down Cross |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Right Circle Circle Down Cross | 12 |  |  |  |  |
| 12 | Level 2 (chain start) | Down Cross Cross Left Square | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Left Square Square Up Triangle | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Up Triangle Triangle Right Circle | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Right Circle Circle Left Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Down Cross Cross Up Triangle |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Right Right Circle Circle Down Cross | 18 |  |  |  |  |
| 18 | Level 3 (chain start) | Down Down Cross Cross Up Triangle | 19 | 25 |  |  |  |
| 19 | Level 3 (chain start) | Left Left Square Square Up Triangle | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Up Up Triangle Triangle Right Circle | 21 | 27 |  |  |  |
| 21 | Level 3 (chain start) | Right Right Circle Circle Right Circle | 22 |  |  |  |  |
| 22 | Level 3 (chain start) | Down Down Cross Cross Down Cross |  |  | yes |  |  |
| 23 | Level 4 (chain start) | Right Right Circle Circle Down Down Cross | 24 |  |  |  |  |
| 24 | Level 4 (chain start) | Down Down Cross Cross Up Up Triangle | 25 | 31 |  |  |  |
| 25 | Level 4 (chain start) | Up Up Triangle Triangle Left Left Square | 26 |  |  |  |  |
| 26 | Level 4 (chain start) | Left Left Square Square Right Right Circle | 27 | 33 |  |  |  |
| 27 | Level 4 (chain start) | Right Right Circle Circle Up Up Triangle | 28 |  |  |  |  |
| 28 | Level 4 (chain start) | Up Up Triangle Triangle Down Down Cross | 29 | 35 |  |  |  |
| 29 | Level 4 (chain start) | Down Down Cross Cross Right Right Circle | 30 |  |  |  |  |
| 30 | Level 4 (chain start) | Right Right Circle Circle Left Left Square |  |  | yes |  |  |
| 31 | Just route 1 | Left Right Square Circle Left Right Circle | 32 |  |  |  |  |
| 32 | Just route 1 | Up Down Triangle Cross Up Down Cross | 33 | 37 |  |  |  |
| 33 | Just route 1 | Right Up Circle Triangle Up Down Cross | 34 |  |  |  |  |
| 34 | Just route 1 | Down Left Cross Square Left Down Cross | 35 | 39 |  |  |  |
| 35 | Just route 1 | Down Right Cross Circle Right Up Triangle | 36 |  |  |  |  |
| 36 | Just route 1 | Up Left Triangle Square Left Right Circle |  |  | yes |  |  |
| 37 | Just route 2 | Down Right Circle Triangle Up Left Square | 38 |  |  |  |  |
| 38 | Just route 2 | Left Down Cross Circle Right Up Triangle | 39 | 41 |  |  |  |
| 39 | Just route 2 | Up Left Square Cross Down Right Circle | 40 |  |  |  |  |
| 40 | Just route 2 | Right Up Triangle Square Left Down Cross |  |  | yes |  |  |
| 41 | Just route 3 | Up Right Square Cross Down Left Circle | 42 |  |  |  |  |
| 42 | Just route 3 | Left Up Circle Triangle Up Up Triangle |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Cross Down Down Square Square |  |  |
| 51 | Single | Cross Down Down Cross Cross |  |  |
| 52 | Single | Right Right Circle |  |  |
| 53 | Pair | Triangle Cross Up Down Cross Square Triangle |  |  |
| 54 | Pair | Triangle Circle Up Right Circle Cross Square |  |  |
| 55 | Pair | Square Circle Left Right Square Circle Circle |  |  |
| 56 | Pair | Triangle Cross Up Down Triangle Cross Cross |  |  |
| 57 | Pair | Triangle Triangle Up Up Square Square Square |  |  |
| 58 | Pair | Square Square Left Left Circle Circle Circle |  |  |
| 59 | Pair | Square Square Left Left Triangle Triangle |  |  |
| 60 | Pair | Triangle Triangle Up Up Circle Circle |  |  |
| 61 | Pair | Square Left Left Triangle Triangle |  |  |
| 62 | Pair | Triangle Up Up Circle Circle |  |  |
| 63 | Pair | Left Left Square |  |  |
| 64 | Pair | Up Up Square |  |  |
| 65 | Chain 1 (step 1) | Cross Circle Right Up Triangle Square Square |  |  |
| 66 | Chain 1 (step 2) | Square Cross Down Right Circle Triangle Triangle |  |  |
| 67 | Chain 1 (step 3) | Triangle Circle Left Down Cross Square Circle |  |  |
| 68 | Chain 1 (step 4) | Square Triangle Right Up Triangle Triangle Triangle |  |  |
| 69 | Chain 2 (step 1) | Circle Triangle Right Up Triangle Cross Cross |  |  |
| 70 | Chain 2 (step 2) | Cross Square Down Left Square Cross Cross |  |  |
| 71 | Chain 2 (step 3) | Cross Circle Down Right Circle Triangle Triangle |  |  |
| 72 | Chain 2 (step 4) | Triangle Square Up Left Square Circle Circle |  |  |
| 73 | Chain 3 (step 1) | Circle Circle Right Right Triangle Triangle Triangle |  |  |
| 74 | Chain 3 (step 2) | Triangle Triangle Up Up Cross Cross Cross |  |  |
| 75 | Chain 3 (step 3) | Cross Cross Down Down Circle Circle Circle |  |  |
| 76 | Chain 3 (step 4) | Circle Circle Right Right Square Square Square |  |  |
| 77 | Chain 4 (step 1) | Up Up Triangle |  |  |
| 78 | Chain 4 (step 2) | Triangle Up Right Circle |  |  |
| 79 | Chain 4 (step 3) | Circle Right Left Square Square |  |  |
| 80 | Chain 4 (step 4) | Square Left Down Cross Cross |  |  |

### Heat

Source: rebalanced. Tempo: 114 BPM. Commands different from the original: 4 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Square | 2 |  |  |  | Up Left Square |
| 2 | Level 0 (chain start) | Right Right Square | 3 | 7 |  |  | Right Triangle Square |
| 3 | Level 0 (chain start) | Right Down Triangle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Right Right Left Circle |  |  | yes |  | Right Right Triangle Circle |
| 5 | Level 1 (chain start) | Right Up Circle | 6 |  |  |  | Right Up Triangle Circle |
| 6 | Level 1 (chain start) | Down Down Triangle | 7 | 13 |  |  | Down Down Left Circle Triangle |
| 7 | Level 1 (chain start) | Down Right Cross | 8 |  |  |  | Down Right Left Triangle Cross |
| 8 | Level 1 (chain start) | Right Down Left Square | 9 | 15 |  |  | Right Down Left Triangle Square |
| 9 | Level 1 (chain start) | Left Down Down Circle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Up Up Left Cross |  |  | yes |  | Up Up Left Triangle Cross |
| 11 | Level 2 (chain start) | Right Down Right Triangle | 12 |  |  |  | Right Down Right Circle Triangle |
| 12 | Level 2 (chain start) | Down Left Left Circle | 13 | 19 |  |  | Down Left Left Triangle Circle |
| 13 | Level 2 (chain start) | Up Down Up Triangle | 14 |  |  |  | Up Down Up Circle Triangle |
| 14 | Level 2 (chain start) | Up Left Right Square | 15 | 21 |  |  | Up Left Right Triangle Square |
| 15 | Level 2 (chain start) | Left Up Right Cross | 16 |  |  |  | Left Up Right Triangle Cross |
| 16 | Level 2 (chain start) | Left Down Up Triangle Square |  |  | yes | Left Down Up Square |  |
| 17 | Level 3 (chain start) | Left Up Left Cross | 18 |  |  |  | Left Left Up Left Triangle Cross |
| 18 | Level 3 (chain start) | Down Right Up Circle Triangle | 19 | 25 |  | Down Right Up Triangle | Down Right Up Circle Right Triangle |
| 19 | Level 3 (chain start) | Left Down Right Up Cross | 20 |  |  | Left Right Up Cross | Left Down Right Up Triangle Cross |
| 20 | Level 3 (chain start) | Up Left Down Down Circle | 21 | 27 |  |  | Up Left Down Triangle Triangle Circle |
| 21 | Level 3 (chain start) | Up Left Down Right Cross | 22 |  |  |  | Up Left Down Right Triangle Circle Cross |
| 22 | Level 3 (chain start) | Up Down Left Left Triangle |  |  | yes |  | Up Down Left Left Circle Triangle |
| 23 | Level 4 (chain start) | Left Up Left Left Triangle | 24 |  |  |  | Left Up Left Left Circle Circle Triangle |
| 24 | Level 4 (chain start) | Down Up Left Right Cross | 25 | 31 |  |  | Down Up Left Right Left Triangle Cross |
| 25 | Level 4 (chain start) | Left Down Right Up Triangle Square | 26 |  |  | Left Down Right Up Square | Left Down Right Up Triangle Circle Square |
| 26 | Level 4 (chain start) | Up Left Right Up Triangle | 27 | 33 |  |  | Up Left Right Up Circle Down Triangle |
| 27 | Level 4 (chain start) | Down Left Right Up Cross | 28 |  |  |  | Down Left Right Up Triangle Circle Cross |
| 28 | Level 4 (chain start) | Left Up Down Up Down Triangle | 29 | 35 |  |  | Left Up Down Up Down Circle Triangle |
| 29 | Level 4 (chain start) | Up Down Left Right Left Circle | 30 |  |  |  | Up Down Left Right Triangle Triangle Circle |
| 30 | Level 4 (chain start) | Left Right Left Right Left Square |  |  | yes |  | Left Right Left Right Left Triangle Square |
| 31 | Just route 1 | Right Up Left Right Square | 32 |  |  |  | Right Up Left Right Triangle Circle Square |
| 32 | Just route 1 | Up Up Down Down Up Triangle | 33 | 37 |  |  | Up Up Down Down Up Circle Triangle |
| 33 | Just route 1 | Left Down Right Up Down Square | 34 |  |  |  | Left Down Right Up Circle Triangle Square |
| 34 | Just route 1 | Up Left Down Left Down Cross | 35 | 39 |  |  | Up Left Down Left Down Triangle Cross |
| 35 | Just route 1 | Left Right Down Up Down Triangle | 36 |  |  |  | Left Right Down Up Circle Circle Triangle |
| 36 | Just route 1 | Down Left Right Up Down Circle |  |  | yes |  | Down Left Right Up Down Triangle Circle |
| 37 | Just route 2 | Down Left Up Left Down Square | 38 |  |  |  | Down Left Up Left Circle Triangle Square |
| 38 | Just route 2 | Right Left Left Right Up Triangle | 39 | 41 |  |  | Right Left Left Right Up Circle Triangle |
| 39 | Just route 2 | Left Right Up Triangle Up Triangle | 40 |  |  |  | Left Right Up Triangle Up Circle Triangle |
| 40 | Just route 2 | Down Triangle Down Triangle Down Circle |  |  | yes |  | Down Up Left Down Triangle Down Circle |
| 41 | Just route 3 | Left Up Right Down Left Circle | 42 |  |  |  | Left Up Right Down Triangle Triangle Circle |
| 42 | Just route 3 | Up Right Down Left Up Right Circle |  |  | yes |  | Up Right Down Left Up Triangle Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Up Left Right Cross |  | Down Up Left Triangle Cross |
| 51 | Single | Left Right Left Right Triangle |  | Left Right Left Circle Triangle |
| 52 | Single | Left Up Right Circle |  | Left Up Triangle Circle |
| 53 | Pair | Left Right Down Down Up Square |  | Left Right Down Down Triangle Square |
| 54 | Pair | Up Circle Down Circle Up Circle |  |  |
| 55 | Pair | Left Right Left Right Square |  | Left Right Left Right Triangle Square |
| 56 | Pair | Up Up Down Up Right Circle |  | Up Up Down Up Triangle Circle |
| 57 | Pair | Down Down Left Right Circle |  | Down Down Left Right Triangle Circle |
| 58 | Pair | Left Right Down Up Down Triangle |  | Left Right Down Circle Circle Triangle |
| 59 | Pair | Right Down Left Circle |  | Right Down Left Triangle Left Circle |
| 60 | Pair | Down Left Down Right Square |  | Down Left Down Right Triangle Square |
| 61 | Pair | Right Left Up Triangle |  | Right Right Left Up Circle Triangle |
| 62 | Pair | Left Left Up Cross |  | Left Left Up Triangle Circle Cross |
| 63 | Pair | Left Down Up Circle |  | Left Up Down Up Triangle Circle |
| 64 | Pair | Down Left Right Square |  | Down Down Left Right Triangle Square |
| 65 | Chain 1 (step 1) | Up Down Up Down Circle |  | Up Down Up Down Triangle Circle |
| 66 | Chain 1 (step 2) | Down Left Right Up Cross |  | Down Left Right Up Triangle Cross |
| 67 | Chain 1 (step 3) | Up Down Left Down Right Triangle |  | Up Down Left Down Circle Circle Triangle |
| 68 | Chain 1 (step 4) | Left Right Left Up Down Up Circle |  | Left Right Left Up Down Triangle Circle |
| 69 | Chain 2 (step 1) | Up Up Right Cross |  | Up Up Right Down Triangle Cross |
| 70 | Chain 2 (step 2) | Left Down Right Up Triangle |  | Left Down Right Circle Circle Triangle |
| 71 | Chain 2 (step 3) | Left Down Up Down Square |  | Left Down Up Down Triangle Square |
| 72 | Chain 2 (step 4) | Left Up Right Down Left Circle |  | Left Up Right Down Triangle Triangle Circle |
| 73 | Chain 3 (step 1) | Down Right Up Circle |  | Down Right Left Up Triangle Circle |
| 74 | Chain 3 (step 2) | Up Down Down Triangle |  | Up Down Down Right Circle Triangle |
| 75 | Chain 3 (step 3) | Down Down Up Down Circle |  | Down Down Up Down Triangle Up Circle |
| 76 | Chain 3 (step 4) | Left Right Up Right Triangle |  | Left Right Up Right Circle Circle Triangle |
| 77 | Chain 4 (step 1) | Left Right Square |  | Left Right Triangle Left Square |
| 78 | Chain 4 (step 2) | Left Up Cross |  | Left Up Triangle Down Cross |
| 79 | Chain 4 (step 3) | Down Left Up Circle |  | Down Left Up Triangle Triangle Circle |
| 80 | Chain 4 (step 4) | Up Down Right Triangle |  | Up Up Down Right Circle Triangle |

### Strike

Source: rebalanced. Tempo: 114 BPM. Commands different from the original: 31 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Down Circle | 2 |  |  | Circle | Down Down Circle |
| 2 | Level 0 (chain start) | Up Cross | 3 | 7 |  |  | Cross Up Right Cross |
| 3 | Level 0 (chain start) | Left Left Circle | 4 |  |  | Left Circle | Circle Left Circle |
| 4 | Level 0 (chain start) | Cross Up Square |  |  | yes | Up Square | Up Right Square |
| 5 | Level 1 (chain start) | Left Square | 6 |  |  |  | Left Left Up Square |
| 6 | Level 1 (chain start) | Right Triangle | 7 | 13 |  |  | Square Right Right Triangle |
| 7 | Level 1 (chain start) | Up Circle Up Circle | 8 |  |  |  | Up Circle Right Up Circle |
| 8 | Level 1 (chain start) | Left Cross Left Cross | 9 | 15 |  |  | Left Cross Left Down Cross |
| 9 | Level 1 (chain start) | Down Circle Down Circle | 10 |  |  |  | Down Right Circle Down Circle |
| 10 | Level 1 (chain start) | Right Triangle Right Triangle |  |  | yes |  | Right Cross Triangle Right Triangle |
| 11 | Level 2 (chain start) | Up Triangle Up Triangle | 12 |  |  |  | Up Triangle Left Up Triangle |
| 12 | Level 2 (chain start) | Up Square Down Square | 13 | 19 |  |  | Up Circle Square Down Square |
| 13 | Level 2 (chain start) | Left Triangle Down Left Triangle | 14 |  |  | Left Triangle Left Triangle |  |
| 14 | Level 2 (chain start) | Left Circle Right Circle | 15 | 21 |  |  | Left Left Circle Right Circle |
| 15 | Level 2 (chain start) | Up Cross Circle Down Circle | 16 |  |  | Up Circle Down Circle |  |
| 16 | Level 2 (chain start) | Down Cross Up Cross |  |  | yes |  | Down Down Cross Up Cross |
| 17 | Level 3 (chain start) | Left Triangle Up Right Square | 18 |  |  | Left Triangle Up Square | Left Down Cross Triangle Up Square |
| 18 | Level 3 (chain start) | Left Square Circle Left Cross | 19 | 25 |  | Left Circle Left Cross | Left Left Circle Left Down Cross |
| 19 | Level 3 (chain start) | Left Up Square Right Square | 20 |  |  | Left Square Right Square | Left Square Square Right Up Square |
| 20 | Level 3 (chain start) | Left Up Circle Up Circle | 21 | 27 |  | Left Circle Up Circle | Left Up Square Circle Up Circle |
| 21 | Level 3 (chain start) | Right Square Cross Left Cross | 22 |  |  | Right Cross Left Cross | Right Cross Up Right Left Cross |
| 22 | Level 3 (chain start) | Right Circle Up Left Circle |  |  | yes | Right Circle Left Circle | Right Square Circle Down Left Circle |
| 23 | Level 4 (chain start) | Down Circle Cross Left Up Square | 24 |  |  | Down Cross Left Square |  |
| 24 | Level 4 (chain start) | Left Left Triangle Right Cross | 25 | 31 |  | Left Triangle Right Cross | Left Circle Triangle Right Up Cross |
| 25 | Level 4 (chain start) | Down Cross Down Cross Down Cross | 26 |  |  |  | Down Left Cross Down Cross Down Cross |
| 26 | Level 4 (chain start) | Down Circle Down Circle Down Cross | 27 | 33 |  |  | Down Circle Triangle Down Circle Down Cross |
| 27 | Level 4 (chain start) | Up Triangle Cross Right Right Circle | 28 |  |  | Up Cross Right Circle |  |
| 28 | Level 4 (chain start) | Left Triangle Square Up Right Circle | 29 | 35 |  | Left Square Right Circle |  |
| 29 | Level 4 (chain start) | Down Triangle Square Left Down Circle | 30 |  |  | Down Square Left Circle |  |
| 30 | Level 4 (chain start) | Down Down Right Triangle Right Square |  |  | yes | Down Triangle Right Square |  |
| 31 | Just route 1 | Left Cross Right Cross Left Cross | 32 |  |  |  | Left Cross Right Down Cross Left Cross |
| 32 | Just route 1 | Up Circle Right Circle Down Circle | 33 | 37 |  |  | Up Circle Right Right Circle Down Circle |
| 33 | Just route 1 | Up Circle Down Circle Up Circle | 34 |  |  |  | Up Circle Cross Down Circle Up Circle |
| 34 | Just route 1 | Down Cross Down Cross Up Cross | 35 | 39 |  |  | Down Down Cross Down Cross Up Cross |
| 35 | Just route 1 | Left Circle Triangle Down Cross | 36 |  |  | Left Triangle Down Cross | Left Up Circle Triangle Down Cross |
| 36 | Just route 1 | Up Circle Up Circle Up Circle |  |  | yes |  | Up Circle Up Left Circle Up Circle |
| 37 | Just route 2 | Left Circle Down Cross Up Cross | 38 |  |  |  | Left Circle Down Cross Left Up Cross |
| 38 | Just route 2 | Down Square Right Cross Left Triangle | 39 | 41 |  |  | Down Square Cross Right Cross Left Triangle |
| 39 | Just route 2 | Left Triangle Left Square Left Cross | 40 |  |  |  | Left Triangle Left Square Left Up Cross |
| 40 | Just route 2 | Up Triangle Right Square Left Cross |  |  | yes |  | Up Triangle Right Down Square Left Cross |
| 41 | Just route 3 | Right Circle Left Triangle Down Circle | 42 |  |  |  | Right Circle Square Left Triangle Down Circle |
| 42 | Just route 3 | Right Triangle Up Square Right Circle |  |  | yes |  | Right Right Triangle Up Square Right Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Square Right Cross |  | Left Square Right Down Cross |
| 51 | Single | Down Cross Left Up Circle | Down Cross Up Circle |  |
| 52 | Single | Cross Up Circle | Up Circle | Cross Up Up Circle |
| 53 | Pair | Right Square Circle Down Square | Right Circle Down Square | Right Square Circle Up Down Square |
| 54 | Pair | Left Cross Right Cross Up Cross |  | Left Up Cross Right Cross Up Cross |
| 55 | Pair | Left Left Cross Up Triangle | Left Cross Up Triangle | Left Cross Up Cross Up Triangle |
| 56 | Pair | Down Square Down Square Down Square |  | Down Square Down Square Down Left Square |
| 57 | Pair | Down Circle Up Circle |  | Down Right Circle Right Up Circle |
| 58 | Pair | Right Circle Cross Left Triangle | Right Cross Left Triangle | Right Right Circle Cross Left Triangle |
| 59 | Pair | Down Circle Right Circle |  | Down Down Triangle Circle Right Circle |
| 60 | Pair | Up Square Right Cross |  | Up Left Up Square Right Cross |
| 61 | Pair | Right Cross Right Cross |  | Right Circle Up Cross Right Cross |
| 62 | Pair | Up Circle Up Cross |  | Up Up Cross Circle Up Cross |
| 63 | Pair | Cross Down Left Cross | Down Cross | Down Cross Down Cross |
| 64 | Pair | Left Circle Right Circle |  | Left Down Cross Circle Right Circle |
| 65 | Chain 1 (step 1) | Right Cross Right Triangle |  | Right Circle Cross Right Up Triangle |
| 66 | Chain 1 (step 2) | Up Circle Up Circle Up Circle |  | Up Circle Up Circle Left Up Circle |
| 67 | Chain 1 (step 3) | Up Circle Up Circle Down Square |  | Up Up Circle Up Circle Down Square |
| 68 | Chain 1 (step 4) | Left Circle Right Circle Left Circle |  | Left Circle Right Circle Left Down Circle |
| 69 | Chain 2 (step 1) | Left Left Square Left Square | Left Square Left Square | Left Cross Up Square Left Square |
| 70 | Chain 2 (step 2) | Left Triangle Square Right Circle | Left Square Right Circle | Left Up Square Right Up Circle |
| 71 | Chain 2 (step 3) | Left Up Cross Up Square | Left Cross Up Square | Left Square Cross Up Right Square |
| 72 | Chain 2 (step 4) | Down Cross Up Cross Down Cross |  | Down Down Cross Up Cross Down Cross |
| 73 | Chain 3 (step 1) | Triangle Right Right Square | Right Square |  |
| 74 | Chain 3 (step 2) | Up Circle Left Cross |  | Up Cross Circle Left Up Cross |
| 75 | Chain 3 (step 3) | Left Cross Up Circle |  | Left Cross Up Up Right Circle |
| 76 | Chain 3 (step 4) | Right Square Down Left Triangle | Right Square Down Triangle | Right Right Cross Square Down Triangle |
| 77 | Chain 4 (step 1) | Down Cross Down Circle | Down Circle | Cross Circle Down Circle |
| 78 | Chain 4 (step 2) | Cross Down Down Triangle | Down Triangle |  |
| 79 | Chain 4 (step 3) | Up Circle Up Circle |  | Up Left Cross Circle Up Circle |
| 80 | Chain 4 (step 4) | Down Cross Down Cross |  | Down Cross Left Up Down Cross |

### Comet

Source: rebalanced. Tempo: 125 BPM. Commands different from the original: 7 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Left Circle | 2 |  |  | Circle | Down Right Circle |
| 2 | Level 0 (chain start) | Right Square | 3 | 7 |  |  | Right Circle Square |
| 3 | Level 0 (chain start) | Up Up Triangle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Down Left Circle |  |  | yes |  | Down Triangle Circle |
| 5 | Level 1 (chain start) | Down Right Cross | 6 |  |  |  | Down Right Circle Cross |
| 6 | Level 1 (chain start) | Left Up Triangle | 7 | 13 |  |  | Left Left Circle Up Triangle |
| 7 | Level 1 (chain start) | Up Left Circle | 8 |  |  |  | Up Up Left Circle |
| 8 | Level 1 (chain start) | Right Down Square | 9 | 15 |  |  | Right Down Circle Square |
| 9 | Level 1 (chain start) | Down Up Cross | 10 |  |  |  | Down Up Cross Down Cross |
| 10 | Level 1 (chain start) | Right Right Left Square |  |  | yes | Right Left Square | Right Circle Left Square |
| 11 | Level 2 (chain start) | Left Left Circle Circle | 12 |  |  |  |  |
| 12 | Level 2 (chain start) | Right Right Cross Cross | 13 | 19 |  |  | Right Right Cross Left Cross |
| 13 | Level 2 (chain start) | Right Down Triangle Triangle | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Down Left Square Square | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Right Right Circle Cross | 16 |  |  |  | Right Right Circle Triangle Cross |
| 16 | Level 2 (chain start) | Down Down Cross Circle |  |  | yes |  | Down Down Down Cross Circle |
| 17 | Level 3 (chain start) | Up Left Up Cross Triangle | 18 |  |  | Up Up Cross Triangle |  |
| 18 | Level 3 (chain start) | Left Left Down Circle Square | 19 | 25 |  | Left Left Circle Square | Left Left Circle Down Circle Square |
| 19 | Level 3 (chain start) | Down Left Cross Square | 20 |  |  |  | Down Left Cross Up Square |
| 20 | Level 3 (chain start) | Left Up Triangle Circle | 21 | 27 |  |  | Left Left Down Up Triangle Circle |
| 21 | Level 3 (chain start) | Up Up Right Circle Circle | 22 |  |  |  |  |
| 22 | Level 3 (chain start) | Right Down Down Triangle Triangle |  |  | yes |  | Right Down Square Down Triangle Triangle |
| 23 | Level 4 (chain start) | Down Down Left Cross Cross | 24 |  |  |  | Down Down Circle Left Cross Up Cross |
| 24 | Level 4 (chain start) | Left Down Right Square Square | 25 | 31 |  |  | Left Down Triangle Right Square Cross Square |
| 25 | Level 4 (chain start) | Down Down Up Triangle Circle | 26 |  |  |  | Down Down Cross Up Triangle Circle |
| 26 | Level 4 (chain start) | Left Left Circle Circle Circle | 27 | 33 |  |  | Left Left Left Circle Circle Circle |
| 27 | Level 4 (chain start) | Left Down Triangle Triangle Circle | 28 |  |  |  | Left Down Triangle Left Left Triangle Circle |
| 28 | Level 4 (chain start) | Right Up Circle Circle Square | 29 | 35 |  |  | Right Right Up Circle Circle Right Square |
| 29 | Level 4 (chain start) | Left Left Cross Circle Cross | 30 |  |  |  | Left Left Cross Circle Down Cross |
| 30 | Level 4 (chain start) | Up Up Triangle Square Triangle |  |  | yes |  | Up Up Triangle Right Square Triangle |
| 31 | Just route 1 | Up Left Square Cross Cross | 32 |  |  |  | Up Left Square Cross Circle Up Cross |
| 32 | Just route 1 | Down Up Right Circle Triangle Triangle | 33 | 37 |  | Down Up Circle Triangle Triangle | Down Up Right Circle Left Triangle |
| 33 | Just route 1 | Down Down Circle Up Circle Circle | 34 |  |  | Down Down Circle Up Circle |  |
| 34 | Just route 1 | Right Up Triangle Up Triangle | 35 | 39 |  |  | Right Up Triangle Up Circle Up Triangle |
| 35 | Just route 1 | Up Up Triangle Up Cross | 36 |  |  |  | Up Up Square Triangle Up Cross |
| 36 | Just route 1 | Down Down Circle Cross Triangle |  |  | yes |  | Down Down Up Down Circle Cross Triangle |
| 37 | Just route 2 | Left Left Left Cross Cross Cross | 38 |  |  |  | Left Left Circle Left Cross Cross Cross |
| 38 | Just route 2 | Down Left Left Square Square Circle | 39 | 41 |  |  | Down Up Left Left Square Square Circle |
| 39 | Just route 2 | Up Up Circle Down Circle Cross | 40 |  |  |  |  |
| 40 | Just route 2 | Up Right Down Circle Cross Triangle |  |  | yes |  | Up Right Down Right Circle Cross Triangle |
| 41 | Just route 3 | Left Left Circle Circle Up Down Triangle | 42 |  |  |  | Left Circle Circle Circle Up Down Triangle |
| 42 | Just route 3 | Right Up Circle Right Cross Left Square |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Down Circle Triangle |  |  |
| 51 | Single | Right Right Left Triangle |  | Right Right Left Square Triangle |
| 52 | Single | Up Up Square | Up Square | Up Up Up Square |
| 53 | Pair | Up Down Cross Up Circle Cross |  |  |
| 54 | Pair | Right Right Up Up Square Cross Square |  |  |
| 55 | Pair | Left Right Circle Triangle Circle |  | Left Right Down Triangle Circle |
| 56 | Pair | Left Left Down Circle Square Square |  |  |
| 57 | Pair | Down Left Triangle Triangle Square |  | Down Left Triangle Up Square |
| 58 | Pair | Left Up Right Cross Cross Square |  |  |
| 59 | Pair | Up Right Cross Triangle |  | Up Right Cross Circle Triangle |
| 60 | Pair | Right Right Cross Cross Circle |  | Right Right Down Cross Circle |
| 61 | Pair | Left Left Circle Circle |  | Left Square Left Circle Circle |
| 62 | Pair | Down Down Triangle Cross |  | Down Up Down Triangle Cross |
| 63 | Pair | Right Down Square |  | Right Cross Down Cross Square |
| 64 | Pair | Up Left Down Circle |  | Up Left Down Cross Circle |
| 65 | Chain 1 (step 1) | Down Down Circle Circle Square |  | Down Down Down Circle Right Square |
| 66 | Chain 1 (step 2) | Down Left Cross Circle Circle |  | Down Left Cross Up Circle |
| 67 | Chain 1 (step 3) | Up Up Square Square Down Circle |  |  |
| 68 | Chain 1 (step 4) | Down Down Cross Cross Up Cross Square |  | Down Down Up Cross Up Cross Square |
| 69 | Chain 2 (step 1) | Up Up Up Right Square |  | Up Up Cross Up Right Square |
| 70 | Chain 2 (step 2) | Left Left Down Circle Cross |  | Left Left Triangle Down Circle Cross |
| 71 | Chain 2 (step 3) | Right Right Circle Up Circle |  | Right Right Up Circle Up Circle |
| 72 | Chain 2 (step 4) | Up Down Cross Left Square |  |  |
| 73 | Chain 3 (step 1) | Right Right Triangle Triangle |  | Right Circle Up Right Triangle Triangle |
| 74 | Chain 3 (step 2) | Right Up Triangle Square |  | Right Up Triangle Circle Square |
| 75 | Chain 3 (step 3) | Down Down Down Square Square |  | Down Down Cross Down Square Square |
| 76 | Chain 3 (step 4) | Left Up Down Circle Cross |  |  |
| 77 | Chain 4 (step 1) | Left Left Triangle |  | Left Cross Down Left Triangle |
| 78 | Chain 4 (step 2) | Up Down Square |  | Up Triangle Left Down Square |
| 79 | Chain 4 (step 3) | Left Left Square Square |  | Left Left Square Circle Square |
| 80 | Chain 4 (step 4) | Up Right Circle Cross |  | Up Right Down Circle Right Cross |

### Tsutomu

Source: rebalanced. Tempo: 130 BPM. Commands different from the original: 5 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Left Triangle | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Left Up Up Square | 3 | 7 |  |  | Left Cross Up Square |
| 3 | Level 0 (chain start) | Right Up Left Circle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Up Cross Cross Cross |  |  | yes |  | Up Right Cross Cross |
| 5 | Level 1 (chain start) | Down Left Cross | 6 |  |  |  | Down Circle Cross |
| 6 | Level 1 (chain start) | Right Left Right Triangle | 7 | 13 |  |  | Right Left Triangle Triangle |
| 7 | Level 1 (chain start) | Left Right Up Cross | 8 |  |  |  |  |
| 8 | Level 1 (chain start) | Left Down Right Down Circle | 9 | 15 |  |  | Left Circle Right Down Circle |
| 9 | Level 1 (chain start) | Right Down Left Down Cross | 10 |  |  |  | Right Down Left Cross Cross |
| 10 | Level 1 (chain start) | Down Up Circle Triangle |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Right Left Up Circle | 12 |  |  |  | Right Left Circle Circle |
| 12 | Level 2 (chain start) | Left Down Up Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Right Right Up Left Square | 14 |  |  |  | Right Right Up Triangle Square |
| 14 | Level 2 (chain start) | Up Left Right Left Square | 15 | 21 |  |  | Up Circle Right Left Square |
| 15 | Level 2 (chain start) | Right Up Down Right Square | 16 |  |  |  | Right Up Down Square Square |
| 16 | Level 2 (chain start) | Up Up Triangle Triangle |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Right Left Right Cross | 18 |  |  |  | Right Left Right Right Cross |
| 18 | Level 3 (chain start) | Left Down Right Down Triangle | 19 | 25 |  |  | Left Circle Right Triangle Triangle |
| 19 | Level 3 (chain start) | Up Down Left Right Cross | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Down Up Down Down Left Circle | 21 | 27 |  |  | Down Up Down Down Circle Circle |
| 21 | Level 3 (chain start) | Right Down Down Down Cross | 22 |  |  |  | Right Circle Down Cross Cross |
| 22 | Level 3 (chain start) | Up Down Down Square Circle |  |  | yes |  | Up Down Square Down Square Circle |
| 23 | Level 4 (chain start) | Right Right Down Right Square | 24 |  |  |  | Right Right Down Right Circle Circle Square |
| 24 | Level 4 (chain start) | Left Up Right Down Circle | 25 | 31 |  |  | Left Up Circle Right Down Circle |
| 25 | Level 4 (chain start) | Down Left Down Right Triangle | 26 |  |  |  | Down Left Down Right Triangle Triangle |
| 26 | Level 4 (chain start) | Left Up Right Up Left Cross | 27 | 33 |  |  | Left Up Right Up Square Cross |
| 27 | Level 4 (chain start) | Right Left Right Left Right Triangle | 28 |  |  |  | Right Cross Cross Left Right Triangle |
| 28 | Level 4 (chain start) | Left Right Left Right Left Circle | 29 | 35 |  |  | Left Right Circle Right Left Circle |
| 29 | Level 4 (chain start) | Right Down Up Up Circle | 30 |  |  |  | Right Down Up Up Square Circle |
| 30 | Level 4 (chain start) | Left Down Right Cross Cross |  |  | yes |  | Left Down Right Up Cross Cross |
| 31 | Just route 1 | Right Up Up Up Cross | 32 |  |  |  | Right Up Triangle Up Circle Cross |
| 32 | Just route 1 | Right Left Right Up Left Circle | 33 | 37 |  |  | Right Left Right Up Circle Circle |
| 33 | Just route 1 | Down Up Left Left Up Cross | 34 |  |  |  | Down Up Circle Left Left Up Cross |
| 34 | Just route 1 | Left Down Up Right Down Square | 35 | 39 |  |  | Left Down Square Right Down Square |
| 35 | Just route 1 | Left Up Left Down Down Cross | 36 |  |  |  | Left Up Left Down Cross Circle Cross |
| 36 | Just route 1 | Right Right Right Down Triangle Cross |  |  | yes |  | Right Right Right Down Down Triangle Cross |
| 37 | Just route 2 | Right Down Left Down Down Triangle | 38 |  |  |  | Right Down Left Down Circle Triangle |
| 38 | Just route 2 | Down Down Up Right Down Left Cross | 39 | 41 |  |  | Circle Down Up Right Down Triangle Cross |
| 39 | Just route 2 | Down Right Right Up Left Down Circle | 40 |  |  |  | Triangle Right Right Up Left Down Circle |
| 40 | Just route 2 | Left Left Up Down Square Square |  |  | yes |  | Left Left Cross Down Square Square |
| 41 | Just route 3 | Left Up Right Down Down Down Square | 42 |  |  |  | Left Up Right Down Circle Triangle Square |
| 42 | Just route 3 | Down Left Triangle Up Circle |  |  | yes |  | Down Down Left Triangle Up Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Up Down Square Circle |  | Up Cross Square Circle |
| 51 | Single | Up Circle Down Circle |  |  |
| 52 | Single | Triangle Triangle Square |  | Triangle Down Triangle Square |
| 53 | Pair | Left Right Triangle Circle |  | Left Down Right Down Triangle Circle |
| 54 | Pair | Left Left Triangle Square |  | Left Right Left Triangle Square |
| 55 | Pair | Right Right Right Circle Circle | Right Circle Circle |  |
| 56 | Pair | Triangle Circle Circle Circle |  | Triangle Circle Right Left Down Circle |
| 57 | Pair | Up Up Down Cross |  | Up Up Down Right Square Cross |
| 58 | Pair | Left Up Triangle Down Cross | Left Down Cross |  |
| 59 | Pair | Down Up Triangle Triangle | Down Up Triangle | Down Up Circle Right Triangle |
| 60 | Pair | Up Down Triangle Square |  | Up Down Down Triangle Square |
| 61 | Pair | Down Down Down Cross | Down Down Cross | Down Down Left Triangle Cross |
| 62 | Pair | Up Down Triangle Triangle |  | Up Up Down Triangle Triangle |
| 63 | Pair | Right Down Down Circle |  | Right Down Down Square Circle |
| 64 | Pair | Left Up Circle Circle | Left Up Circle | Left Up Down Circle Circle |
| 65 | Chain 1 (step 1) | Right Left Right Triangle Square |  |  |
| 66 | Chain 1 (step 2) | Up Down Up Down Cross Cross |  | Up Down Up Circle Cross Cross |
| 67 | Chain 1 (step 3) | Down Down Right Circle Circle Circle |  | Down Down Right Down Circle Circle |
| 68 | Chain 1 (step 4) | Right Circle Down Circle Down Circle |  |  |
| 69 | Chain 2 (step 1) | Up Right Cross Left Cross |  | Up Up Right Cross Left Cross |
| 70 | Chain 2 (step 2) | Down Right Down Circle Cross |  |  |
| 71 | Chain 2 (step 3) | Left Right Cross Left Square |  | Left Right Cross Left Cross Square |
| 72 | Chain 2 (step 4) | Right Cross Down Cross Circle |  | Right Right Down Cross Circle |
| 73 | Chain 3 (step 1) | Left Square Right Down Triangle |  | Left Left Square Right Down Triangle |
| 74 | Chain 3 (step 2) | Right Square Square Circle |  | Right Square Up Right Circle |
| 75 | Chain 3 (step 3) | Right Right Right Triangle |  | Right Triangle Right Right Triangle |
| 76 | Chain 3 (step 4) | Left Up Right Up Triangle |  | Circle Circle Right Up Triangle |
| 77 | Chain 4 (step 1) | Right Circle Right Cross |  | Right Right Circle Right Cross |
| 78 | Chain 4 (step 2) | Down Square Square |  | Down Right Up Square Square |
| 79 | Chain 4 (step 3) | Down Cross Right Circle |  | Down Down Cross Right Circle |
| 80 | Chain 4 (step 4) | Up Circle Up Circle |  | Up Cross Up Circle Up Circle |

### Kelly

Source: rebalanced. Tempo: 100 BPM. Commands different from the original: 37 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Right Circle | 2 |  |  | Circle | Right Square Circle |
| 2 | Level 0 (chain start) | Left Down Circle | 3 | 7 |  |  | Left Triangle Down Circle |
| 3 | Level 0 (chain start) | Circle Right Cross | 4 |  |  | Right Cross | Right Right Up Cross |
| 4 | Level 0 (chain start) | Down Down Cross |  |  | yes |  | Down Down Square Cross |
| 5 | Level 1 (chain start) | Right Left Cross | 6 |  |  |  | Right Left Right Right Cross |
| 6 | Level 1 (chain start) | Right Right Cross | 7 | 13 |  |  | Right Square Square Right Cross |
| 7 | Level 1 (chain start) | Up Right Left Square | 8 |  |  | Up Right Square | Up Up Right Left Square |
| 8 | Level 1 (chain start) | Down Right Square | 9 | 15 |  |  | Square Down Cross Right Square |
| 9 | Level 1 (chain start) | Right Right Right Triangle | 10 |  |  |  | Right Cross Right Down Right Triangle |
| 10 | Level 1 (chain start) | Left Left Left Triangle |  |  | yes |  | Triangle Left Left Left Circle Triangle |
| 11 | Level 2 (chain start) | Down Down Circle Circle | 12 |  |  | Down Down Circle | Down Down Down Circle Circle |
| 12 | Level 2 (chain start) | Up Square Up Left Circle | 13 | 19 |  | Up Up Circle |  |
| 13 | Level 2 (chain start) | Down Square Right Square | 14 |  |  |  | Down Down Square Right Down Square |
| 14 | Level 2 (chain start) | Right Right Square Up Square | 15 | 21 |  | Right Square Up Square | Right Up Square Up Square Square |
| 15 | Level 2 (chain start) | Down Down Circle Down Circle | 16 |  |  | Down Circle Down Circle | Down Down Down Circle Down Circle |
| 16 | Level 2 (chain start) | Down Circle Right Circle |  |  | yes |  | Down Up Circle Down Right Circle |
| 17 | Level 3 (chain start) | Left Left Left Up Cross | 18 |  |  | Left Left Up Cross | Left Cross Left Right Up Cross |
| 18 | Level 3 (chain start) | Triangle Up Left Up Cross | 19 | 25 |  | Up Left Up Cross | Triangle Up Down Left Up Cross |
| 19 | Level 3 (chain start) | Up Down Up Triangle | 20 |  |  |  | Up Down Up Circle Up Triangle |
| 20 | Level 3 (chain start) | Down Down Down Triangle Up Triangle | 21 | 27 |  | Down Down Down Triangle Triangle | Down Down Down Triangle Down Triangle Triangle |
| 21 | Level 3 (chain start) | Down Cross Down Down Cross | 22 |  |  | Down Cross Down Cross | Down Circle Down Cross Down Cross |
| 22 | Level 3 (chain start) | Cross Up Up Down Up Cross |  |  | yes | Cross Up Up Cross |  |
| 23 | Level 4 (chain start) | Up Cross Up Left Circle | 24 |  |  | Up Up Left Circle | Up Left Cross Up Left Circle |
| 24 | Level 4 (chain start) | Right Right Square Right Left Circle | 25 | 31 |  | Right Right Left Circle | Right Square Right Left Triangle Circle |
| 25 | Level 4 (chain start) | Up Cross Up Left Down Triangle | 26 |  |  | Up Left Down Triangle |  |
| 26 | Level 4 (chain start) | Triangle Up Up Up Right Triangle | 27 | 33 |  | Up Up Right Triangle |  |
| 27 | Level 4 (chain start) | Right Right Left Right Left Circle | 28 |  |  | Right Left Right Circle | Right Right Triangle Left Right Circle |
| 28 | Level 4 (chain start) | Left Left Circle Left Right Down Circle | 29 | 35 |  | Left Left Right Down Circle | Left Left Triangle Circle Right Down Circle |
| 29 | Level 4 (chain start) | Up Right Up Triangle Left Triangle | 30 |  |  | Up Up Triangle Left Triangle | Up Up Right Up Triangle Left Triangle |
| 30 | Level 4 (chain start) | Left Up Square Down Down Triangle |  |  | yes | Left Up Down Down Triangle | Left Up Triangle Square Down Down Triangle |
| 31 | Just route 1 | Right Right Left Down Circle Triangle | 32 |  |  | Right Left Down Triangle | Cross Right Left Down Circle Triangle |
| 32 | Just route 1 | Up Down Down Up Up Circle Triangle | 33 | 37 |  | Up Down Up Up Triangle |  |
| 33 | Just route 1 | Left Right Right Down Down Square | 34 |  |  | Left Right Down Down Square | Square Circle Left Right Down Down Square |
| 34 | Just route 1 | Up Up Down Square Down Square | 35 | 39 |  | Up Down Square Down Square | Up Up Down Up Square Down Square |
| 35 | Just route 1 | Down Circle Up Up Circle | 36 |  |  |  | Down Circle Cross Down Up Up Circle |
| 36 | Just route 1 | Up Circle Right Right Down Up Circle |  |  | yes | Up Circle Right Up Circle |  |
| 37 | Just route 2 | Down Down Left Circle Circle Circle | 38 |  |  | Down Left Circle Circle Circle | Down Down Down Left Circle Circle Circle |
| 38 | Just route 2 | Right Left Right Down Down Circle | 39 | 41 |  |  | Square Right Left Right Down Down Circle |
| 39 | Just route 2 | Right Left Left Right Right Cross | 40 |  |  |  | Circle Left Left Right Right Circle Cross |
| 40 | Just route 2 | Right Right Left Left Up Up Cross |  |  | yes |  | Right Right Cross Left Up Up Cross |
| 41 | Just route 3 | Left Down Right Down Down Square | 42 |  |  |  | Left Triangle Circle Right Down Down Square |
| 42 | Just route 3 | Left Right Up Up Down Down Square |  |  | yes |  | Left Right Triangle Up Down Down Square |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Right Right Circle Circle | Left Right Circle Circle |  |
| 51 | Single | Down Down Right Square |  | Down Right Down Right Circle Square |
| 52 | Single | Down Down Down Triangle | Down Down Triangle | Down Down Triangle Down Triangle |
| 53 | Pair | Down Circle Down Up Circle |  | Down Circle Up Square Down Up Circle |
| 54 | Pair | Right Down Left Cross Left Cross |  | Right Right Down Left Cross Left Cross |
| 55 | Pair | Up Up Left Left Cross |  | Up Up Left Left Square Square Cross |
| 56 | Pair | Up Up Up Square Square |  | Up Up Up Right Down Square Square |
| 57 | Pair | Left Triangle Down Up Triangle | Left Triangle Up Triangle | Left Triangle Down Down Up Triangle |
| 58 | Pair | Up Triangle Down Down Triangle |  | Square Up Up Triangle Down Down Triangle |
| 59 | Pair | Down Down Down Cross | Down Down Cross | Down Triangle Up Down Cross |
| 60 | Pair | Up Up Up Up Circle | Up Up Up Circle | Up Cross Up Up Left Circle |
| 61 | Pair | Up Circle Right Circle | Up Right Circle | Up Up Circle Right Circle |
| 62 | Pair | Right Down Right Triangle | Right Down Triangle | Right Square Down Down Triangle |
| 63 | Pair | Up Up Circle Down Cross | Up Down Cross |  |
| 64 | Pair | Left Circle Right Square | Left Right Square | Left Left Circle Right Square |
| 65 | Chain 1 (step 1) | Circle Down Right Left Circle |  | Down Circle Down Square Right Left Circle |
| 66 | Chain 1 (step 2) | Cross Left Right Right Cross |  | Cross Left Right Down Right Right Cross |
| 67 | Chain 1 (step 3) | Square Left Right Down Down Square |  | Square Left Right Down Down Square Square |
| 68 | Chain 1 (step 4) | Triangle Triangle Down Down Left Up Triangle |  | Left Triangle Down Down Left Up Triangle |
| 69 | Chain 2 (step 1) | Down Up Up Up Circle |  | Down Up Square Square Up Up Circle |
| 70 | Chain 2 (step 2) | Down Down Down Left Cross |  | Triangle Down Down Left Down Left Cross |
| 71 | Chain 2 (step 3) | Left Right Left Right Square Square |  | Circle Left Right Left Right Square Square |
| 72 | Chain 2 (step 4) | Up Down Up Down Triangle Triangle |  | Up Down Up Up Down Triangle Triangle |
| 73 | Chain 3 (step 1) | Down Up Left Circle |  | Down Down Up Left Circle Circle |
| 74 | Chain 3 (step 2) | Left Right Left Cross |  | Triangle Left Square Right Left Cross |
| 75 | Chain 3 (step 3) | Down Down Down Down Triangle |  | Down Down Circle Down Down Triangle Triangle |
| 76 | Chain 3 (step 4) | Down Square Down Left Square |  | Down Square Down Down Up Left Square |
| 77 | Chain 4 (step 1) | Right Left Left Left Circle | Right Left Circle | Right Right Triangle Left Circle |
| 78 | Chain 4 (step 2) | Right Square Right Cross | Right Right Cross | Right Right Square Right Cross |
| 79 | Chain 4 (step 3) | Right Left Right Triangle |  | Circle Right Left Right Left Triangle |
| 80 | Chain 4 (step 4) | Left Left Up Square |  | Left Square Left Left Up Square |

### Shorty

Source: rebalanced. Tempo: 120 BPM. Commands different from the original: 17 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Square Circle | 2 |  |  | Circle | Square Triangle Circle |
| 2 | Level 0 (chain start) | Circle Square | 3 | 7 |  | Square | Circle Circle Square |
| 3 | Level 0 (chain start) | Cross Triangle Triangle | 4 |  |  | Triangle Triangle | Cross Triangle Up Triangle |
| 4 | Level 0 (chain start) | Circle Circle Triangle |  |  | yes |  | Circle Down Triangle |
| 5 | Level 1 (chain start) | Triangle Cross Cross | 6 |  |  | Cross Cross | Right Triangle Cross Cross |
| 6 | Level 1 (chain start) | Down Circle Square | 7 | 13 |  | Circle Square | Square Left Circle Square |
| 7 | Level 1 (chain start) | Square Square Circle | 8 |  |  |  | Square Square Up Square Circle |
| 8 | Level 1 (chain start) | Triangle Triangle Circle | 9 | 15 |  |  | Triangle Circle Triangle Circle |
| 9 | Level 1 (chain start) | Circle Circle Right Circle | 10 |  |  |  | Circle Circle Right Triangle Circle |
| 10 | Level 1 (chain start) | Cross Cross Down Cross |  |  | yes |  | Cross Square Cross Square Cross |
| 11 | Level 2 (chain start) | Cross Circle Cross | 12 |  |  | Circle Cross | Cross Circle Right Cross |
| 12 | Level 2 (chain start) | Circle Square Left Circle | 13 | 19 |  |  | Triangle Circle Square Left Circle |
| 13 | Level 2 (chain start) | Cross Cross Up Square | 14 |  |  |  | Cross Cross Up Down Square |
| 14 | Level 2 (chain start) | Triangle Triangle Down Cross | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Cross Circle Down Circle | 16 |  |  |  | Cross Square Circle Down Circle |
| 16 | Level 2 (chain start) | Circle Circle Right Right Cross |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Circle Left Circle Circle Cross | 18 |  |  | Circle Circle Cross | Right Circle Right Circle Cross |
| 18 | Level 3 (chain start) | Square Square Left Left Square | 19 | 25 |  | Square Square Left Square | Triangle Up Square Square Left Square |
| 19 | Level 3 (chain start) | Square Circle Cross Down Circle | 20 |  |  | Circle Cross Down Circle | Square Square Circle Cross Down Circle |
| 20 | Level 3 (chain start) | Circle Triangle Up Circle | 21 | 27 |  |  | Up Circle Triangle Triangle Up Circle |
| 21 | Level 3 (chain start) | Square Square Left Circle | 22 |  |  |  | Right Circle Square Square Left Circle |
| 22 | Level 3 (chain start) | Circle Circle Left Left Square |  |  | yes |  | Square Circle Circle Square Left Square |
| 23 | Level 4 (chain start) | Triangle Up Triangle Up Triangle | 24 |  |  | Triangle Triangle Up Triangle | Up Triangle Up Triangle Up Triangle |
| 24 | Level 4 (chain start) | Up Cross Cross Up Triangle | 25 | 31 |  | Cross Cross Up Triangle | Up Cross Cross Up Right Triangle |
| 25 | Level 4 (chain start) | Right Circle Circle Right Right Circle | 26 |  |  | Circle Circle Right Right Circle | Circle Circle Circle Up Right Right Circle |
| 26 | Level 4 (chain start) | Square Square Cross Left Left Square | 27 | 33 |  | Square Square Left Left Square | Square Square Left Cross Left Left Square |
| 27 | Level 4 (chain start) | Triangle Square Left Left Triangle | 28 |  |  | Triangle Square Left Triangle | Left Circle Triangle Square Left Triangle |
| 28 | Level 4 (chain start) | Right Triangle Down Circle Right Triangle | 29 | 35 |  | Triangle Circle Right Triangle |  |
| 29 | Level 4 (chain start) | Circle Square Left Right Circle | 30 |  |  |  | Circle Down Circle Square Left Right Circle |
| 30 | Level 4 (chain start) | Triangle Cross Up Up Down Cross |  |  | yes | Triangle Cross Up Down Cross | Triangle Up Cross Up Up Down Cross |
| 31 | Just route 1 | Square Square Left Left Left Cross | 32 |  |  |  | Square Square Square Left Left Left Cross |
| 32 | Just route 1 | Triangle Circle Right Right Right Circle | 33 | 37 |  |  | Triangle Circle Circle Right Right Right Circle |
| 33 | Just route 1 | Triangle Square Down Down Cross | 34 |  |  |  | Down Square Triangle Square Down Down Cross |
| 34 | Just route 1 | Square Triangle Up Up Cross | 35 | 39 |  |  | Square Triangle Triangle Up Up Left Cross |
| 35 | Just route 1 | Circle Cross Up Up Square | 36 |  |  |  | Up Circle Cross Square Up Up Square |
| 36 | Just route 1 | Triangle Square Right Right Circle |  |  | yes |  | Cross Left Triangle Square Right Right Circle |
| 37 | Just route 2 | Square Cross Down Down Right Circle | 38 |  |  |  | Square Cross Down Down Down Right Circle |
| 38 | Just route 2 | Triangle Circle Right Down Left Square | 39 | 41 |  |  | Triangle Circle Square Right Down Left Square |
| 39 | Just route 2 | Square Triangle Right Up Cross | 40 |  |  |  | Left Square Square Triangle Right Up Cross |
| 40 | Just route 2 | Triangle Cross Down Up Down Cross |  |  | yes |  | Square Triangle Cross Down Up Down Cross |
| 41 | Just route 3 | Cross Square Up Right Down Cross | 42 |  |  |  | Cross Square Circle Up Right Down Cross |
| 42 | Just route 3 | Square Triangle Right Down Left Up Circle |  |  | yes |  | Square Triangle Circle Down Left Up Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Circle Circle Down Cross |  | Circle Circle Down Triangle Cross |
| 51 | Single | Triangle Triangle Up Triangle |  |  |
| 52 | Single | Square Circle Circle | Circle Circle | Square Down Circle Circle |
| 53 | Pair | Circle Circle Right Down Left Up Circle |  | Circle Circle Triangle Square Left Up Circle |
| 54 | Pair | Square Square Left Down Right Up Square |  | Square Square Triangle Down Right Up Square |
| 55 | Pair | Circle Square Right Left Circle |  | Circle Square Triangle Right Left Circle |
| 56 | Pair | Triangle Cross Up Down Triangle |  | Triangle Cross Cross Down Triangle |
| 57 | Pair | Cross Triangle Up Cross |  | Circle Left Cross Triangle Up Cross |
| 58 | Pair | Cross Circle Up Cross |  | Cross Circle Left Circle Up Cross |
| 59 | Pair | Square Square Right Circle |  | Square Right Square Right Circle |
| 60 | Pair | Circle Circle Left Square |  | Circle Up Circle Circle Left Square |
| 61 | Pair | Triangle Circle Cross |  | Down Down Triangle Circle Cross |
| 62 | Pair | Circle Triangle Square |  | Left Circle Circle Triangle Square |
| 63 | Pair | Square Square Circle |  | Square Down Up Square Circle |
| 64 | Pair | Triangle Triangle Cross |  | Square Triangle Up Triangle Cross |
| 65 | Chain 1 (step 1) | Triangle Circle Right Down Cross |  | Triangle Circle Circle Right Down Cross |
| 66 | Chain 1 (step 2) | Cross Square Left Up Triangle |  | Square Cross Square Left Up Triangle |
| 67 | Chain 1 (step 3) | Triangle Circle Right Down Left Square |  |  |
| 68 | Chain 1 (step 4) | Square Triangle Up Right Down Left Square |  | Square Triangle Up Right Down Circle Square |
| 69 | Chain 2 (step 1) | Circle Circle Down Triangle |  | Circle Down Square Circle Down Triangle |
| 70 | Chain 2 (step 2) | Cross Cross Down Left Square |  | Circle Cross Cross Down Left Square |
| 71 | Chain 2 (step 3) | Square Square Left Up Triangle |  | Square Square Cross Left Up Triangle |
| 72 | Chain 2 (step 4) | Triangle Triangle Up Right Down Cross |  |  |
| 73 | Chain 3 (step 1) | Circle Square Left Square |  | Up Triangle Circle Square Left Square |
| 74 | Chain 3 (step 2) | Square Cross Down Cross |  | Square Cross Down Down Cross |
| 75 | Chain 3 (step 3) | Cross Circle Left Circle |  | Cross Triangle Up Circle Left Circle |
| 76 | Chain 3 (step 4) | Circle Triangle Up Triangle |  | Up Left Circle Triangle Up Triangle |
| 77 | Chain 4 (step 1) | Circle Square |  | Circle Right Right Square |
| 78 | Chain 4 (step 2) | Square Square Down Cross |  | Cross Down Square Square Down Cross |
| 79 | Chain 4 (step 3) | Circle Square Left Triangle |  | Triangle Circle Square Left Up Triangle |
| 80 | Chain 4 (step 4) | Cross Cross Up Triangle |  | Square Cross Cross Up Up Triangle |

### Kitty-N

Source: rebalanced. Tempo: 132 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Triangle | 2 |  |  |  | Up Down Triangle |
| 2 | Level 0 (chain start) | Square Triangle | 3 | 7 |  |  | Right Triangle |
| 3 | Level 0 (chain start) | Square Down Square | 4 |  |  |  | Square Circle Square |
| 4 | Level 0 (chain start) | Triangle Down Up Triangle |  |  | yes |  | Triangle Circle Up Triangle |
| 5 | Level 1 (chain start) | Square Circle | 6 |  |  |  | Square Left Left Circle |
| 6 | Level 1 (chain start) | Circle Up Square | 7 | 13 |  |  | Triangle Circle Up Square |
| 7 | Level 1 (chain start) | Triangle Right Triangle | 8 |  |  |  | Triangle Right Right Triangle |
| 8 | Level 1 (chain start) | Square Up Up Square | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Triangle Right Left Triangle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Square Down Right Square |  |  | yes |  | Square Triangle Right Square |
| 11 | Level 2 (chain start) | Down Circle Down Triangle | 12 |  |  | Circle Down Triangle | Down Triangle Circle Down Triangle |
| 12 | Level 2 (chain start) | Triangle Left Left Circle | 13 | 19 |  | Triangle Left Circle |  |
| 13 | Level 2 (chain start) | Square Down Down Circle | 14 |  |  |  | Square Down Left Down Circle |
| 14 | Level 2 (chain start) | Circle Right Right Square | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Triangle Down Up Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Square Right Left Triangle |  |  | yes |  | Square Circle Left Triangle |
| 17 | Level 3 (chain start) | Cross Right Left Right Square | 18 |  |  | Cross Right Square | Triangle Right Cross Right Square |
| 18 | Level 3 (chain start) | Triangle Up Down Cross | 19 | 25 |  | Triangle Up Cross | Triangle Up Up Down Cross |
| 19 | Level 3 (chain start) | Circle Circle Left Right Triangle | 20 |  |  | Circle Left Right Triangle | Left Circle Circle Left Right Triangle |
| 20 | Level 3 (chain start) | Triangle Up Down Circle | 21 | 27 |  |  | Triangle Up Down Up Circle |
| 21 | Level 3 (chain start) | Square Left Left Right Square | 22 |  |  |  | Square Triangle Left Right Square |
| 22 | Level 3 (chain start) | Circle Up Down Down Circle |  |  | yes |  | Up Circle Up Down Down Circle |
| 23 | Level 4 (chain start) | Circle Down Down Up Cross | 24 |  |  | Circle Down Up Cross | Down Right Circle Down Up Cross |
| 24 | Level 4 (chain start) | Left Triangle Left Right Square | 25 | 31 |  | Triangle Left Right Square | Left Up Triangle Left Right Square |
| 25 | Level 4 (chain start) | Right Square Right Down Cross | 26 |  |  | Square Right Down Cross | Right Square Right Right Down Cross |
| 26 | Level 4 (chain start) | Triangle Left Left Down Down Cross | 27 | 33 |  | Triangle Left Down Down Cross | Circle Triangle Left Down Down Cross |
| 27 | Level 4 (chain start) | Circle Down Up Down Circle | 28 |  |  |  | Triangle Circle Down Up Up Down Circle |
| 28 | Level 4 (chain start) | Triangle Right Left Right Triangle | 29 | 35 |  |  | Right Triangle Right Left Right Triangle |
| 29 | Level 4 (chain start) | Circle Up Down Up Up Triangle | 30 |  |  | Circle Up Down Up Triangle |  |
| 30 | Level 4 (chain start) | Triangle Left Left Right Right Circle |  |  | yes |  |  |
| 31 | Just route 1 | Circle Up Up Left Triangle | 32 |  |  | Circle Up Left Triangle | Square Circle Up Down Left Triangle |
| 32 | Just route 1 | Square Right Up Right Cross | 33 | 37 |  |  | Square Right Up Down Right Cross |
| 33 | Just route 1 | Cross Right Left Up Square | 34 |  |  |  | Right Cross Right Left Up Square |
| 34 | Just route 1 | Triangle Down Up Down Right Square | 35 | 39 |  | Triangle Down Up Right Square | Triangle Down Up Up Down Right Square |
| 35 | Just route 1 | Circle Down Up Down Up Triangle | 36 |  |  |  |  |
| 36 | Just route 1 | Triangle Left Down Down Left Circle |  |  | yes |  | Triangle Triangle Down Down Left Circle |
| 37 | Just route 2 | Cross Down Right Left Down Triangle | 38 |  |  | Cross Down Left Down Triangle | Square Cross Down Left Down Right Triangle |
| 38 | Just route 2 | Circle Up Right Left Up Cross | 39 | 41 |  |  | Circle Up Right Right Left Up Cross |
| 39 | Just route 2 | Cross Up Right Up Right Triangle | 40 |  |  |  | Cross Cross Up Right Up Right Triangle |
| 40 | Just route 2 | Square Left Up Down Left Cross |  |  | yes |  |  |
| 41 | Just route 3 | Square Left Down Right Up Circle | 42 |  |  |  |  |
| 42 | Just route 3 | Triangle Up Left Right Down Square |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Square Up Down Triangle |  | Square Cross Down Triangle |
| 51 | Single | Triangle Down Down Circle | Triangle Down Circle |  |
| 52 | Single | Circle Cross Right Square | Cross Square |  |
| 53 | Pair | Cross Right Down Right Down Square |  |  |
| 54 | Pair | Square Up Right Down Right Triangle |  | Square Circle Right Down Right Triangle |
| 55 | Pair | Square Left Up Left Circle |  |  |
| 56 | Pair | Triangle Down Left Down Cross |  |  |
| 57 | Pair | Cross Up Up Down Triangle |  |  |
| 58 | Pair | Square Right Right Left Cross |  |  |
| 59 | Pair | Triangle Right Left Square |  | Cross Triangle Right Left Square |
| 60 | Pair | Square Down Up Cross |  | Square Down Up Up Cross |
| 61 | Pair | Cross Up Up Circle |  | Cross Up Up Left Circle |
| 62 | Pair | Circle Down Down Square |  | Down Circle Down Down Square |
| 63 | Pair | Circle Right Triangle |  | Right Left Circle Right Triangle |
| 64 | Pair | Triangle Left Cross |  | Left Triangle Right Left Cross |
| 65 | Chain 1 (step 1) | Triangle Right Down Right Circle |  | Triangle Right Down Down Right Circle |
| 66 | Chain 1 (step 2) | Square Up Left Down Cross |  |  |
| 67 | Chain 1 (step 3) | Circle Left Down Up Right Triangle |  | Circle Triangle Down Up Right Triangle |
| 68 | Chain 1 (step 4) | Cross Down Right Left Up Square |  |  |
| 69 | Chain 2 (step 1) | Square Down Right Cross |  | Square Down Left Right Cross |
| 70 | Chain 2 (step 2) | Circle Up Left Cross |  | Up Circle Up Left Cross |
| 71 | Chain 2 (step 3) | Circle Down Right Down Triangle |  | Cross Circle Down Right Down Triangle |
| 72 | Chain 2 (step 4) | Square Left Up Left Up Triangle |  |  |
| 73 | Chain 3 (step 1) | Circle Down Down Cross |  | Square Circle Down Down Cross |
| 74 | Chain 3 (step 2) | Cross Up Down Square |  | Up Cross Up Down Square |
| 75 | Chain 3 (step 3) | Square Left Right Triangle |  | Square Left Right Right Triangle |
| 76 | Chain 3 (step 4) | Triangle Right Right Up Circle |  |  |
| 77 | Chain 4 (step 1) | Cross Down Triangle |  | Cross Down Down Up Triangle |
| 78 | Chain 4 (step 2) | Triangle Up Up Circle |  | Up Triangle Up Up Circle |
| 79 | Chain 4 (step 3) | Circle Right Right Cross |  | Circle Right Right Up Cross |
| 80 | Chain 4 (step 4) | Cross Down Up Square |  | Cross Down Up Right Square |

### Hiro

Source: rebalanced. Tempo: 123 BPM. Commands different from the original: 1 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Up Cross | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Right Right Square | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Down Up Triangle | 4 |  |  |  | Circle Up Triangle |
| 4 | Level 0 (chain start) | Right Left Right Circle |  |  | yes |  | Square Left Right Circle |
| 5 | Level 1 (chain start) | Right Left Triangle | 6 |  |  |  | Right Circle Right Left Triangle |
| 6 | Level 1 (chain start) | Left Left Down Cross | 7 | 13 |  |  | Circle Left Down Cross |
| 7 | Level 1 (chain start) | Down Left Cross | 8 |  |  |  | Down Right Left Cross |
| 8 | Level 1 (chain start) | Down Up Down Circle | 9 | 15 |  |  | Square Up Down Circle |
| 9 | Level 1 (chain start) | Down Down Right Square | 10 |  |  |  | Circle Down Right Square |
| 10 | Level 1 (chain start) | Down Down Down Cross |  |  | yes |  | Circle Down Down Down Cross |
| 11 | Level 2 (chain start) | Up Left Left Square | 12 |  |  |  | Circle Left Left Square |
| 12 | Level 2 (chain start) | Down Up Left Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Up Right Down Circle | 14 |  |  |  | Square Up Right Down Circle |
| 14 | Level 2 (chain start) | Right Left Right Square | 15 | 21 |  |  | Circle Right Left Right Square |
| 15 | Level 2 (chain start) | Down Up Right Triangle | 16 |  |  |  | Circle Down Up Right Triangle |
| 16 | Level 2 (chain start) | Up Right Left Circle |  |  | yes |  | Square Up Right Left Circle |
| 17 | Level 3 (chain start) | Down Left Right Triangle | 18 |  |  |  | Circle Down Down Left Right Triangle |
| 18 | Level 3 (chain start) | Circle Down Up Down Square | 19 | 25 |  | Down Up Down Square | Circle Circle Down Up Down Square |
| 19 | Level 3 (chain start) | Left Down Up Cross | 20 |  |  |  | Circle Left Down Up Down Cross |
| 20 | Level 3 (chain start) | Down Down Up Up Triangle | 21 | 27 |  |  | Circle Down Up Up Triangle |
| 21 | Level 3 (chain start) | Left Left Down Right Cross | 22 |  |  |  | Circle Left Down Right Cross |
| 22 | Level 3 (chain start) | Up Right Up Left Square |  |  | yes |  | Circle Up Right Up Left Square |
| 23 | Level 4 (chain start) | Up Up Down Down Triangle | 24 |  |  |  | Circle Up Up Down Down Triangle |
| 24 | Level 4 (chain start) | Right Left Up Down Cross | 25 | 31 |  |  | Square Circle Right Left Up Down Cross |
| 25 | Level 4 (chain start) | Up Down Down Left Cross | 26 |  |  |  | Circle Up Up Down Down Left Cross |
| 26 | Level 4 (chain start) | Left Up Left Up Square | 27 | 33 |  |  | Circle Circle Left Up Left Up Square |
| 27 | Level 4 (chain start) | Down Left Right Left Cross | 28 |  |  |  | Circle Down Left Right Left Left Cross |
| 28 | Level 4 (chain start) | Up Right Right Right Up Triangle | 29 | 35 |  |  | Circle Right Right Right Up Triangle |
| 29 | Level 4 (chain start) | Down Left Down Left Down Circle | 30 |  |  |  | Square Left Down Left Down Circle |
| 30 | Level 4 (chain start) | Left Left Left Left Up Square |  |  | yes |  | Circle Circle Left Left Up Square |
| 31 | Just route 1 | Down Left Right Right Square | 32 |  |  |  | Circle Circle Down Left Right Right Square |
| 32 | Just route 1 | Left Down Left Up Left Square | 33 | 37 |  |  | Circle Down Left Up Left Square |
| 33 | Just route 1 | Down Down Up Up Left Circle | 34 |  |  |  | Square Down Down Up Up Left Circle |
| 34 | Just route 1 | Down Right Left Right Up Triangle | 35 | 39 |  |  | Circle Square Right Left Right Up Triangle |
| 35 | Just route 1 | Down Left Down Left Up Triangle | 36 |  |  |  | Circle Down Left Down Left Up Triangle |
| 36 | Just route 1 | Right Right Left Right Right Circle |  |  | yes |  | Square Square Right Left Right Right Circle |
| 37 | Just route 2 | Up Up Right Up Down Triangle | 38 |  |  |  | Circle Up Up Right Up Down Triangle |
| 38 | Just route 2 | Left Down Left Down Right Circle | 39 | 41 |  |  | Square Square Down Left Down Right Circle |
| 39 | Just route 2 | Up Up Right Square Up Square | 40 |  |  |  | Up Right Up Right Square Up Square |
| 40 | Just route 2 | Down Circle Up Circle Down Circle |  |  | yes |  | Down Circle Up Down Circle Down Circle |
| 41 | Just route 3 | Down Up Left Right Up Triangle | 42 |  |  |  | Circle Down Up Left Right Up Triangle |
| 42 | Just route 3 | Up Up Up Right Left Right Triangle |  |  | yes |  | Circle Square Up Right Left Right Triangle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Left Right Up Cross |  | Circle Left Right Up Cross |
| 51 | Single | Up Left Up Left Triangle |  | Circle Left Up Left Triangle |
| 52 | Single | Up Up Right Right Circle |  | Square Up Right Right Circle |
| 53 | Pair | Right Right Up Down Triangle |  | Circle Right Right Up Down Triangle |
| 54 | Pair | Up Left Up Right Up Cross |  | Circle Square Up Right Up Cross |
| 55 | Pair | Right Right Left Left Cross |  |  |
| 56 | Pair | Down Down Right Up Down Square |  | Circle Down Right Up Down Square |
| 57 | Pair | Down Down Right Right Circle |  | Square Down Down Right Right Circle |
| 58 | Pair | Down Up Left Left Right Circle |  | Square Up Left Left Right Circle |
| 59 | Pair | Down Down Up Cross |  | Square Circle Down Down Up Cross |
| 60 | Pair | Down Down Left Up Square |  | Circle Circle Left Up Square |
| 61 | Pair | Up Up Right Circle |  | Up Up Up Right Circle |
| 62 | Pair | Right Left Left Triangle |  | Circle Square Left Left Triangle |
| 63 | Pair | Left Left Right Triangle |  | Left Left Right Up Triangle |
| 64 | Pair | Up Down Down Circle |  | Square Square Down Down Circle |
| 65 | Chain 1 (step 1) | Down Up Right Up Circle |  | Square Down Up Right Up Circle |
| 66 | Chain 1 (step 2) | Down Down Left Left Square |  | Circle Circle Down Left Left Square |
| 67 | Chain 1 (step 3) | Up Up Down Up Up Circle |  | Square Up Down Up Up Circle |
| 68 | Chain 1 (step 4) | Left Up Down Right Left Triangle |  | Circle Up Down Right Left Triangle |
| 69 | Chain 2 (step 1) | Down Up Up Cross |  | Circle Down Up Up Cross |
| 70 | Chain 2 (step 2) | Down Up Right Circle |  | Square Down Up Up Right Circle |
| 71 | Chain 2 (step 3) | Down Down Up Left Triangle |  | Circle Down Up Left Triangle |
| 72 | Chain 2 (step 4) | Right Right Left Up Down Circle |  | Square Square Left Up Down Circle |
| 73 | Chain 3 (step 1) | Down Down Left Square |  | Circle Down Down Left Square |
| 74 | Chain 3 (step 2) | Down Right Up Cross |  | Circle Down Right Up Down Cross |
| 75 | Chain 3 (step 3) | Left Right Up Down Circle |  | Square Left Right Up Down Circle |
| 76 | Chain 3 (step 4) | Left Left Up Down Cross |  | Circle Left Left Up Down Cross |
| 77 | Chain 4 (step 1) | Up Left Triangle |  | Circle Up Left Left Triangle |
| 78 | Chain 4 (step 2) | Up Down Right Circle |  | Square Up Down Right Circle |
| 79 | Chain 4 (step 3) | Down Down Up Circle |  | Square Square Down Down Up Circle |
| 80 | Chain 4 (step 4) | Left Left Right Square |  | Left Circle Left Left Right Square |

### Bi-O

Source: rebalanced. Tempo: 130 BPM. Commands different from the original: 0 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle | 2 |  |  |  | Down Circle |
| 2 | Level 0 (chain start) | Left Right Square | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Right Left Triangle | 4 |  |  |  | Cross Left Triangle |
| 4 | Level 0 (chain start) | Down Down Down Circle |  |  | yes |  | Down Triangle Down Circle |
| 5 | Level 1 (chain start) | Down Down Square | 6 |  |  |  | Down Triangle Down Square |
| 6 | Level 1 (chain start) | Left Right Left Triangle | 7 | 13 |  |  |  |
| 7 | Level 1 (chain start) | Right Left Left Square | 8 |  |  |  | Right Triangle Left Left Square |
| 8 | Level 1 (chain start) | Up Down Left Cross | 9 | 15 |  |  | Up Triangle Left Cross |
| 9 | Level 1 (chain start) | Left Down Right Square | 10 |  |  |  | Left Triangle Right Square |
| 10 | Level 1 (chain start) | Down Left Right Triangle |  |  | yes |  | Down Cross Right Triangle |
| 11 | Level 2 (chain start) | Left Right Right Triangle | 12 |  |  |  | Left Cross Right Triangle |
| 12 | Level 2 (chain start) | Up Up Left Triangle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Right Left Down Square | 14 |  |  |  | Right Triangle Down Square |
| 14 | Level 2 (chain start) | Left Up Up Circle | 15 | 21 |  |  | Left Triangle Up Circle |
| 15 | Level 2 (chain start) | Up Up Down Right Triangle | 16 |  |  |  | Up Cross Down Right Triangle |
| 16 | Level 2 (chain start) | Up Down Up Down Triangle |  |  | yes |  | Up Cross Up Down Triangle |
| 17 | Level 3 (chain start) | Down Right Up Circle | 18 |  |  |  | Down Down Triangle Right Up Circle |
| 18 | Level 3 (chain start) | Left Up Right Triangle | 19 | 25 |  |  | Left Cross Cross Up Right Triangle |
| 19 | Level 3 (chain start) | Down Left Right Left Triangle | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Up Down Left Left Cross | 21 | 27 |  |  | Triangle Triangle Left Left Cross |
| 21 | Level 3 (chain start) | Right Right Down Down Circle | 22 |  |  |  |  |
| 22 | Level 3 (chain start) | Down Left Up Right Triangle |  |  | yes |  | Cross Cross Up Right Triangle |
| 23 | Level 4 (chain start) | Right Left Right Right Circle | 24 |  |  |  | Right Left Cross Triangle Right Right Circle |
| 24 | Level 4 (chain start) | Left Left Up Down Triangle | 25 | 31 |  |  | Left Left Cross Up Down Triangle |
| 25 | Level 4 (chain start) | Left Right Left Left Circle | 26 |  |  |  | Left Right Triangle Left Left Left Circle |
| 26 | Level 4 (chain start) | Down Up Down Up Square | 27 | 33 |  |  | Down Up Triangle Down Up Square |
| 27 | Level 4 (chain start) | Left Up Right Down Triangle | 28 |  |  |  | Left Up Cross Right Down Triangle |
| 28 | Level 4 (chain start) | Left Up Right Down Cross | 29 | 35 |  |  | Left Triangle Triangle Right Down Cross |
| 29 | Level 4 (chain start) | Down Down Up Right Square | 30 |  |  |  | Down Down Cross Triangle Up Right Square |
| 30 | Level 4 (chain start) | Left Right Left Right Left Circle |  |  | yes |  | Left Right Triangle Right Left Circle |
| 31 | Just route 1 | Left Down Down Left Cross | 32 |  |  |  | Left Down Triangle Down Left Cross |
| 32 | Just route 1 | Down Down Right Left Triangle | 33 | 37 |  |  | Down Down Cross Right Left Triangle |
| 33 | Just route 1 | Up Up Down Down Triangle | 34 |  |  |  | Up Cross Cross Down Down Triangle |
| 34 | Just route 1 | Up Down Left Right Left Cross | 35 | 39 |  |  | Up Down Triangle Right Left Cross |
| 35 | Just route 1 | Left Right Left Up Down Triangle | 36 |  |  |  | Left Right Cross Left Up Down Triangle |
| 36 | Just route 1 | Left Right Up Down Up Circle |  |  | yes |  | Left Cross Triangle Up Down Up Circle |
| 37 | Just route 2 | Up Right Left Down Down Circle | 38 |  |  |  | Up Right Triangle Down Down Circle |
| 38 | Just route 2 | Down Down Right Up Left Triangle | 39 | 41 |  |  | Down Down Cross Up Left Triangle |
| 39 | Just route 2 | Up Down Right Right Up Circle | 40 |  |  |  | Up Down Triangle Right Right Up Circle |
| 40 | Just route 2 | Left Left Down Right Right Circle |  |  | yes |  | Left Cross Triangle Right Right Circle |
| 41 | Just route 3 | Right Left Down Down Right Circle | 42 |  |  |  | Right Left Triangle Down Right Circle |
| 42 | Just route 3 | Down Right Up Left Down Right Circle |  |  | yes |  | Down Cross Triangle Left Down Right Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Down Right Triangle |  | Left Cross Right Triangle |
| 51 | Single | Down Up Left Square |  |  |
| 52 | Single | Left Right Up Circle |  | Left Triangle Up Circle |
| 53 | Pair | Down Right Up Left Up Triangle |  | Down Right Cross Left Up Triangle |
| 54 | Pair | Left Right Up Left Down Triangle |  | Left Cross Cross Left Down Triangle |
| 55 | Pair | Left Right Left Up Up Circle |  | Left Right Triangle Up Up Circle |
| 56 | Pair | Right Left Left Right Left Circle |  | Right Left Triangle Right Left Circle |
| 57 | Pair | Up Down Left Up Cross |  | Up Triangle Left Up Cross |
| 58 | Pair | Left Right Left Right Down Circle |  | Left Right Triangle Right Down Circle |
| 59 | Pair | Up Left Down Square |  | Up Triangle Left Down Square |
| 60 | Pair | Left Down Up Down Circle |  | Left Triangle Up Down Circle |
| 61 | Pair | Up Left Down Circle |  | Up Triangle Down Circle |
| 62 | Pair | Left Right Right Triangle |  | Left Cross Right Right Triangle |
| 63 | Pair | Right Left Right Circle |  | Right Triangle Right Circle |
| 64 | Pair | Right Right Left Square |  | Right Triangle Right Left Square |
| 65 | Chain 1 (step 1) | Down Up Left Circle |  | Down Up Down Left Circle |
| 66 | Chain 1 (step 2) | Down Left Right Left Triangle |  | Down Left Cross Right Left Triangle |
| 67 | Chain 1 (step 3) | Down Triangle Down Triangle Down Triangle |  |  |
| 68 | Chain 1 (step 4) | Up Triangle Down Triangle Up Triangle |  | Up Up Down Triangle Up Triangle |
| 69 | Chain 2 (step 1) | Right Up Left Triangle |  | Cross Cross Up Left Triangle |
| 70 | Chain 2 (step 2) | Up Down Up Right Cross |  |  |
| 71 | Chain 2 (step 3) | Right Up Left Up Square |  | Cross Triangle Left Up Square |
| 72 | Chain 2 (step 4) | Left Right Left Down Up Triangle |  | Left Right Cross Down Up Triangle |
| 73 | Chain 3 (step 1) | Up Down Down Triangle |  | Up Up Cross Down Down Triangle |
| 74 | Chain 3 (step 2) | Left Down Up Square |  | Left Down Up Up Square |
| 75 | Chain 3 (step 3) | Left Left Right Triangle |  | Cross Cross Left Right Triangle |
| 76 | Chain 3 (step 4) | Left Right Left Right Circle |  |  |
| 77 | Chain 4 (step 1) | Up Right Right Square |  | Up Triangle Cross Right Right Square |
| 78 | Chain 4 (step 2) | Left Right Down Triangle |  | Cross Cross Right Down Triangle |
| 79 | Chain 4 (step 3) | Right Up Right Square |  | Right Up Right Left Square |
| 80 | Chain 4 (step 4) | Down Down Up Triangle |  | Cross Cross Down Up Triangle |

### Capoeira

Source: rebalanced. Tempo: 123 BPM. Commands different from the original: 53 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Cross Circle | 2 |  |  | Circle | Circle Circle |
| 2 | Level 0 (chain start) | Circle Circle | 3 | 7 |  |  | Circle Square Circle |
| 3 | Level 0 (chain start) | Cross Circle Circle | 4 |  |  |  | Up Circle Circle |
| 4 | Level 0 (chain start) | Circle Circle Square |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Square Cross Circle | 6 |  |  | Cross Circle | Right Square Cross Circle |
| 6 | Level 1 (chain start) | Circle Circle Circle Cross | 7 | 13 |  | Circle Circle Cross |  |
| 7 | Level 1 (chain start) | Triangle Triangle Circle | 8 |  |  |  | Triangle Right Triangle Circle |
| 8 | Level 1 (chain start) | Square Square Triangle | 9 | 15 |  |  | Square Cross Square Triangle |
| 9 | Level 1 (chain start) | Triangle Circle Square Square | 10 |  |  | Triangle Square Square | Triangle Down Square Square |
| 10 | Level 1 (chain start) | Circle Triangle Cross |  |  | yes |  | Circle Down Triangle Cross |
| 11 | Level 2 (chain start) | Triangle Circle Circle Triangle | 12 |  |  | Circle Circle Triangle | Right Triangle Circle Circle Triangle |
| 12 | Level 2 (chain start) | Triangle Circle Cross Triangle | 13 | 19 |  | Triangle Cross Triangle |  |
| 13 | Level 2 (chain start) | Circle Triangle Triangle Circle | 14 |  |  | Circle Triangle Circle | Right Circle Triangle Circle |
| 14 | Level 2 (chain start) | Triangle Cross Cross Square | 15 | 21 |  | Triangle Cross Square | Down Triangle Cross Square |
| 15 | Level 2 (chain start) | Cross Square Cross Square | 16 |  |  | Square Cross Square |  |
| 16 | Level 2 (chain start) | Circle Triangle Circle Square |  |  | yes | Triangle Circle Square | Triangle Circle Right Square |
| 17 | Level 3 (chain start) | Cross Triangle Triangle Square Square | 18 |  |  | Cross Square Square | Cross Triangle Down Square Square |
| 18 | Level 3 (chain start) | Triangle Square Square Cross Cross | 19 | 25 |  | Square Square Cross Cross | Square Left Square Cross Cross |
| 19 | Level 3 (chain start) | Triangle Circle Triangle Cross Circle | 20 |  |  | Triangle Circle Triangle Circle |  |
| 20 | Level 3 (chain start) | Circle Cross Circle Cross | 21 | 27 |  |  | Circle Triangle Left Cross Circle Cross |
| 21 | Level 3 (chain start) | Circle Triangle Cross Cross | 22 |  |  | Circle Cross Cross | Circle Triangle Down Cross Cross |
| 22 | Level 3 (chain start) | Cross Circle Circle Cross Cross |  |  | yes | Circle Circle Cross Cross | Right Circle Circle Cross Cross |
| 23 | Level 4 (chain start) | Triangle Triangle Cross Cross Square | 24 |  |  | Triangle Triangle Square |  |
| 24 | Level 4 (chain start) | Circle Cross Circle Cross Triangle | 25 | 31 |  |  | Circle Cross Circle Cross Left Triangle |
| 25 | Level 4 (chain start) | Triangle Square Cross Square Square Cross | 26 |  |  | Triangle Square Cross Cross | Triangle Square Cross Cross Left Cross |
| 26 | Level 4 (chain start) | Triangle Circle Triangle Circle Circle | 27 | 33 |  | Circle Triangle Circle Circle | Up Triangle Circle Triangle Circle Circle |
| 27 | Level 4 (chain start) | Circle Triangle Circle Triangle Triangle Triangle | 28 |  |  | Circle Triangle Circle Triangle | Circle Triangle Circle Triangle Down Triangle |
| 28 | Level 4 (chain start) | Square Circle Circle Triangle Triangle Circle | 29 | 35 |  | Square Circle Circle Circle | Square Circle Circle Triangle Left Circle |
| 29 | Level 4 (chain start) | Cross Cross Circle Cross Cross Circle | 30 |  |  | Cross Cross Circle Circle | Cross Cross Circle Left Cross Circle |
| 30 | Level 4 (chain start) | Circle Square Square Square Cross |  |  | yes | Square Square Square Cross | Up Circle Square Square Square Cross |
| 31 | Just route 1 | Cross Cross Triangle Triangle Triangle Square | 32 |  |  | Cross Cross Triangle Triangle Square | Right Cross Cross Triangle Triangle Square |
| 32 | Just route 1 | Cross Cross Circle Circle Square | 33 | 37 |  |  | Down Cross Cross Circle Circle Square |
| 33 | Just route 1 | Triangle Cross Circle Cross Cross | 34 |  |  | Cross Circle Cross Cross | Down Triangle Cross Circle Cross Cross |
| 34 | Just route 1 | Triangle Square Triangle Triangle Triangle Square | 35 | 39 |  | Triangle Square Triangle Square | Triangle Square Triangle Down Triangle Square |
| 35 | Just route 1 | Cross Circle Cross Circle Circle | 36 |  |  |  | Circle Up Cross Circle Cross Circle Circle |
| 36 | Just route 1 | Square Cross Triangle Cross Triangle Cross |  |  | yes | Cross Triangle Cross Triangle Cross | Cross Triangle Cross Down Triangle Cross |
| 37 | Just route 2 | Triangle Cross Triangle Triangle Cross Cross | 38 |  |  | Cross Triangle Triangle Cross Cross | Cross Triangle Triangle Up Cross Cross |
| 38 | Just route 2 | Triangle Circle Cross Square Triangle | 39 | 41 |  |  | Square Down Triangle Circle Cross Square Triangle |
| 39 | Just route 2 | Triangle Triangle Square Square Square Triangle | 40 |  |  | Triangle Square Square Square Triangle | Triangle Square Right Square Square Triangle |
| 40 | Just route 2 | Cross Circle Cross Triangle Square |  |  | yes |  | Cross Circle Cross Up Triangle Square |
| 41 | Just route 3 | Cross Triangle Triangle Square Circle Cross | 42 |  |  | Cross Triangle Triangle Square Cross | Cross Down Triangle Triangle Left Square Cross |
| 42 | Just route 3 | Circle Cross Triangle Square Circle Triangle |  |  | yes | Circle Cross Triangle Square Triangle | Up Circle Cross Triangle Square Triangle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Cross Cross Triangle Circle | Triangle Circle | Right Cross Triangle Circle |
| 51 | Single | Circle Circle Circle Square | Circle Square |  |
| 52 | Single | Cross Cross Circle | Circle | Down Cross Circle |
| 53 | Pair | Cross Triangle Triangle Cross |  | Cross Up Cross Triangle Triangle Cross |
| 54 | Pair | Square Cross Circle Cross |  | Square Square Down Cross Circle Cross |
| 55 | Pair | Cross Triangle Triangle Cross Cross | Triangle Triangle Cross Cross | Right Cross Triangle Triangle Cross Cross |
| 56 | Pair | Square Circle Square Circle Circle | Square Square Circle Circle | Square Up Square Circle Circle |
| 57 | Pair | Cross Square Square Circle | Square Square Circle | Cross Right Square Square Circle |
| 58 | Pair | Circle Triangle Square Square | Circle Triangle Square | Circle Triangle Square Square Square |
| 59 | Pair | Circle Cross Cross Circle | Circle Cross Circle | Circle Cross Up Cross Circle |
| 60 | Pair | Cross Circle Circle Square | Circle Circle Square | Right Cross Circle Circle Square |
| 61 | Pair | Triangle Triangle Circle Triangle | Circle Triangle |  |
| 62 | Pair | Circle Circle Triangle Circle Circle | Triangle Circle Circle | Left Circle Triangle Circle Circle |
| 63 | Pair | Square Square Circle Circle | Circle Circle | Circle Right Circle Circle |
| 64 | Pair | Triangle Triangle Circle Cross | Circle Cross | Right Triangle Circle Cross |
| 65 | Chain 1 (step 1) | Circle Circle Circle Cross Triangle | Circle Cross Triangle | Circle Down Circle Cross Triangle |
| 66 | Chain 1 (step 2) | Circle Cross Triangle Triangle |  | Right Circle Cross Triangle Triangle |
| 67 | Chain 1 (step 3) | Circle Cross Cross Triangle Triangle |  | Circle Cross Cross Up Triangle Triangle |
| 68 | Chain 1 (step 4) | Circle Cross Triangle Square Triangle |  |  |
| 69 | Chain 2 (step 1) | Cross Triangle Cross Cross Triangle | Triangle Cross Cross Triangle | Down Cross Triangle Cross Cross Triangle |
| 70 | Chain 2 (step 2) | Triangle Circle Triangle Circle |  | Triangle Circle Right Triangle Circle |
| 71 | Chain 2 (step 3) | Square Circle Square Circle |  | Square Circle Square Cross Up Circle |
| 72 | Chain 2 (step 4) | Triangle Cross Triangle Cross Triangle |  | Triangle Cross Down Triangle Cross Triangle |
| 73 | Chain 3 (step 1) | Cross Circle Cross Cross | Cross Cross Cross | Cross Up Circle Cross Cross |
| 74 | Chain 3 (step 2) | Cross Cross Cross Triangle | Cross Cross Triangle | Left Cross Cross Cross Triangle |
| 75 | Chain 3 (step 3) | Cross Triangle Square Circle | Triangle Square Circle | Down Cross Triangle Square Circle |
| 76 | Chain 3 (step 4) | Triangle Triangle Square Cross Circle | Triangle Triangle Square Circle |  |
| 77 | Chain 4 (step 1) | Triangle Triangle Cross Circle | Cross Circle |  |
| 78 | Chain 4 (step 2) | Circle Circle Triangle Cross | Circle Circle Cross | Circle Down Circle Circle Cross |
| 79 | Chain 4 (step 3) | Cross Cross Circle Circle Circle | Cross Cross Circle | Cross Cross Circle Up Circle |
| 80 | Chain 4 (step 4) | Cross Square Triangle Triangle | Square Triangle Triangle | Right Cross Square Triangle Triangle |

### Columbo

Source: rebalanced. Tempo: 120 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Up Circle | 2 |  |  | Circle | Right Right Circle |
| 2 | Level 0 (chain start) | Down Square | 3 | 7 |  |  | Cross Down Down Square |
| 3 | Level 0 (chain start) | Down Down Triangle | 4 |  |  |  | Triangle Down Triangle |
| 4 | Level 0 (chain start) | Up Left Square |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Up Cross | 6 |  |  | Cross | Up Up Cross |
| 6 | Level 1 (chain start) | Cross Up Triangle | 7 | 13 |  | Up Triangle | Cross Down Up Triangle |
| 7 | Level 1 (chain start) | Up Right Cross | 8 |  |  |  | Square Up Up Right Cross |
| 8 | Level 1 (chain start) | Up Up Triangle Square | 9 | 15 |  |  | Up Up Triangle Left Square |
| 9 | Level 1 (chain start) | Right Right Square Circle | 10 |  |  |  | Right Right Square Right Circle |
| 10 | Level 1 (chain start) | Left Right Cross Triangle |  |  | yes |  | Left Left Right Cross Triangle |
| 11 | Level 2 (chain start) | Up Cross | 12 |  |  |  | Up Triangle Up Cross |
| 12 | Level 2 (chain start) | Left Left Square | 13 | 19 |  |  | Left Left Triangle Triangle Square |
| 13 | Level 2 (chain start) | Left Up Square Square | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Down Up Circle Triangle | 15 | 21 |  |  | Down Cross Circle Triangle |
| 15 | Level 2 (chain start) | Up Left Circle Circle Square | 16 |  |  |  | Up Left Circle Right Square |
| 16 | Level 2 (chain start) | Right Right Triangle Square Square Triangle |  |  | yes |  | Right Right Triangle Square Right Triangle |
| 17 | Level 3 (chain start) | Down Circle Down Left Circle | 18 |  |  | Down Down Circle |  |
| 18 | Level 3 (chain start) | Up Down Triangle | 19 | 25 |  |  | Up Cross Cross Down Triangle |
| 19 | Level 3 (chain start) | Right Right Square Triangle | 20 |  |  |  | Right Circle Left Right Square Triangle |
| 20 | Level 3 (chain start) | Left Circle Down Square Cross | 21 | 27 |  | Left Down Square Cross | Left Circle Up Down Square Cross |
| 21 | Level 3 (chain start) | Left Up Cross Cross Triangle | 22 |  |  |  | Left Left Up Cross Cross Triangle |
| 22 | Level 3 (chain start) | Left Up Square Square Circle Circle |  |  | yes |  | Left Up Square Down Left Circle Circle |
| 23 | Level 4 (chain start) | Up Triangle Down Circle Circle | 24 |  |  | Up Down Circle Circle | Up Triangle Triangle Down Circle Circle |
| 24 | Level 4 (chain start) | Left Up Square Circle Triangle | 25 | 31 |  | Left Up Square Triangle | Left Up Triangle Square Circle Triangle |
| 25 | Level 4 (chain start) | Circle Left Right Circle Square | 26 |  |  | Left Right Circle Square | Circle Left Right Circle Down Square |
| 26 | Level 4 (chain start) | Right Cross Left Triangle Circle | 27 | 33 |  | Right Left Triangle Circle | Square Right Cross Left Triangle Circle |
| 27 | Level 4 (chain start) | Down Up Cross Circle Circle Triangle | 28 |  |  | Down Up Circle Circle Triangle | Down Up Cross Down Circle Circle Triangle |
| 28 | Level 4 (chain start) | Right Right Square Circle Circle Triangle | 29 | 35 |  |  | Right Right Square Circle Left Circle Triangle |
| 29 | Level 4 (chain start) | Left Up Circle Triangle Circle Triangle | 30 |  |  |  | Left Up Triangle Circle Triangle Circle Triangle |
| 30 | Level 4 (chain start) | Right Down Square Triangle Square Triangle |  |  | yes |  | Right Right Down Square Triangle Square Triangle |
| 31 | Just route 1 | Triangle Left Down Circle Square | 32 |  |  | Left Down Circle Square | Triangle Left Cross Down Circle Square |
| 32 | Just route 1 | Right Square Left Triangle Cross | 33 | 37 |  | Right Left Triangle Cross | Right Left Square Left Triangle Cross |
| 33 | Just route 1 | Right Left Cross Triangle Triangle | 34 |  |  |  | Right Left Square Cross Down Triangle Triangle |
| 34 | Just route 1 | Up Right Circle Cross Cross Triangle | 35 | 39 |  |  | Up Down Right Circle Cross Cross Triangle |
| 35 | Just route 1 | Right Right Square Triangle Circle Circle | 36 |  |  |  | Right Right Square Triangle Circle Down Circle |
| 36 | Just route 1 | Up Left Triangle Circle Triangle Circle |  |  | yes |  | Up Left Triangle Circle Triangle Left Circle |
| 37 | Just route 2 | Up Down Square Cross Square | 38 |  |  |  | Triangle Square Up Down Square Cross Square |
| 38 | Just route 2 | Left Right Circle Square Square Cross | 39 | 41 |  |  | Left Left Right Circle Square Square Cross |
| 39 | Just route 2 | Up Left Triangle Square Triangle Square | 40 |  |  |  | Up Left Triangle Left Square Triangle Square |
| 40 | Just route 2 | Right Up Cross Square Cross Square |  |  | yes |  | Right Up Up Cross Square Cross Square |
| 41 | Just route 3 | Left Down Triangle Triangle Cross Cross | 42 |  |  |  | Left Down Triangle Down Triangle Cross Cross |
| 42 | Just route 3 | Right Down Circle Square Circle Square |  |  | yes |  | Right Right Down Circle Square Circle Square |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Circle Left Circle |  |  |
| 51 | Single | Triangle Circle Left Triangle | Triangle Left Triangle | Triangle Circle Right Left Triangle |
| 52 | Single | Square Right Square |  | Square Right Left Square |
| 53 | Pair | Circle Cross Circle Cross Circle Cross |  | Circle Down Left Cross Circle Cross |
| 54 | Pair | Cross Circle Cross Circle Cross Circle |  | Left Circle Cross Circle Cross Circle |
| 55 | Pair | Triangle Up Triangle Up Triangle |  | Triangle Up Triangle Up Square Triangle |
| 56 | Pair | Cross Left Cross Left Cross |  | Cross Left Cross Left Square Cross |
| 57 | Pair | Down Square Down Square |  | Square Down Square Down Circle Square |
| 58 | Pair | Triangle Cross Triangle Cross |  | Circle Triangle Right Cross Triangle Cross |
| 59 | Pair | Up Cross Up Cross |  | Square Up Circle Cross Up Cross |
| 60 | Pair | Right Circle Right Circle |  | Right Circle Triangle Right Cross Circle |
| 61 | Pair | Triangle Down Triangle |  | Cross Triangle Down Triangle Triangle |
| 62 | Pair | Square Cross Left Square | Square Left Square | Square Cross Cross Left Square |
| 63 | Pair | Square Cross Down Square | Square Cross Square | Down Square Cross Down Square |
| 64 | Pair | Circle Up Circle |  | Circle Circle Up Cross Circle |
| 65 | Chain 1 (step 1) | Circle Up Circle Up Circle |  | Circle Up Circle Up Down Circle |
| 66 | Chain 1 (step 2) | Square Right Square Right Square |  |  |
| 67 | Chain 1 (step 3) | Up Triangle Up Triangle Up Triangle |  | Square Triangle Up Triangle Up Triangle |
| 68 | Chain 1 (step 4) | Square Left Square Left Square Left Square |  |  |
| 69 | Chain 2 (step 1) | Circle Triangle Circle Triangle |  | Circle Left Left Triangle Circle Triangle |
| 70 | Chain 2 (step 2) | Square Up Square Up Square |  | Triangle Square Up Square Up Square |
| 71 | Chain 2 (step 3) | Right Circle Right Circle Right Circle |  |  |
| 72 | Chain 2 (step 4) | Cross Up Cross Up Cross Up Cross |  | Cross Up Cross Up Cross Circle Cross |
| 73 | Chain 3 (step 1) | Square Down Square |  | Triangle Cross Square Down Square |
| 74 | Chain 3 (step 2) | Triangle Square Triangle Square |  | Right Triangle Square Down Triangle Square |
| 75 | Chain 3 (step 3) | Cross Down Cross Down Cross |  | Square Cross Down Cross Down Cross |
| 76 | Chain 3 (step 4) | Square Left Square Left Square |  | Square Left Triangle Square Left Square |
| 77 | Chain 4 (step 1) | Circle Down Circle |  | Circle Down Cross Down Circle |
| 78 | Chain 4 (step 2) | Cross Left Cross |  | Left Cross Cross Left Cross |
| 79 | Chain 4 (step 3) | Down Triangle Down Triangle |  | Down Triangle Down Circle Down Triangle |
| 80 | Chain 4 (step 4) | Square Triangle Square Triangle |  | Square Triangle Down Up Square Triangle |

### Sushi Boy

Source: rebalanced. Tempo: 125 BPM. Commands different from the original: 5 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle Circle | 2 |  |  |  | Square Circle Circle |
| 2 | Level 0 (chain start) | Square Square Square | 3 | 7 |  |  | Left Square Square |
| 3 | Level 0 (chain start) | Triangle Triangle Triangle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Cross Cross Cross |  |  | yes |  | Right Cross Cross |
| 5 | Level 1 (chain start) | Cross Cross | 6 |  |  |  | Cross Cross Cross Cross |
| 6 | Level 1 (chain start) | Circle Circle Circle | 7 | 13 |  |  | Circle Circle Down Circle |
| 7 | Level 1 (chain start) | Cross Cross Cross Cross | 8 |  |  |  | Up Cross Cross Cross Cross |
| 8 | Level 1 (chain start) | Circle Circle Circle Circle | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Circle Cross | 10 |  |  |  | Triangle Right Circle Cross |
| 10 | Level 1 (chain start) | Circle Circle Circle Circle Circle |  |  | yes |  | Circle Circle Circle Left Circle |
| 11 | Level 2 (chain start) | Triangle Triangle | 12 |  |  |  | Cross Triangle Triangle |
| 12 | Level 2 (chain start) | Cross Circle Circle Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Triangle Square Square Square | 14 |  |  |  | Triangle Down Square Square |
| 14 | Level 2 (chain start) | Cross Circle Circle Circle Circle | 15 | 21 |  |  | Cross Circle Circle Right Circle |
| 15 | Level 2 (chain start) | Triangle Triangle Triangle Triangle Triangle | 16 |  |  |  | Triangle Triangle Left Triangle Triangle |
| 16 | Level 2 (chain start) | Cross Cross Cross Cross Cross Cross |  |  | yes |  | Right Cross Cross Cross Cross Cross |
| 17 | Level 3 (chain start) | Square Square | 18 |  |  |  | Cross Up Square Square |
| 18 | Level 3 (chain start) | Square Square Square Square | 19 | 25 |  |  |  |
| 19 | Level 3 (chain start) | Circle Circle Circle Circle Circle Circle | 20 |  |  |  | Circle Circle Left Circle Circle Circle |
| 20 | Level 3 (chain start) | Triangle Triangle Triangle Triangle Triangle Triangle | 21 | 27 |  |  | Triangle Triangle Triangle Right Triangle Triangle |
| 21 | Level 3 (chain start) | Square Square Square Square Square Square | 22 |  |  |  | Left Square Square Square Square Square |
| 22 | Level 3 (chain start) | Circle Circle Circle Circle Circle Circle Circle |  |  | yes |  | Circle Circle Circle Circle Up Circle Circle |
| 23 | Level 4 (chain start) | Triangle Triangle Triangle Triangle | 24 |  |  |  | Triangle Triangle Triangle Triangle Left Triangle |
| 24 | Level 4 (chain start) | Cross Cross Cross Cross Cross | 25 | 31 |  |  | Cross Cross Triangle Left Cross Cross Cross |
| 25 | Level 4 (chain start) | Cross Circle Circle Circle Circle Circle | 26 |  |  |  | Left Cross Circle Circle Circle Circle Circle |
| 26 | Level 4 (chain start) | Square Cross Cross Cross Cross Cross | 27 | 33 |  |  | Square Cross Cross Up Cross Cross |
| 27 | Level 4 (chain start) | Circle Circle Circle Circle Circle Square | 28 |  |  |  | Circle Right Circle Circle Circle Square |
| 28 | Level 4 (chain start) | Cross Triangle Triangle Triangle Triangle Cross | 29 | 35 |  |  | Cross Up Triangle Triangle Triangle Cross |
| 29 | Level 4 (chain start) | Square Circle Circle Circle Circle Circle Circle | 30 |  |  |  | Square Circle Circle Up Right Circle Circle |
| 30 | Level 4 (chain start) | Triangle Cross Cross Cross Cross Cross Cross |  |  | yes |  | Triangle Down Cross Cross Cross Cross Cross |
| 31 | Just route 1 | Circle Circle Circle Circle Circle Cross | 32 |  |  |  | Up Circle Circle Circle Circle Cross |
| 32 | Just route 1 | Triangle Triangle Triangle Triangle Triangle Circle | 33 | 37 |  |  | Triangle Triangle Up Triangle Triangle Circle |
| 33 | Just route 1 | Square Triangle Triangle Triangle Triangle Square | 34 |  |  |  | Square Triangle Right Triangle Triangle Square |
| 34 | Just route 1 | Circle Cross Cross Cross Cross Square | 35 | 39 |  |  | Circle Cross Cross Left Cross Square |
| 35 | Just route 1 | Square Cross Cross Cross Cross Cross Cross | 36 |  |  |  | Square Down Cross Cross Cross Cross Cross |
| 36 | Just route 1 | Triangle Triangle Triangle Triangle Triangle Triangle Circle |  |  | yes |  | Triangle Triangle Triangle Triangle Triangle Up Circle |
| 37 | Just route 2 | Circle Cross Circle Circle Circle Circle | 38 |  |  |  | Circle Cross Circle Right Circle Circle Circle |
| 38 | Just route 2 | Triangle Square Triangle Triangle Triangle Triangle | 39 | 41 |  |  | Down Down Square Triangle Triangle Triangle Triangle |
| 39 | Just route 2 | Cross Cross Cross Cross Cross Cross Circle | 40 |  |  |  | Cross Cross Up Cross Cross Cross Circle |
| 40 | Just route 2 | Square Triangle Triangle Triangle Triangle Triangle Square |  |  | yes |  | Square Triangle Triangle Triangle Left Triangle Square |
| 41 | Just route 3 | Circle Circle Circle Circle Circle Cross Circle | 42 |  |  |  | Circle Right Circle Circle Circle Cross Circle |
| 42 | Just route 3 | Cross Cross Cross Cross Cross Square Triangle |  |  | yes |  | Cross Cross Cross Left Cross Square Triangle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Right Right Right Right Triangle Triangle |  |  |
| 51 | Single | Right Right Right Cross Cross |  |  |
| 52 | Single | Down Down Circle Circle |  |  |
| 53 | Pair | Left Left Left Left Square Square |  | Circle Left Left Left Left Square Square |
| 54 | Pair | Up Up Up Up Triangle Triangle |  |  |
| 55 | Pair | Right Right Right Right Circle |  | Right Right Square Right Square Circle |
| 56 | Pair | Up Up Up Up Triangle |  | Up Up Up Up Circle Triangle |
| 57 | Pair | Left Left Left Square |  | Left Left Left Up Cross Square |
| 58 | Pair | Left Left Left Square Square |  | Left Left Left Left Left Square Square |
| 59 | Pair | Left Left Triangle | Left Triangle | Right Circle Left Triangle |
| 60 | Pair | Left Left Triangle |  | Down Triangle Left Left Triangle |
| 61 | Pair | Triangle Left Cross | Left Cross | Left Left Left Cross |
| 62 | Pair | Left Left Left Left Cross | Left Left Cross | Left Left Square Down Cross |
| 63 | Pair | Right Right Circle | Right Circle | Down Cross Right Circle |
| 64 | Pair | Right Right Triangle Circle | Right Right Circle | Right Right Triangle Down Circle |
| 65 | Chain 1 (step 1) | Left Left Left Left Left Circle |  | Left Left Left Left Triangle Circle |
| 66 | Chain 1 (step 2) | Right Right Right Right Right Triangle |  | Right Right Right Right Circle Triangle |
| 67 | Chain 1 (step 3) | Down Down Down Down Down Cross |  | Down Down Triangle Down Down Cross |
| 68 | Chain 1 (step 4) | Up Up Up Up Up Square Square |  | Up Up Square Up Up Square Square |
| 69 | Chain 2 (step 1) | Up Triangle Triangle |  | Up Up Up Triangle Triangle |
| 70 | Chain 2 (step 2) | Up Up Up Triangle Triangle |  |  |
| 71 | Chain 2 (step 3) | Down Down Down Triangle Triangle |  | Cross Down Down Down Triangle Triangle |
| 72 | Chain 2 (step 4) | Left Left Left Triangle Triangle |  | Left Left Left Left Triangle Triangle |
| 73 | Chain 3 (step 1) | Up Up Cross |  | Up Cross Down Up Cross |
| 74 | Chain 3 (step 2) | Up Up Up Cross |  | Up Square Up Up Cross |
| 75 | Chain 3 (step 3) | Down Down Down Cross |  | Down Down Down Triangle Down Cross |
| 76 | Chain 3 (step 4) | Left Left Left Cross |  | Left Left Left Up Triangle Cross |
| 77 | Chain 4 (step 1) | Circle |  | Down Down Circle |
| 78 | Chain 4 (step 2) | Up Up Up Circle |  | Up Up Up Triangle Triangle Circle |
| 79 | Chain 4 (step 3) | Down Down Down Circle |  | Down Down Down Cross Right Circle |
| 80 | Chain 4 (step 4) | Left Left Left Circle |  | Triangle Left Left Left Left Circle |

### Chichi & Sally

Source: rebalanced. Tempo: 123 BPM. Commands different from the original: 0 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle | 2 |  |  |  | Right Circle |
| 2 | Level 0 (chain start) | Circle Circle | 3 | 7 |  |  | Square Circle Circle |
| 3 | Level 0 (chain start) | Cross Cross Cross | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Circle Circle Square Square |  |  | yes |  | Circle Up Square Square |
| 5 | Level 1 (chain start) | Triangle | 6 |  |  |  | Square Square Triangle |
| 6 | Level 1 (chain start) | Triangle Triangle Triangle | 7 | 13 |  |  | Triangle Right Square Triangle Triangle |
| 7 | Level 1 (chain start) | Cross Cross Square Square | 8 |  |  |  | Cross Down Square Square |
| 8 | Level 1 (chain start) | Square Square Circle Circle | 9 | 15 |  |  | Down Square Circle Circle |
| 9 | Level 1 (chain start) | Cross Cross Triangle Triangle | 10 |  |  |  | Cross Cross Down Triangle Triangle |
| 10 | Level 1 (chain start) | Triangle Triangle Circle Circle Circle |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Square Square | 12 |  |  |  | Right Triangle Square Square |
| 12 | Level 2 (chain start) | Square Square Square | 13 | 19 |  |  | Square Circle Square Square |
| 13 | Level 2 (chain start) | Square Square Square Square | 14 |  |  |  | Square Square Right Square Square |
| 14 | Level 2 (chain start) | Square Square Square Square Square | 15 | 21 |  |  | Down Square Square Square Square |
| 15 | Level 2 (chain start) | Circle Circle Square Square Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Cross Cross Cross Square Square |  |  | yes |  | Cross Cross Down Square Square |
| 17 | Level 3 (chain start) | Circle Circle Circle | 18 |  |  |  | Circle Circle Square Right Circle |
| 18 | Level 3 (chain start) | Cross Cross Cross Cross | 19 | 25 |  |  | Down Cross Cross Cross Cross |
| 19 | Level 3 (chain start) | Triangle Triangle Cross Cross | 20 |  |  |  | Triangle Triangle Up Cross Cross |
| 20 | Level 3 (chain start) | Triangle Triangle Triangle Triangle | 21 | 27 |  |  | Triangle Triangle Triangle Left Cross Triangle |
| 21 | Level 3 (chain start) | Square Square Square Square Square Square | 22 |  |  |  | Square Left Square Square Square Square |
| 22 | Level 3 (chain start) | Square Square Square Square Square Square Square |  |  | yes |  | Square Up Square Square Square Square Square |
| 23 | Level 4 (chain start) | Triangle Triangle | 24 |  |  |  | Triangle Square Square Triangle |
| 24 | Level 4 (chain start) | Triangle Triangle Square Square | 25 | 31 |  |  | Triangle Up Triangle Triangle Square Square |
| 25 | Level 4 (chain start) | Circle Circle Triangle Triangle | 26 |  |  |  | Circle Down Cross Circle Triangle Triangle |
| 26 | Level 4 (chain start) | Square Square Triangle Triangle | 27 | 33 |  |  | Square Right Triangle Square Triangle Triangle |
| 27 | Level 4 (chain start) | Triangle Triangle Square Square Circle Circle | 28 |  |  |  | Triangle Triangle Square Up Square Circle Circle |
| 28 | Level 4 (chain start) | Square Square Square Cross Cross Cross | 29 | 35 |  |  | Square Square Square Down Cross Cross Cross |
| 29 | Level 4 (chain start) | Triangle Triangle Triangle Square Square Square | 30 |  |  |  | Right Triangle Triangle Square Square Right Square |
| 30 | Level 4 (chain start) | Circle Circle Triangle Triangle Circle Circle Circle |  |  | yes |  | Circle Circle Triangle Triangle Circle Down Circle |
| 31 | Just route 1 | Square Square Cross Cross | 32 |  |  |  | Left Square Square Square Cross Cross |
| 32 | Just route 1 | Triangle Triangle Circle Circle | 33 | 37 |  |  | Right Cross Triangle Triangle Circle Circle |
| 33 | Just route 1 | Circle Circle Circle Circle Circle Circle | 34 |  |  |  | Circle Circle Up Circle Circle Circle Circle |
| 34 | Just route 1 | Triangle Triangle Square Square Cross Cross | 35 | 39 |  |  | Triangle Right Triangle Square Square Cross Cross |
| 35 | Just route 1 | Circle Circle Square Square Square Square | 36 |  |  |  | Circle Circle Square Square Left Square Square |
| 36 | Just route 1 | Triangle Triangle Cross Cross Triangle Triangle Triangle |  |  | yes |  | Up Triangle Up Cross Triangle Triangle Triangle |
| 37 | Just route 2 | Circle Circle Square Square Triangle Triangle | 38 |  |  |  | Circle Circle Square Square Triangle Right Triangle |
| 38 | Just route 2 | Circle Circle Cross Cross Triangle Triangle | 39 | 41 |  |  | Down Circle Circle Cross Cross Triangle Triangle |
| 39 | Just route 2 | Cross Cross Cross Cross Cross Triangle Triangle | 40 |  |  |  | Cross Cross Cross Up Cross Triangle Triangle |
| 40 | Just route 2 | Square Square Cross Cross Circle Circle Circle |  |  | yes |  | Square Square Cross Cross Circle Up Circle |
| 41 | Just route 3 | Triangle Triangle Triangle Triangle Triangle Circle Circle | 42 |  |  |  | Triangle Up Triangle Triangle Down Circle Circle |
| 42 | Just route 3 | Triangle Triangle Square Square Cross Cross Cross |  |  | yes |  | Triangle Triangle Square Down Cross Cross Cross |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Up Up Cross Cross Cross |  |  |
| 51 | Single | Left Left Square Square |  | Left Square Square Square |
| 52 | Single | Circle Circle Circle Circle |  | Up Circle Circle Circle |
| 53 | Pair | Down Down Circle Circle Circle Circle |  | Down Down Circle Circle Down Circle |
| 54 | Pair | Left Left Down Down Square Square |  | Left Left Down Square Square Square |
| 55 | Pair | Left Left Cross Cross Cross |  |  |
| 56 | Pair | Up Up Up Square Square |  | Up Up Up Square Cross Square |
| 57 | Pair | Up Up Square Square Square |  | Up Up Square Up Square |
| 58 | Pair | Down Down Cross Cross Cross |  | Down Down Cross Cross Up Cross |
| 59 | Pair | Up Up Triangle Triangle |  | Up Up Triangle Circle Triangle |
| 60 | Pair | Right Right Square Square |  | Right Right Right Square Square |
| 61 | Pair | Down Down Triangle Triangle |  | Down Down Triangle Square Triangle |
| 62 | Pair | Right Right Cross Cross |  | Right Right Cross Circle Down Cross |
| 63 | Pair | Up Up Circle Circle |  | Up Up Circle Triangle Circle |
| 64 | Pair | Left Left Triangle Triangle Triangle |  | Left Left Triangle Left Triangle Triangle |
| 65 | Chain 1 (step 1) | Circle Circle Circle Cross Cross |  | Circle Up Circle Down Cross |
| 66 | Chain 1 (step 2) | Triangle Triangle Cross Cross Cross |  | Triangle Triangle Up Down Left Cross |
| 67 | Chain 1 (step 3) | Circle Circle Down Down Cross Cross |  |  |
| 68 | Chain 1 (step 4) | Cross Cross Left Left Square Square Square |  | Cross Down Left Left Square Square Square |
| 69 | Chain 2 (step 1) | Down Down Cross Cross |  | Down Cross Down Cross Cross |
| 70 | Chain 2 (step 2) | Cross Cross Cross Triangle Triangle |  | Right Cross Right Triangle Right Triangle |
| 71 | Chain 2 (step 3) | Down Down Down Down Square Square |  | Cross Down Down Square Square Square |
| 72 | Chain 2 (step 4) | Up Up Up Cross Cross |  | Up Up Up Cross Square Cross |
| 73 | Chain 3 (step 1) | Left Left Circle Circle |  | Left Left Circle Square Square Circle |
| 74 | Chain 3 (step 2) | Up Up Cross Cross |  | Up Square Up Cross Cross |
| 75 | Chain 3 (step 3) | Left Left Left Triangle Triangle |  | Cross Left Left Left Triangle Triangle |
| 76 | Chain 3 (step 4) | Down Down Up Up Square Square |  | Down Down Square Cross Square Square |
| 77 | Chain 4 (step 1) | Cross Cross |  | Triangle Down Cross Cross |
| 78 | Chain 4 (step 2) | Up Up Square Square |  | Cross Left Up Up Square Square |
| 79 | Chain 4 (step 3) | Left Left Triangle Triangle |  | Left Left Triangle Cross Cross Triangle |
| 80 | Chain 4 (step 4) | Down Down Circle Circle |  | Circle Down Down Circle Circle |

### Michael Doi

Source: rebalanced. Tempo: 132 BPM. Commands different from the original: 24 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Up Up Circle | 2 |  |  | Circle | Triangle Down Circle |
| 2 | Level 0 (chain start) | Right Circle | 3 | 7 |  |  | Triangle Right Circle |
| 3 | Level 0 (chain start) | Cross Down Cross | 4 |  |  |  | Left Down Cross |
| 4 | Level 0 (chain start) | Square Left Square |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Down Cross | 6 |  |  |  | Down Square Down Cross |
| 6 | Level 1 (chain start) | Up Triangle | 7 | 13 |  |  | Circle Up Up Triangle |
| 7 | Level 1 (chain start) | Triangle Up Triangle | 8 |  |  |  | Up Triangle Up Triangle |
| 8 | Level 1 (chain start) | Left Triangle Left Triangle | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Left Left Circle Circle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Right Right Square Square |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Circle Right Right Circle | 12 |  |  | Right Right Circle | Right Circle Right Right Circle |
| 12 | Level 2 (chain start) | Circle Left Left Square | 13 | 19 |  | Left Left Square | Circle Left Left Left Square |
| 13 | Level 2 (chain start) | Circle Right Circle | 14 |  |  |  | Right Circle Right Circle |
| 14 | Level 2 (chain start) | Up Triangle Up Up Triangle | 15 | 21 |  | Up Triangle Up Triangle | Up Triangle Up Triangle |
| 15 | Level 2 (chain start) | Right Circle Right Circle | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Left Square Left Square |  |  | yes |  | Left Up Left Square |
| 17 | Level 3 (chain start) | Square Up Up Triangle | 18 |  |  | Up Up Triangle | Square Up Up Up Triangle |
| 18 | Level 3 (chain start) | Down Circle Down Down Cross | 19 | 25 |  | Down Down Cross | Circle Down Down Square Cross |
| 19 | Level 3 (chain start) | Square Left Left Square | 20 |  |  |  | Square Left Left Left Square |
| 20 | Level 3 (chain start) | Circle Right Right Circle Circle | 21 | 27 |  | Circle Right Circle Circle | Circle Right Right Circle Right Circle |
| 21 | Level 3 (chain start) | Down Down Cross Down Cross | 22 |  |  | Down Cross Down Cross | Down Down Cross Down Down Cross |
| 22 | Level 3 (chain start) | Left Square Left Right Circle |  |  | yes | Left Square Right Circle |  |
| 23 | Level 4 (chain start) | Right Right Right Circle | 24 |  |  |  | Circle Right Triangle Right Right Circle |
| 24 | Level 4 (chain start) | Up Circle Up Up Circle Triangle | 25 | 31 |  | Up Up Up Triangle | Up Circle Cross Up Circle Triangle |
| 25 | Level 4 (chain start) | Circle Right Circle Circle Right Circle | 26 |  |  | Circle Right Circle Right Circle | Right Circle Right Circle Circle Right Circle |
| 26 | Level 4 (chain start) | Triangle Up Triangle Up Triangle | 27 | 33 |  |  | Left Circle Triangle Up Triangle Up Triangle |
| 27 | Level 4 (chain start) | Cross Down Cross Down Cross | 28 |  |  | Cross Cross Down Cross | Cross Down Down Cross Down Cross |
| 28 | Level 4 (chain start) | Circle Circle Circle Right Circle | 29 | 35 |  |  | Circle Circle Circle Right Right Circle |
| 29 | Level 4 (chain start) | Square Square Left Square Square | 30 |  |  |  | Square Left Left Left Square Square |
| 30 | Level 4 (chain start) | Circle Right Right Right Circle |  |  | yes |  | Circle Right Right Square Square Circle |
| 31 | Just route 1 | Right Right Circle Right Circle | 32 |  |  |  | Square Right Right Circle Right Circle |
| 32 | Just route 1 | Square Left Square Left Square | 33 | 37 |  |  | Square Left Square Square Left Square |
| 33 | Just route 1 | Cross Cross Cross Down Cross Cross | 34 |  |  |  | Cross Up Right Down Cross Cross |
| 34 | Just route 1 | Triangle Triangle Up Triangle Triangle Triangle | 35 | 39 |  |  | Left Triangle Up Triangle Triangle Triangle |
| 35 | Just route 1 | Triangle Up Circle Right Circle | 36 |  |  |  | Triangle Up Circle Up Right Circle |
| 36 | Just route 1 | Square Right Right Square Square |  |  | yes |  | Square Right Triangle Right Square Right Square |
| 37 | Just route 2 | Triangle Up Cross Down Down Cross | 38 |  |  | Triangle Up Cross Down Cross | Triangle Up Cross Cross Down Cross |
| 38 | Just route 2 | Down Cross Up Triangle Up Triangle | 39 | 41 |  |  |  |
| 39 | Just route 2 | Up Up Square Left Square Square | 40 |  |  | Up Square Left Square Square | Up Square Up Square Left Square Square |
| 40 | Just route 2 | Left Square Right Right Right Circle |  |  | yes |  | Left Square Right Triangle Cross Circle |
| 41 | Just route 3 | Circle Circle Right Square Up Circle | 42 |  |  |  | Right Circle Right Square Up Circle |
| 42 | Just route 3 | Up Triangle Triangle Right Circle Circle Circle |  |  | yes |  | Up Left Triangle Right Circle Circle Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Circle Right Square Square | Right Square Square | Right Circle Right Square Square |
| 51 | Single | Right Right Right Circle Circle | Right Circle Circle | Right Circle Circle Circle |
| 52 | Single | Cross Left Triangle | Triangle | Up Up Triangle |
| 53 | Pair | Left Circle Circle Left Square |  | Left Circle Left Circle Left Square |
| 54 | Pair | Down Triangle Triangle Up Up Cross |  |  |
| 55 | Pair | Cross Up Up Cross Cross |  | Up Cross Up Up Cross Cross |
| 56 | Pair | Triangle Triangle Down Down Triangle |  | Triangle Triangle Down Down Down Triangle |
| 57 | Pair | Square Right Right Square |  | Cross Square Right Right Square |
| 58 | Pair | Circle Left Left Left Circle |  |  |
| 59 | Pair | Down Triangle Down Triangle |  | Down Circle Triangle Down Triangle |
| 60 | Pair | Up Cross Up Cross |  | Up Circle Cross Up Cross |
| 61 | Pair | Left Circle Left Circle |  | Left Left Circle Left Circle |
| 62 | Pair | Right Square Right Square |  | Right Right Right Square Right Square |
| 63 | Pair | Cross Square | Square | Down Cross Square |
| 64 | Pair | Right Right Square | Right Square | Right Triangle Right Square |
| 65 | Chain 1 (step 1) | Circle Left Square Right Cross |  | Circle Left Square Right Right Cross |
| 66 | Chain 1 (step 2) | Circle Up Cross Down Triangle |  | Cross Circle Up Cross Down Triangle |
| 67 | Chain 1 (step 3) | Circle Left Circle Left Triangle |  | Left Circle Left Circle Left Triangle |
| 68 | Chain 1 (step 4) | Circle Left Left Cross Up Up Cross |  | Circle Left Left Cross Up Square Cross |
| 69 | Chain 2 (step 1) | Triangle Square Down Triangle | Triangle Down Triangle | Triangle Square Down Down Triangle |
| 70 | Chain 2 (step 2) | Square Right Square Right Square |  | Square Right Right Square Right Square |
| 71 | Chain 2 (step 3) | Circle Left Circle Left Cross |  |  |
| 72 | Chain 2 (step 4) | Cross Up Triangle Down Circle |  | Cross Up Circle Triangle Down Circle |
| 73 | Chain 3 (step 1) | Up Circle Up Cross | Up Cross |  |
| 74 | Chain 3 (step 2) | Left Circle Circle |  | Left Triangle Circle Left Circle |
| 75 | Chain 3 (step 3) | Triangle Triangle Down Triangle |  | Triangle Triangle Down Down Triangle |
| 76 | Chain 3 (step 4) | Square Square Right Square |  | Right Square Square Right Right Square |
| 77 | Chain 4 (step 1) | Up Cross Cross | Cross |  |
| 78 | Chain 4 (step 2) | Cross Up Triangle Cross | Cross Up Cross | Cross Up Triangle Up Cross |
| 79 | Chain 4 (step 3) | Right Square Right Square | Square Right Square | Square Right Right Triangle Square |
| 80 | Chain 4 (step 4) | Right Right Circle Circle |  | Right Circle Right Circle Circle |

### McLoad

Source: rebalanced. Tempo: 100 BPM. Commands different from the original: 10 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle | 2 |  |  |  | Up Cross Circle |
| 2 | Level 0 (chain start) | Right Right Circle | 3 | 7 |  |  | Right Triangle Right Circle |
| 3 | Level 0 (chain start) | Down Down Cross | 4 |  |  |  | Down Down Down Cross |
| 4 | Level 0 (chain start) | Left Left Left Square |  |  | yes |  | Left Square Left Square |
| 5 | Level 1 (chain start) | Left Left Square | 6 |  |  |  | Left Left Right Left Square |
| 6 | Level 1 (chain start) | Left Left Left Triangle | 7 | 13 |  |  | Left Circle Down Left Left Triangle |
| 7 | Level 1 (chain start) | Up Up Up Cross | 8 |  |  |  | Up Cross Up Triangle Cross |
| 8 | Level 1 (chain start) | Up Up Up Circle | 9 | 15 |  |  | Up Up Up Circle Circle Circle |
| 9 | Level 1 (chain start) | Right Right Right Circle | 10 |  |  |  | Right Right Right Right Circle |
| 10 | Level 1 (chain start) | Left Left Left Left Triangle |  |  | yes |  | Cross Cross Left Left Triangle |
| 11 | Level 2 (chain start) | Down Down Triangle | 12 |  |  |  | Down Down Cross Left Triangle |
| 12 | Level 2 (chain start) | Right Right Right Square | 13 | 19 |  |  | Right Triangle Up Right Right Square |
| 13 | Level 2 (chain start) | Right Right Right Right Circle | 14 |  |  |  | Right Square Square Right Right Circle |
| 14 | Level 2 (chain start) | Down Down Down Down Cross | 15 | 21 |  |  | Triangle Down Down Down Down Cross |
| 15 | Level 2 (chain start) | Left Left Left Left Square | 16 |  |  |  | Left Left Left Left Cross Square |
| 16 | Level 2 (chain start) | Down Down Down Down Triangle |  |  | yes |  | Cross Down Down Down Triangle |
| 17 | Level 3 (chain start) | Up Up Down Cross | 18 |  |  | Up Down Cross | Up Triangle Right Down Cross |
| 18 | Level 3 (chain start) | Right Left Left Circle | 19 | 25 |  |  | Right Circle Left Left Left Circle |
| 19 | Level 3 (chain start) | Up Up Up Up Triangle | 20 |  |  |  | Triangle Triangle Up Up Up Up Triangle |
| 20 | Level 3 (chain start) | Down Down Down Down Square | 21 | 27 |  |  | Down Down Circle Right Down Down Square |
| 21 | Level 3 (chain start) | Right Right Right Right Right Triangle | 22 |  |  |  | Right Right Right Right Cross Circle Triangle |
| 22 | Level 3 (chain start) | Left Left Left Left Left Square |  |  | yes |  | Left Left Triangle Left Left Left Square |
| 23 | Level 4 (chain start) | Left Right Square | 24 |  |  |  | Left Right Circle Down Square |
| 24 | Level 4 (chain start) | Down Up Up Square | 25 | 31 |  |  | Down Left Circle Up Up Square |
| 25 | Level 4 (chain start) | Up Right Right Right Cross | 26 |  |  |  | Up Right Right Right Circle Circle Cross |
| 26 | Level 4 (chain start) | Left Up Up Up Up Triangle | 27 | 33 |  |  | Left Up Square Up Up Up Triangle |
| 27 | Level 4 (chain start) | Up Up Up Up Up Cross | 28 |  |  |  | Up Up Circle Up Up Circle Cross |
| 28 | Level 4 (chain start) | Down Down Down Down Down Circle | 29 | 35 |  |  | Down Down Down Down Down Triangle Circle |
| 29 | Level 4 (chain start) | Up Down Down Down Down Triangle | 30 |  |  |  | Up Down Down Down Circle Circle Triangle |
| 30 | Level 4 (chain start) | Down Up Up Up Up Circle |  |  | yes |  | Circle Down Up Up Up Up Circle |
| 31 | Just route 1 | Left Down Down Down Down Circle | 32 |  |  |  | Left Down Cross Down Down Circle Circle |
| 32 | Just route 1 | Up Right Right Right Right Triangle | 33 | 37 |  |  | Up Right Right Right Right Circle Triangle |
| 33 | Just route 1 | Down Left Left Left Left Circle | 34 |  |  |  | Circle Down Circle Left Left Left Circle |
| 34 | Just route 1 | Up Left Left Left Left Square | 35 | 39 |  |  | Up Left Left Left Left Circle Square |
| 35 | Just route 1 | Left Left Left Left Left Left Cross | 36 |  |  |  | Left Left Cross Left Left Triangle Cross |
| 36 | Just route 1 | Up Right Right Right Right Right Square |  |  | yes |  | Square Right Right Right Right Right Square |
| 37 | Just route 2 | Right Up Up Up Up Square | 38 |  |  |  | Right Up Cross Up Up Circle Square |
| 38 | Just route 2 | Down Left Left Left Left Left Circle | 39 | 41 |  |  | Triangle Left Left Left Left Left Circle |
| 39 | Just route 2 | Left Down Down Down Down Circle Circle | 40 |  |  |  | Left Down Triangle Down Down Circle Circle |
| 40 | Just route 2 | Right Up Up Up Up Cross Cross |  |  | yes |  |  |
| 41 | Just route 3 | Up Right Right Right Right Circle Cross | 42 |  |  |  | Up Right Square Right Right Circle Cross |
| 42 | Just route 3 | Down Up Up Up Up Triangle Square |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Right Cross Cross Cross Cross |  |  |
| 51 | Single | Left Circle Circle Circle |  | Left Left Circle Circle Circle Circle |
| 52 | Single | Down Circle Circle |  | Circle Circle Down Circle Circle |
| 53 | Pair | Circle Cross Circle Circle Circle Circle |  | Up Circle Cross Circle Circle Down Circle |
| 54 | Pair | Right Triangle Cross Cross Cross Cross |  | Right Right Triangle Cross Cross Cross Cross |
| 55 | Pair | Down Triangle Triangle Triangle Triangle |  | Down Triangle Up Circle Triangle Triangle Triangle |
| 56 | Pair | Up Circle Circle Circle Circle |  | Up Circle Circle Circle Circle Circle Circle |
| 57 | Pair | Left Square Square Square |  | Left Square Square Right Triangle Square |
| 58 | Pair | Up Up Square Square Square |  | Up Up Circle Circle Square Square Square |
| 59 | Pair | Up Cross Cross Cross |  | Up Square Circle Cross Cross Cross |
| 60 | Pair | Right Square Square Square |  | Right Square Square Up Square Square |
| 61 | Pair | Down Triangle Triangle |  | Down Cross Circle Triangle Triangle |
| 62 | Pair | Left Circle Square Square | Left Square Square | Left Circle Circle Square Square |
| 63 | Pair | Up Triangle Circle Circle | Up Circle Circle | Up Left Triangle Circle Circle |
| 64 | Pair | Down Triangle Cross Circle Cross | Down Cross Cross |  |
| 65 | Chain 1 (step 1) | Circle Circle Triangle Triangle Triangle |  | Circle Circle Square Right Triangle Triangle Triangle |
| 66 | Chain 1 (step 2) | Triangle Circle Circle Circle Circle |  | Triangle Circle Circle Circle Triangle Right Circle |
| 67 | Chain 1 (step 3) | Circle Circle Cross Circle Circle Circle |  | Circle Circle Cross Circle Down Up Circle |
| 68 | Chain 1 (step 4) | Circle Cross Circle Cross Circle Cross Circle |  | Circle Cross Circle Left Circle Cross Circle |
| 69 | Chain 2 (step 1) | Circle Cross Circle Cross Cross | Circle Circle Cross Cross | Circle Cross Left Circle Cross Cross |
| 70 | Chain 2 (step 2) | Triangle Triangle Triangle Cross Cross |  | Triangle Triangle Triangle Cross Left Circle Cross |
| 71 | Chain 2 (step 3) | Square Square Square Square Cross |  | Square Square Right Cross Square Square Cross |
| 72 | Chain 2 (step 4) | Triangle Triangle Triangle Triangle Circle |  | Triangle Triangle Triangle Triangle Up Circle Circle |
| 73 | Chain 3 (step 1) | Circle Cross Circle Circle | Circle Circle | Down Circle Circle Circle |
| 74 | Chain 3 (step 2) | Cross Cross Square Square Circle | Cross Cross Circle |  |
| 75 | Chain 3 (step 3) | Triangle Triangle Triangle Cross |  | Triangle Left Cross Triangle Triangle Cross |
| 76 | Chain 3 (step 4) | Square Square Square Square Square |  | Down Square Down Square Square Square Square |
| 77 | Chain 4 (step 1) | Circle Triangle Cross | Cross | Triangle Down Cross |
| 78 | Chain 4 (step 2) | Circle Circle Circle Cross | Circle Cross |  |
| 79 | Chain 4 (step 3) | Square Square Cross Cross Square | Cross Cross Square | Down Square Cross Cross Square |
| 80 | Chain 4 (step 4) | Circle Circle Circle Triangle |  | Circle Up Triangle Circle Circle Triangle |

### Hustle Kong

Source: rebalanced. Tempo: 123 BPM. Commands different from the original: 19 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Square Square Square | 3 | 7 |  |  | Down Square Square |
| 3 | Level 0 (chain start) | Circle Circle Circle Circle | 4 |  |  |  | Down Circle Circle Circle |
| 4 | Level 0 (chain start) | Circle Cross Cross Circle |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Cross | 6 |  |  |  | Circle Square Cross |
| 6 | Level 1 (chain start) | Triangle Triangle Triangle | 7 | 13 |  |  | Triangle Triangle Left Square Triangle |
| 7 | Level 1 (chain start) | Cross Circle Circle Cross | 8 |  |  |  | Cross Down Circle Circle Cross |
| 8 | Level 1 (chain start) | Cross Triangle Triangle Cross | 9 | 15 |  |  | Cross Down Triangle Cross |
| 9 | Level 1 (chain start) | Triangle Triangle Triangle Triangle | 10 |  |  |  | Triangle Triangle Triangle Circle Triangle |
| 10 | Level 1 (chain start) | Cross Square Square Cross |  |  | yes |  | Cross Down Square Cross |
| 11 | Level 2 (chain start) | Cross Cross | 12 |  |  |  | Cross Cross Down Cross |
| 12 | Level 2 (chain start) | Cross Circle Cross | 13 | 19 |  |  | Cross Triangle Circle Cross |
| 13 | Level 2 (chain start) | Square Circle Circle Square | 14 |  |  |  | Left Circle Circle Square |
| 14 | Level 2 (chain start) | Triangle Cross Cross Triangle | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Circle Circle Circle Circle Circle Circle | 16 |  |  |  | Circle Circle Down Circle Circle Circle |
| 16 | Level 2 (chain start) | Cross Circle Square Square Circle Cross |  |  | yes |  | Cross Circle Square Square Down Cross |
| 17 | Level 3 (chain start) | Triangle Circle Triangle Triangle | 18 |  |  | Triangle Triangle | Up Triangle Triangle Triangle |
| 18 | Level 3 (chain start) | Circle Triangle Triangle Circle | 19 | 25 |  | Circle Triangle Circle | Circle Triangle Triangle Right Circle |
| 19 | Level 3 (chain start) | Triangle Square Circle Circle Triangle | 20 |  |  | Triangle Circle Circle Triangle | Triangle Square Right Circle Circle Triangle |
| 20 | Level 3 (chain start) | Square Cross Cross Square | 21 | 27 |  |  | Square Right Triangle Cross Cross Square |
| 21 | Level 3 (chain start) | Cross Triangle Triangle Triangle Cross | 22 |  |  |  | Cross Triangle Cross Up Triangle Triangle Cross |
| 22 | Level 3 (chain start) | Square Square Triangle Triangle Square Square |  |  | yes |  | Square Square Triangle Up Square Square |
| 23 | Level 4 (chain start) | Triangle Triangle Square Square | 24 |  |  | Square Square |  |
| 24 | Level 4 (chain start) | Triangle Cross Circle Square Triangle | 25 | 31 |  | Triangle Square Triangle | Triangle Right Circle Square Triangle |
| 25 | Level 4 (chain start) | Circle Square Square Triangle Circle | 26 |  |  | Circle Square Square Circle | Circle Square Square Right Triangle Circle |
| 26 | Level 4 (chain start) | Circle Circle Triangle Triangle Circle | 27 | 33 |  | Circle Triangle Triangle Circle | Circle Right Circle Triangle Triangle Circle |
| 27 | Level 4 (chain start) | Square Circle Circle Circle Square | 28 |  |  |  | Square Up Square Circle Circle Circle Square |
| 28 | Level 4 (chain start) | Triangle Cross Triangle Triangle Cross Triangle | 29 | 35 |  |  | Triangle Up Cross Triangle Triangle Cross Triangle |
| 29 | Level 4 (chain start) | Triangle Triangle Cross Cross Triangle Triangle | 30 |  |  |  | Left Triangle Triangle Right Cross Triangle Triangle |
| 30 | Level 4 (chain start) | Cross Cross Triangle Triangle Cross Cross |  |  | yes |  | Cross Down Cross Triangle Triangle Cross Cross |
| 31 | Just route 1 | Square Circle Triangle Triangle Square | 32 |  |  | Square Triangle Triangle Square | Square Circle Left Triangle Triangle Square |
| 32 | Just route 1 | Triangle Cross Cross Square Square Triangle | 33 | 37 |  | Triangle Square Square Triangle | Triangle Down Cross Square Square Triangle |
| 33 | Just route 1 | Cross Square Cross Square Cross | 34 |  |  |  | Cross Square Cross Right Cross Square Cross |
| 34 | Just route 1 | Circle Circle Square Square Circle Circle | 35 | 39 |  |  | Circle Circle Square Up Square Circle Circle |
| 35 | Just route 1 | Circle Circle Triangle Triangle Circle Circle | 36 |  |  |  | Circle Up Circle Triangle Triangle Circle Circle |
| 36 | Just route 1 | Cross Cross Circle Circle Cross Cross |  |  | yes |  | Right Up Cross Circle Circle Cross Cross |
| 37 | Just route 2 | Cross Square Square Square Cross | 38 |  |  |  | Cross Square Square Square Left Square Cross |
| 38 | Just route 2 | Triangle Triangle Square Square Triangle Triangle | 39 | 41 |  |  | Triangle Triangle Square Right Square Triangle Triangle |
| 39 | Just route 2 | Square Square Circle Circle Square Square | 40 |  |  |  | Square Square Circle Down Circle Square Square |
| 40 | Just route 2 | Cross Cross Square Square Cross Cross |  |  | yes |  | Cross Cross Square Down Square Cross Cross |
| 41 | Just route 3 | Circle Circle Cross Cross Circle Circle | 42 |  |  |  | Right Circle Cross Right Cross Circle Circle |
| 42 | Just route 3 | Square Square Cross Cross Square Square |  |  | yes |  | Square Square Cross Cross Square Left Square |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Square Right Left Square |  |  |
| 51 | Single | Triangle Square Down Square | Square Down Square | Triangle Down Square Down Square |
| 52 | Single | Triangle Up Triangle |  | Up Triangle Up Triangle |
| 53 | Pair | Square Down Down Square |  | Square Down Down Square Square Square |
| 54 | Pair | Cross Left Right Cross |  | Cross Triangle Triangle Left Right Cross |
| 55 | Pair | Circle Up Up Circle |  | Circle Up Up Triangle Triangle Circle |
| 56 | Pair | Circle Triangle Right Left Triangle | Triangle Right Left Triangle | Circle Circle Triangle Right Left Triangle |
| 57 | Pair | Triangle Down Down Triangle |  | Triangle Down Down Circle Square Triangle |
| 58 | Pair | Square Left Right Square |  | Square Circle Circle Left Right Square |
| 59 | Pair | Right Triangle Circle Triangle | Triangle Circle Triangle | Right Triangle Circle Left Triangle |
| 60 | Pair | Up Square Circle Square | Square Circle Square | Square Circle Down Circle Square |
| 61 | Pair | Square Cross Down Square | Square Cross Square | Square Cross Down Left Square |
| 62 | Pair | Cross Down Triangle Cross | Cross Triangle Cross | Cross Square Left Triangle Cross |
| 63 | Pair | Circle Triangle Down Square Circle | Circle Square Circle | Circle Square Down Up Circle |
| 64 | Pair | Left Triangle Square Left Triangle | Triangle Square Triangle |  |
| 65 | Chain 1 (step 1) | Cross Cross Triangle Cross Cross |  | Up Cross Cross Up Cross Cross |
| 66 | Chain 1 (step 2) | Square Up Down Up Square |  | Square Circle Circle Down Up Square |
| 67 | Chain 1 (step 3) | Triangle Left Up Right Triangle |  | Triangle Left Up Cross Triangle Triangle |
| 68 | Chain 1 (step 4) | Square Down Right Left Down Square |  | Square Down Right Square Cross Square |
| 69 | Chain 2 (step 1) | Triangle Down Cross Down Triangle |  | Triangle Down Cross Down Circle Triangle |
| 70 | Chain 2 (step 2) | Square Left Circle Right Square |  | Square Left Square Circle Right Square |
| 71 | Chain 2 (step 3) | Triangle Up Square Up Triangle |  | Up Triangle Up Square Up Triangle |
| 72 | Chain 2 (step 4) | Square Triangle Triangle Triangle Square |  | Square Triangle Triangle Down Square |
| 73 | Chain 3 (step 1) | Square Up Up Square |  | Square Triangle Triangle Up Up Square |
| 74 | Chain 3 (step 2) | Triangle Left Right Triangle |  | Square Square Triangle Left Right Triangle |
| 75 | Chain 3 (step 3) | Circle Triangle Triangle Circle |  | Down Up Circle Triangle Triangle Circle |
| 76 | Chain 3 (step 4) | Cross Square Square Cross |  | Cross Square Up Down Square Cross |
| 77 | Chain 4 (step 1) | Circle Down Circle |  | Circle Down Down Triangle Circle |
| 78 | Chain 4 (step 2) | Triangle Cross Right Triangle | Triangle Cross Triangle | Triangle Cross Right Right Triangle |
| 79 | Chain 4 (step 3) | Square Up Square |  | Square Cross Cross Up Square |
| 80 | Chain 4 (step 4) | Down Square Triangle Square | Square Triangle Square | Down Square Triangle Left Square |

### Frida

Source: new (no Mix lists of its own). Tempo: 120 BPM. Commands different from the original: 64 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Down Square | 2 |  |  | Square | Down Left Square |
| 2 | Level 0 (chain start) | Up Square | 3 | 7 |  | Right Square | Triangle Down Square |
| 3 | Level 0 (chain start) | Right Right Triangle | 4 |  |  | Left Triangle |  |
| 4 | Level 0 (chain start) | Square Down Circle |  |  | yes | Up Up Circle | Square Down Down Circle |
| 5 | Level 1 (chain start) | Left Circle | 6 |  |  | Circle | Square Up Up Circle |
| 6 | Level 1 (chain start) | Right Left Triangle | 7 | 13 |  | Right Triangle | Right Right Left Triangle |
| 7 | Level 1 (chain start) | Left Right Cross | 8 |  |  | Down Cross | Left Square Left Left Cross |
| 8 | Level 1 (chain start) | Triangle Down Square | 9 | 15 |  | Left Right Square | Down Triangle Down Down Square |
| 9 | Level 1 (chain start) | Down Down Right Circle | 10 |  |  | Left Right Circle | Square Down Down Up Circle |
| 10 | Level 1 (chain start) | Square Right Right Cross |  |  | yes | Down Down Cross |  |
| 11 | Level 2 (chain start) | Right Right Up Triangle | 12 |  |  | Down Triangle | Right Square Right Triangle |
| 12 | Level 2 (chain start) | Right Right Left Circle | 13 | 19 |  | Up Circle | Right Right Square Right Circle |
| 13 | Level 2 (chain start) | Up Up Triangle | 14 |  |  | Down Right Triangle | Square Up Up Down Triangle |
| 14 | Level 2 (chain start) | Triangle Up Up Down Square | 15 | 21 |  | Right Right Square |  |
| 15 | Level 2 (chain start) | Square Left Right Cross | 16 |  |  | Right Right Cross | Left Square Left Right Cross |
| 16 | Level 2 (chain start) | Down Down Right Square |  |  | yes | Left Left Square |  |
| 17 | Level 3 (chain start) | Left Down Right Cross | 18 |  |  | Up Up Cross | Square Left Left Cross |
| 18 | Level 3 (chain start) | Right Up Right Left Triangle | 19 | 25 |  | Up Right Triangle | Right Square Right Right Triangle |
| 19 | Level 3 (chain start) | Up Square Up Up Cross | 20 |  |  | Down Down Cross | Square Up Up Down Up Cross |
| 20 | Level 3 (chain start) | Square Up Up Right Down Circle | 21 | 27 |  | Right Left Circle |  |
| 21 | Level 3 (chain start) | Triangle Square Left Right Cross | 22 |  |  | Right Up Right Cross | Left Square Left Up Right Cross |
| 22 | Level 3 (chain start) | Down Down Down Triangle |  |  | yes | Down Up Down Triangle | Square Square Down Left Down Down Triangle |
| 23 | Level 4 (chain start) | Up Square Up Triangle | 24 |  |  | Up Right Triangle |  |
| 24 | Level 4 (chain start) | Square Right Left Right Cross | 25 | 31 |  | Up Up Up Cross |  |
| 25 | Level 4 (chain start) | Triangle Up Down Down Up Square | 26 |  |  | Left Left Left Square |  |
| 26 | Level 4 (chain start) | Up Up Right Right Left Triangle | 27 | 33 |  | Down Down Down Triangle | Up Square Square Up Right Triangle |
| 27 | Level 4 (chain start) | Square Up Down Up Up Cross | 28 |  |  | Up Down Up Cross | Triangle Square Up Up Down Up Cross |
| 28 | Level 4 (chain start) | Square Left Left Up Left Triangle | 29 | 35 |  | Right Left Right Triangle | Left Square Left Left Up Left Triangle |
| 29 | Level 4 (chain start) | Right Right Up Right Circle | 30 |  |  | Down Left Up Circle | Triangle Square Right Up Right Right Circle |
| 30 | Level 4 (chain start) | Triangle Up Up Down Up Down Square |  |  | yes | Up Down Up Square |  |
| 31 | Just route 1 | Triangle Up Up Right Square | 32 |  |  | Down Down Down Square | Up Triangle Up Up Right Square |
| 32 | Just route 1 | Square Up Right Left Triangle | 33 | 37 |  | Up Right Down Triangle | Square Up Right Down Left Triangle |
| 33 | Just route 1 | Up Down Up Up Square | 34 |  |  | Down Down Down Square | Triangle Triangle Up Down Up Up Square |
| 34 | Just route 1 | Square Up Down Left Right Cross | 35 | 39 |  | Up Up Down Cross | Up Square Up Down Left Right Cross |
| 35 | Just route 1 | Down Down Up Down Up Triangle | 36 |  |  | Right Right Right Triangle | Square Square Down Up Down Up Triangle |
| 36 | Just route 1 | Left Left Up Right Right Circle |  |  | yes | Up Down Left Right Circle | Square Left Left Up Right Right Circle |
| 37 | Just route 2 | Up Up Up Square | 38 |  |  | Left Right Left Square | Triangle Triangle Up Up Left Up Square |
| 38 | Just route 2 | Up Down Left Right Triangle | 39 | 41 |  | Down Up Down Up Triangle | Square Up Left Down Left Right Triangle |
| 39 | Just route 2 | Down Down Right Left Left Triangle | 40 |  |  | Up Down Up Down Triangle | Square Square Down Right Left Left Triangle |
| 40 | Just route 2 | Down Left Right Up Left Circle |  |  | yes | Down Down Right Left Left Circle | Square Down Left Right Up Left Circle |
| 41 | Just route 3 | Down Down Right Left Left Circle | 42 |  |  | Down Left Right Up Left Circle | Square Triangle Down Right Left Left Circle |
| 42 | Just route 3 | Square Down Left Right Up Left Circle |  |  | yes | Left Left Up Right Right Circle |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Up Down Up Cross |  | Square Up Down Up Cross |
| 51 | Single | Square Up Up Triangle | Up Up Triangle |  |
| 52 | Single | Left Left Circle | Left Circle | Left Left Right Circle |
| 53 | Pair | Triangle Down Left Up Square | Down Left Up Square |  |
| 54 | Pair | Up Up Right Down Circle | Up Right Down Circle | Square Up Right Down Up Circle |
| 55 | Pair | Up Down Up Square |  | Triangle Up Down Up Square |
| 56 | Pair | Right Left Right Circle |  | Triangle Square Right Left Right Circle |
| 57 | Pair | Down Down Down Circle |  | Square Down Down Right Down Circle |
| 58 | Pair | Square Up Up Down Triangle | Up Up Down Triangle | Square Up Up Down Left Triangle |
| 59 | Pair | Up Up Right Circle | Up Up Circle | Up Square Left Up Up Circle |
| 60 | Pair | Triangle Right Left Square | Right Left Square | Triangle Triangle Right Left Right Square |
| 61 | Pair | Up Right Left Triangle | Up Right Triangle | Square Up Up Right Triangle |
| 62 | Pair | Square Triangle Square Left Right Cross | Left Right Cross | Square Left Right Right Left Cross |
| 63 | Pair | Left Left Up Circle | Left Circle | Left Right Square Left Circle |
| 64 | Pair | Right Right Down Right Square | Right Right Square | Triangle Right Down Right Left Square |
| 65 | Chain 1 (step 1) | Up Down Up Circle |  | Square Up Up Down Up Circle |
| 66 | Chain 1 (step 2) | Right Left Right Cross |  | Triangle Square Right Left Right Cross |
| 67 | Chain 1 (step 3) | Square Down Left Up Triangle | Down Left Up Triangle | Square Down Down Left Up Triangle |
| 68 | Chain 1 (step 4) | Up Right Right Down Circle | Up Right Down Circle | Square Up Right Up Down Circle |
| 69 | Chain 2 (step 1) | Square Up Down Up Cross | Up Up Cross | Up Left Square Up Up Cross |
| 70 | Chain 2 (step 2) | Right Left Left Right Triangle | Right Left Triangle | Square Right Square Right Left Triangle |
| 71 | Chain 2 (step 3) | Down Down Down Square |  | Triangle Down Right Down Down Square |
| 72 | Chain 2 (step 4) | Square Up Up Down Circle | Up Up Down Circle | Up Square Up Up Down Circle |
| 73 | Chain 3 (step 1) | Square Left Left Circle | Left Circle | Left Right Left Left Circle |
| 74 | Chain 3 (step 2) | Right Right Left Triangle | Right Right Triangle | Square Square Right Right Triangle |
| 75 | Chain 3 (step 3) | Up Right Up Circle | Up Right Circle | Up Square Up Right Right Circle |
| 76 | Chain 3 (step 4) | Square Left Right Down Triangle | Left Right Triangle | Square Square Left Up Right Triangle |
| 77 | Chain 4 (step 1) | Up Right Right Down Square | Up Right Square | Triangle Up Up Right Up Square |
| 78 | Chain 4 (step 2) | Triangle Square Up Down Up Cross | Up Down Up Cross | Square Up Down Up Left Cross |
| 79 | Chain 4 (step 3) | Left Right Left Circle |  | Square Left Right Left Right Circle |
| 80 | Chain 4 (step 4) | Right Right Right Triangle |  |  |

### Hamm

Source: new (no Mix lists of its own). Tempo: 110 BPM. Commands different from the original: 53 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Left Square | 2 |  |  | Square | Left Down Circle Square |
| 2 | Level 0 (chain start) | Left Circle Square | 3 | 7 |  | Square |  |
| 3 | Level 0 (chain start) | Right Up Triangle | 4 |  |  | Right Triangle | Right Right Up Triangle |
| 4 | Level 0 (chain start) | Cross Down Circle |  |  | yes | Down Circle | Down Down Circle |
| 5 | Level 1 (chain start) | Up Circle | 6 |  |  | Circle | Cross Up Right Circle |
| 6 | Level 1 (chain start) | Right Right Triangle | 7 | 13 |  | Right Triangle | Circle Right Right Right Triangle |
| 7 | Level 1 (chain start) | Left Down Cross | 8 |  |  | Left Cross | Left Circle Left Down Cross |
| 8 | Level 1 (chain start) | Circle Down Square | 9 | 15 |  | Down Square | Circle Down Down Left Square |
| 9 | Level 1 (chain start) | Down Down Down Circle | 10 |  |  | Down Down Circle | Down Cross Down Down Circle |
| 10 | Level 1 (chain start) | Right Circle Right Cross |  |  | yes | Right Right Cross | Right Right Circle Right Cross |
| 11 | Level 2 (chain start) | Right Right Right Triangle | 12 |  |  | Triangle | Right Right Circle Triangle |
| 12 | Level 2 (chain start) | Right Right Right Circle | 13 | 19 |  | Right Circle | Right Left Right Right Circle |
| 13 | Level 2 (chain start) | Up Circle Up Triangle | 14 |  |  | Up Up Triangle | Up Circle Circle Up Triangle |
| 14 | Level 2 (chain start) | Up Circle Up Square | 15 | 21 |  | Up Up Square | Up Circle Up Right Up Square |
| 15 | Level 2 (chain start) | Left Circle Left Right Cross | 16 |  |  | Left Right Cross | Left Circle Right Circle Right Cross |
| 16 | Level 2 (chain start) | Down Right Square |  |  | yes |  | Down Down Down Right Square |
| 17 | Level 3 (chain start) | Right Right Right Cross | 18 |  |  | Cross | Circle Right Up Cross |
| 18 | Level 3 (chain start) | Right Circle Right Right Triangle | 19 | 25 |  | Right Triangle |  |
| 19 | Level 3 (chain start) | Up Down Up Up Cross | 20 |  |  | Up Up Cross | Up Circle Up Down Up Cross |
| 20 | Level 3 (chain start) | Up Cross Right Circle | 21 | 27 |  | Up Right Circle | Up Cross Up Up Right Circle |
| 21 | Level 3 (chain start) | Left Left Circle Right Cross | 22 |  |  | Left Right Cross | Left Left Circle Left Right Cross |
| 22 | Level 3 (chain start) | Down Circle Down Down Triangle |  |  | yes | Down Down Down Triangle | Down Down Circle Circle Down Down Triangle |
| 23 | Level 4 (chain start) | Up Up Down Triangle | 24 |  |  | Triangle | Left Up Circle Triangle |
| 24 | Level 4 (chain start) | Right Right Circle Right Cross | 25 | 31 |  | Right Cross | Right Circle Right Left Cross |
| 25 | Level 4 (chain start) | Up Circle Up Up Square | 26 |  |  | Up Up Square | Up Up Circle Up Up Square |
| 26 | Level 4 (chain start) | Up Up Up Right Triangle | 27 | 33 |  | Up Right Triangle | Up Up Circle Circle Right Triangle |
| 27 | Level 4 (chain start) | Up Circle Up Up Up Cross | 28 |  |  | Up Up Up Cross | Up Circle Down Circle Up Up Cross |
| 28 | Level 4 (chain start) | Left Circle Left Left Triangle | 29 | 35 |  | Left Left Left Triangle | Left Left Left Circle Left Left Triangle |
| 29 | Level 4 (chain start) | Right Left Up Right Circle | 30 |  |  | Right Up Right Circle | Right Right Cross Cross Up Right Circle |
| 30 | Level 4 (chain start) | Up Down Up Down Square |  |  | yes |  | Up Down Circle Up Up Down Square |
| 31 | Just route 1 | Up Down Down Down Up Square | 32 |  |  | Up Up Square | Up Up Circle Down Up Square |
| 32 | Just route 1 | Up Up Circle Up Right Triangle | 33 | 37 |  | Up Right Triangle |  |
| 33 | Just route 1 | Up Circle Circle Up Up Square | 34 |  |  | Up Up Up Square | Up Up Circle Circle Up Up Square |
| 34 | Just route 1 | Up Down Left Right Cross | 35 | 39 |  |  | Up Down Circle Up Left Right Cross |
| 35 | Just route 1 | Down Up Circle Down Up Triangle | 36 |  |  | Down Up Down Up Triangle | Down Up Circle Circle Down Up Triangle |
| 36 | Just route 1 | Left Left Cross Up Right Right Circle |  |  | yes | Left Left Up Right Right Circle |  |
| 37 | Just route 2 | Up Up Down Up Up Square | 38 |  |  | Up Up Up Square | Up Circle Circle Up Up Up Square |
| 38 | Just route 2 | Up Down Circle Left Right Triangle | 39 | 41 |  | Up Down Left Right Triangle | Up Down Up Circle Left Right Triangle |
| 39 | Just route 2 | Down Down Circle Right Left Left Triangle | 40 |  |  | Down Down Right Left Left Triangle | Down Cross Circle Right Left Left Triangle |
| 40 | Just route 2 | Down Left Cross Right Up Left Circle |  |  | yes | Down Left Right Up Left Circle |  |
| 41 | Just route 3 | Down Down Cross Right Left Left Circle | 42 |  |  | Down Down Right Left Left Circle | Down Cross Cross Right Left Left Circle |
| 42 | Just route 3 | Down Left Right Up Left Circle |  |  | yes |  | Down Left Cross Right Up Left Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Right Up Cross |  | Down Circle Right Up Cross |
| 51 | Single | Down Down Down Triangle |  | Down Circle Down Down Triangle |
| 52 | Single | Down Down Circle |  | Down Cross Down Circle |
| 53 | Pair | Up Right Up Square |  | Up Up Circle Right Up Square |
| 54 | Pair | Down Cross Left Down Circle | Down Left Down Circle | Down Down Cross Cross Left Down Circle |
| 55 | Pair | Down Right Up Square |  | Down Circle Circle Right Up Square |
| 56 | Pair | Up Left Down Circle |  | Up Cross Up Left Down Up Circle |
| 57 | Pair | Up Down Down Circle |  | Up Cross Up Down Down Circle |
| 58 | Pair | Up Up Up Triangle |  | Up Circle Up Up Up Triangle |
| 59 | Pair | Down Cross Cross Down Down Circle | Down Down Down Circle | Down Down Cross Down Down Circle |
| 60 | Pair | Down Up Up Square |  | Down Circle Circle Up Up Square |
| 61 | Pair | Up Circle Up Up Triangle | Up Up Triangle | Up Circle Down Up Up Triangle |
| 62 | Pair | Down Up Up Cross | Down Up Cross | Down Down Circle Up Up Cross |
| 63 | Pair | Down Down Down Left Circle | Down Down Circle | Down Cross Down Down Left Circle |
| 64 | Pair | Up Circle Down Square | Up Down Square | Up Circle Up Circle Down Square |
| 65 | Chain 1 (step 1) | Down Cross Right Up Circle | Down Right Up Circle | Down Cross Right Cross Right Up Circle |
| 66 | Chain 1 (step 2) | Up Left Up Down Cross | Up Left Down Cross | Up Up Right Circle Left Down Cross |
| 67 | Chain 1 (step 3) | Up Right Up Triangle |  | Up Up Circle Circle Right Up Triangle |
| 68 | Chain 1 (step 4) | Down Left Down Circle |  | Down Down Cross Left Down Circle |
| 69 | Chain 2 (step 1) | Down Down Down Cross |  | Down Down Down Circle Down Down Cross |
| 70 | Chain 2 (step 2) | Down Up Up Triangle |  | Down Circle Circle Up Up Triangle |
| 71 | Chain 2 (step 3) | Up Down Down Square |  | Up Up Circle Down Down Square |
| 72 | Chain 2 (step 4) | Up Up Up Circle |  | Up Cross Up Up Up Circle |
| 73 | Chain 3 (step 1) | Down Cross Down Down Circle | Down Down Circle | Down Down Left Cross Down Circle |
| 74 | Chain 3 (step 2) | Up Circle Down Triangle | Up Down Triangle | Up Circle Circle Left Down Triangle |
| 75 | Chain 3 (step 3) | Up Up Circle |  | Up Cross Left Up Up Circle |
| 76 | Chain 3 (step 4) | Down Down Down Up Triangle | Down Up Triangle | Down Down Down Circle Up Triangle |
| 77 | Chain 4 (step 1) | Up Up Circle Right Square | Up Right Square | Up Down Circle Up Right Square |
| 78 | Chain 4 (step 2) | Up Circle Down Up Cross | Up Down Up Cross | Up Circle Circle Down Up Right Cross |
| 79 | Chain 4 (step 3) | Left Cross Right Left Circle | Left Right Left Circle | Left Cross Cross Right Left Circle |
| 80 | Chain 4 (step 4) | Right Circle Circle Right Right Triangle | Right Right Right Triangle | Right Right Circle Right Right Right Triangle |

### Pinky

Source: new (no Mix lists of its own). Tempo: 120 BPM. Commands different from the original: 52 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Triangle Up Circle | 2 |  |  | Circle | Up Up Circle |
| 2 | Level 0 (chain start) | Up Circle | 3 | 7 |  | Circle | Up Triangle Circle |
| 3 | Level 0 (chain start) | Right Left Cross | 4 |  |  | Right Cross |  |
| 4 | Level 0 (chain start) | Down Triangle Cross |  |  | yes | Down Cross | Down Triangle Left Cross |
| 5 | Level 1 (chain start) | Left Cross | 6 |  |  | Cross | Up Triangle Down Cross |
| 6 | Level 1 (chain start) | Right Up Cross | 7 | 13 |  | Right Cross | Right Left Triangle Right Cross |
| 7 | Level 1 (chain start) | Left Left Square | 8 |  |  | Left Square | Left Left Right Square |
| 8 | Level 1 (chain start) | Down Triangle Square | 9 | 15 |  | Down Square | Down Down Up Triangle Square |
| 9 | Level 1 (chain start) | Down Left Down Triangle | 10 |  |  | Down Down Triangle | Down Down Circle Down Triangle |
| 10 | Level 1 (chain start) | Right Circle Right Triangle |  |  | yes | Right Right Triangle |  |
| 11 | Level 2 (chain start) | Right Down Left Circle | 12 |  |  | Circle | Triangle Right Right Circle |
| 12 | Level 2 (chain start) | Right Triangle Left Circle | 13 | 19 |  | Right Circle | Right Right Triangle Left Circle |
| 13 | Level 2 (chain start) | Up Right Up Square | 14 |  |  | Up Up Square | Up Triangle Up Up Square |
| 14 | Level 2 (chain start) | Up Triangle Up Square | 15 | 21 |  | Up Up Square | Up Up Triangle Up Square |
| 15 | Level 2 (chain start) | Left Right Circle | 16 |  |  |  | Left Triangle Right Left Circle |
| 16 | Level 2 (chain start) | Down Down Right Circle |  |  | yes | Down Right Circle | Down Triangle Right Up Circle |
| 17 | Level 3 (chain start) | Left Down Left Cross | 18 |  |  | Cross | Left Left Triangle Cross |
| 18 | Level 3 (chain start) | Right Right Left Left Cross | 19 | 25 |  | Right Cross | Right Triangle Left Left Cross |
| 19 | Level 3 (chain start) | Up Circle Up Triangle | 20 |  |  | Up Up Triangle | Up Up Circle Down Up Triangle |
| 20 | Level 3 (chain start) | Up Up Circle Up Right Triangle | 21 | 27 |  | Up Right Triangle |  |
| 21 | Level 3 (chain start) | Left Up Right Cross | 22 |  |  | Left Right Cross | Left Triangle Right Up Down Cross |
| 22 | Level 3 (chain start) | Down Triangle Down Down Cross |  |  | yes | Down Down Down Cross | Down Left Circle Triangle Down Down Cross |
| 23 | Level 4 (chain start) | Left Down Left Circle | 24 |  |  | Circle | Triangle Left Right Circle |
| 24 | Level 4 (chain start) | Right Right Up Triangle Circle | 25 | 31 |  | Right Circle |  |
| 25 | Level 4 (chain start) | Up Circle Left Up Up Triangle | 26 |  |  | Up Up Triangle |  |
| 26 | Level 4 (chain start) | Up Right Right Up Triangle | 27 | 33 |  | Up Right Triangle | Up Circle Circle Down Right Triangle |
| 27 | Level 4 (chain start) | Up Triangle Up Up Circle | 28 |  |  | Up Up Up Circle | Up Triangle Left Up Up Triangle Circle |
| 28 | Level 4 (chain start) | Left Left Right Left Left Circle | 29 | 35 |  | Left Left Left Circle | Left Left Right Down Left Triangle Circle |
| 29 | Level 4 (chain start) | Right Up Right Down Circle Triangle | 30 |  |  | Right Up Right Triangle | Right Up Up Right Circle Circle Triangle |
| 30 | Level 4 (chain start) | Up Down Up Circle Down Triangle |  |  | yes | Up Down Up Down Triangle | Up Down Up Circle Down Up Triangle |
| 31 | Just route 1 | Up Up Circle Right Up Triangle | 32 |  |  | Up Up Triangle |  |
| 32 | Just route 1 | Up Right Circle Right Triangle | 33 | 37 |  | Up Right Triangle | Up Right Left Circle Right Triangle |
| 33 | Just route 1 | Up Up Right Up Down Square | 34 |  |  | Up Up Up Square | Up Up Triangle Up Up Triangle Square |
| 34 | Just route 1 | Up Down Left Right Square | 35 | 39 |  |  | Up Up Triangle Down Left Right Square |
| 35 | Just route 1 | Down Up Down Up Circle | 36 |  |  |  | Down Triangle Up Down Up Triangle Circle |
| 36 | Just route 1 | Left Left Up Right Right Triangle Circle |  |  | yes | Left Left Up Right Right Circle |  |
| 37 | Just route 2 | Up Up Down Up Circle | 38 |  |  | Up Up Up Circle | Up Triangle Up Up Triangle Left Circle |
| 38 | Just route 2 | Up Down Left Right Circle | 39 | 41 |  |  | Up Down Left Triangle Right Up Circle |
| 39 | Just route 2 | Down Down Right Left Left Cross | 40 |  |  |  | Down Down Right Triangle Left Triangle Cross |
| 40 | Just route 2 | Down Left Right Up Left Cross |  |  | yes |  | Down Triangle Left Right Up Left Cross |
| 41 | Just route 3 | Down Down Right Left Left Square | 42 |  |  |  | Down Down Right Triangle Left Triangle Square |
| 42 | Just route 3 | Down Left Right Up Left Square |  |  | yes |  | Down Triangle Left Right Up Left Square |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Up Triangle Left Up Circle | Up Left Up Circle |  |
| 51 | Single | Right Down Square |  | Right Triangle Down Square |
| 52 | Single | Left Up Circle Triangle | Left Triangle | Left Left Right Triangle |
| 53 | Pair | Up Down Right Circle |  | Up Triangle Down Right Right Circle |
| 54 | Pair | Left Right Down Cross |  | Left Triangle Right Triangle Down Cross |
| 55 | Pair | Up Left Up Cross |  | Up Down Left Up Triangle Cross |
| 56 | Pair | Right Left Down Square |  | Right Left Down Up Triangle Square |
| 57 | Pair | Down Left Up Triangle |  | Down Down Circle Left Up Triangle |
| 58 | Pair | Right Up Down Circle Triangle | Right Up Down Triangle | Right Circle Up Circle Down Triangle |
| 59 | Pair | Right Down Down Cross | Right Down Cross | Right Down Triangle Down Down Cross |
| 60 | Pair | Left Triangle Right Circle | Left Right Circle | Left Left Triangle Right Circle |
| 61 | Pair | Up Left Right Circle | Up Left Circle | Up Triangle Up Left Circle |
| 62 | Pair | Right Up Up Left Triangle | Right Left Triangle | Right Up Down Circle Left Triangle |
| 63 | Pair | Left Left Down Triangle Cross | Left Cross |  |
| 64 | Pair | Down Right Square |  | Down Down Triangle Right Square |
| 65 | Chain 1 (step 1) | Up Left Up Circle |  | Up Up Triangle Left Up Circle |
| 66 | Chain 1 (step 2) | Right Left Down Cross |  | Right Triangle Left Down Triangle Cross |
| 67 | Chain 1 (step 3) | Up Down Right Square |  | Up Down Up Right Triangle Square |
| 68 | Chain 1 (step 4) | Left Right Down Triangle |  | Left Left Circle Right Down Triangle |
| 69 | Chain 2 (step 1) | Right Right Triangle Down Circle | Right Down Circle | Right Right Triangle Down Down Circle |
| 70 | Chain 2 (step 2) | Left Triangle Right Cross | Left Right Cross | Left Left Triangle Right Triangle Cross |
| 71 | Chain 2 (step 3) | Down Down Left Up Square | Down Left Up Square |  |
| 72 | Chain 2 (step 4) | Right Circle Up Down Triangle | Right Up Down Triangle | Right Right Circle Up Down Triangle |
| 73 | Chain 3 (step 1) | Left Right Down Down Circle | Left Circle | Left Triangle Triangle Down Circle |
| 74 | Chain 3 (step 2) | Down Triangle Right Down Cross | Down Right Cross | Down Down Triangle Right Down Cross |
| 75 | Chain 3 (step 3) | Up Up Left Triangle | Up Left Triangle | Up Left Circle Left Up Triangle |
| 76 | Chain 3 (step 4) | Right Triangle Left Square | Right Left Square | Right Circle Left Triangle Left Square |
| 77 | Chain 4 (step 1) | Up Up Right Circle | Up Right Circle | Up Up Triangle Right Left Circle |
| 78 | Chain 4 (step 2) | Up Down Up Cross |  | Up Up Triangle Down Up Cross |
| 79 | Chain 4 (step 3) | Left Right Left Circle Triangle | Left Right Left Triangle | Left Right Left Up Circle Triangle |
| 80 | Chain 4 (step 4) | Right Right Right Square |  | Right Triangle Right Right Triangle Square |

### Gas-O

Source: new (no Mix lists of its own). Tempo: 140 BPM. Commands different from the original: 47 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Right Triangle Circle | 2 |  |  | Circle | Right Left Circle |
| 2 | Level 0 (chain start) | Triangle Square | 3 | 7 |  | Square |  |
| 3 | Level 0 (chain start) | Right Triangle | 4 |  |  |  | Square Right Triangle |
| 4 | Level 0 (chain start) | Down Down Circle |  |  | yes | Down Circle | Down Left Circle |
| 5 | Level 1 (chain start) | Right Square | 6 |  |  | Square | Right Triangle Right Square |
| 6 | Level 1 (chain start) | Right Up Triangle | 7 | 13 |  | Right Triangle | Right Right Right Triangle |
| 7 | Level 1 (chain start) | Left Down Square | 8 |  |  | Left Square | Triangle Left Left Square |
| 8 | Level 1 (chain start) | Triangle Down Cross | 9 | 15 |  | Down Cross | Triangle Down Down Cross |
| 9 | Level 1 (chain start) | Down Down Down Square | 10 |  |  | Down Down Square | Down Down Square |
| 10 | Level 1 (chain start) | Right Square Right Triangle |  |  | yes | Right Right Triangle |  |
| 11 | Level 2 (chain start) | Right Right Triangle | 12 |  |  | Triangle | Right Up Square Triangle |
| 12 | Level 2 (chain start) | Right Right Right Triangle | 13 | 19 |  | Right Triangle | Right Left Right Triangle |
| 13 | Level 2 (chain start) | Up Up Square | 14 |  |  |  | Up Triangle Up Square |
| 14 | Level 2 (chain start) | Up Triangle Up Circle | 15 | 21 |  | Up Up Circle |  |
| 15 | Level 2 (chain start) | Left Right Right Triangle | 16 |  |  | Left Right Triangle | Left Square Right Triangle |
| 16 | Level 2 (chain start) | Down Square Right Triangle |  |  | yes | Down Right Triangle | Down Right Right Triangle |
| 17 | Level 3 (chain start) | Right Down Right Circle | 18 |  |  | Circle | Triangle Right Up Circle |
| 18 | Level 3 (chain start) | Right Left Left Triangle | 19 | 25 |  | Right Triangle | Square Right Right Left Triangle |
| 19 | Level 3 (chain start) | Up Square Up Triangle | 20 |  |  | Up Up Triangle | Up Up Square Up Triangle |
| 20 | Level 3 (chain start) | Up Up Right Cross | 21 | 27 |  | Up Right Cross | Up Up Triangle Right Cross |
| 21 | Level 3 (chain start) | Left Triangle Right Circle | 22 |  |  | Left Right Circle | Left Left Triangle Right Circle |
| 22 | Level 3 (chain start) | Down Square Down Down Triangle |  |  | yes | Down Down Down Triangle | Down Down Square Down Down Triangle |
| 23 | Level 4 (chain start) | Down Up Triangle Circle | 24 |  |  | Circle | Up Up Down Circle |
| 24 | Level 4 (chain start) | Right Right Square Right Triangle | 25 | 31 |  | Right Triangle |  |
| 25 | Level 4 (chain start) | Up Triangle Up Up Circle | 26 |  |  | Up Up Circle | Up Up Right Triangle Up Circle |
| 26 | Level 4 (chain start) | Up Up Right Square | 27 | 33 |  | Up Right Square | Up Left Up Triangle Right Square |
| 27 | Level 4 (chain start) | Up Up Up Triangle | 28 |  |  |  | Up Up Square Up Up Triangle |
| 28 | Level 4 (chain start) | Left Right Left Left Cross | 29 | 35 |  | Left Left Left Cross | Left Triangle Triangle Left Left Cross |
| 29 | Level 4 (chain start) | Right Triangle Up Right Square | 30 |  |  | Right Up Right Square | Right Right Triangle Up Right Square |
| 30 | Level 4 (chain start) | Up Down Up Down Circle |  |  | yes |  | Up Down Triangle Up Down Circle |
| 31 | Just route 1 | Up Triangle Up Up Cross | 32 |  |  | Up Up Cross | Up Up Left Triangle Up Cross |
| 32 | Just route 1 | Up Square Up Right Triangle | 33 | 37 |  | Up Right Triangle | Up Square Square Down Right Triangle |
| 33 | Just route 1 | Up Square Up Up Triangle | 34 |  |  | Up Up Up Triangle | Up Square Square Left Up Up Triangle |
| 34 | Just route 1 | Up Down Triangle Left Right Cross | 35 | 39 |  | Up Down Left Right Cross |  |
| 35 | Just route 1 | Down Up Square Down Up Triangle | 36 |  |  | Down Up Down Up Triangle |  |
| 36 | Just route 1 | Left Left Triangle Up Right Right Circle |  |  | yes | Left Left Up Right Right Circle | Left Left Triangle Right Right Circle |
| 37 | Just route 2 | Up Triangle Triangle Up Up Circle | 38 |  |  | Up Up Up Circle |  |
| 38 | Just route 2 | Up Down Square Left Right Triangle | 39 | 41 |  | Up Down Left Right Triangle |  |
| 39 | Just route 2 | Down Down Right Left Left Circle | 40 |  |  |  | Down Down Triangle Left Left Circle |
| 40 | Just route 2 | Down Left Triangle Right Up Left Circle |  |  | yes | Down Left Right Up Left Circle | Down Left Triangle Up Left Circle |
| 41 | Just route 3 | Down Down Triangle Right Left Left Circle | 42 |  |  | Down Down Right Left Left Circle | Down Square Triangle Left Left Circle |
| 42 | Just route 3 | Down Left Triangle Right Up Left Circle |  |  | yes | Down Left Right Up Left Circle | Down Left Triangle Up Left Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Down Right Up Triangle |  | Left Square Right Up Triangle |
| 51 | Single | Up Triangle Down Square | Up Down Square | Up Down Square |
| 52 | Single | Triangle Right Circle | Right Circle |  |
| 53 | Pair | Right Down Square Left Up Triangle | Right Down Left Up Triangle | Right Square Left Up Triangle |
| 54 | Pair | Down Right Square Up Left Triangle | Down Right Up Left Triangle | Down Square Up Left Triangle |
| 55 | Pair | Left Down Triangle Right Up Circle | Left Down Right Up Circle | Left Triangle Right Up Circle |
| 56 | Pair | Up Left Down Right Circle |  | Up Triangle Down Right Circle |
| 57 | Pair | Down Up Down Cross |  | Down Triangle Up Down Cross |
| 58 | Pair | Left Right Up Down Circle |  | Left Triangle Up Down Circle |
| 59 | Pair | Up Down Square |  | Up Triangle Up Down Square |
| 60 | Pair | Right Left Right Circle |  | Right Triangle Right Circle |
| 61 | Pair | Down Up Circle |  | Down Triangle Down Up Circle |
| 62 | Pair | Up Right Left Triangle |  |  |
| 63 | Pair | Right Circle |  | Triangle Right Right Right Circle |
| 64 | Pair | Left Triangle Right Square | Left Right Square | Left Triangle Left Right Square |
| 65 | Chain 1 (step 1) | Left Down Right Up Circle |  | Left Triangle Right Up Circle |
| 66 | Chain 1 (step 2) | Up Left Down Right Triangle |  | Up Square Down Right Triangle |
| 67 | Chain 1 (step 3) | Right Down Left Up Triangle |  | Right Square Left Up Triangle |
| 68 | Chain 1 (step 4) | Down Right Up Left Triangle |  | Down Square Up Left Triangle |
| 69 | Chain 2 (step 1) | Up Down Up Triangle | Up Down Triangle | Up Up Square Down Triangle |
| 70 | Chain 2 (step 2) | Right Left Right Cross |  | Right Triangle Left Right Cross |
| 71 | Chain 2 (step 3) | Down Up Down Square |  | Down Triangle Up Down Square |
| 72 | Chain 2 (step 4) | Left Right Up Down Triangle |  | Left Square Up Down Triangle |
| 73 | Chain 3 (step 1) | Right Down Triangle | Right Triangle | Right Square Right Right Triangle |
| 74 | Chain 3 (step 2) | Left Right Square |  | Left Left Triangle Right Square |
| 75 | Chain 3 (step 3) | Down Up Triangle |  | Down Down Square Up Triangle |
| 76 | Chain 3 (step 4) | Up Right Left Circle |  | Up Triangle Right Left Circle |
| 77 | Chain 4 (step 1) | Up Right Square |  | Up Triangle Up Right Square |
| 78 | Chain 4 (step 2) | Up Square Down Up Triangle | Up Down Up Triangle |  |
| 79 | Chain 4 (step 3) | Left Right Left Square |  | Left Triangle Right Left Square |
| 80 | Chain 4 (step 4) | Right Square Right Right Triangle | Right Right Right Triangle |  |

### Burger Dog

Source: inherits Hamm. Tempo: 110 BPM. Commands different from the original: 53 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Left Square | 2 |  |  | Square | Left Down Circle Square |
| 2 | Level 0 (chain start) | Left Circle Square | 3 | 7 |  | Square |  |
| 3 | Level 0 (chain start) | Right Up Triangle | 4 |  |  | Right Triangle | Right Right Up Triangle |
| 4 | Level 0 (chain start) | Cross Down Circle |  |  | yes | Down Circle | Down Down Circle |
| 5 | Level 1 (chain start) | Up Circle | 6 |  |  | Circle | Cross Up Right Circle |
| 6 | Level 1 (chain start) | Right Right Triangle | 7 | 13 |  | Right Triangle | Circle Right Right Right Triangle |
| 7 | Level 1 (chain start) | Left Down Cross | 8 |  |  | Left Cross | Left Circle Left Down Cross |
| 8 | Level 1 (chain start) | Circle Down Square | 9 | 15 |  | Down Square | Circle Down Down Left Square |
| 9 | Level 1 (chain start) | Down Down Down Circle | 10 |  |  | Down Down Circle | Down Cross Down Down Circle |
| 10 | Level 1 (chain start) | Right Circle Right Cross |  |  | yes | Right Right Cross | Right Right Circle Right Cross |
| 11 | Level 2 (chain start) | Right Right Right Triangle | 12 |  |  | Triangle | Right Right Circle Triangle |
| 12 | Level 2 (chain start) | Right Right Right Circle | 13 | 19 |  | Right Circle | Right Left Right Right Circle |
| 13 | Level 2 (chain start) | Up Circle Up Triangle | 14 |  |  | Up Up Triangle | Up Circle Circle Up Triangle |
| 14 | Level 2 (chain start) | Up Circle Up Square | 15 | 21 |  | Up Up Square | Up Circle Up Right Up Square |
| 15 | Level 2 (chain start) | Left Circle Left Right Cross | 16 |  |  | Left Right Cross | Left Circle Right Circle Right Cross |
| 16 | Level 2 (chain start) | Down Right Square |  |  | yes |  | Down Down Down Right Square |
| 17 | Level 3 (chain start) | Right Right Right Cross | 18 |  |  | Cross | Circle Right Up Cross |
| 18 | Level 3 (chain start) | Right Circle Right Right Triangle | 19 | 25 |  | Right Triangle |  |
| 19 | Level 3 (chain start) | Up Down Up Up Cross | 20 |  |  | Up Up Cross | Up Circle Up Down Up Cross |
| 20 | Level 3 (chain start) | Up Cross Right Circle | 21 | 27 |  | Up Right Circle | Up Cross Up Up Right Circle |
| 21 | Level 3 (chain start) | Left Left Circle Right Cross | 22 |  |  | Left Right Cross | Left Left Circle Left Right Cross |
| 22 | Level 3 (chain start) | Down Circle Down Down Triangle |  |  | yes | Down Down Down Triangle | Down Down Circle Circle Down Down Triangle |
| 23 | Level 4 (chain start) | Up Up Down Triangle | 24 |  |  | Triangle | Left Up Circle Triangle |
| 24 | Level 4 (chain start) | Right Right Circle Right Cross | 25 | 31 |  | Right Cross | Right Circle Right Left Cross |
| 25 | Level 4 (chain start) | Up Circle Up Up Square | 26 |  |  | Up Up Square | Up Up Circle Up Up Square |
| 26 | Level 4 (chain start) | Up Up Up Right Triangle | 27 | 33 |  | Up Right Triangle | Up Up Circle Circle Right Triangle |
| 27 | Level 4 (chain start) | Up Circle Up Up Up Cross | 28 |  |  | Up Up Up Cross | Up Circle Down Circle Up Up Cross |
| 28 | Level 4 (chain start) | Left Circle Left Left Triangle | 29 | 35 |  | Left Left Left Triangle | Left Left Left Circle Left Left Triangle |
| 29 | Level 4 (chain start) | Right Left Up Right Circle | 30 |  |  | Right Up Right Circle | Right Right Cross Cross Up Right Circle |
| 30 | Level 4 (chain start) | Up Down Up Down Square |  |  | yes |  | Up Down Circle Up Up Down Square |
| 31 | Just route 1 | Up Down Down Down Up Square | 32 |  |  | Up Up Square | Up Up Circle Down Up Square |
| 32 | Just route 1 | Up Up Circle Up Right Triangle | 33 | 37 |  | Up Right Triangle |  |
| 33 | Just route 1 | Up Circle Circle Up Up Square | 34 |  |  | Up Up Up Square | Up Up Circle Circle Up Up Square |
| 34 | Just route 1 | Up Down Left Right Cross | 35 | 39 |  |  | Up Down Circle Up Left Right Cross |
| 35 | Just route 1 | Down Up Circle Down Up Triangle | 36 |  |  | Down Up Down Up Triangle | Down Up Circle Circle Down Up Triangle |
| 36 | Just route 1 | Left Left Cross Up Right Right Circle |  |  | yes | Left Left Up Right Right Circle |  |
| 37 | Just route 2 | Up Up Down Up Up Square | 38 |  |  | Up Up Up Square | Up Circle Circle Up Up Up Square |
| 38 | Just route 2 | Up Down Circle Left Right Triangle | 39 | 41 |  | Up Down Left Right Triangle | Up Down Up Circle Left Right Triangle |
| 39 | Just route 2 | Down Down Circle Right Left Left Triangle | 40 |  |  | Down Down Right Left Left Triangle | Down Cross Circle Right Left Left Triangle |
| 40 | Just route 2 | Down Left Cross Right Up Left Circle |  |  | yes | Down Left Right Up Left Circle |  |
| 41 | Just route 3 | Down Down Cross Right Left Left Circle | 42 |  |  | Down Down Right Left Left Circle | Down Cross Cross Right Left Left Circle |
| 42 | Just route 3 | Down Left Right Up Left Circle |  |  | yes |  | Down Left Cross Right Up Left Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Right Up Cross |  | Down Circle Right Up Cross |
| 51 | Single | Down Down Down Triangle |  | Down Circle Down Down Triangle |
| 52 | Single | Down Down Circle |  | Down Cross Down Circle |
| 53 | Pair | Up Right Up Square |  | Up Up Circle Right Up Square |
| 54 | Pair | Down Cross Left Down Circle | Down Left Down Circle | Down Down Cross Cross Left Down Circle |
| 55 | Pair | Down Right Up Square |  | Down Circle Circle Right Up Square |
| 56 | Pair | Up Left Down Circle |  | Up Cross Up Left Down Up Circle |
| 57 | Pair | Up Down Down Circle |  | Up Cross Up Down Down Circle |
| 58 | Pair | Up Up Up Triangle |  | Up Circle Up Up Up Triangle |
| 59 | Pair | Down Cross Cross Down Down Circle | Down Down Down Circle | Down Down Cross Down Down Circle |
| 60 | Pair | Down Up Up Square |  | Down Circle Circle Up Up Square |
| 61 | Pair | Up Circle Up Up Triangle | Up Up Triangle | Up Circle Down Up Up Triangle |
| 62 | Pair | Down Up Up Cross | Down Up Cross | Down Down Circle Up Up Cross |
| 63 | Pair | Down Down Down Left Circle | Down Down Circle | Down Cross Down Down Left Circle |
| 64 | Pair | Up Circle Down Square | Up Down Square | Up Circle Up Circle Down Square |
| 65 | Chain 1 (step 1) | Down Cross Right Up Circle | Down Right Up Circle | Down Cross Right Cross Right Up Circle |
| 66 | Chain 1 (step 2) | Up Left Up Down Cross | Up Left Down Cross | Up Up Right Circle Left Down Cross |
| 67 | Chain 1 (step 3) | Up Right Up Triangle |  | Up Up Circle Circle Right Up Triangle |
| 68 | Chain 1 (step 4) | Down Left Down Circle |  | Down Down Cross Left Down Circle |
| 69 | Chain 2 (step 1) | Down Down Down Cross |  | Down Down Down Circle Down Down Cross |
| 70 | Chain 2 (step 2) | Down Up Up Triangle |  | Down Circle Circle Up Up Triangle |
| 71 | Chain 2 (step 3) | Up Down Down Square |  | Up Up Circle Down Down Square |
| 72 | Chain 2 (step 4) | Up Up Up Circle |  | Up Cross Up Up Up Circle |
| 73 | Chain 3 (step 1) | Down Cross Down Down Circle | Down Down Circle | Down Down Left Cross Down Circle |
| 74 | Chain 3 (step 2) | Up Circle Down Triangle | Up Down Triangle | Up Circle Circle Left Down Triangle |
| 75 | Chain 3 (step 3) | Up Up Circle |  | Up Cross Left Up Up Circle |
| 76 | Chain 3 (step 4) | Down Down Down Up Triangle | Down Up Triangle | Down Down Down Circle Up Triangle |
| 77 | Chain 4 (step 1) | Up Up Circle Right Square | Up Right Square | Up Down Circle Up Right Square |
| 78 | Chain 4 (step 2) | Up Circle Down Up Cross | Up Down Up Cross | Up Circle Circle Down Up Right Cross |
| 79 | Chain 4 (step 3) | Left Cross Right Left Circle | Left Right Left Circle | Left Cross Cross Right Left Circle |
| 80 | Chain 4 (step 4) | Right Circle Circle Right Right Triangle | Right Right Right Triangle | Right Right Circle Right Right Right Triangle |

### Heat (BAG1)

Source: varies Heat. Tempo: 140 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Square | 2 |  |  |  | Left Up Square |
| 2 | Level 0 (chain start) | Right Right Square | 3 | 7 |  |  | Right Triangle Square |
| 3 | Level 0 (chain start) | Right Down Triangle | 4 |  |  |  |  |
| 4 | Level 0 (chain start) | Right Down Left Circle |  |  | yes | Right Right Left Circle | Right Down Triangle Circle |
| 5 | Level 1 (chain start) | Right Up Circle | 6 |  |  |  | Right Up Triangle Circle |
| 6 | Level 1 (chain start) | Down Down Triangle | 7 | 13 |  |  | Down Down Left Circle Triangle |
| 7 | Level 1 (chain start) | Down Right Cross | 8 |  |  |  | Down Right Left Triangle Cross |
| 8 | Level 1 (chain start) | Right Down Left Square | 9 | 15 |  |  | Right Down Left Triangle Square |
| 9 | Level 1 (chain start) | Left Down Down Circle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Up Up Left Cross |  |  | yes |  | Up Up Left Triangle Cross |
| 11 | Level 2 (chain start) | Right Down Right Triangle | 12 |  |  |  | Right Down Right Circle Triangle |
| 12 | Level 2 (chain start) | Down Left Left Circle | 13 | 19 |  |  | Down Left Left Triangle Circle |
| 13 | Level 2 (chain start) | Up Up Up Triangle | 14 |  |  | Up Down Up Triangle | Up Up Up Circle Triangle |
| 14 | Level 2 (chain start) | Up Left Right Square | 15 | 21 |  |  | Up Left Right Triangle Square |
| 15 | Level 2 (chain start) | Left Up Right Cross | 16 |  |  |  | Left Up Right Triangle Cross |
| 16 | Level 2 (chain start) | Left Down Up Triangle Square |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Left Up Left Cross | 18 |  |  |  | Left Left Up Left Triangle Cross |
| 18 | Level 3 (chain start) | Down Right Up Circle Triangle | 19 | 25 |  |  | Down Right Up Circle Right Triangle |
| 19 | Level 3 (chain start) | Left Down Right Up Cross | 20 |  |  |  | Left Down Right Up Triangle Cross |
| 20 | Level 3 (chain start) | Up Left Down Down Circle | 21 | 27 |  |  | Up Left Down Triangle Triangle Circle |
| 21 | Level 3 (chain start) | Up Left Down Right Cross | 22 |  |  |  | Up Left Down Right Triangle Circle Cross |
| 22 | Level 3 (chain start) | Up Down Left Left Triangle |  |  | yes |  | Up Down Left Left Circle Triangle |
| 23 | Level 4 (chain start) | Left Up Left Left Triangle | 24 |  |  |  | Left Up Left Left Circle Circle Triangle |
| 24 | Level 4 (chain start) | Right Up Left Right Cross | 25 | 31 |  | Down Up Left Right Cross | Right Up Left Right Left Triangle Cross |
| 25 | Level 4 (chain start) | Left Down Right Up Triangle Square | 26 |  |  |  | Left Down Right Up Triangle Circle Square |
| 26 | Level 4 (chain start) | Up Left Right Up Triangle | 27 | 33 |  |  | Up Left Right Up Circle Down Triangle |
| 27 | Level 4 (chain start) | Down Left Right Up Cross | 28 |  |  |  | Down Left Right Up Triangle Circle Cross |
| 28 | Level 4 (chain start) | Left Up Down Up Down Triangle | 29 | 35 |  |  | Left Up Down Up Down Circle Triangle |
| 29 | Level 4 (chain start) | Up Right Left Right Left Circle | 30 |  |  | Up Down Left Right Left Circle | Up Down Up Right Triangle Triangle Circle |
| 30 | Level 4 (chain start) | Left Right Left Right Left Square |  |  | yes |  | Left Right Left Right Left Triangle Square |
| 31 | Just route 1 | Right Up Up Right Square | 32 |  |  | Right Up Left Right Square | Right Up Up Right Triangle Circle Square |
| 32 | Just route 1 | Up Up Down Down Up Triangle | 33 | 37 |  |  | Up Up Down Down Up Circle Triangle |
| 33 | Just route 1 | Left Down Right Up Down Square | 34 |  |  |  | Left Down Right Up Circle Triangle Square |
| 34 | Just route 1 | Up Left Down Left Down Cross | 35 | 39 |  |  | Up Left Down Left Down Triangle Cross |
| 35 | Just route 1 | Left Up Down Up Down Triangle | 36 |  |  | Left Right Down Up Down Triangle | Up Right Down Up Circle Circle Triangle |
| 36 | Just route 1 | Down Left Right Up Down Circle |  |  | yes |  | Down Left Right Up Down Triangle Circle |
| 37 | Just route 2 | Down Left Up Left Down Square | 38 |  |  |  | Down Left Up Left Circle Triangle Square |
| 38 | Just route 2 | Right Left Left Right Up Triangle | 39 | 41 |  |  | Right Left Left Right Up Circle Triangle |
| 39 | Just route 2 | Left Right Up Triangle Up Triangle | 40 |  |  |  | Left Right Up Triangle Up Circle Triangle |
| 40 | Just route 2 | Down Triangle Down Triangle Down Circle |  |  | yes |  | Down Up Left Down Triangle Down Circle |
| 41 | Just route 3 | Left Up Right Down Left Circle | 42 |  |  |  | Left Up Right Down Triangle Triangle Circle |
| 42 | Just route 3 | Up Right Down Left Up Right Circle |  |  | yes |  | Up Right Down Left Up Triangle Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Up Left Right Cross |  | Down Up Left Triangle Cross |
| 51 | Single | Left Right Left Up Triangle | Left Right Left Right Triangle | Left Up Left Circle Triangle |
| 52 | Single | Left Up Right Circle |  | Left Up Triangle Circle |
| 53 | Pair | Left Right Right Down Up Square | Left Right Down Down Up Square | Left Right Down Right Triangle Square |
| 54 | Pair | Up Circle Down Circle Up Circle |  |  |
| 55 | Pair | Left Right Left Right Square |  | Left Right Left Right Triangle Square |
| 56 | Pair | Up Up Down Up Right Circle |  | Up Up Down Up Triangle Circle |
| 57 | Pair | Down Down Left Right Circle |  | Down Down Left Right Triangle Circle |
| 58 | Pair | Left Right Down Up Down Triangle |  | Left Right Down Circle Circle Triangle |
| 59 | Pair | Right Down Left Circle |  | Right Down Left Triangle Left Circle |
| 60 | Pair | Down Left Down Right Square |  | Down Left Down Right Triangle Square |
| 61 | Pair | Right Left Up Triangle |  | Right Right Left Up Circle Triangle |
| 62 | Pair | Right Left Up Cross | Left Left Up Cross | Right Left Up Triangle Circle Cross |
| 63 | Pair | Left Down Up Circle |  | Left Up Down Up Triangle Circle |
| 64 | Pair | Down Up Right Square | Down Left Right Square | Down Down Left Up Triangle Square |
| 65 | Chain 1 (step 1) | Up Down Up Down Circle |  | Up Down Up Down Triangle Circle |
| 66 | Chain 1 (step 2) | Down Up Right Up Cross | Down Left Right Up Cross | Down Left Right Up Triangle Cross |
| 67 | Chain 1 (step 3) | Up Down Left Down Right Triangle |  | Up Down Left Down Circle Circle Triangle |
| 68 | Chain 1 (step 4) | Left Right Left Up Down Up Circle |  | Left Right Left Up Down Triangle Circle |
| 69 | Chain 2 (step 1) | Up Up Up Cross | Up Up Right Cross | Up Up Up Down Triangle Cross |
| 70 | Chain 2 (step 2) | Down Down Right Up Triangle | Left Down Right Up Triangle | Down Down Right Circle Circle Triangle |
| 71 | Chain 2 (step 3) | Left Down Up Down Square |  | Left Down Up Down Triangle Square |
| 72 | Chain 2 (step 4) | Left Up Right Down Left Circle |  | Left Up Right Down Triangle Triangle Circle |
| 73 | Chain 3 (step 1) | Down Right Up Circle |  | Down Right Left Up Triangle Circle |
| 74 | Chain 3 (step 2) | Up Down Down Triangle |  | Up Down Down Right Circle Triangle |
| 75 | Chain 3 (step 3) | Down Down Up Down Circle |  | Down Down Up Down Triangle Up Circle |
| 76 | Chain 3 (step 4) | Left Right Up Right Triangle |  | Left Right Up Right Circle Circle Triangle |
| 77 | Chain 4 (step 1) | Left Right Square |  | Left Right Triangle Left Square |
| 78 | Chain 4 (step 2) | Left Up Cross |  | Left Up Triangle Down Cross |
| 79 | Chain 4 (step 3) | Down Left Left Circle | Down Left Up Circle | Down Left Left Triangle Triangle Circle |
| 80 | Chain 4 (step 4) | Right Down Right Triangle | Up Down Right Triangle | Right Up Down Right Circle Triangle |

### Strike (BAG1)

Source: varies Strike. Tempo: 110 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Down Circle | 2 |  |  |  | Down Down Circle |
| 2 | Level 0 (chain start) | Up Cross | 3 | 7 |  |  | Cross Up Right Cross |
| 3 | Level 0 (chain start) | Left Right Circle | 4 |  |  | Left Left Circle | Circle Right Circle |
| 4 | Level 0 (chain start) | Cross Down Square |  |  | yes | Cross Up Square | Down Right Square |
| 5 | Level 1 (chain start) | Left Square | 6 |  |  |  | Left Left Up Square |
| 6 | Level 1 (chain start) | Right Triangle | 7 | 13 |  |  | Circle Right Right Triangle |
| 7 | Level 1 (chain start) | Up Circle Left Circle | 8 |  |  | Up Circle Up Circle | Up Circle Right Up Circle |
| 8 | Level 1 (chain start) | Down Cross Left Cross | 9 | 15 |  | Left Cross Left Cross | Down Cross Left Down Cross |
| 9 | Level 1 (chain start) | Down Circle Down Circle | 10 |  |  |  | Down Right Circle Down Circle |
| 10 | Level 1 (chain start) | Right Triangle Right Triangle |  |  | yes |  | Right Cross Triangle Right Triangle |
| 11 | Level 2 (chain start) | Up Triangle Up Triangle | 12 |  |  |  | Up Triangle Left Up Triangle |
| 12 | Level 2 (chain start) | Up Square Down Square | 13 | 19 |  |  | Up Circle Square Down Square |
| 13 | Level 2 (chain start) | Left Triangle Down Left Triangle | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Left Circle Right Circle | 15 | 21 |  |  | Left Left Circle Right Circle |
| 15 | Level 2 (chain start) | Up Cross Circle Down Circle | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Down Cross Up Cross |  |  | yes |  | Down Down Cross Up Cross |
| 17 | Level 3 (chain start) | Left Circle Up Right Square | 18 |  |  | Left Triangle Up Right Square | Left Down Cross Cross Up Square |
| 18 | Level 3 (chain start) | Left Square Circle Right Cross | 19 | 25 |  | Left Square Circle Left Cross | Left Left Circle Left Right Cross |
| 19 | Level 3 (chain start) | Left Up Square Right Square | 20 |  |  |  | Left Square Square Right Up Square |
| 20 | Level 3 (chain start) | Left Up Circle Up Circle | 21 | 27 |  |  | Left Up Square Circle Up Circle |
| 21 | Level 3 (chain start) | Right Square Cross Left Cross | 22 |  |  |  | Right Cross Up Right Left Cross |
| 22 | Level 3 (chain start) | Right Circle Up Left Circle |  |  | yes |  | Right Square Circle Down Left Circle |
| 23 | Level 4 (chain start) | Down Circle Cross Left Up Square | 24 |  |  |  |  |
| 24 | Level 4 (chain start) | Left Right Triangle Right Cross | 25 | 31 |  | Left Left Triangle Right Cross | Left Circle Triangle Right Right Cross |
| 25 | Level 4 (chain start) | Down Cross Down Cross Down Cross | 26 |  |  |  | Down Left Cross Down Cross Down Cross |
| 26 | Level 4 (chain start) | Down Circle Down Circle Down Cross | 27 | 33 |  |  | Down Circle Triangle Down Circle Down Cross |
| 27 | Level 4 (chain start) | Up Triangle Cross Right Right Circle | 28 |  |  |  |  |
| 28 | Level 4 (chain start) | Left Triangle Square Up Left Circle | 29 | 35 |  | Left Triangle Square Up Right Circle |  |
| 29 | Level 4 (chain start) | Down Triangle Square Left Down Circle | 30 |  |  |  |  |
| 30 | Level 4 (chain start) | Down Down Up Triangle Right Square |  |  | yes | Down Down Right Triangle Right Square |  |
| 31 | Just route 1 | Left Cross Right Cross Left Cross | 32 |  |  |  | Left Cross Right Down Cross Left Cross |
| 32 | Just route 1 | Up Circle Right Circle Down Circle | 33 | 37 |  |  | Up Circle Right Right Circle Down Circle |
| 33 | Just route 1 | Up Circle Down Circle Up Circle | 34 |  |  |  | Up Circle Cross Down Circle Up Circle |
| 34 | Just route 1 | Right Cross Down Cross Up Cross | 35 | 39 |  | Down Cross Down Cross Up Cross | Down Down Cross Down Cross Down Cross |
| 35 | Just route 1 | Left Circle Triangle Down Cross | 36 |  |  |  | Left Up Circle Triangle Down Cross |
| 36 | Just route 1 | Up Circle Up Circle Up Circle |  |  | yes |  | Up Circle Up Left Circle Up Circle |
| 37 | Just route 2 | Left Circle Down Cross Up Cross | 38 |  |  |  | Left Circle Down Cross Left Up Cross |
| 38 | Just route 2 | Down Square Right Cross Left Triangle | 39 | 41 |  |  | Down Square Cross Right Cross Left Triangle |
| 39 | Just route 2 | Left Triangle Left Square Left Cross | 40 |  |  |  | Left Triangle Left Square Left Up Cross |
| 40 | Just route 2 | Up Triangle Right Square Left Cross |  |  | yes |  | Up Triangle Right Down Square Left Cross |
| 41 | Just route 3 | Right Circle Left Triangle Down Circle | 42 |  |  |  | Right Circle Square Left Triangle Down Circle |
| 42 | Just route 3 | Right Triangle Up Square Right Circle |  |  | yes |  | Right Right Triangle Up Square Right Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Square Up Cross | Left Square Right Cross | Left Square Up Down Cross |
| 51 | Single | Down Cross Left Up Circle |  |  |
| 52 | Single | Cross Up Circle |  | Cross Up Up Circle |
| 53 | Pair | Right Square Circle Down Square |  | Right Square Circle Up Down Square |
| 54 | Pair | Up Cross Right Cross Up Cross | Left Cross Right Cross Up Cross | Up Up Cross Right Cross Up Cross |
| 55 | Pair | Left Left Cross Up Triangle |  | Left Cross Up Cross Up Triangle |
| 56 | Pair | Down Square Down Square Down Square |  | Down Square Down Square Down Left Square |
| 57 | Pair | Down Circle Up Circle |  | Down Right Circle Right Up Circle |
| 58 | Pair | Right Circle Cross Left Triangle |  | Right Right Circle Cross Left Triangle |
| 59 | Pair | Down Circle Right Circle |  | Down Down Triangle Circle Right Circle |
| 60 | Pair | Up Square Right Cross |  | Up Left Up Square Right Cross |
| 61 | Pair | Right Cross Right Cross |  | Right Circle Up Cross Right Cross |
| 62 | Pair | Down Circle Up Cross | Up Circle Up Cross | Down Up Cross Circle Up Cross |
| 63 | Pair | Cross Down Left Cross |  | Down Cross Down Cross |
| 64 | Pair | Left Circle Right Circle |  | Left Down Cross Circle Right Circle |
| 65 | Chain 1 (step 1) | Right Cross Right Triangle |  | Right Circle Cross Right Up Triangle |
| 66 | Chain 1 (step 2) | Up Circle Up Circle Up Circle |  | Up Circle Up Circle Left Up Circle |
| 67 | Chain 1 (step 3) | Up Circle Up Circle Down Square |  | Up Up Circle Up Circle Down Square |
| 68 | Chain 1 (step 4) | Left Circle Right Circle Left Circle |  | Left Circle Right Circle Left Down Circle |
| 69 | Chain 2 (step 1) | Left Left Square Left Square |  | Left Cross Up Square Left Square |
| 70 | Chain 2 (step 2) | Left Triangle Square Right Circle |  | Left Up Square Right Up Circle |
| 71 | Chain 2 (step 3) | Left Up Cross Up Square |  | Left Square Cross Up Right Square |
| 72 | Chain 2 (step 4) | Up Cross Up Cross Down Cross | Down Cross Up Cross Down Cross | Up Down Cross Up Cross Down Cross |
| 73 | Chain 3 (step 1) | Triangle Right Right Square |  |  |
| 74 | Chain 3 (step 2) | Up Circle Left Cross |  | Up Cross Circle Left Up Cross |
| 75 | Chain 3 (step 3) | Left Cross Up Circle |  | Left Cross Up Up Right Circle |
| 76 | Chain 3 (step 4) | Right Square Down Left Triangle |  | Right Right Cross Square Down Triangle |
| 77 | Chain 4 (step 1) | Down Cross Down Circle |  | Cross Circle Down Circle |
| 78 | Chain 4 (step 2) | Cross Down Up Triangle | Cross Down Down Triangle |  |
| 79 | Chain 4 (step 3) | Up Circle Up Circle |  | Up Left Cross Circle Up Circle |
| 80 | Chain 4 (step 4) | Down Cross Down Cross |  | Down Cross Left Up Down Cross |

### Kelly (BAG1)

Source: varies Kelly. Tempo: 104 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Right Circle | 2 |  |  |  | Right Square Circle |
| 2 | Level 0 (chain start) | Left Down Circle | 3 | 7 |  |  | Left Triangle Down Circle |
| 3 | Level 0 (chain start) | Circle Right Cross | 4 |  |  |  | Right Right Up Cross |
| 4 | Level 0 (chain start) | Down Down Cross |  |  | yes |  | Down Down Square Cross |
| 5 | Level 1 (chain start) | Left Right Cross | 6 |  |  | Right Left Cross | Right Right Left Right Cross |
| 6 | Level 1 (chain start) | Right Right Cross | 7 | 13 |  |  | Right Square Square Right Cross |
| 7 | Level 1 (chain start) | Up Right Left Square | 8 |  |  |  | Up Up Right Left Square |
| 8 | Level 1 (chain start) | Down Down Square | 9 | 15 |  | Down Right Square | Square Down Cross Down Square |
| 9 | Level 1 (chain start) | Right Right Right Triangle | 10 |  |  |  | Right Cross Right Down Right Triangle |
| 10 | Level 1 (chain start) | Left Left Left Triangle |  |  | yes |  | Triangle Left Left Left Circle Triangle |
| 11 | Level 2 (chain start) | Down Down Circle Circle | 12 |  |  |  | Down Down Down Circle Circle |
| 12 | Level 2 (chain start) | Up Square Up Left Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Down Square Right Square | 14 |  |  |  | Down Down Square Right Down Square |
| 14 | Level 2 (chain start) | Up Right Square Up Square | 15 | 21 |  | Right Right Square Up Square | Up Up Square Up Square Square |
| 15 | Level 2 (chain start) | Down Down Circle Down Circle | 16 |  |  |  | Down Down Down Circle Down Circle |
| 16 | Level 2 (chain start) | Down Circle Right Circle |  |  | yes |  | Down Up Circle Down Right Circle |
| 17 | Level 3 (chain start) | Left Left Left Up Cross | 18 |  |  |  | Left Cross Left Right Up Cross |
| 18 | Level 3 (chain start) | Triangle Up Left Up Cross | 19 | 25 |  |  | Triangle Up Down Left Up Cross |
| 19 | Level 3 (chain start) | Up Down Up Triangle | 20 |  |  |  | Up Down Up Circle Up Triangle |
| 20 | Level 3 (chain start) | Down Down Down Triangle Up Triangle | 21 | 27 |  |  | Down Down Down Triangle Down Triangle Triangle |
| 21 | Level 3 (chain start) | Down Cross Down Down Cross | 22 |  |  |  | Down Circle Down Cross Down Cross |
| 22 | Level 3 (chain start) | Cross Up Up Down Up Cross |  |  | yes |  |  |
| 23 | Level 4 (chain start) | Up Square Up Left Circle | 24 |  |  | Up Cross Up Left Circle | Up Left Square Up Left Circle |
| 24 | Level 4 (chain start) | Right Right Square Right Left Circle | 25 | 31 |  |  | Right Square Right Left Triangle Circle |
| 25 | Level 4 (chain start) | Up Cross Up Left Down Triangle | 26 |  |  |  |  |
| 26 | Level 4 (chain start) | Triangle Right Up Up Right Triangle | 27 | 33 |  | Triangle Up Up Up Right Triangle |  |
| 27 | Level 4 (chain start) | Right Right Left Right Left Circle | 28 |  |  |  | Right Right Triangle Left Right Circle |
| 28 | Level 4 (chain start) | Left Left Circle Left Left Down Circle | 29 | 35 |  | Left Left Circle Left Right Down Circle | Left Left Triangle Circle Left Down Circle |
| 29 | Level 4 (chain start) | Up Right Up Triangle Left Triangle | 30 |  |  |  | Up Up Right Up Triangle Left Triangle |
| 30 | Level 4 (chain start) | Left Up Square Down Down Triangle |  |  | yes |  | Left Up Triangle Square Down Down Triangle |
| 31 | Just route 1 | Right Right Left Down Circle Triangle | 32 |  |  |  | Cross Right Left Down Circle Triangle |
| 32 | Just route 1 | Up Down Down Up Up Circle Triangle | 33 | 37 |  |  |  |
| 33 | Just route 1 | Left Right Right Down Down Square | 34 |  |  |  | Square Circle Left Right Down Down Square |
| 34 | Just route 1 | Up Left Down Square Down Square | 35 | 39 |  | Up Up Down Square Down Square | Up Left Down Up Square Down Square |
| 35 | Just route 1 | Down Circle Up Up Circle | 36 |  |  |  | Down Circle Cross Down Up Up Circle |
| 36 | Just route 1 | Up Circle Right Right Down Up Circle |  |  | yes |  |  |
| 37 | Just route 2 | Down Down Left Circle Circle Circle | 38 |  |  |  | Down Down Down Left Circle Circle Circle |
| 38 | Just route 2 | Right Left Right Down Down Circle | 39 | 41 |  |  | Square Right Left Right Down Down Circle |
| 39 | Just route 2 | Right Left Left Right Right Cross | 40 |  |  |  | Circle Left Left Right Right Circle Cross |
| 40 | Just route 2 | Right Right Left Left Up Up Cross |  |  | yes |  | Right Right Cross Left Up Up Cross |
| 41 | Just route 3 | Left Down Right Down Down Square | 42 |  |  |  | Left Triangle Circle Right Down Down Square |
| 42 | Just route 3 | Left Right Up Up Down Down Square |  |  | yes |  | Left Right Triangle Up Down Down Square |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Left Right Right Circle Circle |  |  |
| 51 | Single | Down Down Right Square |  | Down Right Down Right Circle Square |
| 52 | Single | Left Down Down Triangle | Down Down Down Triangle | Left Down Triangle Down Triangle |
| 53 | Pair | Down Circle Left Up Circle | Down Circle Down Up Circle | Down Circle Up Square Down Left Circle |
| 54 | Pair | Right Down Left Cross Left Cross |  | Right Right Down Left Cross Left Cross |
| 55 | Pair | Up Up Left Left Cross |  | Up Up Left Left Square Square Cross |
| 56 | Pair | Up Up Up Square Square |  | Up Up Up Right Down Square Square |
| 57 | Pair | Up Triangle Down Up Triangle | Left Triangle Down Up Triangle | Left Triangle Down Up Up Triangle |
| 58 | Pair | Up Triangle Down Down Triangle |  | Square Up Up Triangle Down Down Triangle |
| 59 | Pair | Down Down Down Cross |  | Down Triangle Up Down Cross |
| 60 | Pair | Up Up Up Up Circle |  | Up Cross Up Up Left Circle |
| 61 | Pair | Up Circle Right Circle |  | Up Up Circle Right Circle |
| 62 | Pair | Right Down Right Triangle |  | Right Square Down Down Triangle |
| 63 | Pair | Up Up Circle Down Cross |  |  |
| 64 | Pair | Left Circle Right Square |  | Left Left Circle Right Square |
| 65 | Chain 1 (step 1) | Circle Down Right Right Circle | Circle Down Right Left Circle | Left Circle Down Square Right Left Circle |
| 66 | Chain 1 (step 2) | Cross Left Right Right Cross |  | Cross Left Right Down Right Right Cross |
| 67 | Chain 1 (step 3) | Square Left Right Down Down Square |  | Square Left Right Down Down Square Square |
| 68 | Chain 1 (step 4) | Triangle Triangle Down Down Left Up Triangle |  | Left Triangle Down Down Left Up Triangle |
| 69 | Chain 2 (step 1) | Down Up Up Up Circle |  | Down Up Square Square Up Up Circle |
| 70 | Chain 2 (step 2) | Down Down Down Left Cross |  | Triangle Down Down Left Down Left Cross |
| 71 | Chain 2 (step 3) | Left Right Left Right Square Square |  | Circle Left Right Left Right Square Square |
| 72 | Chain 2 (step 4) | Up Down Down Down Triangle Triangle | Up Down Up Down Triangle Triangle | Down Down Up Up Down Triangle Triangle |
| 73 | Chain 3 (step 1) | Down Up Left Circle |  | Down Down Up Left Circle Circle |
| 74 | Chain 3 (step 2) | Left Left Left Cross | Left Right Left Cross | Triangle Left Square Left Left Cross |
| 75 | Chain 3 (step 3) | Down Down Right Down Triangle | Down Down Down Down Triangle | Down Down Circle Right Down Triangle Triangle |
| 76 | Chain 3 (step 4) | Down Square Down Left Square |  | Down Square Down Down Up Left Square |
| 77 | Chain 4 (step 1) | Right Left Left Left Circle |  | Right Right Triangle Left Circle |
| 78 | Chain 4 (step 2) | Right Square Right Cross |  | Right Right Square Right Cross |
| 79 | Chain 4 (step 3) | Right Left Left Triangle | Right Left Right Triangle | Circle Right Left Right Right Triangle |
| 80 | Chain 4 (step 4) | Left Left Up Square |  | Left Square Left Left Up Square |

### Shorty (BAG1)

Source: varies Shorty. Tempo: 132 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Square Circle | 2 |  |  |  | Square Triangle Circle |
| 2 | Level 0 (chain start) | Circle Square | 3 | 7 |  |  | Circle Circle Square |
| 3 | Level 0 (chain start) | Cross Triangle Triangle | 4 |  |  |  | Cross Triangle Up Triangle |
| 4 | Level 0 (chain start) | Circle Circle Triangle |  |  | yes |  | Circle Down Triangle |
| 5 | Level 1 (chain start) | Triangle Cross Cross | 6 |  |  |  | Right Triangle Cross Cross |
| 6 | Level 1 (chain start) | Right Circle Square | 7 | 13 |  | Down Circle Square | Square Right Circle Square |
| 7 | Level 1 (chain start) | Square Square Circle | 8 |  |  |  | Square Square Up Square Circle |
| 8 | Level 1 (chain start) | Triangle Triangle Circle | 9 | 15 |  |  | Triangle Circle Triangle Circle |
| 9 | Level 1 (chain start) | Circle Circle Right Circle | 10 |  |  |  | Circle Circle Right Triangle Circle |
| 10 | Level 1 (chain start) | Cross Cross Down Cross |  |  | yes |  | Cross Square Cross Square Cross |
| 11 | Level 2 (chain start) | Cross Circle Cross | 12 |  |  |  | Cross Circle Right Cross |
| 12 | Level 2 (chain start) | Circle Square Right Circle | 13 | 19 |  | Circle Square Left Circle | Triangle Circle Square Right Circle |
| 13 | Level 2 (chain start) | Cross Cross Up Square | 14 |  |  |  | Cross Cross Up Down Square |
| 14 | Level 2 (chain start) | Triangle Triangle Up Cross | 15 | 21 |  | Triangle Triangle Down Cross |  |
| 15 | Level 2 (chain start) | Cross Circle Down Circle | 16 |  |  |  | Cross Square Circle Down Circle |
| 16 | Level 2 (chain start) | Circle Circle Right Right Cross |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Circle Left Circle Circle Cross | 18 |  |  |  | Right Circle Right Circle Cross |
| 18 | Level 3 (chain start) | Square Square Right Left Square | 19 | 25 |  | Square Square Left Left Square | Triangle Right Square Square Left Square |
| 19 | Level 3 (chain start) | Square Circle Cross Down Circle | 20 |  |  |  | Square Square Circle Cross Down Circle |
| 20 | Level 3 (chain start) | Circle Triangle Right Circle | 21 | 27 |  | Circle Triangle Up Circle | Right Circle Triangle Triangle Up Circle |
| 21 | Level 3 (chain start) | Square Square Left Circle | 22 |  |  |  | Right Circle Square Square Left Circle |
| 22 | Level 3 (chain start) | Circle Circle Left Left Square |  |  | yes |  | Square Circle Circle Square Left Square |
| 23 | Level 4 (chain start) | Triangle Up Triangle Up Triangle | 24 |  |  |  | Up Triangle Up Triangle Up Triangle |
| 24 | Level 4 (chain start) | Right Cross Cross Up Triangle | 25 | 31 |  | Up Cross Cross Up Triangle | Right Cross Cross Up Right Triangle |
| 25 | Level 4 (chain start) | Right Circle Circle Right Right Circle | 26 |  |  |  | Circle Circle Circle Up Right Right Circle |
| 26 | Level 4 (chain start) | Square Square Cross Left Left Square | 27 | 33 |  |  | Square Square Left Cross Left Left Square |
| 27 | Level 4 (chain start) | Triangle Square Up Left Triangle | 28 |  |  | Triangle Square Left Left Triangle | Up Circle Triangle Square Left Triangle |
| 28 | Level 4 (chain start) | Right Triangle Down Circle Right Triangle | 29 | 35 |  |  |  |
| 29 | Level 4 (chain start) | Circle Square Up Right Circle | 30 |  |  | Circle Square Left Right Circle | Circle Down Circle Square Right Right Circle |
| 30 | Level 4 (chain start) | Triangle Cross Up Up Down Cross |  |  | yes |  | Triangle Up Cross Up Up Down Cross |
| 31 | Just route 1 | Square Square Left Left Left Cross | 32 |  |  |  | Square Square Square Left Left Left Cross |
| 32 | Just route 1 | Triangle Circle Right Right Right Circle | 33 | 37 |  |  | Triangle Circle Circle Right Right Right Circle |
| 33 | Just route 1 | Triangle Square Down Down Cross | 34 |  |  |  | Down Square Triangle Square Down Down Cross |
| 34 | Just route 1 | Square Triangle Up Down Cross | 35 | 39 |  | Square Triangle Up Up Cross | Square Triangle Triangle Up Up Right Cross |
| 35 | Just route 1 | Circle Cross Up Up Square | 36 |  |  |  | Up Circle Cross Square Up Up Square |
| 36 | Just route 1 | Triangle Square Right Right Circle |  |  | yes |  | Cross Left Triangle Square Right Right Circle |
| 37 | Just route 2 | Square Cross Down Down Up Circle | 38 |  |  | Square Cross Down Down Right Circle | Square Cross Down Down Up Right Circle |
| 38 | Just route 2 | Triangle Circle Right Down Left Square | 39 | 41 |  |  | Triangle Circle Square Right Down Left Square |
| 39 | Just route 2 | Square Triangle Right Up Cross | 40 |  |  |  | Left Square Square Triangle Right Up Cross |
| 40 | Just route 2 | Triangle Cross Down Up Down Cross |  |  | yes |  | Square Triangle Cross Down Up Down Cross |
| 41 | Just route 3 | Cross Square Up Right Down Cross | 42 |  |  |  | Cross Square Circle Up Right Down Cross |
| 42 | Just route 3 | Square Triangle Right Down Left Up Circle |  |  | yes |  | Square Triangle Circle Down Left Up Circle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Circle Circle Down Cross |  | Circle Circle Down Triangle Cross |
| 51 | Single | Triangle Triangle Up Triangle |  |  |
| 52 | Single | Square Circle Circle |  | Square Down Circle Circle |
| 53 | Pair | Circle Circle Right Down Left Up Circle |  | Circle Circle Triangle Square Left Up Circle |
| 54 | Pair | Square Square Left Down Right Right Square | Square Square Left Down Right Up Square | Square Square Triangle Down Up Up Square |
| 55 | Pair | Circle Square Right Left Circle |  | Circle Square Triangle Right Left Circle |
| 56 | Pair | Triangle Cross Up Down Triangle |  | Triangle Cross Cross Down Triangle |
| 57 | Pair | Cross Triangle Down Cross | Cross Triangle Up Cross | Circle Left Cross Triangle Down Cross |
| 58 | Pair | Cross Circle Down Cross | Cross Circle Up Cross | Cross Circle Down Circle Up Cross |
| 59 | Pair | Square Square Right Circle |  | Square Right Square Right Circle |
| 60 | Pair | Circle Circle Left Square |  | Circle Up Circle Circle Left Square |
| 61 | Pair | Triangle Circle Cross |  | Down Down Triangle Circle Cross |
| 62 | Pair | Circle Triangle Square |  | Left Circle Circle Triangle Square |
| 63 | Pair | Square Square Circle |  | Square Down Up Square Circle |
| 64 | Pair | Triangle Triangle Cross |  | Square Triangle Up Triangle Cross |
| 65 | Chain 1 (step 1) | Triangle Circle Down Down Cross | Triangle Circle Right Down Cross | Triangle Circle Circle Down Down Cross |
| 66 | Chain 1 (step 2) | Cross Square Left Up Triangle |  | Square Cross Square Left Up Triangle |
| 67 | Chain 1 (step 3) | Triangle Circle Right Down Left Square |  |  |
| 68 | Chain 1 (step 4) | Square Triangle Up Right Down Left Square |  | Square Triangle Up Right Down Circle Square |
| 69 | Chain 2 (step 1) | Circle Circle Down Triangle |  | Circle Down Square Circle Down Triangle |
| 70 | Chain 2 (step 2) | Cross Cross Right Left Square | Cross Cross Down Left Square | Circle Cross Cross Right Left Square |
| 71 | Chain 2 (step 3) | Square Square Left Up Triangle |  | Square Square Cross Left Up Triangle |
| 72 | Chain 2 (step 4) | Triangle Triangle Up Right Down Cross |  |  |
| 73 | Chain 3 (step 1) | Circle Square Left Square |  | Up Triangle Circle Square Left Square |
| 74 | Chain 3 (step 2) | Square Cross Down Cross |  | Square Cross Down Down Cross |
| 75 | Chain 3 (step 3) | Cross Circle Left Circle |  | Cross Triangle Up Circle Left Circle |
| 76 | Chain 3 (step 4) | Circle Triangle Up Triangle |  | Up Left Circle Triangle Up Triangle |
| 77 | Chain 4 (step 1) | Circle Square |  | Circle Right Right Square |
| 78 | Chain 4 (step 2) | Square Square Down Cross |  | Cross Down Square Square Down Cross |
| 79 | Chain 4 (step 3) | Circle Square Left Triangle |  | Triangle Circle Square Left Up Triangle |
| 80 | Chain 4 (step 4) | Cross Cross Up Triangle |  | Square Cross Cross Up Up Triangle |

### Hiro (BAG1)

Source: varies Hiro. Tempo: 115 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Up Cross | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Right Right Square | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Down Right Triangle | 4 |  |  | Down Up Triangle | Circle Right Triangle |
| 4 | Level 0 (chain start) | Right Down Right Circle |  |  | yes | Right Left Right Circle | Square Left Down Circle |
| 5 | Level 1 (chain start) | Right Left Triangle | 6 |  |  |  | Right Circle Right Left Triangle |
| 6 | Level 1 (chain start) | Left Left Down Cross | 7 | 13 |  |  | Circle Left Down Cross |
| 7 | Level 1 (chain start) | Down Left Cross | 8 |  |  |  | Down Right Left Cross |
| 8 | Level 1 (chain start) | Down Down Down Circle | 9 | 15 |  | Down Up Down Circle | Square Down Down Circle |
| 9 | Level 1 (chain start) | Down Down Right Square | 10 |  |  |  | Circle Down Down Square |
| 10 | Level 1 (chain start) | Down Down Right Cross |  |  | yes | Down Down Down Cross | Circle Down Down Right Cross |
| 11 | Level 2 (chain start) | Up Left Left Square | 12 |  |  |  | Circle Left Left Square |
| 12 | Level 2 (chain start) | Down Up Left Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Up Right Down Circle | 14 |  |  |  | Square Up Right Down Circle |
| 14 | Level 2 (chain start) | Right Left Right Square | 15 | 21 |  |  | Circle Right Left Right Square |
| 15 | Level 2 (chain start) | Down Up Right Triangle | 16 |  |  |  | Circle Down Up Right Triangle |
| 16 | Level 2 (chain start) | Up Right Left Circle |  |  | yes |  | Square Up Right Left Circle |
| 17 | Level 3 (chain start) | Down Left Right Triangle | 18 |  |  |  | Circle Down Down Left Right Triangle |
| 18 | Level 3 (chain start) | Circle Down Up Down Square | 19 | 25 |  |  | Circle Circle Down Up Down Square |
| 19 | Level 3 (chain start) | Left Down Up Cross | 20 |  |  |  | Circle Left Down Up Down Cross |
| 20 | Level 3 (chain start) | Down Down Up Up Triangle | 21 | 27 |  |  | Circle Down Up Up Triangle |
| 21 | Level 3 (chain start) | Left Left Down Right Cross | 22 |  |  |  | Circle Left Down Right Cross |
| 22 | Level 3 (chain start) | Up Right Up Left Square |  |  | yes |  | Circle Up Right Up Left Square |
| 23 | Level 4 (chain start) | Up Up Down Down Triangle | 24 |  |  |  | Circle Up Up Down Down Triangle |
| 24 | Level 4 (chain start) | Right Left Up Down Cross | 25 | 31 |  |  | Square Circle Right Left Up Down Cross |
| 25 | Level 4 (chain start) | Up Up Down Left Cross | 26 |  |  | Up Down Down Left Cross | Circle Up Up Up Down Left Cross |
| 26 | Level 4 (chain start) | Left Up Left Up Square | 27 | 33 |  |  | Circle Circle Left Up Left Up Square |
| 27 | Level 4 (chain start) | Down Left Right Left Cross | 28 |  |  |  | Circle Down Left Right Left Left Cross |
| 28 | Level 4 (chain start) | Up Right Right Right Up Triangle | 29 | 35 |  |  | Circle Right Right Right Up Triangle |
| 29 | Level 4 (chain start) | Down Left Down Left Down Circle | 30 |  |  |  | Square Left Down Left Down Circle |
| 30 | Level 4 (chain start) | Left Left Left Left Up Square |  |  | yes |  | Circle Circle Left Left Up Square |
| 31 | Just route 1 | Down Left Right Up Square | 32 |  |  | Down Left Right Right Square | Circle Circle Down Left Right Up Square |
| 32 | Just route 1 | Left Down Left Up Left Square | 33 | 37 |  |  | Circle Down Left Up Left Square |
| 33 | Just route 1 | Down Down Up Up Left Circle | 34 |  |  |  | Square Down Down Up Up Left Circle |
| 34 | Just route 1 | Down Right Left Right Up Triangle | 35 | 39 |  |  | Circle Square Right Left Right Up Triangle |
| 35 | Just route 1 | Down Left Down Left Up Triangle | 36 |  |  |  | Circle Down Left Down Left Up Triangle |
| 36 | Just route 1 | Right Right Left Right Right Circle |  |  | yes |  | Square Square Right Left Right Right Circle |
| 37 | Just route 2 | Up Up Right Up Down Triangle | 38 |  |  |  | Circle Up Up Right Up Down Triangle |
| 38 | Just route 2 | Left Down Left Down Right Circle | 39 | 41 |  |  | Square Square Down Left Down Right Circle |
| 39 | Just route 2 | Down Up Right Square Up Square | 40 |  |  | Up Up Right Square Up Square | Up Right Up Down Square Up Square |
| 40 | Just route 2 | Down Circle Up Circle Down Circle |  |  | yes |  | Down Circle Up Down Circle Down Circle |
| 41 | Just route 3 | Down Up Left Right Down Triangle | 42 |  |  | Down Up Left Right Up Triangle | Circle Down Up Left Right Down Triangle |
| 42 | Just route 3 | Up Right Up Right Left Right Triangle |  |  | yes | Up Up Up Right Left Right Triangle | Circle Square Left Right Left Right Triangle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Down Left Right Up Cross |  | Circle Left Right Up Cross |
| 51 | Single | Down Left Up Left Triangle | Up Left Up Left Triangle | Circle Up Up Left Triangle |
| 52 | Single | Up Up Right Right Circle |  | Square Up Right Right Circle |
| 53 | Pair | Right Right Up Down Triangle |  | Circle Right Right Up Down Triangle |
| 54 | Pair | Up Left Up Right Right Cross | Up Left Up Right Up Cross | Circle Square Up Up Up Cross |
| 55 | Pair | Right Right Left Left Cross |  |  |
| 56 | Pair | Down Down Right Up Up Square | Down Down Right Up Down Square | Circle Down Right Right Down Square |
| 57 | Pair | Down Down Right Right Circle |  | Square Down Down Right Right Circle |
| 58 | Pair | Down Up Left Left Right Circle |  | Square Up Left Left Right Circle |
| 59 | Pair | Down Down Up Cross |  | Square Circle Down Down Up Cross |
| 60 | Pair | Left Down Left Up Square | Down Down Left Up Square | Circle Circle Down Up Square |
| 61 | Pair | Up Up Right Circle |  | Up Up Up Right Circle |
| 62 | Pair | Down Left Left Triangle | Right Left Left Triangle | Circle Square Right Left Triangle |
| 63 | Pair | Left Left Right Triangle |  | Left Left Right Up Triangle |
| 64 | Pair | Up Down Down Circle |  | Square Square Down Down Circle |
| 65 | Chain 1 (step 1) | Down Up Right Up Circle |  | Square Down Up Right Up Circle |
| 66 | Chain 1 (step 2) | Down Down Left Left Square |  | Circle Circle Down Left Left Square |
| 67 | Chain 1 (step 3) | Up Up Down Up Up Circle |  | Square Up Down Up Up Circle |
| 68 | Chain 1 (step 4) | Left Up Down Right Left Triangle |  | Circle Up Down Right Left Triangle |
| 69 | Chain 2 (step 1) | Down Up Up Cross |  | Circle Down Up Up Cross |
| 70 | Chain 2 (step 2) | Down Up Right Circle |  | Square Down Up Up Right Circle |
| 71 | Chain 2 (step 3) | Down Down Up Left Triangle |  | Circle Down Up Left Triangle |
| 72 | Chain 2 (step 4) | Down Right Left Up Down Circle | Right Right Left Up Down Circle | Square Square Left Up Down Circle |
| 73 | Chain 3 (step 1) | Down Down Left Square |  | Circle Down Down Left Square |
| 74 | Chain 3 (step 2) | Down Right Up Cross |  | Circle Down Right Up Down Cross |
| 75 | Chain 3 (step 3) | Left Right Up Down Circle |  | Square Left Right Up Down Circle |
| 76 | Chain 3 (step 4) | Left Left Up Down Cross |  | Circle Left Left Up Down Cross |
| 77 | Chain 4 (step 1) | Up Left Triangle |  | Circle Up Left Left Triangle |
| 78 | Chain 4 (step 2) | Up Down Right Circle |  | Square Up Down Right Circle |
| 79 | Chain 4 (step 3) | Down Down Up Circle |  | Square Square Down Down Up Circle |
| 80 | Chain 4 (step 4) | Left Left Right Square |  | Left Circle Left Left Right Square |

### Kitty-N (BAG1)

Source: varies Kitty-N. Tempo: 132 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Triangle | 2 |  |  |  | Up Down Triangle |
| 2 | Level 0 (chain start) | Square Triangle | 3 | 7 |  |  | Right Triangle |
| 3 | Level 0 (chain start) | Square Right Square | 4 |  |  | Square Down Square | Cross Circle Square |
| 4 | Level 0 (chain start) | Triangle Down Up Triangle |  |  | yes |  | Triangle Circle Up Triangle |
| 5 | Level 1 (chain start) | Circle Circle | 6 |  |  | Square Circle | Circle Left Left Circle |
| 6 | Level 1 (chain start) | Circle Up Square | 7 | 13 |  |  | Triangle Circle Up Square |
| 7 | Level 1 (chain start) | Triangle Right Triangle | 8 |  |  |  | Triangle Right Right Triangle |
| 8 | Level 1 (chain start) | Square Up Up Square | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Triangle Right Left Triangle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Square Down Right Square |  |  | yes |  | Square Triangle Right Square |
| 11 | Level 2 (chain start) | Down Circle Down Triangle | 12 |  |  |  | Down Triangle Circle Down Triangle |
| 12 | Level 2 (chain start) | Triangle Left Left Circle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Square Down Down Circle | 14 |  |  |  | Square Down Left Down Circle |
| 14 | Level 2 (chain start) | Circle Up Right Square | 15 | 21 |  | Circle Right Right Square |  |
| 15 | Level 2 (chain start) | Triangle Down Up Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Square Right Left Triangle |  |  | yes |  | Square Circle Left Triangle |
| 17 | Level 3 (chain start) | Triangle Right Left Right Square | 18 |  |  | Cross Right Left Right Square | Square Right Cross Right Square |
| 18 | Level 3 (chain start) | Triangle Up Down Cross | 19 | 25 |  |  | Triangle Up Up Down Cross |
| 19 | Level 3 (chain start) | Circle Circle Left Up Triangle | 20 |  |  | Circle Circle Left Right Triangle | Left Circle Circle Left Up Triangle |
| 20 | Level 3 (chain start) | Triangle Up Down Circle | 21 | 27 |  |  | Triangle Up Down Up Circle |
| 21 | Level 3 (chain start) | Square Left Left Right Square | 22 |  |  |  | Square Triangle Left Right Square |
| 22 | Level 3 (chain start) | Circle Down Down Down Circle |  |  | yes | Circle Up Down Down Circle | Up Circle Down Down Down Circle |
| 23 | Level 4 (chain start) | Cross Down Down Up Cross | 24 |  |  | Circle Down Down Up Cross | Down Right Cross Down Up Cross |
| 24 | Level 4 (chain start) | Left Triangle Left Right Square | 25 | 31 |  |  | Left Up Triangle Left Right Square |
| 25 | Level 4 (chain start) | Right Square Up Down Cross | 26 |  |  | Right Square Right Down Cross | Right Square Up Right Down Cross |
| 26 | Level 4 (chain start) | Triangle Left Left Down Down Cross | 27 | 33 |  |  | Circle Triangle Left Down Down Cross |
| 27 | Level 4 (chain start) | Circle Down Up Down Circle | 28 |  |  |  | Triangle Circle Down Up Up Down Circle |
| 28 | Level 4 (chain start) | Triangle Right Left Right Triangle | 29 | 35 |  |  | Right Triangle Right Left Right Triangle |
| 29 | Level 4 (chain start) | Circle Up Down Up Up Triangle | 30 |  |  |  |  |
| 30 | Level 4 (chain start) | Triangle Left Left Right Right Circle |  |  | yes |  |  |
| 31 | Just route 1 | Circle Up Up Left Triangle | 32 |  |  |  | Square Circle Up Down Left Triangle |
| 32 | Just route 1 | Square Right Up Right Cross | 33 | 37 |  |  | Square Right Up Down Right Cross |
| 33 | Just route 1 | Cross Right Left Up Square | 34 |  |  |  | Right Cross Right Left Up Square |
| 34 | Just route 1 | Triangle Down Up Down Up Square | 35 | 39 |  | Triangle Down Up Down Right Square | Triangle Down Right Up Down Right Square |
| 35 | Just route 1 | Circle Up Up Down Up Triangle | 36 |  |  | Circle Down Up Down Up Triangle |  |
| 36 | Just route 1 | Triangle Left Down Down Left Circle |  |  | yes |  | Triangle Triangle Down Down Left Circle |
| 37 | Just route 2 | Cross Down Right Left Down Triangle | 38 |  |  |  | Square Cross Down Left Down Right Triangle |
| 38 | Just route 2 | Circle Up Right Left Up Cross | 39 | 41 |  |  | Circle Up Right Right Left Up Cross |
| 39 | Just route 2 | Cross Up Right Up Right Triangle | 40 |  |  |  | Cross Cross Up Right Up Right Triangle |
| 40 | Just route 2 | Square Left Up Down Left Cross |  |  | yes |  |  |
| 41 | Just route 3 | Square Left Down Right Up Circle | 42 |  |  |  |  |
| 42 | Just route 3 | Triangle Up Right Right Down Square |  |  | yes | Triangle Up Left Right Down Square |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Square Up Down Triangle |  | Square Cross Down Triangle |
| 51 | Single | Triangle Right Down Circle | Triangle Down Down Circle |  |
| 52 | Single | Circle Cross Right Square |  |  |
| 53 | Pair | Cross Right Down Up Down Square | Cross Right Down Right Down Square |  |
| 54 | Pair | Square Up Right Down Right Triangle |  | Square Circle Right Down Right Triangle |
| 55 | Pair | Square Left Right Left Circle | Square Left Up Left Circle |  |
| 56 | Pair | Triangle Down Left Down Cross |  |  |
| 57 | Pair | Cross Up Up Down Triangle |  |  |
| 58 | Pair | Square Right Right Left Cross |  |  |
| 59 | Pair | Triangle Right Left Square |  | Cross Triangle Right Left Square |
| 60 | Pair | Square Down Up Cross |  | Square Down Up Up Cross |
| 61 | Pair | Cross Up Up Circle |  | Cross Up Up Left Circle |
| 62 | Pair | Circle Down Down Square |  | Down Circle Down Down Square |
| 63 | Pair | Circle Right Triangle |  | Right Left Circle Right Triangle |
| 64 | Pair | Triangle Left Cross |  | Left Triangle Right Left Cross |
| 65 | Chain 1 (step 1) | Triangle Right Down Right Circle |  | Triangle Right Down Down Right Circle |
| 66 | Chain 1 (step 2) | Square Up Left Down Cross |  |  |
| 67 | Chain 1 (step 3) | Circle Left Down Up Right Triangle |  | Circle Triangle Down Up Right Triangle |
| 68 | Chain 1 (step 4) | Cross Down Right Left Up Square |  |  |
| 69 | Chain 2 (step 1) | Square Down Right Cross |  | Square Down Left Right Cross |
| 70 | Chain 2 (step 2) | Circle Up Left Cross |  | Up Circle Up Left Cross |
| 71 | Chain 2 (step 3) | Circle Down Right Down Triangle |  | Cross Circle Down Right Down Triangle |
| 72 | Chain 2 (step 4) | Square Left Up Left Up Triangle |  |  |
| 73 | Chain 3 (step 1) | Circle Right Down Cross | Circle Down Down Cross | Square Circle Right Down Cross |
| 74 | Chain 3 (step 2) | Cross Up Down Square |  | Up Cross Up Down Square |
| 75 | Chain 3 (step 3) | Square Left Right Triangle |  | Square Left Right Right Triangle |
| 76 | Chain 3 (step 4) | Triangle Right Right Up Circle |  |  |
| 77 | Chain 4 (step 1) | Cross Down Triangle |  | Cross Down Down Up Triangle |
| 78 | Chain 4 (step 2) | Triangle Up Up Circle |  | Up Triangle Up Up Circle |
| 79 | Chain 4 (step 3) | Circle Right Right Cross |  | Circle Right Right Up Cross |
| 80 | Chain 4 (step 4) | Cross Down Up Square |  | Cross Down Up Right Square |

### Capoeira (BAG1)

Source: varies Capoeira. Tempo: 110 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Cross Circle | 2 |  |  |  | Circle Circle |
| 2 | Level 0 (chain start) | Circle Circle | 3 | 7 |  |  | Circle Square Circle |
| 3 | Level 0 (chain start) | Cross Circle Circle | 4 |  |  |  | Up Circle Circle |
| 4 | Level 0 (chain start) | Circle Circle Square |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Square Cross Circle | 6 |  |  |  | Right Square Cross Circle |
| 6 | Level 1 (chain start) | Circle Circle Circle Cross | 7 | 13 |  |  |  |
| 7 | Level 1 (chain start) | Triangle Triangle Circle | 8 |  |  |  | Triangle Right Triangle Circle |
| 8 | Level 1 (chain start) | Cross Square Triangle | 9 | 15 |  | Square Square Triangle | Square Triangle Square Triangle |
| 9 | Level 1 (chain start) | Triangle Circle Square Square | 10 |  |  |  | Triangle Down Square Square |
| 10 | Level 1 (chain start) | Circle Triangle Cross |  |  | yes |  | Circle Down Triangle Cross |
| 11 | Level 2 (chain start) | Triangle Circle Circle Triangle | 12 |  |  |  | Right Triangle Circle Circle Triangle |
| 12 | Level 2 (chain start) | Triangle Circle Cross Triangle | 13 | 19 |  |  |  |
| 13 | Level 2 (chain start) | Triangle Triangle Triangle Circle | 14 |  |  | Circle Triangle Triangle Circle | Up Circle Triangle Circle |
| 14 | Level 2 (chain start) | Triangle Cross Triangle Square | 15 | 21 |  | Triangle Cross Cross Square | Up Triangle Cross Square |
| 15 | Level 2 (chain start) | Cross Square Cross Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Circle Triangle Circle Square |  |  | yes |  | Triangle Circle Right Square |
| 17 | Level 3 (chain start) | Cross Triangle Triangle Square Square | 18 |  |  |  | Cross Triangle Down Square Square |
| 18 | Level 3 (chain start) | Triangle Square Square Cross Cross | 19 | 25 |  |  | Square Left Square Cross Cross |
| 19 | Level 3 (chain start) | Triangle Circle Triangle Cross Circle | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Circle Cross Triangle Cross | 21 | 27 |  | Circle Cross Circle Cross | Circle Triangle Right Cross Circle Cross |
| 21 | Level 3 (chain start) | Circle Triangle Cross Cross | 22 |  |  |  | Circle Triangle Down Cross Cross |
| 22 | Level 3 (chain start) | Cross Circle Circle Cross Cross |  |  | yes |  | Right Circle Circle Cross Cross |
| 23 | Level 4 (chain start) | Triangle Triangle Cross Cross Square | 24 |  |  |  |  |
| 24 | Level 4 (chain start) | Circle Cross Circle Cross Triangle | 25 | 31 |  |  | Circle Cross Circle Cross Left Triangle |
| 25 | Level 4 (chain start) | Square Square Cross Square Square Cross | 26 |  |  | Triangle Square Cross Square Square Cross | Triangle Square Cross Cross Up Cross |
| 26 | Level 4 (chain start) | Triangle Circle Square Circle Circle | 27 | 33 |  | Triangle Circle Triangle Circle Circle | Right Triangle Circle Triangle Circle Circle |
| 27 | Level 4 (chain start) | Circle Triangle Circle Square Triangle Triangle | 28 |  |  | Circle Triangle Circle Triangle Triangle Triangle | Circle Triangle Circle Triangle Up Triangle |
| 28 | Level 4 (chain start) | Square Circle Circle Triangle Triangle Circle | 29 | 35 |  |  | Square Circle Circle Triangle Left Circle |
| 29 | Level 4 (chain start) | Cross Cross Circle Cross Square Circle | 30 |  |  | Cross Cross Circle Cross Cross Circle | Cross Cross Circle Right Cross Circle |
| 30 | Level 4 (chain start) | Circle Square Square Square Cross |  |  | yes |  | Up Circle Square Square Square Cross |
| 31 | Just route 1 | Cross Cross Triangle Triangle Triangle Square | 32 |  |  |  | Right Cross Cross Triangle Triangle Square |
| 32 | Just route 1 | Cross Cross Circle Circle Square | 33 | 37 |  |  | Down Cross Cross Circle Circle Square |
| 33 | Just route 1 | Square Cross Circle Cross Cross | 34 |  |  | Triangle Cross Circle Cross Cross | Up Triangle Cross Circle Cross Cross |
| 34 | Just route 1 | Triangle Square Triangle Triangle Triangle Square | 35 | 39 |  |  | Triangle Square Triangle Down Triangle Square |
| 35 | Just route 1 | Cross Circle Cross Circle Circle | 36 |  |  |  | Circle Up Cross Circle Cross Circle Circle |
| 36 | Just route 1 | Square Cross Triangle Cross Triangle Cross |  |  | yes |  | Cross Triangle Cross Down Triangle Cross |
| 37 | Just route 2 | Triangle Cross Triangle Triangle Cross Cross | 38 |  |  |  | Cross Triangle Triangle Up Cross Cross |
| 38 | Just route 2 | Triangle Circle Cross Square Triangle | 39 | 41 |  |  | Square Down Triangle Circle Cross Square Triangle |
| 39 | Just route 2 | Triangle Triangle Square Square Square Triangle | 40 |  |  |  | Triangle Square Right Square Square Triangle |
| 40 | Just route 2 | Cross Circle Cross Triangle Square |  |  | yes |  | Cross Circle Cross Up Triangle Square |
| 41 | Just route 3 | Cross Triangle Triangle Square Circle Cross | 42 |  |  |  | Cross Down Triangle Triangle Left Square Cross |
| 42 | Just route 3 | Circle Cross Triangle Square Circle Triangle |  |  | yes |  | Up Circle Cross Triangle Square Triangle |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Cross Cross Triangle Circle |  | Right Cross Triangle Circle |
| 51 | Single | Circle Circle Circle Square |  |  |
| 52 | Single | Cross Cross Circle |  | Down Cross Circle |
| 53 | Pair | Cross Triangle Triangle Cross |  | Cross Up Cross Triangle Triangle Cross |
| 54 | Pair | Triangle Cross Circle Cross | Square Cross Circle Cross | Square Square Up Cross Circle Cross |
| 55 | Pair | Cross Triangle Triangle Cross Cross |  | Right Cross Triangle Triangle Cross Cross |
| 56 | Pair | Square Cross Square Circle Circle | Square Circle Square Circle Circle | Square Down Square Circle Circle |
| 57 | Pair | Cross Square Square Circle |  | Cross Right Square Square Circle |
| 58 | Pair | Circle Cross Square Square | Circle Triangle Square Square | Circle Triangle Triangle Square Square |
| 59 | Pair | Circle Cross Cross Circle |  | Circle Cross Up Cross Circle |
| 60 | Pair | Cross Square Circle Square | Cross Circle Circle Square | Down Cross Circle Circle Square |
| 61 | Pair | Triangle Triangle Cross Triangle | Triangle Triangle Circle Triangle |  |
| 62 | Pair | Circle Circle Triangle Circle Circle |  | Left Circle Triangle Circle Circle |
| 63 | Pair | Square Square Circle Circle |  | Circle Right Circle Circle |
| 64 | Pair | Triangle Triangle Circle Cross |  | Right Triangle Circle Cross |
| 65 | Chain 1 (step 1) | Circle Circle Circle Cross Triangle |  | Circle Down Circle Cross Triangle |
| 66 | Chain 1 (step 2) | Circle Cross Triangle Triangle |  | Right Circle Cross Triangle Triangle |
| 67 | Chain 1 (step 3) | Circle Cross Cross Triangle Triangle |  | Circle Cross Cross Up Triangle Triangle |
| 68 | Chain 1 (step 4) | Circle Cross Triangle Square Triangle |  |  |
| 69 | Chain 2 (step 1) | Cross Triangle Cross Cross Triangle |  | Down Cross Triangle Cross Cross Triangle |
| 70 | Chain 2 (step 2) | Triangle Circle Triangle Circle |  | Triangle Circle Right Triangle Circle |
| 71 | Chain 2 (step 3) | Square Circle Square Circle |  | Square Circle Square Cross Up Circle |
| 72 | Chain 2 (step 4) | Triangle Cross Triangle Cross Triangle |  | Triangle Cross Down Triangle Cross Triangle |
| 73 | Chain 3 (step 1) | Cross Circle Cross Cross |  | Cross Up Circle Cross Cross |
| 74 | Chain 3 (step 2) | Cross Cross Cross Triangle |  | Left Cross Cross Cross Triangle |
| 75 | Chain 3 (step 3) | Cross Triangle Triangle Circle | Cross Triangle Square Circle | Up Cross Triangle Square Circle |
| 76 | Chain 3 (step 4) | Triangle Triangle Square Cross Circle |  |  |
| 77 | Chain 4 (step 1) | Triangle Triangle Cross Circle |  |  |
| 78 | Chain 4 (step 2) | Circle Circle Triangle Cross |  | Circle Down Circle Circle Cross |
| 79 | Chain 4 (step 3) | Cross Cross Circle Circle Circle |  | Cross Cross Circle Up Circle |
| 80 | Chain 4 (step 4) | Cross Square Triangle Triangle |  | Right Cross Square Triangle Triangle |

### Robo-Z (BAG1)

Source: varies Robo-Z Gold. Tempo: 140 BPM. Commands different from the original: 15 of 73.

#### Shared commands

| ID | Row | Command | Next | Just goes to | Finisher | Original | 2026-11-19 |
|---|---|---|---|---|---|---|---|
| 1 | Level 0 (chain start) | Circle Circle Circle | 2 |  |  |  |  |
| 2 | Level 0 (chain start) | Cross Cross Cross | 3 | 7 |  |  |  |
| 3 | Level 0 (chain start) | Square Cross Square | 4 |  |  | Square Square Square |  |
| 4 | Level 0 (chain start) | Triangle Triangle Triangle |  |  | yes |  |  |
| 5 | Level 1 (chain start) | Right Circle Circle Circle | 6 |  |  |  |  |
| 6 | Level 1 (chain start) | Down Cross Cross Down Cross | 7 | 13 |  |  |  |
| 7 | Level 1 (chain start) | Left Square Square Left Square | 8 |  |  |  |  |
| 8 | Level 1 (chain start) | Up Triangle Triangle Up Triangle | 9 | 15 |  |  |  |
| 9 | Level 1 (chain start) | Right Circle Circle Right Circle | 10 |  |  |  |  |
| 10 | Level 1 (chain start) | Up Triangle Triangle Down Cross |  |  | yes |  |  |
| 11 | Level 2 (chain start) | Right Circle Circle Down Cross | 12 |  |  |  |  |
| 12 | Level 2 (chain start) | Right Cross Cross Left Square | 13 | 19 |  | Down Cross Cross Left Square |  |
| 13 | Level 2 (chain start) | Left Square Square Up Triangle | 14 |  |  |  |  |
| 14 | Level 2 (chain start) | Up Triangle Triangle Right Circle | 15 | 21 |  |  |  |
| 15 | Level 2 (chain start) | Right Circle Circle Left Square | 16 |  |  |  |  |
| 16 | Level 2 (chain start) | Down Cross Cross Up Triangle |  |  | yes |  |  |
| 17 | Level 3 (chain start) | Right Right Circle Circle Down Cross | 18 |  |  |  |  |
| 18 | Level 3 (chain start) | Right Down Cross Cross Up Triangle | 19 | 25 |  | Down Down Cross Cross Up Triangle |  |
| 19 | Level 3 (chain start) | Left Left Square Square Up Triangle | 20 |  |  |  |  |
| 20 | Level 3 (chain start) | Up Up Triangle Triangle Right Circle | 21 | 27 |  |  |  |
| 21 | Level 3 (chain start) | Right Right Circle Circle Right Circle | 22 |  |  |  |  |
| 22 | Level 3 (chain start) | Down Down Cross Cross Down Cross |  |  | yes |  |  |
| 23 | Level 4 (chain start) | Right Right Circle Circle Down Down Cross | 24 |  |  |  |  |
| 24 | Level 4 (chain start) | Down Down Cross Cross Up Up Triangle | 25 | 31 |  |  |  |
| 25 | Level 4 (chain start) | Up Up Triangle Triangle Left Left Square | 26 |  |  |  |  |
| 26 | Level 4 (chain start) | Left Left Square Square Right Right Circle | 27 | 33 |  |  |  |
| 27 | Level 4 (chain start) | Up Right Circle Circle Up Up Triangle | 28 |  |  | Right Right Circle Circle Up Up Triangle |  |
| 28 | Level 4 (chain start) | Up Up Triangle Triangle Left Down Cross | 29 | 35 |  | Up Up Triangle Triangle Down Down Cross |  |
| 29 | Level 4 (chain start) | Down Down Cross Cross Right Right Circle | 30 |  |  |  |  |
| 30 | Level 4 (chain start) | Right Right Circle Circle Left Left Square |  |  | yes |  |  |
| 31 | Just route 1 | Left Right Square Circle Left Up Circle | 32 |  |  | Left Right Square Circle Left Right Circle |  |
| 32 | Just route 1 | Up Down Triangle Cross Up Down Cross | 33 | 37 |  |  |  |
| 33 | Just route 1 | Right Up Circle Triangle Up Down Cross | 34 |  |  |  |  |
| 34 | Just route 1 | Down Left Cross Square Left Down Cross | 35 | 39 |  |  |  |
| 35 | Just route 1 | Down Right Cross Circle Right Up Triangle | 36 |  |  |  |  |
| 36 | Just route 1 | Up Left Triangle Square Left Right Circle |  |  | yes |  |  |
| 37 | Just route 2 | Down Right Circle Triangle Up Left Square | 38 |  |  |  |  |
| 38 | Just route 2 | Left Down Cross Circle Right Up Triangle | 39 | 41 |  |  |  |
| 39 | Just route 2 | Up Left Square Cross Down Right Circle | 40 |  |  |  |  |
| 40 | Just route 2 | Right Up Triangle Square Left Down Cross |  |  | yes |  |  |
| 41 | Just route 3 | Up Right Square Cross Down Left Circle | 42 |  |  |  |  |
| 42 | Just route 3 | Left Up Circle Triangle Up Up Triangle |  |  | yes |  |  |

#### Solo commands

| ID | Group | Command | Original | 2026-11-19 |
|---|---|---|---|---|
| 50 | Single | Cross Down Down Square Square |  |  |
| 51 | Single | Cross Up Down Cross Cross | Cross Down Down Cross Cross |  |
| 52 | Single | Right Right Circle |  |  |
| 53 | Pair | Triangle Cross Up Down Cross Square Triangle |  |  |
| 54 | Pair | Triangle Circle Up Right Circle Cross Square |  |  |
| 55 | Pair | Square Circle Left Down Square Circle Circle | Square Circle Left Right Square Circle Circle |  |
| 56 | Pair | Triangle Cross Up Down Triangle Cross Cross |  |  |
| 57 | Pair | Triangle Triangle Up Up Square Square Square |  |  |
| 58 | Pair | Square Square Left Right Circle Circle Circle | Square Square Left Left Circle Circle Circle |  |
| 59 | Pair | Square Square Left Left Triangle Triangle |  |  |
| 60 | Pair | Triangle Triangle Up Up Circle Circle |  |  |
| 61 | Pair | Square Left Left Triangle Triangle |  |  |
| 62 | Pair | Triangle Up Right Circle Circle | Triangle Up Up Circle Circle |  |
| 63 | Pair | Left Left Square |  |  |
| 64 | Pair | Up Up Square |  |  |
| 65 | Chain 1 (step 1) | Cross Circle Right Up Triangle Square Square |  |  |
| 66 | Chain 1 (step 2) | Square Cross Down Right Circle Triangle Triangle |  |  |
| 67 | Chain 1 (step 3) | Triangle Circle Down Down Cross Square Circle | Triangle Circle Left Down Cross Square Circle |  |
| 68 | Chain 1 (step 4) | Square Triangle Right Up Triangle Triangle Triangle |  |  |
| 69 | Chain 2 (step 1) | Circle Triangle Up Up Triangle Cross Cross | Circle Triangle Right Up Triangle Cross Cross |  |
| 70 | Chain 2 (step 2) | Cross Square Down Left Square Cross Cross |  |  |
| 71 | Chain 2 (step 3) | Cross Circle Down Right Circle Triangle Triangle |  |  |
| 72 | Chain 2 (step 4) | Triangle Square Up Left Square Circle Circle |  |  |
| 73 | Chain 3 (step 1) | Circle Circle Right Right Triangle Triangle Triangle |  |  |
| 74 | Chain 3 (step 2) | Triangle Triangle Up Down Cross Cross Cross | Triangle Triangle Up Up Cross Cross Cross |  |
| 75 | Chain 3 (step 3) | Cross Cross Down Down Circle Circle Circle |  |  |
| 76 | Chain 3 (step 4) | Circle Circle Right Right Square Square Square |  |  |
| 77 | Chain 4 (step 1) | Up Right Triangle | Up Up Triangle |  |
| 78 | Chain 4 (step 2) | Triangle Down Right Circle | Triangle Up Right Circle | Triangle Up Up Circle |
| 79 | Chain 4 (step 3) | Circle Right Left Square Square |  |  |
| 80 | Chain 4 (step 4) | Square Left Down Cross Cross |  |  |
