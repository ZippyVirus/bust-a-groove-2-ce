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
