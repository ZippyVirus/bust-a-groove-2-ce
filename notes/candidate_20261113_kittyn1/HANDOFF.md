# Candidate 2026-11-13 (2): Kitty-N (1G) on top of Hiro (1G) and the parry reflect

User request (2026-11-13): port Kitty-N from BAG1 (both songs, the supplied stage picture), then "When complete, build new
build with Hiro 1G merges to candidate".

## What went in (local `candidate-20261110`, worktree `C:/workspace/candidate-build-20261112`)

| Commit | What |
|---|---|
| a5097eb (`claude/kittyn1-port-20261113`) | Kitty-N (1G) port as tested in its worktree (`notes/kittyn1_port/HANDOFF.md`) |
| 40a16fe | `--no-ff` merge onto 28f13f4 (parry reflect record; Hiro (1G) since a5dc7ba), clean |
| integration commit | Studio export, timing/SOUNDTRACK receipts, this record |

## Studio (canonical, shared), `integrate.py` (this folder) under `multi_llm.py run --resource ghidra`

- `check`: live Studio equalled HEAD's `edits.json` (no component differed).
- `apply`: `timing_display.py --apply` (titles 193 BUST A GROOVE / 195 AOZORA NO KNIFE, Game Flow 1086 bytes),
  `kittyn1_studio.py --apply` (Main Executable 4 bytes: durations 80048E32/E36 = 151/152, levels 80048F31/F33 =
  229/255; CE Options Menus 73 bytes: SOUNDTRACK pages C with KITTY-N (1G), bit 4), saved, exported.
- `ce_c.py build` (BAG2CE_SCRIPT_ROOT = primary): `SelectCursors_Setup` re-imported, RANDOM stage slot `li` 21 -> 22
  (Character Select +0x750/+0x960); its trailing plain build failed by profile (expected), then `integrate.py restore`.

Final `edits.json` v HEAD of the merge: CE Options Menus 73, Character Select 2, Game Flow 1086, Main Executable 4 bytes.

## Build

`ce_build.py build --experiment community` -> `BAG2_build/candidate` (primary's, through the junction).
BIN sha256 `83c21997906d9aba8ced0d01c6fed26cba4d170c483e86b0939da717e222fbaa`, 295,473 sectors (previous candidate
c9e80840..., 273,166: +22,307, nearly all BUST2E21 grown for her two songs; 74 min = 333,000). Port gate **639 tests
OK**. Log `build.log`. Image written 15:16, gate done 15:23.

## Runtime (cold boots of this image, private DuckStation `ds_kittyn1`, MCP 2382, private card copy)

Logs in the port worktree: `C:/workspace/kittyn1-port-20261113/notes/kittyn1_port/runtime/candidate/`.

| Check | Result |
|---|---|
| Kitty-N (1G) Debug Stage Select, stage 23, track 193, USA chart (870) | PASS |
| SOUNDTRACK KITTY-N (1G) = JP: track 195, chart 801DB238, first beat 1065 | PASS |
| ONE PLAYER as P1; VS as P2; as the campaign CPU | PASS |
| Whole match, P1 CPU 80, stage 23: to the end and out, 28 clips incl. attack 74 | PASS |
| Hiro (1G) control: Debug Stage Select stage 22 track 206; ONE PLAYER | PASS |

## Note for the integration owner

After this build another session started editing this worktree (15:27..15:32: `native_tables.py`, `relayout.py`,
`roster.py`, `check_port_compatibility.py`, `kitty_claw_visibility.py` + test, untracked `victim_framing.py` + test).
Those are not part of this candidate image, its gate or this commit, and were left untouched.

## Not done / not verified

Not pushed, not published, not merged to main. Open items of the port: `notes/kittyn1_port/HANDOFF.md` (nobody
listened to the songs; second costume, landed boomerang v BAG1, hype/Fever, ending, Dance View, widescreen, hardware).
