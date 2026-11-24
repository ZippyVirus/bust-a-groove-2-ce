# Vanilla BAG2 decompilation inventory

USA disc, 2026-11-02. Offline analysis of untouched `extracted/USA` inputs.

**Readable C representations cover 6.85% of recovered unique-module function instruction bytes, or 176/3,251 recovered functions (5.41%).**

This is an evidence-linked estimate, not a claim of fully verified or recompilable source. Existing C can describe modified CE behavior at an original entry. No game code was changed, no disc was built, and no runtime equivalence was tested.

## Overall coverage

| Measure | Unique modules: functions | Unique modules: code bytes | Stored copies: code bytes |
|---|---:|---:|---:|
| Recovered vanilla code | 3,251 | 1,379,824 | 2,080,556 |
| Readable C representation | 176 (5.41%) | 94,484 (6.85%) | 94,484 (4.54%) |
| Existing raw decompiler export | 319 (9.81%) | 183,384 (13.29%) | 183,384 (8.81%) |
| Annotation record | 297 (9.14%) | 145,292 (10.53%) | 145,292 (6.98%) |
| Configured C replacement root | 27 (0.83%) | 10,764 (0.78%) | 10,764 (0.52%) |

These rows overlap and must not be added together.

## Original code inventory

Found 104 DBI overlays recursively in original BUST2.BIN, plus the resident executable: **105 stored components, 56 unique payload/load-base pairs**.

| Group | Unique modules | Stored modules | Recovered functions | Recovered code bytes | Readable bytes | Readable coverage |
|---|---:|---:|---:|---:|---:|---:|
| Characters | 36 | 72 | 1,235 | 512,496 | 0 | 0.00% |
| Endings | 1 | 12 | 26 | 11,892 | 0 | 0.00% |
| Resident executable (includes SDK) | 1 | 1 | 819 | 239,848 | 3,164 | 1.32% |
| Stages | 13 | 15 | 877 | 443,012 | 0 | 0.00% |
| Top-level overlay | 5 | 5 | 294 | 172,576 | 91,320 | 52.92% |

## Main systems

| Component | Recovered functions | Readable functions | Readable code bytes | Existing raw exports |
|---|---:|---:|---:|---:|
| Mode 1 | 5 | 0 | 0.00% | 0 |
| Character Select | 58 | 58 | 100.00% | 58 |
| Game Flow | 99 | 99 | 100.00% | 99 |
| Stage Play | 46 | 0 | 0.00% | 0 |
| Title and Options | 86 | 9 | 5.54% | 85 |
| Main Executable | 819 | 10 | 1.32% | 77 |

## Method and limits

- Original USA executable payload and every recursively discovered uncompressed DBI overlay are inventoried. The existing scanner checks compressed BPE entries and refuses to silently skip compressed DBI code.
- Load addresses come from original loader tables using the existing ce_ghidra overlay identity code. Top-level overlays use the documented shared overlay base. CE workspace paths are used only to cross-check addresses, not as code inputs.
- Each unique payload/base pair is analyzed in a disposable headless Ghidra ProgramDB. Seeds are aligned negative stack-frame prologues, known non-CE function entries and the executable entry point. Ghidra auto-analysis and intra-module call recovery provide function bodies. Only actual instruction bytes are counted, excluding embedded data in function address ranges.
- Automatic function recovery is heuristic. It can miss pointer-only leaf routines or assembly entries, split functions, or misidentify data. No exact whole-game percentage can be certified from automatic recovery alone. Per-function addresses and evidence are provided for audit.
- SDK/library routines in the main executable are included. No guessed address cutoff is used to claim an exact game-only/library split.
- Exact duplicate modules are collapsed at identical load addresses. Similar functions across different modules, relocations, and region variants are not semantically deduplicated.
- Readable coverage requires an actual C function body plus an independent component/address/name association. Declarations alone, names alone, comments, raw dumps, context packs, new CE packages and BAG1 ports do not qualify as readable vanilla code. A readable body may still be partial or CE-adapted.
- New CE symbol aliases at original entries can attach additional evidence to that entry; they never create an extra denominator function. Original bytes determine all counted ranges.
- Confirmed/Likely/Unknown annotation labels concern role confidence. They do not establish full instruction equivalence. This inventory does not manufacture a verified-source percentage.
- Raw coverage means existing successful exports. The inventory itself does not decompile functions, so it cannot inflate this metric by creating fresh raw C.
- Raw exports were searched in indexed decomp/raw directories and unambiguous address-named resident dumps in notes/. Retired Qwen drafts were excluded without reading them. Other unindexed research excerpts may remain outside these measured categories.
- Build-enabled counts come from the current explicit ce_c_functions replacement root dictionaries. They are not evidence of a successful current build, matching original machine code, or runtime correctness.
- 11 existing evidence entries inside original payloads did not match a recovered function entry. These are excluded from percentages and listed in inventory.json; some may be fragments, dead code or CE additions in padding.
- Source/evidence files and original inputs have SHA-256 hashes in inventory.json. Work was performed while other clients could edit independent project sources; the report is a snapshot, not a frozen project release.

## Files and reproduction

- `modules.csv`: all unique modules, aliases/copies and coverage totals.
- `functions.csv`: every recovered function with readable/raw/annotation/replacement flags.
- `inventory.json`: instruction ranges, source evidence, original hashes, aliases and unmatched entries.
- Tool: `tools/vanilla_inventory.py` and `tools/vanilla_inventory/VanillaInventory.java`.

```powershell
python tools/vanilla_inventory.py prepare
python tools/vanilla_inventory.py analyze
python tools/vanilla_inventory.py report
```

Intermediate original payload copies, isolated analysis results and headless logs live under `BAG2_build/generated/vanilla_inventory_20261102`. The inventory does not modify Studio programs, exported edits, original inputs, candidate or memory card.
