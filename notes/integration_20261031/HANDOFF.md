# Combined Gas-O, Random Select and command-bar candidate

Completed: all three source scopes are integrated, the required candidate
build and combined regressions passed, and the exact candidate is running in
shared DuckStation at normal speed. Source integration is secured by `a7b1c01`;
the sealed migration handoff is `SEALED_BATCH.json` and the shared registry's
`combined-candidate-20261031` record. No merge, build or runtime work remains
pending for this integration request.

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

The required `python tools/ce_build.py build --experiment community` passed all
94 mandatory compatibility tests and the Frida/Hamm/Gas-O BAG1 checks. BIN
SHA256 is `9dce28976a1fcf1aa90a024b86ee415676a27d80b149da0f3c6c82e1b9b1d2d7`.
It is byte-identical to the completed Gas-O jar test image and Claude's latest
candidate. The wrapper verified the existing OneDrive local copy. Timing ELF
SHA256 remains `c58f73007e0850442d75191149b3adf90f5614638eadc1e7ca231164b1e791eb`.
Additional executed tests: timing MIPS/GPU packets 33/33, rival pool 14/14,
Gas-O overlay 24/24. Build/test logs and receipts are retained here.

Fresh command-bar validation passed on this exact candidate: ordinary Normal,
Easy and Mix campaigns, two-human Normal/Mix, Practice, and Gas-O P1 versus a
native human P2 using Normal/Easy. The offline verifier checked 1,390 native GPU
rows, including both human HUDs, native-clock widths, shade pulses, bounded
centered bounce, JUST precedence and Mix bypass. Each route compared 7,314
immutable loaded bytes against candidate. Real input earned native JUST and
+330 points; a missed command earned no additional points. Evidence is in
`guidance/packet_verification.json` and each route's verified JSON.

Five fresh native/Gas-O campaign selections generated five different seeds and
valid routes, preserving fixed bosses, no repeats and the saved clone rule.
Their assigned first opponents matched node zero. These route/assignment
observations are in `random_runtime.json`; they do not constitute a statistical
uniformity proof. The targeted rival tests exercise the compiled algorithm.
`gaso_campaign_loaded.json` separately confirms actual instantiated actors
Gas-O 22 and Michael Doi 15, ordinary game type 1, debug marker 0, and dance
phase 1 on native stage 7. Its screenshot shows both dancers and correct HUD
names. The early loading screenshots caught the black transition and are not
used as visual proof of the loading-screen artwork.

Fresh jar validation passed on the built candidate, without gameplay RAM
writes: Debug Stage Select, P1 Gas-O CPU 80, default costume, native-level
Comet, Gas-O stage. The attack began at beat 41; Comet played clip 70 at
captured frames 71..378 (308 samples), with recovery 2 -> 1 -> 0, then resumed
clip 6 at frame 379. Screenshots at 200 and 450 show the choking pose inside
the jar, then normal dancing with the jar gone. The stage selector screenshot
also confirms the supplied preview picture. `gaso/fixes/combined_choke_0.json`
contains the frame evidence. An earlier fresh match with P2 CPU 0 completed
without throwing a jar; that inconclusive attempt is retained in
`gaso_no_attack_attempt.log`, not counted as an attack pass.

The CPU match continued through its native end and left gameplay automatically
to transition state 33. Final scores were 32,010 / 19,890. `gaso/result_tail.json`
records the dance/result/transition sequence. `gaso/anchors.json` records 402
samples of BOTH dancers' permanent/spawn anchors and exercised clip IDs through
ordinary moves, finishers, attack, the jar pose and recovery. The ranges and
clips are summarized in `gaso/anchor_summary.json`; this is recorded coverage,
not a claim that every animation, costume or clamp boundary was exercised.

Fresh Retry validation passed on Gas-O's stage with P1 CPU 80, restarting at
intro tick 200 during Ready/Go. The retried fly-in restarted and completed. Of
612 distinct pre-beat clocks compared, 609 matched the original camera within
two units. The three differing clocks are at the Retry press and clock reset
(43, 0, 1), consistent with the earlier per-port observations. Full frame logs
are in `notes/gaso_port/runtime/retry/runs/combined_20261031_early200.json`;
`retry_summary.json` records the exact candidate hash and comparison.
The shared emulator 2346, PID 7476, is allocated to this integration by the
user's request. Private 2347/2348 were queried read-only and reported no running
system. The persistent card remains BAG2_build/memorycards/BAG2CE.mcd.

The first guidance capture was rejected by the integration harness because it
began at the end of a bar and recorded only two P1 samples before its two-bar
stop. The harness now observes three bar boundaries on single-player routes
and four on two-player routes, while retaining the twenty-sample minimum.
`guidance_attempt1/` and its log preserve that incomplete attempt. No gameplay
assertion or compatibility gate was weakened, and no disc change was needed.

The first Gas-O two-player identity assertion ran immediately when state 19
was entered, before the stage loader initialized 8008A318. The authoritative
queued identity at linked 8005FB90 was already 22. The assertion now checks
that queued identity before capture; the completed capture checks loaded code
and records initialized identities as well. This was a harness timing error.

## Coverage limits and retained work

This integration preserves the completed scopes and their existing limitations.
Gas-O's alternate costume, Gas-O as P2, pair victims, every roster pairing,
Practice Retry, endings and original PlayStation hardware were not newly tested.
Gas-O/Pinky Dance View eligibility remains the port handoff's documented open
item. No claim of comprehensive port validation is made. Older unrelated dirty
worktrees and historical untracked research artifacts remain preserved.

No publication or push was performed. Candidate remains the latest playable
entry point. The wrapper checked the local OneDrive ROM copy; cloud upload is
not independently verified. The persistent card was never reset or replaced.

## Final candidate state

`FINAL.json` confirms the mounted path
`C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue`, ordinary one-player
gameplay with Normal commands, P1 human / P2 CPU, debug marker zero, running
at speed 1 with empty native taints. The final recheck compared all 7,314
immutable guidance bytes again after the final cold boot reached dancing.
The dedicated card contains BASLUS-01159 and its SHA256 remains exactly the
pre-test value `ef9334a26d9042e28c3243e500c73f6ce08df8b2a365c35e6dac7f398189bac9`.
`BUILD.json` and `PORT_COMPATIBILITY.json` here are copies of the successful
candidate receipts. `final_candidate.png` shows the final playable state.
