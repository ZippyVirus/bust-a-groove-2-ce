# Rendering C integration handoff

Date: 2026-10-22, America/Chicago.

## Delivered

The current C build enables 22 public functions and ten tables. Eight functions
were added to the fourteen-function milestone, using checked original slots:

- IconGrid_DrawCursor: `80092A94`, 1052 bytes; code plus grid sprite helper uses 1040.
- NameLabel_Draw: `800932B0`, 864 bytes; code uses 652.
- Profile_Draw: `80093FB0`, 1988 bytes; code plus panel sprite helper uses 1612.
- Heading_Draw: `800948B8`, 368 bytes; code uses 328.
- CommandModeLabel_Draw: `80094BEC`, 652 bytes; code uses 552.
- PolyFT4_DrawRect: `80095830`, 392 bytes; code uses 388.
- Tile_Draw: `800959B8`, 364 bytes; code plus shared blend helper uses 348.
- LineG2_Draw: `80095E24`, 412 bytes; code uses 276.

All prior C replacements remain enabled. No reservations were enlarged and no
workspace baseline was regenerated. There are 24 owned code ranges in total.
The compiler now checks GPU packet structure sizes and offsets, and resolves
33 explicit retail routine/data bindings. The new bindings are GPU primitive
constructors, font draw/measurement routines, UI sprites, name labels, label
sheets and profile label strings. These remain guarded against live/baseline
bytes as described in C_SOURCE_WORKFLOW.md.

Both grid and panels define a private `alloc_sprt`. A recorded per-translation-
unit compiler flag renames only the panel helper to `panels_alloc_sprt`, allowing
each helper to occupy its reviewed owner slot without section-name collisions.
LineG2_Draw and Tile_Draw share the reviewed blend-mode helper in Tile_Draw's
slot. All calls are resolved by the linker.

The importer now distinguishes unowned references into a replaced function
from calls between guarded compiled regions. A helper inside Profile_Draw's
slot is called by other compiled renderers. Changed callers must pass their
old-byte guards; unchanged callers must match their full desired compiled bytes
in live memory. Unowned interior references still stop import. This makes later
C edits possible without dropping the conflict checks.

## Actual tests and evidence

- `render_tests.log`: 43 automated CE tests passed with all 22 roots enabled.
  Expected negative linker diagnostics and existing build.py ResourceWarnings
  are present. Changed Python sources parsed, and tracked workflow diffs passed
  `git diff --check`.
- `render_original.json`: before replacing the renderers, native breakpoints
  sampled seven original functions on the fourteen-function candidate. The
  probes checked original return PCs, v0=1, preserved sp/gp/fp/s0..s7, and packet
  allocations/fields. Allocations were 28,896,28,40,16,56,40 bytes respectively
  for heading, profile, name, rectangle, tile, cursor and animated command label.
- `render_compiled_verified.json`: clean sequential native checks on the 22-
  function candidate passed the corresponding ABI, allocation and packet checks.
  Rectangle tests cover colors, coordinates, UV corners, CLUT, tpage and opcode.
  Cursor tests also verify phase-dependent RGB from the captured sine sample.
- `render_packet_comparison.json`: six of seven sampled routines have identical
  defined GPU command payloads for comparable scalar inputs. DMA link addresses
  and GPU-unused POLY_FT4 padding halfwords are excluded. Cursor RGB differed
  because the samples were on different animation phases; the compiled output
  passed the phase-specific color check. This is evidence for these samples,
  not a proof over all inputs or an exact RAM-byte equivalence claim.
- `expanded_preview.json`: the 22-function candidate cold-booted into Debug
  Practice; retail stage 0 and Frida stage 13 preview pixels/palettes still
  matched VRAM byte-for-byte and returned with the expected ABI.
- `render_stage_lines.json`: the compiled LineG2_Draw executed on the stage
  screen. Its 20-byte packet matched both RGB endpoints, coordinates and opcode,
  and preserved the calling convention.
- `render_transparent_tile.json`: the fade's semi-transparent Tile_Draw path
  emitted a 24-byte tile/draw-mode allocation with correct fields and draw-mode
  word. An earlier attempt hit an opaque background before Triangle was processed;
  the probe now explicitly skips opaque calls until the fade path is reached.
- `expanded_checks.json`: all 24 cells/profiles were traversed on this candidate.
  Grid/cursor initialization still matches the earlier baseline, masks and XA
  select track match expectations, and the persistent card remains valid.
- A real C edit changed Profile_Draw's frame Y from 75 to 79. It compiled,
  imported through the revised helper-reference check and built successfully.
  `render_profile_demo.json` records the cold boot; `render_profile_y79.json`
  verifies the actual packet Y=79, return ABI and allocation. The source edit
  was then restored. The rebuilt BIN is byte-identical to the pre-demo 22-
  function candidate. `render_profile_y75.json` verifies the restored packet.
- `render_preservation.json`: final exported bytes differ from the pre-rendering
  snapshot only inside owned code regions; other component exports match.
  Source/import/build provenance agrees. Main Executable bytes are unchanged.

Two earlier test clients overlapped emulator control. `render_candidate.json`
and `render_compiled.json` are explicitly marked invalid and are superseded by
the sequential runs; they are not counted as valid checks. A later cold-boot
attempt hit the native MCP's explicit invalid-session rejection. The notes-only
retry wrapper reconnects only on that pre-dispatch error, never on ambiguous
transport failures. Final checks ran sequentially.

No old save state, cheat, injected executable or RAM/code write was used.
The card at BAG2_build/memorycards/BAG2CE.mcd was never reset/replaced.
Affected Ghidra programs were saved after the script jobs completed.

## Current result and remaining work

Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`, existing frida profile.
Restored BIN SHA256:
`e1de183a098114c11e4b95ff545173c68a300eba0ab00cb37dcaa623d1255d87`.
The published disc was not changed. The normal launcher and VS Code task remain
the supported entry points; see docs/C_SOURCE_WORKFLOW.md for editable roots.

Forty-six public definitions remain outside the C replacement set, including
the bypassed old preview wrapper. Main portrait animation renderers, some draw
helpers, cursor input/commit, screen flow and special hooks still need work.
P2/VS/challenger behavior, every transparency mode and possible argument, and
a complete song were not exhaustively tested. The samples establish specific
working behavior, not full decompilation equivalence or hardware validation.

`CLAUDE_PARALLEL_TASK.md` is a ready-to-paste task for Claude to audit the fourteen
screen-flow functions and the remaining special-hook interfaces. It confines
Claude's output to notes/c_source/claude_flow_review/, with no compiler/source,
live Ghidra, build or emulator mutations while Codex owns integration/testing.
