# Frida profile stats, 2026-10-23

Implemented requested character-select values: age 17, height 166 cm,
weight 44 kg, B 83, W 54, H 86. Sex remains the existing female value.
Source row 18 in decomp/character_select/readable/select_extension/select_extension_tables.c
is now {1,17,166,440,83,54,86}; weight uses tenths of a kilogram.

Used python tools/ce_c.py build with the live BAG2CE_Studio workspace. The first
import exposed a lifecycle bug: BAG2CE_CompileC released non-active programs
before exporting/saving them. The log and applied receipt reported an import,
but Select Extension reopened with the old profile. Verified this in the
candidate bytes, exported edits and live Ghidra memory before recovery.

Updated canonical and installed BAG2CE_CompileC.java to save successfully
changed programs after committing their transactions and before releasing the
last consumer. Active outer-transaction programs remain exported live.
Preserved the misleading plan/receipt and prior installed script alongside
this note. Recovered only the requested Frida row through a guarded Ghidra MCP
write at 800A30D8, checked against old bytes 01ffffffffffffffffffffff, then
explicitly saved the program. No baseline, analysis or unrelated edit was
reset/reimported. A normal C compile/sync/build then completed successfully.

Verification:
- Candidate bytes at Select Extension +0xB0D8 match the requested 12-byte row.
  All other 23 profile rows match their pre-change bytes.
- Candidate disc and exported edit digests match BUILD.json.
- Cold-booted the candidate via native DuckStation MCP (fresh initialized HTTP
  session through tools/duckstation_http.py). Normal controller input reached
  character select and Frida. frida_stats.png visibly shows 17,166cm,44kg,83,54,86.
- Runtime RAM at 800A30D8 equals {1,17,166,440,83,54,86}. runtime.json records
  the readback, mounted persistent BAG2CE.mcd and candidate path.
- New art and wider lettering remain visible. No save state, RAM patch, cheat,
  memory-card reset/replacement, or publication was used.

Automated-test limitation: python tools/test_ce_c.py ran 12 tests, with 2 failures
and 2 errors in tests tied to the frozen initial grid layout. The current
editable grid already differs from that frozen reference; swap tests also use
hardcoded old cell values, and planning fixtures mix current compiled values
with the initial receipt. Those fixtures were not changed for this stats task.
No passing suite is claimed. The importer save correction has code review and
successful live workflow coverage, but no isolated closed-program regression
harness was added. Runtime testing covered P1 character select, not 2P or a match.

Candidate left on Frida's profile. Not published.
Candidate disc SHA-256: b5e8390f5e4d19a1507788e915e657e5383c63f1f281235db8dd29bdb01bff4f
