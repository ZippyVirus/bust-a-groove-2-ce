"""Apply tools/assets/ending_subtitles/studio_edits.json in BAG2CE_Studio and export (NEW CE tool, 2026-11-05).

One serialized Studio transaction for the English ending subtitles. Run it under the Studio lock:
    python tools/multi_llm.py run --resource ghidra -- python tools/apply_ending_studio_edits.py
Steps: export the current Studio to this checkout and require it to equal the committed
patches/ghidra/edits.json (no foreign or unexported edits); guarded patch (expected old bytes) of every
planned range, program by program; save; export again. Uses the configured ghidra MCP server (stdio).
"""
import asyncio
import json
import sys
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PLAN = ROOT / 'tools/assets/ending_subtitles/studio_edits.json'
if '--plan' in sys.argv:          # another plan in the same format (tools/assets/ending_themes/studio_edits.json)
    PLAN = Path(sys.argv[sys.argv.index('--plan') + 1]).resolve()
EDITS = ROOT / 'patches/ghidra/edits.json'
PROJECT = 'BAG2CE_Studio'


CODE_PROGRAMS = {e['project_path'] for e in json.loads(PLAN.read_text()) if e.get('disassemble')}


def byte_map(plan, field):
    """{project_path: {address: byte}} of one side ('old' = retail, 'new' = planned) of a plan."""
    out = {}
    for e in plan:
        a = int(e['address'], 16)
        for k, v in enumerate(bytes.fromhex(e[field])):
            out.setdefault(e['project_path'], {})[a + k] = v
    return out


def plan_delta():
    """{project_path: {address: (current, target)}} for bytes that change.

    Without --from the Studio holds retail bytes. With --from PREV (the plan applied earlier) it holds PREV's
    new bytes; bytes PREV changed that the current plan no longer covers go back to retail."""
    plan = json.loads(PLAN.read_text())
    retail, target = byte_map(plan, 'old'), byte_map(plan, 'new')
    current = {p: dict(m) for p, m in retail.items()}
    if '--from' in sys.argv:
        prev = json.loads(Path(sys.argv[sys.argv.index('--from') + 1]).read_text())
        prev_old, prev_new = byte_map(prev, 'old'), byte_map(prev, 'new')
        for p, m in prev_new.items():
            for a, v in m.items():
                r = retail.get(p, {}).get(a, prev_old[p][a])
                if r != prev_old[p][a]:
                    raise SystemExit(f'{p} {a:08X}: retail byte differs between plans')
                current.setdefault(p, {})[a] = v
                target.setdefault(p, {}).setdefault(a, prev_old[p][a])
    delta = {}
    for p, m in target.items():
        for a, v in m.items():
            if current[p][a] != v:
                delta.setdefault(p, {})[a] = (current[p][a], v)
    return delta


async def main():
    from mcp import ClientSession, StdioServerParameters
    from mcp.client.stdio import stdio_client
    config = tomllib.loads((Path.home() / '.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
    params = StdioServerParameters(command=config['command'], args=config['args'])
    async with stdio_client(params) as (reader, writer):
        async with ClientSession(reader, writer) as session:
            await session.initialize()

            async def call(name, **arguments):
                result = await session.call_tool(name, arguments)
                text = '\n'.join(i.text for i in result.content if i.type == 'text')
                if result.isError:
                    raise SystemExit(f'{name} failed: {text}')
                return text

            async def export():
                await call('run_project_script', project=PROJECT, script_path='C:/Bust a Groove 2 CE/ghidra/scripts/BAG2CE_ExportEdits.java',
                           arguments=[str(ROOT)])
                for _ in range(600):
                    job = json.loads(await call('project_job'))
                    if job.get('state') in ('complete', 'failed', 'error'):
                        if job['state'] != 'complete':
                            raise SystemExit(f'export failed: {job}')
                        print(job.get('log', '').strip())
                        return
                    time.sleep(1)
                raise SystemExit('export timed out')

            committed = json.loads(EDITS.read_text())
            await export()
            if json.loads(EDITS.read_text()) != committed:
                EDITS.write_text(json.dumps(committed, indent=1))
                raise SystemExit('The Studio export differs from the committed edits.json; reconcile first.')
            by_program = {}
            for path, delta in plan_delta().items():
                by_program[path] = delta
            for path, delta in by_program.items():
                changes = []                          # the installed connector caps the size of one edit
                addrs = sorted(delta)
                i = 0
                while i < len(addrs):
                    j = i
                    while j + 1 < len(addrs) and addrs[j + 1] == addrs[j] + 1 and j + 1 - i < 128:
                        j += 1
                    run = addrs[i:j + 1]
                    changes.append(dict(address=f'{run[0]:08X}', old=bytes(delta[a][0] for a in run).hex(),
                                        new=bytes(delta[a][1] for a in run).hex()))
                    if path in CODE_PROGRAMS:     # code edits: the connector re-disassembles the range
                        changes[-1]['disassemble'] = True
                    i = j + 1
                for i in range(0, len(changes), 200):
                    print(await call('patch_program_bytes', project=PROJECT, path=path, changes=changes[i:i + 200]))
                for attempt in range(40):         # code edits re-disassemble: saving can be PROGRAM_BUSY for a while
                    result = await session.call_tool('save_project_program', dict(project=PROJECT, path=path))
                    text = '\n'.join(i.text for i in result.content if i.type == 'text')
                    if not result.isError:
                        print(text)
                        break
                    if 'PROGRAM_BUSY' not in text:
                        raise SystemExit(f'save_project_program failed: {text}')
                    time.sleep(3)
                else:
                    raise SystemExit('save_project_program stayed busy')
            await export()


if __name__ == '__main__':
    asyncio.run(main())
