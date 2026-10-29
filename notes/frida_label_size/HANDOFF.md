# Wider Frida name label, 2026-10-22

The previous 144x27 texture used only 84x25 pixels for the name because uniform
scaling was height-limited. Added Fit lettering to the Lettering Studio template:
Keep proportions or Fill available area (stretch). Frida selects the latter;
other presets default to proportional fitting. Natural size remains unscaled.
Canvas, PNG, native TIM quantization and SVG all use the selected X/Y scales;
settings exports record the fit choice. Regenerated the standalone page.

Exported Frida through the actual browser TIM download, validated the unchanged
144x27 no-CLUT header/VRAM coordinates, and staged it at the existing override.
The previous texture is preserved as previous_label.tim. Ink now occupies
141x25 pixels, compared with 84x25 previously. This deliberately widens the
letter shapes; Keep proportions remains available in the UI.

The earlier builder fix handled this second pixel change successfully through
Ghidra's BuildCandidate and tools/ce_build.py, preserving the existing baseline
and edits. BUILD.json, disc digest and exported-edit receipt were checked.
The build again printed the pre-existing cached BAG2CE_CompileC export-overload
diagnostic, but BuildCandidate itself completed successfully. The attempted
support-source synchronization did not clear that cached diagnostic.

Cold-booted the candidate through native DuckStation MCP. Navigated using
controller input to character select and Frida. Verified the wider name is
visible (frida_candidate_wider.png), and read the loaded TIM at 80098020:
all 1,964 bytes match the staged override (loaded_label.tim). Confirmed the
persistent BAG2CE.mcd is mounted with BASLUS-01159 present. No emulator save
state was loaded, no RAM patches were used, no card was replaced/reset.

Limitations: only character-select display was runtime-tested. No match test or
publication was performed. Candidate is left at Frida on character select.

Candidate disc SHA-256: 0db1b390f835c2b4e232cd42c3d90c0c200003c2100137444b0838c415f91962
