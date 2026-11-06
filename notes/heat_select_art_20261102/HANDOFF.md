# Character select portraits, 2026-11-02

User supplied Heat's 152x227 transparent PNG, stored at tools/assets/heat/select_art.png.
Both Heat versions use it at its authored size, bottom-aligned (Y=13) in the existing
152x240 slot. The user requested lowering it to remove the empty yellow strip below.
Hamm, Pinky and Gas-O have explicitly empty portrait areas. Frida and Burger Dog retain
their supplied art. Gas-O's previous Bi-O substitute was removed at the user's request.

The new CE variant package uploads a transparent palette for registry portrait -1.
Its cache key is distinct from the initial 0xFF sentinel and from the native object key,
so cursor moves, back steps, player two and stage-select reloads refresh the portrait.
Heat's supplied TIM is appended at 800D0000 in the already loaded row 212. The stage
preview and all Studio component baselines/edits remain preserved. No original code
or original discs are changed. Portrait_Upload (80092100) is already Confirmed and
reconstructed in select_panels.c, with matching raw/linked evidence. Reviewed that
routine and the NEW CE upload/cache logic before editing.

Final integration: the normal candidate was rebuilt with `python tools/ce_build.py
build --experiment community`. All 203 mandatory compatibility tests passed, including
the new supplied-art/transparency guard. The successful build copied and hash-verified
the ROM pair in the user's OneDrive ROM folder. No publication or push was performed.

Cold-booted the exact candidate on shared native MCP http://127.0.0.1:2346/mcp,
PID 7476. All 19 portrait checks passed: Heat 01..04, Hamm/Pinky/Gas-O (both
costumes), retained Frida/Burger Dog art (both costumes), P1 Heat with each empty
P2 portrait, and P2 returning from an empty portrait to Heat. Native VRAM pixels
and CLUT match the generated lowered Heat TIM byte-for-byte. Empty portraits have
all 256 palette entries transparent. Inspected lowered_inspection.png visually:
the bottom yellow strip is gone. Candidate remains running in the shared client.

The image uses Y=13, preserving the 152x227 input and filling through row 239.
The static guard verifies the top 13 transparent rows and the exact source alpha
mask below them. Quantization is nondithered RGB555/255 colors; the guard allows
the necessary small palette approximation (99.9% of channels within 9 levels).

Final digests and limitations: FINAL.json. Runtime evidence: runtime_results.json,
candidate_lowered_runtime.log and shots/. Build evidence: candidate_lowered_build.log.
Original discs, extracted inputs, Studio baselines/edits and the persistent card were
preserved. Tests did not finish a match or save Options. Real hardware and a full
campaign/match were not retested for this portrait-only update.
