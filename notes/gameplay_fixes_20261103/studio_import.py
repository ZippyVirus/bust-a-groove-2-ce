"""Guarded HUD/remap import and analysis update into canonical Studio.
Run only under tools/multi_llm.py run --resource ghidra. Explicit endpoint 8080.
Exports to this isolated worktree, preserving unrelated canonical source files.
"""
import hashlib,json,sys,time,urllib.parse,urllib.request,urllib.error,importlib.util
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
CANONICAL=Path('C:/Bust a Groove 2 CE')
sys.path.insert(0,str(ROOT/'tools'))
HTTP=urllib.request.build_opener(urllib.request.ProxyHandler({}))
def request(endpoint,post=False,**params):
    data=urllib.parse.urlencode(params).encode()
    req=urllib.request.Request('http://127.0.0.1:8080/'+endpoint+('' if post else '?'+data.decode()),data=data if post else None)
    try:
        with HTTP.open(req,timeout=60) as r:result=json.load(r)
    except urllib.error.HTTPError as e:
        raise RuntimeError(e.read().decode()) from e
    if result.get('error'):raise RuntimeError(result)
    return result.get('data',result)
def script(name,args):
    job=request('project_action',True,project='BAG2CE_Studio',action='script',
        script_path=str(CANONICAL/'ghidra/scripts'/name),arguments=json.dumps(args))
    while True:
        result=request('project_job')
        if result.get('id')!=job.get('id'):raise RuntimeError('Studio job changed')
        if result.get('state')=='complete':return result.get('log','')
        if result.get('state') in ('failed','error','cancelled'):raise RuntimeError(result)
        time.sleep(.5)
def save(path):
    for attempt in range(20):
        try:return request('save_program',True,project='BAG2CE_Studio',path=path)
        except Exception as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt==19:raise
            time.sleep(.5)
def apply_plan(plan):
    for name,changes in plan.changes.items():
        path=next(c['project_path'] for c in plan.m['components'] if c['name']==name)
        print('Import',name,len(changes),flush=True)
        request('patch_bytes',True,project='BAG2CE_Studio',path=path,
            changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes]))
        save(path)
def restore_menu_chain():
    # The established wrappers must follow remapping's relocated C entries.
    # Rebuild their guarded allocations, preserving CPU LEVEL and WIDESCREEN.
    spec=importlib.util.spec_from_file_location('gameplay_cpu_level',ROOT/'tools/options_menus/cpu_level.py')
    cpu=importlib.util.module_from_spec(spec);spec.loader.exec_module(cpu)
    cp=cpu.make();apply_plan(cp)
    (cpu.WORK/'allocation.bin').write_bytes((cpu.WORK/'allocation.next.bin').read_bytes())
    script('BAG2CE_ExportEdits.java',[str(ROOT)])
    import widescreen
    wp,receipt=widescreen.plan_menu();apply_plan(wp)
    widescreen.MENU_RECEIPT.write_text(json.dumps(receipt,indent=2)+'\n')
def main():
    assert request('project_job').get('state') in (None,'idle','complete','failed','error','cancelled')
    edits=ROOT/'patches/ghidra/edits.json'
    previous=json.loads(edits.read_text())
    backups=Path(__file__).parent/'studio_reads'
    (backups/('before_import_'+hashlib.sha256(edits.read_bytes()).hexdigest()[:12]+'.json')).write_bytes(edits.read_bytes())
    print(script('BAG2CE_ExportEdits.java',[str(ROOT)])[-500:],flush=True)
    current=json.loads(edits.read_text())
    if current!=previous:
        if '--resume' not in sys.argv:
            raise RuntimeError('Live Studio differs from the task export. Review preserved export before importing.')
        # A partially applied transaction is resumable only when every newly
        # exported byte equals this task's already prepared guarded plan.
        import ce_ghidra
        manifest=json.loads(ce_ghidra.MANIFEST.read_text())
        allowed={}
        for filename in ('timing_display/import_plan.json','controller_remapping/import_plan.json'):
            for name,changes in json.loads((ROOT/'BAG2_build/generated'/filename).read_text()).items():
                for change in changes:
                    address=int(change['address'],16)
                    allowed.setdefault(name,{}).update({address+i:b for i,b in enumerate(bytes.fromhex(change['new']))})
        allowed.setdefault('Game Flow',{}).update({0x800913E8+i:b for i,b in enumerate(bytes.fromhex('92000224'))})
        for component in manifest['components']:
            name=component['name'];base=int(component['base'],16)
            def image(document):
                data=bytearray(Path(component['baseline']).read_bytes())
                for change in next((c for c in document['components'] if c['name']==name),{}).get('changes',[]):
                    at=change['offset'];data[at:at+len(bytes.fromhex(change['new']))]=bytes.fromhex(change['new'])
                return data
            before,after=image(previous),image(current)
            for i,(a,b) in enumerate(zip(before,after)):
                if a!=b and allowed.get(name,{}).get(base+i)!=b:
                    raise RuntimeError(f'Unexpected concurrent Studio edit: {name} {base+i:08X}')
    import timing_display as timing,controller_remapping as remap
    tp=timing.make();rp=remap.make()
    old=tp.get('Game Flow',0x800913E8,4)
    assert old in (bytes.fromhex('a6000224'),bytes.fromhex('b6000224'),bytes.fromhex('92000224')),old.hex()
    tp.put('Game Flow',0x800913E8,bytes.fromhex('92000224'),'Combo/freeze immediately below timing bar',True)
    for plan in (tp,rp):apply_plan(plan)
    timing.RECEIPT.write_bytes((timing.WORK/'imported.next.json').read_bytes())
    timing.record_annotations(json.loads(timing.RECEIPT.read_text()))
    (remap.WORK/'allocation.bin').write_bytes((remap.WORK/'allocation.next.bin').read_bytes())
    path='/CE Workspace/Main Executable'
    request('select_program',True,project='BAG2CE_Studio',path=path)
    assert request('program_info')['project_path']==path
    request('rename_function_by_address',True,function_address='80011758',new_name='PadJudge_CountCommandSteps')
    save(path)
    save('/CE Workspace/Game Flow')
    print(script('BAG2CE_ExportEdits.java',[str(ROOT)])[-500:],flush=True)
    remap.record_import()
    restore_menu_chain()
    print(script('BAG2CE_ExportEdits.java',[str(ROOT)])[-500:],flush=True)
    report=dict(endpoint='http://127.0.0.1:8080/',project='BAG2CE_Studio',
        edits_sha256=hashlib.sha256(edits.read_bytes()).hexdigest(),
        timing_elf_sha256=json.loads(timing.RECEIPT.read_text())['elf_sha256'],
        touched_components=['Game Flow','CE Options Menus','CE Options Pages','Title and Options'],
        analysis_programs=['Main Executable'])
    (Path(__file__).parent/'studio_import.json').write_text(json.dumps(report,indent=2)+'\n')
    print(report,flush=True)
    if '--sync-c' in sys.argv:
        print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
if __name__=='__main__':main()
