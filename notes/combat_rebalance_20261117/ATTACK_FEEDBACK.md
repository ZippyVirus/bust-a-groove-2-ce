# Attack feedback: character-by-character inventory and design (2026-11-23)

User request (2026-11-23, "Character-Specific Attack Effect Feedback"): every attack must show (1) that it connected,
(2) that its effect started, and (3) which later score, meter or command changes it causes, tied to the real combat
outcome, near the HUD element it affects, in Bust a Groove 2's own visual language.

Status of this file: inventory, design, and (since 2026-11-23 evening) the first built families. "Tested" means seen
in DuckStation on a named image; "forced" means the status was put on the victim by a test RAM write (its amounts
still come from the game's own award hook).

## Built and seen so far (2026-11-23)

| Feedback | Where it lives | Seen in DuckStation |
|---|---|---|
| Pinky's Curse: violet "-N" at the victim's score for each withheld amount | Curse module (points hook), white digit row g_HudSprites[4].clut + 0x40 tinted | image u, forced status: Heat's award 360 paid 270, "-90" shown; total not reduced twice |
| Hiro's Siphon: gold "-N" leaves the victim's score, lands at Hiro's as "+N" | Siphon module | image u, forced status: "-75" from Heat to Hiro "+75", award 300 |
| Columbo's Copy: cyan "+N" over the victim's score (no minus) flies to Columbo's | Copy module | image u, forced status: "+90" for Heat's 300; Heat's score untouched |
| Activation and end washes over the victim's score panel | the same modules | not yet (they play from a real hit / a real end) |
| Every score loss: exact red "-N" at the losing score (hits, guard chip, Counter cost, trap penalty) | Game Flow Extension (meter_hud.c, CE_GFX_EXTENSION) | image u showed it; image v removes a guessed "+N" for the other side, which on u showed a net change as a transfer |
| Slight shake on every score loss (and withheld / stolen amounts) | combat.c, modules, timing_display.c | not yet checked by eye |
| Transmutation (Comet / Sushi Boy): no purple frame; the command circles over a counter-circling haze | Transform module | image t, forced status: circling, arrows keep direction; haze too faint, brightened on u (not re-captured) |
| Shrink Ray at half size | Transform module | image t, forced status |

Digits: the score panel's own glyphs through their block's white palette row (runtime/digit_palettes.png); the
panel's own row is green, which a tint cannot turn gold or violet (seen on image t).

2026-11-24 (user: popup digits "as small as the scores in the box"; a transfer "in an arc"; "a lost score should be
the same red as the Circle icon and a gained score should be the same blue, font size, and coloring as the score
counter"):

- every popup (pool losses and the Curse / Siphon / Copy modules) is drawn at the panel's own size (scale 4096,
  15 px per digit);
- a travelling popup (Siphon, Copy) rises in an arc of 28 px over its travel instead of a straight line;
- a loss is the Circle icon's red, measured from VRAM by runtime/icon_colours.py: fill (255, 82, 49), so the white row
  is tinted (0x80, 0x29, 0x19) and the minus bar is (255, 82, 49);
- a gain is drawn exactly like the counter: its own green row, untinted, with a green plus. Read as "the same
  colouring as the score counter"; if "blue" means the Cross icon's blue (98, 148, 255), that is one tint change;
- the Curse / Siphon / Copy colours (violet, gold, cyan) are gone: the amount's sign says what happened, the
  activation wash says who did it.

Built on image x (2026-11-24, gate 945, extension build).

## What exists today (image combat-rebalance-p)

| Feedback | Where | Driven by |
|---|---|---|
| Victim's hit reaction clip, knockdown for kd + 1 bars | dancer | Combat_Resolve CB_HIT (`g_HitReactionClip`, `kd_bars`) |
| Victim's score panel shakes, attacker's flashes | score panels | native `g_ScoreShakeRequest` / `g_ScoreFlashRequest` (hit, guard break, trap spring) |
| Status diamond beside the victim's circles | stock circles | `meter_hud.c` cues(): one colour per status family |
| Block / Dodge / Counter / Reflect animations | dancer | Combat_Resolve (Counter: cyan Rebel's Guard arcs) |
| Command-row effects | command row | effect modules' row hooks (Gravity, Transmutation, Paint, wobble/shrink, Dazzle, False Alarm, Blood, traps) |
| Heavy on its way | DODGE word | since 2026-11-23 the word glows warm (the red band behind it is gone) |

Nothing shows score amounts withheld, stolen or copied, or meter gain lost to a drain, and the end of most statuses
is not shown.

## Constraints that shape the design

- **Pool space:** the Game Flow pool (score, HUD, judge code) has about 200 bytes free (SPACE.md). Shared feedback in
  the pool must stay small; character code goes in effect modules.
- **Effect modules** (FX_MODULES.md) live in each status character's overlay window, with kilobytes free for most
  (Gas-O about 30 bytes in its effect block; Comet, Kelly, Kitty-N P1, Kitty-N (1G) P2 tight). Their hooks see the
  exact amounts: `points()` computes the withheld / stolen / copied `cut`, `gain()` the reduced meter gain, `hit()`
  the activation, `row()` runs every frame the victim's row is drawn.
- **Power characters** (Hamm 20, Robo-Z Gold 11, Robo-Z (1G) 38, and the generic-profile characters such as Hustle
  Kong 17) have no module; Robo-Z's overlay windows have 2 bytes free (JAMMER_INVENTORY.md). Their impact feedback
  must come from the pool's CB_HIT path.
- **Expiry needs a frame after the status:** `end()` clears `fx` today, so a module cannot draw an end animation.
  Plan: keep `fx` set while the module's own feedback timer runs, with every hook checking `status` first.

## Shared pieces (planned)

1. **Score popup (pool, `CE_Pop`)**: a signed number in the score panel's own digit glyphs (HUD sheet 0, v - 0x70,
   CLUT `g_HudSprites[4]`, drawn scaled and tinted by the exe's PolyFT4_DrawScaledCentered), rising from a score
   panel for about 40 frames, optionally travelling from one panel to the other. Two or three slots; the newest
   replaces the oldest. Colour per cause. Called by the pool (hits, Block chip) and by modules.
2. **Panel tint**: a short additive wash over a score panel in the cause's colour (one quad), from the same slots.
3. **Meter flare**: a short flare over a side's stock circles (meter_hud.c already draws there), colour per cause.
4. **Row cue**: activation and expiry flashes on the command row, from the module's row hook (already per frame).

## Per character

Columns: L / H = light / heavy effect (combat_tuning.json, BALANCE_TABLE.md); Now = feedback today; Missing = what the
request asks for; Planned = activation / ongoing / expiry; Tested = DuckStation status.

| Character | L / H effect | Now | Missing | Planned (activation; ongoing; expiry) | Tested |
|---|---|---|---|---|---|
| Heat (0), Heat (1G) (23) | burn meter now, then reduced meter gain (L 10 / -25% 6 bars, H 30 / -35% 8 bars; 1G 20 / -15%, 30 / -25%) | ember diamond; circles drain | burn amount; reduced gain shown; end | flame flare on the victim's circles, stronger for H; on each reduced gain a small ember flicker at the circles; a short cool-down flicker at the end | no |
| Gas-O (22) | reduced meter gain (L -40% 6 bars, H -60% 8), a Just keeps full value | ember diamond | gas cue; reduction shown; end | green-grey gas puff on the circles; puff on each reduced gain, none on an exempt Just; clearing puff at the end (module space: about 30 bytes free, may need the pool flare) | no |
| Pinky (21) | Curse: L 10% of 8 judged bars (cap 600, 2 Justs cleanse), H 25% of 16 (cap 1500, 4) | violet diamond | withheld points; cleanse; end | violet panel wash; "-N" violet popup at the victim's score for each withheld amount (the panel already shows the reduced total, so nothing is subtracted twice); diamond pulse; distinct cleanse sparkle, plain fade at the cap or count | no |
| Hiro (8), Hiro (1G) (35) | Siphon: L 15% of 3 awards (cap 400), H 25% of 6 (cap 1200) | gold diamond | the transfer | gold popup "-N" leaves the victim's score and travels to Hiro's as "+N" for each stolen amount; gold link flash between panels at activation; cap or end fade | no |
| Columbo (12) | Copy: L 20% of 4 awards (cap 500), H 30% of 6 (cap 1200); the victim keeps its award | cyan diamond | the copy | cyan "+N" appears over the victim's score without a minus and a twin travels to Columbo's ("+N"); the victim's score is not touched | no |
| Pander (6) | Gravity: L mirrored rows, H rotated rows with timing feedback hidden, 2 commands | green band on the row | activation, end | green flash on the row at activation; existing band; a brief release flash at the end | partly (band) |
| Comet (2), Sushi Boy (13) | Transmutation: next 1 / 2 commands replaced | replaced command, diamond | activation cue | violet shimmer over the row as the command changes; end flash | partly |
| Frida (19) | Paint: next 1 / 2 commands changed to the nearest other command | changed steps marked | paint transition | paint-wipe across the changed steps; existing orange marks kept | partly |
| Capoeira (10), Chichi & Sally (14), Capoeira (1G) (37) | L wobble, H shrink (1G: wobble both) | the presentation change | activation cue | a green "transmission" flicker at activation; end flash | partly |
| Kitty-N (7), Michael Doi (15), Kitty-N (1G) (36) | Dazzle: pink afterimages for 3 / 4 commands | afterimages | activation, end | pink flash at activation; afterimages; fade-out flash at the end | partly |
| Kelly (4), McLoad (16), Kelly (1G) (33) | False Alarm: hollow ring pulses (H also shakes the row) | false ring | activation, end; telling real from false | the false ring keeps its hollow look; activation flash; end flash | partly |
| Bi-O (9) | Blood: splats over earlier icons for 3 / 4 commands; each Just takes one off | splats | activation transition; Just removal | splat-in at activation; a small wipe when a Just removes a command; end flash | partly |
| Strike (1), Tsutomu (3), Shorty (5), Burger Dog (32), Strike (1G) (24), Shorty (1G) (34) | Trap: a forbidden button for 1 / 2 commands; a press costs points (and meter for Shorty) once per command | inline anti-note (slashed, scope line) since 2026-11-23; score shake on a press | activation, press flash with the amount, triggered state, end | anti-note flashes in at activation; on a press it flashes and a red "-N" pops at the score (and meter flare for Shorty); greyed while triggered (exists); a fade at the end | anti-note: no (built, untested) |
| Hamm (20), Robo-Z Gold (11), Robo-Z (1G) (38), Hustle Kong (17) and other generic-profile rows | power: points and knockdown only (H 2 turns for Hamm and Robo-Zs) | hit reaction, score shake/flash | the transfer amount; light vs heavy intensity | pool: "-N" at the victim's score and "+N" at the attacker's on every landed hit (all characters), larger and with a panel wash for a heavy | no |
| Everyone: Block chip | Block moves 100 (L) / 300 (H) points; a heavy Block costs 15 meter | none | the chip | pool: small "-N" / "+N" pair as for a hit, smaller | no |

## Order of work

1. Pool `CE_Pop` (popups and panel wash) + hit and Block chip popups: covers the power characters and every hit.
2. Score family modules: Curse, Siphon, Copy (popups from `points()`), with the keep-`fx`-until-the-cue-ends change.
3. Meter family: Heat burn and drain, Gas-O.
4. Trap press feedback; then the command families' activation and expiry cues.
5. DuckStation captures per character, light and heavy, recorded here.
