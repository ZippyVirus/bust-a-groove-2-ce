# Secret character unlocks: USA BAG2

Static audit, 2026-10-22. Source: original `extracted/USA/BUST2.BIN`, overlay 4,
and existing linked Ghidra decompilation. No game bytes, saves, or memory cards
were changed. No campaign playthrough was performed for this audit. Japanese
release behavior has not been checked.

## Clear rewards

`Campaign_RecordClearUnlocks` at **800968CC** runs after a campaign-ending win
at internal node **7, 12, or 16** (`GameFlow_FinishMatch`, 80096A94). Nodes 7 and
12 are Robo-Z endings; node 16 is the Pander ending. Reaching Pander is not
required for the clear reward.

| Character | Condition |
|---|---|
| Columbo (12) | Clear with Shorty (5). |
| Chichi & Sally (14) | Clear with Capoeira (10). |
| Robo-Z Gold (11) | At least six distinct clear flags among character IDs 0..11. |
| Pander (6) | At least eleven distinct clear flags among character IDs 0..11. |

The clear flags start at **8004F66F**, indexed by character ID. The routine sets
the current character's flag before counting. The exact comparisons are
`slti ...,6` at **80096A00** and `slti ...,11` at **80096A2C**, counting twelve
bytes. IDs 0..11 include the ten starting dancers, Pander, and Robo-Z. They
exclude all six alternate dancers (12..17). On ordinary progression, Robo-Z
therefore requires six of the ten starters, and Pander requires all ten
starters plus Robo-Z. Repeat clears do not increase the count. The routine
does not inspect Normal/Mix command selection, difficulty, score, or whether
the clear ended at Pander.

Unlock bytes: Pander **8004F667**, Robo-Z **8004F668**, Columbo **8004F669**,
Sushi Boy **8004F66A**, Chichi & Sally **8004F66B**, Michael Doi **8004F66C**,
McLoad **8004F66D**, Hustle Kong **8004F66E**. Character select consumes these
in `CharacterSelect_LoadUnlocks` at **800926B4**.

## The four route secrets

First clear a campaign on the relevant route. The clear routine sets
**8004F681 + route** regardless of the character used. On a subsequent campaign
on that route, reaching node **9** sets its state to **2** if that route's
secret is still locked. This explicitly requires the prior route-clear byte
in `GameFlow_FinishMatch` at **80096CDC..80096D48**.

| First opponent (stock routes) | Secret at fight five | Stage |
|---|---|---|
| Comet (route A) | McLoad | Kelly |
| Kitty-N (route B) | Sushi Boy | Comet |
| Hiro (route C) | Michael Doi | Kitty-N |
| Strike (route D) | Hustle Kong | Hiro |

For the usual Fever route, earn Fever Time in the first four fights. The
branch checks after fights three and five accumulate a no-Fever flag; the
first branch selects node 8 when that flag is clear. From node 8, the next
win advances to node 9, fight five. A separate branch flag can also force
this branch, so the literal implementation is not an independent counter
requiring exactly four Fever Times. The fourth fight's Fever matters to
the next branch, not to whether the secret appears at fight five.

Defeat the secret and finish the campaign. Merely winning the secret fight
does not set its unlock byte: the ending routine checks saved node-9 state
**8005FB81 >= 2** and writes the route's secret unlock. Any player character
can earn this reward. Taking a Robo-Z ending still qualifies.

The route-secret table **8009EC70** is `{16,13,15,17}`. Stock match preparation
uses the base-opponent-to-secret mapping at **8009EC74**. CE replaces that
lookup with the route-secret table to support randomized rivals, giving the
same result on stock routes. With random rivals enabled, the first-opponent
labels above no longer identify the route.

## Verification and conflicting internet instructions

`python notes/audit_character_unlocks.py` reads the retail archive and compares
the unlock, match-finish, and winner-decision functions with the CE Ghidra
baseline plus exported byte edits. All three match byte for byte. Its original
MIPS listings and table bytes are in `CHARACTER_UNLOCKS_DISASSEMBLY.txt`.
This verifies static code, not an emulator playthrough or card-save cycle.

Internet search preceded internal investigation. Published instructions conflict:

- https://gamefaqs.gamespot.com/ps/196847-bust-a-groove-2/faqs/10262
- https://gamefaqs.gamespot.com/ps/196847-bust-a-groove-2/faqs/4977
- https://gamefaqs.gamespot.com/ps/196847-bust-a-groove-2/cheats

Their claims about Mix mode, specific player characters for route secrets,
and Robo-Z/Pander clear counts should not override the USA executable's
explicit checks. Regional differences remain untested.

## Exact branch rules (follow-up audit)

There are two junction times: after the third win, and after the fifth win.
The latter has separate internal table entries for the bottom and middle rows.
The actual retail map coordinates at **80056A48** establish the directions:

| Junction node | Straight | Up |
|---|---|---|
| 2 (bottom, fight 3, y=149) | 3 (y=149) | 8 (y=120) |
| 4 (bottom, fight 5, y=149) | 5 (y=149) | 10 (y=120) |
| 9 (middle, fight 5, y=120) | 10 (y=120) | 13 (y=91) |

There is no downward branch. Losing does not choose a lower row; the finish
function either retries the current fight or leaves the campaign.

At the end of each won fight, `GameFlow_FinishMatch` sets a persistent
no-Fever flag (**8005FBBE**) if **8005FBB0 == 0**, and a persistent override flag
(**8005FBD8**) if the lamp/lottery sentinel **8005FBC5 < 0**. At a junction,
it takes the straight edge only if the override is zero AND the no-Fever
flag is nonzero. Otherwise it takes the up edge. Both flags reset there.
Thus the first junction considers wins 1..3; the second considers wins 4..5.
One non-Fever win in that interval is enough to prevent going up, unless
the override has also been set. One later Fever does not erase a prior miss.

The lottery/lamp connection: `LampMeter_Update` detects three equal column
heights and `LampMeter_UpdateMatchFinale` publishes the matching-side mask
to **8005FBC5** and **8005FBF4**. The stage-event interpreter writes -1 to
**8005FBC5** at **8002F6EC** / **8002FD68**, also enabling the bonus latch
in `Match_UpdateFrame`. The route test uses the sentinel without checking
which side received the lottery. Stage skip separately sets the same route
override flag in `GameFlow_Update`.

Once on the top row, wins at nodes 13,14,15 advance to 14,15,16, with no
further branch condition. Consequently reaching Pander requires the two
earlier upward branches; Fever on fights 6..8 is not a further requirement.
Node 15 is top-row Robo-Z; node 16 is Pander, drawn directly above him at
(414,62). The bottom and middle Robo-Z nodes (7,12) end the campaign.

These are static findings from original USA instructions and map data, not
new emulator tests. The internet's usual advice to obtain Fever in every
stage describes a sufficient route, but misses the lottery override and the
absence of later branch checks.
