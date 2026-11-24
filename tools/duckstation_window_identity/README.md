# Native DuckStation MCP window identity

Source extension for `sadnescity/duckstation`, MCP branch commit
`2152d17373d021af351bd0368497afe4a476c354`.

**Native source published to https://github.com/ZippyVirus/duckstation, `mcp`
branch, native source commit `a3621a357000cb7342dd2008c7e786f2c543daa1`. Windows x64 CI builds
the integrated source and runs native lifecycle/concurrency tests. Installed
executables have not yet been replaced. No running emulator was restarted or relabeled.** The installed
binary's exact source revision has not been established. This patch targets the
reviewed public source revision.

Example title:
`Bust a Groove 2 [MCP :2346 | Owner: Codex / widescreen | Client: codex]`

The port is published after successful native initialization. A failed bind
advertises no port; port zero is rejected. Shutdown removes the suffix. One Qt
application event filter covers main windows, detached rendering, settings,
debuggers and other top-level QWidget windows, including windows opened later.
Original titles survive and changed titles are decorated without accumulating
suffixes. Idle/paused identity changes refresh within 500 ms.

Owner/task are declared instance assignments, not locks or proof of exclusive
control. `initialize.clientInfo.name` is shown separately and never replaces the
owner. Legacy session reset/DELETE clears the client label. Owner/task persist
until explicitly cleared/reassigned or the native server restarts. HTTP socket
closure does not clear assignment because clients reconnect. The fork's existing
single global legacy session model is preserved. Abrupt client exits cannot be
inferred as task completion. Unassigned owners display `unassigned`.

## Apply and build

Use a separate checkout of the native C++ fork at the reviewed commit. The local
`tools/duckstation-mcp` directory is an unrelated Python/GDB bridge.

```powershell
python tools/duckstation_window_identity/apply.py --source C:/path/to/duckstation --check
python tools/duckstation_window_identity/apply.py --source C:/path/to/duckstation
```

Alternatively apply `window-identity.patch` with `git apply` in that checkout.
The applier verifies normalized source hashes and refuses changed sources or
existing extension headers before writing. Rebase deliberately for another fork
revision. Existing translation units include the new headers; CMake source lists
need no changes.

Build using the fork's supported Windows C++/Qt dependency workflow. The local
runtime contains Qt DLLs without Qt development headers; a complete native build
is still needed. After building, update the base executable and each task-owned
portable runtime when its owner has shut it down. Existing processes continue
running their original binary. Do not interrupt another client's active test.

## Assign an instance

Configure `[Debug] EnableMCPServer` and `MCPServerPort` in each runtime's own
portable settings first. These environment variables label the process and do
not choose its port:

```powershell
$env:DUCKSTATION_MCP_OWNER = 'Claude'
$env:DUCKSTATION_MCP_TASK = 'Heat port'
Start-Process -FilePath 'C:/task/runtime/duckstation-qt-x64-ReleaseLTCG.exe'
Remove-Item Env:DUCKSTATION_MCP_OWNER,Env:DUCKSTATION_MCP_TASK
```

To label a running rebuilt instance, target its exact owned endpoint:

```powershell
python tools/duckstation_http.py --url http://127.0.0.1:2346/mcp --client-name codex --owner Codex --task widescreen call mcp_identity
```

Native MCP clients call `mcp_identity` with
`{"action":"set","owner":"Codex","task":"widescreen"}`.
`{"action":"get"}` reads port, owner, task, client and title suffix.
`{"action":"clear"}` releases the declared assignment. Labels allow 96 printable
ASCII bytes, removing controls/title delimiters. Stateless clients use the same
tool. Assignment requires the rebuilt native server; the helper reports failure
on an old server. Calls without `owner` remain compatible with existing servers.

## Verification

Completed locally:

- Compiled native identity tests with MinGW GCC 11.3, C++17 and warnings as
  errors. Lifecycle, sanitization, separate owner/client labels and 100,000
  concurrent snapshot/write cycles passed.
- Source hash checks, dry run, transformation, repeat/conflict refusal and tool
  schema JSON passed. `git apply --check` passed for the generated patch.
- Nine HTTP transport/identity tests passed, including explicit port 2351 and
  cleanup after failed assignment.

Full Qt/native compilation and visual title testing remain outstanding. The
standalone tests do not establish full runtime compatibility.

Obtain the three original files listed in `upstream.json` from the pinned commit
and preserve their paths, then rerun:

```powershell
python tools/duckstation_window_identity/verify.py --upstream C:/path/to/original-source
python -m unittest discover -s tools -p test_duckstation_http.py
g++ -std=c++17 -O2 -Wall -Wextra -Werror -static -pthread tools/duckstation_window_identity/test_identity.cpp -o BAG2_build/generated/duckstation_window_identity/test_identity.exe
```

Runtime acceptance must cover two independent ports/owners, failed bind,
idle/paused/running updates, game swaps, main-window recreation, detached
rendering, dialogs before/after reassignment, reconnect, DELETE, shutdown and
restart. Check original titles survive and no suffix accumulates. Preserve other
clients' processes and active images.
