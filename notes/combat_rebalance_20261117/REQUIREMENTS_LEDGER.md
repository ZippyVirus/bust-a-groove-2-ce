# Combat rebalance requirements ledger (2026-11-23)

Sources: the user's consolidated brief of 2026-11-23 (this ledger's section numbers follow it), the earlier
2026-11-23 amendment (attack impact, defence, DODGE, anti-notes, lottery, light Jammers), the attack-feedback request,
and the user's chat messages of the same day (no heavy "shing"; finisher invincibility and refunds).

Baseline: branch `experiment/combat-rebalance-phase1-20261118`, HEAD `3c36fd5` (pushed with the user's authorization
on 2026-11-22), plus uncommitted work in this worktree. Last image built: `BAG2_build/tests/combat-rebalance-p`
(SHA-256 1aefe8cf...bbd0, CRC32 7B9CE0D9; port gate 945, BAG1 compatibility checks passed). Newer source changes listed
below are not in an image yet unless a row says so.

Classes: **NEW** new or superseding requirement; **OPEN** previously requested, still unimplemented; **UNVERIFIED**
implemented but not sufficiently verified; **DONE** implemented and verified (evidence given); **OPTIONAL** a proposal,
not a commitment.

## 1-2. Knockdown

| Item | Class | State and evidence |
|---|---|---|
| Blanket one-turn light knockdown (amendment 2026-11-23) | withdrawn | Was built into image p (all light kd 1); the source is back to the per-character values from before (combat_tuning.json `_doc_profiles_20261123`). Image p's measurement batch still carries it. |
| Character-specific stagger / 1 / 2 turns from the whole attack package | NEW | Not started. Current values: kd light 0 for most, 1 for Hamm, Pander, Robo-Z, Robo-Z (1G); heavy 1, 2 for Strike, Kitty-N, Hamm, Pander, Robos. Needs the opportunity-denied measurement first. |
| Verify actual command opportunities denied (not `t + 1` bookkeeping) | NEW | Not measured. Tool: harness traces (offered commands per side around each hit). |

## 3. Status durations and lifecycle

| Item | Class | State |
|---|---|---|
| Counting unit, first opportunity, knockdown, solo, special/two-bar, refresh, cleanse, cleanup per status | NEW | Partly documented per family in FX_MODULES.md / BATTLE.md section 11; no single specification table yet. |
| Durations of Frida / Comet / Kelly / Capoeira effects usable | NEW | Not reviewed. |
| Same-family upgrade, different-family replacement, weak status cleansing a strong one | NEW | Current rule (single status, the newest hit replaces): to audit. |
| No stale status state or feedback timers across characters / matches | NEW | Combat_Reset clears CombatSide; module statics not yet audited (feedback timers do not exist yet). |

## 4. Forbidden inputs break combos

| Item | Class | State |
|---|---|---|
| A sprung trap resets the streak; the same command cannot restore it; lamps kept | NEW | **Source done, untested**: combat_fx_module.c spring() zeroes MatchSide.streak; the trap's points() zeroes it again after the judge counted a sprung command (match_judge.c D6e counts the streak before the score). |
| Penalty once per command; held / repeated presses | UNVERIFIED | Once-per-command flag existed (purify bit 1); new presses only (history bits). Unit tests exist for once-per-command; no runtime test of held presses. |
| Parser interaction, both players, CPU, Easy/Normal/Mix, two-bar, Just branches, heavy prep, transformations, window edges | OPEN | Unit-tested parts only (test_combat_rules Phase4Traps). |
| Integrated slashed anti-note, whole-command scope | UNVERIFIED | Built into image p (inline anti-note, slash, scope line); unit-tested packet layout; not yet seen in DuckStation. |

## 5-6. Defence table (user, 2026-11-23, supersedes the brief's guard crack / break)

| Item | Class | State |
|---|---|---|
| Just light / heavy pierces a Good Guard (R2 Good) and a Good Counter (R1 Good) as the attacker's own full hit; no multiplier | NEW | **Source done** (combat.c Combat_Resolve); defence matrix unit test (all 16 grade x defence combinations) passes; image s building. |
| Guard, unpierced: chip 100 (light) / 300 (heavy), refund 25 to the sender, heavy costs the guard 15 meter | NEW (values unsettled) | Source done; same tests. |
| Counter absorbs a heavy too (defender -400, +30 meter; light -250, +20; attacker -150 both) | NEW (values unsettled) | Source done (`counter_heavy_*`); same tests. A pierced Counter gives no meter and charges no penalty (it is a plain hit). |
| Just Dodge and Just Reflect beat every attack | NEW | Unchanged paths; tested. |
| Combo finisher counts as a Good Guard (chip; pierced by a Just attack); keeps dancing its move | NEW | Source done; replaces the earlier same-day finisher refunds and the Pose Guard. Tested in the matrix. |
| Every actual score reduction shakes the score; slight for chip / Counter / trap penalties | NEW | Source done: request 2 = the native shake begun 64 of 96 frames in (timing_display.c); hits keep the full shake. Matrix and trap tests assert it. Not yet seen in DuckStation. |
| Launch quality latched with the attack, through flight and reflects | NEW | Source done (CombatSide.flight bit 2); a reflected attack keeps its owner's strength and quality. |
| Guard crack / break formula; finisher refunds (50 % / 25 %) | superseded | Built into image q only; removed from source and tuning. |
| No extra % damage for Just launches; Just launch refund 15 kept | NEW | Kept as is. |

## 7. Economy and comeback

| Item | Class | State |
|---|---|---|
| Heavy recognition with face buttons; deliberate light vs failed heavy | OPEN | Combat_Intent rules exist (plan 7.1 B); no runtime test across modes. |
| Light vs heavy value per circle, equal budgets | UNVERIFIED | Model only (runtime/attack_model.py: heavy/light per circle 1.02-1.56 at CPU 100 before solo theft and status). |
| Comeback economy review | OPEN | comeback_report.py verifies the gain formula; no economy study. |

## 8. CPU defence and strategy

| Item | Class | State |
|---|---|---|
| Cause of near-invulnerable CPUs | DONE (analysis) | Retail answer chance (L + 60) / 200 with free Good answers; model in attack_model.py. |
| answer_add 20, Block chip 100 / 300 and heavy meter cost 15 | UNVERIFIED | In image p. First emulator sample (attack_batch.py label phaseA, 6 valid of 8 matches; attack_report.py classifying by the defender's own judged answer): 34 launches: 25 hit, 3 blocked, 2 dodged, 2 reflected, 4 whiffed (downed or finishing target). Against CPU 100, 12 incoming attacks: 5 answered (2 Reflect, 2 Dodge, 1 Block), 7 not answered (it danced its command) = 42% answered, model 60%. A first report showed no Dodges: the classifier told Block from Dodge by the attacker's meter, which its own dancing also raises on that frame (fixed). Sample too small to tune from; more runs needed, and the image carried the withdrawn light knockdown. Two runs invalid (boot assertion/timeout; Burger Dog id 32 missing from the harness's selection map). |
| No hidden information or future timing in CPU defence | OPEN | cpu_judge rolls its timing first, then its answer (it answers knowing an attack is incoming, which a player also sees; it does not know its own result before choosing since 2026-11-20). To document after the measurement. |
| Character-specific CPU attack strategy | OPEN | Today: launch chance per shared bar, heavy chance by level, doubled while behind on lamps. |

## 9. Light Jammers

| Item | Class | State |
|---|---|---|
| Distinct light presentation for every identity | OPEN | Inventory only (JAMMER_INVENTORY.md). Nothing built. 14 native overlays need reverse engineering; the Robo-Zs have 2 bytes free. |
| Strength latched per projectile | OPEN | Design in JAMMER_INVENTORY.md. |

## 10. Consequence feedback

| Item | Class | State |
|---|---|---|
| Per-family score / meter / command / impact feedback | OPEN | Design in ATTACK_FEEDBACK.md; nothing built. |
| DODGE band removed; DODGE glows warm for an incoming heavy | UNVERIFIED | In image p; not yet seen in DuckStation. |
| Counter's cyan floor arcs; no blue on defenders; centring under WIDESCREEN | DONE | Image n/o (3c36fd5), DuckStation captures guard_swirl_zoom.gif, aura_shots.png. |
| No heavy "shing" (0x0F) | NEW | **Source done**: Combat_Spend no longer plays it; unit test updated. |

## 11. Lottery

| Item | Class | State |
|---|---|---|
| About 40-50% of representative matches | OPEN | Old-trace replay: 2/3/4 lamps open 8 = 10/20, 1/2/3 open 6 = 9/20. Needs new traces under the final combat rules (image p traces are running but carry the withdrawn knockdown). |

## 12. Compatibility

| Item | Class | State |
|---|---|---|
| Retail Mix lists available alongside revised | OPEN | Not started. CLASSIC currently keeps the revised Mix lists (DESIGN_CHANGES.md says so). |

## 13-14. Solo routes, combat cards

| Item | Class | State |
|---|---|---|
| Standard / special solo routes | OPEN | After combat stabilises. |
| Flippable character combat cards | OPEN | After combat stabilises. |

## Optional

| Item | Class |
|---|---|
| Bi-O additional forbidden-command hazard | OPTIONAL (not adopted) |
| Extra % damage for Just launches | OPTIONAL (not adopted; guard crack/break first) |

## Chat requests, 2026-11-23

| Item | Class | State |
|---|---|---|
| No "shing" (finisher-flash sound 0x0F) on a heavy launch | NEW | Source done (combat.c Combat_Spend); unit test (test_spend) asserts no launch sound. In image q (building). |
| Finisher invincibility: Just heavy breaks through; Good heavy refunds 50%, Just light 25% | superseded | Built into image q; replaced the same day by the defence table (a finisher counts as a Good Guard). |
| Shrink Ray "way smaller" | NEW | Source done: icons drawn 10 x 6 (about half; was 16 x 10, about 3/4); unit test updated. In image q; not yet seen in DuckStation. |
