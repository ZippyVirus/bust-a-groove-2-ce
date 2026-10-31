# Combined Gas-O, Random Select and command-bar candidate

The user requested integration of the three completed sessions on 2026-10-31.
Integration owner: Codex. Local integration, scoped commits, canonical Studio
reconciliation, candidate rebuild and combined regressions are authorized.
Publication and pushing are outside this handoff.

## Completion evidence and source ownership

- Gas-O: `ad1a5f8`, `ff36e10`, `4c6982c` (Retry), `7d3900d` / `8edb935`
  (BAG1 jar pose). The Claude session's explicit final response at
  2026-10-31T20:06:43Z reports completion, lists uncommitted notes/runtime
  follow-ups and the supplied ignored stage image, and releases private
  emulators 2347/2348. Its earlier 2026-10-30T23:45:14Z final response records
  the completed runtime jar and Retry checks. `notes/gaso_port/PORTING_LOG.md`
  carries the evidence and outstanding coverage limits.
- Random Select: `647e1b5`; Claude final response
  2026-10-30T19:51:39Z. `notes/CHARACTER_POOL.md` records the rule, statistical
  scope, eight candidate cold boots, and first-opponent checks.
- Command-bar guidance: `957cf57`, integrated by `d3212c9`, `3779746`,
  `eda54bd`, `9b0b574`, `046081b`. Completed sealed batch
  `four-beat-20261030`; `notes/four_beat_guidance_20261030/HANDOFF.md` records
  both-side validation, Normal/Easy/Mix, Practice and native input judgments.

All three source histories are already ancestors of the canonical checkout.
No textual merge or replacement of another client's branch is necessary.
Remaining Gas-O documentation, runtime helpers, evidence and supplied assets
are secured in a scoped integration commit. Unrelated historical untracked
artifacts and old worktrees are preserved.

## Canonical Studio reconciliation

`studio_review.py` ran under the shared OS ghidra lock, explicitly targeting
http://127.0.0.1:8080/, PID 35124, project BAG2CE_Studio. The re-export exactly
matches the supplied disk export, with no component, locator or baseline
replacement. It verifies the current C input receipt and timing import receipt.
The final export SHA256 is
`ff69a30ad0686dfb420e772152a79de533b34c2d89f0ba598cd49cac8f829915`,
also the digest recorded by the completed guidance handoff. Game Flow guidance
bytes are unchanged. The five source/receipt-related component deltas relative
to the previous committed export are listed in `studio_review.json`.

Gas-O's supplied stage picture SHA256 is
`2bb1b08ff109c47c36366accfb6c0d0e62be69311499ea9e103e3bd932e73cc4`.
His BAG2-lettered select name is retained alongside it. Both ignored inputs are
explicitly added to Git so the combined candidate can be reproduced locally.

## Combined validation

Pending the rebuilt candidate and fresh combined runtime checks. Existing
individual test reports above are provenance, not a substitute for this step.
The shared emulator 2346, PID 7476, is allocated to this integration by the
user's request. Private 2347/2348 were queried read-only and reported no running
system. The persistent card remains BAG2_build/memorycards/BAG2CE.mcd.
