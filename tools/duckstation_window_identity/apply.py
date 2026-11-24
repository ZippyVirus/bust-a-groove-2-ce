"""Apply the native title/identity extension to a matching DuckStation source tree.

Fail closed if upstream has changed. This edits source only; it does not patch EXEs.
"""
import argparse
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
UPSTREAM_COMMIT = '2152d17373d021af351bd0368497afe4a476c354'


def once(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f'Expected exactly one source anchor: {old[:100]!r}')
    return text.replace(old, new, 1)


def transform(files):
    result = dict(files)
    key = 'src/core/mcp_server.h'
    result[key] = once(result[key], '#include "common/types.h"',
                       '#include "common/types.h"\n#include "mcp_window_identity.h"')
    result[key] = once(result[key], 'bool IsActive();',
                       'bool IsActive();\n\n// Thread-safe UI snapshot, never reads socket state.\nWindowIdentity::Snapshot GetWindowIdentity();')

    key = 'src/core/mcp_server.cpp'
    text = once(result[key], '#include "mcp_server.h"',
                '#include "mcp_server.h"\n#include <cstdlib>')
    text = once(text, 'static StateChangedCallback s_state_changed_callback;',
                'static StateChangedCallback s_state_changed_callback;\nstatic WindowIdentity s_window_identity;')
    text = once(text, 'static void ResetSessionState()\n{',
                'static void ResetSessionState()\n{\n  s_window_identity.SetClient({});')
    handler = '''static ToolResult HandleMCPIdentity(const JsonValue& args)
{
  const std::string action = args.contains("action") && args["action"].is_string()
    ? std::string(args["action"].get_string()) : "get";
  if (action == "set")
  {
    if (!args.contains("owner") || !args["owner"].is_string() ||
        WindowIdentity::Clean(args["owner"].get_string()).empty())
      return ToolResult::Error(JSONRPC_INVALID_PARAMS, "A nonempty printable owner label is required");
    if (args.contains("task") && !args["task"].is_string())
      return ToolResult::Error(JSONRPC_INVALID_PARAMS, "task must be a string");
    s_window_identity.SetOwner(args["owner"].get_string(),
      args.contains("task") ? args["task"].get_string() : std::string_view());
  }
  else if (action == "clear")
    s_window_identity.SetOwner({}, {});
  else if (action != "get")
    return ToolResult::Error(JSONRPC_INVALID_PARAMS, "action must be get, set, or clear");

  const auto identity = s_window_identity.Get();
  JsonWriter w;
  w.StartObject();
  w.KeyUint("port", identity.port);
  w.KeyString("owner", identity.owner);
  w.KeyString("task", identity.task);
  w.KeyString("client", identity.client);
  w.KeyString("title_suffix", identity.Suffix());
  w.KeyString("ownership_semantics", "Declared instance assignment, not an access-control lock");
  w.EndObject();
  return ToolResult{w.TakeOutput()};
}

'''
    anchor = 'static ToolResult DispatchToolCall(const std::string& tool_name, const JsonValue& args)\n{\n'
    text = once(text, anchor, handler + anchor +
                '  if (tool_name == "mcp_identity")\n    return HandleMCPIdentity(args);\n')
    tool = {
        'name': 'mcp_identity',
        'description': 'Get or declare this emulator instance owner (LLM) and task. Call action=set only on your assigned endpoint. Labels are advisory, not locks. Owner persists across HTTP sessions until cleared or the server restarts. Client name is separately reported from initialize.clientInfo. For stateless MCP use this tool to declare the owner.',
        'inputSchema': {'type': 'object', 'properties': {
            'action': {'type': 'string', 'enum': ['get', 'set', 'clear'], 'default': 'get'},
            'owner': {'type': 'string', 'description': 'Explicit LLM/client assignment, e.g. Codex or Claude'},
            'task': {'type': 'string', 'description': 'Task label, e.g. widescreen or Heat port'}
        }},
        'title': 'MCP Instance Identity',
        'annotations': {'readOnlyHint': False, 'destructiveHint': False,
                        'idempotentHint': True, 'openWorldHint': False}
    }
    anchor = 'static constexpr const char TOOLS_JSON[] = R"json({"tools":[\n'
    text = once(text, anchor, anchor + json.dumps(tool, separators=(',', ':')) + ',\n')
    # Initialize/reset belong to one legacy session in this fork. Client metadata
    # follows that existing model, while owner is an independent instance assignment.
    anchor = '    s_mcp_session_id = GenerateSessionId();'
    text = once(text, anchor, '''    if (params.contains("clientInfo") && params["clientInfo"].is_object() &&
        params["clientInfo"].contains("name") && params["clientInfo"]["name"].is_string())
      s_window_identity.SetClient(params["clientInfo"]["name"].get_string());
''' + anchor)
    anchor = '  INFO_LOG("MCP server is now listening on {}.", address->ToString());'
    text = once(text, anchor, '''  const char* owner = std::getenv("DUCKSTATION_MCP_OWNER");
  const char* task = std::getenv("DUCKSTATION_MCP_TASK");
  s_window_identity.Start(port, owner ? owner : "", task ? task : "");
''' + anchor)
    text = once(text, '  s_auth_token = std::string(auth_token);',
                '  if (port == 0)\n  {\n    ERROR_LOG("MCP requires an explicit nonzero port");\n    return false;\n  }\n  s_auth_token = std::string(auth_token);')
    text = once(text, 'bool MCPServer::IsActive()\n{',
                'MCPServer::WindowIdentity::Snapshot MCPServer::GetWindowIdentity()\n{\n  return s_window_identity.Get();\n}\n\nbool MCPServer::IsActive()\n{')
    text = once(text, 'void MCPServer::Shutdown()\n{',
                'void MCPServer::Shutdown()\n{\n  s_window_identity.Stop();')
    result[key] = text

    key = 'src/duckstation-qt/mainwindow.cpp'
    text = once(result[key], '#include "mainwindow.h"',
                '#include "mainwindow.h"\n#include "mcp_window_titles.h"')
    text = once(text, '  g_main_window = this;\n  initialize();',
                '  g_main_window = this;\n#ifdef ENABLE_MCP_SERVER\n  MCPWindowTitles::Install();\n#endif\n  initialize();')
    result[key] = text
    for component, header in [('core', 'mcp_window_identity.h'),
                              ('duckstation-qt', 'mcp_window_titles.h')]:
        result[f'src/{component}/{header}'] = (HERE / header).read_text(encoding='utf-8')
    return result


def apply(source, check=False):
    hashes = json.loads((HERE / 'upstream.json').read_text(encoding='utf-8'))['sha256_lf']
    originals = {}
    for name, expected in hashes.items():
        content = (source / name).read_text(encoding='utf-8')
        if hashlib.sha256(content.encode()).hexdigest() != expected:
            raise ValueError(f'{name} differs from the reviewed upstream {UPSTREAM_COMMIT}; no files written')
        originals[name] = content
    changes = transform(originals)
    for name in changes.keys() - originals.keys():
        if (source / name).exists():
            raise ValueError(f'Refusing to overwrite existing {name}; no files written')
    if not check:
        for name, content in changes.items():
            path = source / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding='utf-8', newline='\n')
    return originals, changes


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    before, after = apply(args.source.resolve(), args.check)
    print(f'{"Verified" if args.check else "Patched"} {len(before)} existing files and {len(after)-len(before)} new headers')
