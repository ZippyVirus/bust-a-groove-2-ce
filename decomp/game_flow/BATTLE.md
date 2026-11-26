<!-- MANUALLY MAINTAINED. Written 2026-11-06 from the readable C and the current Studio bytes. -->
# The 1v1 battle system

This is the complete rule set of a Bust a Groove 2 dance battle. Each rule points to the
decompiled code that implements it. It covers everything from the chart's beat table
to the winner and Fever Time. The code lives in two places:

| Part | Where | Readable C |
| --- | --- | --- |
| Beat engine, turns, judging, scoring, attacks, end of song | Game Flow overlay, `Match_UpdateFrame` `8009A058` | [`readable/game_flow/match_update_frame.c`](readable/game_flow/match_update_frame.c) |
| Next command, CPU input, chart load, winner, Fever | Game Flow overlay | [`readable/game_flow/match_end_vs_practice.c`](readable/game_flow/match_end_vs_practice.c) |
| Pad command recognition and timing (human side) | Main executable `80011700..800120BC` | [`../main_executable/readable/pad_input.c`](../main_executable/readable/pad_input.c) |
| Dancer effects, actor events, camera/stage per frame, replay reset | Main executable | [`../main_executable/readable/battle_support.c`](../main_executable/readable/battle_support.c) |

**Evidence levels:**

- **Differential-tested.** The seven pad-judgement routines were compiled from the
  readable C and run against the retail MIPS. They matched on about 7,000
  randomized battle states (`tools/test_pad_judge_decomp.py`).
- **Differential-tested, D6 (2026-11-17).** The once-per-bar judgement (sections D6a to D6f
  below: judging, CPU decisions, attack resolution, launches, streaks and score) is compiled C
  on the combat-rebalance branch: [`match_judge/match_judge.c`](match_judge/match_judge.c),
  entered from a five-instruction stub at `8009AD30`. It matched the native block (retail plus
  the CE CPU LEVEL edits) on 20,000 randomized states in unicorn, all RAM and the ordered
  callee list compared, with seven mutation checks (`tools/test_match_judge_decomp.py`).
  1,579 of the block's 1,587 native instructions were executed by the random states.
- **Static only.** The other overlay rules below were read from the decompiler output and
  the instructions (FLOW.md, coverage.md).

Addresses are prelink/retail. Character ids: 0 Heat, 1 Strike, 2 Comet, 3 Tsutomu, 4 Kelly,
5 Shorty, 6 Pander, 7 Kitty-N, 8 Hiro, 9 Bi-O, 10 Capoeira, 11 Robo-Z Gold, 12 Columbo,
13 Sushi Boy, 14 Chichi & Sally, 15 Michael Doi, 16 McLoad, 17 Hustle Kong.

## 1. Time: beats, bars and sections

- **Clock.** `g_XaClock` (`0x8008A354`) follows the XA music stream at 60 ticks per second.
  All windows below are in these ticks.
- **Beat table.** `Chart_Load` fills `g_BeatTimes[]` (`0x8005F7E0`) with
  `start + round(i * duration / beat_count)`.
- **Bars.** Every 4th beat starts a bar. At the bar start, `g_BarStartFrame` is set to
  the bar's first beat and `g_BarJudgeOffset` to the distance to its **4th beat**.
  That 4th beat is the beat the final button must hit.
- **Ahead beat.** A second "ahead" beat counter runs 4 ticks early and drives the
  chart sections (D2).
- **Sections.** The chart body is a list of 16-bit words `beats | type << 8`,
  ended by `0xFFFF`. The types are:

  | type | name | meaning |
  | --- | --- | --- |
  | 0 | rest | nobody is judged; both sides sit out |
  | 1 | P1 solo | P1 dances, P2 sits out |
  | 2 | P2 solo | P2 dances, P1 sits out |
  | 3 | both | both dance; **attacks only exist here** |

  The side that is not dancing gets `sitout_bars = beats / 4` (MatchSide +0x20).
  The count goes down once per judged bar.
- **Practice (type 3).** After the first section, the rest of the song becomes one
  "both" section.
- **Match steps.** These are the per-frame `g_FlowStep` values (FLOW.md). Judging
  runs only in steps 2 (intro beats) and 3 (dance). Step 4 starts when the beat
  index passes the chart's beat count.

## 2. Input: what a press is

**Command modes.** Each player chooses a mode on the select screen
(`g_PlayerCommandMode` `0x8005FBBC+side`). The mode sets which buttons complete a
command and which count as steps:

| Mode | Final buttons (`0x8004EDAC`) | Step buttons (`0x8004EDB4`) | Jammer | Dodge |
| --- | --- | --- | --- | --- |
| 0 Normal | O X R1 R2 | + arrows | R1 | R2 |
| 1 Mix | O X Tri Sq R1 R2 | + arrows | R1 | R2 |
| 2 Easy | arrows O X | same | O | X |

Easy commands are made of arrows only, so their final step is an arrow.

**Command sequences.** These are per character, mode and side. The table pointers
are at `0x8004EDCC` (ids 1–42) and `0x8004F00C` (ids 50–80, biased by −200 bytes).
They point into the character overlay. Each sequence is stored **final button first**,
then the earlier arrows in reverse order. `tools/bag2_moves.py` decodes them; the
Move Studio shows them.

**History.** Each controller has a 148-sample ring at `0x8005FDB8 + side*0x4A0`.
Byte +2 of a sample holds the newly pressed buttons. Its newest index is at
`0x800606F8`.

**Per frame, human side: `PadJudge_ReadBar` `80011C3C`.**

- It replays the new samples, ignoring anything older than `window_open`
  (SideAnim +0x00).
- It counts how many steps of the offered command were entered, in order
  (`PadJudge_CountCommandSteps`). Up to 2 wrong button bits between two correct
  steps are forgiven; one more fails the command.
- The final step only counts from `final_opens` onward, which is the 4th beat minus
  the Good window. Before that, only the arrows can advance.

**Window.** After each bar is judged, `Command_SelectNext` picks the next command.
It opens a new window `g_InputWindowDelay` = 5 ticks later
(`PadJudge_OpenWindow` `80011700`). Presses made during the previous judgement
therefore never carry over.

**Once per bar: `PadJudge_FinishBar` `80011F00`.**

- **When.** It runs at the 4th beat + Good window, for each human side.
- **Which press.** It takes the **newest** final-button press since the window
  opened. Only that one press is judged.
- **What it decides.** `PadJudge_RecognizeCommand` `80011A04` tries the candidates
  in this order:
  1. **Jammer:** the newest press is exactly the Jammer button.
  2. **Dodge:** the same, for the Dodge button.
  3. **The offered command:** the forward step count reached the command's length.

  If none matches, the result is 0, a wrong command.
- **Timing.** `timing_offset = press − 4th beat`, in ticks, signed.
  `just_flash` = |offset| ≤ Just window.
- **No final press at all.** `input_time` stays −1 and **nothing is judged that bar**:
  no miss, no points, the streak breaks.

**Windows.** `Chart_Load` sets both every chart.

| Window | Half-width | Meaning |
| --- | --- | --- |
| Just (`g_JudgeWindowPerfect` `0x8005FB4B`) | 1 tick (±17 ms; 3 ticks wide) | perfect: bonus points, `g_PerfectCount`, JUST COMMAND RATE |
| Good (`g_JudgeWindowGood` `0x8005FBF1`) | 5 ticks (±83 ms; 11 ticks wide) | accepted; outside = miss |

**CPU sides: `Cpu_AdvanceCommandInput` `80099DC0`, plus the D6b block.** The CPU
completes the steps on a timing pattern. On each frame it can slip with chance
`1 / ((L+50)*8)`, where `L` is the CPU level. If it completed the command, it is:

- **Good or Just:** Good when `rand % ((L>>2)+90) < 71`, otherwise Just.
- **Responding to an incoming attack:** gated by `rand % 200 < L+60`. It then
  chooses Jammer (counter) or Dodge with `rand % 280` against `L+50`.
- **Attacking on its own:** only in a both section with stock, at 1 in 32 per bar,
  then `rand % 90 < L+30`.

`L` is the campaign skill (+10 per stage cleared) or the CE Options override.
Details: `notes/CPU_AND_COMMAND_SELECTION.md`.

## 3. Judging a bar (D6b)

Each side's result for the bar is computed in this order:

1. **Sitting out (`sitout_bars > 0`).** Not judged. The dancer plays idle
   (clip 0, or 0x7B "watching" for the side whose turn was taken).
2. **Final press present.** The judged command depends on what was entered:
   - **Entered command 0, or |offset| > Good window:** a **miss**. The dancer plays
     the miss chain 0x7C, 0x7D … 0x81, one step further per consecutive miss, then
     0x7C again.
   - **Otherwise:** the result is the entered command (a move, 0x6E Jammer or
     0xAA Dodge). Just if |offset| ≤ Just window.
3. **Jammer/Dodge outside a both section.** They count as nothing; clip 0x7B.

`g_DanceRateTotal`, `g_JustCommandTotal`, `g_GoodCount` and `g_PerfectCount` feed
the Practice result rates.

## 4. Scoring (D6e)

`points = g_CommandPoints[cmd]` (`0x800526F0`, `u16[82]`), plus these adjustments:

- **Just:** +30 for a normal move (ids 1–42), +60 for a special (50–80).
- **Sixth consecutive miss (0x81):** 1 point.
- **Bonus bars:** ×2 while the side has `g_BonusBars > 0` (see §9).

Score changes from attacks (§7) move points from one side to the other. A score
never goes below 0; the deficit is taken back from the other side.

| ids | points |
| --- | --- |
| 1–42 ordinary moves | 300 (id 1) rising to 600 (id 41) |
| two-bar moves 4, 10, 16, 22, 30, 36, 40, 42 | 900, 1500, 1650, 1800, 2400, 2550, 2700, 2850 |
| specials 50–80 | 600–870 |
| 0, 43–49 | 0 |

**Score tier.** Each side has a level 0–4 (`Score_UpdateTier`, MatchSide +0x1C). Its
thresholds are `{4500, 9300, 14100, 18900} × N / 256` (`0x80052794`), where N is the
chart's scoring beats. The tier picks which commands are offered, in levels starting
at ids 1, 5, 11, 17 and 23. It is separate from the CPU level.

## 5. Streaks, two-bar moves and specials

- **Streak (+0x16).** A normal move repeats the streak only if it equals the
  offered command and the previous bar was also a normal move; otherwise it
  restarts at 1.
  - From 4: the dancer gets effect `0x0F + min(streak−4, 4)` (`Actor_StartEffect`
    `80019AE0`).
  - From 3: the HUD pops a word.
  - Specials continue the streak: effect from 3, sound 0x0F from 4. A chain start
    (`0x8004ED94` list) restarts it.
  - A miss sets the streak to the miss-chain position. Anything else resets it.
- **Two-bar moves.** These are ids 4, 10, 16, 22, 30, 36, 40, 42 and miss 0x81.
  - The dancer is busy for 2 bars: `big_move`, recover 2, sit-out 2.
  - They play sound 0x0F and an announcer call (voice tables `0x8009ED98..`);
    ids 4 and 0x81 have no call.
  - If fewer than 4 beats are left in the section, the dancer strikes an
    end-of-section pose (`0x65 + rand % g_EndPoseCount[char]`) instead.
- **Perfect last bar.** A perfect normal move in the section's last bar also
  strikes an end pose, when the next section is a rest or the chart ends.
- **Specials 50–80.** These are offered in solo turns: singles 50–52 (1 bar),
  pairs 53–64 (2 bars) and four-chains 65–80 (4 bars).
  - Only the first id of a pair or chain starts its clip (`SpecialClipMap`
    `0x8009EDB8`). The following ids keep the clip running.
  - Used specials are flagged so they are not offered again. Retail quirk: the
    four-chain flags land in the pair flags (MatchSide +0x0C), so +0x12 is never
    set.

## 6. Turns and turn stealing (D2)

- **Steal after a hit.** At the first solo section after a rest or both section, a
  side that was hit (`hit_flag_b`, +0x2E) loses its turn: the **other side dances
  the solo**.
  - If the merged length stays ≤ 16 beats, the following section is merged into
    it.
  - If the hit side is Hiro (id 8), he gets a voice line (`Hiro_PlayVoice`).
- **Alternation.** Later solo sections alternate starting from the side that stole
  the turn.
- **Watching pose.** The side whose turn was taken plays clip 0x7B.

## 7. Attacks: Jammer, Dodge and Counter (D6a–D6d)

- **Launching.**
  - **How:** enter the Jammer (0x6E) in a both section, with at least 4 beats of the
    section left.
  - **Cost:** it uses one of 2 stocked attacks (`attack_stock` +0x1B, the HUD stock
    icons).
  - **Cancelled** (clip 0x7B) with no stock, with too few beats, or while your own
    attack is still in flight.
  - **State:** `attack_state = 1`, `attack_power = 1`, timer = two bars.
  - **Practice:** launching never uses stock.
- **Incoming.** An attack reaches the opponent on the **next** judged bar.
  - An odd `attack_power` travels to the opponent.
  - An even one has been countered and is coming back to the attacker.
- **Responses in that bar:**

  | Response | Result |
  | --- | --- |
  | Jammer, **Just** (perfect counter) | Sent back: power +1, it now targets the attacker, effect 0x15 ring, clip 0xAC. With < 4 beats left in the section, the attack is just cancelled instead. A counter needs no stock. |
  | Dodge, Just | Fully dodged, nothing lost. |
  | Dodge, not Just | Clip 0xAB; lose `200 + 40*(power−1)` to the attacker. |
  | Anything else (incl. no press, a move, an imperfect Jammer) | **Hit**, see below. |

- **A hit costs** `1000 + 200*(power−1)` points, handed to the attacker. Each
  counter therefore raises the stake by 200. On a hit:
  - **Reaction:** the hit side plays the attacker's reaction clip and effect
    (`g_HitReactionClip` `0x800527D0[attacker] = {clip, effect}`). The clip is 0xCA
    for most attackers; 0xC8 Capoeira/Chichi & Sally, 0xC9 Hiro/Hustle Kong,
    0xCB Kitty-N/Michael Doi, 0xCC Pander.
  - **Busy:** the hit side is busy for 3 bars (sit-out and recover 3) and loses its
    bonus bars.
  - **Turn:** its next solo turn is stolen (§6).
  - **Feedback:** the pad vibrates, the score panels flash and shake, and the
    announcer calls 0x107/0x10A.
- **Immune during a two-bar move.** A side in the second bar of a two-bar move still
  has `big_move` set, so its response is not classified. An incoming attack then
  resolves like a full Dodge: the attack is spent and nothing is lost.
- **Retail quirk.** For one bar after being hit by Pander, Kitty-N or Michael Doi,
  a further incoming attack is unblockable (`autohit`). When the attacker is one of
  those three, that hit also leaves the turn-steal flag and reaction alone. The
  design purpose is unknown.
- **Camera.** While an attack is in flight, the camera director (`Exe_FrameUpdateA`)
  frames the attacking side, or both.

## 8. End of the song

These steps are `MatchEnd_DecideWinner` `800988CC`:

- **Winner.** It is chosen when both dancers are idle: the higher score wins, and
  equal scores are a draw. Winners strike `0x8C + rand % g_WinPoseCount[char]`;
  others strike 0x96–0x98.
- **Fever Time** (`g_FeverMode = 1`). The best score (1P: only if the player won)
  must reach `24000 × N / 256`, about 93.75 per scoring beat. On stage kind 11 a draw
  never qualifies.
- **Shared dance** (`g_FeverMode = 2`). Both scores reach the threshold and differ
  by less than 1000.
- **Fever playback.** Fever loads its own chart (12) and XA track 0x1C. The winner
  dances `0xA0 + rand % g_FeverClipCount[char]`. In the shared dance both dance the
  paired clips `0xB4..` (Capoeira and Chichi & Sally together use `0xBE..`), and the
  loser reacts with 0xBA.
- **After the match.** 1P loss leads to CONTINUE; otherwise the game leaves the
  match (`GameFlow_FinishMatch`).

## 9. Hype, lamp meter and bonus bars

- **Hype.** During a long both section, `g_HypeLevel` rises at bar boundaries when
  the leading score passes `{10500, 21000} × N / 256` (`0x8009EDB0`). It is read
  outside Game Flow (not traced). Voice 0x10F plays once in such a section while a
  lamp match is active.
- **Lamp meter.** Streak pop-up words of types 3–5 (COOL, CHILLIN', FREEZE: streaks of 6, 7, 8) fly into the
  three lamp columns, one column per word, from either player. Each word bumps its column's count 1→2→3→1;
  `LampMeter_Init` starts the columns at random counts (match_judge/lamp_meter.c, reconstructed 2026-11-18).
- **Match.** When a word leaves all three counts equal, the meter matches: `match_by` records the side(s) whose
  word did it. Once the lamps have settled, the finale (`LampMeter_UpdateMatchFinale`) pulses the top row and
  sets `g_LampMatchPlayers` = `g_LampMatchLatched` = that side bit (1 = P1, 2 = P2, 3 = both). In the next
  shared section with 8+ beats left the hype voice 0x10F plays; the stage then takes the match (it also drives
  the stage transformation and the 1P campaign route) and `g_LampMatchPlayers` becomes −1.
- **Bonus bars.** On −1, the side(s) recorded in `g_LampMatchLatched` get `g_BonusBars = 8`, i.e. **double
  points for 8 bars** (latched once per song in section C of `Match_UpdateFrame`). The pulsing score panel shows
  them.
- **How lucky it is (measured 2026-11-19).** In 11 scripted matches (Accurate players, no misses) only 4
  matched, at 64–90% of the song: the random start, counters both players push and that wrap, and whose word
  lands last decide it, and FREEZE is the bottleneck column. REBALANCE replaces it (§11, groove bar).
- **Open.** The writer of −1 is outside Game Flow (the stage overlay) and is not traced.

## 10. Character-specific code in the battle

| Character | Where | Effect |
| --- | --- | --- |
| Pander (6) | D6b | As a CPU with actor byte 0 = 0: never launches a spontaneous attack, and every command fails after ahead beat 55 (event 0x640). |
| Pander, Kitty-N, Michael Doi (6, 7, 15) | D6b/D6c | `autohit` quirk (§7) |
| Hiro (8) | `Hiro_PlayVoice` | turn/steal voices; random voices in his Fever |
| Robo-Z Gold (11) | D2, H | events 0x848/0x849 at section changes; on stage kind 11, special Fever handling (0x852) |
| Strike (1), Comet (2), Sushi Boy (13) with pose 0x68; Hiro (8), Hustle Kong (17) with 0x67 | F (Ready) | that intro pose starts at once, before READY; Comet/Sushi Boy also send events 0x4B0/0x8FD |
| Kelly (4), Comet (2), Kitty-N (7) | D6e | random voice 0x106 on certain moves |
| Capoeira (10), Chichi & Sally (14) | H, result | own shared-dance clips; counter ring between both bodies; VS winner call 0x1A08 |

## 11. NEW CE: Rebalance rules (combat rebalance, 2026-11-18)

Everything above is the vanilla battle, which DEBUG > COMBAT RULES = CLASSIC (exe byte 800527FF = 1; 800527FE until 2026-11-20, when STAGE SKIP took it) still runs
unchanged (the differential tests compare the compiled C with the native bytes under Classic). Classic covers
the battle rules only: the Mix command lists are the rebalanced ones in both settings (they live in each
character's program data and are not switched at run time; Normal and Easy lists are retail; audit 2026-11-20:
the original Mix lists plus a second pointer table do not fit 12 of the 16 retail characters' list regions, so
restoring them needs a disc-loaded list row or a changed-commands table). Under REVISED
(the default on this experiment branch) these NEW CE rules apply. Values are in
`tools/combat/combat_tuning.json`; code in `decomp/game_flow/match_judge/combat.c`; design in
`docs/BAG2CE_COMBAT_REBALANCE_IMPLEMENTATION_PLAN.md`.

**Meter.** One meter per side, two circles (200 points). Start at one circle. Completed commands earn 12 (Good)
or 18 (Just), doubled for two-bar moves, plus 4/6/8 at streak words 6/7/8; scaled by the character's rate, a
comeback factor up to 1.40x when trailing (deficit scaled by the chart's scoring beats), and halved in solos.
`attack_stock` = full circles, so every native reader still works. Practice earns and spends nothing.

**Launch (D6d).** R1 in a shared section: a light costs one circle. Entering every arrow of the offered command
and then R1 instead of its final button asks for a heavy (two circles; a command of 3+ buttons; with one circle
it is a light). The heavy plays the finisher flash. A Just launch refunds 15. No launch while the opponent is
knocked down (refused like vanilla, the bar is spent); the JAMMER hint hides then.

**Defence (D6c), against an attack arriving this bar:**

| Defender | Light | Heavy |
| --- | --- | --- |
| R2 Good: Block | no damage; clip 0xAB (no colour change since 2026-11-22; it turned blue before; no collecting aura on the defender for a bar, `CombatSide.tint`); sender +25 meter | same, and 200 points pass to the attacker |
| R2 Just: Dodge | nothing lost; defender +10 meter (up to 1.5x when leading) | same |
| R1 Good: Counter | no damage; defender -250, attacker -150 (removed); defender +20 meter; the block clip 0xAB with the Rebel's Guard swirl (thin cyan arcs turning on the floor round the feet, `meter_hud.c`, `tint` bit 7) for one bar (2026-11-22; before: clip 0xAC and the clash effect) | fails: a full heavy hit |
| R1 Just: Reflect | sent back, strength and owner kept, power +1 (vanilla path); cancelled in the last bar before a solo | same |
| anything else | hit | hit |
| knocked down | whiff | whiff |
| second bar of a two-bar move | whiff | guard break: half the transfer, no knockdown, no status |

**Hit.** The attacker's profile row gives the transfer (+100 per reflect) and the knockdown turns T: the victim
sits out T bars after the hit bar (vanilla was 2). T = 0 plays the victim's one-foot stagger, clip 0x7C (the
miss chain does not advance); T >= 1 plays the attacker's reaction clip fitted to T + 1 bars. Only a hit the row
arms (heavy, by default) sets `hit_flag_b`, which hands the next solo over (section 6). The vanilla autohit
group (last attacker 6, 7, 15) is not used.

**Profiles (plan 6; Phase C values 2026-11-20).** Generic (everyone without a row, alternate versions included):
kd 0/1, transfer 250/700. Hiro (8): rate 1.10, kd 0/1, 250/500; **Siphon** from both strengths: light 15% of the
victim's next 3 successful awards (at most 400), heavy 25% of the next 6 (at most 1,200), moved to Hiro. Hamm (20,
his own roster id since the candidate merge; before: Heat in costume 4/5): rate 0.95, kd 1/2, 300/850, no status
(his simplicity is his strength). Pinky (21): rate 0.95, kd 0/1, 150/400, **Curse** (light 10% for 8 judged bars,
at most 600, two Justs cleanse; heavy 25% for 16 bars, at most 1,500, four Justs). Pander (6): rate 0.90, kd 1/2,
350/850, **Gravity**: once the victim is up, its next 2 commands (light: mirrored; heavy: rotated 180 degrees with
the timing feedback hidden) are drawn transformed; the accepted input never changes; a CPU victim gets an extra slip
chance. Robo-Z Gold (11, missiles): rate 0.95, kd 1/2, 300/950. Robo-Z (1G) (38, beam): rate 0.95, kd 1/2, 400/850.
Pander and Robo-Z keep the hardest Mix commands and the strongest attacks (user, 2026-11-19), with tradeoffs since
2026-11-20: Pander recharges slowest and his strongest Gravity is shorter (was 1.00 and 3 commands); Robo-Z's two
versions split light and heavy power. Before 2026-11-20: Hiro 450/500 with no light Siphon, Hamm 0.85 and 200/600,
Robo-Z both 1.00 and 350/900. One
status per side, no stacking (explicit since 2026-11-21): the same family refreshes at equal or higher strength
(counters restarted), another family replaces it only when strictly stronger (a heavy over a light), so an unrelated
status of equal strength never wipes or cleanses the one in place; hits on a downed side whiff; statuses run through
solos and end at their own count or cap; RETRY and a new match clear them; only a Curse is purified. A diamond by the circles shows a status (gold Siphon,
violet Curse, green Gravity, orange drain, cyan copy).

**Phase D group 1 (spec Part X, built 2026-11-21).** Heat (0): rate 0.95, kd 0/1, 250/650; a landed hit **burns**
10 / 30 of the victim's meter, then a **drain**: the victim's meter gain loses 25% / 35% for 6 / 8 bars, counted
once the victim is up. Gas-O (22): rate 0.95, kd 0/1, 200/600, drain 40% (a Just keeps its full value) / 60% for
6 / 8 bars. Columbo (12): rate 1.20, kd 0/1, 150/500, **copy**: 20% / 30% of the victim's next 4 / 6 successful
awards are given to Columbo, at most 500 / 1,200; the victim keeps its points.

**Where the code is (2026-11-21).** The status rules (siphon, curse, gravity, drain, burn, copy) are not in the
Game Flow pool: each character with an effect carries an effect module in its own overlay, after its code and bss
in the side's load window, registered by its Setup routine (`combat_fx.h`, `decomp/combat_fx/combat_fx_module.c`,
`tools/combat/fx_modules.py`, notes/combat_rebalance_20261117/FX_MODULES.md). The module holds the character's
profile row; the pool keeps the effect-less rows (generic, Hamm, both Robo-Z, whose overlays are full) and calls the
module on a landed hit, on the victim's awards and meter gain, and at the end of each bar.

**P4 group A: forbidden-input traps (spec Part XI s52, amendment s8, built 2026-11-22).** A landed hit marks one
button that the victim must not press during its next commands. Strike (1): rate 0.90, kd 0/2, 250/750; Foot Trap
marks an arrow, 2 commands; Suppressing Fire knocks down for 2 turns with no status. Tsutomu (3): rate 1.20, kd 0/1,
200/600; Pop Quiz marks any button the mode reads, 2 commands; Bucket Prank 2 commands at the heavy penalty. Shorty
(5): rate 1.20, kd 0/1, 200/600; Candy Trap marks a face button, 2 commands, and a press also costs 10 meter; Cake
Crush 1 command. Burger Dog (32): rate 1.25, kd 0/1, 200/550; Grease Trap marks the mirror of an arrow the command
uses (deceptive, still marked), 2 commands; Burger Slam 1 command. Rules, built on the native parser (§2):
- The marked button is never one of the command's buttons, never R1/R2, and always one the victim's command mode
  reads (Normal 0xF06A, Mix 0xF0FA, Easy 0xF060). A command with no such button is not trapped and not counted, so
  no command becomes ambiguous or impossible.
- It is shown with the command, from the first frame the row shows it. Since 2026-11-22 (user: "inside the command
  bar, glowing a bright red, like how the attack balls glow") it is the button's own icon (the row's sprite) inside
  the bar, left of the command (just left of the bar when a 7-button command fills it), modulated bright red, with
  a red glow that outlines the icon itself (user, the same day: not a square): the icon's silhouette, measured from
  VRAM (`runtime/icon_masks.py`), grown by a diamond and drawn as additive 1-pixel rows behind it, an inner rim of 1
  pixel and an outer rim that breathes from 2 to 5 pixels on a 64-tick triangle wave, both brightening with it. A
  white-hot shine, a 4-pixel bright slice of the icon, sweeps across it once every 32 ticks. It turns dark grey
  without glow or shine once sprung. (Until then: left of the row's frame, on a red frame with a red slash through it.) Its place
  outside the command, its glow and halo set it apart from the required inputs.
- A press of it between the window's opening and the bar's judgement (beat 4 + the Good window) costs 120 points
  (light) or 200 (heavy), not below 0, and Shorty's 10 meter, once per command. The native step counter forgives
  up to two wrong buttons between correct steps, so one stray press does not by itself break the command.
- Counted per command shown once the victim is up again (solo rows included); the command already judged when the
  hit lands is skipped. A CPU victim's pad is never read; it springs an armed trap with a chance of (96 - level) /
  256, at least 8 / 256, at the middle of the bar.
- One status per side, as for the other families. The false 4th-beat cue half of Pop Quiz belongs to the timing-cue
  family (group C). Burger Dog dances as a roster slot (25/26); his module is accepted through the slot's bound
  character (`combat.c` `identity()`). Code: `combat_fx_module.c` (`trap_button`, `row`, `spring`, `draw`), `combat.c` `Combat_Row`,
  called by `match_frame.c` section E; tuning: `combat_tuning.json` (profiles, `status.trap`, `cpu.trap_slip`).

**P4 group B: command transformations (spec s42/s46/s49/s53, amendment s8, built 2026-11-22).** Status 7. A landed
hit transforms the victim's next commands once it is up. Frida (19): rate 1.00, kd 0/1, 250/650; Wet Paint: the
next command becomes the nearest other command of the victim's own list with as many buttons (fewest changed steps,
the final button kept when one exists); Wolf Hunt: two commands, up to one step further than the nearest. Comet (2)
and Sushi Boy (13): rate 1.00, kd 0/1, 250/650; Transmutation: the next command becomes any other command of the same
length; Transformation: two commands. Capoeira (10) and Chichi & Sally (14): rate 1.05, kd 0/1, 250/650; Alien
Transmission: the icons of the next two commands wobble (at most 3 pixels); Shrink Ray: the icons of the next two
commands are drawn at 3/4 size. Rules:
- A change of the accepted command is made where the game chooses it: `Command_SelectNext` asks `Combat_Pick`
  (`combat.c`), which asks the attacker's module (`pick`). The row, the pad judge (its forward count against
  `command_len`) and the CPU all read the new command from its first frame, before its input window opens. It is
  always a real command of the victim's own table (no invented sequence) and a normal one-bar move (1..42 but the
  two-bar 4, 10, 16, 22, 30, 36, 40, 42); specials and two-bar moves are offered unchanged and not counted.
- The changed command is marked: violet cards behind every icon (Comet), paint-orange cards behind the changed icons
  (Frida). Presentation kinds change only the drawing; the input is the offered command's.
- Counted per command offered while the victim is up (solo rows included); a CPU victim slips with 15% / 30% per bar
  on a transformed command, as under Gravity. One status per side (another family replaces it only when stronger).
  (Until the P4 space round, 2026-11-22, `match_frame.c` restored `steps_entered` after `Combat_Row`, which undid
  this slip every frame: in play a CPU victim never slipped on a transformed command. Fixed with the Gravity move
  below.)
- Code: `combat_fx_module.c` (`pick`, `distance`, `row`, `splice`), `combat.c` `Combat_Pick` and `Combat_Row` (now
  called right after the row is drawn, with the row's first packet), `command_select.c`; tuning: profiles' `transform`
  and `commands`, `status.transform`, `cpu.transform_slip_pct`.

**P4 group C: visual and timing interference (spec s41/s45/s50/s51, amendment s8 group C, built 2026-11-22).**
Status 8. A landed hit disturbs the drawing of the victim's next commands once it is up; the command, its input, the
judge and the music are never changed, and the real icons and the real 4th-beat cue always stay readable.
Kitty-N (7) and Michael Doi (15): rate 1.10, kd 0/2, 250/700; Dazzle: a dim pink afterimage of every icon of the
next three commands drifts 2 to 9 pixels beside it, behind the real icon; Claw Drop: a two-turn knockdown and no
lingering status. Kelly (4) and McLoad (16): rate 1.15, kd 0/1, 200/600; False Alarm: for the next two commands a
hollow red ring pulses on the 4th-beat box halfway between beats 3 and 4; Sonic Shock: two commands with pulses
between beats 2 and 3 and between 3 and 4, the row shaking by 2 pixels during each. Bi-O (9): rate 1.00, kd 0/1,
250/650; Blood Veil: a translucent blood splat (a band over the lower part, a drop and a drip) over one earlier icon
of the next three commands; Infection: four commands, two splats when the command has three buttons or more. Rules:
- The false pulse is marked by its shape: a 2-pixel outline around the box, never the box's own filled red bounce,
  and never on a beat (spec s52: a false fourth-beat prompt must not rely on colour alone). Tsutomu's Pop Quiz (light
  trap) adds the same pulse to its trapped commands (profile `false_cue`).
- Blood never covers the final button (the first icon) and never a whole icon: it is drawn half-blended over the
  icon's lower part, with the icon's own texture page restored after it. Every Just takes one command off Bi-O's
  count (spec s51: "consecutive Just commands gradually help remove the effect").
- Counted per command shown once the victim is up (solo rows included), as the trap counts them: the command on the
  row when the hit lands has been judged and is skipped. A CPU victim slips with 10% / 20% per bar
  (`cpu.interfere_slip_pct`).
- Code: `combat_fx_module.c` (the interference `row`, `points`, `pulse`, `false_cues`, `over`); no pool hook was
  added (it runs on `Combat_Row`); the status diamond is gold. Tuning: profiles' `interfere` and `commands`,
  `status.interfere`, `cpu.interfere_slip_pct`, Tsutomu's `false_cue`.

**1st Groove versions (amendment s9, 2026-11-22).** Each 1G version gets its attack from its own Jammer:
- Strike (1G) 24, Kelly (1G) 33 and Hiro (1G) 35 have the same attack concept as their BAG2 versions (feet shot,
  noise cue, spotlight) and share those profiles; their modules go into their own overlays.
- Heat (1G) 23 (a large flame falls): Flame Drop burns 20 / 30 meter at once, then -15% / -25% meter gain for 6 / 8
  bars (Heat 2G's spiral: burn 10 / 30, then -25% / -35%).
- Shorty (1G) 34 (candy, no cake): Candy Trap on both strengths, the heavy a 1-turn knockdown and two trapped
  commands.
- Kitty-N (1G) 36 (a pink boomerang of light, no claw): Dazzle on both strengths (3 / 4 commands), the heavy a
  1-turn knockdown.
- Capoeira (1G) 37 (an energy wave, no shrink ray): Alien Transmission on both strengths (2 / 3 commands).
- Robo-Z (1G) 38 keeps its Power row; Hustle Kong stays standard (amendment).
A roster version dances as slot 25/26; `Combat_Reset`'s identity check reads its bound id (`g_Roster`), so its
own module is accepted.

**Gravity's row moved into Pander's module (P4 space round, 2026-11-22).** Until then `match_frame.c` drew a
transformed copy of the command (`gravity_row`), zeroed `steps_entered` for the draw and restored it after
`Combat_Row`; `match_setup.c` added Gravity's CPU slip. Now the row is drawn from the offered command and Pander's
module rewrites the drawn packets in its `row` hook: level 1 reverses the icons' x positions, level 2 also gives
every arrow its opposite's texture, and the entered-step shading is dropped. Its CPU slip moved there too
(`cpu_slip`). `match_frame.c` still hides level 2's timing feedback for the draw. Same picture and rules; 252 pool
bytes freed, and the restore that undid every module's CPU slip is gone.

**Heavy ready: JAMMER R1 glows (user, 2026-11-22).** While a side's stock holds both circles (a heavy can be
launched), its JAMMER hint and binding glow bright blue and breathe: a smooth sine of about 1.6 s brightens and dims
the letters while an additive halo of the same glyphs grows from 1.0x to 1.25x and back, brightest at its widest
("make the glow animated", user, 2026-11-22; first built with the stock circles' stepped 0,1,2,3,2,1 pulse), and a
7-texel additive shine runs across the letters about twice a second. The hint's drawing moved from `timing_display.c` `action_label` to `meter_hud.c`
`Meter_HintLabel` (the HUD unit's slots were full); PARRY and DODGE are drawn as before.

**CPU.** Launches on (1 + full circles) in 32 per shared bar, doubled when trailing by more than half the
comeback deficit, never at a downed opponent; heavy with probability level/128, doubled while the opponent owns
more lamps of the groove bar (a heavy knocks one; 2026-11-19); against a heavy, a CPU that would answer with R1
answers with R2 instead with probability level/128, chosen independently of its own timing roll (2026-11-20: until
then only after a Good roll), so a Good answer is a Block and a Dodge still needs a Just roll
(`test_combat_rules.CpuDefence`). CPU sides earn meter, groove points and lamps by the same rules as players.

**Meter display (2026-11-20 changes).** The orbs, the collecting dancer's glow and the cue shapes draw on HUD
ordering slot 4, behind the command row (slot 3); the liquid stays on slot 0. The glow is centred on the dancer's
projected chest horizontally and halfway between head and feet vertically; the flame wisps around it were
removed (user: they looked spiky). Two full circles play the soft rising chime 0x04 at volume 64, not the
finisher flash 0x0F (it stacked with real finishers and attack launches). The green Gravity band shows only
while the victim's command row is on screen (not after the match ends or outside its section turn).

**Hints against a heavy (2026-11-19).** PARRY stays shown: a heavy beats a Good R1 (Counter) but not a Just
one (Reflect). An orange band behind the DODGE hint warns that the attack is heavy.

**Command level from groove points (Phase 3, plan 10.2, 2026-11-19).** Outside Practice, the level that picks
the offered commands no longer follows the score. Every completed move earns groove points (Good 2, Just 3, a
two-bar move 4 more; a miss costs 1, not below 0; attacks, defences and stolen points give none), and the
level is the count of {16, 32, 48, 64} x N / 256 reached (N = scoring beats, as the native score table). It
never falls, so theft and curses no longer lock a player out of harder commands. Score still decides the
winner, Fever, hype and the panel colours. Classic and Practice keep the score level. Code: `combat.c`
`Combat_OnAward` (the points, `CombatSide.progress`) and `match_flow.c` `Tier_Update` (the level).

**Groove bar (2026-11-19, user decisions: owned lamps + weighted draw; words worth 1/2/3, 2/3/4 since
2026-11-21; once per song, never super early; a heavy knocks a lamp).** The retail lottery (§9) is replaced under
REBALANCE; Classic runs it unchanged.

- **Lighting.** One shared bar of 9 lamps that starts empty. COOL lights 2 lamps, CHILLIN' 3, FREEZE 4 (1/2/3
  until 2026-11-21), so one streak that reaches FREEZE fills the bar, in the
  player's colour, like the score panels: P1 red, P2 blue (the HUD's own lamp palettes, chosen by
  owner instead of column). Each word fills its own column bottom-up first, as on the retail meter (COOL the left
  column, CHILLIN' the middle, FREEZE the right), then the lowest empty lamp; the word's letters fly to the lamp
  it lights (the retail flight, aimed by the column counts the bar keeps). The newest lamp pops in from twice
  its size.
- **Contest.** A word that finds the bar full repaints the opponent's oldest lamp(s) to its own colour.
- **Heavy hit.** A heavy that lands (Combat_Resolve CB_HIT) turns the victim's newest lamp off. Light hits do
  nothing, and nothing changes once the draw has started.
- **The draw.** The bar blinks. The draw opens when the bar holds `open_lamps` (5) lit lamps (the data byte
  `CE_GrooveOpenLamps`; 9 = a full bar, 10 = never, for measuring), the newest lamp has settled, the song has
  passed `earliest_q8` / 256 of its beats (102 = 40%) and `left_beats` (48) or more beats are left, so the
  roulette, the wait for a shared section and all 8 double bars fit in the song. Five lamps take two words, from
  one player or both. Until 2026-11-21 a bar of `deadline_lamps` (3) or more also opened it from `deadline_q8` /
  256 (65%), which made a draw near-certain; the user's amendment (2026-11-21: more often than vanilla, never
  certain, a song may end without one) turned that shortcut off (`deadline_lamps` 0), and the values, `open_lamps`
  and `left_beats` were chosen by replaying 19 measured runs' streaks under each rule
  (notes/combat_rebalance_20261117/LOTTERY.md: 63% of runs draw). A highlight hops over
  the lit lamps, slowing down (4 frames a step at first, up to 10), and stops on one: its owner wins. Each step
  plays the game's own menu cursor click (sound 0x18) at about half volume, the stop the menu's decide sound
  (0x17), so the roulette sounds like the game's menus and stays under the music. Each lit lamp is one ticket
  (`rand() % 9`, drawn again on an empty lamp), so owning 6 of 9 lamps gives a 2-in-3 chance. The winner's lamp
  stays enlarged until the stage takes the prize.
- **The prize.** The winner's bit goes through the native chain unchanged (`g_LampMatchPlayers`, hype voice,
  stage event and campaign route, the 8 double bars), once per song. The bar then shrinks away in its own colours
  (16 frames); the retail fly-off would draw all nine lamps in the column colours, lit or not.

Tuning: `combat_tuning.json` `groove` (values, open_lamps, earliest_q8, left_beats, deadline, palettes and tints, step_frames, sfx ids and
volumes). Code: `lamp_meter.c` (`groove_frame`, `next_lamp`, `groove_light`, `draw_bar`, `groove_draw`,
since 2026-11-25 `Groove_OddsP1` and `Groove_Latch` in `decomp/timing_display/timing_display.c` for pool space; the lamp knock and the CPU lamp preference were removed that day).

## 12. Open items

- Runtime confirmation in DuckStation of the scoring formulas and the attack
  outcomes; all of §3–§8 is static.
- `MatchSide` +0x24 (`timer_0x24`) has no reader in Game Flow or the main
  executable; it is probably read by a stage or character overlay.
- Who sets `g_LampMatchPlayers` to −1 (§9: the stage overlay). The effect routines behind
  `Actor_StartEffect` are named but not decompiled (visual only).
- `Actor_RequestClip` (`80027B10`, 1374 instructions) remains a verified excerpt,
  not a full reconstruction; it belongs to the animation system.
