# Completed candidate follow-up, 2026-11-05

Final candidate: C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue
BIN SHA256: acd14415c7232a59f627d01eeaa544e7d342e6e62e6ee555c857bc4bbe950e4f
Code commits: 0266c4f and3a0c0b1, following caption glyph commit8ba8e5d.
Primary checkout contains the integrated editable C. No publication or Git push.

## Final behavior

- Zero-intro port stages queue original logical Neutral0 for both idle dancers on the opening
  bar. The normal native animation request/flush still owns playback, companions, root rebase
  and the separate distance clamp. No actor anchor or physical clip writes were added.
- Supplied Strike's_stage_BAG.webp is the stage-picker preview, converted to the tracked PNG;
  the established generator creates its186x60 TIM. Stage geometry remains the port's existing3D.
- Attack/Parry/Dodge use fixed button centers214/469 and a10-pixel word gap. All remain0.75x,
  with the original centered binding pulse. Dodge uses gray CLUT4 modulated173/56/34, yielding
  the Circle ink's RGB5(31,10,6); Attack/Parry retain blue CLUT12. Dodge appears only on the
  final two response beats; Parry spans all four. Reflections get a new response window.
- Each Just particle has doubled geometry; orbit, colors, lifetime, state and other packets
  are unchanged. Packet golden checks reverse only the intended geometry change to verify this.
- Pool editor: the focused icon uses the selected identity's own bit, matching its portrait
  and name. L1/R1 view switches do not toggle the pool. Cross/Circle toggle only that identity.
  Unfocused families retain the aggregate indication that at least one version is enabled.
- CSS caption uses private matching colon/slash glyphs in verified blank FONT texels, without
  changing global glyph tables/palettes. Full caption is0.75x at right480,y214.

## Verification

Final wrapper build passed326 port,12 widescreen and3 Options-style tests. Separate suites:
49 HUD MIPS packet/state comparisons;5 compiled Neutral guards including current native clip
mapping;2 compiled pool tests covering both sides, both families, all four native/port bit
combinations and independent toggles;14 variant/package tests;3 glyph-isolation tests.
The HUD stays inside the original10484-byte reservations (10480 used). Small per-function
compiler choices retain those bounds; score/stock native differential tests still pass.

Native2346, PID7476, no old save states:

- Earlier combined candidate5727f5465346671583c2f259c7e077ea315d753416b95f878ecaa70e2f22223a:
  cold-booted all six port stages through real VS menus with Kitty/Kelly. Both dancers played
  physical Neutral0 and their frames advanced immediately. Before Frida/Hamm traces show idle71
  until the first fourth-beat judgment. Per-port handoffs are in ports/; openings.json has traces.
  Ordinary Kitty campaign loading and Debug Frida loading passed (routes.json).
- Same-stage code, final imageacd14415c7232a59f627d01eeaa544e7d342e6e62e6ee555c857bc4bbe950e4f: native Strike-stage Kitty/Kelly opening Neutral passed;
  Hamm/Frida dancers also both started and advanced Neutral on Frida's stage (ported_dancers.json).
- Final image: real P1 Circle Just and P2 R1 attack. live.json records perfect=1, native launch,
  incoming hit and both permanent/spawn anchors. Inspected response_beat_1..4.png: Parry on all
  four; Dodge absent1/2 and present in Circle red on3/4. live_larger_sparks.png verifies larger
  particles in actual continuous playback. Frame-stepped just_hints_* screenshots were stale
  frontend presentations and are explicitly superseded by the live screenshots.
- Final image: actual Options > Rivals > Character Pool. Heat and Strike L1/R1, native-on /
  port-off and native-off / port-on, Cross/Circle independent changes and restoration all passed.
  pool.json and pool_*_port_off/on.png show icon/portrait/name brightness agreeing.
- Both permanent/spawn anchors recorded across ordinary moves, long finishers and transitions
  in108 Hamm-stage CPU samples (anchors.json); spawn anchors stayed[-784,0,0]/[784,0,0].
  Permanent positions vary with root motion, as expected. Final real attack trace records both
  anchors through outgoing/incoming attacks; both spawn anchors remain fixed.
- Persistent card unchanged for every native run. Final leave receipt records candidate mounted
  and paused on ordinary character select. Local OneDrive BIN/CUE hash-copy passed; cloud upload
  is not asserted.

Hardware, exhaustive roster/mode combinations, full new campaign playthroughs, and runtime
Practice retry were not repeated. Practice inactive-side/startup guards have compiled coverage.

## Source / reconciliation

Neutral: decomp/frida_stage/readable/bag1_presentation.h and camera.c; Hamm reuses existing mapped
framing/countdown helpers. Canonical Studio8080 PID35124 imports were serialized and old-byte
checked; Frida/Hamm edits and all other23 component exports were preserved. No baselines reset.
Original Actor_RequestClip dispatch excerpt: decomp/main_executable/readable/animation_request_excerpt.c;
annotations separate Confirmed branch evidence from the overall Likely routine. Native mode0
advances/falls back; mode1 logical0 starts Neutral. Context pack80027B10 refreshed.
HUD: decomp/timing_display/timing_display.c. Pool: select_variants.c pool_frame(). Caption glyphs:
tools/select_caption.py. tools/assets/strike1/stage_preview.png holds the supplied image.

The first isolated build lacked an existing ignored Burger Dog asset; integrated primary build
used the established assets. A line-ending-only remap_policy hash difference was reconciled by
restoring its exact existing bytes and reimporting the unchanged timing output. No gate bypasses.
Primary unrelated Options/art/runtime edits, including the local Gas-O crop guide wording, remain
preserved. Only this task's guide paragraph is staged. Working branches/worktrees and registry
are retained for audit. Build outputs remain under the single BAG2_build root.
