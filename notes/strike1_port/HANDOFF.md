# Strike (BAG1) and his stage: handoff, 2026-11-02

Native id 24 on BAG2 Strike, picked as Strike's variants 03/04, with his prison stage (id 18) at ring slot 5 and the
Japanese song, model and overlay by user request. Started by a Claude client that ran out of usage; finished by
another on the same checkout (`gaso-port`). **Committed in 768d5f0 (not pushed). Not published. `candidate` has had him since 2026-11-03, built with the capacity restructure (160a567).**

Details: `PORTING_LOG.md`, `OVERLAY.md`, `STAGE.md` (s10: the bug), `ROW_AUDIT.md`.

## State

| Item | Status |
|---|---|
| Latest image with him | `BAG2_build/tests/strike1/BAG2CE_USA.cue`, sha256 `af17ab3d748085e0...`, gate passed (284 tests) |
| `BAG2_build/candidate` | Built 2026-11-03 with the capacity restructure, sha256 `0c716ce2...1700`, gate 299 OK; `notes/character_capacity/HANDOFF.md` |
| Canonical Studio | Edits applied, saved and exported to `patches/ghidra/edits.json` |
| `workspace.json` | Three components retired (`strike1_studio.RETIRED`). The file is generated and not in Git, so another machine must run the same retirement |
| Git | 768d5f0 on `gaso-port`, not pushed. Left out on purpose: another client's work (`.codex/`, `tools/duckstation_window_identity/`, `tools/duckstation_http.py`, `tools/test_duckstation_http.py`, the `.gitignore` line, the identity paragraph in `docs/MULTI_LLM_WORKFLOW.md`), Heat's re-run `select1p_results.json`/`vs_results.json`, and this port's build logs |

## What changed for other content

These are behaviour-preserving by construction (identical bytes), and the first group ran:

- Rows 161/162 now read 89/90 (Capoeira costume 2), 152/154/158 read 151/153/157 (P2 models of Hustle Kong, McLoad, Sushi Boy).
- Rows 500, 410, 468 read 499, 320, 409 (ending tables). **Static evidence only:** no ending was run.
- Capoeira's variant 02 now requires the Costume 1 components, since its own were retired.
- Stage ring is 19 slots; Gas-O's host values moved to the data area; FeverClipCount and CharDrawParam moved homes.

## Runtime results

Cold boots, real pad input, task DuckStation 2353, private card copy. The level byte (final build) came after most of these;
it changes one byte of the executable. On the final image: `vs`, `debug`, `select1p`.

| Check | Result | Evidence |
|---|---|---|
| Select: Strike 01..04, L1/R1 wrap, 1st Groove label; commit as id 24 | pass, 9/9 | `runtime/select1p_results.json` |
| Campaign load as Strike 03, flask drink before the first beat | pass, looked at | `runtime/shots/select1p_*` |
| VS: BAG2 Strike v BAG1 Strike, stage ring, slot 5, track 17, past the VS loading stack | pass, 8/8 | `runtime/vs_results.json` |
| Debug: Strike 04 v CPU Strike 03 on stage 18 | pass, 4/4 | `runtime/debug_results.json` |
| Stage against BAG1: prison geometry, lights, hype 1 green, hype 2 red, smoke | looked at, same | `runtime/shots/debug_opening_sheet.png`, `runtime/bag1_jp/match_sheet.png`, `att_sheet.png` |
| Attack against BAG1, frame by frame | looked at, same | `OVERLAY.md` s4 |
| Full match on stage 18, P1 CPU 80, anchors: P1 dx -396..485, dz -342..463; rival dx -505..416, dz -645..781; spawns +-784 | ran to Fever, result clips and exit. P1's score was written to 40000 to force Fever | `runtime/moves/s04_stage18_cpu80_*` |
| Full campaign match as Strike 03, P1 CPU 80, anchors dx -222..210, dz -454..266; he won and stage 2 loaded | pass (no score write) | `runtime/moves/s03_campaign_cpu80_*` |
| Fever on stage 18: track 22, chart 113 / 895 / 32 beats | pass, score written to reach it | `runtime/fever/stage18*` |
| His Fever voices: 0x260A (his bank) and common 0x1, 0x2, 0xB | pass | `runtime/fever/voices.json` |
| Retry mid-song and before the first beat | pass, 6/6 | `runtime/retry_results.json` |
| Rival in the campaign: pool = him only, route 24, his stage, match runs | pass, 6/6 | `runtime/pool/rival_results.json` |
| Pool editor: entries, toggles bit 25 only, wrap, exit | pass | `runtime/pool/editor_results.json` |
| Repeat Rivals off: BAG2 and BAG1 Strike never on one path | 0 clashes, but he appeared in **0 of 3** runs, so this says little; unit test over 60 campaigns passes (`test_rival_pool`) | `runtime/pool/repeat_results.json` |
| Natives on moved rows: Capoeira 02 (both sides), Sushi Boy, McLoad, Hustle Kong as P2 | pass, 4/4 | `runtime/rows_results.json` |
| Select regressions: Frida 1P, Practice, Dance View, pool, Debug, challenger, mirror | pass | `runtime/regress/` |

The largest anchor offset, rival dz 781 at beat 17, was during the clip 75 reaction to his attack, and the soft clamp pulled it
back. It was not compared with BAG1's own figure.

## Not tested

- **Nobody listened.** The song, its first note against the beat, his voices and the level byte (251 from RMS: his song is
  -3.67 dB against the native median, peak -0.13 dBFS, so check for clipping).
- Real hardware, 2 humans on real controllers, a lose shot on his stage, a dodge or counter of his attack.
- Endings: Pander's, Tsutomu's and the ending props' moved rows; his credits-only ending.
- Campaign past stage 2; his song's end and the result as a match on his own stage without a score write.
- Pause during a smoke burst; his stage in Practice and Dance View (the regressions used other stages).
- BAG1's exe-side stage sound swap (0x4100..0x4102 for some dancers' move sounds on his stage) is not ported.

## For the user to decide

- **Stage preview, updated 2026-11-05:** `tools/assets/strike1/stage_preview.png` now uses the user's supplied
  Strike's_stage_BAG.webp image, converted to PNG at its original500x320 size. The stage-picker generator
  makes the usual186x60 TIM. See notes/opening_neutral_20261105/HANDOFF.md for the combined candidate.
- **Select portrait:** 03/04 show BAG2 Strike's portrait, the family default. Heat got supplied art; Strike has none.
- **Campaign icon:** route 24 uses BAG2 Strike's icon, as Heat (BAG1)'s uses Heat's.

## Limits for the next port

No identical archive rows remain, the stage ring's name table is full at 19 slots, the save has no third 1st Groove bit (corrected 2026-11-02: entries 2..7 are saved in cleared[27], notes/character_capacity/DESIGN.md s5), and
the campaign icon room is full. `docs/PORTING_BAG1.md` lists these.
