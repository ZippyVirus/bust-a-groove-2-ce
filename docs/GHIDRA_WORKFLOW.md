# Edit and build CE in Ghidra

With simultaneous clients, first read `MULTI_LLM_WORKFLOW.md`. Studio is shared
even across CodeBrowser windows and Git worktrees. Serialize each complete guarded
import/save/export transaction, and release its ghidra lock before invoking
ce_build.py, which acquires its own Studio/build locks. Automatic Git integration
stops on Studio export changes; preserve and reconcile canonical byte edits.
If the existing instance is occupied, clients may open their own instance with
a verified free server port and a consistent task-owned project copy. Explicitly
target that instance on every call. Separate windows/ports on the same project
do not isolate bytes. Task changes return through guarded reconciliation into
canonical BAG2CE_Studio, as specified in MULTI_LLM_WORKFLOW.md.

The main editing workspace is `BAG2_ghidra/BAG2CE_Studio.gpr`.
For concurrent LLM access, open a task-owned CodeBrowser with GhidraMCP enabled.
The current plugin allocates a free loopback port when its configured port is
occupied. Discover it with `list_ghidra_instances`, verify its project/program
with `get_program_info(instance="<actual-port>")`, and pass that explicit port
on every subsequent call. Do not change a shared bridge's default selection.
Record ownership and follow the concurrent-access and project-copy procedure
in `MULTI_LLM_WORKFLOW.md`. The normal launcher below reuses Studio; it does
not establish a private window or independent project ownership.

Double-click `Open BAG2 CE.cmd` in the project root to open Studio and its
Character Select CodeBrowser automatically. The older BAG1
and BAG2CE research projects remain intact.

## Current code coverage

2026-10-25 native lettering correction: the existing **CE Select Assets and
Hooks** program now names `CE_BurgerDog_SetupNativeLabel` at 800A8A00,
`CE_BurgerDog_UseHamm` at 800A8B00, and `BurgerDog_NativeName_TIM` at 800B9DC0.
The latter is a 4340-byte no-CLUT TIM, 180x48 stored / 177x48 drawn. Relocation
uses verified padding and the obsolete helper/label allocation, keeping both
portraits and the stage thumbnail intact. `BAG2CE_NativeLabel.java` checks old
bytes before clearing obsolete instructions and importing the reviewed plan.
No program was reimported and no baseline changed. Full handoff:
`notes/lettering_native_20261025/HANDOFF.md`.

Verified against the live project and candidate on 2026-10-22: Studio contains
**111 programs in one project**, including the original seven top-level
programs, 72 character programs, 15 stage programs, 12 ending hosts and five CE
Frida additions.

A fresh recursive scan found 109 DBI code blocks in BUST2.BIN, all mapped in
the workspace manifest. With the main executable and select extension, these
account for the 111 programs. This verifies coverage of recognized archive code
blocks, not every possible executable byte in every asset format.

Since 2026-10-22 there is a 112th program, **CE Additions/Options/CE Options
Pages**: the CE DEBUG/TWEAKS controller as the game unpacks it at 8009DF00
(2053 bytes). On disc it is an LZ stream at 8009D890 inside Title and Options,
unpacked by the loader at 8009D7AC. Edit its bytes like any other program. The
build decodes the disc stream, checks the baseline and expected bytes, applies
your edits, recompresses, verifies the round trip and writes it back if it fits
the 1561-byte reservation. See "Packed components" below.

Since 2026-11-25 (combat line, branch `claude/gfx-studio-20261125`) there is a
**CE Additions/Game Flow/Game Flow Extension** program: the 16 KB of Game Flow
code at 801FA000..801FDFFF (`tools/game_flow_extension.py`; evidence in
`notes/code_space_20261123/HANDOFF.md`). On disc it is an overlay region of Game
Flow (entry 4, body offset 0xFD20, behind a descriptor), and the Game Flow program
maps only its own body (`mapped_size` 0xF73B). It is **source-owned**: its bytes
are compiled from `meter_hud.c` and `decomp/game_flow/extension`, and the build
refuses Ghidra byte edits to it. Use the program for reading, names and comments.
After a C change, run `python tools/game_flow_extension.py map-workspace` (the
build stops until you do) and, with Ghidra closed, `python
tools/game_flow_extension.py studio`, which replaces the stale program and applies
the generated `decomp/game_flow/extension/annotations.json`. The relink
(`tools/relayout.py`) translates the extension with the rest of the program, as
for any component. Canonical Studio gets this program when the combat line is
integrated; the combat line's Studio copy is that worktree's `BAG2_ghidra/`.
Handoff: `notes/gfx_studio_20261125/HANDOFF.md`.

Programs remain separate because overlays reuse RAM addresses at different
times. They can all be opened in the same CodeBrowser/project. Import coverage
does not mean every function has a reviewed name, readable reconstruction or
enabled C replacement. The seven-program setup described below is the initial
bootstrap, not the current project's complete inventory.

## Everyday workflow

The Hamm port adds three existing-workspace programs under **CE Additions →
Hamm**: Hamm - P1, Hamm - P2 and Hamm - Stage. Its resident hooks remain in Main
Executable and its selector edits in Character Select / Select Extension.
See `notes/HAMM_PORT.md` for resource identities, tested behavior and memory
constraints. Preserve these baselines and exported edits like the other programs.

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

For C table editing in VS Code, see `docs/C_SOURCE_WORKFLOW.md`. Run the project
root's **Build Edited C.cmd** with Studio open. It compiles the editable integer
tables and applies guarded changes to the existing programs before export/build.
After syncing C, the normal **Build Candidate** action can rebuild the disc.
The launcher directly uses the current repository compiler script.
Twenty-six C functions also compile and replace their entries through
this action. The other function reconstructions remain diagnostic inputs;
see the explicit supported list in `docs/C_SOURCE_WORKFLOW.md`.

Options animation work is in `decomp/options/README.md`: four animation
functions build into **Title and Options**, and 18 menu entries are named in
that program. DEBUG/TWEAKS controller and sprite reconstructions have separate,
explicit build-status notes.

Every function and table of both select programs is now named, typed and
commented; the readable C, symbol map and guide are in
`decomp/character_select/README.md`.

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

The original seven programs cover the executable, all five top-level overlays,
and the added select-extension package. The current project also covers the
character, stage and ending programs listed above. Asset generators and the older feature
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

Frida's generated select textures have explicit reconciliation rules. Select
Extension contains code, the label TIM at component offset 0x20, and the
152x240 sprite TIM at 0x800. The builder permits changes to the label's 144x27
pixel payload (`0x34..0x7CB`), the sprite palette (`0x814..0xA13`), and sprite
pixels (`0xA20..0x989F`). It verifies the preserved baseline file, both textures'
unchanged headers/dimensions/upload coordinates, and every byte outside those
payloads. Exported Ghidra edits overlapping a changed payload are rejected.
The workspace baseline, program bytes, analysis, and unrelated exported edits
are preserved. Other baseline differences still stop the build.

The 2026-10-25 **CE Additions/Select/CE Select Assets and Hooks** program maps
the formerly unmapped row-43 picker buffer at 800A8000. It includes Hamm's
original select setup plus Burger Dog's initial setup/identity helpers and
assets. Later changes belong in guarded Studio edits. In particular Studio
moves Burger Dog's supplied name TIM to (960,256), page 31, because the initial
placement overlapped native name sheet 2. The frozen generator baseline retains
its initial placement. Do not regenerate that baseline to apply a later fix.

Frida's select art source is `tools/assets/frida/select_art.png`. The existing
select-art generator converts it on every build using
`tools/frida_assets/select_art.py`: take the reference-matched source viewport
(439,26)..(1398,2419) for the 2087x3637 input, scale to 152x240, and place at the
top left. The crop is stored as source fractions, with about 158% horizontal
scale relative to vertical. A 50% overlay against the user's fourth image
established the head/torso framing. Do not add the earlier centered zoom or
8/5 compensation. Palette index 0 remains transparent; premultiplied resizing
avoids hidden-background fringes. Generated previews and hashes are in
`BAG2_build/generated/frida_assets/frida_out/`. This changes the large select
sprite, not the roster icon or VS portrait.
The converter's default contain/bottom alignment remains available for other
characters; Frida explicitly selects the upper-body policy.

The current workspace uses the **community** build profile. Its Build Candidate
action supplies that profile automatically. Publication is blocked by default; the release operator may explicitly promote
the tested profile as described in `docs/BUILD_WORKFLOW.md`.

The current grid position is Y=44. The local X origin at `80092620` is -92,
centering the four-column grid under the heading to the nearest pixel. The
position helper supports headless arguments `44 center` to apply both changes.
The feature catalog and consolidation details are in `patches/README.md`.

## Packed components

The 2026-10-23 submenu extension is a separate **CE Additions/Options/CE Options
Menus** program at 800A0000..800A7FFF. Its initialized bytes are appended to the
Title/Options DBI by `tools/build_options_menus.py`, before guarded Studio edits.
The existing Title/Options baseline remains unchanged: its locator now has
`mapped_size: 59369`, and the new `overlay_region` locator covers only the added
region. The packed controller's container uses the same preserved prefix, so
its loader and stream reservation remain unchanged. All prior program analysis,
baseline files, CHARACTER POOL code and independent edits are retained.

State 21 enters the new wrapper at 800A0000; the native submenu dispatch calls
800A0010; the packed controller's enter/back paths jump to 800A0020/30. The
extension uses distinct submenu IDs 3, 4, 5 and 6 for Tweaks, Soundtrack, Debug
and Rivals. It calls the existing packed controller for settings and launches,
but supplies dedicated drawing and switches at the native panel flash peak.
The temporary asset buffer moved to 800B0000. The native overlay-loader stack
frame at 8002A6C0 grew from 0x15068 to 0x19068 to accommodate the larger DBI,
including sector-rounded reads. The generator checks that bound.

Source TIMs are in `tools/assets/options/`. Their texels are preserved; Studio
edits map the title CLUT ramp to the retail Options heading palette. Upload
coordinates use a shared free slot at (960,256), with the CLUT at (960,511).
The heading draws at (48,19), above the menu panel with the native
heading's left margin, at 25 pixels high and a horizontal stretch of 38/25 using the native
scaled textured-quad helper. A queued GPU cache clear after upload preserves the
heading on return from Character Pool. `tools/options_menus/menus_base.c` freezes the new
component's initial baseline; `menus.c` records the reviewed rendering update
imported as Studio byte edits. Editing that reference alone does not import C.
Edit this program in Studio, or compile `--compile-edited` and perform a guarded
import against its current bytes. Do not regenerate its baseline to bypass checks.

The 2026-10-27 reviewed menu update also owns popup drawing at the original
pre-panel call (Title/Options 80092864). `CE_MenuPopupHook` calls the native
popup dispatcher and shares the enabled C opening routine at 800951E8 with
Vibration. `CE_MenuPopupReady` gates packed choice text after opening; its
return must be tested after the call, never from the MIPS call delay slot.
`CE_MenuText` applies Soundtrack's 28-pixel upward offset to packed labels and
values; direct labels, the cursor and popup geometry use the same offset.
Keep logical row IDs and the separate CHARACTER POOL shade-aware text entry.
See `notes/options_popup_20261027/HANDOFF.md` for imports and runtime evidence.

A component with locator kind `packed` holds code that a loader decompresses
into RAM. `tools/ce_ghidra.py map-packed` adds the reviewed ones
(`PACKED_COMPONENTS`) to `workspace.json`, after checking the candidate against
every preserved edit. Then **BAG2CE_Setup** imports them. Existing programs and
baselines are never replaced. The locator records the container component, the
loader address, the stream address, the load address, the unpacked size and the
stream capacity. The build checks each of those against the loader's `la`
instructions before it uses the stream.

Rules the build enforces:

- The unpacked size is fixed (the loader's end address is a constant). The
  recompressed stream must fit its capacity: CE Options Pages uses 1463 of 1561
  bytes.
- The stream and its zero padding belong to the packed program. A Title and
  Options edit inside 8009D890..8009DEA8 fails with "Overlapping Ghidra edits",
  even when the payload itself is unchanged. For that reason the exporter always
  lists packed components in `edits.json`, with an empty change list when unedited.
- Editing the loader's address constants in Title and Options fails the
  mapping check. Reconcile the mapping first.
- Title and Options keeps showing the baseline stream bytes. The unpacked
  program is where edits belong.

The payload's baseline is the current output of `tools/build_debug_menu.py`. If
that generator changes, the baseline check stops the build until the workspace
is reconciled. Names come from `decomp/options/ce_pages_annotations.json`
(generated by `decomp/tools/ce_pages_annotations.py`, applied with
**BAG2CE_ApplyAnnotations** in `studio` mode). Those annotations also turn off
*Shared Return Calls › Assume Contiguous Functions Only* for this program only, so
that `CEOptions_Update`, which jumps over its two `jal` helpers, stays a single
function. A program must be open in the CodeBrowser while the annotation script
runs. Otherwise its unsaved changes are discarded when the script releases it.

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

## Current connector source

The installed connector now comes from
`https://github.com/ZippyVirus/GhidraMCP/tree/codex/project-control`, checked out
locally at `C:/Users/NinSe/Documents/GitHub/GhidraMCP`. Both its Java extension
and Python server are installed. This generic fork is the connector source of
truth; the older CE-specific `ghidra/mcp/CEProjectAccess.java` and
`tools/build_ghidra_mcp_project.py` are retained prototype history. Do not reinstall
that prototype over the generic connector.

Use `analyze_project_program`, `save_project_program`, and `run_project_script`
for analysis, saving and the registered BAG2CE build/export scripts. Supply the
expected project name `BAG2CE_Studio` and explicit program/script paths. All seven
components were analyzed and saved on 2026-10-19 with their game bytes unchanged;
the resulting rebuild matched the published disc image byte for byte.

## Debug selector code allocation (2026-10-25)

The C importer also targets CE Select Assets and Hooks: CE_DebugSelect_Update
uses 800A8C00..800A8EFF and Selection_ApplyMirrorCostume uses
800A8F00..800A8FFF. This is verified code padding below the 800A9000 thumbnail,
after the existing Burger Dog helpers. Zero-valued pixels in Select Extension
are not free space. The mandatory art gate rejected an initial allocation
inside Frida's select texture before a candidate could pass.

The narrowly pinned debug_allocation_migration.json restores only the exact
prior C allocation hashes at 80098A20/80098F20. It does not authorize arbitrary
asset or baseline changes. Retired allocations clear obsolete code units before
restoration. Preserve that migration receipt and Studio edits. The debug Game
Flow initialization wrapper uses Main 8002DAD0; the campaign mirror identity
helper uses 8002DB10. Original unreachable tail references at 8002DAB8..2DACF
were cleared without changing the active Frida selector helper.
