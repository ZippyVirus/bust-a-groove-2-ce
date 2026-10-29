# Frida stage C editing

Edit `readable/camera.c`, then run **Build Edited C.cmd** with BAG2CE_Studio open.
The same command compiles the C, guards/imports the bytes into the existing
Frida - Stage program, exports all existing workspace changes, and builds the
single candidate. Follow docs/BUILD_WORKFLOW.md for cold boots and publication.

`FridaCamera_Update` and `FridaCamera_Angle` are enabled C replacements. Their
original callable entries at 801DEA48 and 801DE9DC jump to compiled code in
existing zero padding at 801DF000..801DF7FF and 801DF800..801DF8FF. Those ranges
fit below the original stage body at 801E17B0. The importer retains baselines,
checks prior bytes, guards callee bindings, and refuses allocation overflow.
The BAG1 decoder/director remain the original relocated machine code, called
through explicit guarded entries. This change does not claim they were decompiled.

The editable camera and shared `readable/bag1_presentation.h` helpers control:
- BAG1 framing on Frida's stage: rounded 132/85 times each actor's native
  per-character scale, including companions; primary spawn anchors -784/+784
  replace -520/+520. Native base scales guard the correction against repetition.
  The same ratio scales native vertical offsets in current, permanent and spawn
  positions so alternate model origins stay grounded. The shared per-actor
  helper is compiled into Frida's existing camera reservation and separately
  into Hamm's reviewed padding at 801DB4F0.
- Ready/Go sprites in the final four beats of XA pre-roll. Chart beat zero stays
  playable. The original BAG2 sprites and drawing routines are used.
- Intro and ordinary-camera dispatch, score conversion, solo duration, target
  copying, and native attack/Fever camera gates.

The scale and anchors come from a cold boot of the original USA BAG1 Frida
attract match. The original and CE front cameras both use eye (0,752,4000),
look-at (0,752,0), and projection 384. Changing only the camera would also crop
stage geometry that already matches. The first Z-offset hypothesis was rejected
by runtime comparison; no Z-offset suppression remains in the implementation.

`readable/ready_go.c` is a diagnostic extraction from the shared match update
reconstruction. It compiles for diagnostics but is not a disc replacement.
Its full C block did not fit its original slot, so the small shared banner
helper is integrated with the camera wrappers instead. Hamm compiles the same
framing/countdown header through `tools/bag1_stage_presentation.py`; its
guarded pre-hook occupies baseline-zero padding in the existing stage program.
Retail match code remains.

The announcer correction is asset packing in `tools/build_frida_stage.py`:
`stage_sound_bank` retains Frida's effects bank and the complete BAG2 announcer
banks from Heat's stage. Header, samples and ID tables stay paired. It does not
modify the original discs, extracted assets, song XA, or character name call.

The stage package also uses `ported_camera_paths`: intro and the 21 BAG1
dance paths remain at 0..21, while 22..27 come from the native BAG2 stage.
Native result-camera paths 24..26 are 60 frames, played at quarter speed.
The old repeated 240-frame BAG1 fallback caused a 16-second result-camera wait.
Stage ABI, sound-bank indexing, XA cutoff checks and full-match verification
are now listed in `docs/PORTING_BAG1.md`.

Ghidra names/comments can be applied with BAG2CE_FridaCameraAnnotations while
Frida - Stage is selected. It preserves pre-existing user function names.
Actual evidence and limits: notes/frida_intro_fixes/HANDOFF.md.
