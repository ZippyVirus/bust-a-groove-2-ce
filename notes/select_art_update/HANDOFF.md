# Character-select art and MCP connections

Completed 2026-10-17 (America/Chicago).

## Changes

- Replaced `BAG2_build/generated/frida_assets/frida_out/select_bigart_from_select.tim`
  with the exact Comet TIM from retail BUST2.BIN entry 13, child 13. Kept Frida's
  filename, independent TOC row 40 blob, descriptor, and FRIDA name label.
- Updated `tools/frida_assets/frida_candidates.py` so initial asset generation
  also produces Comet art under the existing Frida filename. Normal builds use
  the existing TIM without regenerating it. Future art can replace that TIM
  (152x240, 8bpp, 256-color CLUT, 0x90A0 bytes) and rebuild with
  `python tools/ce_build.py build --experiment frida`. Editing the PNG alone
  does not update the TIM. Running the full asset generator explicitly resets
  the portrait to the default Comet placeholder.
- Objects 19-21 now use the atlas's visible blank tile at (44,168), 44x28.
  Frida's small question-mark icon is unchanged. Other secret icons are unchanged.
- Original Frida TIM backed up locally as `original_frida_select.tim` here.

## Actual validation

- Built with `python tools/ce_build.py build --experiment frida`.
- Shut down emulation before rebuilding; cold-booted the final candidate via
  native DuckStation MCP at `http://127.0.0.1:2346/mcp`.
- Navigated from the menu to 1P character select, then to Frida using controller
  input. Visually confirmed Comet's large portrait, FRIDA label, and three
  visible blank tiles. Evidence: `final_frida.png`, `blank_slots_right.png`.
- Pressed Right on Frida: cursor remained object 18 (byte 0x12 at 0x80096F16),
  confirming the blank slots remain unselectable.
- Verified built candidate archive row 40 contains a separate portrait that
  equals Comet's source TIM and Frida's existing asset file byte for byte.
  SHA256: 18a7a2c7f0b1a4e826748c7357895052e22b11f17dac3b6df4da7441ad457fa4.
- Verified all three final UV records in the candidate archive are (44,168,44,28).
- DuckStation reports the candidate CUE mounted with no taints, and the existing
  `BAG2_build/memorycards/BAG2CE.mcd` valid with `BASLUS-01159` present.
  No old emulator state was loaded; no memory card was reset or replaced.
- The initial icon attempt used transparent atlas space at y196; corrected to
  the visible blank tile at y168 and repeated the build and cold-boot check.

## Connections

- GhidraMCP was already installed in Ghidra 12.1.4 and running on localhost:8080.
  Added the missing global Codex `ghidra` stdio MCP entry in
  `C:/Users/NinSe/.codex/config.toml` using uv and pinned upstream revision
  `1e980252087b2479a21b9ca6d82d5829538651a7` (package version 2.0.0).
- Verified the exact configured command using a fresh MCP SDK session:
  initialization succeeded, 30 tools were discovered, and `get_program_info`
  returned the open BAG1 program `SCUS_942.63`. Evidence: `ghidra_connection.json`.
  That program's reported image base is zero; do not assume BAG2 RAM addresses
  apply to it. No Ghidra program data was changed.
- DuckStation built-in chat tools lost their MCP session after boot. Continued
  through the project's `tools/duckstation_http.py` native MCP client with fresh
  sessions. Evidence: `duckstation_validation.json`.

## Scope and limitations

- Candidate: `BAG2_build/candidate/BAG2CE_USA.cue`, left running on Frida select.
- Not published: the workflow refuses publication of any experimental candidate.
  The published CE disc remains unchanged.
- Runtime checks covered 1P character select and blank-slot navigation. No new
  gameplay, VS-screen, second-player, or fresh-save regression tests were run.
- Existing unrelated user changes were left intact.
