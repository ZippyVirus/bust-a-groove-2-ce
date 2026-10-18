# Reusable display lettering handoff

2026-10-17, America/Chicago.

Deliverables: `BAG2_build/generated/typeface/` and the local package
`BAG2_build/generated/BAG2_Display_CE.zip`. The composer is
`BAG2_Lettering_Studio.html`; fonts are `BAG2DisplayCE-Regular.ttf` and
`BAG2DisplayCE-Color.ttf`. The guide is `docs/BAG2_DISPLAY_TYPEFACE.md` and is
copied into the pack as `README.md`.

Code owned by this work:

- New `tools/bag2font.py`.
- New `tools/font_assets/bag2_display.json` and `text_studio.html`.
- New `tools/test_bag2font.py`.
- `tools/build_frida_select_art.py`: only the optional ready-made label handling
  in `select_blob(label_override=None)`; remaining loader/code patch generation
  is unchanged. It uses `frida_out/select_name_label.tim` only when present and
  validates the exact no-CLUT 144x27 at (832,482) format. The normal label remains
  the default. No optional active label file was created by this task.

The pack has 70 visible characters and space. Most letter shapes come from
retail name/menu crops. J/Q/X, digits and added punctuation are explicitly marked
as reconstructed. Sizes, outlines and spacing are normalized, so this is not an
exact recovered original full font. Editable glyph masks, atlas/metrics,
provenance and PNG/4bpp TIM/raw-pixel export are included.

Eight binary/font/import tests passed, including actual FontTools and Pillow
font loading, both TIM variants, template CLUT/header preservation, Frida blob
insertion and JS/Python encoder byte equality. Source crops, atlas and specimens
were visually checked. Studio controls and error states were checked in Chrome;
`studio_preview.png` is a browser screenshot. The browser download-event waiter
timed out, so a completed browser download was not confirmed. Its encoder is
covered by the byte-comparison test. No game build, boot or publish was performed
for this font task, and no old emulator state was used.

A local preview server was started on loopback port 8765 (PID 33620 at creation).
The HTML itself needs no server. Chrome's live deliverable tab shows the studio.

Another chat is actively editing/debug-testing stage-select features. Its files
and any combined candidate were left untouched. Pre-existing portrait/blank-icon
work and unrelated changes remain in the shared checkout.

## Frida select-label replacement

On the user's next request, rendered mixed-case `Frida` into the active
`BAG2_build/generated/frida_assets/frida_out/select_name_label.tim` (144x27,
4bpp, no CLUT, image position 832,482). The label TIM SHA256 is
`62d71fc5acb676cf10f43239d2205e37c7b39ec8357d4d007a481d92a294b59a`.
`build_frida_select_art.label_pixels()` now generates the same typeface label
by default, so a fresh build does not depend on preserving the ignored override.
Custom ready-made labels still take priority. The prior BAG1 label is no longer
the fallback.

All eight font/export tests passed again. Independently compared default label
pixels to the active TIM and confirmed exact equality. The other chat rebuilt
the shared candidate once with the label and debug changes, then cold-booted it
through native DuckStation MCP. Visually inspected its
`notes/debug_any_fight/combined_frida_label.png`: mixed-case Frida renders in the
new yellow/rust typeface, with Comet's portrait and three visible blank tiles.
Its `combined_build_validation.json` records the candidate path, no taints, the
persistent CE card, and Heat-versus-Frida selection `00 40` reaching a match.
The built archive's row 40 label was independently checked byte for byte against
the active TIM. Candidate disc SHA256:
`45db7e1354a94f92af99bbc974f2cc2ab72d2102c63cf4a6da89410b756d58b2`.
No separate candidate or DuckStation game-list entry was created.
