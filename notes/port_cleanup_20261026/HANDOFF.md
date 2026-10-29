# Hamm, port identity and supplied lettering, 2026-10-26

Latest playable disc: `BAG2_build/candidate/BAG2CE_USA.cue`.
BIN SHA256: `1002d0a49bb9bb4566dc8af7beae928540177c60e13e54436c01bd37a39650fa`.
Built with `python tools/ce_build.py build --experiment community`.
Mandatory compatibility gate: 39 tests passed, including the new candidate
animation/overlay checks. No gate was skipped or weakened. The configured
OneDrive ROM copy completed with matching hashes. No publication.

Comet optimization was explicitly withdrawn by the user and was not changed.

## Changes and source evidence

- Hamm's attack now includes the thin recovery phase. The old interpretation
  of BAG1 depth 24 as normal was incorrect. Original USA loader 800307AC sets
  divisor s1=1 at 800307F8; the stage-11 branch alone sets s1=8 at 80030908.
  The table at 800558FC therefore supplies ordinary scales around 128, through
  80030A20/30 and 800321A0..B4. The effect uses proportional 24/128 depth.
  First hits regrow toward the actor's actual base; second and later hits
  deliberately retain the thin depth for the rest of that match. This follows
  BAG1 Hamm's case 4 in `notes/hamm_port/bag1_overlays.c`, and native Shorty's
  hit-count branch at 801CD40C..18 / 801CD4F0. The next freshly loaded match
  starts with normal scales. Both actor slots receive the effect. The change
  is compiled from `decomp/hamm/hamm_burger.c` into all four existing Hamm
  Studio programs with guarded imports; their original baselines are intact.
- Shared `tools/bag1_animation_policy.py` replaces every result variant with
  the dancer's own BAG1 clips. Native logical 140..142 maps to physical 94..96,
  and 150..152 maps to 98..100, via Actor_RequestClip at 80028090. Heat's win
  count at 80052B5C is three. The old port filled only 94 and 99, leaving Hamm
  with Heat's other result clips and Frida with Kitty-N's. BAG1's result table
  includes 77/78/79 at 800558C4 and losses 80/81 at 800558CC. All result slots
  now contain own clips, without changing the frozen ROLE/SLOT alias ABI.
- Hamm's remaining BAG2-only reactions use Frida's established root-normalized
  Kitty-N donor, removing Heat's motion gestures. Shared native engine routines
  and otherwise unused donor bytes remain; this is not a claim that every byte
  of the Heat host was removed.
- The unreachable original Heat post-draw tail at +3B90..+3C7F was retired in
  all eight Frida/Hamm overlays. Their entry at +3B88 already jumps away.
  `host_tail_audit.json` verifies the tail exactly matched its frozen baseline
  and had no incoming branches/pointers from outside the body. The init at
  +3C80 remains intact. This also resolved the strict relinker's attempt to
  follow obsolete Heat calls into reused code. No independent edits or
  baseline were discarded, and no relinker exception was added.
- Hamm's large select portrait now uses original BAG1 SELECT_E.BPE child 10.
  It replaces Heat's fallback at 800AD800 with a guarded, same-size TIM import.
  `hamm_assets.select_art()` retains the frozen generator baseline;
  `reviewed_select_art()` supplies the exact expected final asset. Frida's
  supplied art remains unchanged. The current text-only VS presentation remains
  in place; unused legacy portrait copies in VS packages were not rewritten.
- User-supplied whole-word PNGs are preserved in `tools/assets/supplied_words`.
  Tweaks, Debug, Soundtrack and Rivals now have only their initial character
  capitalized. Options use native palettes, visible height 20 in a 25-pixel
  packet, and the existing retail outline-weight check. A small contraction
  of the downsampled outline coverage preserves that weight without changing
  yellow contours. Burger Dog uses 177x48 content in a padded 180x48 TIM,
  retaining its safe page-31 placement and resident select palette.
  This replaces those five game labels; a general font/exporter defect was
  not independently established or claimed fixed.

## Final-disc runtime evidence

Native DuckStation MCP only, cold boots, no emulator save-state loads.
`validated_build.json` pins the receipt; `final_report.json` contains the
machine-readable observations and final emulator/card state.

- `release_hamm`: main Hamm versus main Frida on stage 14 / track 27. Genuine
  P1 command prefixes and R1 attacks, with one explicitly controlled native
  CPU command for P2 attack coverage. Samples through beat 190, then observed
  song completion, YOU WIN/result and automatic return. Hamm won 14360:9970.
  First-hit floor, thin recovery and full depth restoration were recorded.
- `release_alt`: alternate Frida versus alternate Hamm on stage 13 / track 29.
  Same input method and controlled P2 attack. Samples through beat 190, then
  observed the remaining chart, result and automatic return. Frida won
  15800:15580. Runtime result samples include Frida physical clip 94 and Hamm
  physical clip 100, backed by exact own-source clip checks in the gate.
- Both full runs record both dancers' permanent and spawn XYZ anchors across
  ordinary moves, long finishers, clip transitions and attacks. They remain
  [-784,0,0] and [784,0,0] throughout sampled gameplay. Result framing can
  intentionally reset anchors; it is recorded separately from dance motion.
- `release_repeat` / `repeat_reset.json` cover two controlled native P2 attacks,
  retained thin depth after the repeat, and normal scales on a freshly loaded
  match. These are controlled CPU-decision tests, not unassisted CPU behavior.
- Ordinary ONE PLAYER loading was cold-booted for native Heat, Frida and Hamm,
  reaching gameplay with the campaign route map. Loading screenshots retained.
- Conditional VS was cold-booted for Frida and Hamm by setting game type 2 at
  the native loader entry, with one controller configured. The text loading
  screen and post-load controller/intro phase were observed. This establishes
  conditional loader/presentation coverage, not playable two-controller VS.
- Four Options heading screenshots and three select screenshots were checked.
  Runtime TIM bytes match all four headings, Burger Dog's label and Hamm's
  new portrait. Large TIM reads are chunked below the MCP response-size limit.
  Hamm visibly displays his own original portrait; Frida's custom art is intact.

## Test-harness issues and limits

Initial build attempts stopped on the mounted-image lock, the outline-weight
gate, and then a relinker diagnostic in the dead Heat tail. Each was corrected
without suppressing checks. Final build log is `final_build.log`.

One intermediate main match returned before a separately launched result
observer could catch it. Final observers run inline and captured actual results.
An alternate run hit Windows ephemeral-port exhaustion from the old harness's
per-call HTTP connections. `native_client.py` reuses a native MCP connection;
the final alternate run completed. Menu probes also corrected a Python module
name collision and chunked a >64KB HTTP response. These harness failures are
retained in logs and are not reported as game failures or successful tests.

Full story campaigns, a complete two-controller VS match, Dance View, Practice,
Fever-specific scenarios, ending-viewer reruns and same-session replay were not
repeated for this change. Native Heat was tested for ordinary loading; a full
native-only match was not repeated. All three result variants are checked
against original clip bytes; not every random variant was visually selected.
The persistent BAG2CE.mcd and original discs/extracted files were not replaced.

The candidate remains the latest build and is left running at normal speed.
