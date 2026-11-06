# Gas-O select portrait, 2026-11-03

User supplied the 20th-anniversary sticker art and reviewed the cutout in several rounds.
- gaso_cutout_no_border.png: flipped cutout with the white outline removed (kept as the intermediate).
- tools/assets/gaso/select_art.png: that cutout with the tube gaps made transparent. Removed (user-marked): upper
  tube panel, two larger gaps inside the big arc, the gap under the small arc, the speck by the shoulder.
  Kept (user-marked): the small arc strip and the piece above the shoulder. The tubes stay opaque.

Framing (tools/select_variants.py gaso_portrait_image): width fitted to 152 texels with the 8/5 texel aspect
(512x240 at 4:3), top-aligned, 245 rows cropped to 240, then mirrored at the user's request, so the portrait faces
left. Same TIM ABI as Heat, row 212 at 800DD000..800E60A0 (budget ends at 800F8CF8). Registry: Gas-O uses the default
record 21; capacity_variants.json is a test fixture and still says -1.

NEW CE code in select_variants.c: upload_portrait redirects record 21 to the TIM; portrait_key sets bit 0x20 for it.
First runtime pass showed the old Bi-O image: a native move leaves key [object] cached in st.shown, so an equal key
skips the upload. No retail logic changed; Portrait_Upload (80092100) was already reconstructed in select_panels.c.
No Studio sync: select_variants.h is a ce_c input, so the defines live in the package-only .c (avoids pulling
Studio's gameplay-fixes bytes into this candidate).

Build: ce_build.py build --experiment community, 303 tests, all five port checks, OneDrive copy verified.
Candidate BIN sha256 963c6af5909eab99331ed3ac783c2d4faadecee732c057e19db0457de9fa9a2f. Not published or committed.
Runtime: own portable DuckStation on MCP 2347 (2346 belongs to another task), cold boots of the candidate.
- runtime_check.py, 12/12 (VRAM CLUT+pixels equal the generated TIM): both costumes, moves to Heat/Pinky(empty)/Frida
  and back, P1+P2 together, P2 away and back with P1 unchanged.
- runtime_flow.py: 1P route map (GAS-O VS STRIKE, no corruption), match run to its result as Gas-O vs Comet on an
  earlier boot; VS both decided into stage select with both portraits still byte-exact.
Not tested: real hardware, VS match after stage select, Practice/Dance View entry on this exact build. In the match
no input was given, so "You Lose" is expected. In select, the L1/R1 hint sits over his hair and the name over his boots.

## Update 2026-11-03: zoomed crop

User request: crop the portrait at the upper leg and zoom in. Source rows 0-539 now fill the 240-row slot (1.5x the
previous scale). The slot then holds only 213.75 source columns: `GASO_CROP_LEFT = 66` keeps the whole mask filter
and clips the backpack's far side, the outer glove and the hair tips. The figures above for "245 rows cropped to 240"
describe the earlier full-width version. Candidate BIN sha256
7afe68bc7ec608ba3378c22477a93d49f2bbcb45167b09a64dadb5654bbeafab, 304 tests and the port gate passed; 12/12 VRAM
byte-exact checks by runtime_check.py on 2347 (shots/gaso_01.png, shots/two_p2_gaso.png). Only the portrait's bytes
changed since the earlier run, so the campaign and VS flow checks in runtime_flow.py were not repeated.
