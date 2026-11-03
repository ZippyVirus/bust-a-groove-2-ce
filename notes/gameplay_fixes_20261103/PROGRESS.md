# Gameplay fixes, 2026-11-03

Worktree: C:/workspace/gameplay-fixes-20261103. Canonical unrelated dirty work preserved.
Completed capacity source secured in 160a567, reconciled with gameplay checkpoint in 6e0aff8.
Shared Studio byte union was verified, not resolved by choosing a JSON side.
Primary DuckStation 2346 is explicitly authorized; PID7476 verified. No old states or card saves.

## Implemented and evidence

- Inactive finisher/knockdown bars suppress both CE guidance and native lead flash. Two-sided finisher packets passed cold boots in Debug and ordinary campaign loading passed. Real R1 attacks on Pinky produced native attack knockdowns with command0/recovery2. More full regression coverage remains.
- L1 and R2 default to Dodge; explicit nonzero saved bindings retain their semantics. Menu screenshots show L1/R2 Dodge on both sides. One hint binding per action prefers R1 Attack and R2 Dodge. User revised the layout: combo/freeze now centres at y146 directly below the bar, and hints use native seven-pixel HUD name lettering/blue CLUT row12. Revised compile and 41 timing tests pass. hud_names cold boot visually confirmed both hints and Combo position; both-side finishers and P2 attack knockdown had all seven native bar pieces dark. The image passed 302 port/11 widescreen/3 Options checks. Card unchanged. Real Pinky attack screenshots include delayed R2 Dodge. Timing/remapping focused suites: 65 passed.
- Shared camera phase4 hold imported into mapped Frida/Hamm and compiled for generated stages. Old Hamm trace jumped from eye(-2359,424,-3457) at clock6778 to (0,752,4000) at6790. Compiled callback transition test passed. Camera build passed 300 port checks. Cold boot still reset the pose during phase4. Phase4-only and actual-beat guards were both late. Native bytes 8009A358..A39C confirm the four-tick-early section clock can clear the solo while the actual index still equals total. A third guard uses BeatAheadIndex>ChartTotalBeats. The expanded test fails both earlier versions, and the new source fits exactly in Hamm's 2544-byte slot. The ahead-boundary build passed302 port/11 widescreen/3 Options gates. Hamm cold boot held eye(-1076,465,2052) from ahead193/actual192 through phase4, then changed on the native result flag; card unchanged. Broader camera instability is not established as solved.
- Kitty normal ending viewer reproduced a GPU stall at ending timer11300. DMA-chain inspection found a self-link at packet80086BC8. The widescreen converter accepted allocations in either frame half and could cross into the next frame. The fix restricts allocation to finished parity^1. Its new test fails the old resident and passes the new one; all11 widescreen tests pass. Rebuild passed 300 port/11 widescreen gates. Kitty normal ending viewer then completed, advanced through timer19012 and returned to title state7, card unchanged. This does not establish ordinary story completion or fix Z placement.

## Findings that are not fixes

- Kitty claw native phases0/1/2/3/6 were observed on Pinky; screenshots show the claw during descent and grab. No claw-source replacement made. Need remaining stages and costume/P2 coverage.
- P2 Mix direction-only input: modes0001, 100 sampled frames, no new red input marker. Native per-mode final masks retained. Intermittent user report is not yet reproduced.
- Pinky result camera held its final pose through continue/fade. Hamm did reproduce the pre-result reset above.
- Pinky master127/applied255/track26 confirmed from a coherent native RAM snapshot. New authored Hamm audio is +3.386dB decoded RMS at equal duration, with fewer modeled postmix clipped samples (0.186% to0.000216%). Frida routes its own volume240 and Heat uses185; Strike already had251 and is preserved, Gas-O165/Pinky255/Hamm255 stay. Source processing, native byte arithmetic and timing tests pass; combined rebuild/runtime audio checks pending.
- User clarified icons themselves, specifically Pinky diamond, when asked about the VS/Stage Select icon issue. Inspect icon pixels/placement, not the VS logo. Both select and campaign uses of the supplied atlas are being compared.
- Native ending initialization DOES call Scene_LoadStep with stage12. The earlier stale-hook idea remains unconfirmed; the observed GPU stall supplies a concrete different cause.

## Still open

The latest requested Combo/name-font revision is implemented and cold-boot verified in the isolated hud_names image. Full requested scope includes claw consistency, Pinky left-edge particles, Kitty result truncation, icon corners/height, song loudness, ending completion/Z placement, intermittent P2 Mix markers and Hamm camera stability. Do not mark all13 requests complete from build gates or these partial observations. Final canonical candidate integration and sealed handoff have not been performed. No publication or push.

Native Pinky campaign observations: five wins reached with real campaign transitions from the RAM-only pool fixture, then P1 lost on node5 at CPU30 vs0. Card unchanged. This is not story completion. Two result MP4 captures and native clip-frame traces are in kitty_story_continuation; animation truncation has not yet been established.
