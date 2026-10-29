# Native character-select lettering and Studio palettes, 2026-10-25

Follow-up: Options titles in the Studio now use a two-logical-pixel outline;
character-select retains five. make_studio embeds both precomputed silhouettes,
and the selected palette chooses the matching border for smooth/native preview
and PNG/SVG/TIM exports. Settings record outline weight. Letter ink contours
are identical across styles. Regenerated the existing HTML/README;14 lettering
tests pass, including thin-border bounds and SVG style selection. Generated JS
syntax/palettes verified. This Studio-only follow-up does not rebuild the disc
or replace any existing title TIM; reload the open Studio tab for new exports.

User requested a general character-select style in place of the Frida preset,
correct one-/two-line resolutions, separate character-select/Options palettes,
and a sharp Burger Dog label at Hustle Kong's size.

Verified original mismatch: Burger Dog sampled 144x27 pixels but drew into
177x48. It now uses a fresh Tengoku Mix outline rasterization with 177x48
content, stored as a 180x48 no-CLUT TIM with three transparent padding columns.
Select_NameLabels[22] is 177x48. NameLabel_Draw uses the ordinary native SPRT
path at rest and retains the selection scale animation. Original supplied TIM
is preserved as the frozen first-import generator input; the new asset is
tools/assets/burger_dog/select_name_native.tim.

Studio source tools/font_assets/text_studio.html and generated HTML updated:

- Character select, one line: 176x34. Height follows Hiro, width is an authoring
  choice; existing retail name widths/heights vary.
- Character select, two lines: 177x48 content, matching Hustle Kong, stored180x48.
- Title panel remains176x50. General character presets default to Fill available
  area, title to Keep proportions. All rasterization starts from contours at
  the chosen output size; this does not enlarge an existing small bitmap.
- Palette selector: exact retail entry13/child41 Character select CLUT and
  entry11/child1 Options titles CLUT. Smooth/native preview and PNG/SVG/TIM
  use the selected colors; settings include palette words and content width.
- Resident-palette exports do not upload a CLUT. UI explains that the slot's
  resident palette must match. Existing Frida144x27 imports use Custom canvas.

Guarded Ghidra relocation, existing CE Select Assets and Hooks program:

- Setup800A8A00, unchanged Hamm alias800A8B00, native label800B9DC0.
- New helpers occupy verified zero padding after the existing name strings and
  before the stage image at800A9000. The original helper/label space is reused
  to fit the4340-byte TIM. Stage thumbnail ends800B9DB8; label ends800BAEB4;
  portrait starts800BB000. Neither portrait nor the thumbnail is overwritten.
- Main8002D9D4 and Select Extension800A211C point to the relocated helpers.
  Setup retains page31, upload(960,256), avoiding native sheet2.
- BAG2CE_NativeLabel.java validates the reviewed plan's expected bytes before
  clearing obsolete instructions, relocating/typing the data and naming helpers.
  Existing program, baseline and unrelated edits/analysis are preserved.
  The script can accept an already applied identical edit for interrupted-save
  recovery; it rejects any other unexpected bytes. Active script-program save
  was performed after the script completed.

Build and verification:

- python tools/ce_c.py build imported the two C changes, exported Studio edits
  and invoked tools/ce_build.py build with the existing frida profile.
- Final candidate BIN SHA256:
  a6275ec81d313a2fc1cc48fe7ba09a16d3fa1fb4d8d5ffbf4415e69b643aec53.
- Mandatory compatibility gate:24 passed. Lettering suite:13 passed under the
  documented uv dependency environment (Python3.11), including both palettes
  with/without CLUT, native export padding, preset selection and SVG colors.
  C function integration suite:17 passed; its intentional negative linker
  diagnostics are expected. Generated HTML's JS syntax and embedded palettes
  also checked independently by verify_studio.py.
- Direct live browser inspection was blocked by the browser tool's file: URL
  policy. No alternative browser route was attempted. Generated source and
  export logic were tested offline. User must reload the already-open page.
- Native DuckStation MCP cold boots, no emulator save states:
  - Ordinary ONE PLAYER Burger Dog reached native stage gameplay, packed8001,
    track1, stage callback801E51CC. Route-map loading screenshots retained.
  - DEBUG > STAGE SELECT, Burger alternate, slot14: gameplay reached packedA080,
    track27, callback801DB6B8. Both Hamm models/costumes visually inspected.
  - Conditional VS: temporary RAM game type2 at8002D8D8 because one controller
    is configured. HAMM / VS / KITTY-N / NOW LOADING text-only screen and
    post-loading verified. This is presentation coverage, not playable VS.
  - Final cold boot clears that RAM mode. Hustle Kong/Burger Dog name sizes
    visually compared, Frida checked for preservation. Runtime TIM at800B9DC0
    matches all4340 bytes of the native export. Final burger_dog_final.png
    shows candidate left on Burger Dog's character-select screen at speed1.
- Mounted candidate path and persistent BAG2CE.mcd confirmed; saveBASLUS-01159
  present. Refresh library:6 total entries, exactly2 under BAG2_build
  (candidate and published). No additional playable build or publication.

Initial attempts: a data-only MCP patch collided with existing instructions,
so it rolled back; the guarded script clears those obsolete instructions first.
An initial build hit the mounted-image lock; final build ran after shutdown.
Python3.14's font-pack test process exited without a traceback while rebuilding
the historical glyph pack. The full13-test suite passes under Python3.11;
the native outline export and Studio generation also ran under3.14 successfully.

No animation/model code changed. Full song/results/attacks/anchor runs were not
repeated. Prior campaign-icon cutoff report remains separately unresolved in
notes/campaign_icons_20261025/HANDOFF.md; this work does not claim to fix it.
