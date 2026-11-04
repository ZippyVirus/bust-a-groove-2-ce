# Fourth-beat binding expansion, 2026-11-04

This supersedes the vertical bob in the previous gameplay candidate. R1 and L1
now expand around fixed centers, using the same native scaled-quad renderer and
eight-step scale curve as the fourth input box. The curve peaks at 1.25x and
settles back to normal. Attack/Parry/Dodge words remain at unit scale and their
existing positions. Colors, one-binding selection, timing windows, stock checks
and availability/fade behavior are preserved.

Latest canonical candidate:
`C:/Bust a Groove 2 CE/BAG2_build/candidate/BAG2CE_USA.cue`

BIN SHA256: `6d3f276b178f13e33c64d084f24c31fb7421b4df5fc1f9e503ee8391752cc31a`.
Product source commit: `6ce3221`, branch
`codex/integrate-gameplay-fixes-20261103`.

The native renderer at 8002D68C..8002D867 was read in full, its 119 instructions
matched against original disc bytes, and its readable C/annotations/context pack
were reconciled. It multiplies full glyph dimensions by scale before centering,
so the normal seven-row font stays exact. The scale argument's declaration now
matches the original 32-bit ABI. New CE policy remains labelled separately.

Sharing the existing sprite constructor with command icons leaves the changed
HUD at 10272/10372 reviewed bytes. Native packet differential tests cover command
rows, scores, stock and ordering-table tags after that refactor. No allocation
or compatibility gate was expanded or bypassed.

Validation:

- 47 HUD/timing tests pass, including constant word bounds, fixed binding centers,
  both dimensions following the fourth-box curve, and fading at normal size.
- Final wrapper passes 326 port, 12 widescreen and 3 Options checks. The local OneDrive
  ROM copy was hash-verified; this is not a cloud-upload claim.
- Two cold-booted native VS cases on explicit DuckStation 2346/PID7476 use real
  Pinky attacks, covering both receiving HUD sides. Normal Attack R1 and incoming
  Parry R1/Dodge L1 reach the expanded size. Recorded R1 bounds grow from 24x7 to
  30x8; L1 from 23x7 to 28x8. Their centerY stays 142/105, and words stay seven rows.
  Idle/expanded native screenshots and full per-frame packet traces are retained.
- The conditional fourth-box quad was absent in these particular native packet
  samples. Shared renderer/curve equivalence is separately verified by the MIPS
  tests; the native claims here concern actual binding geometry.
- A further real attack verifies all seven dark knockdown bar pieces and the
  hint fully fading. Persistent-card SHA256 remains
  `e7afcd28b526334cb4935ca3e98a75a1ad6c66f4276923b58be1b0189137761c`.

Fresh Studio export matches 23 components, SHA256
`d38eec98d6ddd77ce12ac95e1f0ef9b220999521076f286837b1db4763fef873`.
Only Game Flow bytes changed in the guarded import; existing unrelated edits and
analysis were preserved. DuckStation is left paused on the new candidate in
Kitty versus Pinky on Pinky's stage, both sides human.

This follow-up validates the changed HUD rendering and its affected behavior.
The prior full campaign/ending/audio/camera/art results remain recorded against
their previous exact artifact in FINAL_RUNTIME.json and commit 38d4896. They were
not all repeated for this rendering-only correction. The prior four open
reproduction reports remain open. Independent primary source edits remain
untouched; rebuild from the isolated integration checkout until primary source
integration becomes available. No publication, push, card reset/replacement or
old-state validation was performed.
