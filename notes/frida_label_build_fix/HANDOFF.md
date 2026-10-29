# Frida label candidate build fix, 2026-10-22

The Ghidra build failed because the Select Extension baseline digest covered
Frida's generated name-label pixels as well as extension code. Comparison found
1,194 changed bytes at component offsets 0x39..0x7C6, all within the existing
144x27 no-CLUT TIM's pixel payload; no exported Ghidra edit overlapped it.

The builder now reconciles this one generator-owned payload against the
preserved baseline. The exact header, size, all other bytes, and the baseline
file digest remain guarded. Conflicting Ghidra texture edits fail. No baseline
file or Studio program was replaced/reimported. Existing edits were retained.

Also synchronized the installed BAG2CE.java support script with the repository
version after observing a stale export-overload compilation warning. The prior
installed file is preserved alongside this note. A live ExportEdits action
completed without the compilation warning in its job output; its digest matches
BUILD.json. A later BuildCandidate action still displayed the cached CompileC
compiler diagnostic before completing successfully. Clearing/revalidating that
separate cached CompileC warning remains unverified.

Validation:
- python tools/test_ce_ghidra.py: 22 tests passed, including texture-only
  reconciliation, preservation of code edits/input/baseline, and rejection of
  changed code, headers, size, damaged baselines, and conflicting edits.
- Ghidra BAG2CE_BuildCandidate.java completed successfully using Studio's
  frida profile and the required tools/ce_build.py wrapper.
- Verified the candidate contains the exact staged TIM and every non-packed
  exported Ghidra byte edit. Baseline digest remains unchanged.
- Cold-booted BAG2_build/candidate/BAG2CE_USA.cue through native DuckStation MCP.
  Used normal controller input to reach character select and highlight Frida.
  Her custom lettering is visible in frida_candidate.png.
- Read the loaded 1,964-byte TIM at RAM 80098020 and compared it byte-for-byte
  with the staged override: identical (loaded_label.tim).
- Confirmed the persistent BAG2CE.mcd is mounted with BASLUS-01159 present.
  No save state was loaded and no memory card was reset or replaced.

Limitations: no match/gameplay regression test was performed; no publication
was requested or performed. Candidate is left at Frida on character select.

Candidate disc SHA-256: 0947ff82645edfd3b1074c857f4291fb97f4758a29fb8aa18d4b27bf37a9a2c6
