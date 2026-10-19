"""Invoke the configured project MCP tools when a client has stale tool discovery.

Uses the MCP protocol over stdio, not a second editing backend. Arguments are
JSON read from a file (or stdin). A normal MCP client can call the same tools.
"""
import argparse
import asyncio
import json
from pathlib import Path
import sys
import tomllib


async def invoke(name, arguments):
    from mcp import ClientSession, StdioServerParameters
    from mcp.client.stdio import stdio_client
    config=tomllib.loads((Path.home()/'.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
    params=StdioServerParameters(command=config['command'],args=config['args'])
    async with stdio_client(params) as (reader,writer):
        async with ClientSession(reader,writer) as session:
            await session.initialize()
            result=await session.call_tool(name,arguments)
            for item in result.content:
                if item.type=='text':print(item.text)
            if result.isError:raise SystemExit(1)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('tool')
    parser.add_argument('--arguments',type=Path)
    args=parser.parse_args()
    data=args.arguments.read_text(encoding='utf-8') if args.arguments else sys.stdin.read()
    asyncio.run(invoke(args.tool,json.loads(data) if data.strip() else {}))
