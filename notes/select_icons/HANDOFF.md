# Supplied character-select icons, top-left 24-cell grid

Completed 2026-10-19, America/Chicago.

## Result and build

The exact supplied PNG is retained in `tools/select_assets/character_icons.png`.
Its 178x224 canvas contains seven populated rows (the bottom 28 rows are empty).
The importer crops to 178x196 and normalizes to the game's 176x196, 44x28 grid
with nearest-neighbor sampling, then maps colors to the original icon CLUT.
It uploads all 28 tiles to a separate 4bpp texture page at VRAM (960,0).

Public positions are counted in screen reading order from the upper-left cell. Sprite numbers are column-major, seven per column. The explicit map is:

| Position | Sprite | Game object | Character |
| --- | --- | --- | --- |
| 19 | 23 | 18 | Existing Frida |
| 20 | 24 | 19 | Heat, costume 0 |
| 21 | 25 | 20 | Heat, costume 0 |
| 22 | 26 | 21 | Heat, costume 0 |
| 23 | 27 | 22 | Heat placeholder |
| 24 | 28 | 23 | Heat placeholder |

Positions 23/24 use Heat provisionally because no character behavior was specified
for them. Positions 1-18 keep the existing character assignments and retail unlock
flag checks. Locked characters use the supplied blank tile rather than their
symbol. Frida retains her existing always-enabled experiment bit; the five Heat
test positions are available with the ordinary always-available Heat. No new
persistent save bits were allocated, and no save was reset or replaced.

The latest layout has exactly 24 icons, packed from the upper-left corner in
reading order, four columns by six rows. The four blank cells from the earlier
28-cell revision have been removed, including their draw/init entries. A zero
sentinel row terminates navigation below row six. Sprite assignments are unchanged.
The published group origin is y=44, ten pixels lower. The local X origin is
-92, centered under the heading to the nearest pixel. Both changes were saved
through GhidraMCP in Studio. The select heading retains its earlier adjustment.

The earlier ambiguous request listed six character positions and eight sprites.
That reassignment remains unapplied pending an exact map; this revision changes
layout and preserves the existing sprite/character associations.

Build with `python tools/ce_build.py build --experiment frida`.
The wrapper generates the original Frida select patches, then `select_icons.py`,
then the model archive. The icon generator writes relocation thunks before the
row-40 archive is constructed. Row 40 carries the code, relocated 24-entry data
tables, grid, and image after the existing independent portrait/name assets.
The guarded `zz_select_icons.patch` applies after the two original select patches.

Published release: `ce-2026-10-19-ghidra`, `BAG2_build/BAG2CE_USA.cue`.
Disc SHA256: `34bbc800060012583b5fea3994a7e8e2d64e0214bf1809e16a523511a2ed309d`.
The Frida profile was explicitly promoted under the user's release request.
The previous published version is archived in
`BAG2_build/archive/2026-10-19_1304_BAG2CE_USA`.
See `notes/RELEASE_2026-10-19.md` for current release validation. Earlier test
records below describe development iterations and are not all final-release tests.

## Actual validation

- Built with the shared wrapper, then cold-booted the exact final candidate via
  native DuckStation MCP at `http://127.0.0.1:2346/mcp`. No save state was loaded.
- Confirmed the persistent card path and `BASLUS-01159`, and read all eight retail
  character unlock bytes as 01. Runtime availability mask was 0xFFFFFF.
- Compared all 24 runtime icon UV records and texture-page fields to the supplied
  mapping. Verified all 24 active positions are connected by the native navigation links;
  all links stay within the 24 icons.
- Navigated to every added position, 19-24, with actual controller input. Saved
  screenshots `position_19.png` through `position_24.png` and
  `runtime_validation.json`. Frame stepping avoided native MCP auto-release timing
  problems. The native session sometimes expires during overlay transitions; the
  local helper retries explicit invalid-session errors with a new session.
- Compared the actual VRAM portrait bytes: positions 20-24 equal Heat; position 19
  differs and retains the separate Comet placeholder art and FRIDA label.
- Visually checked the full rectangular grid and top cursor label after the layout
  adjustment. `final_roster.png` shows the heading and top cursor separated.
- On the prior 28-cell revision, selected position 24, confirmed NORMAL commands,
  and reached the first match. The latest 24-cell revision was tested in select only.
  Runtime character/costume were 0/0, packed P1 byte 00, and the HUD displayed HEAT.
  Evidence: `confirmation.json`, `heat_match.png`. This was a launch smoke test,
  not a completed-song test.
- `python -m unittest discover -s tools -p test_select_icons.py`: four tests passed.
  They exercise the generated MIPS remapper with load/branch delays on both sides,
  every existing ID/costume and every Heat test ID, the public-position mapping,
  top-left layout with exactly 24 icons and a terminating zero row, and atlas collision/size constraints.
- Persistent memory-card SHA256 remained
  `D80B05369577B7238001419B00834CE5D74873559F1DAEE7F57F7E2FA2D06BD2`
  before and after the select/launch checks.

The first attempt exposed an image-upload RECT pointer error, which was repaired
and tested after a new build/cold boot. Earlier screenshots of blank rectangles
are failed-attempt evidence, not evidence for the final candidate.

An unrelated task initially rebuilt the single candidate and restarted emulation
during testing. Testing resumed only after the user said that task was paused.

## Limits

Latest-revision runtime coverage is 1P character select. The representative
new-slot battle launch predates removal of the four blank cells. P2/VS, Dance View, fresh locked-save behavior, hardware, full songs, and
all costumes were not runtime-tested. Retail locked-art/flag handling is retained
in code; this task did not replace the persistent unlocked save to test it.
