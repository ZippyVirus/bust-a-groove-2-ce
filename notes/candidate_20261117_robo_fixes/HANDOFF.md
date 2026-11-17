# Candidate 2026-11-17: Robo-Z report fixes

User: "Integrate now" (after the fixes in `notes/robo_stage_fixes_20261116/HANDOFF.md`, branch
`claude/robo-stage-fixes-20261116` 0290bd9 + 030c7f7).

`candidate-20261110` fast-forwarded f861399 -> 030c7f7. Uncommitted generated files in this worktree left alone.

## Studio (`integrate.py`, under `multi_llm.py run --resource ghidra`)

- `check`: live Studio == HEAD's edits.json (`check.log`).
- `expect`: `stage_bonus_bridge.py --offline` + `robo1_studio.py --offline` -> `expected.json`: 4 components
  (Frida - Stage, Hamm - Stage, Robo-Z Gold, Main Executable), 544 bytes (`expect.log`).
- `apply` (`apply.log`): the bonus-bridge word went into Frida's and Hamm's stages; Robo-Z Gold's request was refused
  ("Overlapping edits": the 2026-11-17 two-giant edits overwrite parts of the 2026-11-15 regions in one plan) before any
  write. Fix: `robo1_studio.merged()` sends each component's changes as non-overlapping runs (first old byte, last new
  byte). Rerun with `SKIP_BONUS=1` (`apply2.log`): Robo-Z Gold + Main Executable saved, export == expected, nothing
  restored.

## Build

`ce_build.py build --experiment community` -> `BAG2_build/candidate`, copied to OneDrive (SHA256 verified). BIN sha256
`F46DFB831F1A2C9985E72CB40FE7DF8287FD7087B8EA139BDA77D91B1E62ED50` (identical to the verified test image
`BAG2_build/tests/robo-stage-fixes`), gate OK, BAG1 compatibility checks passed for all 12 ports (`build.log`).

## Cold boots of this image (own DuckStation `C:/workspace/ds_robo_giant`, MCP 2412)

Logs in the fix worktree: `notes/robo_stage_fixes_20261116/runtime/cand/`.

| Case | Result |
|---|---|
| VS Robo-Z Gold v Robo-Z (1G), stage 11 (two giants, 40 s sample) | PASS |
| VS Heat v Robo-Z (1G) / Robo-Z (1G) v Heat, stage 11 (one giant) | PASS |
| ONE PLAYER as Robo-Z (1G) (gcamp) | PASS |
| VS Heat v Comet, stage 0 (native control) | PASS |
| VS Robo-Z Gold v Robo-Z (1G), stage 25 (BAG1 Robo stage, two giants) | PASS |
| Lottery on Heat (1G)'s stage with a native match's leftover event-shot bytes: no event shot, eight measures | PASS |
| Select screen: P1 Robo-Z (1G) shows ROBO-Z + 1st Groove, P2 ROBO-Z GOLD (`cand/cand_css_vs.png`) | PASS |
| Fever on Heat (1G)'s stage: camera target follows the winner (`fever/heat1cand.json`) | PASS |

Not run on this image: parry loop in a live match (overlay emulation test only), Frida's / Hamm's Fever (they do not
carry the Fever wrapper: camera.c is receipt-hashed, needs a Studio C import), two giants in Debug Stage Select +
RETRY, Gold v Gold, widescreen. Nothing pushed or published.
