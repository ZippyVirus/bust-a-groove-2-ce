# Frida intro and framing fixes, 2026-10-22

Implemented through BAG2CE_Studio and Build Edited C. Existing workspace edits,
analysis and exported baselines were preserved. No original/extracted file or
memory card was reset/replaced. Candidate BIN SHA-256:
`7714aa4327c66090d976beb3686a827806fd202c3d1a046f52cc9ddb295c8892`.

## Changes and evidence

- Frida stage SEDT: Frida's effect bank plus the four native BAG2 Heat-stage
  announcer banks. A test compares each retained header, sample body and ID table
  byte for byte with its original source. Runtime trace requests 4000 at XA 142.
  No subjective listening check was performed.
- `decomp/frida_stage/readable/camera.c`: enabled C replacements for the complete
  Frida frame and angle wrappers, with framing and Ready/Go helpers. The wrapper
  was reconstructed from the existing assembly and mapped Stage bytes. The
  shared Ready/Go block was also extracted into diagnostic C. It is not linked;
  the small stage-specific helper handles the zero-intro chart instead.
- Native BAG2 banner routines visibly draw Ready at XA 543 and Go at XA 614.
  The song and chart were not shifted. See candidate_540.png/candidate_610.png.
- The apparent zoom problem was not a mismatched camera matrix. Cold-booted
  original BAG1 Frida demo had eye (0,752,4000), target (0,752,0), projection 384,
  and the same ordinary front-shot matrix as CE. Frida's actor used scale 132
  and anchor +784, while CE installed scale 85 and anchor +520. The Frida-stage
  helper adopts scale 132 and anchors -784/+784 when BAG2 defaults are present.
  Native movement/reactions may subsequently change the anchors. The initial
  Z-offset hypothesis was rejected and removed, not shipped.
- Actual candidate snapshots at XA 182, 543, 614 and 653 confirmed both scales
  132 and spawn anchors -784/+784. `candidate_runtime.json` also records cameras,
  sounds and scores. Compare bag1_front.png, before.png and candidate_650.png;
  character models/poses and HUD differ between games, so this is not a claim
  of pixel-identical whole screenshots.

## Tests

- 26 C compiler/import guard tests passed, including overflow/unbound-call
  rejection tests. One audio-packing preservation test passed.
- Final candidate cold-booted with the existing card through native DuckStation
  HTTP MCP at port 2346. No emulator save state or gameplay RAM write was used.
- Actual controller input run `notes/frida_port_research/frida_intro_scored_20261022.json`:
  64 beat events, first command group scores 330/0; beat 64 scores 6750/4800.
  Ordinary camera and successful move transitions ran with the new framing.
- An earlier input run lacked the required beat breakpoint and did not validate
  scoring; the subsequent 64-beat cold-boot run above supersedes it. The first
  early screenshot sample in an intermediate run caught the loading XA clock;
  final candidate_runtime.json waits for the song clock reset before sampling.

## Limits

No physical PlayStation test, complete-song pass, attack/Fever regression, or
subjective audio listening test was performed for this revision. Those older
features' prior validation is documented separately in FRIDA_TESTER_FIXES.md.
The original BAG1 decoder and ordinary director remain relocated machine code,
not newly decompiled C. Only the edited wrappers and helpers are enabled C.
See decomp/frida_stage/README.md for editable locations and exact slot ownership.

## Native stage regression and publication

Native Heat-stage cold boot retained both scale defaults at 85, anchors
-520/+520, and the original camera call 0x0C005E94 to 80017A50. Evidence:
`native_stage.json` and `native_stage.png`. Its validation assertions completed;
the original script's final console print hit a Windows encoding error after
saving the evidence. That print is now ASCII-safe.

Published the tested candidate as `2026-10-22_frida-stage-intro-framing` after
shutting down emulation. The build wrapper archived the previous disc and
verified that the published BIN matches the tested candidate. The published
path was then cold-booted through native MCP. `published_boot.json` confirms
`BAG2_build/BAG2CE_USA.cue`, the original persistent `BAG2CE.mcd`, and its
`BASLUS-01159` save. No emulator save state was loaded. Ghidra's Frida - Stage
program was analyzed and saved after the C import (37 recognized functions).
