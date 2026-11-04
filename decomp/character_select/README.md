<!-- MANUALLY MAINTAINED. -->
# Character Select decompilation (BAG2 CE)

Readable, traceable analysis of the character select screen: the retail
**Character Select** overlay (BUST2.BIN entry 5, `8008F6C0`) and the CE
**Select Extension** (entry 40, `80098000`), as they exist in the current
`BAG2CE_Studio` workspace. It is meant for reading and for planning edits to
character order, icons, cursor behaviour, portraits and selection. Since
2026-11-04 the ordinary one-player path runs compiled C for its screen logic
(47 select routines, plus CE hooks reconstructed as marked CE C); VS-only
stage-select routines and two deliberate CE machine-code links stay original.
The exact list, boundaries and the differential test are in
`../../docs/C_SOURCE_WORKFLOW.md` ("Ordinary one-player select path") and
`coverage.md` ("Execution status"). Other readable functions remain diagnostic.

**Editable C tables and selected functions are supported.** Edit
`readable/select_extension/select_extension_tables.c`, then run **Build Edited C.cmd**
from the project root with Studio open. This compiles the integer tables, syncs
changed bytes into the existing Ghidra workspace and builds the candidate.
The complete function allowlist is in `../../docs/C_SOURCE_WORKFLOW.md`.
See `../../docs/C_SOURCE_WORKFLOW.md` for the workflow and function limitations.
The table exporter now writes `raw/tables/select_extension_tables.c` snapshots
and preserves the editable file.

Start here:

1. [GUIDE.md](GUIDE.md) — beginner's walkthrough: where to look in Studio, the flow.
2. [ICON_ORDER_TRACE.md](ICON_ORDER_TRACE.md) — screen position → character, both
   cursors, locked/Frida/test entries, the position 11 ↔ 13 question.
3. [CONNECTIONS.md](CONNECTIONS.md) — how the two programs (and the main exe and
   stage picker) hook into each other; disc vs runtime bytes.
4. [coverage.md](coverage.md) — what is covered, what is not, what is uncertain.

## Layout

| Path | Kind | What |
| --- | --- | --- |
| `README.md`, `GUIDE.md`, `ICON_ORDER_TRACE.md`, `CONNECTIONS.md`, `coverage.md` | manual (coverage tables generated) | documentation |
| `annotations.json` | **manual, source of truth** | names, prototypes, comments, labels, flow overrides, confidence, evidence |
| `symbols.csv` | generated | component, address, name, kind, confidence, evidence |
| `readable/bag2_select_types.h` | manual | shared structures/enums; also imported into Ghidra |
| `readable/bag2_select_externals.h` | manual | globals by address, external routines, packet layouts |
| `readable/character_select/*.c` | manual | readable C, grouped: flow, grid, cursor, stage, panels, assets, draw helpers, unreachable leftovers |
| `readable/select_extension/select_extension.c` | manual | the extension's code and thunk table |
| `readable/select_extension/select_extension_tables.c` | editable build input | C tables compiled by `tools/ce_c.py` |
| `raw/tables/select_extension_tables.c` | generated | current workspace table snapshot |
| `readable/external/ce_external_hooks.c` | manual | CE routines outside both programs that the flow passes through |
| `raw/studio/*.c` | generated | Studio decompiler output (what you see in Ghidra) |
| `raw/linked/*.c` | generated | decompiler output from a throwaway linked image (thunks inline) |
| `raw/external/*.c` | generated | the main-executable (and stage-picker) routines the select code calls, same linked image |
| `../tools/export_decomp.py`, `../tools/LinkedDecomp.java` | manual | regenerate the generated files (shared by all decomp folders) |
| `../main_executable/annotations.json` | **manual** | Main Executable routines/globals used here (shared, included) |

The Ghidra side is applied by `ghidra/scripts/BAG2CE_ApplyAnnotations.java`
(registered with the other BAG2CE scripts).

## Confidence words

- **Confirmed** — read from the current instructions/data.
- **Likely** — consistent with every use found, not runtime-verified.
- **Unknown** — the thing exists; its role is not established.

Names of things marked Likely or Unknown are deliberately neutral.

## What changed in Ghidra (analysis only)

Applied to `/CE Workspace/Character Select` and `/CE Workspace/Select Extension`
and saved: data types in category `/BAG2CE_Select`, 77 functions named with
prototypes and plate comments (19 newly created), 14 `CALL` flow overrides at the
relocation-thunk sites so retail functions decompile past them, 33 table labels
with types, and pre-comments at every CE hook. Existing names
(`CharacterSelect_Init`, `IconGrid_Initialize`, …), comments and labels such as
`Runtime_IconGroup` and `CE_Component_Start` were kept.

In `/CE Workspace/Main Executable`, the 48 routines/labels the select screen
depends on were named with an evidence comment (only default-named functions were
renamed; the existing `Frida_Select_PreserveCostume` was adopted rather than
replaced). Main Executable bytes were verified unchanged too (`6f0c1b99…`).

Program bytes were verified identical before and after (SHA-256 of the live
memory: Character Select `526af6c5…`, Select Extension `f3daf133…`, both equal to
baseline + `patches/ghidra/edits.json`), and `edits.json` itself is unchanged.

## Regenerating

```bash
python decomp/tools/export_decomp.py character_select symbols
```

```bash
python decomp/tools/export_decomp.py character_select tables
```

```bash
python decomp/tools/export_decomp.py character_select linked
```

```bash
python decomp/tools/export_decomp.py character_select studio
```

`linked` runs a headless Ghidra on copies of the workspace bytes in
`BAG2_build/generated/decomp_character_select/` and never opens the Studio
project. `studio` needs Studio open (GhidraMCP backend on port 8080) and only
reads. To re-apply annotations to Studio, run `BAG2CE_ApplyAnnotations` with
arguments `<path to annotations.json> studio`, then save both programs.
Re-running is idempotent.

Pitfall: headless and the GUI share Ghidra's compiled-script cache. After a
headless run, touch `BAG2CE_ApplyAnnotations.java` before running it in the GUI,
or the GUI may keep an older loaded class.

## Limitations

- Readable C is a representation, not source: delay-slot ordering, register
  reuse, integer widths and some packet-field write orders are summarised. Each
  function header says what it was checked against.
- Only these two programs were analysed. Main-executable routines are named
  only as far as the select code needs (see `bag2_select_externals.h`); the stage
  picker (entry 43) is documented from its generator and bytes, not imported.
- Nothing was runtime-tested for this task; see `coverage.md`.
- Local-model drafts in `notes/qwen_out/` were not used as evidence.
- `raw/` contains decompiled retail game code. Decide whether that belongs in
  version control before committing it.
