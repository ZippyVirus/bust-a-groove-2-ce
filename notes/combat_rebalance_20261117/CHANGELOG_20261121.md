# BAG2CE Combat Rebalance: Changelog, 2026-11-21

Unreleased test build. Built, but not yet tested in the emulator.

## New

### Character attack effects

- **Heat: Heat Haze / Overheat.** A Heat attack that lands burns some of the opponent's attack meter: 10 points
  for a light attack, 30 for a heavy. After that, the opponent fills their meter more slowly: 25% less for
  6 bars (light) or 35% less for 8 bars (heavy). Those bars only start counting once the opponent is back on
  their feet.
- **Gas-O: Toxic Gas / Containment.** A Gas-O attack that lands slows the opponent's meter gain: 40% less
  for 6 bars on a light attack (Just moves still earn full meter), 60% less for 8 bars on a heavy one.
- **Columbo: Copycat / Imitation.** A Columbo attack that lands lets him copy the opponent's scoring:
  - light: 20% of their next 4 successful moves, up to 500 points;
  - heavy: 30% of their next 6, up to 1,200 points.

  The opponent keeps their own points; Columbo gets a copy of them.

### Character numbers

- **Heat:** meter rate 0.95, attacks move 250 / 650 points.
- **Gas-O:** meter rate 0.95, attacks move 200 / 600 points.
- **Columbo:** meter rate 1.20 (the fastest to recharge), attacks move 150 / 500 points.

### Display

- Two new status markers next to the attack meter: **orange** while a meter drain is on you (Heat, Gas-O),
  **cyan** while Columbo is copying you. Gold (Siphon), violet (Curse) and green (Gravity) are unchanged.

## Changed

- **Where character effects run.** Hiro's Siphon, Pinky's Curse and Pander's Gravity, plus the three new
  effects, now run from each character's own game data instead of the shared battle code. They work exactly as
  before. This frees room in the shared battle code for future character effects.
- **Mix command chart** (shared page) updated to the recalibrated Mix commands of 2026-11-20. Under every changed
  command it shows the original and the first rebalanced version.
- **Balance table** updated: Heat, Gas-O and Columbo are now listed as built, with their effects, how to play
  around them and what happens during solos.

## Unchanged

- Hamm, Robo-Z Gold and Robo-Z (1G) keep their own strength values and have no status effect.
- COMBAT RULES = CLASSIC still plays the original battle rules.

## Not yet in this build

- Attack effects for the other characters are designed but not built:
  - forbidden inputs: Shorty, Strike, Burger Dog, Tsutomu;
  - changed commands: Frida, Comet, Sushi Boy;
  - disguised command icons: Capoeira, Chichi & Sally, Kitty-N, Michael Doi, Bi-O;
  - misleading beat cues: Kelly, McLoad.

  These characters still use the standard values (meter rate 1.00, attacks move 250 / 700 points).
- The 1st Groove versions (Heat, Strike, Kelly, Shorty, Hiro, Kitty-N, Capoeira) still use the standard values;
  their own designs are pending.
- Special solo routes and character cards (later phases).

## Testing status

- Automated tests: all battle-rule tests pass, including every new effect.
- Build check: the first build failed 3 of its 945 compatibility checks. A fix is in, and the rebuild is
  running.
- **Not yet done:** cold-boot play tests in the emulator (effects in a real match, after a RETRY, and the
  usual mode checks), and real hardware.
