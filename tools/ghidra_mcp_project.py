"""Original GhidraMCP tools plus project access from the CE extension."""
import json
from ghidra_mcp.backend import GhidraBackend, BackendError
from ghidra_mcp.server import create_server
from mcp.server.fastmcp.exceptions import ToolError

backend = GhidraBackend('http://127.0.0.1:8080/')
mcp = create_server(backend)


def call(method, endpoint, **params):
    try:
        return backend.request(method, endpoint, params)
    except BackendError as error:
        raise ToolError(str(error)) from error


@mcp.tool()
def list_project_programs() -> dict:
    """List every program in BAG2CE_Studio without manual GUI navigation."""
    return call('GET', 'ce/project')


@mcp.tool()
def select_project_program(path: str) -> dict:
    """Open and activate a /CE Workspace/ program. Confirm get_program_info afterwards."""
    return call('POST', 'ce/select', path=path)


@mcp.tool()
def patch_project_bytes(path: str, changes: list[dict]) -> dict:
    """Transactionally edit CE Ghidra bytes. Each change has address, old/new hex,
    and optional disassemble boolean. All expected bytes must match before any edit.
    Edits remain in the live project; use save_project_programs and export/build."""
    return call('POST', 'ce/patch', path=path, changes=json.dumps(changes))


@mcp.tool()
def save_project_programs() -> dict:
    """Save changed open CE Workspace programs without navigating their tabs."""
    return call('POST', 'ce/save')


@mcp.tool()
def run_ce_project_action(action: str) -> dict:
    """Run export or build inside the live Ghidra GUI project. Poll ce_project_job.
    Build exports project byte changes and invokes the required CE packing wrapper.
    Does not boot, publish, or modify original game files or the memory card."""
    return call('POST', 'ce/action', action=action)


@mcp.tool()
def ce_project_job() -> dict:
    """Report the most recent Ghidra CE export/build job and diagnostic log."""
    return call('GET', 'ce/job')


@mcp.tool()
def ghidra_dialogs() -> dict:
    """Inspect visible Ghidra dialogs, their text, IDs, and enabled buttons."""
    return call('GET', 'ce/dialogs')


@mcp.tool()
def respond_to_ghidra_dialog(id: str, button: str) -> dict:
    """Click an exact enabled button in a Ghidra dialog identified by ghidra_dialogs.
    Inspect the dialog text first and respect the user's authorized task scope."""
    return call('POST', 'ce/respond', id=id, button=button)


if __name__ == '__main__':
    mcp.run()
