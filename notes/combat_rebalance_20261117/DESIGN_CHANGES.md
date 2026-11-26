# BAG2CE combat rebalance: game design changes from vanilla Bust a Groove 2

Branch `experiment/combat-rebalance-phase1-20261118`, as of 2026-11-22 (test disc
`BAG2_build/tests/combat-rebalance-n`).
- Values come from `tools/combat/combat_tuning.json`; rules and code are in `decomp/game_flow/BATTLE.md` section 11.
- Everything here is the REVISED rule set, the default on this branch.
- **DEBUG > COMBAT RULES = CLASSIC** restores the vanilla battle exactly, except for the Mix command lists (section 10).

## At a glance

| Area | Vanilla BAG2 | BAG2CE (REVISED) |
|---|---|---|
| Attack resource | 2 stocked attacks | A meter of 2 circles, earned by dancing; start with 1 |
| Attacks | One Jammer, the same for everyone | Light (1 circle) or heavy (2 circles); each character has its own strength and effect |
| Hit | Lose 1,000+ points, busy 3 bars, lose your next solo | Points, knockdown and effect from the attacker's profile; any landed hit (light or heavy) steals the next solo |
| Defence | Just Jammer reflects, Just Dodge dodges, Good Dodge still loses 200+ | Block, Dodge, Counter and Reflect, each with a clear reward or cost |
| Command level | Follows your score | Follows groove points from your own dancing; never falls |
| Lamp lottery | Shared counters, random start, mostly luck | Owned lamps and a weighted draw: your share of the lamps is your chance |
| Mix commands | Retail lists | Recalibrated lists per character; Normal and Easy unchanged |

## 1. The attack meter

- **Meter:** each side has a meter of two circles (200 points) and starts the match with one circle. It replaces
  the vanilla stock of two attacks.
- **Earning:** completed commands fill it.
  - Good 12, Just 18, doubled for two-bar moves.
  - +4 / +6 / +8 at the streak words COOL / CHILLIN' / FREEZE (streaks of 6, 7, 8).
  - Scaled by the character's meter rate (0.90x to 1.25x, section 6).
  - Up to 1.40x while trailing: the comeback factor, full at a deficit of 10,000 x N / 256 (N = scoring beats).
  - Halved in solos.
- **Display:** the stock circles fill with a liquid. Earned meter flies to them as orbs, and the earning dancer
  glows blue, except for a bar after it defends (section 3). Two full circles play a soft rising chime.
- **Practice:** earns and spends nothing.

## 2. Attacking

- **Light attack:** R1 in a shared section, costs one circle.
- **Heavy attack:** enter every arrow of the offered command, then press R1 instead of its final button. It costs
  two circles and needs a command of 3 or more buttons; with only one circle it becomes a light. It plays the
  finisher flash.
- **Just launch:** a launch timed Just refunds 15 meter.
- **Not allowed:** no attacks or defences in solos, and no attack at a knocked-down opponent. The JAMMER hint hides
  then.
- **Heavy ready:** when both circles are full, the JAMMER R1 hint glows bright blue. It breathes on a 1.6 s cycle,
  with a halo that swells and a shine sweeping across the letters.

## 3. Defending (against an attack arriving this bar)

The user's defence table (2026-11-23). "Just attack" = the attack was launched with Just timing; a Just attack that
gets through is the attacker's ordinary full hit (no extra damage).

| Defence | Normal attack | Just attack |
|---|---|---|
| R2 Good: **Guard** | No hit; a small score transfer (light 100, heavy 300 points; a heavy also costs the guard 15 meter); the attacker gets 25 meter back | **Pierced**: a full hit |
| R2 Just: **Dodge** | Nothing lost; +10 meter (up to 1.5x while leading) | Same |
| R1 Good: **Counter / Absorb** | No hit; the defender trades score for meter (light: -250 points, +20 meter; heavy: -400, +30); the attacker loses 150 | **Pierced**: a full hit, no absorb cost or meter |
| R1 Just: **Reflect** | Sent back with its strength and timing (+100 points per reflect) | Same |
| Anything else | Hit | Hit |
| Knocked down | The attack whiffs | The attack whiffs |
| During a combo finisher (a two-bar move's second bar) | Counts as a Good Guard: small transfer, the finisher goes on | Pierced: a full hit |

- **Values are unsettled** (guard transfer, absorb costs and rewards, refunds): tuned from measurement.
- **Score shake:** every score loss shakes the score display: fully for a hit, slightly for a guard transfer, a
  Counter's cost or a trap penalty.
- **Looks:**
  - **Guard:** the blocking animation, and the dancer is never lit blue. For a bar after any defence (Guard, Dodge,
    Counter, Reflect), the defender gets no blue meter glow.
  - **Counter:** the blocking animation with Rebel's Guard's swirl on the floor round the dancer's feet: thin cyan
    arcs spiralling round the feet and turning about once a second, for one bar.
  - **Reflect:** the vanilla reflect animation and ring effect.
- **Vanilla comparison:** a Just Jammer reflected, a Just Dodge dodged, and a Good Dodge still lost 200+ points.
- **Hints:** an incoming heavy makes the DODGE word glow warm (the coloured band behind it is gone). No sound plays
  when a heavy is launched.

## 4. Being hit

- **Points:** the attacker's profile sets the points that move (light / heavy) and the knockdown, in turns. In
  vanilla every hit cost 1,000 points (+200 per reflect) and kept the victim busy for 3 bars.
- **Knockdown (trial values, user 2026-11-23):** counted in command turns actually denied. 0 is a one-foot stagger
  (no command lost); 1-3 play the attacker's reaction clip at retail pace while the victim sits out that many commands.
  The clip spans the whole knockdown (2026-11-25): a 3-turn down lies on the floor for the extra turn (or, for
  Pander's and Kitty-N's lift, stays aloft a turn longer and falls once) instead of replaying the fall. Measured on a test image: a 1-turn knockdown denied exactly one offered command.

  | Light / heavy turns | Characters |
  |---|---|
  | stagger / 1 | Pinky, Gas-O |
  | 1 / 2 | Heat, Comet, Tsutomu, Kelly, Shorty, Hiro, Bi-O, Capoeira, Columbo, Sushi Boy, Chichi & Sally, McLoad, Hustle Kong, Frida, Burger Dog, and the 1G Heat, Kelly, Shorty, Hiro, Kitty-N, Capoeira |
  | 1 / 3 | Strike, Strike (1G), Kitty-N, Michael Doi |
  | 2 / 3 | Pander, Robo-Z Gold, Robo-Z (1G), Hamm |

  Pander's heavy Gravity lasts one affected command after recovery (was 2), since its knockdown is 3 turns.
- **Solo steal:** any landed hit, light or heavy, steals the victim's next solo (2026-11-25; from 2026-11-19 only a
  heavy did).
- **Groove bar:** a heavy that lands also knocks one of the victim's lamps off the groove bar (section 8).
- **Vanilla quirk removed:** the retail one-bar "autohit" after Pander's, Kitty-N's or Michael Doi's hit is not
  used.

## 5. Status effects (new)

- **Source:** most characters' hits also put a status on the victim. Statuses count commands, awards or bars once
  the victim is up again, run through solos, and end at their own count or cap.
- **No stacking:** one status per side.
  - The same family refreshes at equal or higher strength.
  - Another family replaces it only when strictly stronger (a heavy over a light).
- **Clearing:** RETRY and a new match clear statuses.
- **Display:** a diamond by the circles shows the status. Siphon gold, Curse violet, Gravity green, drain orange,
  copy cyan, trap red, transformation magenta, interference gold.

The families:

- **Siphon (Hiro):** a share of the victim's next successful awards goes to the attacker, capped.
- **Curse (Pinky):** a share of each judged bar's award is removed, capped; Just commands cleanse it.
- **Gravity (Pander):** the victim's next commands are drawn mirrored (light) or rotated 180 degrees with the
  timing feedback hidden (heavy); the input never changes. A green band marks the row.
- **Burn and drain (Heat, Gas-O):** meter is taken at once (burn), then the victim's meter gain is cut for some
  bars (drain).
- **Copy (Columbo):** a share of the victim's next awards is given to Columbo; the victim keeps its points.
- **Forbidden input (Strike, Tsutomu, Shorty, Burger Dog):** one button the victim must not press during its next
  commands. A press costs points (120 light / 200 heavy, Shorty also 10 meter), once per command.
  - The button is never one of the command's own, never R1/R2, and always one the command mode reads.
  - It is shown inside the command bar, left of the command, as the button's own icon in bright red. A red glow
    traces its outline and breathes, and a shine sweeps across it. It turns grey once pressed.
- **Command transformation (Frida, Comet / Sushi Boy, Capoeira / Chichi & Sally):** the next commands change before
  their input starts. Only normal one-bar moves change; specials and two-bar moves never do.
  - Comet / Sushi Boy: any other real command of the same length, marked with violet cards.
  - Frida: the nearest real command, the fewest steps changed, marked with orange cards on the changed steps.
  - Capoeira / Chichi & Sally: only the drawing changes, the icons wobble or shrink to 3/4 size; the input stays
    the same.
- **Visual and timing interference (Kitty-N / Michael Doi, Kelly / McLoad, Bi-O):** only the drawing changes; the
  input, judge and music never do.
  - Kitty-N / Michael Doi: pink afterimages behind the icons.
  - Kelly / McLoad: a hollow red ring pulses on the 4th-beat box between beats; the real cue is unchanged.
  - Bi-O: translucent blood over earlier icons, never the final button; each Just shortens it.
  - Tsutomu's light trap also uses the false 4th-beat pulse.

## 6. Characters

Meter rate, knockdown turns (light / heavy), points moved (light / heavy) and effects.
- Everyone not listed uses the generic row: 1.00x, 0 / 1, 250 / 700, no effect.
- Hustle Kong stays generic by design.
- Pander and Robo-Z keep the hardest Mix commands and the strongest attacks.
- The 1st Groove versions share their counterpart's attack, or get their own row where their Jammer differs:
  - Heat (1G): a bigger burn and a lighter drain;
  - Shorty (1G): candy only;
  - Kitty-N (1G): Dazzle on both strengths;
  - Capoeira (1G): wobble on both strengths.

| Character | Meter rate | Knockdown L / H (turns) | Points L / H | Light attack | Heavy attack |
|---|---|---|---|---|---|
| Heat (0) | 0.95x | 0 / 1 | 250 / 650 | burn 10 meter, then -25% meter gain for 6 bars once up | burn 30 meter, then -35% meter gain for 8 bars once up |
| Strike (1) | 0.90x | 0 / 2 | 250 / 750 | Trap: an arrow marked as forbidden for the next 2 commands once up; a press costs 120 points, once per command | no status |
| Comet (2) | 1.00x | 0 / 1 | 250 / 650 | Transmutation: the next 1 command once up, each replaced by another command of the same length (shown first) | Transmutation: the next 2 commands once up, each replaced by another command of the same length (shown first) |
| Tsutomu (3) | 1.20x | 0 / 1 | 200 / 600 | Trap: any button the mode reads marked as forbidden for the next 2 commands once up; a press costs 120 points, once per command (plus the false 4th-beat pulse) | Trap: any button the mode reads marked as forbidden for the next 2 commands once up; a press costs 200 points, once per command |
| Kelly (4) | 1.15x | 0 / 1 | 200 / 600 | False Alarm: a hollow ring pulses on the 4th-beat box between beats 3 and 4 for the next 2 commands once up (timing unchanged) | False Alarm: a hollow ring pulses on the 4th-beat box between beats 2-3 and 3-4, the row shaking for the next 2 commands once up (timing unchanged) |
| Shorty (5) | 1.20x | 0 / 1 | 200 / 600 | Trap: a face button marked as forbidden for the next 2 commands once up; a press costs 120 points and 10 meter, once per command | Trap: a face button marked as forbidden for the next 1 command once up; a press costs 200 points and 10 meter, once per command |
| Pander (6) | 0.90x | 1 / 2 | 350 / 850 | Gravity: next 2 commands mirrored | Gravity: next 2 commands rotated, feedback hidden |
| Kitty-N (7) | 1.10x | 0 / 2 | 250 / 700 | Dazzle: pink afterimages beside the icons of the next 3 commands once up (input unchanged) | no status |
| Hiro (8) | 1.10x | 0 / 1 | 250 / 500 | Siphon 15% of the next 3 awards, cap 400 | Siphon 25% of the next 6 awards, cap 1200 |
| Bi-O (9) | 1.00x | 0 / 1 | 250 / 650 | Blood: translucent splats over one earlier icon of the next 3 commands once up, never the final button; each Just takes a command off | Blood: translucent splats over two earlier icons of the next 4 commands once up, never the final button; each Just takes a command off |
| Capoeira (10) | 1.05x | 0 / 1 | 250 / 650 | Alien Transmission: the icons of the next 2 commands once up wobble (input unchanged) | Shrink Ray: the icons of the next 2 commands once up at 3/4 size (input unchanged) |
| Robo-Z Gold (11) | 0.95x | 1 / 2 | 300 / 950 | none | none |
| Columbo (12) | 1.20x | 0 / 1 | 150 / 500 | Copy 20% of the next 4 awards, cap 500 | Copy 30% of the next 6 awards, cap 1200 |
| Sushi Boy (13) | 1.00x | 0 / 1 | 250 / 650 | Transmutation: the next 1 command once up, each replaced by another command of the same length (shown first) | Transmutation: the next 2 commands once up, each replaced by another command of the same length (shown first) |
| Chichi & Sally (14) | 1.05x | 0 / 1 | 250 / 650 | Alien Transmission: the icons of the next 2 commands once up wobble (input unchanged) | Shrink Ray: the icons of the next 2 commands once up at 3/4 size (input unchanged) |
| Michael Doi (15) | 1.10x | 0 / 2 | 250 / 700 | Dazzle: pink afterimages beside the icons of the next 3 commands once up (input unchanged) | no status |
| McLoad (16) | 1.15x | 0 / 1 | 200 / 600 | False Alarm: a hollow ring pulses on the 4th-beat box between beats 3 and 4 for the next 2 commands once up (timing unchanged) | False Alarm: a hollow ring pulses on the 4th-beat box between beats 2-3 and 3-4, the row shaking for the next 2 commands once up (timing unchanged) |
| Hustle Kong (17) | 1.00x | 0 / 1 | 250 / 700 | none | none |
| Frida (19) | 1.00x | 0 / 1 | 250 / 650 | Paint: the next 1 command once up, changed into the nearest other command of the same length (fewest changed steps, the final button kept when it can; shown first) | Paint: the next 2 commands once up, each changed into the nearest other command of the same length (up to one step more; shown first) |
| Hamm (20) | 0.95x | 1 / 2 | 300 / 850 | none | none |
| Pinky (21) | 0.95x | 0 / 1 | 150 / 400 | Curse 10% for 8 judged bars, cap 600, 2 Justs cleanse | Curse 25% for 16 judged bars, cap 1500, 4 Justs cleanse |
| Gas-O (22) | 0.95x | 0 / 1 | 200 / 600 | -40% meter gain (a Just keeps full value) for 6 bars once up | -60% meter gain for 8 bars once up |
| Heat (1G) (23) | 0.95x | 0 / 1 | 250 / 650 | burn 20 meter, then -15% meter gain for 6 bars once up | burn 30 meter, then -25% meter gain for 8 bars once up |
| Strike (1G) (24) | 0.90x | 0 / 2 | 250 / 750 | Trap: an arrow marked as forbidden for the next 2 commands once up; a press costs 120 points, once per command | no status |
| Burger Dog (32) | 1.25x | 0 / 1 | 200 / 550 | Trap: the mirror of a used arrow marked as forbidden for the next 2 commands once up; a press costs 120 points, once per command | Trap: the mirror of a used arrow marked as forbidden for the next 1 command once up; a press costs 200 points, once per command |
| Kelly (1G) (33) | 1.15x | 0 / 1 | 200 / 600 | False Alarm, as Kelly | Sonic Shock, as Kelly |
| Shorty (1G) (34) | 1.20x | 0 / 1 | 200 / 600 | Trap: a face button marked as forbidden for the next 2 commands once up; a press costs 120 points and 10 meter, once per command | Trap: a face button marked as forbidden for the next 2 commands once up; a press costs 200 points and 10 meter, once per command |
| Hiro (1G) (35) | 1.10x | 0 / 1 | 250 / 500 | Siphon, as Hiro | Siphon, as Hiro |
| Kitty-N (1G) (36) | 1.10x | 0 / 1 | 250 / 650 | Dazzle: pink afterimages beside the icons of the next 3 commands once up (input unchanged) | Dazzle: pink afterimages beside the icons of the next 4 commands once up (input unchanged) |
| Capoeira (1G) (37) | 1.05x | 0 / 1 | 250 / 650 | Alien Transmission: the icons of the next 2 commands once up wobble (input unchanged) | Alien Transmission: the icons of the next 3 commands once up wobble (input unchanged) |
| Robo-Z (1G) (38) | 0.95x | 1 / 2 | 400 / 850 | none | none |

## 7. Command level

- **Vanilla:** the level that picks your offered commands followed your score, so stolen points also cost you
  harder commands.
- **CE:** the level follows groove points from your own dancing: Good 2, Just 3, a two-bar move +4, a miss -1. The
  thresholds are {16, 32, 48, 64} x N / 256 (N = scoring beats). The level never falls, so attacks no longer lock
  a player out of harder commands.
- **Unchanged:** score still decides the winner, Fever, hype and the panel colours. CLASSIC and Practice keep the
  score-based level.

## 8. Groove bar (replaces the lamp lottery)

- **Vanilla:** three columns of counters that both players push and that wrap, from a random start. A match of the
  three columns gave the side whose word completed it 8 bars of double points. In 11 measured matches only 4 got
  one.
- **CE lighting:** one shared bar of 9 lamps starts empty. COOL lights 2 lamps, CHILLIN' 3, FREEZE 4, in the
  player's colour (P1 red, P2 blue).
- **Contest:** on a full bar, new words repaint the opponent's oldest lamps.
- **Heavy hit:** until 2026-11-25 a heavy that landed turned off the victim's newest lamp (removed with the even draw).
- **The draw** opens when all of these hold:
  - 5 lamps are lit;
  - the song is past 40%;
  - at least 48 beats are left.
- **The roulette (2026-11-25):** the winner is drawn at near-even odds and the highlight stops on one of its lamps:
  50%, plus about 1.6% per lamp more than the opponent, plus up to 25% for the side that is behind (full at
  8,192 points), never below 30% or above 70%. The leader with a full bar of its own has 39%; until 2026-11-25 each
  lamp was one ticket and the points leader won about 75% of draws.
- **The prize (2026-11-25):** one command level (to at most L4, the chain restarting at the new level) and 4 bars of
  double points (was 8), plus the hype voice, the stage event and the campaign route, once per song. CLASSIC keeps
  the vanilla prize.
- **Level-ups restart the chain:** whenever a player's command level rises, its next shared command comes from the new
  level, so higher-level commands appear as soon as they are earned.
- **How often:** in measured runs about 63% of songs have a draw. It is never certain; a song may end without one.

## 9. CPU opponents

- **Rules:** the CPU earns and spends meter by the same rules as players.
- **When it attacks:** each shared bar with a chance of (1 + full circles) in 32, doubled when it trails badly.
  Never at a downed opponent.
- **Heavy or light:** heavy with probability level / 128, doubled while the opponent owns more lamps.
- **Against a heavy:** it answers with R2 instead of R1 with probability level / 128, independent of its timing
  roll.
- **Statuses:** a CPU cannot read pictures, so it slips under them.
  - Gravity: 35% / 60% per bar.
  - Transformations: 15% / 30%.
  - Interference: 10% / 20%.
  - Traps: it springs an armed trap by chance, (96 - level) / 256, at least 8 / 256.

## 10. Mix mode commands

- **Lists:** recalibrated per character on a gradual curve. Average inputs per command at 120 BPM:
  - level 0: 2.5;
  - level 1: 3.3;
  - level 2: 4.0;
  - level 3: 4.7;
  - level 4: 5.6;
  - solos: 3.8 to 4.5.
- **Retail moves kept:** every retail command is still inside its new version.
- **Fewer of the longest commands (2026-11-24):** about 30% fewer commands with 6 inputs before the final
  4th-beat button, per character (never fewer than that character had in retail). Each switches to a shorter vetted
  version of the same command, the ones that change difficulty least first. Examples (now → before): Hamm and Burger
  Dog 9 (13), Kelly 9 (13), McLoad 13 (19), Sushi Boy 10 (14). Pander and Robo-Z are unchanged; the 1G versions follow
  their counterparts.
- **Tempo:** lists are fixed per character and balanced at equal tempo, capped at 95% of Pander's and Robo-Z Gold's
  difficulty, level by level. Fast stages stay harder for everyone, as in retail.
- **Exceptions:**
  - Pander and Robo-Z Gold keep their lists and stay the hardest.
  - Frida, Hamm, Pinky and Gas-O got their own Mix lists.
  - The 1G versions dance their counterpart's lists with small variations.
- **Unchanged:** Normal and Easy commands are retail.
- **Not switched by CLASSIC:** the lists live in each character's data and the originals do not fit back, so
  CLASSIC still uses the new Mix lists.
- Full lists: `GAME_DESIGN_AND_MIX_COMMANDS_20261121.md` section 11, `MIX_MOVE_LIST.md`.

## 11. Other gameplay-visible fixes on this branch

- **Frida freeze:** a section ending on a two-bar move or a perfect final command could freeze the game with Frida.
  Her end-pose count was 0; it is now 2, as for Heat.
- **VERSUS against the CPU** (merged from candidate): the match no longer pauses with CONTROLLER REMOVED when only
  controller 1 is connected.

## Not yet done

- **P5 balance tuning:** all numbers above are first values from the design spec, not tuned from play.
- **P6:** compatibility review and CLASSIC audit.
- **P7:** solo routes and cards.
- Bi-O's optional forbidden-input hazard.
- Real-hardware testing.
