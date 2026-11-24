# Project-wide GhidraMCP access

## Current connector and concurrent LLM access

The active Codex connector uses the generic GhidraMCP fork at
`C:/Users/NinSe/Documents/GitHub/GhidraMCP` via `python -m ghidra_mcp`.
See that checkout's `docs/multi-window.md` for connector details. The
CE-specific extension and fixed-8080 wrapper below are historical prototypes.
Do not reinstall them over the current connector for concurrent access.

Every LLM must follow `AGENTS.md` and `docs/MULTI_LLM_WORKFLOW.md`: open a
task-owned CodeBrowser with GhidraMCP enabled when another window is occupied.
The plugin automatically chooses a free loopback port on contention and
registers it in `~/.ghidra_mcp/instances` (or `GHIDRA_MCP_INSTANCE_DIR`).
Use `list_ghidra_instances`, verify `get_program_info(instance="<actual-port>")`,
then pass that explicit `instance` on every call. Do not change a shared default.
Independent edits still require a consistent project copy and guarded
canonical reconciliation; separate windows/ports only isolate requests.

## Historical CE-specific extension

This extends the installed LaurieWired GhidraMCP 2.0 backend, preserving its
existing inspection and annotation tools. It adds eight MCP tools for listing
Studio programs, selecting a program, guarded byte edits, saving, starting an
export/build, checking the job result, and inspecting/responding to Ghidra dialogs. Programs are opened through Ghidra's
live GUI ProgramManager, not another headless project.

`CEProjectAccess.java` runs writes in Ghidra transactions on its GUI thread.
All edits in a request are checked before any bytes change, and failures roll
back the transaction. Edits accept equal-length old/new hex bytes and optional
instruction disassembly. Saving is explicit. Project writes require the exact
`BAG2CE_Studio` project and a `/CE Workspace/` program path. Export/build use
only the existing named project actions. No arbitrary script/command endpoint
is exposed. Builds do not publish or boot the game. The original backend's
loopback and cross-origin restrictions also apply to these routes.

Build the extension with `python tools/build_ghidra_mcp_project.py`. Sources
are read from the installed plugin's source archive, augmented in the ignored
generated directory, and compiled against the local Ghidra installation.
`--install` refuses to proceed while Ghidra is running and preserves the
original plugin jar under `BAG2_build/generated/ghidra_mcp/original/`.
The installer never closes Ghidra or changes project databases.

`tools/ghidra_mcp_project.py` extends the original Python MCP server and uses
the same local backend on port 8080. The historical Codex Ghidra server launch
configuration points to this entry point, with the existing pinned dependency.
The original server configuration section is backed up alongside the jar.
Configuration format: [official MCP documentation](https://learn.chatgpt.com/docs/extend/mcp?surface=cli).

After installing, open Studio and enable GhidraMCP in one CodeBrowser.
The agent can then switch among project programs without user navigation.
The client may need its MCP connection restarted to discover the added tools.
Live validation on 2026-10-19: all seven programs were opened and read through
MCP, guarded byte edits rejected an invalid batch without changing bytes, and
MCP saved the final select position and invoked a successful CE build. Dialog
inspection and exact-button response were exercised on real launcher-error
dialogs. First-open analysis prompts are disabled before MCP opens a component;
this does not claim the program has already been analyzed.

`Open BAG2 CE.cmd` now invokes `tools/open_ce_studio.py`. It reuses a running
Studio MCP connection, or starts Studio with the small `CEOpenStudio` Ghidra
launcher and opens the Character Select CodeBrowser automatically. The launcher
class is compiled under generated output and copied into Ghidra's supported
`Ghidra/patch` class directory. A complete close/reopen test restored Character
Select and MCP without a manual double-click. Failed URL-launch experiments
preceded the direct project-API implementation and are not validation passes.
