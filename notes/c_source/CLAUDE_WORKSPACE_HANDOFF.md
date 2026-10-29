# Claude: complete the BAG2CE code workspace and C menu workflow

Work in `C:\Bust a Groove 2 CE`. Take ownership of the remaining work below.
Read the current AGENTS.md and CLAUDE.md first, followed by:

- `docs/BUILD_WORKFLOW.md`
- `docs/GHIDRA_WORKFLOW.md`
- `docs/C_SOURCE_WORKFLOW.md`
- `decomp/options/README.md`
- `notes/c_source/OPTIONS_HANDOFF.md`
- `notes/c_source/RENDER_HANDOFF.md`

## User intent

The user wants BAG2CE Studio to contain the game's identified code and relevant
definitions, with understandable names and a reliable editing/build path. Their
immediate hands-on goal is improving Options, DEBUG and TWEAKS animations and
sprites with assistance.

Menu behavior, positions, animation settings, sprite selection and navigation
must be authored in C. The user must not need to edit Python. Python may remain
behind the build command for compilation, packing, validation and other build
infrastructure. A readable C file that is ignored by the build does not satisfy
this requirement. Do not call the menu migration complete while its behavior is
still authored in build_debug_menu.py.

The user also explicitly wants to edit MIPS assembly occasionally to learn.
Latest clarification: the user's normal hands-on development must be through C.
LLMs may edit assembly when it is faster or technically appropriate; this is
an implementation choice for the assistant, not a reason to send the user to
assembly for ordinary menu changes. Occasional human assembly experiments remain
optional for learning. Keep the documented everyday workflow centered on C.
Where an LLM assembly change implements behavior represented by maintained C,
reconcile that C and its build integration before claiming the change is ready
for the user's C workflow. For necessary assembly-only adapters/overrides,
explicitly track ownership and limitations; do not leave misleading C that claims
to control behavior which is actually authored elsewhere. Avoid silent divergence
between the editable C, assembly implementation and built disc.
Support BOTH C editing and deliberate assembly editing in Ghidra. C is the
normal menu source; assembly remains a first-class optional editing path.
Do not remove direct instruction editing or silently replace the user's patches.
Provide a practical C-to-MIPS comparison workflow using the actual linked
disassembly, with program/address identity and annotations for useful examples.

For C-owned regions, define and document an explicit reconciliation workflow:
the current compiler rejects conflicting Ghidra edits. Preserve that guard.
An assembly experiment must either be reconciled into the C/adapter source or
have explicit tracked assembly ownership/override support before a C rebuild can
overwrite it. If implementing ownership support, guard expected bytes and track
source/provenance; never achieve it by resetting baselines or dropping edits.
Do not promise durable assembly edits in C-owned functions unless implemented
and tested. Existing direct Ghidra edits in regions outside C ownership should
continue to export and survive normal candidate builds.

Preserve current behavior during integration. Leave visual redesign choices to
the user; expose and document the controls rather than deciding their style.

## Verified starting state, recheck before changing it

The live project is `BAG2_ghidra/BAG2CE_Studio.gpr`, not the older research project.
It already contains 111 programs: seven top-level, 72 character programs, 15 stage
programs, 12 ending hosts and five CE Frida additions. These are programs within
one project, not 111 separate workspaces. A recursive scan of the candidate's
BUST2.BIN found 109 DBI blocks, all mapped in the workspace manifest. Together
with the main executable and select extension they account for the 111 programs.
Do not import them again. Different overlays reuse addresses and must retain
their program identities. This scan does not prove no code exists in other
packed formats.

There are currently 26 enabled compiled C functions: 22 selection functions and
four Options animation functions. Ten editable C tables also build. The four
Options replacements in `decomp/options/readable/options_animation.c` are:

- Options_PopupAnimateOpen at 800951E8, slot 244 bytes, code 232 bytes.
- Options_TransitionUpdate at 80096254, slot 280 bytes, code 280 bytes.
- Options_TransitionStart at 8009636C, slot 32 bytes, code 24 bytes.
- Options_TransitionAtPeak at 8009638C, slot 68 bytes, code 60 bytes.

The entire function compiler checks 14 translation units. Only allowlisted roots
enter the disc. `tools/ce_c_functions.py`, `tools/ce_c.py` and
`ghidra/scripts/BAG2CE_CompileC.java` implement the current guarded workflow.

`decomp/options/` contains 85 raw function exports with instruction evidence,
18 named Studio entries, and 13 readable public reconstructions. The input,
cursor/popup drawing and CE controller reconstructions are diagnostic only.
Their behavior and ABI still require review before enabling replacements.
The raw snapshot predates the four C imports; preserve it as original evidence.

The known missing executable view is the unpacked CE DEBUG/TWEAKS payload.
`tools/build_debug_menu.py::generate()` currently authors it in MIPS assembly.
It decompresses to 8009DF00, below buffer 8009E800. Its state, tables and code
share that bounded area. Its compressed loader lives in existing archive
padding starting 8009D7AC. The unpacked payload is NOT an initialized mapped
block in the current Title and Options program. The importer correctly rejects
unmapped memory. Do not disable that guard to force an import.

## Work order

1. Reconfirm the live project, mappings, existing edits, current C source receipt
   and candidate status. Preserve unrelated working-tree changes. Record the
   pre-change baseline/edit hashes so preservation can be checked afterward.

2. Make the unpacked DEBUG/TWEAKS controller available as named instructions,
   functions and data in Studio. Design an explicit mapping from its unpacked
   representation to compressed disc storage. Preserve the existing program
   and analysis. Any new mapped component and export/repack support must be
   additive and validate source bytes, compression round trips, capacity and
   load addresses. Do not add an initialized block that the exporter silently
   ignores. If representation and editable export are separate phases, document
   that distinction accurately.

3. Review and migrate `decomp/options/readable/ce_pages.c` into the REAL build.
   It reconstructs the current wrapper/controller and its popup/transition hooks.
   Review it against generator instructions and actual runtime behavior first.
   Preserve all routes, input blocking, saved preferences, loader initialization,
   native update ordering, packet layering, ABI and external dependencies.
   Replace behavioral assembly generation with compiled C plus the minimal
   reviewed startup/loader adapters actually required. Keep build infrastructure
   as infrastructure, with one authoritative C definition for behavior/layout.

4. Integrate reviewed cursor/input and sprite routines as needed for the user's
   menu edits. See options_input.c and options_draw.c. Resolve and guard every
   external symbol, check structure layouts, function boundaries/interior entries
   and code budgets. Never extend a function over its neighbor. The existing
   compiler links several overlays into one ELF address space; account for
   overlapping overlay addresses if the new roots require separate link units.

5. Audit coverage beyond the recognized DBI blocks. Identify compressed or
   dynamically copied executable content using archive/loader evidence. Report
   known mapped code, verified gaps and unresolved cases separately. Do not label
   arbitrary asset bytes as instructions to inflate coverage. Add genuinely
   missing code only with a supported load/storage mapping.

6. Improve runtime RAM/BSS structures, cross-overlay references, names and data
   definitions where this work requires them. Keep Ghidra names and maintained C
   consistent. Use program plus address as identity, not names alone. Record
   confidence and evidence. Runtime-only fields must not become fake disc data.
   Map menu sprite/animation descriptors to their rendering routines and actual
   asset sources. A complete asset editor is outside the immediate menu milestone.

7. Update the user-facing instructions so the user edits C, saves, runs
   Build Edited C.cmd with Studio open, and cold-boots the candidate. Clearly
   distinguish enabled C, diagnostic reconstructions and raw exports. Update
   annotations and handoff evidence as the implementation changes.
   Also document the assembly-learning loop: inspect the corresponding MIPS,
   patch a supported instruction in Ghidra, export/build, cold-boot, observe,
   restore, and reconcile ownership before rebuilding the same region from C.
   Explain delay slots, operand widths and function boundaries where relevant
   to the chosen example. Use a reversible menu example, not a contrived test.

## Known behavior worth preserving and investigating

- Added-page navigation currently changes the row directly and does not start
  the native cursor pulse or provide the native held-button repeat.
- Added US/JP and OFF/ON boxes appear at full inner size 42x10, without native
  opening interpolation. These are plausible contributors to roughness, not
  proven explanations of every visual defect.
- Native labels 0..2 draw during the native update; added rows/value text draw
  afterward. Popup frames queue earlier, after primitive reset. Preserve layering.
- The native transition is a panel flash, not a fullscreen black fade. Its
  completion query requires unsigned brightness >=252 while still rising;
  changing its increment alone can skip the window.
- Returning from TWEAKS was observed to reach main row 0 while saved main row
  remained 3. The full native update can modify shared state after the wrapper.
  The cause is unresolved. Do not assume the isolated controller predicts the
  end-of-frame state. Runtime tests must check the actual row before navigation.

## Build and validation requirements

Use only BAG2_build/candidate for disc output. Shut down emulation before
replacing its mounted image. Use `python tools/ce_c.py build` for C import and
the required `tools/ce_build.py build` backend. The project Python executable is
`C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe`.
Build Edited C.cmd is the user's entry point. Never modify originals/extracted,
reset baselines, discard exported edits, or recreate existing Studio programs.

Cold-boot through native DuckStation MCP at http://127.0.0.1:2346/mcp, no old save
states or injected RAM/code as validation. Keep
`BAG2_build/memorycards/BAG2CE.mcd` intact. Do not publish in this task.

Existing evidence: 43 automated tests passed in options_tests.log. The prior
candidate cold-boot test options_runtime.json verified the four C function ABIs,
live code bytes, VIBRATION popup growth, SOUNDTRACK cancel and DEBUG Stage Select
reaching game type 3. The card hash stayed identical. Earlier 24 owned select code
regions stayed identical to the 22-function milestone. Last candidate BIN SHA256:
44f9788e85e4c59b04c274c116f725b0a38293b3927727e5a0342eb691c49726.
Last observed emulator state was paused at Debug character select; recheck.

For new code, test actual entry/return and preserved o32 registers, mounted code
bytes, page navigation/back, held input where applicable, popup open/cancel/
confirm, preference preservation and DEBUG launch. Test SOUNDTRACK and RIVALS,
native Options/VIBRATION, and affected selection flows. Do not accidentally save
temporary settings to the persistent card. Separate tests of real behavior from
successful compilation. Verify existing edits and unrelated components survive.

Demonstrate one reversible C-only menu edit through compilation, Studio import,
disc build and native cold boot; record its actual visible/runtime effect. Restore
the original behavior, rebuild and cold-boot the restored candidate before handoff.
Verify the final source, imported bytes and candidate receipt agree.

Validate the assembly path too: a reversible supported instruction edit must
survive export/build and show its expected effect in a native cold boot, then
be restored. Demonstrate that a conflicting C import is rejected or handled by
the implemented explicit ownership workflow rather than silently overwriting
the assembly edit. Record which path was tested and its actual limitations.

## Handoff and completion

Write results to `notes/c_source/CLAUDE_WORKSPACE_RESULT.md`: changes, named entry
and asset map, editable C controls, tests actually performed, preservation checks,
remaining coverage uncertainties and exact limitations. Keep broad workspace
coverage audit status separate from completion of the immediate menu C workflow.
Do not claim full decompilation or C editability of all 111 programs.

The immediate milestone is complete when the DEBUG/TWEAKS controller is visible
and correctly mapped in Studio, its behavior and required animation/sprite
controls build from C, and the user can change them without editing Python,
with cold-boot evidence and preservation checks. Continue implementation through
that milestone rather than stopping at diagnostic C or another plan.
