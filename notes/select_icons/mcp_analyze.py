import asyncio,json,hashlib,tomllib
from pathlib import Path
from mcp import ClientSession,StdioServerParameters
from mcp.client.stdio import stdio_client
ROOT=Path('C:/Bust a Groove 2 CE')
OUT=ROOT/'notes/select_icons/mcp_analysis_validation.json'
report=json.loads(OUT.read_text()) if OUT.exists() else {'connector':'GhidraMCP codex/project-control','project':'BAG2CE_Studio','components':[]}
async def main():
 config=tomllib.loads((Path.home()/'.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
 async with stdio_client(StdioServerParameters(command=config['command'],args=config['args'])) as (reader,writer):
  async with ClientSession(reader,writer) as session:
   await session.initialize()
   async def call(name,**args):
    r=await session.call_tool(name,args)
    text='\n'.join(c.text for c in r.content if c.type=='text')
    if r.isError:raise RuntimeError(text)
    return json.loads(text)
   tools=await session.list_tools();report['tools']=len(tools.tools)
   project='BAG2CE_Studio'
   async def memory(c):
    out=bytearray();base=int(c['base'],16)
    for offset in range(0,c['size'],4096):
     r=await call('read_memory',address=f'{base+offset:08X}',length=min(4096,c['size']-offset));assert not r['gaps'];out.extend(bytes.fromhex(r['hex']))
    return bytes(out)
   manifest=json.loads((ROOT/'BAG2_build/generated/ghidra/workspace.json').read_text())
   for c in manifest['components']:
    if any(row['name']==c['name'] for row in report['components']):continue
    path=c['project_path'];await call('select_project_program',project=project,path=path)
    info=await call('get_program_info');assert info['project_path']==path
    before=await memory(c)
    job=await call('analyze_project_program',project=project,path=path)
    print('Analyzing',c['name'],'functions before',info['function_count'],flush=True)
    for _ in range(1200):
     status=await call('project_job');assert status['id']==job['id']
     if status['state']!='running':break
     await asyncio.sleep(1)
    assert status['state']=='complete',status
    after=await memory(c);assert after==before,('Analysis changed bytes',c['name'])
    await asyncio.sleep(.5)
    for attempt in range(50):
     try:
      await call('save_project_program',project=project,path=path);break
     except RuntimeError as error:
      if 'active transaction' not in str(error) or attempt==49:raise
      await asyncio.sleep(.2)
    entry={'name':c['name'],'bytes_unchanged':True,'sha256':hashlib.sha256(after).hexdigest(),'job':status}
    report['components'].append(entry);OUT.write_text(json.dumps(report,indent=2)+'\n')
    print('Saved',c['name'],'functions after',status['functions_after'],'bytes unchanged',flush=True)
   path='/CE Workspace/Character Select';await call('select_project_program',project=project,path=path)
   original=await call('read_memory',address='8008F88C',length=4)
   try:
    await call('patch_program_bytes',project='Wrong project',path=path,changes=[dict(address='8008F88C',old='2c000624',new='2d000624')])
   except RuntimeError as e:assert 'PROJECT_MISMATCH' in str(e);report['project_guard']=True
   else:raise AssertionError('Wrong project accepted')
   try:
    await call('patch_program_bytes',project=project,path=path,changes=[dict(address='8008F88C',old='2c000624',new='2d000624'),dict(address='8008F8D4',old='00000000',new='00000000')])
   except RuntimeError as e:assert 'EXPECTED_BYTES_MISMATCH' in str(e);report['batch_guard']=True
   else:raise AssertionError('Wrong old bytes accepted')
   assert await call('read_memory',address='8008F88C',length=4)==original
   report['failed_batch_unchanged']=True
   await call('patch_program_bytes',project=project,path=path,changes=[dict(address='8008F88C',old='2c000624',new='2c000624',disassemble=True)])
   await asyncio.sleep(.5)
   for attempt in range(50):
    try:
     await call('save_project_program',project=project,path=path);break
    except RuntimeError as error:
     if 'active transaction' not in str(error) or attempt==49:raise
     await asyncio.sleep(.2)
   report['export_start']=await call('run_project_script',project=project,script_path=str(Path.home()/'ghidra_scripts/BAG2CE_ExportEdits.java'),arguments=[str(ROOT)])
   print('All components analyzed and saved; byte/project guards passed; export started.',flush=True)
 OUT.write_text(json.dumps(report,indent=2)+'\n')
asyncio.run(main())
