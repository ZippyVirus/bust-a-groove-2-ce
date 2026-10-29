import asyncio,json,hashlib,sys,tomllib
from pathlib import Path
from mcp import ClientSession,StdioServerParameters
from mcp.client.stdio import stdio_client
root=Path(__file__).resolve().parents[2]
report={'transport':'MCP stdio -> extended GhidraMCP -> live GUI Studio project','components':[]}
async def main():
 config=tomllib.loads((Path.home()/'.codex/config.toml').read_text(encoding='utf-8'))['mcp_servers']['ghidra']
 async with stdio_client(StdioServerParameters(command=config['command'],args=config['args'])) as (reader,writer):
  async with ClientSession(reader,writer) as session:
   await session.initialize()
   async def call(name,**args):
    result=await session.call_tool(name,args)
    text='\n'.join(item.text for item in result.content if item.type=='text')
    if result.isError:raise RuntimeError(text)
    return json.loads(text)
   report['project']=await call('list_project_programs')
   manifest=json.loads((root/'BAG2_build/generated/ghidra/workspace.json').read_text())
   edits=json.loads((root/'patches/ghidra/edits.json').read_text())
   for component in manifest['components']:
    await call('select_project_program',path=component['project_path'])
    info=await call('get_program_info')
    assert info['project_path']==component['project_path']
    data=bytearray();base=int(component['base'],16)
    for offset in range(0,component['size'],4096):
     response=await call('read_memory',address=f'{base+offset:08X}',length=min(4096,component['size']-offset))
     assert not response['gaps']
     data.extend(bytes.fromhex(response['hex']))
    expected=bytearray(Path(component['baseline']).read_bytes())
    for c in edits['components']:
     if c['name']==component['name']:
      for change in c['changes']:
       start=change['offset'];new=bytes.fromhex(change['new']);expected[start:start+len(new)]=new
    assert data==expected,('Live project differs from its recorded export; preserve and reconcile',component['name'])
    report['components'].append({'name':component['name'],'live_sha256':hashlib.sha256(data).hexdigest(),'matches_export':True,'bytes':len(data)})
    print('Verified live MCP component:',component['name'],flush=True)
   path='/CE Workspace/Character Select'
   await call('select_project_program',path=path)
   before=await call('read_memory',address='8008F88C',length=4)
   try:
    await call('patch_project_bytes',path=path,changes=[{'address':'8008F88C','old':'2c000624','new':'2d000624','disassemble':True},{'address':'8008F8D4','old':'00000000','new':'00000000','disassemble':True}])
   except RuntimeError as e:
    assert 'Expected bytes differ' in str(e)
    report['guard_rejection']=str(e)
   else:raise AssertionError('Wrong expected bytes were accepted')
   assert await call('read_memory',address='8008F88C',length=4)==before
   report['failed_batch_left_bytes_unchanged']=True
   addresses=['8008F88C','8008F8D4','8008F95C','80092620']
   base_values=['22000624']*3+['a2ff0524']
   final_values=['2c000624']*3+['a4ff0524']
   # Reapply the position entirely through the live project's MCP byte-edit transaction.
   await call('patch_project_bytes',path=path,changes=[dict(address=a,old=v,new=b,disassemble=True) for a,v,b in zip(addresses,final_values,base_values)])
   report['position_edit']=await call('patch_project_bytes',path=path,changes=[dict(address=a,old=b,new=v,disassemble=True) for a,v,b in zip(addresses,final_values,base_values)])
   for a,v in zip(addresses,final_values):
    value=await call('read_memory',address=a,length=4)
    assert bytes.fromhex(value['hex'])==bytes.fromhex(v)
    await call('set_disassembly_comment',address=a,comment='CE icon grid: Y=44 (10 pixels lower), local X=-92 centers the 24-icon grid under the heading. Edited through GhidraMCP.')
   report['save']=await call('save_project_programs')
   report['build_start']=await call('run_ce_project_action',action='build')
   print('Saved final position and started Build Candidate via GhidraMCP.',flush=True)
 (root/'notes/select_icons/mcp_project_validation.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
asyncio.run(main())
