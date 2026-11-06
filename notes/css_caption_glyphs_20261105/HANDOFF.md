# CSS caption glyphs, completed 2026-11-05

Commit8ba8e5d adds a matching private colon and slash in the FONT TIM's verified blank16x10
cell atUV0,0. tools/select_caption.py preserves all other texels, palettes and archive bytes.
The caption draws all of CHANGE VARIANT: L1/R1 at0.75x, right480,y214, native font1/palette5.
No global font table changes and no separate VRAM allocation. Native PolyFT4_DrawRect is the
already verified C helper (exclusive UV edges preserved).

3 glyph tests and14 variant/package checks pass; final combined build passes326/12/3 mandatory
regressions. Native CSS inspection and the final pool screen show visible matching colon/slash.
Final BINacd14415c7232a59f627d01eeaa544e7d342e6e62e6ee555c857bc4bbe950e4f; candidate is the latest playable path. Full combined evidence and coverage limits:
notes/opening_neutral_20261105/HANDOFF.md. No publication/push. Other primary edits preserved.
