# Work on BAG2 CE in Studio

Open **Open BAG2 CE.cmd**. The editing project is **BAG2CE_Studio**.
Run **BAG2CE_Workspace** from Window > Script Manager (filter `BAG2CE`).
Its menu path is Tools > BAG2 CE > Workspace when the script action is enabled.

You do not need an LLM or a Python command to edit existing mapped game code.
You do need to learn what the relevant code and data do. Importing the code does
not recover the original developers' source, names, or explanations.

## Find the part you want

The Workspace panel has a search box and an **Open selected** button. The same
programs are available in the project tree under **CE Workspace**.

| Where | What to look for |
| --- | --- |
| Main Executable | Shared loading, sound, rendering and game systems; lookup tables |
| Title and Options | Title screen and options code |
| Stage Play | Shared match and ending-scene logic |
| Game Flow | Transitions, course progression and related flow |
| Character Select | Character selection code |
| Mode 1 | Original overlay whose role is not fully named yet |
| Select Extension | Added CE selection code and tables |
| Characters / character name | Character-specific code and embedded data, separated by costume and player slot |
| Stages / stage name | Stage-specific code and embedded tables |
| Endings / character Ending Host | Host code used in that character's ending |
| CE Additions / Frida | Frida's two costumes, player copies and stage code |

**Example: Hiro's stage** is `CE Workspace / Stages / Hiro`.
It maps to `BUST2.BIN`, entry 235, sub-item 0, excluding the 12-byte DBI header.
Its base address is `801DB1B8`. The component detail panel explains its mapping.
Shared stage behavior may instead live in Stage Play or Main Executable.

P1 and P2 code copies are separate because they were linked for different RAM
addresses. Editing one does not edit the other. Likewise, an alternate costume
has its own package. Some CE hooks redirect a costume to a different package;
the original Heat costume programs do not substitute for Frida's programs.

The initial seven programs were preserved in place. The expanded current Frida
profile contains **111 programs**: the executable, all **109 DBI overlays** in
the current candidate, and the select extension. Retail has 104 DBIs; CE adds
five. This is coverage of identified code containers, not a claim that every
function or every possible executable byte has been understood.

## Make a change you can explain

1. Open the component and go to the relevant address with **G**. Use named
   labels where available. Many newly imported programs still need analysis.
2. For assembly, right-click an instruction and choose **Patch Instruction**.
   If a known code region is still undefined bytes, select its start and press
   **D** to disassemble. Use **F** at a real function entry to create a function.
   Analysis > Auto Analyze can help; its output still needs checking.
3. For a data table, first establish its type, element size and meaning. Use
   the Byte Viewer **Enable Byte Editing** action to change its underlying
   bytes. PS1 values here use little-endian byte order.
4. Save the program. Add a comment describing why the change works.
5. In the Workspace panel, choose **Review changes**. It shows the changed
   component, disc location, RAM address, baseline bytes and edited bytes.

Renaming a function or typing a comment improves the analysis. It does not
change the disc. The decompiler is a reconstruction of compiled code; editing
its names and types does not compile replacement C code.

For the existing selection layout, use **BAG2CE_GridPosition** and
**BAG2CE_IconSprite** rather than calculating those related fields yourself.

Review compares against the preserved **CE base**, not the untouched retail
game. Existing CE features generated into that base will not appear as new
Ghidra edits. It reads live changes without saving or exporting them.

## Build and test

1. Stop emulation in DuckStation.
2. Choose **Build Candidate** in the Workspace panel. Progress and errors
   appear in Ghidra's console. The action saves/exports mapped byte edits.
3. Cold-boot `BAG2_build/candidate/BAG2CE_USA.cue` in DuckStation. Do not load an
   old emulator save state to test changed disc code.
4. Exercise the exact feature you changed and write down the result. A build
   completing does not prove the game behaves correctly.

The persistent card remains `BAG2_build/memorycards/BAG2CE.mcd`. Building does
not replace it. Publishing is a separate release operation, described in
BUILD_WORKFLOW.md; Build Candidate does not publish anything.

## Understand what Build Candidate does

| Input or step | Purpose |
| --- | --- |
| Original extracted files | Supply the complete game, including unchanged data |
| Existing CE generators and asset replacements | Recreate the established CE base and its allocations |
| `patches/ghidra/edits.json` | Record exact baseline-to-edited byte changes exported from Studio |
| Baseline and expected-byte checks | Reject stale mappings or edits against a different CE base |
| Disc packer | Pack the complete files into the candidate BIN/CUE image |

Normal editing uses the Ghidra actions. The Python tools remain the implementation
behind those actions, as a compiler and linker remain behind an IDE's Build
button. They are still needed for disc formats, asset conversion and existing
CE features. Those features have not been rewritten as new source code by this
workspace expansion.

An archive path such as `[235, 0]` means: find entry 235 in the outer archive,
then sub-item 0 inside it. The builder resolves those tables again on every
build. It does not assume that entry 235 always has the same absolute file
offset.

## Limits and recovery

- **Assets:** textures, models, animation packages and audio are not all editable
  through the code listing. Lettering Studio and Move Studio are existing asset
  tools. A complete asset import interface in Ghidra is still future work.
- **Space:** you can change existing initialized bytes. Enlarging an overlay,
  moving blocks, or adding new archive packages needs allocation/packer work.
- **Names:** many functions remain unnamed. New mapping addresses are based on
  documented static loader tables and CE generator mappings. They were not all
  individually confirmed by running every character and stage.
- **Undo:** use Ghidra Undo for a recent edit. Review gives the exact baseline
  bytes for restoring an older change. Back up/export work before major changes.
- **Baseline mismatch:** stop and reconcile the changed generator base. Do not
  delete edits or reimport programs to silence the error.
- **Other contributors:** share the tools and exported edits through Git, not
  game files or this local binary Ghidra database. Each person needs their own
  game and matching baseline. Function names, comments, structures and analysis
  currently stay in the local Ghidra database; a portable analysis-sharing
  mechanism is not implemented by this change.

## Maintainer setup

For an existing seven-program Studio, export/save edits and ensure the current
candidate matches them. `tools/ce_ghidra.py expand` inventories the current
candidate, validates the existing baselines and edits, and appends missing
component mappings. Run **BAG2CE_Setup** in the open Studio to import only missing
programs. Both steps preserve established programs and baseline files.

Fresh setup still follows GHIDRA_WORKFLOW.md's initial baseline requirements.
The registered script directory should be this repository's `ghidra/scripts`
so contributors run the versioned actions. In Script Manager, use **Manage
Script Directories** to add it if necessary. Avoid maintaining different copies
of the same BAG2CE scripts in multiple script directories.
