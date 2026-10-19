# Edit and build CE in Ghidra

The main editing workspace is `BAG2_ghidra/BAG2CE_Studio.gpr`.
Double-click `Open BAG2 CE.cmd` in the project root to open Studio and its
Character Select CodeBrowser automatically. The older BAG1
and BAG2CE research projects remain intact.

## Everyday workflow

1. Open **CE Workspace → Character Select** in Ghidra. The main executable,
   the other four top-level overlays, and the added select extension are in the
   same project as separate programs. They use the game's RAM addresses.
2. Open **Window → Script Manager** and filter for **BAG2CE**.
3. Run **BAG2CE_GridPosition** to enter the grid's Y position, or
   **BAG2CE_IconSprite** to assign a source-sheet sprite to a select position.
   You can also use Ghidra's normal instruction/data editing on the workspace.
4. Stop DuckStation emulation, then run **BAG2CE_BuildCandidate**. It exports
   the Ghidra byte changes and builds the single candidate disc.
5. Cold-boot `BAG2_build/candidate/BAG2CE_USA.cue` in DuckStation and test the
   change. Do not load an older save state to validate changed code.

Save the Ghidra programs when you want to retain their analysis and edits.
Build Candidate reads open edits too, but a Ghidra project is not saved merely
because a disc was built. The script actions can be added to Ghidra's Tools menu
from Script Manager; their menu paths are under **Tools → BAG2 CE**.

## Named things to inspect

In **Character Select**, the Symbol Tree includes `CharacterSelect_Init`,
`CharacterSelect_Update`, `IconGroup_SetPosition`, `IconGrid_Initialize`,
`IconGrid_Draw`, `IconGrid_DrawCursor`, and the three `GridY_Setter` labels.
The position helper edits all three setter instructions together.

`Runtime_IconGroup` identifies the temporary group at `80097000`: X is a signed
short at +0, Y at +2. It is runtime BSS rather than disc-backed data. Edit the
setter instructions for a permanent position change.

In **Select Extension**, `Select_Grid_ObjectIDs` is the six-by-four grid plus a
zero sentinel row. IDs are object index + 1. `Select_Icon_UV` is a typed array
of 24 `{u, v, width, height}` structures. The sprite helper handles conversion
from public position/source-sheet sprite numbers to these fields.

Positions are counted left-to-right from the upper-left icon. Source-sheet
sprites are counted down seven rows before moving to the next column.

## What Build Candidate does

Ghidra is the editor. `patches/ghidra/edits.json` records the exported byte changes.
The builder recreates the existing CE base, verifies each edited component's
baseline digest and expected old bytes, and applies those edits to build copies.
The existing packing tools then produce the disc. This prevents the Python
generators from silently undoing Ghidra edits.

The original extracted files and persistent memory card are never edited by
this process. Labels, comments and function names remain Ghidra analysis;
changes to instructions/data bytes are what the exporter puts into the game.

This first workspace covers the executable, all five top-level overlays, and
the added select-extension package. Asset generators and the older feature
generators still construct the CE base behind the scenes. They have not all
been migrated or deleted. Select helper assembly now lives separately in
`ghidra/assembly/select_icons.s`.

Edits must fit the existing imported byte regions. Added/moved initialized memory
blocks are rejected rather than silently ignored. Growing overlays or adding
new archive entries still requires extending the packer/layout mapping.

If a generator changes a component baseline, the build stops. Preserve/export
your workspace edits and reconcile them with the new base before reimporting.
Setup never overwrites an existing workspace program or baseline automatically.
Use **BAG2CE_ExportEdits** to export without building.

The current workspace uses the **frida** experiment profile. Its Build Candidate
action supplies that profile automatically. Publication is blocked by default; the release operator may explicitly promote
the tested profile as described in `docs/BUILD_WORKFLOW.md`.

The current grid position is Y=44. The local X origin at `80092620` is -92,
centering the four-column grid under the heading to the nearest pixel. The
position helper supports headless arguments `44 center` to apply both changes.
The feature catalog and consolidation details are in `patches/README.md`.

## Recreating the initial workspace

For maintainers: build and test the desired unedited candidate first, then run
`python tools/ce_ghidra.py import` with the Studio project closed. It snapshots
the candidate, installs the scripts in the user's `ghidra_scripts` folder, and
imports seven named programs into the Studio project. It preserves existing
research and refuses to overwrite an established workspace baseline.

Keep these scripts and exported edit definitions in version control. Binary
Ghidra databases and baseline game bytes remain local in the ignored project
and generated directories.

## Agent access through MCP

The local GhidraMCP extension supports listing and selecting Studio programs,
guarded byte edits, saving, export/build actions, and visible dialog inspection
and exact-button responses. Keep one Studio CodeBrowser open; the agent can
switch components without user navigation. See `ghidra/mcp/README.md`.

The 24 selected legacy code-patch sources are represented in the seven imported
components. They were verified against live Ghidra memory through MCP. This does
not mean every disc asset is a Ghidra program: model, texture and XA replacement
packing still uses the backend. Never substitute the older research project.
