"""Beta fixes 2026-11-27: one Studio transaction (run under `multi_llm.py run --resource ghidra`).

1. Heat's subtitle boxes: tools/apply_ending_studio_edits.py --from studio_edits_before.json (it first exports the
   Studio into this checkout and requires it to equal the committed patches/ghidra/edits.json);
2. tools/robo1_studio.py --apply (rider-view words), tools/ending_height.py --apply, tools/port_clip_reset.py --apply;
3. export again into this checkout (BAG2CE_ExportEdits through the configured ghidra MCP server).
Stops at the first failure.
"""
import asyncio
import json
import subprocess
import sys
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PY = sys.executable


def run(*args):
    print('>>', ' '.join(args), flush=True)
    r = subprocess.run([PY, *args], cwd=ROOT)
    if r.returncode:
        raise SystemExit(f'failed: {args}')


async def export():
    from mcp import ClientSession, StdioServerParameters
    from mcp.client.stdio import stdio_client
    config = tomllib.loads((Path.home() / '.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
    async with stdio_client(StdioServerParameters(command=config['command'], args=config['args'])) as (rd, wr):
        async with ClientSession(rd, wr) as s:
            await s.initialize()

            async def call(name, **arguments):
                res = await s.call_tool(name, arguments)
                text = '\n'.join(i.text for i in res.content if i.type == 'text')
                if res.isError:
                    raise SystemExit(f'{name} failed: {text}')
                return text
            await call('run_project_script', project='BAG2CE_Studio',
                       script_path='C:/Bust a Groove 2 CE/ghidra/scripts/BAG2CE_ExportEdits.java', arguments=[str(ROOT)])
            for _ in range(600):
                job = json.loads(await call('project_job'))
                if job.get('state') in ('complete', 'failed', 'error'):
                    print(job.get('log', '').strip()[-2000:], flush=True)
                    if job['state'] != 'complete':
                        raise SystemExit(f'export failed: {job}')
                    return
                time.sleep(1)
            raise SystemExit('export timed out')


run('tools/apply_ending_studio_edits.py', '--from', 'notes/beta_fixes_20261127/studio_edits_before.json')
run('tools/robo1_studio.py', '--apply')
run('tools/ending_height.py', '--apply')
run('tools/port_clip_reset.py', '--apply')
asyncio.run(export())
print('done', flush=True)
