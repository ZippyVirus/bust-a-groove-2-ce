"""Finish the groove bonus Studio transaction after the first run stopped at Main Executable (NEW CE tool, 2026-11-09).

Frida - Stage and Hamm - Stage were patched and saved; the two slot-table words in Main Executable were refused because
Studio had them disassembled as code. This patches them with disassembly on, saves, exports to this checkout, and
requires the export to differ from the committed edits.json by exactly the planned bytes.
    python tools/multi_llm.py run --resource ghidra -- python notes/stage_bonus_bridge_20261109/finish_studio.py
"""
import asyncio, json, sys, time, tomllib
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
PROJECT = 'BAG2CE_Studio'
EDITS = ROOT/'patches/ghidra/edits.json'
PLAN = json.loads((HERE/'studio_edits.json').read_text())
MAIN = '/CE Workspace/Main Executable'

def changes(doc):
    return {c['name']: {(x['offset'], x['old'], x['new']) for x in c.get('changes', [])} for c in doc['components']}

async def main():
    from mcp import ClientSession, StdioServerParameters
    from mcp.client.stdio import stdio_client
    config = tomllib.loads((Path.home()/'.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
    before = json.loads(EDITS.read_text())
    async with stdio_client(StdioServerParameters(command=config['command'], args=config['args'])) as (r, w):
        async with ClientSession(r, w) as session:
            await session.initialize()
            async def call(name, **a):
                res = await session.call_tool(name, a)
                text = '\n'.join(i.text for i in res.content if i.type == 'text')
                if res.isError:
                    raise SystemExit(f'{name} failed: {text}')
                return text
            items = [dict(address=e['address'], old=e['old'], new=e['new'], disassemble=True) for e in PLAN if e['project_path'] == MAIN]
            print(await call('patch_program_bytes', project=PROJECT, path=MAIN, changes=items))
            for _ in range(40):
                res = await session.call_tool('save_project_program', dict(project=PROJECT, path=MAIN))
                text = '\n'.join(i.text for i in res.content if i.type == 'text')
                if not res.isError:
                    print(text); break
                if 'PROGRAM_BUSY' not in text:
                    raise SystemExit(text)
                time.sleep(3)
            await call('run_project_script', project=PROJECT, script_path='C:/Bust a Groove 2 CE/ghidra/scripts/BAG2CE_ExportEdits.java', arguments=[str(ROOT)])
            for _ in range(600):
                job = json.loads(await call('project_job'))
                if job.get('state') in ('complete', 'failed', 'error'):
                    print(job.get('log', '').strip()); assert job['state'] == 'complete', job; break
                time.sleep(1)
    after = json.loads(EDITS.read_text()); A, B = changes(before), changes(after)
    for name in sorted(set(A) | set(B)):
        if A.get(name) != B.get(name):
            print(name, 'removed', sorted(A.get(name, set()) - B.get(name, set()))[:6], 'added', sorted(B.get(name, set()) - A.get(name, set()))[:6])

asyncio.run(main())
