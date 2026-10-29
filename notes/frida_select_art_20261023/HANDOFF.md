# Frida custom character-select art, 2026-10-23

Implemented the user's attached Frida.png as her large character-select sprite.
The original RGBA source is preserved verbatim at tools/assets/frida/select_art.png
and explicitly allowed by .gitignore. The source's white-looking lower-left area
has alpha 0; no background removal or redraw was needed.

The existing build_frida_select_art.select_blob asset path now calls
frida_assets.select_art when the custom source exists. It fits the visible full
composition within 152x240, bottom aligned and horizontally centered. Premultiplied
Lanczos resampling avoids hidden RGB color fringes, then 255 colors plus transparent
index 0 are encoded in the existing 8bpp TIM. Opaque near-black is nonzero, avoiding
PS1 transparency. Existing texture/CLUT headers, offsets and length are preserved.
A round-trip PNG and source/TIM hash record are generated in frida_out. Frida's
roster icon and VS portrait were not changed. The existing wider name TIM remains.

The Ghidra bridge explicitly reconciles the sprite palette (component offsets
0x814..0xA13) and pixels (0xA20..0x989F), alongside the earlier label rule.
The preserved baseline file and all bytes outside the reviewed payloads remain
checked. Headers, dimensions and coordinates stay fixed. Conflicting exported
Ghidra edits are rejected. No Ghidra program/baseline was replaced or reimported.

Validation:
- tools/test_frida_select_art.py: 2 tests passed for fixed layout, deterministic
  conversion, source preservation, aspect fit, transparency, opaque near-black,
  and invalid-header rejection.
- tools/test_ce_ghidra.py: 23 tests passed, including new sprite payload acceptance
  and header/code/conflicting-edit rejection tests.
- Ghidra BAG2CE_BuildCandidate completed via tools/ce_build.py with Studio's frida
  profile. It retained existing exported edits. The known cached CompileC
  diagnostic still appeared before the successful build; not caused/fixed here.
- Candidate receipt, exported-edit digest and preserved baseline digest verified.
  The exact generated art TIM and prior label TIM are present in candidate files.
- Cold-booted the single candidate using native DuckStation MCP at port 2346.
  The connected tool's old session had expired; used tools/duckstation_http.py
  to initialize fresh native MCP sessions, not another emulator/control protocol.
- Used normal controller input to reach select and highlight Frida (object 18).
  New sprite and its transparency are visible in frida_select.png. Switched to
  the neighboring character and back, confirming normal redraw/palette loading.
- Read loaded art TIM at 80098800 after the switch: all 37,024 bytes exactly
  match the generated TIM (loaded_art.tim).
- Persistent BAG2CE.mcd mounted, BASLUS-01159 present. No memory card reset/replacement,
  old emulator save state, RAM patch, or cheat was used. Runtime taints empty.

Limitations: P1 character-select display/switching tested only; no 2P or gameplay
regression test. The complete composition fits the existing sprite slot; engine
pixel aspect and rendering remain inherited. No publication was performed.
Candidate is left running on Frida's character-select screen.

Previous art preserved as previous_select_art.tim alongside this note.
Source SHA-256: 9be87d25e03e99ab2959a21cf624d2c329ecb0da3946d2504474ddcfe09b801c
Candidate disc SHA-256: fde26b745123251ff21cd363af808ff5208f4dd39d75d7b01cd7122577a6a583
