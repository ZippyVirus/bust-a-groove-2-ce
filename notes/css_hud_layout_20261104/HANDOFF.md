# CSS and HUD layout: completed candidate, 2026-11-04

Supersedes STATUS.md. Final BIN SHA256:
`99ed162832e87b749a5d2e06c90e7bc5c12405ed093bd93367e54e5b73805a9f`.
Built from the primary folder C:/Bust a Groove 2 CE at source 7cd10bb.
Candidate: BAG2_build/candidate/BAG2CE_USA.cue. No publication or push.

## Result

- Single static CHANGE VARIANT: L1/R1 caption at the CSS bottom right, y214,
  right inset32. Native font1/palette5 retained; native font0 supplies the colon
  and slash at y215 because font1 lacks them. No font/CLUT asset edits. The
  previous separate L1/number/R1 cluster is gone; TEMP ART notices retained.
- Attack/Parry/Dodge words and bindings use 0.75x (five-row normal height), with
  the binding's fourth-beat pulse based on the smaller size. Source UV crops
  stay exact. Names use the yellow row5 in all three modes.
- Dodge uses the same greyscale CLUT with modulation128/96/96, producing pale
  red instead of the previous128/0/0 deep red. Controller labels remain remap-aware.
- Incoming attack power parity selects Parry throughout the active incoming
  response, including all four beats. Recovery/command/stock restrictions remain.
- The prior Mix entry-feedback fix and completed ordinary-1P select C work at
  00853bd are integrated. The main folder's C inputs match the imported receipts.

## Integration and verification

Canonical Studio PID35124/8080 was verified, guard-imported, annotated, saved and
exported under serialized transactions. Existing 59 compiled C functions matched
without C-byte changes; the timing import replaced21 guarded regions. Symbol
annotation replay now tolerates same-address existing aliases without dropping
analysis. No allocation/invariant or mandatory gate was weakened.

Final main-folder wrapper build passed326 port,12 widescreen,3 Options checks.
49 executed-MIPS HUD tests pass, including geometry, both sides, remaps, all four
response beats and pale-red modulation. Two editor build sequencing/failure tests
pass. Timing code/data plus veneers occupies10428/10484 reviewed bytes.

Native2346/PID7476 cold boots on this exact final disc:
- CSS caption inspected after actual rendering; whole caption is visible.
- Ordinary Kitty campaign reaches active gameplay versus Kelly; small blue
  Attack hints and yellow names inspected (campaign_hints.png).
- Real VS Kitty/Pinky, Circle P1 and R1 P2 input at a fourth beat: native attack
  state/power1 observed and Parry plus pale-red Dodge visually checked on all
  response beats5,6,7,8 (attack_2..5.png; QA.json).
- Persistent card unchanged. Final disc left paused on CSS, mounted on2346.

The native draw-list helper did not extract hint packets (empty hints arrays);
native claims above use inspected screenshots and recorded attack state/beat,
not that helper's packet output. Geometry/color packet assertions are the MIPS
suite. Earlier failed/pre-render probes are superseded by this exact-disc run.
Hardware, exhaustive character/controller/mode combinations and full campaigns
were not repeated for these UI-only changes. Source and handoff are scoped;
pre-existing primary edits remain preserved. Local OneDrive BIN/CUE copies were
hash-verified by the wrapper; cloud upload is not claimed.

Worktree index note: EOL_ONLY_PATHS.json lists unchanged-text source copies
whose exact line endings were retained for guarded receipt hashes. As in the
select task's handoff, they are assume-unchanged only in this isolated task's
index after normalized bytes were checked against HEAD. The primary index is
untouched; ordinary source edits there remain visible.
